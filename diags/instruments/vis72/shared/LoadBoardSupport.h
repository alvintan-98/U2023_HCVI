#pragma once

#include "vis72_taskbase.h"
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//VIS72_TESTDIB_channel_selection
typedef enum VIS72_TESTDIB_Channel_Select_ICL {
    VIS72_TESTDIB_Channel_Select_ICL_None                           = 0x0000,
    VIS72_TESTDIB_Channel_Select_ICL_0_8_16_24_32_40_48_56_64       = 0x0001,
    VIS72_TESTDIB_Channel_Select_ICL_1_9_17_25_33_41_49_57_65       = 0x0002,
    VIS72_TESTDIB_Channel_Select_ICL_2_10_18_26_34_42_50_58_66      = 0x0004,
    VIS72_TESTDIB_Channel_Select_ICL_3_11_19_27_35_43_51_59_67      = 0x0008,
    VIS72_TESTDIB_Channel_Select_ICL_4_12_20_28_36_44_52_60_68      = 0x0010,
    VIS72_TESTDIB_Channel_Select_ICL_5_13_21_29_37_45_53_61_69      = 0x0020,
    VIS72_TESTDIB_Channel_Select_ICL_6_14_22_30_38_46_54_62_70      = 0x0040,
    VIS72_TESTDIB_Channel_Select_ICL_7_15_23_31_39_47_55_63_71      = 0x0080,
    VIS72_TESTDIB_Channel_Select_All                                = 0x0100
} VIS72_TESTDIB_Channel_Select;

// VIS72_TESTDIB_channel_selection
typedef enum VIS72_TESTDIB_Channel_Select_PCL {
    VIS72_TESTDIB_Channel_Select_PCL_None   = 0x0000,
    VIS72_TESTDIB_Channel_Select_PCL_0      = 0x0001,
    VIS72_TESTDIB_Channel_Select_PCL_1      = 0x0002,
    VIS72_TESTDIB_Channel_Select_PCL_8      = 0x0004,
    VIS72_TESTDIB_Channel_Select_PCL_9      = 0x0008,
    VIS72_TESTDIB_Channel_Select_PCL_All    = 0x0010
} VIS72_TESTDIB_Channel_Select_PCL;
inline VIS72_TESTDIB_Channel_Select_PCL operator|(VIS72_TESTDIB_Channel_Select_PCL left, VIS72_TESTDIB_Channel_Select_PCL right) { return VIS72_TESTDIB_Channel_Select_PCL(int(left)|int(right)); }


// VIS72_TESTDIB_DMM_MI_Measurement_Mode
typedef enum VIS72_TESTDIB_DMM_MI_Measurement_Mode {
    VIS72_TESTDIB_DMM_MI_None                           =   0x0000,
    VIS72_TESTDIB_DMM_MI_4_Wire_Resistance              =   0x0001,
    VIS72_TESTDIB_DMM_MI_DCVoltage_Meas                 =   0x0002,
    VIS72_TESTDIB_DMM_MI_Low_Resistance_Meas            =   0x0004,
    VIS72_TESTDIB_DMM_MI_DCVoltage_Meas_LOS_Measurement =   0x0008
}VIS72_TESTDIB_DMM_MI_Measurement_Mode;

// VIS72_TESTDIB_DMM_ICL_Measurement_Mode
typedef enum VIS72_TESTDIB_DMM_ICL_Measurement_Mode {
    VIS72_TESTDIB_DMM_ICL_None                      =   0x0000,
    VIS72_TESTDIB_DMM_ICL_4_Wire_Resistance         =   0x0001,
    VIS72_TESTDIB_DMM_ICL_DCVoltage_Meas            =   0x0002,
    VIS72_TESTDIB_DMM_ICL_Low_Resistance_Meas       =   0x0004,
    VIS72_TESTDIB_DMM_ICL_FORCE_TO_FORCE            =   0x0008
}VIS72_TESTDIB_DMM_ICL_Measurement_Mode;

