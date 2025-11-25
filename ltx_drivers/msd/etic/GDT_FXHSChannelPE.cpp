// an example an gdt instrument

#include <time.h>

#ifndef GDT_INSTRUMENT_HXX
    #include <GDT_Instrument.hxx>
#endif

#include <etic/EVe_Levels.hxx>
#include <etic/EVe_PinMode.hxx>
#include <etic/EVe_VoltagePmu.hxx>
#include <etic/EVe_CurrentPmu.hxx>
#include <etic/EVe_Connect.hxx>
#include <etic/EVe_ReadInt.hxx>
#include <etic/EVe_Sites.hxx>
#include <GDT_FXHSChannelPE.h>
#include <EVm_Control.h>
#include <EVm_FailProc.h>
#include <MsdPinControl.h>
#ifndef TPA_STRUCT_H
#include <tpa_struct.h>
#endif
#ifndef TPA_STAGE3_H
#include <tpa_stage3.h>
#endif
#include <FX1_tester_specific.hxx>

int GDT_FXHSChannelPE::Initialize() 
{   
    int ii = 0;
    PPMUMeasureMode = -1;
    PPMUMeasureAverages = 1;
    PPMUMeasureDelay = 0;
    // properties
    //                                         Name of Property, data type,                unitstr ed,  tooltip
    insert_property (ii++, new EVD_GDTProperty ("VIH",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  "Voltage In High, 1"));
    insert_property (ii++, new EVD_GDTProperty ("VIL",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  "Voltage In Low, 0"));
    insert_property (ii++, new EVD_GDTProperty ("VOH",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  "Voltage Out High"));
    insert_property (ii++, new EVD_GDTProperty ("VOL",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  "Voltage Out Low"));
    insert_property (ii++, new EVD_GDTProperty ("TCL",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  "Voltage Clamp Low"));
    insert_property (ii++, new EVD_GDTProperty ("TCH",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  "Voltage Clamp High"));
    insert_property (ii++, new EVD_GDTProperty ("VREF",            GDT_PROPERTY_TYPE_STRING,   "V", 1,  "Dynamic Load Reference"));
    insert_property (ii++, new EVD_GDTProperty ("IOH",             GDT_PROPERTY_TYPE_STRING,   "A", 1,  "Current Out High"));
    insert_property (ii++, new EVD_GDTProperty ("IOL",             GDT_PROPERTY_TYPE_STRING,   "A", 1,  "Current Out Low"));
    insert_property (ii++, new EVD_GDTProperty ("VTT",              GDT_PROPERTY_TYPE_STRING,   "V", 1,  "Driver Termination Voltage"));

    insert_property (ii++, new EVD_GDTProperty ("BusRelay",       GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Bus Relay" ));
    insert_property (ii++, new EVD_GDTProperty ("DCLRelay",        GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "DCL node Connect / Disconnect" ));
    insert_property (ii++, new EVD_GDTProperty ("ABus1Relay",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Analog Bus Line 1 Relay Force Line"));
    insert_property (ii++, new EVD_GDTProperty ("ABus3Relay",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Analog Bus Line 3 Relay Force Line"));

    insert_property (ii++, new EVD_GDTProperty ("DriverMode",      GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Driver Mode" ));
    InitDriverModeEnum(get_property ("DriverMode"));
    insert_property (ii++, new EVD_GDTProperty ("DriveMux",        GDT_PROPERTY_TYPE_STRING,     NULL, 1,  "Drive Mux Mode" ));
    insert_property (ii++, new EVD_GDTProperty ("DriveDiff",        GDT_PROPERTY_TYPE_STRING,     NULL, 1,  "Drive Differential Mode" ));
    insert_property (ii++, new EVD_GDTProperty ("DriveMasterSlave",    GDT_PROPERTY_TYPE_STRING,   "",   1,  "Driver Mux Mode Description"));
    insert_property (ii++, new EVD_GDTProperty ("DriveMuxText",    GDT_PROPERTY_TYPE_STRING,   "",   0,  "Driver Mux Mode Description"));

    insert_property (ii++, new EVD_GDTProperty ("CmpMode",         GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Strobe Mode" ));
    InitCmpModeEnum(get_property ("CmpMode"));
    insert_property (ii++, new EVD_GDTProperty ("StrobeMux",       GDT_PROPERTY_TYPE_STRING,     NULL, 1,  "Strobe Mux Mode" ));
    insert_property (ii++, new EVD_GDTProperty ("StrobeDiff",       GDT_PROPERTY_TYPE_STRING,     NULL, 1,  "Strobe Differential Mode" ));
    insert_property (ii++, new EVD_GDTProperty ("StrobeMasterSlave",   GDT_PROPERTY_TYPE_STRING,   "",   1,  "Strobe Mux Mode Description"));
    insert_property (ii++, new EVD_GDTProperty ("StrobeMuxText",   GDT_PROPERTY_TYPE_STRING,   "",   0,  "Strobe Mux Mode Description"));
    insert_property (ii++, new EVD_GDTProperty ("LoadMode",        GDT_PROPERTY_TYPE_STRING,   NULL, 1,  "Load Mode" ));
    insert_property (ii++, new EVD_GDTProperty ("ClampStatus",     GDT_PROPERTY_TYPE_STRING, NULL, 1,  "Transmission Clamp Status"));
    insert_property (ii++, new EVD_GDTProperty ("TerminationMode", GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Driver Termination Mode" ));
    InitTerminationModeEnum(get_property("TerminationMode"));

    insert_property (ii++, new EVD_GDTProperty ("DriveIO",         GDT_PROPERTY_TYPE_STRING,   "",   1,  "Driver I/O State"));
    insert_property (ii++, new EVD_GDTProperty ("DriveData",       GDT_PROPERTY_TYPE_STRING,   "",   1,  "Driver Data"));
    insert_property (ii++, new EVD_GDTProperty ("FailCountValue",   GDT_PROPERTY_TYPE_UINT,     NULL, 1,  "Failure counter" ));
//    insert_property (ii++, new EVD_GDTProperty ("FailCountValue",   GDT_PROPERTY_TYPE_UINT,     NULL, 0,  "Failure counter" ));

    insert_property (ii++, new EVD_GDTProperty ("PPMUForceMode",    GDT_PROPERTY_TYPE_ENUM,    "",   1,  "PPMU Force Mode"));
    InitPPMUForceModeEnum(get_property ("PPMUForceMode"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUMeasureMode",  GDT_PROPERTY_TYPE_ENUM,    "",   1,  "PPMU Measure Mode"));
    InitPPMUMeasureModeEnum(get_property ("PPMUMeasureMode"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUIRange",       GDT_PROPERTY_TYPE_ENUM,    "",   1,  "PPMU Current Range"));
    InitPPMUIRangeEnum(get_property ("PPMUIRange"), false);
    insert_property (ii++, new EVD_GDTProperty ("PPMUForceValue",   GDT_PROPERTY_TYPE_STRING,   "",  1,  "PPMU Forcing Value"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUClampHigh",    GDT_PROPERTY_TYPE_STRING,  "V",  1,  "PPMU Clamp High"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUClampLow",     GDT_PROPERTY_TYPE_STRING,  "V",  1,  "PPMU Clamp Low"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUMeasureAverages",  GDT_PROPERTY_TYPE_STRING, NULL, 1,  "Averages for PPMU Measurement" ));
    insert_property (ii++, new EVD_GDTProperty ("PPMUMeasureDelay", GDT_PROPERTY_TYPE_STRING,   "",  1,  "PPMU measurement delay"));  
    insert_property (ii++, new EVD_GDTProperty ("PPMUAction",       GDT_PROPERTY_TYPE_ENUM,     "",  1,  "PPMU Action"));
    InitPPMUActionEnum(get_property ("PPMUAction"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUMeasureResult",GDT_PROPERTY_TYPE_STRING,   "", 0,  "PPMU measurement result"));  
    insert_property (ii++, new EVD_GDTProperty ("PPMUStatus",       GDT_PROPERTY_TYPE_STRING, NULL, 1,  "PPMU Force/Measure Status"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUClampStatus",  GDT_PROPERTY_TYPE_STRING, NULL, 1,  "PPMU Clamp Status"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUEnableState",  GDT_PROPERTY_TYPE_STRING, NULL, 1,  "PPMU Enable State"));

    insert_property (ii++, new EVD_GDTProperty ("VTTMode",         GDT_PROPERTY_TYPE_STRING,     NULL, 1,  "VTT Mode" ));
// PAR - turning off property check for these relays until the GDT infrastructure is fixed to support it
//     insert_property (ii++, new EVD_GDTProperty ("ABus1Relay",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Analog Bus Line 1 Relay Force Line", 1 ));
//     insert_property (ii++, new EVD_GDTProperty ("ABus2Relay",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Analog Bus Line 2 Relay Sense Line", 1 ));
//     insert_property (ii++, new EVD_GDTProperty ("ABus3Relay",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Analog Bus Line 3 Relay Force Line", 1 ));
//     insert_property (ii++, new EVD_GDTProperty ("ABus4Relay",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Analog Bus Line 4 Relay Sense Line", 1 ));
    insert_property (ii++, new EVD_GDTProperty ("ABus2Relay",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Analog Bus Line 2 Relay Sense Line"));
    insert_property (ii++, new EVD_GDTProperty ("ABus4Relay",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "Analog Bus Line 4 Relay Sense Line"));
    insert_property (ii++, new EVD_GDTProperty ("CmpDiffMode",GDT_PROPERTY_TYPE_STRING,     NULL, 0,  "Compare Differential Mode" ));
    insert_property (ii++, new EVD_GDTProperty ("CmpDiffChannel",GDT_PROPERTY_TYPE_STRING,     NULL, 0,  "Other channel for differential compare" ));
    insert_property (ii++, new EVD_GDTProperty ("DCLState",         GDT_PROPERTY_TYPE_STRING, NULL, 1,  "DCL State"));
    insert_property (ii++, new EVD_GDTProperty ("PPMUState",        GDT_PROPERTY_TYPE_STRING, NULL, 1,  "PPMU State"));
    insert_property (ii++, new EVD_GDTProperty ("timingDisplay",    GDT_PROPERTY_TYPE_TABLE,    "", 1,  "Channel Timing", 1));

    //this function initializes the fxtmu gdt ii is passed in so the properties are properly aligned.    
    initializeFXTMU_GDT (ii);

    // links     
    insert_link ( 0, new EVD_GDTLink( "Pin Channel", "FXHS_ChannelPE.xml", "Pin Channel") );
    insert_link ( 1, new EVD_GDTLink( "Timing", "FX_Timing.xml", "Timing") );
    insert_link ( 2, new EVD_GDTLink( "FXTMU", "FX1_TMU.xml", "FX_TMU") );

    // operations
    insert_operation( 0, new EVD_GDTOperation ("Measure") );
    insert_operation( 1, new EVD_GDTOperation ("Start") );
    insert_operation( 2, new EVD_GDTOperation ("Read") );

    insert_graphictag ( 1, new EVD_GDTGraphicTag( "CmpDiff", -1, -1 ) ); 
    insert_graphictag ( 2, new EVD_GDTGraphicTag( "DiffSelect", -1, -1 ) ); 

    return 1;
}

// to evaluate apply settings are correct 
int GDT_FXHSChannelPE::PropertyCheck(const EVD_GDTPinIdArray &pins) 
{
    // This causes the ABus1/ABus2 relays to switch together and the ABus3/ABus4 relays
    EVD_GDTProperty* abus1 = get_property("ABus1Relay");
    EVD_GDTProperty* abus2 = get_property("ABus2Relay");
    EVD_GDTProperty* abus3 = get_property("ABus3Relay");
    EVD_GDTProperty* abus4 = get_property("ABus4Relay");

    for (int pinIndex = 0; pinIndex < pins.get_num(); pinIndex++) {
        if (abus1->has_checked_values(pinIndex)) {
            abus2->change_property_boolean(pinIndex, abus1->get_property_boolean(pinIndex));
            abus2->change_property_applied(pinIndex, 1);
        }
        else if (abus2->has_checked_values(pinIndex)) {
            abus1->change_property_boolean(pinIndex, abus2->get_property_boolean(pinIndex));
            abus1->change_property_applied(pinIndex, 1);
        }

        if (abus3->has_checked_values(pinIndex)) {
            abus4->change_property_boolean(pinIndex, abus3->get_property_boolean(pinIndex));
            abus4->change_property_applied(pinIndex, 1);
        }
        else if (abus4->has_checked_values(pinIndex)) {
            abus3->change_property_boolean(pinIndex, abus4->get_property_boolean(pinIndex));
            abus3->change_property_applied(pinIndex, 1);
        }
    }
    return 0;
}

void GDT_FXHSChannelPE::GetRelays(const EVD_GDTPinIdArray & pins)
{
    const int relayCount = 6;
    getRelayStruct relays[relayCount] = {
        { "DCLRelay",    GDT_PERLY, EVr_DUT_RELAY_MASK},
        { "BusRelay",    GDT_PERLY, EVr_CAL_RELAY_MASK},
        { "ABus1Relay",  GDT_PECAL, EVr_PMU_RELAY_MASK},
        { "ABus2Relay",  GDT_PECAL, EVr_PMU_RELAY_MASK},
        { "ABus3Relay",  GDT_PECAL, EVr_ABUS3_RELAY_MASK},
        { "ABus4Relay",  GDT_PECAL, EVr_ABUS3_RELAY_MASK},
    };
    GetRelays_Common(pins, relays, relayCount);
}

void GDT_FXHSChannelPE::SetRelays(const EVD_GDTPinIdArray &pins) 
{
    const int relayCount = 6;
    setRelayStruct relays[relayCount] = {
        { "DCLRelay",    DCL_RELAY},
        { "BusRelay",    CAL_RELAY},
        { "ABus1Relay",  ABUS1_RELAY},
        { "ABus2Relay",  ABUS1_RELAY},
        { "ABus3Relay",  ABUS3_RELAY},
        { "ABus4Relay",  ABUS3_RELAY},
    };
    SetRelays_Common(pins, relays, relayCount);
}

void GDT_FXHSChannelPE::GetPinState(const EVD_GDTPinIdArray& pins)
{
    GetPinState_Common(pins);
}

void GDT_FXHSChannelPE::SetPinState(const EVD_GDTPinIdArray& pins)
{
    SetPinState_Common(pins);
}

void GDT_FXHSChannelPE::GetPPMUState(const EVD_GDTPinIdArray& pins)
{
    GetPPMUState_Common(pins);
}

void GDT_FXHSChannelPE::SetPPMUState(const EVD_GDTPinIdArray& pins)
{
    SetPPMUState_Common(pins);
}

// *** For PECHS/HD ***
//      Select the full-scale current range for either 
//            FI(force current) or MI(measure current)
//            10 09 08
//            0  0  X   +/-2uA    Range E
//            0  1  0   +/-20uA   Range D  
//            0  1  1   +/-200uA  Range C
//            1  0  0   +/-2mA    Range B
//            1  X  1   +/-25mA   Range A
//            1  1  0   Not Used
float GDT_FXHSChannelPE::GetIRange(int i_range_field)
{
   switch (i_range_field)
   {
      case 0: 
      case 1: return 2e-6;   // Range E
      case 2: return 20e-6;  // Range D
      case 3: return 200e-6; // Range C
      case 4: return 2e-3;   // Range B
      case 5:
      case 7: return 25e-3;  // Range A
      case 6: return TR_NO_FLOAT; // unused
   }
}
