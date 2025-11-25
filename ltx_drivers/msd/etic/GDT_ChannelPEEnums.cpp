/**********************************************************************
     Created:   Pete Reiter July 18, 2008

     Module:    GDT_ChannelPEEnums.cpp

     Description: Enums for the Digital GDTs

     History:

***********************************************************************/
#include "GDT_ChannelPE.h"


const char GDT_ChannelPE::GDT_DRIVER_MODE_PRESET_LOW[] = "Preset Low";
const char GDT_ChannelPE::GDT_DRIVER_MODE_PRESET_HIGH[] = "Preset High";
const char GDT_ChannelPE::GDT_DRIVER_MODE_PRESET_OFF[] = "Preset Off";
const char GDT_ChannelPE::GDT_DRIVER_MODE_STATIC_LOW[] = "Static Low";
const char GDT_ChannelPE::GDT_DRIVER_MODE_STATIC_HIGH[] = "Static High";
const char GDT_ChannelPE::GDT_DRIVER_MODE_STATIC_OFF[] = "Static Off";
const char GDT_ChannelPE::GDT_DRIVER_MODE_STATIC_ON[] = "Static On";
const char GDT_ChannelPE::GDT_DRIVER_MODE_PATTERN[] = "Pattern (Normal)";
const char GDT_ChannelPE::GDT_DRIVER_MODE_UNKNOWN[] = "Unknown";

// Read the value out of a property's enum as the integer value programmed 
// with that enum. This should really be part of the EVD_GDTProperty class.
int 
GDT_ChannelPE::get_property_enum_int (const EVD_GDTProperty *epropx, int pin_index)
{
    if (epropx) {
        const char *enum_value = epropx->get_property_enum (pin_index);
        const EVD_GDTEnumeration* enumeration = epropx->read_enumeration();
        if (enumeration) {
            int index = enumeration->element_to_index(enum_value);
            if (index >= 0) {
                return enumeration->get_element_int(index);
            }
        }
    }
    return -1;
}

float 
GDT_ChannelPE::get_property_enum_float (const EVD_GDTProperty *epropx, int pin_index)
{
    if (epropx) {
        const char *enum_value = epropx->get_property_enum (pin_index);
        const EVD_GDTEnumeration* enumeration = epropx->read_enumeration();
        if (enumeration) {
            int index = enumeration->element_to_index(enum_value);
            if (index >= 0) {
                return enumeration->get_element_float(index);
            }
        }
    }
    return -1;
}

// Set an enum property based on the int value associated with the enum entry
// This should really be part of the EVD_GDTProperty class.
void 
GDT_ChannelPE::set_property_enum_int (EVD_GDTProperty *epropx, int pin_index, int value)
{
    if (epropx) {
        for (unsigned int ii = 0; ii < epropx->get_enum_num(); ii++) {
            if (value == epropx->get_enum_int(ii)) {
                const char *name = epropx->get_enum_name(ii);
                if (name) {
                    epropx->change_property_enum(pin_index, name);
                    return;
                }
            }
        }
        epropx->change_property_enum(pin_index, "Unknown"); // didn't find value, clear the enum
    }
}

void 
GDT_ChannelPE::InitDriverModeEnum (EVD_GDTProperty *epropx) 
{
    if (epropx) {
        EVD_GDTEnumeration* enumeration = epropx->obtain_enumeration("DriverMode");
        if(enumeration)
        {
            int i = 0;
            enumeration->Zap();
            enumeration->set_element_int ( i++, GDT_DRIVER_MODE_PATTERN, EV_DRIVER_ANRZ );
            enumeration->set_element_int ( i++, GDT_DRIVER_MODE_STATIC_LOW, EV_DRIVER_STATIC_LOW ); 
            enumeration->set_element_int ( i++, GDT_DRIVER_MODE_STATIC_HIGH, EV_DRIVER_STATIC_HI );
            enumeration->set_element_int ( i++, GDT_DRIVER_MODE_STATIC_OFF, EV_DRIVER_DROFF );
            enumeration->set_element_int ( i++, GDT_DRIVER_MODE_STATIC_ON, EV_DRIVER_DRON );
            enumeration->set_element_int ( i++, GDT_DRIVER_MODE_PRESET_LOW, EV_DRIVER_PRESET_LOW );
            enumeration->set_element_int ( i++, GDT_DRIVER_MODE_PRESET_HIGH, EV_DRIVER_PRESET_HI );
            enumeration->set_element_int ( i++, GDT_DRIVER_MODE_PRESET_OFF, EV_DRIVER_PRESET_HIZ );
        }
    }
}