// VIS72_TESTDIB_DMM_PCL_Measurement_Mode
typedef enum VIS72_TESTDIB_DMM_PCL_Measurement_Mode {
    VIS72_TESTDIB_DMM_PCL_None                      =   0x0000,
    VIS72_TESTDIB_DMM_PCL_4_Wire_Resistance         =   0x0001,
    VIS72_TESTDIB_DMM_PCL_DCVoltage_Meas            =   0x0002,
    VIS72_TESTDIB_DMM_PCL_Low_Resistance_Meas       =   0x0004
}VIS72_TESTDIB_DMM_PCL_Measurement_Mode;

// VIS72_TESTDIB_POWERSUPPLY_PCL_Mode
typedef enum VIS72_TESTDIB_POWERSUPPLY_PCL_Mode {
    VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_None                     =   0x0000,
    VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoGND_LOFtoLoad       =   0x0001,
    VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoLoad_LOFtoGND       =   0x0002,
}VIS72_TESTDIB_POWERSUPPLY_PCL_Mode;

// VIS72_TESTDIB_DMM_Mod_Measurement_Mode
typedef enum VIS72_TESTDIB_DMM_Mod_Measurement_Mode {
    VIS72_TESTDIB_DMM_MOD_None                      =   0x0000,
    VIS72_TESTDIB_DMM_MOD_4_Wire_Resistance         =   0x0001,
    VIS72_TESTDIB_DMM_MOD_DCVoltage_Meas            =   0x0002,
    VIS72_TESTDIB_DMM_MOD_Low_Resistance_Meas       =   0x0004
}VIS72_TESTDIB_DMM_Mod_Measurement_Mode;


//VIS72_TESTDIB_channel_selection
typedef enum VIS72_TESTDIB_Channel_Select_Module {
    VIS72_TESTDIB_Channel_Select_Mod_None   = 0x0000,
    VIS72_TESTDIB_Channel_Select_Mod_0      = 0x0001,
    VIS72_TESTDIB_Channel_Select_Mod_1      = 0x0002,
    VIS72_TESTDIB_Channel_Select_Mod_2      = 0x0004,
    VIS72_TESTDIB_Channel_Select_Mod_3      = 0x0008,
    VIS72_TESTDIB_Channel_Select_Mod_4      = 0x0010,
    VIS72_TESTDIB_Channel_Select_Mod_5      = 0x0020,
    VIS72_TESTDIB_Channel_Select_Mod_6      = 0x0040,
    VIS72_TESTDIB_Channel_Select_Mod_7      = 0x0080,
    VIS72_TESTDIB_Channel_Select_Mod_8      = 0x0100,
    VIS72_TESTDIB_Channel_Select_Mod_9      = 0x0200,
    VIS72_TESTDIB_Channel_Select_Mod_10     = 0x0400,
    VIS72_TESTDIB_Channel_Select_Mod_11     = 0x0800,
    VIS72_TESTDIB_Channel_Select_Mod_12     = 0x1000,
    VIS72_TESTDIB_Channel_Select_Mod_13     = 0x2000,
    VIS72_TESTDIB_Channel_Select_Mod_14     = 0x4000,
    VIS72_TESTDIB_Channel_Select_Mod_15     = 0x8000,
    VIS72_TESTDIB_Channel_Select_Mod_All    = 0x10000
} VIS72_TESTDIB_Channel_Select_Module;
inline VIS72_TESTDIB_Channel_Select_Module operator|(VIS72_TESTDIB_Channel_Select_Module left, VIS72_TESTDIB_Channel_Select_Module right) { return VIS72_TESTDIB_Channel_Select_Module(int(left)|int(right)); }

//VIS72_TESTDIB_channel_selection
typedef enum VIS72_TESTDIB_Channel_Select_MI {
    VIS72_TESTDIB_Channel_Select_MI_None    = 0x0000,
    VIS72_TESTDIB_Channel_Select_MI_0       = 0x0001,
    VIS72_TESTDIB_Channel_Select_MI_1       = 0x0002,
    VIS72_TESTDIB_Channel_Select_MI_2       = 0x0004,
    VIS72_TESTDIB_Channel_Select_MI_3       = 0x0008,
    VIS72_TESTDIB_Channel_Select_MI_4       = 0x0010,
    VIS72_TESTDIB_Channel_Select_MI_5       = 0x0020,
    VIS72_TESTDIB_Channel_Select_MI_6       = 0x0040,
    VIS72_TESTDIB_Channel_Select_MI_7       = 0x0080,
    VIS72_TESTDIB_Channel_Select_MI_8       = 0x0100,
    VIS72_TESTDIB_Channel_Select_MI_9       = 0x0200,
    VIS72_TESTDIB_Channel_Select_MI_10      = 0x0400,
    VIS72_TESTDIB_Channel_Select_MI_11      = 0x0800,
    VIS72_TESTDIB_Channel_Select_MI_12      = 0x1000,
    VIS72_TESTDIB_Channel_Select_MI_13      = 0x2000,
    VIS72_TESTDIB_Channel_Select_MI_14      = 0x4000,
    VIS72_TESTDIB_Channel_Select_MI_15      = 0x8000
} VIS72_TESTDIB_Channel_Select_MI;


