//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFDiag.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-19 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF_DIAG_H
#define RF_DIAG_H


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UTLRFCalObject.h"
#include "../apps/RF.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // ENUMERATIONS
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RF system
    enum RF_SYSTEM
    {
        RF_SYSTEM_DRAGON,
        RF_SYSTEM_RAVEN,
        RF_SYSTEM_CARDINAL,
        RF_SYSTEM_REDDRAGON,
        RF_SYSTEM_UDC,
        RF_SYSTEM_HMM,
        RF_SYSTEM_RFMUX,
	RF_SYSTEM_NONE
    };

    typedef EnumS<RF_SYSTEM> RFSystemS;

    // MUX version
    enum RF_MUX_TYPE
    {
        RF_MUX_TYPE_QUAD, RF_MUX_TYPE_QUAD_8G = RF_MUX_TYPE_QUAD, //LO Mux
        RF_MUX_TYPE_SINGLE, //raven EA / cardinal / any 1->1 mux
        RF_MUX_TYPE_QUAD_15G, //Raven HVM , 1->4 split mux(15G)
    };

    // brick monitor
    enum RF_BRICK_MONITOR
    {                                      /*PORTEXP MSB*/
        RF_BRICK_P3_3V,   
        RF_BRICK_P2_5V_FPGA,
        RF_BRICK_P1_2V_FPGA,
        RF_BRICK_P10V_GALI,            RF_BRICK_P6V = RF_BRICK_P10V_GALI,
        RF_BRICK_MONITOR_IN4,    RF_BRICK_PN7_5V_M1 = RF_BRICK_MONITOR_IN4,
        RF_BRICK_MONITOR_IN5,    RF_BRICK_PN7_5V_M2 = RF_BRICK_MONITOR_IN5,
        RF_BRICK_MONITOR_IN6,    RF_BRICK_PN7_5V_M3 = RF_BRICK_MONITOR_IN6,
        RF_BRICK_MONITOR_MUX,    RF_BRICK_PN7_5V_M4 = RF_BRICK_MONITOR_MUX,
        RF_BRICK_ADC_TEMP,
        RF_BRICK_BOARD_TEMP,
        RF_BRICK_MONITOR_NUM
    };

    typedef EnumS<RF_BRICK_MONITOR> RFBrickMonitorS;


    // mux module mode
    enum RF_MUX_MODE
    {
        RF_MUX_ISOLATED,
        RF_MUX_INPUT_A,
        RF_MUX_INPUT_B,
        RF_MUX_2TONE,
        RF_MUX_OTHER_BRICK,
        RF_MUX_LO_MUX,
        RF_MUX_OTHER_MUX,
        RF_MUX_HMM,
        RF_MUX_TERM,
        RF_MUX_BYPASS,
        RF_MUX_SPLIT_PATH,
        RF_MUX_MUX_PATH,
        RF_MUX_MODE_NUM
    };

    typedef EnumS<RF_MUX_MODE> RFMuxModeS;


    // mux switches
    enum RF_MUX_SWITCH
    {
        RF_MUX_U11,
        RF_MUX_U12,
        RF_MUX_U15,
        RF_MUX_U16,
        RF_MUX_U25,
        RF_MUX_U26,
        RF_MUX_U28,
        RF_MUX_U29,
        RF_MUX_U30,
        RF_MUX_U31,
        RF_MUX_U33,
        RF_MUX_U34,
        RF_MUX_U35,
        RF_MUX_U36,
        RF_MUX_U38,
        RF_MUX_U39,
        RF_MUX_U40,
        RF_MUX_U41,
        RF_MUX_U43,
        RF_MUX_U44,
        RF_MUX_SW_NUM,
        RF_MUX_U46
    };

    // mux module monitor
    enum RF_MUX_MONITOR
    {
        RF_MUX_DETECTOR_1,
        RF_MUX_DETECTOR_2,     RF_MUX_P5V_AMP_U37 = RF_MUX_DETECTOR_2,   RF_MUX_AMP2_P11V = RF_MUX_DETECTOR_2,
        RF_MUX_TEMP_1,
        RF_MUX_TEMP_2,
        RF_MUX_P3_3V_B1,       RF_MUX_AMP1_P11V =  RF_MUX_P3_3V_B1,
        RF_MUX_P3_3V_B2,
        RF_MUX_P3_3V_B3,
        RF_MUX_P10V,
        RF_MUX_MONITOR_NUM,
        RF_MUX_VDD_AMP1,
        RF_MUX_VDD_AMP2,
        RF_MUX_HUMIDITY_1,
        RF_MUX_HUMIDITY_2
    };

    typedef EnumS<RF_MUX_MONITOR> RFMuxMonitorS;

    // port module monitor
    enum RF_PORT_MONITOR
    {
        // DRAGONRF            RAVEN
        RF_PORT_DETECTOR_1,    /* SAME */
        RF_PORT_DETECTOR_2,
        RF_PORT_DETECTOR_3,
        RF_PORT_DETECTOR_4,    /* SAME */
        RF_PORT_DETECTOR_5,    /* SAME */
        RF_PORT_VDD_PA_I,      RF_PORT_IF_AMP1_U88 = RF_PORT_VDD_PA_I,
        RF_PORT_VDD_LO,        RF_PORT_LO_AMP2_U99 = RF_PORT_VDD_LO,
        RF_PORT_TEMP_1,        /* SAME */
        RF_PORT_TEMP_2,        RF_PORT_VDD_AMP2 = RF_PORT_TEMP_2,
        RF_PORT_TEMP_3,
        RF_PORT_TEMP_4,        /* SAME */
        RF_PORT_TEMP_5,        /* SAME */
        RF_PORT_P10V_LNA,      RF_PORT_LO_AMP1_U91 = RF_PORT_P10V_LNA,
        RF_PORT_P10V_IF,       RF_PORT_IF_AMP2_U89 = RF_PORT_P10V_IF,
        RF_PORT_P2_75V,        RF_PORT_P2_7V = RF_PORT_P2_75V,
        RF_PORT_P5V,           /* SAME */
        RF_PORT_P10V_LO,       RF_PORT_VDD_U93 = RF_PORT_P10V_LO,
        RF_PORT_P3_3V_B2,
        RF_PORT_P3_3V_B3,
        RF_PORT_P3_3V_B4,
        RF_PORT_ANA_TEMP_LNA,  /* SAME */
        RF_PORT_VDD_PA_V,      RF_PORT_P7V_IF_AMP1_U88 = RF_PORT_VDD_PA_V,
        RF_PORT_MONITOR_NUM
    };

    typedef EnumS<RF_PORT_MONITOR> RFPortMonitorS;

    inline RF_PORT_MONITOR&operator++(RF_PORT_MONITOR& c) {return c = RF_PORT_MONITOR(c + 1);}

    // port module switches
    enum RF_PORT_SWITCH
    {
        RF_PORT_U1,
        RF_PORT_U2,
        RF_PORT_U4,
        RF_PORT_U5,
        RF_PORT_U7,
        RF_PORT_U8,
        RF_PORT_U9,
        RF_PORT_U10,
        RF_PORT_U11,
        RF_PORT_U12,
        RF_PORT_U13,
        RF_PORT_U14,
        RF_PORT_U19,
        RF_PORT_U20,
        RF_PORT_U25,
        RF_PORT_U26,
        RF_PORT_U27,
        RF_PORT_U29,
        RF_PORT_U30,
        RF_PORT_U31,
        RF_PORT_U32,
        RF_PORT_U34,
        RF_PORT_U35,
        RF_PORT_U37,
        RF_PORT_U39,
        RF_PORT_U40,
        RF_PORT_U42,
        RF_PORT_U43,
        RF_PORT_U44,
        RF_PORT_U45,
        RF_PORT_U47,
        RF_PORT_U48,
        RF_PORT_U49,
        RF_PORT_U50,
        RF_PORT_U52,
        RF_PORT_U53,
        RF_PORT_U54,
        RF_PORT_U55,
        RF_PORT_U56,
        RF_PORT_U57,
        RF_PORT_U59,
        RF_PORT_U60,
        RF_PORT_U61,
        RF_PORT_U62,
        RF_PORT_U63,
        RF_PORT_U67,
        RF_PORT_U70,
        RF_PORT_U71,
        RF_PORT_U73,
        RF_PORT_U87,
        RF_PORT_U88,
        RF_PORT_U89,
        RF_PORT_U90,
        RF_PORT_U91,
        RF_PORT_U92,
        RF_PORT_U93,
        RF_PORT_U100,
        RF_PORT_U104,
        RF_PORT_U119,
        RF_PORT_U120,
        RF_PORT_SW_NUM,
        RF_PORT_U16,
        RF_PORT_U21,
        RF_PORT_U22,
        RF_PORT_U23,
        RF_PORT_U24
    };


    // port module digital potentiometers
    enum RF_PORT_DIG_POT
    {
        RF_PORT_DIG_POT_1_CH_1,
        RF_PORT_DIG_POT_1_CH_2,
        RF_PORT_DIG_POT_2_CH_1,
        RF_PORT_DIG_POT_2_CH_2
    };

    typedef EnumS<RF_PORT_DIG_POT> RFPortDigPotS;

    // HMM switches
    enum RF_HMM_SWITCH
    {
        RF_HMM_P2_SWA_V2,
        RF_HMM_P2_SWA_V1,
        RF_HMM_P2_SWB_V2,
        RF_HMM_P2_SWB_V1,
        RF_HMM_P1_SWA_V2,
        RF_HMM_P1_SWA_V1,
        RF_HMM_P1_SWB_V2,
        RF_HMM_P1_SWB_V1,
        RF_HMM_SW_NUM
    };
    typedef EnumS<RF_HMM_SWITCH> RFHmmSwitchS;

    // HMM monitor
    enum RF_HMM_MONITOR
    {
        RF_HMM_7_0V_CH1_PWR,
        RF_HMM_7_0V_CH2_PWR,
        RF_HMM_UNUSED,
        RF_HMM_RF_VOUT_CH1,
        RF_HMM_RF_VOUT_CH2,
        RF_HMM_LO_MON_CH1,
        RF_HMM_LO_MON_CH2,
        RF_HMM_2_7V_CH2_PWR,
        RF_HMM_5_0V_PWR,
        RF_HMM_3_0V_CH1_PWR,
        RF_HMM_3_3V_CH1_PWR,
        RF_HMM_CH1_TEMP,
        RF_HMM_CH2_TEMP,
        RF_HMM_LNA_TEMP,
        RF_HMM_MONITOR_NUM
    };
    typedef EnumS<RF_HMM_MONITOR> RFHmmMonitorS;
    inline RF_HMM_MONITOR&operator++(RF_HMM_MONITOR& c) {return c = RF_HMM_MONITOR(c + 1);}

    // HMM digital potentiometers
    enum RF_HMM_DIG_POT
    {
        RF_HMM_DIG_POT_1_CH_1,
        RF_HMM_DIG_POT_1_CH_2,
        RF_HMM_DIG_POT_2_CH_1,
        RF_HMM_DIG_POT_2_CH_2
    };

    typedef EnumS<RF_HMM_DIG_POT> RFHmmDigPotS;

    // RF generator commands
    enum RF_GENERATOR_COMMAND
    {
        RF_GENERATOR_EVENT_COUNTER,
        RF_GENERATOR_EXTERNAL_REFERENCE,
        RF_GENERATOR_EXTERNAL_REFERENCE_FREQUENCY,
        RF_GENERATOR_EXTERNAL_REF_OUTPUT_FREQUENCY,
        RF_GENERATOR_FAST_SETTINGS,
        RF_GENERATOR_FAST_SYNC,
        RF_GENERATOR_FREQUENCY,
        RF_GENERATOR_FREQUENCY_AND_LEVEL,
        RF_GENERATOR_ID,
        RF_GENERATOR_INTERNAL_REFERENCE,
        RF_GENERATOR_LEVEL,
        RF_GENERATOR_MODULATION_OFF,
        RF_GENERATOR_MODULATION_ON,
        RF_GENERATOR_OPERATION_COMPLETE,
        RF_GENERATOR_OPTIONS_ID,
        RF_GENERATOR_OUTPUT_OFF,
        RF_GENERATOR_OUTPUT_ON,
        RF_GENERATOR_REFERENCE,
        RF_GENERATOR_RESET,
        RF_GENERATOR_SELF_TEST,
        RF_GENERATOR_SELF_TEST_RESULT,
        RF_GENERATOR_SELF_TEST_START,
        RF_GENERATOR_SYSTEM_ERROR_ALL,
        RF_GENERATOR_SYSTEM_ERROR_STATIC,
        RF_GENERATOR_TRIGGER_MODE,
        RF_GENERATOR_ALC_MODE,
        RF_GENERATOR_EXTERNAL_REFERENCE_OUTPUT,
        RF_GENERATOR_COMMAND_NUM
    };

    typedef EnumS<RF_GENERATOR_COMMAND> RFGeneratorCommandS;


    // debug
    enum RF_DEBUG
    {
        RF_DEBUG_OFF = 0x0,
        RF_DEBUG_TRACE = 0x1,
        RF_DEBUG_HARDWARE = 0x2,
        RF_DEBUG_INFO = 0x4,
        RF_DEBUG_REGISTERS = 0x8,
        RF_DEBUG_GENERATORS = 0x10,
        RF_DEBUG_AUTOCAL = 0x20,
        RF_DEBUG_FILE = 0x40,
        RF_DEBUG_DUMP = 0x80,
        RF_DEBUG_MODULE = 0x100,
        RF_DEBUG_TIME = 0x200
    };

    typedef EnumS<RF_DEBUG> RFDebugS;


    /* -------------------------------------------------------------
    // Following for RFNH
    -------------------------------------------------------------- */

    enum RF_NH_SOURCE_FILTER
    {
        //Following bit definitions as defined for Source Register 0x11
        RF_Q_FILTER_WE = 0x200,
        RF_Q_FILTER_BIT = 0x100,
        //
        RF_I_FILTER_WE = 0x02,
        RF_I_FILTER_BIT = 0x01,

        //
        RF_Q_FILTER_BYPASS = RF_Q_FILTER_WE,
        RF_Q_FILTER_50MHZ_LP = RF_Q_FILTER_WE + RF_Q_FILTER_BIT,
        RF_Q_FILTER_ISOLATION = RF_Q_FILTER_50MHZ_LP,

        RF_I_FILTER_BYPASS = RF_I_FILTER_WE,
        RF_I_FILTER_50MHZ_LP = RF_I_FILTER_WE + RF_I_FILTER_BIT,
        RF_I_FILTER_ISOLATION = RF_I_FILTER_50MHZ_LP,
    };

    typedef EnumS<RF_NH_SOURCE_FILTER> RFNHSourceFilterS;


    enum RF_NH_SRC_DSA_SEL
    {
        SRC_1 = 0x1,
        SRC_2 = 0x2,
        SRC_BOTH = 0x3
    };
    typedef EnumS<RF_NH_SRC_DSA_SEL>RFNHSrcDsaSelS;

    enum RF_NH_RECV_DSA_SEL
    {
        RX_DSA,
        IF_DSA,
        SRC_DSA
    };

    typedef EnumS<RF_NH_RECV_DSA_SEL>RFNHRecvDsaS;

    enum RF_NH_SYNTH_PATH
    {
        RF_SYNTH_SRC = 0x10000,
        RF_SYNTH_MEAS = 0x20000,
        RF_SYNTH_SRC_S15_WE = RF_SYNTH_SRC | 0x8000,
        RF_SYNTH_SRC_S14_WE = RF_SYNTH_SRC | 0x2000,
        RF_SYNTH_SRC_S13_WE = RF_SYNTH_SRC | 0x0800,
        RF_SYNTH_SRC_S12_WE = RF_SYNTH_SRC | 0x0200,
        RF_SYNTH_SRC_S11_WE = RF_SYNTH_SRC | 0x0080,
        RF_SYNTH_SRC_S10_WE = RF_SYNTH_SRC | 0x0020,
        RF_SYNTH_SRC_S9_WE = RF_SYNTH_SRC | 0x0008,
        RF_SYNTH_SRC_S8_WE = RF_SYNTH_SRC | 0x0002,

        RF_SYNTH_SRC_ALL_WE = RF_SYNTH_SRC_S8_WE | RF_SYNTH_SRC_S9_WE | RF_SYNTH_SRC_S10_WE |
        RF_SYNTH_SRC_S11_WE | RF_SYNTH_SRC_S12_WE | RF_SYNTH_SRC_S13_WE,

        RF_SYNTH_SRC_S15_EN = 0x4000,
        RF_SYNTH_SRC_S14_EN = 0x1000,
        RF_SYNTH_SRC_S13_EN = 0x0400,
        RF_SYNTH_SRC_S12_EN = 0x0100,
        RF_SYNTH_SRC_S11_EN = 0x0040,
        RF_SYNTH_SRC_S10_EN = 0x0010,
        RF_SYNTH_SRC_S9_EN = 0x0004,
        RF_SYNTH_SRC_S8_EN = 0x0001,

        RF_SYNTH_SRC_PATH_1 = RF_SYNTH_SRC_ALL_WE | RF_SYNTH_SRC_S10_EN,
        RF_SYNTH_SRC_PATH_2 = RF_SYNTH_SRC_ALL_WE | RF_SYNTH_SRC_S10_EN | RF_SYNTH_SRC_S11_EN | RF_SYNTH_SRC_S13_EN,
        RF_SYNTH_SRC_PATH_3 = RF_SYNTH_SRC_ALL_WE | RF_SYNTH_SRC_S11_EN | RF_SYNTH_SRC_S12_EN | RF_SYNTH_SRC_S13_EN,
        RF_SYNTH_SRC_PATH_4 = RF_SYNTH_SRC_ALL_WE | RF_SYNTH_SRC_S8_EN | RF_SYNTH_SRC_S9_EN,
        RF_SYNTH_SRC_PATH_5 = RF_SYNTH_SRC_S14_WE | RF_SYNTH_SRC_S15_WE,
        RF_SYNTH_SRC_PATH_6 = RF_SYNTH_SRC_S14_WE | RF_SYNTH_SRC_S15_WE | RF_SYNTH_SRC_S14_EN | RF_SYNTH_SRC_S15_EN,

        RF_SYNTH_MEAS_S17_WE = RF_SYNTH_MEAS | 0x0008,
        RF_SYNTH_MEAS_S16_WE = RF_SYNTH_MEAS | 0x0002,

        RF_SYNTH_MEAS_S17_EN = 0x0004,
        RF_SYNTH_MEAS_S16_EN = 0x0001,

        RF_SYNTH_MEAS_PATH_1 = RF_SYNTH_MEAS_S17_WE | RF_SYNTH_MEAS_S16_WE | RF_SYNTH_MEAS_S17_EN | RF_SYNTH_MEAS_S16_EN,
        RF_SYNTH_MEAS_PATH_2 = RF_SYNTH_MEAS_S17_WE | RF_SYNTH_MEAS_S16_WE,

        RF_SYNTH_SRC_PATH_DOUBLE    = RF_SYNTH_SRC_PATH_5,
        RF_SYNTH_SRC_PATH_THRU      = RF_SYNTH_SRC_PATH_6,

        RF_SYNTH_SRC_FILT_LOW_PATH_THRU       = RF_SYNTH_SRC_PATH_1 | RF_SYNTH_SRC_PATH_6,
        RF_SYNTH_SRC_FILT_LOW_MID_PATH_THRU   = RF_SYNTH_SRC_PATH_2 | RF_SYNTH_SRC_PATH_6,
        RF_SYNTH_SRC_FILT_MID_HI_PATH_THRU    = RF_SYNTH_SRC_PATH_3 | RF_SYNTH_SRC_PATH_6,
        RF_SYNTH_SRC_FILT_HI_PATH_THRU        = RF_SYNTH_SRC_ALL_WE | RF_SYNTH_SRC_S12_EN | RF_SYNTH_SRC_PATH_6,
        RF_SYNTH_SRC_FILT_THRU_PATH_THRU      = RF_SYNTH_SRC_PATH_4 | RF_SYNTH_SRC_PATH_6,

        RF_SYNTH_SRC_FILT_LOW_PATH_DOUBLE       = RF_SYNTH_SRC_PATH_1 | RF_SYNTH_SRC_PATH_5,
        RF_SYNTH_SRC_FILT_LOW_MID_PATH_DOUBLE   = RF_SYNTH_SRC_PATH_2 | RF_SYNTH_SRC_PATH_5,
        RF_SYNTH_SRC_FILT_MID_HI_PATH_DOUBLE    = RF_SYNTH_SRC_PATH_3 | RF_SYNTH_SRC_PATH_5,
        RF_SYNTH_SRC_FILT_HI_PATH_DOUBLE        = RF_SYNTH_SRC_ALL_WE | RF_SYNTH_SRC_S12_EN | RF_SYNTH_SRC_PATH_5,
        RF_SYNTH_SRC_FILT_THRU_PATH_DOUBLE      = RF_SYNTH_SRC_PATH_4 | RF_SYNTH_SRC_PATH_5,

    };
    typedef EnumS<RF_NH_SYNTH_PATH> RFNHSynthPathS;


    enum RF_NH_DIG_PATH
    {

        CONN_BB_CAL, //Connect BB input to cal dac and thru to ADC

        CONN_IF, //Connect: ADC to IF, OFFSET ckt to Gnd, BB input to GND, ADCn to Cal dac
        //disconnect; BB input,, and ADCn gnd relay


        CONN_BB_GAIN_1_55_HIZ, //connect ADC thru to BB input, disconnect IF and or cal inputs
        CONN_BB_GAIN_1_55_LOZ, //50 ohms,
        CONN_BB_GAIN_4_HIZ,
        CONN_BB_GAIN_4_LOZ,
        CONN_BB_GAIN_16_HIZ,
        CONN_BB_GAIN_16_LOZ,

        //Above connections all connect  Offset to CONN_OFFSET_INTERNAL_GND
        //Can switch betweeen DUT and GND with connections below
        //They do not affect any other connections within the DIG
        CONN_OFFSET_DUT,
        CONN_OFFSET_INTERNAL_GND,

    };
    typedef EnumS<RF_NH_DIG_PATH>RFNHDigPathS;

    enum RF_NH_DIG_BB_GAIN
    {
        NH_BB_GAIN_1P55,
        NH_BB_GAIN_4,
        NH_BB_GAIN_16
    };
    typedef EnumS<RF_NH_DIG_BB_GAIN>RFNHDigBBGainS;

    enum RF_NH_DIG_BB_Z
    {
        NH_BB_HIZ,
        NH_BB_LOZ
    };
    typedef EnumS<RF_NH_DIG_BB_Z>RFNHDigBBImpedanceS;

    enum RF_NH_BB_OFFSET
    {
        NH_BB_GND,
        NH_BB_DUT,
        NH_BB_INTERNAL
    };
    typedef EnumS<RF_NH_BB_OFFSET>RFNHDigBBOffsetS;


    enum RF_NH_AWG_PATH
    {
        OUTPUT_TO_BB,
        OUTPUT_TO_SRC_MOD,
        OUTPUT_TO_CAL
    };
    typedef EnumS<RF_NH_AWG_PATH>RFNHAwgPathS;

    enum RF_NH_AWG_DAC_SEL
    {
        I_DAC,
        Q_DAC,
        I_CORR_DAC,
        Q_CORR_DAC,
        IQ_DAC,        //Only valid for Upconversion
        IQ_CORR_DAC,   //Only valid for Upconversion
        IQ_BOTH_DACS,  //Only valid for Upconversion
    };

    typedef EnumS<RF_NH_AWG_DAC_SEL>RFNHAwgDacS;

    enum RF_NH_DIG_DEVICE
    {
        DIG_2704_DAC,
        DIG_9912_DDS,
        DIG_9255_ADC
    };
    typedef EnumS<RF_NH_DIG_DEVICE>RFNHDigDeviceS;