ev_RTLS_driver_mode GDT_ChannelPE::PropertyToDriverMode(const char* driverModeValue)
{
    if (driverModeValue) {
        if (!strcmp(GDT_DRIVER_MODE_PATTERN, driverModeValue)) return EV_DRIVER_ANRZ;
        if (!strcmp(GDT_DRIVER_MODE_PRESET_LOW, driverModeValue)) return EV_DRIVER_PRESET_LOW;
        if (!strcmp(GDT_DRIVER_MODE_PRESET_HIGH, driverModeValue)) return EV_DRIVER_PRESET_HI;
        if (!strcmp(GDT_DRIVER_MODE_PRESET_OFF, driverModeValue)) return EV_DRIVER_PRESET_HIZ;
        if (!strcmp(GDT_DRIVER_MODE_STATIC_LOW, driverModeValue)) return EV_DRIVER_STATIC_LOW;
        if (!strcmp(GDT_DRIVER_MODE_STATIC_HIGH, driverModeValue)) return EV_DRIVER_STATIC_HI;
        if (!strcmp(GDT_DRIVER_MODE_STATIC_OFF, driverModeValue)) return EV_DRIVER_DROFF;
        if (!strcmp(GDT_DRIVER_MODE_STATIC_ON, driverModeValue)) return EV_DRIVER_DRON;
    }
    return EV_DRIVER_NC;
}

const char GDT_ChannelPE::GDT_MUX_MODE_NOMUX[] = "Mux: Normal";
const char GDT_ChannelPE::GDT_MUX_MODE_MUX[] = "Mux: Dual Pin";
const char GDT_ChannelPE::GDT_MUX_MODE_QUAD[] = "Mux: Quad Pin";
const char GDT_ChannelPE::GDT_MUX_MODE_NODIFF[] = "Diff: Normal";
const char GDT_ChannelPE::GDT_MUX_MODE_DIFF[] = "Diff: Differential";

const char GDT_ChannelPE::GDT_STROBE_MODE_NORMAL[] = "Pattern (Normal)";
const char GDT_ChannelPE::GDT_STROBE_MODE_MASK[] = "Mask";
const char GDT_ChannelPE::GDT_STROBE_MODE_FLOAT[] = "Enable Float";
const char GDT_ChannelPE::GDT_STROBE_MODE_STATE[] = "Enable Active";

void 
GDT_ChannelPE::InitCmpModeEnum (EVD_GDTProperty *epropx) 
{
    if (epropx) {
        EVD_GDTEnumeration* enumeration = epropx->obtain_enumeration("StrobeMode");
        if (enumeration)
        {
            int i = 0;
            enumeration->Zap();
            enumeration->set_element_int(i++, GDT_STROBE_MODE_NORMAL, EV_STROBE_NORM);
            enumeration->set_element_int(i++, GDT_STROBE_MODE_STATE, EV_STROBE_STATE);
            enumeration->set_element_int(i++, GDT_STROBE_MODE_FLOAT, EV_STROBE_FLOAT);
            enumeration->set_element_int(i++, GDT_STROBE_MODE_MASK, EV_STROBE_MASK);
        }
    }
}

const char *GDT_ChannelPE::StrobeModeToProperty(ev_RTLS_strobe_mode strobe_mode)
{
    switch (strobe_mode)
    {
    case EV_STROBE_NORM: return GDT_STROBE_MODE_NORMAL;
    case EV_STROBE_MASK: return GDT_STROBE_MODE_MASK;
    case EV_STROBE_FLOAT: return GDT_STROBE_MODE_FLOAT;
    case EV_STROBE_STATE: return GDT_STROBE_MODE_STATE;
    default: return "";
    }
}