// VIS72_TESTDIB_POWERSUPPLY_PCL_Mode
typedef enum VIS72_TESTDIB_BREAKER_PCL_Mode {
    VIS72_TESTDIB_BREAKER_PCL_Mode_Connect                      =   0x0000,
    VIS72_TESTDIB_BREAKER_PCL_Mode_Disconnect                   =   0x0001,
}VIS72_TESTDIB_BREAKER_PCL_Mode;

// VIS72_TESTDIB Individual Channel Load Resistor
typedef enum VIS72_TESTDIB_ICL_Resistor {
    VIS72_TESTDIB_ICL_R_None        = 0x000,
    VIS72_TESTDIB_ICL_R_0R          = 0x001,
    VIS72_TESTDIB_ICL_R_800R        = 0x002,
    VIS72_TESTDIB_ICL_R_12R         = 0x004,
    VIS72_TESTDIB_ICL_R_2R5         = 0x008,
    VIS72_TESTDIB_ICL_R_25R         = 0x010
} VIS72_TESTDIB_ICL_Resistor;
inline VIS72_TESTDIB_ICL_Resistor operator|(VIS72_TESTDIB_ICL_Resistor left, VIS72_TESTDIB_ICL_Resistor right) { return VIS72_TESTDIB_ICL_Resistor(int(left)|int(right)); }

// VIS72_TESTDIB Individual Channel Load Capacitor
typedef enum VIS72_TESTDIB_ICL_Capacitor_t {
    VIS72_TESTDIB_ICL_C_None        = 0x00,
    VIS72_TESTDIB_ICL_C_100uF       = 0x01,
    VIS72_TESTDIB_ICL_C_1uF         = 0x02,
    VIS72_TESTDIB_ICL_C_100nF       = 0x04
} VIS72_TESTDIB_ICL_Capacitor;
inline VIS72_TESTDIB_ICL_Capacitor operator|(VIS72_TESTDIB_ICL_Capacitor left, VIS72_TESTDIB_ICL_Capacitor right) { return VIS72_TESTDIB_ICL_Capacitor(int(left)|int(right)); }



class TESTDIB_RESISTOR
{
    public:
    TESTDIB_RESISTOR();
    ~TESTDIB_RESISTOR(){}
    double resistorValueIdeal;  //Ideal resistorvalue in Ohm
    double resistorValueReal; //real value
    int cbitIndex;  //cbitIndex to switch this resistor on or off
    double maxCurrent; //maximum current 
    std::string name;
    TESTDIB_RESISTOR( double resistorValueIdeal, double resistorValueReal, int cbitIndex, double maxCurrent, std::string name )
        : resistorValueIdeal( resistorValueIdeal ),
          resistorValueReal( resistorValueReal ),
          cbitIndex( cbitIndex ),
          maxCurrent( maxCurrent ),
          name( name ){}
};

class TESTDIB_CAPACITOR
{
    public:
    TESTDIB_CAPACITOR();
    ~TESTDIB_CAPACITOR(){}
    double capacitorValueIdeal;  //Ideal resistorvalue in Ohm
    double capacitorValueReal; //real value
    int cbitIndex;  //cbitIndex to switch this resistor on or off
    std::string name;
    TESTDIB_CAPACITOR( double capacitorValueIdeal, double capacitorValueReal, int cbitIndex, std::string name )
        : capacitorValueIdeal( capacitorValueIdeal ),
          capacitorValueReal( capacitorValueReal ),
          cbitIndex( cbitIndex ),
          name( name ){}
};