#ifdef BOB_DMA
    enum RF_NH_DEBUG_CMD
    {
        DO_DMA,
        LOAD_AWG_WAVEFORM,
        WRITE32_DIG_MEMORY,
        READ32_DIG_MEMORY
    };
    typedef EnumS<RF_NH_DEBUG_CMD>RFNHDebugS;
#endif
    enum RF_NH_RECV_ADC_SEL
    {
        RMS,
        P7V,
        P5V,
        VTEMP
    };
    typedef EnumS<RF_NH_RECV_ADC_SEL>RFNHRecvAdcS;

    enum RF_NH_SRC_ADC_SEL
    {
        IQ_LG_DET = 0,
        P8V_LNA1,
        P8V_LNA2,
        LG_DET_TEMP,
        IQ_CM,
        P3_3V,
        P5V_IQ_DIV2,
        P5V_PA2
    };
    typedef EnumS<RF_NH_SRC_ADC_SEL>RFNHSrcAdcS;

    enum RF_NH_SYNTH_ADC_SEL
    {
        DET_TS = 0,
        DET_RFS,
        LCKD_S,
        LCKD_M,
        DET_TL,
        DET_RFL,
        GND_ADC,
        P7_LAN1 = 0x10,
        P7_LAN2,
        P7_LAN3,
        P7_LAN4,
        P7_LAN5,
        P7_LAN6,
        P7_LAN8,
        GND_MUX1,
        P5VA = 0x20,
        P3V3A,
        P2V3A,
        P8VA,
        GND_MUX2_A,
        GND_MUX2_B,
        DET_RFM = GND_MUX2_B,
        VT_1074 = DET_RFM + 1,
        GND_MUX2_C,
        DET_TM = GND_MUX2_C
    };
    typedef EnumS<RF_NH_SYNTH_ADC_SEL>RFNHSynthAdcS;

    enum RF_NH_AWG_ADC_SEL
    {
        I_DAC_DC_OUT = 0,
        Q_DAC_DC_OUT,
        IQ_DAC_3V,
        IQ_DAC_1P8V_ANLG,
        IQ_DAC_1P8V_DIG,
        CORR_DAC_3V,
        CORR_DAC_1P8V_ANLG,
        CORR_DAC_1P8V_DIG
    };
    typedef EnumS<RF_NH_AWG_ADC_SEL>RFNHAwgAdcS;

    enum RF_NH_AWG_MODE
    {
        NORMAL,
        DC,
        UPCONVERSION
    };
    typedef EnumS<RF_NH_AWG_MODE>RFNHAwgModeS;

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // CLASS UTL_RFDIAG
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class UTL_RFDIAG : public UTL_RF
    {
    public:

        // constructor
        UTL_RFDIAG()
        {
        }


        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // configuration
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // sets the current RF system
        static void SetRFSystem(const RF_SYSTEM system);

        // returns the # of bricks in the system (1-2)
        static UnsignedS GetNumBricks();
        
        // returns the # of modules detected in an RF brick
        static UnsignedS GetNumModules(const RF_BRICK brickNumber);

        // returns the # of source generators in the system (1-4)
        static UnsignedS GetNumGenerators();

        // returns the # of generator options in the system (1-2)
        static UnsignedS GetNumGeneratorOptions();

        // returns the # of digitizers in the system (1-4)
        static UnsignedS GetNumAWGs();

        // returns the slot number for the awg
        static IntS GetAWGSlot(const UnsignedS awgNumber);

        // returns the # of digitizers in the system (1-4)
        static UnsignedS GetNumDIGs();

        // returns the slot number for the dig
        static UnsignedS GetDIGSlot(const UnsignedS digNumber);

        // returns BoolS(true) if LO Generator exists
        static BoolS IsLoGeneratorPresent();

        // returns the slot number for the brick
        static UnsignedS GetBrickSlot(const RF_BRICK brickNumber);

        // returns true if Hummingbird in the system
        static BoolS IsHummingbird();

        //returns the brick based on the passed pin
        static RF_BRICK GetBrick (PinM pin);

        //returns the port module of the passed pin
        static RF_MODULE GetPortModule(PinM pin);

        //returns the mux module # of the passed pin (NOT the mux port output, just the mux board number)
        static RF_MODULE GetMuxModule (PinM pin);

        //returns Port Module Port (which out port of the port module, RF_PORT_1...RF_PORT..4)
        static RF_PORT GetPortModuleOutPort (PinM pin);
        
        //returns the maximum allowed source frequency in the system
        static FloatS GetMaxSourceFrequency ();

        //returns the version of the RF system (RD6, 8, 12, 18 for Reddragon)
        static UnsignedS GetRFSystemVersion();

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // setups
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // special version with generator option
        static void DefineSetup(const StringS& Setup, const PinML& Pins, const RFSetupModeS& SetupMode, const RFResourceModeS& ResourceMode, const UnsignedS& ResourceOption);

        // returns the generator IDs for the given pins and tone
        static RFGeneratorM1D GetGeneratorID(const PinML& Pins, const RFToneS& Tone = RF_TONE_1);

        // returns the awg pins for the given rf pins
        static PinML GetAWGPins(const PinML& Pins, const RF_MODULATION_MODE mode = RF_MODULATION_I_Q, const RF_TONE tone = RF_TONE_BOTH);

        // returns the digitizer pins for the given rf pins
        static PinML GetDIGPins(const PinML& Pins);

        // returns true where digitizer system coax is used (false for user coax)
        static BoolM1D GetDIGSystemCoax(const PinML& Pins);

        // returns the setup reolve status
        static BoolS GetSetupResolved();


        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // generators
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // send command
        static void SendGeneratorCommand(const RF_GENERATOR Generator, const RF_GENERATOR_COMMAND Command, FloatS1D& Parameters = UTL_VOID);
        static void SendGeneratorCommand(const RF_GENERATOR Generator, StringS& Command);

        // read response
        static StringS ReadGeneratorResponse(const RF_GENERATOR Generator);

        // returns the minimum frequency
        static FloatS GetGeneratorMinFrequency(const RF_GENERATOR Generator);

        // returns the maximum frequency
        static FloatS GetGeneratorMaxFrequency(const RF_GENERATOR Generator);

        // returns the minimum level
        static FloatS GetGeneratorMinLevel(const RF_GENERATOR Generator);

        // returns the maximum level
        static FloatS GetGeneratorMaxLevel(const RF_GENERATOR Generator);


        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // source
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // establishes a specific source path and generator level
        static void SetSource(const PinML& Pins, const RFSrcPathS& Path, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2 = UTL_VOID, const FloatM& Frequency2 = UTL_VOID);
        static void SetSource(const PinML& Pins, const RFSrcPathS& Path, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2 = UTL_VOID, const FloatM1D& Frequency2 = UTL_VOID);
        static void SetSource(const PinML& Pins, const RFSrcPathS& Path, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const FloatS& MaxLevel);
        static void SetSource(const PinML& Pins, const RFSrcPathS& Path, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const FloatS& MaxLevel);

        // version that returns BoolS determining if Calfactor Interpolation was used
        static void SetSource(const PinML& Pins, const RFSrcPathS& Path, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const FloatS& MaxLevel, const RFPerformanceS& Performance, BoolS& CheckForInterpolation);
        static void SetSource(const PinML& Pins, const RFSrcPathS& Path, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const FloatS& MaxLevel, const RFPerformanceS& Performance, BoolS& CheckForInterpolation);

        //
        static BoolS SetSourceMux(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& Frequency, const FloatS& Level, const RFMuxModeS& Mode);
        static BoolS SetSourceMux(const UnsignedS& Brick, const UnsignedS& Module, const FloatS1D& Frequencies, const FloatS1D& Levels, const RFMuxModeS& Mode = RF_MUX_2TONE);

        //
        static BoolS SetSourcePort(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& Frequency, const FloatS& Level, const RFPortSrcModeS& Mode);

        // returns current source path
        static RFSrcPathM1D GetSourcePath(const PinML& Pins);

        // returns absolute max level for path and frequency
        static FloatS GetSourceMaxLevel(const RF_SRC_PATH& Path, const FloatS& Frequency);

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // measure
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // establishes a specific measure path
        static void SetMeasureUser(const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& LOOffset,
                                   const RFFilterTypeS& FilterType, const FloatM& FilterFrequency, const FloatM& DiplexerFrequency, const RFIFPathS& if_path = RF_IF_PATH_AUTO,
                                   const UnsignedS& Harmonic = 1);
        static void SetMeasureUser(const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset,
                                   const RFFilterTypeS& FilterType, const FloatM1D& FilterFrequency, const FloatM1D& DiplexerFrequency, const RFIFPathS& if_path = RF_IF_PATH_AUTO,
                                   const UnsignedS& Harmonic = 1);
        
        //version with pass in Performance Mode
        static void SetMeasureUser(const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& LOOffset,
                                   const RFFilterTypeS& FilterType, const FloatM& FilterFrequency, const FloatM& DiplexerFrequency, const RFIFPathS& if_path ,
                                   const UnsignedS& Harmonic , const RFPerformanceS& Performance);
        static void SetMeasureUser(const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset,
                                   const RFFilterTypeS& FilterType, const FloatM1D& FilterFrequency, const FloatM1D& DiplexerFrequency, const RFIFPathS& if_path,
                                   const UnsignedS& Harmonic, const RFPerformanceS& Performance);
                                   
        //version with pass in Performance Mode and CheckForInterpolation
        static void SetMeasureUser(const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& LOOffset,
                                   const RFFilterTypeS& FilterType, const FloatM& FilterFrequency, const FloatM& DiplexerFrequency, const RFIFPathS& if_path ,
                                   const UnsignedS& Harmonic , const RFPerformanceS& Performance, BoolS& CheckForInterpolation);
        static void SetMeasureUser(const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset,
                                   const RFFilterTypeS& FilterType, const FloatM1D& FilterFrequency, const FloatM1D& DiplexerFrequency, const RFIFPathS& if_path,
                                   const UnsignedS& Harmonic, const RFPerformanceS& Performance, BoolS& CheckForInterpolation); 
        
        //setup a 1 port vector measure. Allows the receive path to optionally be forced.   
        static void SetMeasure1PortVector (const PinML& Pins, const RFRcvPathS& Path, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages = 1);
        
        static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const RFRcvPathS& Path1, const RFRcvPathS& Path2, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages);
        static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const RFRcvPathS& Path1, const RFRcvPathS& Path2, const FloatM& Level, const FloatS& DUTGain, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages);
        
        static void SetMeasure1PortSwept (const PinML& Pins, const RFRcvPathS& Path, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages);
        
        static void SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const RFRcvPathS& Path1, const RFRcvPathS& Path2, const FloatM& Level, const FloatS& DUTGain, 
								   const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, 
								   const UnsignedS& Averages, const FloatS& Wait);
        
        // setups digitizer
        static void SetDigitizer(const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency,
                                 const RFPrecisionS& Precision, const UnsignedS& Loops, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const BoolS& LowSampling, const FloatS& Carrier,
                                 const RFFrequencyTypeS& FrequencyType, const FloatS& Frequency, const BoolS& SyncDDC, const BoolS& UTPSync, const DSPConverterSelectionS& ConverterSelection);

        static void SetDigitizer(const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency,
                                 const RFPrecisionS& Precision, const UnsignedS& Loops, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const BoolS& LowSampling, const FloatS& Carrier,
                                 const RFFrequencyTypeS& FrequencyType, const FloatS& Frequency, const BoolS& SyncDDC, const BoolS& UTPSync, const DSPConverterSelectionS& ConverterSelection,
                                 const DSPSyncModeS& SyncMode);

        // sets up the Lo generator to a given frequency and level at one given port module
        static BoolS SetLO(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& Frequency, const FloatS& Level, const RFPortSrcModeS& Mode);

        // sets Set Digitizer Lo Frequency
        static void SetDigitizerLOFrequency(const PinML& Pins, const FloatM1D& loFrequency);

        // returns the measure max level for the given path and frequency
        static FloatS GetMeasureMaxLevel(const RF_RCV_PATH& Path, const FloatS& Frequency, const BoolS& useDetector = false);
        
        //returns the measure max frequency for the given source
        static FloatS GetMaxMeasureFrequency();

        // connect internal trigger
        static void ConnectTrigger(const PinML& Pins);

        // connect external trigger
        static void ConnectTrigger(const PinML& Pins, const IntM& SyncLine);

        // generate internal trigger
        static void GenerateTrigger(const PinML& Pins);
        
        // wait for trigger to finish and return capture status
        static BoolM1D CaptureStatus(const PinML& Pins, const UnsignedS numTriggersSent, const UnsignedS numTriggersExp, const FloatS captureTimePerTrigger );

        // return time required for trigger capture to finish
        static FloatS GetMaxCaptureTimePerTrigger(const PinML &Pins, const BoolS isDdc, const BoolS isUtpSync, const UnsignedS samples, const IntS averages, const FloatS effectiveSampleRate);

        // return power average for noise measurements
        static FloatM PowerAverage(const FloatM1D& TimeDomain, const UnsignedS& Averages);

        // Calls the BuildSweptMeasureFrequencyPlan in the driver which sets up how swept allocates sweeps.
        static void BuildSweptMeasureFrequencyPlan(const FloatS& startFreq, const FloatS& stopFreq, const FloatS& freqStep);
        
        // Get the DDC and SWG tuning words for a single frequency in the swept S-Parameter Freq Plan
        static void GetSweptMeasureTuningWords(const UnsignedS FreqIndex, unsigned long long& SWGTuningWord, unsigned long long& DDCTuningWord);

        // returns current measure path
        static RFRcvPathM1D GetMeasurePath(const PinML& Pins);

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // brick control
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Parameters:
        // Brick is a number from 1 to 4, representing slots 228 to 231.
        // Address is a number from 1 to 5.
        // Monitor is a value from enum RF_BRICK_MONITOR defined above.
        // Input is a number from 1 to 4 representing U53 to U56.
        // Output is a number from 1 to 4 representing U57 to U60.
        // Gain is a true or false value.
        // Port is a number 1  for SYS COAX outputs or 2 for LOG AMP / USER COAX outputs.
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // IsBrickValid - Returns true if brick is present.
        static BoolS IsBrickValid(const UnsignedS& Brick);

        // GetFPGARevision - Returns the brick FPGA revision.
        static UnsignedS GetFPGARevision(const UnsignedS& Brick);

        // writes the given value to the given brick register address (same as WriteRegister()).
        // Where, Brick = BRICK_1, BRICK_2
        //        Address = register address you need to write (taking into account port module and register)
        static void WriteTestRegister(const UnsignedS& Brick, const UnsignedS& Address, const UnsignedS& Value);

        // returns the value read from the given brick register address (same as ReadRegister()).
        // Where, Brick = BRICK_1, BRICK_2
        //        Address = register address you need to read (taking into account port module and register)
        static UnsignedS ReadTestRegister(const UnsignedS& Brick, const UnsignedS& Address, UnsignedS SimValue=0);

        // writes the given value to the given brick register address (same as WriteTestRegister()).
        // Where, Brick = BRICK_1, BRICK_2
        //        Address = register address you need to write (taking into account port module and register)
        static void WriteRegister(const UnsignedS& Brick, const UnsignedS& Address, const UnsignedS& Value);

        // returns the value read from the given brick register address (same as ReadTestRegister()).
        // Where, Brick = BRICK_1, BRICK_2
        //        Address = register address you need to read (taking into account port module and register)
        static UnsignedS ReadRegister(const UnsignedS& Brick, const UnsignedS& Address, UnsignedS SimValue=0);

        // ReadBrickMonitor - Returns voltage in V or current in A according to the selection made. See enum RF_BRICK_MONITOR for options.
        static FloatS ReadBrickMonitor(const UnsignedS& Brick, const RFBrickMonitorS& Monitor);

        // ProbeTestModule - Performs a full initialization of all modules after power down.
        static UnsignedS ProbeTestModule();

        // SetIFMatrix - Setups the IF matrix based on input mux # (1-4), output mux # (1-4), gain mode (true or false) and port # (1-2)
        static void SetIFMatrix(const UnsignedS& Brick, const UnsignedS& Input, const UnsignedS& Output, const BoolS& Gain, const UnsignedS& Port);

        // SetIFMatrixInput - Setups the IF matrix input section based on input mux # (1-4), output mux # (1-4)
        static void SetIFMatrixInput(const UnsignedS& Brick, const UnsignedS& Input, const UnsignedS& Output);

        // SetIFMatrixOutput - Setups the IF matrix output section gain mode (true or false) and port # (1-2)
        static void SetIFMatrixOutput(const UnsignedS& Brick, const UnsignedS& Input, const UnsignedS& Output);

        // SetIFMatrixOutputGain - Setups the gain stage of the IF matrix by mux output # (1-4) and gain (true or false)
        static void SetIFMatrixOutputGain(const UnsignedS& Brick, const UnsignedS& Output, const BoolS& Gain);

        // ConnectIFMatrixOutput - Connects the output ports of the IF matrix by mux output # (1-4) and port # (1-2)
        static void ConnectIFMatrixOutput(const UnsignedS& Brick, const UnsignedS& Output, const UnsignedS& Port);

        // ConnectIFMatrixOutput - Disconnects all the output ports of the IF matrix by mux output # (1-4)
        static void DisconnectIFMatrixOutput(const UnsignedS& Brick, const UnsignedS& Output);

        // GetIFMatrixOutput - Disconnects all the output ports of the IF matrix by mux output # (1-4)
        static UnsignedS GetIFMatrixOutput(const UnsignedS& Brick, const UnsignedS& Input);

        // GetIFMatrixOutput - Disconnects all the output ports of the IF matrix by mux output # (1-4)
        static BoolS GetIFMatrixOutputGain(const UnsignedS& Brick, const UnsignedS& Input);

        // Dump - Dumps the current state of all modules connected to the brick
        static void Dump(const UnsignedS& Brick);


        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Mux module control
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Parameters:
        // Brick is a number from 1 to 4, representing slots 228 to 231.
        // Module is a number from 1 to 3 representing logical index of the Mux module regardless of it's pysical address.
        // If only 1 Mux module is connected it will be always number 1, the next Mux module found will be number 2 etc.
        // Monitor is a value from enum RF_MUX_MONITOR defined above.
        // Mode is a value from enum RF_MUX_MODE defined above.
        // DSA, DSAInput or DSAOutput are values from 0.0dBm up to 31.75dBm.
        // Port is a number from 1 to 4 representing the 4 outputs of the mux J1 (U29), J2 (U34), J3 (U39) and J4 (U44).
        // Gain is a true or false value.
        // PortList is a list of booleans where true is used to select the port in case. Use BoolS1D(4, true) to create a list where all ports are enabled.
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // select current mux type
        static void SetMuxType(RF_MUX_TYPE type);

        // IsMuxValid - Returns true if mux module is present.
        static BoolS IsMuxValid(const UnsignedS& Brick, const UnsignedS& Module);

        // GetMuxCPLDRevision - Returns the mux CPLD version.
        static UnsignedS GetMuxCPLDRevision(const UnsignedS& Brick, const UnsignedS& Module);

        // writes the given value to the mux CPLD test register (Same as WriteMuxRegister() with Address = 0).
        // Where, Brick = BRICK_1, BRICK_2
        //        Module = MODULE_1 (MuxA), MODULE_2 (MuxB), MODULE_3 (LoMux)
        static void WriteMuxTestRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Value);

        // reads back from the given mux CPLD test register (Same as ReadMuxRegister() with Address = 0).
        // Where, Brick = BRICK_1, BRICK_2
        //        Module = MODULE_1 (MuxA), MODULE_2 (MuxB), MODULE_3 (LoMux)
        static UnsignedS ReadMuxTestRegister(const UnsignedS& Brick, const UnsignedS& Module);

        // writes the given value to the mux CPLD register.
        // Where, Brick = BRICK_1, BRICK_2
        //        Module = MODULE_1 (MuxA), MODULE_2 (MuxB), MODULE_3 (LoMux)
        //        Address = Mux module register address
        static void WriteMuxRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value);

        // reads back from the given mux CPLD register.
        // Where, Brick = BRICK_1, BRICK_2
        //        Module = MODULE_1 (MuxA), MODULE_2 (MuxB), MODULE_3 (LoMux)
        //        Address = Mux module register address
        static UnsignedS ReadMuxRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address);

        // ReadMuxMonitor - Reads back the voltage in V, current in A or temperature in C according to the selection made.
        static FloatS ReadMuxMonitor(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxMonitorS& Monitor);

        // ReadMuxDetector _ Reads back the voltage from the detector based on the mode.
        static FloatS ReadMuxDetector(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode);

        // returns the generator IDs for the given brick # (1-2), mux # (1-3) and mux input
        static UnsignedS GetGeneratorID(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode);

        // ResetMux - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
        static void ResetMux(const UnsignedS& Brick, const UnsignedS& Module);

        // SetMux - Setups the mux input and output sections  for one single port.
        static void SetMux(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode, const FloatS& DSAInput, const UnsignedS& Port, const FloatS& DSAOutput, const BoolS& Gain);

        // SetMux - Setups the mux inout and output sections for one ore more ports
        static void SetMux(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode, const FloatS& DSAInput, const BoolS1D& Ports, const FloatS& DSAOutput, const BoolS& Gain);

        // SetMuxInput - Setups the mux input section based on the mode. The optional dsa value will be used to set the mux input dsa when applicable to the mode.
        static void SetMuxInput(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode, const FloatS& DSA = UTL_VOID);

        // SetMuxInputDSA - Sets the mux input dsa corresponding to the passed input.
        static void SetMuxInputDSA(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode, const FloatS& DSA);

        // SetMuxOutput - Setups one mux output section based on the port # (1-4). A dsa value (0.0dBm-31.75dBm) and gain mode (true or false) will be used.
        static void SetMuxOutput(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA, const BoolS& Gain);

        // SetMuxOutput - Setups the one or more mux output sections based on the boolean array of port #s (1-4). A unique dsa value (0.0dBm-31.75dBm) and gain mode (true or false) will be used.
        static void SetMuxOutput(const UnsignedS& Brick, const UnsignedS& Module, const BoolS1D& PortList, const FloatS& DSA, const BoolS& Gain);

        // SetMuxOutputDSA - Sets a single output dsa to a specific value (0dBm-31.75dBm) based on a port # (1-4).
        static void SetMuxOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA);
        static FloatS GetMuxOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port);
        static FloatS GetMuxInputDSA(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode);

        // SetMuxOutputDSA - Sets one or more dsas to a unique value (0dBm-31.75dBm) based on the port # (1-4). The boolean array of ports will define which ones will be set.
        static void SetMuxOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const BoolS1D& Ports, const FloatS& DSA);

        // SetMuxOutputDSA - Sets one or more output dsas to a distinct value (0dBm-31.75dBm). If a particular value in the array is set to -1.0, the corresponding dsa will not be affected.
        static void SetMuxOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const FloatS1D& DSA);

        // SetMuxOutputTerminated - Terminates a single port. Output dsa will be set to 31.75dBm.
        static void SetMuxOutputTerminated(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port);
        //      logStatus("    SOURCE_FILTER_TASK: brick=%d srcFilter=0x%04x",brick, filter);

        // truns noise source on/off
        static void SetMuxSrcNoise(const UnsignedS& Brick, const UnsignedS& Module, const BoolS& NoiseOn);

        // SetMuxOutputTerminated - Terminates one or more ports based on the boolena array of port #s (1-4).
        static void SetMuxOutputTerminated(const UnsignedS& Brick, const UnsignedS& Module, const BoolS1D& Ports);

        // sets digital potentiometer
        static void SetMuxDigPot (const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot, const UnsignedS& Value);

        // calibrates the power amplifier current and stores the digi pot value in the flash memory
        static void CalibrateMuxPA(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot = RF_PORT_DIG_POT_1_CH_1);

        // FlipMuxSwitches - Flips one or more switches to their opossite position. Switch names could be ORed to enable multiple swicthes version.
        static void FlipMuxSwitches(const UnsignedS& Brick, const UnsignedS& Module, const RF_MUX_SWITCH Switch);
        
        // GetRelayCount - Gets a copy of the current driver relay count for the given RF brick #
        static void GetRelayCount(const UnsignedS& Brick, UnsignedS1D& outputRelayCountData);
        
        // SetRelayCount - Sets the current driver relay count data for given RF brick #
        static void SetRelayCount(const UnsignedS& Brick, UnsignedS1D& inputRelayCountData);

        // DumpMux - Dumps the current setup of the mux to the DataViewer
        static void DumpMux(const UnsignedS& Brick, const UnsignedS& Module);


        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Port module control
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Parameters:
        // Brick is a number from 1 to 4, representing slots 228 to 231.
        // Module is a number from 1 to 4 representing logical index of the Port module regardless of it's physical address.
        // If only 1 Port module is connected it will be always number 1, the next Port module found will be number 2 etc.
        // Monitor is a value from enum RF_PORT_MONITOR defined above.
        // Mode is a value from enum RF_PORT_SRC_MODE defined above.
        // DSA, DSAInput or DSAOutput are values from 0.0dBm up to 31.75dBm.
        // Port is a number from 1 to 4 representing the 4 ports of the port module J1 (A), J4 (B), J2 (C) and J3 (D).
        // Gain or Gain1 are a true or false value and represents U41, U4, U47 and U51 (gain stage at the port).
        // Gain2 is a true or false value and represents U58 (gain stage before discriminators).
        // Discriminator is a value from enum RF_PORT_DISCRIMINATOR defined above.
        // Gain3 is a true or false value and represents U72 (gan stage after discriminators).
        // Diplexer is a value from enum RF_PORT_DIPLEXER defined above.
        // Filter is a value from enum RF_PORT_FILTER defined above.
        // Path is a number from 1 to 20 representing a source path.
        // Address is a number from 0x0000 up to 0x02FF.
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // returns true if port module is present.
        static BoolS IsPortValid(const UnsignedS& Brick, const UnsignedS& Module);

        // returns the revision # of the module CPLD (returns 0 if module is not present).
        static UnsignedS GetPortCPLDRevision(const UnsignedS& Brick, const UnsignedS& Module);

        // writes the given value to the port CPLD test register (Same as WritePortRegister() with Address = 0).
        // Where, Brick = BRICK_1, BRICK_2
        //        Module = MODULE_1 (QP1), MODULE_2 (QP2), MODULE_3 (QP3), MODULE_4 (QP4)
        static void WritePortTestRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Value);

        // reads back from the given port CPLD test register (Same as ReadPortRegister() with Address = 0).
        // Where, Brick = BRICK_1, BRICK_2
        //        Module = MODULE_1 (QP1), MODULE_2 (QP2), MODULE_3 (QP3), MODULE_4 (QP4)
        static UnsignedS ReadPortTestRegister(const UnsignedS& Brick, const UnsignedS& Module);

        // writes the given value to the port CPLD register (Same as WritePortRegister() with Address = 0).
        // Where, Brick = BRICK_1, BRICK_2
        //        Module = MODULE_1 (QP1), MODULE_2 (QP2), MODULE_3 (QP3), MODULE_4 (QP4)
        //        Address = Port module register address
        static void WritePortRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value);

        // reads back from the given port CPLD register.
        // Where, Brick = BRICK_1, BRICK_2
        //        Module = MODULE_1 (QP1), MODULE_2 (QP2), MODULE_3 (QP3), MODULE_4 (QP4)
        //        Address = Port module register address
        static UnsignedS ReadPortRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address);

        // returns a voltage in V or a current in A or a temperature in C according to the selection made from enum RF_PORT_MONITOR defined above.
        static FloatS ReadPortMonitor(const UnsignedS& Brick, const UnsignedS& Module, const RFPortMonitorS& Monitor, const FloatS& DetectorWait = 50e-3);

        // sets up the port to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
        static void ResetPort(const UnsignedS& Brick, const UnsignedS& Module);

        // sets up the source path (other ports are terminated if not in measure mode)
        static void SetPortSrc(const UnsignedS& Brick, const UnsignedS& Module, const RFPortSrcModeS& Mode, const FloatS& DSAInput, const BoolS& Gain, const UnsignedS& Port, const FloatS& DSAOutput);

        // sets up the input section of the source path
        static void SetPortSrcInput(const UnsignedS& Brick, const UnsignedS& Module, const RFPortSrcModeS& Mode, const FloatS& DSA, const BoolS& Gain);

        // programs the source input dsa to the specified value
        static void SetPortSrcInputDSA(const UnsignedS& Brick, const UnsignedS& Module, const RFPortSrcModeS& Mode, const FloatS& DSA);
        static FloatS GetPortSrcInputDSA(const UnsignedS& Brick, const UnsignedS& Module, const RFPortSrcModeS& Mode);

        // sets up the output section of the source path
        static void SetPortSrcOutput(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA);

        // programs the source output dsa to the specified value
        static void SetPortSrcOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA);
        static FloatS GetPortSrcOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port);

        // programs the source noise
        static void SetPortSrcNoise(const UnsignedS& Brick, const UnsignedS& Module, const BoolS& Noise, const UnsignedS& Port);

        // sets up the measure path
        static void SetPortRcv(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const RFPortRcvModeS& Mode, const FloatS& DSAIn, const BoolS& Gain1, const BoolS& Gain2,
                               const RFPortDiscriminatorS& Discriminator, const BoolS& Gain3, const BoolS& LOTerminated, const BoolS& LOLowFrequency, const RFPortDiplexerS& Diplexer, const FloatS& DSA,
                               const RFPortFilterS& Filter, const FloatS& DSAVector = UTL_VOID);

        // sets up the input section of the measure path (coupler mode, output dsa and gain stage - other ports are terminated if not sourcing)
        static void SetPortRcvInput(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const RFPortRcvModeS& Mode, const FloatS& DSA, const BoolS& Gain, const FloatS& DSAVector = UTL_VOID);

        // sets up the rf section of the measure path (1st gain stage, discriminator, 2nd gain stage, lo input and lo gain stage)
        static void SetPortRcvRF(const UnsignedS& Brick, const UnsignedS& Module, const BoolS& Gain1, const RFPortDiscriminatorS& Discriminator, const BoolS& Gain2,
                                 const BoolS& LOTerminated = UTL_VOID, const BoolS& LOLowFrequency = UTL_VOID);

        // sets the discriminator on the receive path
        static void SetPortRcvRFDiscriminator(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDiscriminatorS& Discriminator);

        // sets the discriminator on the receive path
        static void SetPortRcvRFDiscriminator(const PinML& Pins, const RFPortDiscriminatorS& Discriminator);

        // sets up the if section of the measure path (diplexer, IF dsa and filter)
        static void SetPortRcvIF(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDiplexerS& Diplexer, const FloatS& DSA, const RFPortFilterS& Filter);

        static FloatS GetPortRcvIFDSA(const UnsignedS& Brick, const UnsignedS& Module);

        // programs source output dsas in dB for the given pins
        static void SetPortOutputDSA(const PinML& Pins, const FloatM1D& DSAs);

        // programs source output dsas to the given code (0-127) for the given pins
        static void SetPortOutputDSA(const PinML& Pins, const UnsignedM1D& DSAs);

        static void SetPortOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA);

        // programs source output dsas in dB for the given pins
        static void SetPortVectorDSA(const PinML& Pins, const FloatM1D& DSAs);

        // programs source output dsas to the given code (0-127) for the given pins
        static void SetPortVectorDSA(const PinML& Pins, const UnsignedM1D& DSAs);

        // SetPortVectorDSA - Sets a single output dsa to a specific value (0dBm-31.75dBm) based on a port # (1-4).
        static void SetPortVectorDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA);
        static FloatS GetPortVectorDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port);

        // flips the state of the specified switches base on RF_PORT_U?? constants
        static void FlipPortSwitches(const UnsignedS& Brick, const UnsignedS& Module, const RF_PORT_SWITCH Switch);

        // erases the entire flash memory
        static void EraseFlash(const UnsignedS& Brick, const UnsignedS& Module);

        // writes a 16 bit values to a specifc address in the flash memory
        static void WriteFlash(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value);

        // reads back a 16 bit value from the specified addres on the flash memory
        static UnsignedS ReadFlash(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address);

        // writes a 8 bit value to the digital potentiometer
        static void SetPortDigPot(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot, const UnsignedS& Value);

        // reads back an 8 bit value from the digital potentiometer cache
        static UnsignedS GetPortDigPot(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot);

        // calibrates the power amplifier current and stores the digi pot value in the flash memory
        static void CalibratePA(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot = RF_PORT_DIG_POT_1_CH_1);

        // dump te contents of the port module
        static void DumpPort(const UnsignedS& Brick, const UnsignedS& Module);


        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Generic module control - These generic module APIs operate on physical module indexes as opposed to the logical module indexes
        // used in the module specific (Mux, Port, and Hmm) APIs.
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Parameters:
        // Brick is a number from 1 to 4, representing slots 228 to 231.
        // Module is a number from 1 to 8 representing the physical index of the module.
        // Address is a number from 0x0000 up to 0x02FF.
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // returns true if module is present.
        static BoolS IsModuleValid(const UnsignedS& Brick, const UnsignedS& Module);

        // returns the revision # of the module CPLD (returns 0 if module is not present).
        static UnsignedS GetModuleCPLDRevision(const UnsignedS& Brick, const UnsignedS& Module);

        // writes the given value to the module CPLD test register (Same as WriteModuleRegister() with Address = 0).
        // Where, Brick = BRICK_1, BRICK_2
        //        Module (on RedDragon) = MODULE_1 (MuxB), MODULE_2 (QP1), MODULE_3 (QP2), MODULE_4 (LoMux), MODULE_5 (QP3), MODULE_6 (QP4), MODULE_7 (MuxA)
        static void WriteModuleTestRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Value);

        // reads back from the given module CPLD test register (Same as ReadModuleRegister() with Address = 0).
        // Where, Brick = BRICK_1, BRICK_2
        //        Module (on RedDragon) = MODULE_1 (MuxB), MODULE_2 (QP1), MODULE_3 (QP2), MODULE_4 (LoMux), MODULE_5 (QP3), MODULE_6 (QP4), MODULE_7 (MuxA)
        static UnsignedS ReadModuleTestRegister(const UnsignedS& Brick, const UnsignedS& Module, UnsignedS SimValue=0);

        // writes the given value to the module CPLD register.
        // Where, Brick = BRICK_1, BRICK_2
        //        Module (on RedDragon) = MODULE_1 (MuxB), MODULE_2 (QP1), MODULE_3 (QP2), MODULE_4 (LoMux), MODULE_5 (QP3), MODULE_6 (QP4), MODULE_7 (MuxA)
        //        Address = Port module register address
        static void WriteModuleRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value);

        // reads back from the given module CPLD register.
        // Where, Brick = BRICK_1, BRICK_2
        //        Module (on RedDragon) = MODULE_1 (MuxB), MODULE_2 (QP1), MODULE_3 (QP2), MODULE_4 (LoMux), MODULE_5 (QP3), MODULE_6 (QP4), MODULE_7 (MuxA)
        //        Address = Port module register address
        static UnsignedS ReadModuleRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, UnsignedS SimValue=0);

        // sets up the port to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
        static void ResetModule(const UnsignedS& Brick, const UnsignedS& Module);

        // dump the contents of the module
        static void DumpModule(const UnsignedS& Brick, const UnsignedS& Module);

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // HMM module specific control
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Parameters:
        // Brick is a number from 1 to 4, representing slots 228 to 231.
        // Module is a number from 1 to 4 representing logical index of the HMM module regardless of it's physical address.
        // If only 1 HMM module is connected it will be always number 1, the next HMM module found will be number 2 etc.
        // Monitor is a value from enum RF_HMM_MONITOR defined above.
        // DSA, IFDSA are values from 0.0dBm up to 31.75dBm.
        // Filter is a value from enum RF_HMM_FILTER defined above.
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // returns true if hmm module is present.
        static BoolS IsHmmValid(const UnsignedS& Brick, const UnsignedS& Module);

        // returns the revision # of the module CPLD (returns 0 if module is not present).
        static UnsignedS GetHmmCPLDRevision(const UnsignedS& Brick, const UnsignedS& Module);

        // writes a 16 bit value to the test register.
        static void WriteHmmTestRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Value);

        // returns a 16 bit value from the test register.
        static UnsignedS ReadHmmTestRegister(const UnsignedS& Brick, const UnsignedS& Module, UnsignedS SimValue=0);

        // writes the given value to the given register.
        static void WriteHmmRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value);

        // reads back from the given register.
        static UnsignedS ReadHmmRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, UnsignedS SimValue=0);

        // returns a voltage in V or a current in A or a temperature in C according to the selection made from enum RF_PORT_MONITOR defined above.
        static FloatS ReadHmmMonitor(const UnsignedS& Brick, const UnsignedS& Module, const RFHmmMonitorS& Monitor, const FloatS& DetectorWait = 50e-3);

        // sets up the if section of the measure path (IF dsa and filter)
        static void SetHmmRcvIF(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& DSA, const RFHmmIFFilterS& Filter, const UnsignedS& Chan = 0);

        // programs the IF dsa to the specified value
        static void SetHmmIFDSA(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& DSA, const UnsignedS& Chan = 0);

        // programs the value of the IF Filter based on RF_HMM_FILTER constants
        static void SetHmmIFFilter(const UnsignedS& Brick, const UnsignedS& Module, const RFHmmIFFilterS& Filter, const UnsignedS& Chan = 0);

        // flips the state of the specified switches based on RF_HMM_SWITCH constants
        static void FlipHmmSwitches(const UnsignedS& Brick, const UnsignedS& Module, const RF_PORT_SWITCH Switch, const UnsignedS& Chan = 0);

        // writes a 8 bit value to the digital potentiometer
        static void SetHmmDigPot(const UnsignedS& Brick, const UnsignedS& Module, const RFHmmDigPotS& DigPot, const UnsignedS& Value);

        // calibrates the power amplifier current and stores the digi pot value in the flash memory
        static void CalibrateHmmLO(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Chan = 0);


        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Red Dragon MSB control
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Parameters:
        // Brick is a number from 1 to 4, representing slots 228 to 231.
        // Module is a number from 1 to 4 representing logical index of the Port module regardless of it's physical address.
        //   If only 1 Port module is connected it will be always number 1, the next Port module found will be number 2 etc.
        // DSA, DSAInput or DSAOutput are values from 0.0dB up to 31.75dB.
        // Port is a number from 1 to 4 representing the 4 ports of the port module J1 (A), J4 (B), J2 (C) and J3 (D).
        // Filter is a value from enum RF_MSB_FILTER defined above.
        //----------------------------------------------------
        static void SetIFFilter(const UnsignedS& Brick, const UnsignedS& Input, const RFMSBFilterS& Filter);

        static void SetIFDSA(const UnsignedS& Brick, const UnsignedS& Input, const FloatS& DSAValue);
        static FloatS GetIFDSA(const UnsignedS& Brick, const UnsignedS& Input);

        static void ConnectIFOutput(const UnsignedS& Brick, const UnsignedS& Input, const RFIFOutputS& Output);

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // calibration support
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // returns a pointer to the calibration object
        static UTL_RF_CAL_OBJECT* GetCalObject();

        // returns a pointer to the HMM calibration object
        static UTL_CAL_OBJECT* GetCalObject(const StringS& CalObjName);

        //returns a pointer to the calibration object based on RF_SYSTEM
        static UTL_CAL_OBJECT* GetCalObject(RF_SYSTEM sysType);

        // saves factory dsa calfactors
        static void WriteMuxDSACalFactors(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS2D& AmpOff, const UnsignedS2D& AmpOn);

        // reads back factory dsa calfactors
        static void ReadMuxDSACalFactors(const UnsignedS& Brick, const UnsignedS& Module, UnsignedS2D& AmpOff, UnsignedS2D& AmpOn);

        // set cal factors to be nominal

        static void UseNominalCalFactor(const RFNominalCalFactorS& CalFactor);

        // For systems with multiple Vaunix external sources, use this
        // to set the serial number of the source you want to use.
        // Otherwise, the system will use the first one it finds.
        static void SetExternalSourceSerialNumber(const IntS& serialNum);

        static void ReadAutoCalLoadBoardFactors (const PinM& Pin, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData);
        static void ReadAutoCalLoadBoardFactors (const PinML& Pins, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData);
        static void ReadAutoCalLoadBoardFactors (const PinM& Pin1, const PinM& Pin2, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData);
        static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData);
        static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const RFAutoCalConnectModeS& Mode, const FloatM1D& frequencyStart, const FloatM1D& frequencyStop, FloatM2D& Result, const FloatM2D& SimData);
        static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& frequencyStart, const FloatM1D& frequencyStop, FloatM2D& Result, const FloatM2D& SimData);

        static void SetAutoCalLoadBoardExternalSource(const FloatM& Level, const FloatM& Frequency);
        static void SetAutoCalLoadBoardExternalSource (const FloatM1D& Level, const FloatM1D& Frequency);

        static RFAutoCalStatusS OpenAutoCalLoadBoard(const BoolS& printFileInfo);
        static RFAutoCalStatusS CloseAutoCalLoadBoard(const BoolS& printFileInfo);

        static UnsignedS DigOptionToDigIndex(const RFPortS& Port, const UnsignedS& Option);

        static BoolM1D IsOverlayCalValid(const PinML&, const BoolS& checkSelf); // checkSelf false: validates the underlying RF system's cal data is valid
                                                                                // checkSelf true: validates all pins for all RF layers

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // rfnh support
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        /***************************NH IO SUPPORT********************************/
        static void SetNighthawkTestHeadTypeDMDx(void);
        static void ConnectNighthawkLJCToPort(const unsigned PortNum);
        static void ConnectNighthawkAutoCalLoadBoardPortToPort (const unsigned PortNum1, const unsigned PortNum2);
        static void ConnectNighthawkAutoCalLoadBoardPortToResource (const unsigned PortNum, const unsigned ResourceNum);

        static void WriteNighthawkSrcReg(const RFBrickS& Brick, const unsigned reg, const unsigned value);
        static void WriteNighthawkSynthReg(const RFBrickS& Brick, const unsigned reg, const unsigned value);
        static void WriteNighthawkMeasReg(const RFBrickS& Brick, const unsigned reg, const unsigned value);
        static void WriteNighthawkAwgDac(const RFBrickS& Brick, const RFNHAwgDacS& dac, const unsigned page, const unsigned reg, const unsigned value);
        static void WriteNighthawkDigReg(const RFBrickS& Brick, const unsigned reg, const unsigned value);
        static void WriteNighthawkCpeReg(const RFBrickS& Brick, const unsigned reg, const unsigned value);

        static unsigned ReadNighthawkSrcReg(const RFBrickS& Brick, const unsigned reg);
        static unsigned ReadNighthawkSynthReg(const RFBrickS& Brick, const unsigned reg);
        static unsigned ReadNighthawkMeasReg(const RFBrickS& Brick, const unsigned reg);
        static unsigned ReadNighthawkAwgDac(const RFBrickS& Brick, const RFNHAwgDacS& dac, const unsigned page, const unsigned reg);
        static unsigned ReadNighthawkDigReg(const RFBrickS& Brick, const unsigned reg);
        static unsigned ReadNighthawkCpeReg(const RFBrickS& Brick, const unsigned reg);

        static void WriteNighthawkAwgMemory(const RFBrickS& Brick, const unsigned startAddr, unsigned* data, const unsigned nelem);
        static void ReadNighthawkAwgMemory(const RFBrickS& Brick, const unsigned startAddr, unsigned* data, const unsigned nelem);

        static void StartNighthawkAwg(const RFBrickS& Brick, const unsigned startAddr, const unsigned length, const unsigned loops);
        static void StopNighthawkAwg(const RFBrickS& Brick);

        static void WriteNighthawkDigMemory(const RFBrickS& Brick, const unsigned startAddr, unsigned* data, const unsigned nelem);
        static void ReadNighthawkDigMemory(const RFBrickS& Brick, const unsigned startAddr, unsigned* data, const unsigned nelem);

        //    static void ReadNighthawkWaveform(const unsigned chan,const unsigned startAddr, float* data, const unsigned nelem, const unsigned averages, const BoolS& raw=false);
        static void ClearNighthawkWaveformMemory(const RFBrickS& Brick); //Can be used in place of StartNighthawkDig to clear dma buffer

        //This version does hi-precision read
        static void ReadNighthawkWaveform(const unsigned chan,const unsigned startAddr, double* data, const unsigned nelem, const unsigned averages, const BoolS& raw=false);
        //This version does low-precision read. UTP averaging is not allowed in low-precision
        static void ReadNighthawkWaveformLP(const unsigned chan,const unsigned startAddr, double* data, const unsigned nelem, const BoolS& raw=false);

        static void StartNighthawkDig(const RFBrickS& Brick,const unsigned startAddr, const unsigned length, const unsigned loops);
        static void StartNighthawkDig(const RFBrickS& Brick,const unsigned startAddr, const unsigned length, const unsigned loops,


                                      const unsigned decimationRatio, const double sampleRate, const double ncoFreq);
        static void StopNighthawkDig(const RFBrickS& Brick);

        static void StartNighthawkSynchronized(const RFBrickS& Brick,const unsigned AwgStartAddr, const unsigned AwgLength, const unsigned AwgLoops,
                                               const unsigned DigStartAddr, const unsigned DigLength, const unsigned DigLoops);

        static void EnableNighthawkLog(void);
        static void DisableNighthawkLog(void);

        static void DumpNighthawkMeasSetup(const RFBrickS& Brick);
        static void DumpNighthawkDigConnections(const RFBrickS& Brick);

        static void NighthawkCpeFlashReadCmd(const RFBrickS& Brick, const unsigned cpeModule, const unsigned flashCmd, const unsigned addr, unsigned char *data, const unsigned numDataBytes);
        static void NighthawkCpeFlashWriteCmd(const RFBrickS& Brick, const unsigned cpeModule, const unsigned flashCmd, const unsigned addr, unsigned char *data, const unsigned numDataBytes);

        //if AwgLoops >= 0xffff, will set loop forever
        /**************************NH Source Control******************************/
        static void SetNighthawkSrcFilter(const RFBrickS& Brick, const RFNHSourceFilterS&   Filter );
        static void SetNighthawkSrcLOFilter(const RFBrickS& Brick, double LOFreq );
        static void SetNighthawkSrcPath(const RFBrickS& Brick, const RFNHSourcePathS&   Path );
        static void SetNighthawkSrcDsa(const RFBrickS& Brick, const RFNHSrcDsaSelS&   sel, const UnsignedS value);

        /***************************NH Synthesizer Control*********************/
        /*Probably not needed*/ static void SetNighthawkSynthPath(const RFBrickS& Brick, const RFNHSynthPathS&   path );
        static void SetNighthawkSynthSrc(const RFBrickS& Brick, UnsignedS pwr ,double freq, UnsignedS cp_curr);
        static void SetNighthawkSynthSrc(const RFBrickS& Brick, UnsignedS pwr ,double freq);
        static void SetNighthawkSynthMsr(const RFBrickS& Brick, UnsignedS pwr, double freq, UnsignedS cp_curr);
        static void SetNighthawkSynthMsr(const RFBrickS& Brick, UnsignedS pwr, double freq);
        static void SetNighthawkSynthDutClk(const RFBrickS& Brick, double freq);
        static void SetNighthawkSynthDutDsa(const RFBrickS& Brick, UnsignedS value);

        /*************************NH  AWG Control *************************/
        static void LoadNighthawkAwgMarker(const RFBrickS& Brick,const DSPMarkerS& marker, const UnsignedS1D& data, const BoolS& singleShot=false);
        static void EnableNighthawkAwgMarker(const RFBrickS& Brick,const DSPMarkerS& marker);
        static void DisableNighthawkAwgMarker(const RFBrickS& Brick,const DSPMarkerS& marker);
        static void ClearNighthawkAwgMarker(const RFBrickS& Brick,const DSPMarkerS& marker);

        static void SetNighthawkAwgPath(const RFBrickS& Brick, const RFNHAwgPathS& path);
        //BOB_DMA    static void WriteNighthawkAwgMemory(const RFBrickS& Brick,  unsigned  * dmData,   unsigned  nelem);

        static void SetNighthawkAwgOffset(const RFBrickS& Brick,const RFNHAwgDacS& dac,double voltage);
        static void SetNighthawkAwgGain(const RFBrickS& Brick,const RFNHAwgDacS& dac,double voltage);
        static void SetNighthawkAwgDCOutput(const RFBrickS& Brick,const RFNHAwgDacS& dac, double voltage);

        static void SetNighthawkAwgOffset(const RFBrickS& Brick,const RFNHAwgDacS& dac,UnsignedS code);
        static void SetNighthawkAwgGain(const RFBrickS& Brick,const RFNHAwgDacS& dac,UnsignedS code);
        static void SetNighthawkAwgDCOutput(const RFBrickS& Brick,const RFNHAwgDacS& dac, UnsignedS code);


        static void DumpNighthawkAwgDacRegisters(const RFBrickS& Brick);
        static void SetNighthawkAwgSampleRate(const RFBrickS& Brick, double freq, UnsignedS interpolationRatio=1, BoolS zeroHold=false);
        static void SetNighthawkAwgMode(const RFBrickS& Brick,const RFNHAwgModeS& mode);
        static void SetNighthawkAwgUpconverter(const RFBrickS& Brick,const RFNHAwgDacS& dac, double NCOFreq, double SampleRate);

        /*******************************Read/Write Register control*************************/
        static void WriteNighthawkRegister(const RFBrickS& Brick, unsigned regNum, unsigned value);
        static unsigned ReadNighthawkRegister(const RFBrickS& Brick, unsigned regNum);
        static BoolS IsNighthawkCPIn(void);

        /*******************************Read/Write cal to flash*************************/
        static void WriteNighthawkCalToFlash(const RFBrickS& Brick, const StringS& fileName);
        static void ReadNighthawkCalFromFlash(const RFBrickS& Brick, const StringS& fileName);
        static void ClearNighthawkCalFromFlash(const RFBrickS& Brick);

        static void WriteNighthawkCpeCalToFlash  (const RFBrickS& Brick, const UnsignedS cpeModule, const StringS& fileName);
        static void ReadNighthawkCpeCalFromFlash (const RFBrickS& Brick, const UnsignedS cpeModule, const StringS& fileName);
        static void ClearNighthawkCpeCalFromFlash(const RFBrickS& Brick, const UnsignedS cpeModule);

        /*************************NH Digitizer Control *************************/
        static void SetNighthawkDigPath( const RFNHDigPathS& path, const UnsignedS& channel);

        static void ConnectNighthawkDigBB(const RFNHDigBBGainS gain, const RFNHDigBBImpedanceS z, const RFNHDigBBOffsetS off, const UnsignedS channel);
        static void ConnectNighthawkDigIF(const UnsignedS channel);
        static void ConnectNighthawkDigBBForCalibration(const RFNHDigBBGainS gain, const RFNHDigBBImpedanceS z, const RFNHDigBBOffsetS off, const UnsignedS channel);

        static void ConnectNighthawkDigCalBBOffset(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel);
        static void ConnectNighthawkDigCalBBOffset(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel, const RFNHDigBBOffsetS off);

        static void ConnectNighthawkDigCalBBGainImpedance(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel);
        static void ConnectNighthawkDigCalBBGainImpedance(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel, const RFNHDigBBOffsetS off);

        static void ConnectNighthawkDigCalBBGain(const RFNHDigBBGainS gain , const UnsignedS channel);
        static void ConnectNighthawkDigCalIF(const UnsignedS channel);

        static void SetNighthawkDigCalDac(const RFBrickS& Brick, const RFNHDigDeviceS& device, const UnsignedS& chan, const UnsignedS& value);
        static void SetNighthawkDigAdcReg(const RFBrickS& Brick, const UnsignedS& chan, const UnsignedS& addr, const UnsignedS& data);

        //BOB_DMA    static void Write32NighthawkDigMemory(const RFBrickS& Brick,  unsigned  * dmData,   unsigned  nelem);//For use on CPIn
        //BOB_DMA    static void Read32NighthawkDigMemory(const RFBrickS& Brick,  unsigned  * dmData,   unsigned  nelem); //For use on CPIn
        static void SetNighthawkDigSampleRate(const RFBrickS& Brick, double freq);
        static BoolS WaitNighthawkDig(const RFBrickS& Brick, double timeout);
        static BoolS WaitNighthawkDig(const RFBrickS& Brick, double timeout, const UnsignedS chan);

        static FloatS GetNighthawkBBGainCalFactor(const UnsignedS Brick, const UnsignedS Channel, unsigned Impedance, unsigned Range);

        /*************************NH Recv control*************************/
        static void SetNighthawkRecvDsa(const RFNHRecvDsaS& sel, const UnsignedS port, UnsignedS value);
        static void SetNighthawkRecvPath(const RFNHRecvGainS& gain, const RFNHRecvDiscS& disc, const RFNHRecvFEPathS& fePath, const RFNHRecvIFFilterS& filter, UnsignedS port);

        /*************************NH CPE control*************************/
        static void SetNighthawkCpeMux(const RFBrickS& Brick, unsigned cpeModule, unsigned value);
        static unsigned GetNighthawkCpeMux(const RFBrickS& Brick, unsigned cpeModule);
        static BoolS IsNighthawkCpePresent(const RFBrickS& Brick, const UnsignedS cpeModule);
        static void NighthawkCpeSetPowerState(const RFBrickS& Brick, const BoolS powerOn);

        /**************************In the process of changing/deleting Still work**************************/
        //BOB_DMA    static void SetNighthawkModule(const RFBrickS& Brick, const RFNHDebugS& test);

        //Following API is obselete but left in to support James. See WriteNighthawkAwgMemory
        //BOB_DMA    static void SetNighthawkModule(const RFBrickS& Brick, const RFNHDebugS& test,  unsigned  * dmData,   unsigned  nelem);


        /****************************NH Commands to read ADC's************************************/
        static FloatS GetNighthawkRecvAdc(const RFNHRecvAdcS& sel, const UnsignedS port, UnsignedS average);
        static FloatS GetNighthawkSrcAdc(const RFBrickS& Brick, const RFNHSrcAdcS& sel, UnsignedS average);
        static FloatS GetNighthawkSynthAdc(const RFBrickS& Brick, const RFNHSynthAdcS& sel, UnsignedS average);
        static FloatS GetNighthawkAwgAdc(const RFBrickS& Brick, const RFNHAwgAdcS& sel, UnsignedS average);

        static void GetNighthawkBoardTemp(const RFBrickS& Brick, FloatS& Temp1, FloatS& Temp2 = UTL_VOID, FloatS& Temp3 = UTL_VOID, FloatS& Temp4 = UTL_VOID, const UnsignedS& Module = 0);
        static StringS GetNighthawkCpinRev(const RFBrickS& Brick);
        static UnsignedS GetNighthawkCalStorageSize(const RFBrickS& Brick);

        static void GetNighthawkPowerStats(const RFBrickS& Brick, FloatS1D& Results);

        /*************************NH Accessors for Module Info **********************************/

        /**********************************  GetNighthawkBoardInfo **************************************************/
        /* This is a general purpose function to Read Module Info                                                   */
        /* It takes a module parameter to identify the module of intrest                                            */
        /* Module:                                                                                                  */
        /* 0=NightHawk Instrument, 1=BaseBoard, 2=AWG, 3=LED, 4=Clock, 5=SRC, 6=Dig, 7=Recv, 8=Synth                */
        /************************************************************************************************************/
        static void GetNighthawkBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision, const UnsignedS& Module = 0);

        /************************************************************************************************************/
        /* These are dedicated functions to Read Module Info from specific modules                                  */
        /************************************************************************************************************/
        static void GetNighthawkUnitInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void GetNighthawkBaseBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void GetNighthawkAWGBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void GetNighthawkLEDBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void GetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void GetNighthawkSrcBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void GetNighthawkRecvBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void GetNighthawkSynBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void GetNighthawkDigBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);

        /*********************************   Obsolete **********************************************************/
        static void GetNighthawkSynBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber);
        static void GetNighthawkSrcBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber);
        static void GetNighthawkRecvBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber);
        static void GetNighthawkDigBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber);

        /**********************************  SetNighthawkBoardInfo **************************************************/
        /* This is a general purpose function to Write Module Info                                                  */
        /* It takes a module parameter to identify the module of intrest                                            */
        /* Module:                                                                                                  */
        /* 0=NightHawk Instrument, 1=BaseBoard, 2=AWG, 3=LED, 4=Clock, 5=SRC, 6=Dig, 7=Recv, 8=Synth                */
        /************************************************************************************************************/
        static void SetNighthawkBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision, const UnsignedS& Module);

        /************************************************************************************************************/
        /* These are dedicated functions to Write Module Info to specific modules                                   */
        /************************************************************************************************************/
        static void SetNighthawkUnitInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void SetNighthawkBaseBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void SetNighthawkAWGBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void SetNighthawkLEDBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void SetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void SetNighthawkSrcBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void SetNighthawkRecvBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void SetNighthawkSynBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        static void SetNighthawkDigBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // support
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // sets various debug flags
        static void SetDebug(const RFDebugS& Debug);

    }; // class UTL_RFDIAG

    extern UTL_RFDIAG RFDIAG;
}

#endif