ev_RTLS_strobe_mode GDT_ChannelPE::PropertyToStrobeMode(const char* cmpModeValue)
{
    if (cmpModeValue) {
        if (!strcmp(GDT_STROBE_MODE_NORMAL, cmpModeValue)) return EV_STROBE_NORM;
        if (!strcmp(GDT_STROBE_MODE_MASK, cmpModeValue)) return EV_STROBE_MASK;
        if (!strcmp(GDT_STROBE_MODE_FLOAT, cmpModeValue)) return EV_STROBE_FLOAT;
        if (!strcmp(GDT_STROBE_MODE_STATE, cmpModeValue)) return EV_STROBE_STATE;
    }
    return EV_STROBE_NC;
}

const char GDT_ChannelPE::GDT_TERM_MODE_NOTERM[] = "Pattern (Normal)";
const char GDT_ChannelPE::GDT_TERM_MODE_PULLUP[] = "Pull Up";
const char GDT_ChannelPE::GDT_TERM_MODE_PULLDOWN[] = "Pull Down";
const char GDT_ChannelPE::GDT_TERM_MODE_LOADON[] = "Always Load";
const char GDT_ChannelPE::GDT_TERM_MODE_LOADOFF[] = "No Loads";
const char GDT_ChannelPE::GDT_TERM_MODE_DRIVELOW[] = "Drive Low";
const char GDT_ChannelPE::GDT_TERM_MODE_DRIVEHIGH[] = "Drive High";
const char GDT_ChannelPE::GDT_TERM_MODE_VTERM[] = "VTT";
const char GDT_ChannelPE::GDT_TERM_MODE_HVTT[] = "HVTT";
const char GDT_ChannelPE::GDT_TERM_MODE_PULLUPNL[] = "Pull Up No Load";
const char GDT_ChannelPE::GDT_TERM_MODE_PULLDOWNNL[] = "Pull Down No Load";
const char GDT_ChannelPE::GDT_TERM_MODE_DRIVELOWNL[] = "Drive Low No Load";
const char GDT_ChannelPE::GDT_TERM_MODE_DRIVEHIGHNL[] = "Drive High No Load";
const char GDT_ChannelPE::GDT_TERM_MODE_DRIVEONNL[] = "Drive On No Load";
const char GDT_ChannelPE::GDT_TERM_MODE_UNKNOWN[] = "Unknown";

void 
GDT_ChannelPE::InitTerminationModeEnum (EVD_GDTProperty *epropx) 
{
    if (epropx) {
        int i = 0;
        epropx->change_enum_int(i++, GDT_TERM_MODE_NOTERM, NO_TERMINATION);
        if (GetPEType() != GDT_FXHVChannelPEType)
            epropx->change_enum_int(i++, GDT_TERM_MODE_PULLDOWNNL, PULL_DOWN_NO_LOAD);
        if (GetPEType() != GDT_FXHVChannelPEType)
            epropx->change_enum_int(i++, GDT_TERM_MODE_PULLUPNL, PULL_UP_NO_LOAD);
        if (GetPEType() != GDT_FXHVChannelPEType)
            epropx->change_enum_int(i++, GDT_TERM_MODE_PULLDOWN, PULL_DOWN_PIN);
        if (GetPEType() != GDT_FXHVChannelPEType)
            epropx->change_enum_int(i++, GDT_TERM_MODE_PULLUP, PULL_UP_PIN);
        epropx->change_enum_int(i++, GDT_TERM_MODE_LOADON, LOAD_ON_PIN);
        epropx->change_enum_int(i++, GDT_TERM_MODE_LOADOFF, LOAD_OFF_PIN);
        if (GetPEType() != GDT_FXHVChannelPEType)
            epropx->change_enum_int(i++, GDT_TERM_MODE_VTERM, LOAD_VTT);
        if (GetPEType() == GDT_FXHSChannelPEType)
            epropx->change_enum_int(i++, GDT_TERM_MODE_HVTT, LOAD_HVTT);
    }
}