class TESTDIB_CHANNEL
{
    public:
    TESTDIB_CHANNEL();
    ~TESTDIB_CHANNEL(){}
    int cbitIndex;  //cbitIndex to switch this resistor on or off
    std::string name;
    TESTDIB_CHANNEL( int cbitIndex, std::string name )
        : cbitIndex( cbitIndex ),
          name( name ){}
};

typedef enum VIS72_TESTDIB_DMM_Measurement_Mode {
    VIS72_TESTDIB_DMM_None                      =   0x0000,
    VIS72_TESTDIB_DMM_4_Wire_Resistance         =   0x0001,
    VIS72_TESTDIB_DMM_DCVoltage_Meas            =   0x0002,
    VIS72_TESTDIB_DMM_Low_Resistance_Meas       =   0x0004
}VIS72_TESTDIB_DMM_Measurement_Mode;

// VIS72_TESTDIB_Select_MI_Load MI_Resistor
typedef enum VIS72_TESTDIB_MI_Resistor {
    VIS72_TESTDIB_MI_R_None         = 0x00000,
    VIS72_TESTDIB_MI_R_0R           = 0x00001,
    VIS72_TESTDIB_MI_R_800R         = 0x00002,
    VIS72_TESTDIB_MI_R_400R         = 0x00004,
    VIS72_TESTDIB_MI_R_200R         = 0x00008,
    VIS72_TESTDIB_MI_R_100R_10W     = 0x00010,
    VIS72_TESTDIB_MI_R_50R          = 0x00020,
    VIS72_TESTDIB_MI_R_100R         = 0x00040,
    VIS72_TESTDIB_MI_R_25R          = 0x00080,
    VIS72_TESTDIB_MI_R_12R5         = 0x00100,
    VIS72_TESTDIB_MI_R_6R2          = 0x00200,
    VIS72_TESTDIB_MI_R_8K2          = 0x00400,
    VIS72_TESTDIB_MI_R_1K           = 0x00800,
    VIS72_TESTDIB_MI_R_82K          = 0x01000,
    VIS72_TESTDIB_MI_R_10K          = 0x02000,
    VIS72_TESTDIB_MI_R_820K         = 0x04000,
    VIS72_TESTDIB_MI_R_100K         = 0x08000,
    VIS72_TESTDIB_MI_R_3M9          = 0x10000,
    VIS72_TESTDIB_MI_R_500K         = 0x20000
} VIS72_TESTDIB_MI_Resistor;
inline VIS72_TESTDIB_MI_Resistor operator|(VIS72_TESTDIB_MI_Resistor left, VIS72_TESTDIB_MI_Resistor right) { return VIS72_TESTDIB_MI_Resistor(int(left)|int(right)); }

// VIS72_TESTDIB_Select_Module_Variant
typedef enum VIS72_TESTDIB_Module_Variant {
    VIS72_TESTDIB_Module_1          = 0x00001,
    VIS72_TESTDIB_Module_2          = 0x00002,
    VIS72_TESTDIB_Module_3          = 0x00004,
    VIS72_TESTDIB_Module_4          = 0x00008,
    VIS72_TESTDIB_Module_5          = 0x00010,
    VIS72_TESTDIB_Module_6          = 0x00020,
    VIS72_TESTDIB_Module_7          = 0x00040,
    VIS72_TESTDIB_Mod_None          = 0x00080
} VIS72_TESTDIB_Module_Variant;

