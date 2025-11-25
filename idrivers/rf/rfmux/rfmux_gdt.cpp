/*
 * @file rfmux_gdt.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          03/20/2023           Created.
 *
 */

#include "rfmux_driver.h"
#include "rfmux_gdt.h"
#include "support_lib/prism/idriver/prismGdtSupport.h"
#include <string>

#define NO_PIN_SELECTED "   ---"

using namespace LTXC;
using namespace LTXC::PHX_PRISM;
using namespace RFMUX;

extern UTL_PROPERTY_MANAGER *RFPropertyManager;

namespace
{
    StringS GetRDPortName(int port)
    {
        static StringS Names[8] = {"J25", "J26", "J27", "J28", "J29", "J30", "J31", "J32"};
        if (port < 8)
            return Names[port];

        return NO_PIN_SELECTED;
    }
};
//-----------------------------------------------------------------------------
// RF_GDT::InitializeSpecific()
//-----------------------------------------------------------------------------
//
void RFMUX_GDT_Instrument::InitializeSpecific(void)
{

#if 0
    printf("\n *****     Calling  RFMUX_GDT_Instrument::Initialize () \n");
#endif

    RegisterProperty(RF_GDT_PR_PORTEXP_PORTA_NUM, new UTL_GDT_PROPERTY("PortExpPortA", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port A numbering"));
    RegisterProperty(RF_GDT_PR_PORTEXP_PORTA_MODE, new UTL_GDT_PROPERTY("PortExpPortAMode", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port A Mode"));

    RegisterProperty(RF_GDT_PR_PORTEXP_PORTB_NUM, new UTL_GDT_PROPERTY("PortExpPortB", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port B numbering"));
    RegisterProperty(RF_GDT_PR_PORTEXP_PORTB_MODE, new UTL_GDT_PROPERTY("PortExpPortBMode", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port B Mode"));

    RegisterProperty(RF_GDT_PR_PORTEXP_PORTC_NUM, new UTL_GDT_PROPERTY("PortExpPortC", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port C numbering"));
    RegisterProperty(RF_GDT_PR_PORTEXP_PORTC_MODE, new UTL_GDT_PROPERTY("PortExpPortCMode", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port C Mode"));

    RegisterProperty(RF_GDT_PR_PORTEXP_PORTD_NUM, new UTL_GDT_PROPERTY("PortExpPortD", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port D numbering"));
    RegisterProperty(RF_GDT_PR_PORTEXP_PORTD_MODE, new UTL_GDT_PROPERTY("PortExpPortDMode", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port D Mode"));

    RegisterProperty(RF_GDT_PR_PORTEXP_PORTE_NUM, new UTL_GDT_PROPERTY("PortExpPortE", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port E numbering"));
    RegisterProperty(RF_GDT_PR_PORTEXP_PORTE_MODE, new UTL_GDT_PROPERTY("PortExpPortEMode", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp Port E Mode"));

    RegisterProperty(RF_GDT_PR_PORTEXP_PATH_SWITCH, new UTL_GDT_PROPERTY("SW_PortExp_Path_Select", GDT_PROPERTY_TYPE_UINT, NULL, false, "Mux or Split or Bypass Path Select Switch"));
    RegisterProperty(RF_GDT_PR_PORTEXP_MUXPATH_SWITCH, new UTL_GDT_PROPERTY("SW_PortExp_Mux_Path_Select", GDT_PROPERTY_TYPE_UINT, NULL, false, "Mux Path Select Switch"));
    RegisterProperty(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT1, new UTL_GDT_PROPERTY("SW_PortExp_Mux_Split_Port1", GDT_PROPERTY_TYPE_UINT, NULL, false, "Mux or Split Select Switch Port1 "));
    RegisterProperty(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT2, new UTL_GDT_PROPERTY("SW_PortExp_Mux_Split_Port2", GDT_PROPERTY_TYPE_UINT, NULL, false, "Mux or Split Select Switch Port2 "));
    RegisterProperty(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT3, new UTL_GDT_PROPERTY("SW_PortExp_Mux_Split_Port3", GDT_PROPERTY_TYPE_UINT, NULL, false, "Mux or Split Select Switch Port3 "));
    RegisterProperty(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT4, new UTL_GDT_PROPERTY("SW_PortExp_Mux_Split_Port4", GDT_PROPERTY_TYPE_UINT, NULL, false, "Mux or Split Select Switch Port4 "));

    RegisterProperty(RF_GDT_PR_PORTEXP_RD_PORT_NUM, new UTL_GDT_PROPERTY("PortExp_RD_PortNum", GDT_PROPERTY_TYPE_ENUM, NULL, false, "PortExp RedDragon Port Num"));
    RegisterProperty(RF_GDT_PR_PORTEXP_LEVEL_TONE1,				new UTL_GDT_PROPERTY( "Port_Level_Tone1",				GDT_PROPERTY_TYPE_FLOAT,	"dBm",	true,	"User Level Tone1"  ) );
    RegisterProperty(RF_GDT_PR_PORTEXP_FREQ_TONE1,				new UTL_GDT_PROPERTY( "Port_Freq_Tone1",				GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"User Freq Tone1"  ) );
    RegisterProperty(RF_GDT_PR_PORTEXP_LEVEL_TONE2,				new UTL_GDT_PROPERTY( "Port_Level_Tone2",				GDT_PROPERTY_TYPE_FLOAT,	"dBm",	true,	"User Level Tone2"  ) );
    RegisterProperty(RF_GDT_PR_PORTEXP_FREQ_TONE2,				new UTL_GDT_PROPERTY( "Port_Freq_Tone2",				GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"User Freq Tone2"  ) );

    RegisterProperty(RF_GDT_PR_PORTEXP_DSA1,      new UTL_GDT_PROPERTY( "Port_Dsa1",     GDT_PROPERTY_TYPE_FLOAT, NULL, false, "DSA value for Port A"  ) );
    RegisterProperty(RF_GDT_PR_PORTEXP_DSA2,						new UTL_GDT_PROPERTY( "Port_Dsa2",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Port B"  ) );
    RegisterProperty(RF_GDT_PR_PORTEXP_DSA3,						new UTL_GDT_PROPERTY( "Port_Dsa3",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Port C"  ) );
    RegisterProperty(RF_GDT_PR_PORTEXP_DSA4,						new UTL_GDT_PROPERTY( "Port_Dsa4",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Port D"  ) );

    // register all the GDT panels for the hardware type
    //
    RegisterPanel(_driverName, RF_GDT_PANEL_SOURCE_A, new UTL_GDT_PANEL("Tone 1", "reddragon_toneA.xml", "RF Tone 1", GetHardwareType()));
    RegisterPanel(_driverName, RF_GDT_PANEL_SOURCE_B, new UTL_GDT_PANEL("Tone 2", "reddragon_toneB.xml", "RF Tone 2", GetHardwareType()));
    RegisterPanel(_driverName, RF_GDT_PANEL_PORT_MODULE, new UTL_GDT_PANEL("Port Module", "reddragon_port_module.xml", "RF Port Module", GetHardwareType()));
    RegisterPanel(_driverName, RF_GDT_PANEL_IF_DIGITIZER, new UTL_GDT_PANEL("IF / Dig", "reddragon_if_digitizer.xml", "RF IF / Digitizer", GetHardwareType()));
    RegisterPanel(_driverName, RF_GDT_PANEL_IF_DIGITIZER + 1, new UTL_GDT_PANEL("PortExp Module", "rfmux_module.xml", "RF PortExp Module", GetHardwareType()));

    // register all possible enum values for this physical GDT instrument
    // setup mode
    const char *setup_mode[] = {"RF_SOURCE_CW",
                                "RF_SOURCE_2TONE",
                                "RF_SOURCE_MOD",
                                "RF_SOURCE_2TONE_MOD",
                                "RF_SOURCE_2TONE_CW_MOD",
                                "RF_SOURCE_NOISE",
                                "RF_SOURCE_AWG_RESERVED",
                                "RF_MEASURE",
                                "RF_MEASURE_VECTOR",
                                "RF_MEASURE_DIG_RESERVED"};
    LoadEnumsChar(RF_GDT_PR_SOURCE_SETUP_MODE, 6, setup_mode);
    LoadEnumsChar(RF_GDT_PR_MEASURE_SETUP_MODE, 2, setup_mode + 7);

    // resource mode
    //
    const char *resource_mode[] = {"RF_GEN_PER_PORT", "RF_GEN_SPLIT", "RF_GEN_PER_PORT_LOCKED", "RF_GEN_SPLIT_LOCKED"};
    LoadEnumsChar(RF_GDT_PR_SOURCE_SETUP_GEN_MODE, 4, resource_mode);

    //	path mode
    //
    StringS1D pathMode(3);
    pathMode[0] = "RF_PATH_NORMAL";
    pathMode[1] = "RF_PATH_LOCKED";
    LoadEnums(RF_GDT_PR_SOURCE_PATH_MODE, pathMode);
    LoadEnums(RF_GDT_PR_MEASURE_PATH_MODE, pathMode);

    //	measure mode
    //
    StringS1D measureMode(3);
    measureMode[0] = "RF_SCALAR";
    measureMode[1] = "RF_INCIDENT";
    measureMode[2] = "RF_REFLECTED";
    LoadEnums(RF_GDT_PR_MEAS_MODE, measureMode);

    //	measure performance
    //
    StringS1D measurePerf(2);
    measurePerf[0] = "HIGH_LINEARITY";
    measurePerf[1] = "HIGH_SNR";
    LoadEnums(RF_GDT_PR_MEAS_PERFORMANCE, measurePerf);

    //	dig mode
    //
    StringS1D digMode(3);
    digMode[0] = "RF_DIG_NORMAL";
    digMode[1] = "RF_DIG_UNDER_SAMPLE";
    digMode[2] = "RF_DIG_DOWN_CONVERSION";
    LoadEnums(RF_GDT_PR_MEAS_DIG_MODE, digMode);

    //	dig precision
    //
    StringS1D digPrecision(2);
    digPrecision[0] = "RF_LOW_PRECISION";
    digPrecision[1] = "RF_HIGH_PRECISION";
    LoadEnums(RF_GDT_PR_DIGITIZER_PRECISION, digPrecision);

    //	one port vector result type
    //
    StringS1D resultType(6);
    resultType[0] = "RF_VECTOR_CARTESIAN";
    resultType[1] = "RF_VECTOR_LOG_POLAR";
    resultType[2] = "RF_VECTOR_POLAR";
    resultType[3] = "RF_VECTOR_VSWR";
    resultType[4] = "RF_VECTOR_RETURN_LOSS";
    resultType[5] = "RF_VECTOR_RAW";
    LoadEnums(RF_GDT_PR_ONE_PORT_RESULT_TYPE, resultType);

    //	one port vector data mode
    //
    StringS1D dataMode(2);
    dataMode[0] = "RF_DATA_CALIBRATED";
    dataMode[1] = "RF_DATA_RAW";
    LoadEnum(RF_GDT_PR_ONE_PORT_DATA_MODE, 0, dataMode[0], RF_DATA_CALIBRATED);
    LoadEnum(RF_GDT_PR_ONE_PORT_DATA_MODE, 1, dataMode[1], RF_DATA_RAW);

    //	measure averages mode
    //
    StringS1D measAveMode(2);
    measAveMode[0] = "RF_AVERAGE_UTP";
    measAveMode[1] = "RF_AVERAGE_POWER";
    LoadEnums(RF_GDT_PR_MEAS_AVERAGE_MODE, measAveMode);
    LoadEnums(RF_GDT_PR_DIGITIZER_AVERAGE_MODE, measAveMode);

    //	measure filter
    //
    StringS1D measFilter(4);
    measFilter[0] = "RF_FILTER_BAND_PASS";
    measFilter[1] = "RF_FILTER_LOW_PASS";
    measFilter[2] = "RF_FILTER_HIGH_PASS";
    measFilter[3] = "RF_FILTER_NONE";
    LoadEnums(RF_GDT_PR_MEAS_FILTER_TYPE, measFilter);

    //	frequency type
    //
    StringS1D frequencyType(2);
    frequencyType[0] = "RF_IF_FREQUENCY";
    frequencyType[1] = "RF_LO_FREQUENCY";
    LoadEnums(RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO, frequencyType);

    //	modulation mode
    //
    StringS1D modulationMode(3);
    modulationMode[0] = "RF_MODULATION_I";
    modulationMode[1] = "RF_MODULATION_Q";
    modulationMode[2] = "RF_MODULATION_I_Q";
    LoadEnums(RF_GDT_PR_TONE1_AWG_MODULATION_MODE, modulationMode);
    LoadEnums(RF_GDT_PR_TONE2_AWG_MODULATION_MODE, modulationMode);

    StringS1D awgConnectMode(4);
    awgConnectMode[0] = "RF_MODULATION_I";
    awgConnectMode[1] = "RF_MODULATION_Q";
    awgConnectMode[2] = "RF_MODULATION_I_Q";
    awgConnectMode[3] = "DISCONNECTED";
    LoadEnums(RF_GDT_PR_TONE1_AWG_CONNECT_MODE, awgConnectMode);
    LoadEnums(RF_GDT_PR_TONE2_AWG_CONNECT_MODE, awgConnectMode);

    //	jump mode
    //
    StringS1D jumpMode(2);
    jumpMode[0] = "DSP_JUMP_IMMEDIATE";
    jumpMode[1] = "DSP_JUMP_SEAMLESS";
    LoadEnums(RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE, jumpMode);
    LoadEnums(RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE, jumpMode);
    LoadEnums(RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE, jumpMode);
    LoadEnums(RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE, jumpMode);

    //	Q mode
    //
    StringS1D QMode(2);
    QMode[0] = "DSP_Q_NORMAL";
    QMode[1] = "DSP_Q_INVERTED";
    LoadEnums(RF_GDT_PR_TONE1_AWG_WAVEFORM_QMODE, QMode);
    LoadEnums(RF_GDT_PR_TONE2_AWG_WAVEFORM_QMODE, QMode);

    //	sampling mode
    //
    StringS1D samplingMode(3);
    samplingMode[0] = "RF_SAMPLING_AUTO";
    samplingMode[1] = "RF_MINMUM_INTERPOLATION";
    samplingMode[2] = "RF_ZERO_ORDER_HOLD";
    LoadEnums(RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I, samplingMode);
    LoadEnums(RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q, samplingMode);
    LoadEnums(RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I, samplingMode);
    LoadEnums(RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q, samplingMode);

    //	measure type
    //
    StringS1D measureType(2);
    measureType[0] = "RESBW";
    measureType[1] = "USER";
    LoadEnums(RF_GDT_PR_MEAS_RESBW_USER_MODE, measureType);

    //	triggering
    //
    StringS1D triggerState(2);
    triggerState[0] = "CONNECT_OFF";
    triggerState[1] = "CONNECT_ON";
    LoadEnums(RF_GDT_PR_TONE1_START_TRIGGER_I, triggerState);
    LoadEnums(RF_GDT_PR_TONE1_START_TRIGGER_Q, triggerState);
    LoadEnums(RF_GDT_PR_TONE1_NEXT_TRIGGER_I, triggerState);
    LoadEnums(RF_GDT_PR_TONE1_NEXT_TRIGGER_Q, triggerState);
    LoadEnums(RF_GDT_PR_TONE2_START_TRIGGER_I, triggerState);
    LoadEnums(RF_GDT_PR_TONE2_START_TRIGGER_Q, triggerState);
    LoadEnums(RF_GDT_PR_TONE2_NEXT_TRIGGER_I, triggerState);
    LoadEnums(RF_GDT_PR_TONE2_NEXT_TRIGGER_Q, triggerState);
    LoadEnums(RF_GDT_PR_DIGITIZER_START_TRIGGER, triggerState);

#if 0
    //	noise measure type
    //
    StringS1D noiseMeasureType( 3 );
    noiseMeasureType[ 0 ] = "RF_NOISE_FIGURE";
    noiseMeasureType[ 1 ] = "RF_NOISE_FACTOR";
    noiseMeasureType[ 2 ] = "RF_NOISE_GAIN";
    LoadEnums( RF_GDT_PR_NOISE_RESULT_TYPE, noiseMeasureType );
#endif

#if 0
    //	up carrier qmode
    //
    StringS1D upCarrierQmode( 2 );
    upCarrierQmode[ 0 ] = "DSP_Q_NORMAL";
    upCarrierQmode[ 1 ] = "DSP_Q_INVERTED";
    LoadEnums( RF_GDT_PR_AWG_TONE1_UP_CONV_QMODE_I, upCarrierQmode );
    LoadEnums( RF_GDT_PR_AWG_TONE1_UP_CONV_QMODE_Q, upCarrierQmode );
    LoadEnums( RF_GDT_PR_AWG_TONE2_UP_CONV_QMODE_I, upCarrierQmode );
    LoadEnums( RF_GDT_PR_AWG_TONE2_UP_CONV_QMODE_Q, upCarrierQmode );

    //	decimation ratio
    //
    StringS1D decimationRatio( 4 );
    decimationRatio[ 0 ] = "X2";
    decimationRatio[ 1 ] = "X4";
    decimationRatio[ 2 ] = "X8";
    decimationRatio[ 3 ] = "X16";
    LoadEnums( RF_GDT_PR_DIGITIZER_DECIMATION_RATIO, decimationRatio );
#endif

    //	resource (port) numbering
    //
    StringS1D resourceNum(8);
    resourceNum[0] = "RF_1";
    resourceNum[1] = "RF_2";
    resourceNum[2] = "RF_3";
    resourceNum[3] = "RF_4";
    resourceNum[4] = "RF_5";
    resourceNum[5] = "RF_6";
    resourceNum[6] = "RF_7";
    resourceNum[7] = "RF_8";
    LoadEnums(RF_GDT_PR_PORTA_NUM, resourceNum);

    resourceNum[0] = "RF_9";
    resourceNum[1] = "RF_10";
    resourceNum[2] = "RF_11";
    resourceNum[3] = "RF_12";
    resourceNum[4] = "RF_13";
    resourceNum[5] = "RF_14";
    resourceNum[6] = "RF_15";
    resourceNum[7] = "RF_16";
    LoadEnums(RF_GDT_PR_PORTB_NUM, resourceNum);

    resourceNum[0] = "RF_17";
    resourceNum[1] = "RF_18";
    resourceNum[2] = "RF_19";
    resourceNum[3] = "RF_20";
    resourceNum[4] = "RF_21";
    resourceNum[5] = "RF_22";
    resourceNum[6] = "RF_23";
    resourceNum[7] = "RF_24";
    LoadEnums(RF_GDT_PR_PORTC_NUM, resourceNum);

    resourceNum[0] = "RF_25";
    resourceNum[1] = "RF_26";
    resourceNum[2] = "RF_27";
    resourceNum[3] = "RF_28";
    resourceNum[4] = "RF_29";
    resourceNum[5] = "RF_30";
    resourceNum[6] = "RF_31";
    resourceNum[7] = "RF_32";
    LoadEnums(RF_GDT_PR_PORTD_NUM, resourceNum);

    StringS1D resourceNumPortExp(9);
    resourceNumPortExp[0] = "RF_25";
    resourceNumPortExp[1] = "RF_26";
    resourceNumPortExp[2] = "RF_27";
    resourceNumPortExp[3] = "RF_28";
    resourceNumPortExp[4] = "RF_29";
    resourceNumPortExp[5] = "RF_30";
    resourceNumPortExp[6] = "RF_31";
    resourceNumPortExp[7] = "RF_32";
    resourceNumPortExp[8] = "NOT USED";
    // PortExp Ports
    LoadEnums(RF_GDT_PR_PORTEXP_PORTA_NUM, resourceNumPortExp);

    resourceNumPortExp[0] = "RF_33";
    resourceNumPortExp[1] = "RF_34";
    resourceNumPortExp[2] = "RF_35";
    resourceNumPortExp[3] = "RF_36";
    resourceNumPortExp[4] = "RF_37";
    resourceNumPortExp[5] = "RF_38";
    resourceNumPortExp[6] = "RF_39";
    resourceNumPortExp[7] = "RF_40";
    resourceNumPortExp[8] = "NOT USED";
    LoadEnums(RF_GDT_PR_PORTEXP_PORTB_NUM, resourceNumPortExp);

    resourceNumPortExp[0] = "RF_41";
    resourceNumPortExp[1] = "RF_42";
    resourceNumPortExp[2] = "RF_43";
    resourceNumPortExp[3] = "RF_44";
    resourceNumPortExp[4] = "RF_45";
    resourceNumPortExp[5] = "RF_46";
    resourceNumPortExp[6] = "RF_47";
    resourceNumPortExp[7] = "RF_48";
    resourceNumPortExp[8] = "NOT USED";
    LoadEnums(RF_GDT_PR_PORTEXP_PORTC_NUM, resourceNumPortExp);

    resourceNumPortExp[0] = "RF_49";
    resourceNumPortExp[1] = "RF_50";
    resourceNumPortExp[2] = "RF_51";
    resourceNumPortExp[3] = "RF_52";
    resourceNumPortExp[4] = "RF_53";
    resourceNumPortExp[5] = "RF_54";
    resourceNumPortExp[6] = "RF_55";
    resourceNumPortExp[7] = "RF_56";
    resourceNumPortExp[8] = "NOT USED";
    LoadEnums(RF_GDT_PR_PORTEXP_PORTD_NUM, resourceNumPortExp);

    resourceNumPortExp[0] = "RF_57";
    resourceNumPortExp[1] = "RF_58";
    resourceNumPortExp[2] = "RF_59";
    resourceNumPortExp[3] = "RF_60";
    resourceNumPortExp[4] = "RF_61";
    resourceNumPortExp[5] = "RF_62";
    resourceNumPortExp[6] = "RF_63";
    resourceNumPortExp[7] = "RF_64";
    resourceNumPortExp[8] = "NOT USED";
    LoadEnums(RF_GDT_PR_PORTEXP_PORTE_NUM, resourceNumPortExp);

    resourceNum.Resize(33);
    char tempString[16];
    resourceNum[0] = "  ---";

    for (int idx = 0; idx < 32; idx++)
    {
        sprintf(tempString, "RF_%d", idx + 1);
        resourceNum[idx + 1] = tempString;
    }
    LoadEnums(RF_GDT_PR_GEN1_PM1, resourceNum);
    LoadEnums(RF_GDT_PR_GEN1_PM2, resourceNum);
    LoadEnums(RF_GDT_PR_GEN1_PM3, resourceNum);
    LoadEnums(RF_GDT_PR_GEN1_PM4, resourceNum);

    LoadEnums(RF_GDT_PR_GEN2_PM1, resourceNum);
    LoadEnums(RF_GDT_PR_GEN2_PM2, resourceNum);
    LoadEnums(RF_GDT_PR_GEN2_PM3, resourceNum);
    LoadEnums(RF_GDT_PR_GEN2_PM4, resourceNum);

    LoadEnums(RF_GDT_PR_GEN3_PM1, resourceNum);
    LoadEnums(RF_GDT_PR_GEN3_PM2, resourceNum);
    LoadEnums(RF_GDT_PR_GEN3_PM3, resourceNum);
    LoadEnums(RF_GDT_PR_GEN3_PM4, resourceNum);

    LoadEnums(RF_GDT_PR_GEN4_PM1, resourceNum);
    LoadEnums(RF_GDT_PR_GEN4_PM2, resourceNum);
    LoadEnums(RF_GDT_PR_GEN4_PM3, resourceNum);
    LoadEnums(RF_GDT_PR_GEN4_PM4, resourceNum);

    LoadEnums(RF32_GDT_PR_LO_GEN_PM1, resourceNum);
    LoadEnums(RF32_GDT_PR_LO_GEN_PM2, resourceNum);
    LoadEnums(RF32_GDT_PR_LO_GEN_PM3, resourceNum);
    LoadEnums(RF32_GDT_PR_LO_GEN_PM4, resourceNum);
    LoadEnums(RF32_GDT_PR_LO_GEN_PM5, resourceNum);
    LoadEnums(RF32_GDT_PR_LO_GEN_PM6, resourceNum);
    LoadEnums(RF32_GDT_PR_LO_GEN_PM7, resourceNum);
    LoadEnums(RF32_GDT_PR_LO_GEN_PM8, resourceNum);

    //	initialize enums that are to be dynamic
    //
    StringS1D defaultStr(1, "     --------");

    LoadEnums(RF_GDT_PR_SOURCE_SETUP_NAMES, defaultStr);
    LoadEnums(RF_GDT_PR_MEASURE_SETUP_NAMES, defaultStr);
    LoadEnums(RF_GDT_PR_TONE1_AWG_WAVEFORMS, defaultStr);
    LoadEnums(RF_GDT_PR_TONE2_AWG_WAVEFORMS, defaultStr);
    LoadEnums(RF_GDT_PR_TONE1_WAVELET_I_WAVEFORM_NAME, defaultStr);
    LoadEnums(RF_GDT_PR_TONE1_WAVELET_Q_WAVEFORM_NAME, defaultStr);
    LoadEnums(RF_GDT_PR_TONE2_WAVELET_I_WAVEFORM_NAME, defaultStr);
    LoadEnums(RF_GDT_PR_TONE2_WAVELET_Q_WAVEFORM_NAME, defaultStr);
}

void RFMUX_GDT_Instrument::GetProperties(const PinML &Pins)
{
#if 0
    printf("\n *****     Calling  RFMUX_GDT_Instrument::GetProperties () = %d \n", Pins.GetNumPins());
    Pins.Print();
#endif



    UTL_RF_SETUP_MANAGER *RFSetupManager = UTL_RF_SETUP_MANAGER::GetRFSetupManager();

    PinML rd_Pins;
    int npins = Pins.GetNumPins();
    bool pure_native_port = false;
    for (int idx = 0; idx < npins; idx++)
    {
        if (RFSetupManager->SelectPin(Pins[idx], RF_SETUP_SOURCE, false))
        {
            rd_Pins += RFSetupManager->GetCurrentPin(RF_SETUP_SOURCE);
        }

        if (RFSetupManager->SelectPin(Pins[idx], RF_SETUP_MEASURE, false))
        {
            rd_Pins += RFSetupManager->GetCurrentPin(RF_SETUP_MEASURE);
        }
    }

    if (rd_Pins.GetNumPins() <= 0)
    {
        return; // this shouldn't happen
    }

    const SiteIter isite = ActiveSites.Begin(); //	only one site at a time passes into GetProperties

    StringS1D setups = UTL_RF::GetSetups();
    int numSetups = setups.GetSize();
    std::string setup[2];
    RFSetupModeS2D setupMode(2, npins);
    if (numSetups > 0)
    {
        for (short type = RF_SETUP_SRC; type <= RF_SETUP_MSR; type++)
        {
            setup[type - 1] = RFSetupManager->GetSetupName(type);
            if (!setup[type - 1].empty())
            {
                for (short index = 0; index < npins; index++)
                {
                    if (RFSetupManager->SelectPin(Pins[index], type, false))
                    {
                        setupMode[type - 1][index] = RFSetupManager->GetSetupMode(type);
                    }
                }
            }
        }
    }

    // check pins
    //
    BoolS1D pinUsingSource(npins, false);
    BoolS1D pinUsingToneA(npins, false);      //	RF_SOURCE_CW
    BoolS1D pinUsing2Tone(npins, false);      //	RF_SOURCE_2TONE
    BoolS1D pinUsingMod(npins, false);        //	RF_SOURCE_MOD
    BoolS1D pinUsing2Mod(npins, false);       //	RF_SOURCE_2TONE_MOD
    BoolS1D pinUsingCWMod(npins, false);      //	RF_SOURCE_2TONE_CW_MOD
    BoolS1D pinDoingNoise(npins, false);      //	RF_SOURCE_NOISE
    BoolS1D pinDoingMeasure(npins, false);    //	RF_MEASURE
    BoolS1D pinDoingMeasVector(npins, false); //	RF_MEASURE_VECTOR

    BoolS1D pinUsingModSrc1(npins, false); //	First source is modulated
    BoolS1D pinUsingModSrc2(npins, false); //	Second source is modulated

    std::string setupStrs[2];
    for (int type = RF_SETUP_SRC; type <= RF_SETUP_MSR; type++)
    {
        StringS1D setupStr(npins);
        if (!setup[type - 1].empty())
        {
            for (int pin_index = 0; pin_index < npins; pin_index++)
            {
                bool foundSource = false;
                RFSetupModeS locSetup = setupMode[type - 1][pin_index];

                setupStr[pin_index] = locSetup.GetText();
                int spot = setupStr[pin_index].Find("::");
                if (spot > 0)
                {
                    setupStr[pin_index].Erase(0, spot + 2);
                }
                setupStrs[type - 1] = setupStr[pin_index];
                if (locSetup & RF_SETUP_SOURCE)
                {
                    RFSetupModeS srcSetup = (RFSetupModeS)(locSetup & ~RF_SETUP_MEASURE);

                    if (((srcSetup & RF_SOURCE_CW) == RF_SOURCE_CW) || ((srcSetup & RF_SOURCE_MOD) == RF_SOURCE_MOD))
                    {
                        pinUsingSource[pin_index] = true;
                        pinUsingToneA[pin_index] = true;
                        foundSource = true;
                    }
                    if (((srcSetup & RF_SOURCE_2TONE) == RF_SOURCE_2TONE) || ((srcSetup & RF_SOURCE_2TONE_MOD) == RF_SOURCE_2TONE_MOD) || ((srcSetup & RF_SOURCE_2TONE_CW_MOD) == RF_SOURCE_2TONE_CW_MOD))
                    {
                        pinUsingSource[pin_index] = true;
                        pinUsingToneA[pin_index] = true;
                        pinUsing2Tone[pin_index] = true;
                        foundSource = true;
                    }
                    if (((srcSetup & RF_SOURCE_MOD) == RF_SOURCE_MOD) || ((srcSetup & RF_SOURCE_2TONE_MOD) == RF_SOURCE_2TONE_MOD) || ((srcSetup & RF_SOURCE_2TONE_CW_MOD) == RF_SOURCE_2TONE_CW_MOD))
                    {
                        pinUsingSource[pin_index] = true;
                        pinUsingMod[pin_index] = true;
                        pinUsingModSrc1[pin_index] = true; //	mod 1st only
                        foundSource = true;
                    }
                    if ((srcSetup & RF_SOURCE_2TONE_CW_MOD) == RF_SOURCE_2TONE_CW_MOD)
                    {
                        pinUsingSource[pin_index] = true;
                        pinUsing2Tone[pin_index] = true;
                        pinUsingCWMod[pin_index] = true;
                        pinUsingModSrc2[pin_index] = true; //	mod 2nd only
                        foundSource = true;
                    }
                    if ((srcSetup & RF_SOURCE_2TONE_MOD) == RF_SOURCE_2TONE_MOD)
                    {
                        pinUsingSource[pin_index] = true;
                        pinUsing2Tone[pin_index] = true;
                        pinUsing2Mod[pin_index] = true;
                        pinUsingModSrc1[pin_index] = true; //	mod both
                        pinUsingModSrc2[pin_index] = true;
                        foundSource = true;
                    }
                    if (!foundSource && ((srcSetup & RF_SOURCE_NOISE) == RF_SOURCE_NOISE))
                    {
                        pinDoingNoise[pin_index] = true;
                    }
                }
                if ((locSetup & RF_MEASURE_VECTOR) == RF_MEASURE_VECTOR)
                {
                    pinDoingMeasVector[pin_index] = true;
                }
                if (locSetup & RF_SETUP_MEASURE)
                {
                    pinDoingMeasure[pin_index] = true;
                }
            }
        }
    }


    UnsignedS1D portModNums(npins, 0); //	track relevant port modules
    const utl_IPinML ipins = UTL_GetInternalPinML(Pins);
    utl_IPinMLIter i_pin = ipins.Begin();

    int pin_index;
    for (pin_index = 0; pin_index < npins; pin_index++, i_pin++)
    {
        int port = (*i_pin).GetBoardChannel() - 1;
        portModNums[pin_index] = port % 8; // 0 to 7
    }

    if (PropertyExists(RF_GDT_PR_PORTEXP_PORTA_NUM) &&
        PropertyExists(RF_GDT_PR_PORTEXP_PORTB_NUM) &&
        PropertyExists(RF_GDT_PR_PORTEXP_PORTC_NUM) &&
        PropertyExists(RF_GDT_PR_PORTEXP_PORTD_NUM) &&
        PropertyExists(RF_GDT_PR_PORTEXP_PORTE_NUM) &&
        PropertyExists(RF_GDT_PR_PORTEXP_RD_PORT_NUM))
    {
        const utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter i_pin = ipins.Begin();

        int pin_index;
        for (pin_index = 0; pin_index < npins; pin_index++, i_pin++)
        {
            int passThruPort = 0;
            int port = (*i_pin).GetBoardChannel() - 1;
            if (port < 24)
                passThruPort = port = 8;
            else if (port >= 24 && port < 32)
            {
                passThruPort = port - 24;
                port = 8;
            }
            else
            {
                port %= 8;
                passThruPort = port;
            }

            SetPropertyValueIndexS(RF_GDT_PR_PORTEXP_PORTA_NUM, pin_index, *isite, passThruPort);
            SetPropertyValueIndexS(RF_GDT_PR_PORTEXP_PORTB_NUM, pin_index, *isite, port);
            SetPropertyValueIndexS(RF_GDT_PR_PORTEXP_PORTC_NUM, pin_index, *isite, port);
            SetPropertyValueIndexS(RF_GDT_PR_PORTEXP_PORTD_NUM, pin_index, *isite, port);
            SetPropertyValueIndexS(RF_GDT_PR_PORTEXP_PORTE_NUM, pin_index, *isite, port);

            StringS rd_name = GetRDPortName(passThruPort);
            SetPropertyValueStringS(RF_GDT_PR_PORTEXP_RD_PORT_NUM, pin_index, *isite, rd_name);
            if(PropertyExists(RF_GDT_PR_PORTD_PINNAME))
			    SetPropertyValueStringS( RF_GDT_PR_PORTD_PINNAME, pin_index, *isite, rd_name );
			    
			    
			if (passThruPort  == 8 &&
			    port == 8)
                pure_native_port = true;

        }
    }
    
    if (pure_native_port)
    {            
        SetEditable(false);     
    }
    else
    {
        SetEditable(true);        
    }

    
    if (PropertyExists(RF_GDT_PR_PORTEXP_PATH_SWITCH) &&
        PropertyExists(RF_GDT_PR_PORTEXP_MUXPATH_SWITCH) &&
        PropertyExists(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT1) &&
        PropertyExists(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT2) &&
        PropertyExists(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT3) &&
        PropertyExists(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT4))
    {
        UnsignedS1D sourcePath(8, 0);
        UnsignedS1D sourceMeasurePath(8, 0);
        UnsignedS1D sourceSplitPath1(8, 0);
        UnsignedS1D sourceSplitPath2(8, 0);
        UnsignedS1D sourceSplitPath3(8, 0);
        UnsignedS1D sourceSplitPath4(8, 0);

        utl_IPinMLIter i_pin = ipins.Begin();
        int pin_index;
        for (pin_index = 0; pin_index < npins; pin_index++, i_pin++)
        {
            int portModNum = portModNums[pin_index]; //	(( port - 1 ) % 8);				//	0 to 7
            int port = (*i_pin).GetBoardChannel() - 1;

            bool isSplitMode = false;
            //if(srcMapping[pin_index] == true)    
            //    isSplitMode = RFSetupManager->IsPMESplit();
                
            if (port > 31)
                sourcePath[portModNum] = isSplitMode ? 1 : 2;
            else
                sourcePath[portModNum] = 0;

            if (port > 31 && port < 40)
            {
                sourceMeasurePath[portModNum] = 0;

                if (isSplitMode)
                    sourceSplitPath1[portModNum] = 1;
                else
                    sourceSplitPath1[portModNum] = 0;
            }
            else if (port >= 40 && port < 48)
            {
                sourceMeasurePath[portModNum] = 1;
                if (isSplitMode)
                {
                    sourceSplitPath2[portModNum] = 1;
                    sourceMeasurePath[portModNum] = 0;
                }
                else
                    sourceSplitPath2[portModNum] = 0;
            }
            else if (port >= 48 && port < 56)
            {
                sourceMeasurePath[portModNum] = 3;
                if (isSplitMode)
                {
                    sourceSplitPath3[portModNum] = 1;
                    sourceMeasurePath[portModNum] = 0;
                }
                else
                    sourceSplitPath3[portModNum] = 0;
            }
            else if (port >= 56 && port < 64)
            {
                sourceMeasurePath[portModNum] = 3;

                if (isSplitMode)
                {
                    sourceSplitPath4[portModNum] = 1;
                    sourceMeasurePath[portModNum] = 0;
                }
                else
                    sourceSplitPath4[portModNum] = 0;
            }
        }

        for (pin_index = 0; pin_index < npins; pin_index++)
        {
            int portModNum = portModNums[pin_index];

            SetPropertyValueUnsignedS(RF_GDT_PR_PORTEXP_PATH_SWITCH, pin_index, *isite, sourcePath[portModNum]);
            SetPropertyValueUnsignedS(RF_GDT_PR_PORTEXP_MUXPATH_SWITCH, pin_index, *isite, sourceMeasurePath[portModNum]);
            SetPropertyValueUnsignedS(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT1, pin_index, *isite, sourceSplitPath1[portModNum]);
            SetPropertyValueUnsignedS(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT2, pin_index, *isite, sourceSplitPath2[portModNum]);
            SetPropertyValueUnsignedS(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT3, pin_index, *isite, sourceSplitPath3[portModNum]);
            SetPropertyValueUnsignedS(RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT4, pin_index, *isite, sourceSplitPath4[portModNum]);
        }
    }

    // port module mode
    //
    bool src = false;    
    if (PropertyExists(RF_GDT_PR_PORTEXP_PORTA_MODE) && PropertyExists(RF_GDT_PR_PORTEXP_PORTB_MODE) && PropertyExists(RF_GDT_PR_PORTEXP_PORTC_MODE) &&
        PropertyExists(RF_GDT_PR_PORTEXP_PORTD_MODE) && PropertyExists(RF_GDT_PR_PORTEXP_PORTE_MODE))
    {
        StringS1D modeStr(npins);
        IntS1D port(npins);

        const utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter i_pin = ipins.Begin();

        int pin_index;
        for (pin_index = 0; pin_index < npins; pin_index++, i_pin++)
        {
            RFSetupModeS locSetupMode = (RFSetupModeS)(setupMode[0][pin_index] | setupMode[1][pin_index]);
            
            SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTA_MODE, pin_index, *isite, NO_PIN_SELECTED);
            SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTB_MODE, pin_index, *isite, NO_PIN_SELECTED);
            SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTC_MODE, pin_index, *isite, NO_PIN_SELECTED);
            SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTD_MODE, pin_index, *isite, NO_PIN_SELECTED);
            SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTE_MODE, pin_index, *isite, NO_PIN_SELECTED);

            port[pin_index] = (*i_pin).GetBoardChannel();
            modeStr[pin_index] = NO_PIN_SELECTED;

            if (locSetupMode & RF_SETUP_SOURCE)
            {
                RFSetupModeS srcMode = (RFSetupModeS)(locSetupMode & ~(RF_SETUP_VECTOR | RF_MEASURE));

                StringS srcStr = RFSetupModeS(srcMode).GetText();
                int spot = srcStr.Find("::RF_");
                if (spot > 0)
                {
                    srcStr.Erase(0, spot + 5);
                }
                modeStr[pin_index] = srcStr;
                src = true;
            }
            if (locSetupMode & RF_SETUP_MEASURE)
            {
                RFSetupModeS msrMode = pinDoingMeasVector[pin_index] ? RF_MEASURE_VECTOR : RF_MEASURE;

                StringS msrStr = RFSetupModeS(msrMode).GetText();
                int spot = msrStr.Find("::RF_");
                if (spot > 0)
                {
                    msrStr.Erase(0, spot + 5);
                }
                if (src)
                {
                    modeStr[pin_index] += "+" + msrStr;
                }
                else
                {
                    modeStr[pin_index] = msrStr;
                }
            }
        }
        for (pin_index = 0; pin_index < npins; pin_index++)
        {        
            if (port[pin_index] > 24 && port[pin_index] < 32)
            {
                SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTA_MODE, pin_index, *isite, modeStr[pin_index]);
            }       
            if (port[pin_index] > 32 && port[pin_index] < 40)
            {
                SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTB_MODE, pin_index, *isite, modeStr[pin_index]);
            }
            else if (port[pin_index] >= 40 && port[pin_index] < 48)
            {
                SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTC_MODE, pin_index, *isite, modeStr[pin_index]);
            }
            else if (port[pin_index] >= 48 && port[pin_index] < 56)
            {
                SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTD_MODE, pin_index, *isite, modeStr[pin_index]);
            }
            else if (port[pin_index] >= 56 && port[pin_index] < 64)
            {
                SetPropertyValueStringS(RF_GDT_PR_PORTEXP_PORTE_MODE, pin_index, *isite, modeStr[pin_index]);
            }
        }  
        
    }
    
	// Port DSA
	if ( PropertyExists( RF_GDT_PR_PORTEXP_DSA1 )
	  && PropertyExists( RF_GDT_PR_PORTEXP_DSA2 )
	  && PropertyExists( RF_GDT_PR_PORTEXP_DSA3 )
	  && PropertyExists( RF_GDT_PR_PORTEXP_DSA4 )
	   )
	{
		const utl_IPinML    ipins = UTL_GetInternalPinML( Pins );
		utl_IPinMLIter      i_pin = ipins.Begin();

		int pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{
			int		port = (*i_pin).GetBoardChannel();
			

            SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_DSA1,   pin_index, *isite, 0.0);
            SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_DSA2,   pin_index, *isite, 0.0);
            SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_DSA3,   pin_index, *isite, 0.0);
            SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_DSA4,   pin_index, *isite, 0.0);

            //TODO
            if(port > 32)
            {
                SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_DSA1,   pin_index, *isite, 0.0);
                SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_DSA2,   pin_index, *isite, 0.0);
                SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_DSA3,   pin_index, *isite, 0.0);
                SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_DSA4,   pin_index, *isite, 0.0);
			}
		}
	}
	

	if( PropertyExists( RF_GDT_PR_PORTEXP_LEVEL_TONE1 ) && 
        PropertyExists( RF_GDT_PR_PORTEXP_FREQ_TONE1 ) &&
        PropertyExists( RF_GDT_PR_PORTEXP_LEVEL_TONE2 ) && 
        PropertyExists( RF_GDT_PR_PORTEXP_FREQ_TONE2 ))
	{

		const utl_IPinML	ipins = UTL_GetInternalPinML( Pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		
        for (int pin_index = 0; pin_index < npins; pin_index++)
		{
            RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
			if ( port > 24 )	
			{
                
                FloatM  level = 0.0;
                FloatM  freq = 0.0;
                                
                FloatM  level_2 = 0.0;
                FloatM  freq_2 = 0.0;


                if(pinUsingSource[pin_index] == true)
                {
                    level = UTL_RF::GetSourceLevel( Pins[ pin_index ], RF_TONE_1 );
                    freq = UTL_RF::GetSourceFrequency( Pins[ pin_index ] );
                    
                    if(pinUsing2Tone[pin_index])
                    {
                        level_2 = UTL_RF::GetSourceLevel( Pins[ pin_index ], RF_TONE_2 );
                        freq_2 = UTL_RF::GetSourceFrequency( Pins[ pin_index ], RF_TONE_2);
                        
                 
                        SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_LEVEL_TONE2, pin_index, *isite, level_2[ *isite ] );
                        SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_FREQ_TONE2,  pin_index, *isite, freq_2[ *isite ] );                
                    }

                }
                else
                {
                    level = UTL_RF::GetMeasureLevel(Pins[ pin_index ]);
                    freq = UTL_RF::GetMeasureFrequency( Pins[ pin_index ] );
                }
                    
                SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_LEVEL_TONE1, pin_index, *isite, level[ *isite ] );
                SetPropertyValueFloatS( RF_GDT_PR_PORTEXP_FREQ_TONE1,  pin_index, *isite, freq[ *isite ] );  
                  
            }
		}		

	}
	

    UTL_GDT_INSTRUMENT::AddPins(rd_Pins);
    UTL_RF_GDT_Instrument::GetProperties(rd_Pins);
    UTL_GDT_INSTRUMENT::RemovePins(rd_Pins);
}

void RFMUX_GDT_Instrument::SetEditable(bool editable)
{
    if( PropertyExists( RF_GDT_PR_PORTEXP_LEVEL_TONE1 ) && 
        PropertyExists( RF_GDT_PR_PORTEXP_FREQ_TONE1 ) &&
        PropertyExists( RF_GDT_PR_PORTEXP_FREQ_TONE2) &&
        PropertyExists( RF_GDT_PR_PORTEXP_LEVEL_TONE2 ))
        
	{
        SetPropertyEditable(RF_GDT_PR_PORTEXP_LEVEL_TONE1, editable);
        SetPropertyEditable(RF_GDT_PR_PORTEXP_FREQ_TONE1, editable);
        
        SetPropertyEditable(RF_GDT_PR_PORTEXP_LEVEL_TONE2, editable);
        SetPropertyEditable(RF_GDT_PR_PORTEXP_FREQ_TONE2, editable);        
	}
	
	UTL_RF_GDT_Instrument::SetEditable(!editable);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF_GDT_Instrument::ApplyProperties() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//////////////////////////////////////////////////////////////////////////////////
//
//	This method is called for one channel at a time.
//	The purpose is apply the new values to the hardware.  This will also be 
//	used for syntax generation, hence the use of the macros.
//

// The syntax generation macros were moved to UnisonGDTSupport.h 

void RFMUX_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding 
	// properties exist and if any of them have new values, call the 
	// statement.
	//
	// Do the same for enums, getting the value as integer.
	//
#if 0
	printf( "\n *****     Calling RFMUX GDT ApplyProperties() : Pin  = " );
	pin.Print();
#endif

    UTL_RF_SETUP_MANAGER *RFSetupManager = UTL_RF_SETUP_MANAGER::GetRFSetupManager();


  	// get list of available setups and current setup
	//
	StringS1D		setups		= UTL_RF::GetSetups();
	int				numSetups 	= setups.GetSize();
	RFSetupModeS	setupMode[2] = {UTL_VOID,UTL_VOID};
        std::string  	setup[ 2 ];

	if ( numSetups > 0 )
	{
		for (short type = 1 ; type <= 2 ; type++)
		{
			setup[ type - 1 ] = RFSetupManager->GetSetupName( type );
			if ( ! setup[ type - 1 ].empty() )
			{
				if ( RFSetupManager->SelectPin( pin, type, false ) )
				{
					setupMode[ type - 1 ] = RFSetupManager->GetSetupMode( type );
				}
			}
		}
	}

	const SiteIter isite = ActiveSites.Begin();			//	only one site at a time passes into ApplyProperties

	// check pin
	//
	BoolS		pinUsingSource		( false );
	BoolS		pinUsingToneA		( false );		//	RF_SOURCE_CW
	BoolS		pinUsing2Tone		( false );		//	RF_SOURCE_2TONE
	BoolS		pinUsingMod			( false );		//	RF_SOURCE_MOD
	BoolS		pinUsing2Mod		( false );		//	RF_SOURCE_2TONE_MOD
	BoolS		pinUsingCWMod		( false );		//	RF_SOURCE_2TONE_CW_MOD
	BoolS		pinDoingNoise		( false );		//	RF_SOURCE_NOISE
    BoolS		pinDoingMeasure		( false );		//	RF_MEASURE
    BoolS		pinDoingMeasVector	( false );		//	RF_MEASURE_VECTOR

	BoolS		pinUsingModSrc1		( false );		//	First source is modulated
	BoolS		pinUsingModSrc2		( false );		//	Second source is modulated

	for (int type = 1 ; type <= 2 ; type++)
	{
		if ( ! setup[ type - 1 ].empty() )
		{
			bool			foundSource = false;
			RFSetupModeS	setup		= setupMode[ type - 1 ];
			if (setup == UTL_VOID)
			{
				continue;
			}

			if ( setup & RF_SETUP_SOURCE )
			{
				if ( ((setup & RF_SOURCE_CW) 		== RF_SOURCE_CW) 
					|| ((setup & RF_SOURCE_MOD)		== RF_SOURCE_MOD) )
				{
					pinUsingSource	= true; 
					pinUsingToneA 	= true; 
					foundSource		= true;
				}
				if ( ((setup & RF_SOURCE_2TONE) 		== RF_SOURCE_2TONE) 
					|| ((setup & RF_SOURCE_2TONE_MOD)		== RF_SOURCE_2TONE_MOD)
					|| ((setup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD) )
				{
					pinUsingSource	= true; 
					pinUsingToneA 	= true; 
					pinUsing2Tone 	= true; 
					foundSource		= true;
				}
				if ( ((setup & RF_SOURCE_MOD)			== RF_SOURCE_MOD) 
					|| ((setup & RF_SOURCE_2TONE_MOD)		== RF_SOURCE_2TONE_MOD)
					|| ((setup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD) )
				{
					pinUsingSource	= true; 
					pinUsingMod    	= true; 
					pinUsingModSrc1	= true; 	//	mod 1st only
					foundSource		= true;
				}
				if ( (setup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD )
				{
					pinUsingSource  = true; 
					pinUsing2Tone   = true; 
					pinUsingCWMod   = true; 
					pinUsingModSrc2 = true; 	//	mod 2nd only
					foundSource		= true;
				}
				if ( (setup & RF_SOURCE_2TONE_MOD)	== RF_SOURCE_2TONE_MOD )
				{
					pinUsingSource  = true; 
					pinUsing2Tone   = true; 
					pinUsing2Mod    = true; 
					pinUsingModSrc1 = true; 	//	mod both
					pinUsingModSrc2 = true; 
					foundSource		= true;
				}
				if ( ! foundSource && ((setup & RF_SOURCE_NOISE) == RF_SOURCE_NOISE) )
				{
					pinDoingNoise	= true; 
				}
			}
			if ( (setup & RF_MEASURE_VECTOR) == RF_MEASURE_VECTOR )
			{
				pinDoingMeasVector	= true; 
			}
			if ( setup & RF_SETUP_MEASURE )
			{
				pinDoingMeasure		= true; 
			}
		}
	}

#if 0
	IO.Print( IO.Stdout, "\n\t SetupMode     %s\n", 	  		setupStr           );
	IO.Print( IO.Stdout, "\t pinUsingSource       : %6d\n", 	pinUsingSource     );
	IO.Print( IO.Stdout, "\t pinUsingToneA        : %6d\n", 	pinUsingToneA      );
	IO.Print( IO.Stdout, "\t pinUsing2Tone        : %6d\n", 	pinUsing2Tone      );
	IO.Print( IO.Stdout, "\t pinDoingNoise        : %6d\n\n",  	pinDoingNoise      );

	IO.Print( IO.Stdout, "\t pinUsingMod          : %6d\n", 	pinUsingMod        );
	IO.Print( IO.Stdout, "\t pinUsing2Mod         : %6d\n", 	pinUsing2Mod       );
	IO.Print( IO.Stdout, "\t pinUsingCWMod        : %6d\n", 	pinUsingCWMod      );
	IO.Print( IO.Stdout, "\t pinUsingModSrc1      : %6d\n", 	pinUsingModSrc1    );
	IO.Print( IO.Stdout, "\t pinUsingModSrc2      : %6d\n\n",   pinUsingModSrc2    );

	IO.Print( IO.Stdout, "\t pinDoingMeasure      : %6d\n",	  	pinDoingMeasure    );
	IO.Print( IO.Stdout, "\t pinDoingMeasVector   : %6d\n\n",  	pinDoingMeasVector );
#endif


	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set source level and frequency
	//
	if ( pinUsingSource && PropertyExists ( RF_GDT_PR_PORTEXP_LEVEL_TONE1 ) && PropertyExists ( RF_GDT_PR_PORTEXP_FREQ_TONE1 ))
	{
        if(pinUsing2Tone && PropertyExists ( RF_GDT_PR_PORTEXP_LEVEL_TONE2 ) && PropertyExists ( RF_GDT_PR_PORTEXP_FREQ_TONE2 ))
        {
            if (PropertyHasNewValue( RF_GDT_PR_PORTEXP_LEVEL_TONE1,  pin) ||
                PropertyHasNewValue( RF_GDT_PR_PORTEXP_FREQ_TONE1,  pin) ||
                PropertyHasNewValue( RF_GDT_PR_PORTEXP_LEVEL_TONE2,  pin) ||
                PropertyHasNewValue( RF_GDT_PR_PORTEXP_FREQ_TONE2,  pin))
            {
                FloatM level_tone1 = GetPropertyValueFloatS ( RF_GDT_PR_PORTEXP_LEVEL_TONE1, pin );
                FloatM freq_tone1 = GetPropertyValueFloatS ( RF_GDT_PR_PORTEXP_FREQ_TONE1, pin );
                
                FloatM level_tone2 = GetPropertyValueFloatS ( RF_GDT_PR_PORTEXP_LEVEL_TONE2, pin );
                FloatM freq_tone2 = GetPropertyValueFloatS ( RF_GDT_PR_PORTEXP_FREQ_TONE2, pin );
                
				UTL_GDT_SYNTAX5( UTL_RF::SetSource, pin, level_tone1, freq_tone1, level_tone2, freq_tone2 );
            }
        }
        else if(PropertyHasNewValue( RF_GDT_PR_PORTEXP_LEVEL_TONE1,  pin) ||
               PropertyHasNewValue( RF_GDT_PR_PORTEXP_FREQ_TONE1,  pin))
        {
                FloatM level_tone1 = GetPropertyValueFloatS ( RF_GDT_PR_PORTEXP_LEVEL_TONE1, pin );
                FloatM freq_tone1 = GetPropertyValueFloatS ( RF_GDT_PR_PORTEXP_FREQ_TONE1, pin );
                
                
                UTL_GDT_SYNTAX3( UTL_RF::SetSource, pin, level_tone1, freq_tone1 );    
        }  
       
	}

	
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set measure level and frequency
	//
	if ( pinDoingMeasure && PropertyExists ( RF_GDT_PR_PORTEXP_LEVEL_TONE1 ) &&
         PropertyExists ( RF_GDT_PR_PORTEXP_FREQ_TONE1 ))
	{
        if (PropertyHasNewValue( RF_GDT_PR_PORTEXP_LEVEL_TONE1,  pin) ||
            PropertyHasNewValue( RF_GDT_PR_PORTEXP_FREQ_TONE1,  pin))
        {
            FloatM myLevel = GetPropertyValueFloatS ( RF_GDT_PR_PORTEXP_LEVEL_TONE1, pin );
            FloatM myFreq = GetPropertyValueFloatS ( RF_GDT_PR_PORTEXP_FREQ_TONE1, pin );
            
            RFMeasureModeS measMode;
            FloatM resBW;
            UnsignedS averages;
            RFAverageModeS measAveMode;
            RFSyncModeS  syncMode;
            BoolS syncDDC;
            BoolS utpSync; 
            
           PinM rd_Pins;
           if (RFSetupManager->SelectPin(pin, RF_SETUP_MEASURE, false))
           {
                rd_Pins = RFSetupManager->GetCurrentPin(RF_SETUP_MEASURE)[0];
           }
            
            if (GetRedDragonGDT() != NULL)
            {
                GetRedDragonGDT()->GetMeasureSettings(rd_Pins, measMode, resBW, averages,
                            measAveMode, syncMode, syncDDC, utpSync);

            }           
            
			UTL_GDT_SYNTAX10( UTL_RF::SetMeasure, (PinML)pin, measMode, myLevel, myFreq, resBW, averages, measAveMode, syncMode, syncDDC, utpSync );
            UTL_GDT_SYNTAX0( UTL_RF::Prepare );
		}
	}
}

double RFMUX_GDT_Instrument::GetDSA(int port, const unsigned short index)
{

    if (GetRedDragonGDT() != NULL)
    {
        return GetRedDragonGDT()->GetDSA(port, index);
    }

    return 0;
}

void RFMUX_GDT_Instrument::GetGeneratorSettings(const RF_GENERATOR genNum, double &frequency, double &level)
{

    if (GetRedDragonGDT() != NULL)
    {
        GetRedDragonGDT()->GetGeneratorSettings(genNum, frequency, level);
    }
}

void RFMUX_GDT_Instrument::GetMeasure(const RF_PORT portNum, RF_PORT &msrPort, RF_PORT_RCV_MODE &msrMode, RF_PORT_GAIN &msrGain)
{

    if (GetRedDragonGDT() != NULL)
    {
        GetRedDragonGDT()->GetMeasure(portNum, msrPort, msrMode, msrGain);
    }
}

void RFMUX_GDT_Instrument::GetIFFilter(const RF_PORT portNum, FloatS &ifFilter, UnsignedS &filterType)
{

    if (GetRedDragonGDT() != NULL)
    {
        GetRedDragonGDT()->GetIFFilter(portNum, ifFilter, filterType);
    }
}

void RFMUX_GDT_Instrument::GetPortModuleDiscriminator(const RF_PORT portNum, RF_PORT_DISCRIMINATOR &discriminator)
{

    if (GetRedDragonGDT() != NULL)
    {
        GetRedDragonGDT()->GetPortModuleDiscriminator(portNum, discriminator);
    }
}

void RFMUX_GDT_Instrument::GetPortModuleDiplexer(const RF_PORT portNum, RF_PORT_DIPLEXER &diplexer)
{

    if (GetRedDragonGDT() != NULL)
    {
        GetRedDragonGDT()->GetPortModuleDiplexer(portNum, diplexer);
    }
}

PinML RFMUX_GDT_Instrument::GetNoiseSourcePins(void)
{
    if (GetRedDragonGDT() != NULL)
    {
        GetRedDragonGDT()->GetNoiseSourcePins();
    }
    return NULL;
}

bool RFMUX_GDT_Instrument::IsDigitizerHighGain(int port)
{
    if (GetRedDragonGDT() != NULL)
    {
        return GetRedDragonGDT()->IsDigitizerHighGain(port);
    }
    return false;
}