const char * GDT_ChannelPE::TerminationModeToProperty(ev_RTLS_pin_mode load_mode)
{
    switch (load_mode)
      {
      case NO_TERMINATION:      return GDT_TERM_MODE_NOTERM;
      case PULL_UP_PIN:         return GDT_TERM_MODE_PULLUP;
      case PULL_DOWN_PIN:       return GDT_TERM_MODE_PULLDOWN;
      case LOAD_ON_PIN:         return GDT_TERM_MODE_LOADON;
      case LOAD_OFF_PIN:        return GDT_TERM_MODE_LOADOFF;
      case DRIVE_LOW_PIN:       return GDT_TERM_MODE_UNKNOWN;
      case DRIVE_HIGH_PIN:      return GDT_TERM_MODE_UNKNOWN;
      case LOAD_VTT:            return GDT_TERM_MODE_VTERM;
      case LOAD_HVTT:           return GDT_TERM_MODE_HVTT;
      case PULL_UP_NO_LOAD:     return GDT_TERM_MODE_PULLUPNL;
      case PULL_DOWN_NO_LOAD:   return GDT_TERM_MODE_PULLDOWNNL;
      case DRIVE_LOW_NO_LOAD:   return GDT_TERM_MODE_UNKNOWN;
      case DRIVE_HIGH_NO_LOAD:  return GDT_TERM_MODE_UNKNOWN;
      case DRIVE_ON_NO_LOAD:    return GDT_TERM_MODE_UNKNOWN;
      default:                  return GDT_TERM_MODE_UNKNOWN;
      }
}

ev_RTLS_pin_mode GDT_ChannelPE::PropertyToTerminationMode(const char* terminationModeValue)
{
    if (terminationModeValue) {
        if (!strcmp(GDT_TERM_MODE_NOTERM, terminationModeValue)) return NO_TERMINATION;
        if (!strcmp(GDT_TERM_MODE_PULLUP, terminationModeValue)) return PULL_UP_PIN;
        if (!strcmp(GDT_TERM_MODE_PULLDOWN, terminationModeValue)) return PULL_DOWN_PIN;
        if (!strcmp(GDT_TERM_MODE_LOADON, terminationModeValue)) return LOAD_ON_PIN;
        if (!strcmp(GDT_TERM_MODE_LOADOFF, terminationModeValue)) return LOAD_OFF_PIN;
        if (!strcmp(GDT_TERM_MODE_DRIVELOW, terminationModeValue)) return DRIVE_LOW_PIN;
        if (!strcmp(GDT_TERM_MODE_DRIVEHIGH, terminationModeValue)) return DRIVE_HIGH_PIN;
        if (!strcmp(GDT_TERM_MODE_VTERM, terminationModeValue)) return LOAD_VTT;
        if (!strcmp(GDT_TERM_MODE_HVTT, terminationModeValue)) return LOAD_HVTT;
        if (!strcmp(GDT_TERM_MODE_PULLUPNL, terminationModeValue)) return PULL_UP_NO_LOAD;
        if (!strcmp(GDT_TERM_MODE_PULLDOWNNL, terminationModeValue)) return PULL_DOWN_NO_LOAD;
        if (!strcmp(GDT_TERM_MODE_DRIVELOWNL, terminationModeValue)) return DRIVE_LOW_NO_LOAD;
        if (!strcmp(GDT_TERM_MODE_DRIVEHIGHNL, terminationModeValue)) return DRIVE_HIGH_NO_LOAD;
        if (!strcmp(GDT_TERM_MODE_DRIVEONNL, terminationModeValue)) return DRIVE_ON_NO_LOAD;
    }
    return PM_NC;
}

const char GDT_ChannelPE::GDT_LOAD_MODE_NORMAL[] = "Pattern (Normal)";
const char GDT_ChannelPE::GDT_LOAD_MODE_ON[] = "On";
const char GDT_ChannelPE::GDT_LOAD_MODE_OFF[] = "Off";