// VIS72_TESTDIB_PCL_Resistor
typedef enum VIS72_TESTDIB_PCL_Resistor {
    VIS72_TESTDIB_PCL_R_None    = 0x00000,
    VIS72_TESTDIB_PCL_R_0R      = 0x00001,
    VIS72_TESTDIB_PCL_R_0R25    = 0x00002,
    VIS72_TESTDIB_PCL_R_0R5     = 0x00004,
    VIS72_TESTDIB_PCL_R_1R      = 0x00008,
    VIS72_TESTDIB_PCL_R_2R      = 0x00010,
    VIS72_TESTDIB_PCL_R_4R      = 0x00020,
    VIS72_TESTDIB_PCL_R_8R      = 0x00040,
    VIS72_TESTDIB_PCL_R_16R     = 0x00080,
    VIS72_TESTDIB_PCL_R_40R     = 0x00100,
    VIS72_TESTDIB_PCL_R_20R     = 0x00200,
    VIS72_TESTDIB_PCL_R_10R     = 0x00400,
    VIS72_TESTDIB_PCL_R_12R5    = 0x00800,
    VIS72_TESTDIB_PCL_R_6R25    = 0x01000,
    VIS72_TESTDIB_PCL_R_3R125   = 0x02000,
    VIS72_TESTDIB_PCL_R_2R5     = 0x04000,
    VIS72_TESTDIB_PCL_R_1R25    = 0x08000,
    VIS72_TESTDIB_PCL_R_0R625   = 0x10000,
} VIS72_TESTDIB_PCL_Resistor;
inline VIS72_TESTDIB_PCL_Resistor operator|(VIS72_TESTDIB_PCL_Resistor left, VIS72_TESTDIB_PCL_Resistor right) { return VIS72_TESTDIB_PCL_Resistor(int(left)|int(right)); }

// VIS72_TESTDIB_Select_MI_Load MI_Capacitor
typedef enum VIS72_TESTDIB_MI_Capacitor {
    VIS72_TESTDIB_MI_C_None = 0x0000,
    VIS72_TESTDIB_MI_C_10n  = 0x0100,
    VIS72_TESTDIB_MI_C_100n = 0x0200
} VIS72_TESTDIB_MI_Capacitor;

typedef enum VIS72_TESTDIB_Gang_Resistor {
    //variant 1
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_None     = 0x0000,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R       = 0x0001,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_2R5      = 0x0002,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R       = 0x0004,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R625    = 0x0008,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R3125   = 0x0010,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R156    = 0x0020,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R077    = 0x0040,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R      = 0x0080,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_6R       = 0x0100,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_3R       = 0x0200,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5      = 0x0400,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R75     = 0x0800,
    VIS72_TESTDIB_Gang_Resistor_Variant1_R_DNP      = 0x1000,

    //variant 2
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_None     = 0x0000,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R       = 0x0001,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_12R      = 0x0002,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88     = 0x0004,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R03     = 0x0008,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_1R49     = 0x0010,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R757    = 0x0020,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R375    = 0x0040,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R      = 0x0080,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_30R      = 0x0100,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_15R      = 0x0200,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_7R5      = 0x0400,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R75     = 0x0800,
    VIS72_TESTDIB_Gang_Resistor_Variant2_R_DNP      = 0x1000,

    //variant 3
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_None     = 0x0000,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_0R       = 0x0001,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_800R     = 0x0002,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R     = 0x0004,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_200R     = 0x0008,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_100R     = 0x0010,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_50R      = 0x0020,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_25R      = 0x0040,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9      = 0x0080,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_2K       = 0x0100,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_1K       = 0x0200,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_500R     = 0x0400,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_250R     = 0x0800,
    VIS72_TESTDIB_Gang_Resistor_Variant3_R_DNP      = 0x1000,

    //variant 4
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_None     = 0x0000,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_0R       = 0x0001,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A    = 0x0002,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A   = 0x0004,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A    = 0x0008,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M      = 0x0010,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B    = 0x0020,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K      = 0x0040,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_B   = 0x0080,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95     = 0x0100,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_8K2      = 0x0200,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_82K      = 0x0400,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_820K     = 0x0800,
    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_B    = 0x1000,

    //variant 5
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_None     = 0x0000,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_0R       = 0x0001,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_100R     = 0x0002,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R      = 0x0004,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_25R      = 0x0008,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_12R5     = 0x0010,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_6R14     = 0x0020,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_3R11     = 0x0040,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_500R     = 0x0080,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_250R     = 0x0100,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_1K4      = 0x0200,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_624R     = 0x0400,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_330R     = 0x0800,
    VIS72_TESTDIB_Gang_Resistor_Variant5_R_DNP      = 0x1000,

    //variant 6
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_None     = 0x0000,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_0R       = 0x0001,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_1K       = 0x0002,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_10K      = 0x0004,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_100K     = 0x0008,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_A   = 0x0010,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_510R     = 0x0020,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_A     = 0x0040,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_A    = 0x0080,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_250K     = 0x0100,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_B     = 0x0200,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_B    = 0x0400,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_B   = 0x0800,
    VIS72_TESTDIB_Gang_Resistor_Variant6_R_2M5      = 0x1000,

    //variant 7
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_None     = 0x0000,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R       = 0x0001,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_25R      = 0x0002,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5     = 0x0004,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_6R22     = 0x0008,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_3R11     = 0x0010,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_1R56     = 0x0020,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R77     = 0x0040,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R     = 0x0080,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_60R      = 0x0100,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_30R      = 0x0200,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_15R      = 0x0400,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_7R8      = 0x0800,
    VIS72_TESTDIB_Gang_Resistor_Variant7_R_DNP      = 0x1000,
            
    VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None   = 0x0000,
    VIS72_TESTDIB_Gang_Resistor_VariantAll_R_0R     = 0x0001
            
}VIS72_TESTDIB_Gang_Resistor;
inline VIS72_TESTDIB_Gang_Resistor operator|(VIS72_TESTDIB_Gang_Resistor left, VIS72_TESTDIB_Gang_Resistor right) { return VIS72_TESTDIB_Gang_Resistor(int(left)|int(right)); }

// VIS72_TESTDIB_Select_Gang_Load Gang_Capacitor
typedef enum VIS72_TESTDIB_Gang_Capacitor {
    VIS72_TESTDIB_Gang_C_None       = 0x0000,
    VIS72_TESTDIB_Gang_C_1640uF_DNF = 0x0001,
    VIS72_TESTDIB_Gang_C_820uF_DNF  = 0x0002,
    VIS72_TESTDIB_Gang_C_470uF      = 0x0004,
    VIS72_TESTDIB_Gang_C_330uF      = 0x0008,
    VIS72_TESTDIB_Gang_C_100uF      = 0x0010,
    VIS72_TESTDIB_Gang_C_10uF       = 0x0020,
    VIS72_TESTDIB_Gang_C_1uF        = 0x0040,
    VIS72_TESTDIB_Gang_C_100nF      = 0x0080,
    VIS72_TESTDIB_Gang_C_10nF       = 0x0100,
    VIS72_TESTDIB_Gang_C_1nF        = 0x0200
} VIS72_TESTDIB_Gang_Capacitor;
inline VIS72_TESTDIB_Gang_Capacitor operator|(VIS72_TESTDIB_Gang_Capacitor left, VIS72_TESTDIB_Gang_Capacitor right) { return VIS72_TESTDIB_Gang_Capacitor(int(left)|int(right)); }

struct SDUCBITmasking{
  int mask1;
  int mask2;
  int mask3;
  int mask4;
  };


struct resistorStruct {
    double resistorValue;
    double resistorValueReal;
    double current;
    double power;
};

class VIS72_TRANSIENT_RANGES_WITH_LOAD
{
public:
    double MI_RANGE;
    double CURRENT_LOW;
    double FV_RANGE;
    double TEST_VOLTAGE;
    VIS72_TESTDIB_MI_Resistor res;
    std::string name;
    std::string resistorName;
    VIS72_TRANSIENT_RANGES_WITH_LOAD( double MI_RANGE, double CURRENT_LOW, double FV_RANGE, double TEST_VOLTAGE, VIS72_TESTDIB_MI_Resistor res, std::string name, std::string resistorName )
        : MI_RANGE( MI_RANGE ),
          CURRENT_LOW( CURRENT_LOW ),
          FV_RANGE( FV_RANGE ),
          TEST_VOLTAGE( TEST_VOLTAGE ),
          res( res ),
          name( name ),
          resistorName( resistorName ){}    
};

class VIS72_PCL_TRANSIENT_RANGES_WITH_LOAD
{
public:
    double FI_RANGE;
    double FI_VOLTAGE;
    double FI_VAL1;
    double FI_VAL2;
    double VLOAD;
    VIS72_TESTDIB_PCL_Resistor res;
    std::string RangeName;
    std::string resistorName;
    int gang;
    VIS72_PCL_TRANSIENT_RANGES_WITH_LOAD( double FI_RANGE, double FI_VOLTAGE, double FI_VAL1, double FI_VAL2, double VLOAD, VIS72_TESTDIB_PCL_Resistor res, std::string RangeName, std::string resistorName, int gang )
        : FI_RANGE( FI_RANGE ),
          FI_VOLTAGE( FI_VOLTAGE ),
          FI_VAL1( FI_VAL1 ),
          FI_VAL2( FI_VAL2 ),
          VLOAD( VLOAD ),
          res( res ),
          RangeName( RangeName ),
          resistorName( resistorName ),
          gang( gang ){}    
};