void 
GDT_ChannelPE::InitLoadModeEnum (EVD_GDTProperty *epropx) 
{
    if (epropx) {
        int i = 0;
        epropx->change_enum_int(i++, GDT_LOAD_MODE_NORMAL, i);
        epropx->change_enum_int(i++, GDT_LOAD_MODE_ON, i);
        epropx->change_enum_int(i++, GDT_LOAD_MODE_OFF, i);
    }
}

const char GDT_ChannelPE::GDT_VTT_MODE_HIGH[] = "HVtt (Pattern)";
const char GDT_ChannelPE::GDT_VTT_MODE_NORMAL[] = "Vtt (Pattern)";
const char GDT_ChannelPE::GDT_VTT_MODE_OFF[] = "Off";

void 
GDT_ChannelPE::InitVTTModeEnum (EVD_GDTProperty *epropx) 
{
    if (epropx) {
        int i = 0;
        epropx->change_enum_int(i++, GDT_VTT_MODE_NORMAL, i);
        epropx->change_enum_int(i++, GDT_VTT_MODE_OFF, i);
    }
}

const char GDT_ChannelPE::GDT_PPMU_FORCE_V[] = "Voltage";
const char GDT_ChannelPE::GDT_PPMU_FORCE_I[] = "Current";
const char GDT_ChannelPE::GDT_PPMU_FORCE_N[] = "HiZ Mode";

void 
GDT_ChannelPE::InitPPMUForceModeEnum (EVD_GDTProperty *epropx) 
{
    if (epropx) {
        int i = 0;
        epropx->change_enum_int ( i++, GDT_PPMU_FORCE_V, MSD_PPMU_FORCE_V);
        epropx->change_enum_int ( i++, GDT_PPMU_FORCE_I, MSD_PPMU_FORCE_I); 
        epropx->change_enum_int ( i++, GDT_PPMU_FORCE_N, MSD_PPMU_FORCE_N); 
    }
}


void GDT_ChannelPE::SetProperty_PPMUForceMode(int pinIndex, int forceMode)
{
    EVD_GDTProperty *propx = get_property("PPMUForceMode");
    if (forceMode == MSD_PPMU_FORCE_V)
        propx->change_property_enum(pinIndex, GDT_PPMU_FORCE_V);
    else if (forceMode == MSD_PPMU_FORCE_I)
        propx->change_property_enum(pinIndex, GDT_PPMU_FORCE_I);
    else
        propx->change_property_enum(pinIndex, GDT_PPMU_FORCE_N);
}

int GDT_ChannelPE::GetProperty_PPMUForceMode(int pinIndex)
{
    EVD_GDTProperty *propx = get_property("PPMUForceMode");
    const char* forceMode = propx->get_property_enum(pinIndex);
    if (strcmp(forceMode, GDT_PPMU_FORCE_V) == 0)
        return MSD_PPMU_FORCE_V;
    else if (strcmp(forceMode, GDT_PPMU_FORCE_I) == 0)
        return MSD_PPMU_FORCE_I;
    else
        return MSD_PPMU_FORCE_N;
}

const char GDT_ChannelPE::GDT_PPMU_MEASURE_V[] = "Voltage";
const char GDT_ChannelPE::GDT_PPMU_MEASURE_I[] = "Current";
const char GDT_ChannelPE::GDT_PPMU_MEASURE_GONOGO[] = "Go/No go";

void 
GDT_ChannelPE::InitPPMUMeasureModeEnum (EVD_GDTProperty *epropx) 
{
    if (epropx) {
        int i = 0;
        epropx->change_enum_int ( i++, GDT_PPMU_MEASURE_I, MSD_PPMU_MEASURE_I );
        epropx->change_enum_int ( i++, GDT_PPMU_MEASURE_V, MSD_PPMU_MEASURE_V );
    }
}

void GDT_ChannelPE::SetProperty_PPMUMeasureMode(int pinIndex, int measureMode)
{
    EVD_GDTProperty *propx = get_property("PPMUMeasureMode");
    if (measureMode == MSD_PPMU_MEASURE_V)
        propx->change_property_enum(pinIndex, GDT_PPMU_MEASURE_V);
    else if (measureMode == MSD_PPMU_MEASURE_I)
        propx->change_property_enum(pinIndex, GDT_PPMU_MEASURE_I);
    else
        propx->change_property_enum(pinIndex, GDT_PPMU_MEASURE_GONOGO);
}