class VIS72_RESISTORS_IRANGES_GANGING
{
public:
    double resistorValueIdeal;  //Ideal resistorvalue in Ohm
    double resistorValueReal; //real value
    double currentLow;   //current range in mA
    double currentHigh;
    double VOLTAGE_LOW;
    double VOLTAGE_HIGH;
    int MI_AVERAGING;   //dps current measurement
    int module;
    VIS72_TESTDIB_Module_Variant mod;
    VIS72_RESISTORS_IRANGES_GANGING( double resistorValueIdeal, double resistorValueReal, double currentLow, double currentHigh, double VOLTAGE_LOW, double VOLTAGE_HIGH, int MI_AVERAGING, int module, VIS72_TESTDIB_Module_Variant mod )
        : resistorValueIdeal( resistorValueIdeal ),
          resistorValueReal( resistorValueReal ),
          currentLow( currentLow ),
          currentHigh( currentHigh ),
          MI_AVERAGING( MI_AVERAGING ),
          VOLTAGE_LOW( VOLTAGE_LOW ),
          VOLTAGE_HIGH( VOLTAGE_HIGH ),
          mod( mod ),
          module( module ){}
};


class VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD
{
public:
    double MI_RANGE;
    double CURRENT_LOW;
    double FV_RANGE;
    double TEST_VOLTAGE;
    VIS72_TESTDIB_Gang_Resistor res1;
    VIS72_TESTDIB_Gang_Resistor res2;
    VIS72_TESTDIB_Module_Variant mod;
    std::string name;
    std::string resistorName1;
    std::string resistorName2;
    int gang;
    VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( double MI_RANGE, double CURRENT_LOW, double FV_RANGE, double TEST_VOLTAGE, VIS72_TESTDIB_Gang_Resistor res1, VIS72_TESTDIB_Gang_Resistor res2, VIS72_TESTDIB_Module_Variant mod, std::string name, std::string resistorName1, std::string resistorName2, int gang  )
        : MI_RANGE( MI_RANGE ),
          CURRENT_LOW( CURRENT_LOW ),
          FV_RANGE( FV_RANGE ),
          TEST_VOLTAGE( TEST_VOLTAGE ),
          res1( res1 ),
          res2( res2 ),
          mod( mod ),
          name( name ),
          resistorName1( resistorName1 ),
          resistorName2( resistorName2 ),
          gang(gang) {}    
};


class VIS72_TRANSIENT_CAPACITORS
{
    public:
        VIS72_TESTDIB_Gang_Capacitor cap;
        std::string name;
        double value;
    VIS72_TRANSIENT_CAPACITORS( VIS72_TESTDIB_Gang_Capacitor cap, std::string name, double value )
        :   cap( cap ),
            name( name ),
            value( value ){}
};

class VIS72_GANG_MODULE_VARIANTS
{
    public:
        VIS72_TESTDIB_Module_Variant var;
        int modIndex;
    VIS72_GANG_MODULE_VARIANTS( VIS72_TESTDIB_Module_Variant var, int modIndex )
            : var( var ),
              modIndex( modIndex ){}
    
};

namespace LTXC 
{
  namespace PHX_VIS72 
  {
    class LoadBoardSupport
    {
        public:
            LoadBoardSupport();
            virtual ~LoadBoardSupport();