int GDT_ChannelPE::GetProperty_PPMUMeasureMode(int pinIndex)
{
    EVD_GDTProperty *propx = get_property("PPMUMeasureMode");
    const char* measureMode = propx->get_property_enum(pinIndex);
    if (strcmp(measureMode, GDT_PPMU_MEASURE_V) == 0)
        return MSD_PPMU_MEASURE_V;
    else
        return MSD_PPMU_MEASURE_I;
}

const char GDT_ChannelPE::GDT_PPMU_RANGE_2_uA[] = "2 uA";
const char GDT_ChannelPE::GDT_PPMU_RANGE_20_uA[] = "20 uA";
const char GDT_ChannelPE::GDT_PPMU_RANGE_200_uA[] = "200 uA";
const char GDT_ChannelPE::GDT_PPMU_RANGE_2_mA[] = "2 mA";
const char GDT_ChannelPE::GDT_PPMU_RANGE_25_mA[] = "25 mA";

void 
GDT_ChannelPE::InitPPMUIRangeEnum (EVD_GDTProperty *epropx, bool isHV) 
{
    if (epropx) {
        int i = 0;
        if (!isHV) {
            epropx->change_enum_float(i++, GDT_PPMU_RANGE_2_uA, 2e-6);
        }
        epropx->change_enum_float(i++, GDT_PPMU_RANGE_20_uA, 2e-5);
        epropx->change_enum_float(i++, GDT_PPMU_RANGE_200_uA, 2e-4);
        epropx->change_enum_float(i++, GDT_PPMU_RANGE_2_mA, 2e-3);
        epropx->change_enum_float(i++, GDT_PPMU_RANGE_25_mA, 2.5e-2);
    }
}

void GDT_ChannelPE::SetProperty_PPMUIRange(int pinIndex, float range)
{
    EVD_GDTProperty *propx = get_property("PPMUIRange");
    range = range * 1.1; // to avoid rounding errors
    if (range > 25e-3)
        propx->change_property_enum(pinIndex, GDT_PPMU_RANGE_25_mA);
    else if (range > 2e-3)
        propx->change_property_enum(pinIndex, GDT_PPMU_RANGE_2_mA);
    else if (range > 200e-6)
        propx->change_property_enum(pinIndex, GDT_PPMU_RANGE_200_uA);
    else if (range > 20e-6)
        propx->change_property_enum(pinIndex, GDT_PPMU_RANGE_20_uA);
    else
        propx->change_property_enum(pinIndex, GDT_PPMU_RANGE_2_uA);
}

const char GDT_ChannelPE::GDT_PPMU_ACTION_POWER_UP[] = "Enable";
const char GDT_ChannelPE::GDT_PPMU_ACTION_POWER_DOWN[] = "Disable";
const char GDT_ChannelPE::GDT_PPMU_ACTION_CONN[] = "Connect";
const char GDT_ChannelPE::GDT_PPMU_ACTION_DISCONN[] = "Disconnect";
const char GDT_ChannelPE::GDT_PPMU_ACTION_OO_NC[] = "";
//
// probably won't need these ones, but they are in the enum
const char GDT_ChannelPE::GDT_PPMU_ACTION_APPLY[] = "Apply";
const char GDT_ChannelPE::GDT_PPMU_ACTION_REMOVE[] = "Remove";
//
// this function is going to look a little weird, but that is because it is mapping cadence
// terminology to envision etic terminology. Cadence's connect/disconnect are equivalent to
// envision's apply/remove. 
void 
GDT_ChannelPE::InitPPMUActionEnum (EVD_GDTProperty *epropx) 
{
    if (epropx) {
        int i = 0;
        epropx->change_enum_int(i++, GDT_PPMU_ACTION_OO_NC, OO_NC);
        epropx->change_enum_int(i++, GDT_PPMU_ACTION_CONN,  APPLY);             // connected and powered up
        epropx->change_enum_int(i++, GDT_PPMU_ACTION_DISCONN, REMOVE);          // disconnected and powered down
        epropx->change_enum_int(i++, GDT_PPMU_ACTION_POWER_UP, POWER_UP);       // powered up
        epropx->change_enum_int(i++, GDT_PPMU_ACTION_POWER_DOWN, POWER_DOWN);   // powered down
    }
}