            void disconnect_DMM_and_all_Loads( void );
            void connect_ICL_Load(  const VIS72_TESTDIB_Channel_Select_ICL chan,
                                const VIS72_TESTDIB_ICL_Resistor res,
                                const VIS72_TESTDIB_ICL_Capacitor cap );
            bool connect_DMM_to_Icl( const VIS72_TESTDIB_Channel_Select_ICL chan,
                              const VIS72_TESTDIB_ICL_Resistor res,
                              const VIS72_TESTDIB_DMM_ICL_Measurement_Mode mode );
            bool connect_PCL_Load(  const VIS72_TESTDIB_Channel_Select_PCL chan,
                                                const VIS72_TESTDIB_PCL_Resistor res );
            bool connect_DMM_to_Pcl( const VIS72_TESTDIB_PCL_Resistor res,
                              const VIS72_TESTDIB_DMM_PCL_Measurement_Mode mode );
            bool connect_PowerSupply_to_Pcl( const VIS72_TESTDIB_POWERSUPPLY_PCL_Mode mode );
            void connect_Breaker( bool connect );
            bool connect_MI_Load(   const VIS72_TESTDIB_Channel_Select_MI chan,
                                    const VIS72_TESTDIB_MI_Resistor res,
                                    const VIS72_TESTDIB_MI_Capacitor cap,
                                    const bool with_disconnect_loads_before_connect = true );
            bool connect_DMM_to_MI(  const VIS72_TESTDIB_MI_Resistor res,
                                 const VIS72_TESTDIB_DMM_MI_Measurement_Mode mode );
            bool connect_MOD_Load(  const VIS72_TESTDIB_Module_Variant var,
                                    const VIS72_TESTDIB_Channel_Select_Module chan,
                                    const VIS72_TESTDIB_Gang_Resistor res,
                                    const VIS72_TESTDIB_Gang_Capacitor cap,
                                    const bool with_disconnect_loads_before_connect = true,
                                    const bool keep_capacitor_connected = false );

            bool connect_MOD_Short( bool connect, const VIS72_TESTDIB_Module_Variant &mod  );
            
            bool connect_DMM_to_Module( const VIS72_TESTDIB_Module_Variant var,
                                        const VIS72_TESTDIB_Gang_Resistor res,
                                        const VIS72_TESTDIB_DMM_Mod_Measurement_Mode mode );
            void retrieveGangResValue( const VIS72_TESTDIB_Module_Variant var,
                                                const VIS72_TESTDIB_Gang_Resistor res,
                                                resistorStruct &x );
            double retrieveGangCapValue( const VIS72_TESTDIB_Gang_Capacitor cap );
            void retrievePclResValue( const VIS72_TESTDIB_PCL_Resistor res, resistorStruct &x );
            void retrieveMiResValue( const VIS72_TESTDIB_MI_Resistor res, resistorStruct &x );
            double retrieveIclResValue( const VIS72_TESTDIB_ICL_Resistor res, resistorStruct &x );
            void connect_EX_DPS_to_LOS_MI( bool connect );
            void disable_cbits( SDUCBITmasking mask );
            void enable_cbits( SDUCBITmasking mask );
            void disable_cbits( BoolS1D mask );
            void set_cbit( int index );
            void clear_cbit( int index );
            void enable_cbits( BoolS1D mask );
            void init_VIS72_TESTDIB( );
            bool retrieveGangResistorValues( double resValues[], int variant , bool real );
            UnsignedS  retreiveGangModuleVariant( void );
            static void getDpsIRangeTransientsWithLoad( std::vector<VIS72_TRANSIENT_RANGES_WITH_LOAD> &ranges  );
            static void getGangIRangesandAveraging( std::vector<VIS72_RESISTORS_IRANGES_GANGING> &ranges );
            static void getDpsIclampRecoveryTransient( std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD> &ranges );
            bool installGangModule( const VIS72_TESTDIB_Module_Variant &mod, const VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD &ranges );
            bool installGangModule( const VIS72_RESISTORS_IRANGES_GANGING &ranges );
            void disableAllGangLoadsAndGangCapacitors( void );
            void disableAllGangLoadsAndGangCapacitors( const VIS72_TESTDIB_Module_Variant &mod, const bool keep_capacitor_connected = false );
            void getGangModuleVariant( std::vector<VIS72_GANG_MODULE_VARIANTS> &mod );
            void connectGangCbits( const BoolS1D indexMask, const VIS72_TESTDIB_Module_Variant &mod, const bool connect  );
            VIS72_DCVTASK_SELECTION_MODE determineGangSelectionMode( int gang );
            void getCompensationSettings( std::vector<VI_COMPENSATION_TYPE> &ranges );
            double getGangCapacitorValue( VIS72_TESTDIB_Gang_Capacitor cap );
        private:

        };

    }
}