ev_RTLS_on_off GDT_ChannelPE::PropertyToAction(const char* actionString)
{
    if (actionString) {
        if (!strcmp(GDT_PPMU_ACTION_CONN, actionString)) return APPLY;              // connected and powered up
        if (!strcmp(GDT_PPMU_ACTION_DISCONN, actionString)) return REMOVE;          // disconnected and powered down
        if (!strcmp(GDT_PPMU_ACTION_APPLY, actionString)) return  APPLY;            // not used
        if (!strcmp(GDT_PPMU_ACTION_REMOVE, actionString)) return REMOVE;           // not used
        if (!strcmp(GDT_PPMU_ACTION_POWER_UP, actionString)) return  POWER_UP;      // powered up
        if (!strcmp(GDT_PPMU_ACTION_POWER_DOWN, actionString)) return POWER_DOWN;   // powered down
    }
    return OO_NC;
}
//***********************************************FXTMU**********************************************************************//
const char GDT_ChannelPE::GDT_MEASURE_FREQUENCY[]	= "Frequency"	;
const char GDT_ChannelPE::GDT_MEASURE_PERIOD[] 	 	= "Period"		;
const char GDT_ChannelPE::GDT_MEASURE_PULSEWIDTH[]  	= "Pulsewidth"	;
const char GDT_ChannelPE::GDT_MEASURE_DELAY[] 	    = "Delay"		;
const char GDT_ChannelPE::GDT_MEASURE_RISETIME[] 	= "Risetime"	;
const char GDT_ChannelPE::GDT_MEASURE_FALLTIME[] 	= "Falltime"	;
const char GDT_ChannelPE::GDT_MEASURE_DIGITIZE[] 	= "Digitize"	;
const char GDT_ChannelPE::GDT_MEASURE_DUTYCYCLE[]   	= "DutyCycle"	;


const char GDT_ChannelPE::GDT_CMP_HIGH[] = "HIGH";
const char GDT_ChannelPE::GDT_CMP_LOW[]  = "LOW";

const char GDT_ChannelPE::GDT_FALSE[] = "FALSE";
const char GDT_ChannelPE::GDT_TRUE[]  = "TRUE";

const char GDT_ChannelPE::GDT_RELATIVE[] = "RELATIVE";
const char GDT_ChannelPE::GDT_ABSOLUTE[] = "ABSOLUTE";

const char GDT_ChannelPE::GDT_PRESCALER_ONE[]      = "1";
const char GDT_ChannelPE::GDT_PRESCALER_TWO[]      = "2";
const char GDT_ChannelPE::GDT_PRESCALER_FOUR[]     = "4";
const char GDT_ChannelPE::GDT_PRESCALER_EIGHT[]    = "8";
const char GDT_ChannelPE::GDT_PRESCALER_SIXTEEN[]  = "16";

const char GDT_ChannelPE::GDT_RISING_EDGE[]  = "Rising";
const char GDT_ChannelPE::GDT_FALLING_EDGE[] = "Falling";

const char GDT_ChannelPE::GDT_DIRECT_PATH[]        = "Direct";
const char GDT_ChannelPE::GDT_INDIRECT_PATH[]      = "Indirect";
const char GDT_ChannelPE::GDT_BUFFERED_PATH[]      = "Buffered";
const char GDT_ChannelPE::GDT_BYPASS[]             = "BYPASS";
const char GDT_ChannelPE::GDT_FILTER_100KHZ[]      = "100KHz";
const char GDT_ChannelPE::GDT_FILTER_1MHZ[]        = "1MHz";
const char GDT_ChannelPE::GDT_FILTER_10MHZ[]       = "10MHz";
const char GDT_ChannelPE::GDT_25V_BUFFERED_PATH[]  = "25V";
const char GDT_ChannelPE::GDT_100V_BUFFERED_PATH[] = "100V";

