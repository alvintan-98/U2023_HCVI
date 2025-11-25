/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File:

    Created:  Mark Deome,  Date

    Purpose: ASCII string generators for RTLS call backs.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	2-26-90 .MED. Added NGM ifdefs around get_mode routine. 
	3-13-90 .MED. Added get_int and get_pin_name routines.
	4-12-90 .MED. Changed to new naming scheme.
	11-02-92 vas  Added evR_get_drive_format_efm()
	6-08-93  vas  Revised PT_8VPWR and PT_16PWR enums
	              Expanded PPMU channel control enums for Delta Series
	12-19-96  vas  Revised for Delta NT (SPR LTXtr08407)
	09-04-97 Niro Added check for "BAD_FLOAT_VALUE" in function evR_get_float.
                      (SPR Nr : 08276)
        09-09-97 Niro Modified the #define of NUM_BUFS       from 20 to 96 and
                                   #define of MAX_STR_LENGTH from 25 to 64.
                      (SPR Nr : 08276)
   ***************************************************************************** */
#include <stdio.h>
#include <param_limits.h>
#include <dev/UTLDigitalSupport.h>

/* 090997, Niro : Modified the Number of Buffer and their size on Mark Deome's request. */
/* #define NUM_BUFS 20 */
/* #define MAX_STR_LENGTH 25 */
#define NUM_BUFS 96
#define MAX_STR_LENGTH 64

/* ***************************************************************************** */

static char buff[NUM_BUFS][MAX_STR_LENGTH];
static int buf_ptr;

const char *evR_get_int(int32 value, int32 do_hex)
{
  if (value == TR_NO_INT)
    return("UTL_VOID");
  else
    if (value == TR_NULL_PIN)
      return("TR_NULL_PIN");
  else
    if (value == TR_NULL_GROUP)
      return("TR_NULL_GROUP");
  else
    if (do_hex)
      sprintf(buff[buf_ptr%NUM_BUFS],"0x%X",value);
  else
    sprintf(buff[buf_ptr%NUM_BUFS],"%d",value);
  return (buff[buf_ptr++%NUM_BUFS]);			/* return buffer */
}

/* ***************************************************************************** */

const char *evR_get_float(tr_float_int32 value, char term)
{
  int32 xx;
  const char *zz;

  if (value == TR_NO_FLOAT)
    return("TR_NO_FLOAT");
  else
    if (value == BAD_FLOAT_NUMBER)
      return("BAD_FLOAT_NUMBER");
  else
    if (value == TR_AUTO_RANGE)
      return("TR_AUTO_RANGE");
  else
    if (value == EV_MIN_CONSTRAINT)
      return("EV_MIN_CONSTRAINT");
  else
    if (value == EV_MAX_CONSTRAINT)
      return("EV_MAX_CONSTRAINT");
  else
    if (term == '%')			/* percent sign */
      sprintf(buff[buf_ptr%NUM_BUFS],"%g%%",value*100);
  else
    if (term == ' ')			/* not type defined */
      sprintf(buff[buf_ptr%NUM_BUFS],"%g",value);
  else
    {
      zz = feng(value,0);				/* convert to string */
      xx = strlen(zz);					/* find length of string */
      strcpy(buff[buf_ptr%NUM_BUFS],zz);		/* copy to our buffer */
      buff[buf_ptr%NUM_BUFS][xx] = term;		/* add user's term */
      buff[buf_ptr%NUM_BUFS][xx+1] = '\0';		/* terminate string */
    }
  return (buff[buf_ptr++%NUM_BUFS]);			/* return buffer */
}

/* ***************************************************************************** */

const char *evR_get_float(tr_float_int32 value, const char *term_ptr)
{
  //int32 xx;
  const char *zz;

  if (value == TR_NO_FLOAT)
    return("TR_NO_FLOAT");
  else
    if (value == BAD_FLOAT_NUMBER)
      return("BAD_FLOAT_NUMBER");
  else
    if (value == TR_AUTO_RANGE)
      return("TR_AUTO_RANGE");
  else
    if (value == EV_MIN_CONSTRAINT)
      return("EV_MIN_CONSTRAINT");
  else
    if (value == EV_MAX_CONSTRAINT)
      return("EV_MAX_CONSTRAINT");
  else
    if (term_ptr == NULL)			/* not type defined */
      sprintf(buff[buf_ptr%NUM_BUFS],"%g",value);
  else
    if (strcmp(term_ptr, "%") == 0)			/* percent sign */
      sprintf(buff[buf_ptr%NUM_BUFS],"%g%%",value*100);
  else
    {
      zz = feng(value,0);				/* convert to string */
      //xx = strlen(zz);					/* find length of string */
      strcpy(buff[buf_ptr%NUM_BUFS],zz);		/* copy to our buffer */
      strcat(buff[buf_ptr%NUM_BUFS],term_ptr);		/* add user's term */
    }
  return (buff[buf_ptr++%NUM_BUFS]);			/* return buffer */
}

/* ***************************************************************************** */


const char *evR_get_state(int32 state)
{
  switch(state) {
    case REMOVE:  		return("REMOVE");
    case APPLY:		   	return("APPLY");
    case CONN: 			return("CONN");
    case DISCONN:		return("DISCONN");
    case RSEQ:			return("RSEQ");
    case RSEQ_SWAP:		return("RSEQ_SWAP");
    case POWER_UP:		return("POWER_UP");
    case POWER_DOWN:		return("POWER_DOWN");
    case RSEQ_SWAP_FROM:		return("RSEQ_SWAP_FROM");
    case TR_NO_INT:
      return("UTL_VOID");
    default:
      sprintf(buff[buf_ptr%NUM_BUFS],"%d",state);
      return(buff[buf_ptr++%NUM_BUFS]);
  }
}

/* ***************************************************************************** */

const char *evR_get_meas_method(int32 method)
{
  switch(method) {
    case PARALLEL:  		return("PARALLEL");
    case SERIAL:  		return("SERIAL");
    case GANGED:  		return("GANGED");
    case TR_NO_INT:  		return("UTL_VOID");
    default:
      sprintf(buff[buf_ptr%NUM_BUFS],"%d",method);
      return(buff[buf_ptr++%NUM_BUFS]);
  }
}
/* ***************************************************************************** */

const char *evR_get_pin_name(int32 pin_def)
{
    TR_DEBUG1(RTLS_IDENTIFY, BIT_4, FALSE, " Enter evR_get_pin_name(%d)", pin_def);

    return evR_get_pin_name(pin_def, MAX_PIN_STRING_LEN);
}

/* ***************************************************************************** */

const char *evR_get_pin_name(int32 pin_def, int32 max_chars)
{
    TR_DEBUG2(RTLS_IDENTIFY, BIT_4, FALSE, " Enter evR_get_pin_name(%d, %d)", pin_def, max_chars);

    EV_Pgid pgid(pin_def);
    return pgid.GetExprString(max_chars);
}

/* ***************************************************************************** */
// cached external buffer version
const char *evR_get_cached_pin_name(int32 pin_def, char* buf, int32 max_chars)
{
	TR_DEBUG3(RTLS_IDENTIFY, BIT_4, FALSE, "Enter evR_get_cached_pin_name(%d, 0x%08X, %d)", pin_def, buf, max_chars);

	EV_Pgid pgid(pin_def);
	return pgid.GetCachedExprString(buf, max_chars);
}

/* ***************************************************************************** */

int32 evR_RTLS_add_field(char *buff_local, int32 lix, const char *field)
{
  int32 ii;
  int32 size = strlen(field);

  for (ii = lix; ii < lix+size; ii++)
    buff_local[ii] = field[ii-lix];
  buff_local[ii] = '\0';
  return(ii);
}

/* ***************************************************************************** */

const char *evR_SR_bit_resource(int32 bit)
{
  switch(bit) {
    case ANALOG_SS: 	return("ANALOG_SS");
    case INIT_HW:       return("INIT_HW");
    case TESTHEAD_SS:	return("TESTHEAD_SS");
    case TIMING_SS:	return("TIMING_SS");
    case CPM_MEM:	return("CPM_MEM");
    case DPM_MEM:	return("DPM_MEM");
    case WCM_MEM:	return("WCM_MEM");
    case WFDG_SS:	return("WFDG_SS");
    default:		return(evR_get_int(bit, TRUE));
  }
}

/* ***************************************************************************** */

const char *evR_get_resource(int32 resource)
{
  int32 first_time = 1;
  int32 lix = 0;
  int32 ii;

  switch(resource) {
    case RESET_NORM: 	return("RESET_NORM");
    case RESET_ALL: 	return("RESET_ALL");
    default:
      for (ii = 1; ii < RESET_ALL; ii <<= 1)
        if (ii & resource)
          {
            if (first_time)
              first_time = 0;
            else
              lix = evR_RTLS_add_field(buff[buf_ptr%NUM_BUFS],lix," | ");
            lix = evR_RTLS_add_field(buff[buf_ptr%NUM_BUFS],lix,evR_SR_bit_resource(ii));
          }
      if (resource & INIT_HW)
      {
         lix = evR_RTLS_add_field(buff[buf_ptr%NUM_BUFS],lix," | ");
         lix = evR_RTLS_add_field(buff[buf_ptr%NUM_BUFS],lix,evR_SR_bit_resource(INIT_HW));
      }
       return(buff[buf_ptr++%NUM_BUFS]);
  }
}

/* ***************************************************************************** */

const char *evR_get_pin_type(int32 pin_type)
{
   //2009/08/21 -mpb-  SPR 125061 - Added SERDES_PIN.  Also reordered
   //switch statement to match order of enum ev_RTLS_pin_type
  switch(pin_type) {
    case NORMAL_PIN:		return("DigitalPin");
    case ANALOG_PIN:		return("DSPPin");
    case CBIT_PIN:		return("CBitPin");
    case POWER_PIN:		return("PowerPin");
    case HIGH_POWER_PIN:	return("PowerPin");
    case HIGH_VOLTAGE_PIN:	return("DigitalPin");
    case DC_PIN:		return("PowerPin");
    case DCREF_PIN:		return("VIPin");
    case RESOURCE_PIN:		return("ResourcePin");
    case NULL_PIN:		return("NullPin");
    case GROUND_PIN:		return("GroundPin");
    case SERDES_PIN:		return("SerdesPin");
    case TR_NO_INT:		return("UTL_VOID");
    default:			return("Unknown pin_type");
  }
}

/* ***************************************************************************** */

const char *evR_get_pin_dir(int32 pin_dir)
{
  switch(pin_dir) {
    case INPUT_PIN:	return("InputPin");
    case OUTPUT_PIN:	return("OutputPin");
    case BIDIRECT_PIN:	return("BidirectPin");
    case FREERUN_CLOCK:	return("FREERUN_CLOCK");
    case GATED_CLOCK:	return("GATED_CLOCK");
    case INHIBIT_CLOCK:	return("INHIBIT_CLOCK");
    case TR_NO_INT:	return("UTL_VOID");
    default:		return("Unknown pin_dir");
  }
}

/* ***************************************************************************** */

const char *evR_get_pin_mode(int32 pin_mode)
{
  switch(pin_mode) {
    case NO_TERMINATION:	return("DynamicLoad");
    case PULL_UP_PIN:		return("Dynamic50OhmToVih");
    case LOAD_ON_PIN:		return("StaticLoadOn");
    case LOAD_OFF_PIN:		return("NoTermination");
    case DRIVE_LOW_PIN:		return("Static50OhmToVil");
    case DRIVE_HIGH_PIN:	return("Static50OhmToVih");
    case PULL_DOWN_PIN:		return("Dynamic50OhmToVil");
    case VTERM_PIN:             return("Dynamic50OhmToVref");
    case PULL_UP_NO_LOAD:	return("Dynamic50OhmToVih");
    case PULL_DOWN_NO_LOAD:	return("Dynamic50OhmToVil");
    case DRIVE_LOW_NO_LOAD:	return("Static50OhmToVil");
    case DRIVE_HIGH_NO_LOAD:	return("Static50OhmToVih");
    case DRIVE_ON_NO_LOAD:	return("NoTermination");
    case ZRTD_PULL_UP_PIN:	return("ZeroRTDToVih");
    case ZRTD_PULL_DOWN_PIN:	return("ZeroRTDToVil");
    case LOAD_VTT:              return("Dynamic50OhmToVref");
    case LOAD_HVTT:             return("HVDynamic50OhmToVref");
    case TR_NO_INT:		return("UTL_VOID");
    default:			return("Unknown pin_mode");
  }
}

/* ***************************************************************************** */

const char *evR_get_driver_mode(int32 driver_mode)
{
  switch(driver_mode) {
    case EV_DRIVER_ANRZ:  return("DynamicDrvEnable"); 
    case EV_DRIVER_ARZ:   return("DynamicDrvEnable");
    case EV_DRIVER_FRZ:   return("DynamicDrvEnable");
    case EV_DRIVER_DROFF: return("StaticDrvOff");
    case EV_DRIVER_DRON:  return("StaticDrvOn");
    case TR_NO_INT:     return("UTL_VOID");
    default:			return("Unknown driver_mode");
  }
}

/* ***************************************************************************** */

const char *evR_get_drive_format_efm(int32 drive_format)
{
  switch(drive_format) {
    case EV_DRIVE_EFM_RZ:   return("EV_DRIVE_EFM_RZ"); 
    case EV_DRIVE_EFM_RO:   return("EV_DRIVE_EFM_RO");
    case EV_DRIVE_EFM_NRZ:  return("EV_DRIVE_EFM_NRZ");
    case EV_DRIVE_EFM_RTC:  return("EV_DRIVE_EFM_RTC");
    default:			return("Unknown drive_format");
  }
}

/* ***************************************************************************** */

const char *evR_get_strobe_mode(int32 strobe_mode)
{
  switch(strobe_mode) {
    case EV_STROBE_NORM:		return("ActiveStrobe");
    case EV_STROBE_MASK:		return("MaskStrobe");
    case EV_STROBE_FLOAT:		return("MaskActive");
    case EV_STROBE_STATE:		return("MaskFloat");
    case EV_STROBE_LEVEL:		return("ValidLevelStrobe");
    case TR_NO_INT:			return("UTL_VOID");
    default:				return("Unknown_strobe");
  }
}
/* ***************************************************************************** */
const char *evR_get_driver_state(int32 driver_state)
{
  switch(driver_state) {
    case EV_DRIVE_NORM:			return("DriveData");
    case EV_DRIVE_LOW:			return("DriveLow");
    case EV_DRIVE_HIGH:			return("DriveHigh");
    case EV_DRIVE_ON:			return("DriveOn");
    case EV_DRIVE_OFF:			return("DriveOff");
    case EV_DRIVE_PULL_DOWN:		return("DriveLow");
    case EV_DRIVE_PULL_UP:		return("DriveHigh");
    case EV_DRIVE_DATA:			return("DriveData");
    case EV_DRIVE_XOR:		        return("DriveXORData");
    case TR_NO_INT:			return("UTL_VOID");
    default:	       			return("Unkown_driver");
  }
}
/* ***************************************************************************** */
const char *evR_get_load_state(int32 load_state)
{
  switch(load_state) {
    case EV_LOAD_NORM:			return("LoadIO");
    case EV_LOAD_ON:   			return("LoadOn");
    case EV_LOAD_OFF:			return("LoadOff");
    case EV_LOAD_DATA:			return("LoadIO");
    case EV_LOAD_XOR:		        return("LoadXORIO");
    case EV_LOAD_LV:			return("LoadIOLV");
    case EV_LOAD_LV_XOR:		return("LoadXORIOLV");
    case TR_NO_INT:			return("UTL_VOID");
    default:				return("Unknown_load ");
  }
}
/* ***************************************************************************** */

const char *evR_get_expect_state(int32 state)
{
  switch(state) {
    case EV_EX_PASS:	return("EV_EX_PASS");
    case EV_EX_FAIL:	return("EV_EX_FAIL");
    case EV_DONT_CARE:	return("EV_DONT_CARE");
    case TR_NO_INT:	return("UTL_VOID");
    default:		return("Unknown expect state");
  }
}

/* ***************************************************************************** */

const char *evR_get_boolean(int32 status)
{
  switch(status) {
    case TRUE: 		return("true");
    case FALSE:		return("false");
    case TR_NO_INT:	return("UTL_VOID");
    default:		return(evR_get_int(status,FALSE));
  }
}

/* ***************************************************************************** */

const char *evR_get_pin_state(int32 pin_state)
{
  switch(pin_state) {
    case LS_OFF:		return("LS_OFF");
    case LS_LOW:		return("LS_LOW");
    case LS_HIGH:		return("LS_HIGH");
    case LS_FLOAT:		return("LS_FLOAT");
    case LS_VALID_LEVEL:	return("LS_VALID_LEVEL");
    case TR_NO_INT:		return("UTL_VOID");
    default:			return(evR_get_int(pin_state,FALSE));
  }
}

/* ***************************************************************************** */

const char *evR_CN_bit_relay(int32 relay)
{
  switch(relay) {
    case DCL_RELAY: 		return("DCL_RELAY");
    case CAL_RELAY:		return("CAL_RELAY");
    case CAL1_RELAY:		return("CAL1_RELAY");
    case MEAS_RELAY:		return("MEAS_RELAY");
    case AUX_RELAY:		return("AUX_RELAY");
    case PPMU_RELAY:		return("PPMU_RELAY");
    case PMU_RELAY:		return("PMU_RELAY");
    case PMU_TO_QUAD:		return("PMU_TO_QUAD");
    case MEAS_KELVIN:		return("MEAS_KELVIN");
    case ADC_RELAY:		return("ADC_RELAY");
    case USER_SETUP:		return("USER_SETUP");
    default:			return(evR_get_int(relay, TRUE));
  }
}

/* ***************************************************************************** */

const char *evR_get_relay_cntl(int32 relay_cntl)
{
  int32 first_time = 1;
  int32 lix = 0;
  int32 ii;

  switch(relay_cntl) {
    case DCL: 		return("DCL");
    case ::ADC:		return("ADC");
    case PMU: 		return("PMU");
    case PPMU: 		return("PPMU");
    case ALL_RELAYS: 	return("ALL_RELAYS");
    case DC_REF:        return("DC_REF");
    default:
      for (ii = 1; ii < DC_REF; ii <<= 1)
        if (ii & relay_cntl)
          {
            if (first_time)
              first_time = 0;
            else
              lix = evR_RTLS_add_field(buff[buf_ptr%NUM_BUFS],lix," | ");
            lix = evR_RTLS_add_field(buff[buf_ptr%NUM_BUFS],lix,evR_CN_bit_relay(ii));
          }
       return(buff[buf_ptr++%NUM_BUFS]);
  }
}

/* ***************************************************************************** */

const char *evR_PT_bit_field(int32 bit)
{
  switch(bit) {
    case PT_VRNG1PWR:		return("DPS_VRNG1");
    case PT_VRNG2PWR:		return("DPS_VRNG2");
    case PT_VRNG3PWR:		return("DPS_VRNG3");
    case PT_POWER:		return("PT_POWER");
    case PT_DC: 		return("PT_DC");
    case PT_DCREF: 		return("PT_DCREF");
    case PT_HIGHPOWER:		return("PT_HIGHPOWER");
    case PT_HIGHVOLTAGE:	return("PT_HIGHVOLTAGE");
    case PT_NORM:		return("PT_NORM");
    case PT_MUX:		return("PT_MUX");
    case PT_RES:		return("PT_RES");
    case PT_CBIT:		return("PT_CBIT");
    case PT_MIX:		return("PT_MIX");
    case PT_OUT:		return("PT_OUT");
    case PT_IN:			return("PT_IN");
    case PT_BI:			return("PT_BI");
    case PT_PUP:		return("PT_PUP");
    case PT_PDOWN:		return("PT_PDOWN");
    case PT_NT:			return("PT_NT");
    case PT_ANALOG:		return("PT_ANALOG");
    case PT_HIPER2:		return("PT_HIPER2");
    case PT_NO_PPMU:		return("PT_NO_PPMU");
    case PT_NULL:		return("PT_NULL");
    case PT_SERDES:		return("PT_SERDES");
    case PT_LOAD_ON_PIN:	return("PT_LOAD_ON_PIN");
    case PT_LOAD_OFF_PIN:	return("PT_LOAD_OFF_PIN");
    case PT_DRIVE_LOW_PIN:	return("PT_DRIVE_LOW_PIN");
    case PT_DRIVE_HIGH_PIN:	return("PT_DRIVE_HIGH_PIN");
    default:			return("???");
  }
}

const char *evR_get_pt_flags(int32 pt_flags)
{
  boolean first_time = TRUE;
  int lix = 0;

  for (unsigned32 ii = PT_POWER; ii < PT_MAX_FLAG; ii <<= 1)
    if (ii & pt_flags) {
      if (first_time)
        first_time = FALSE;
      else
        lix = evR_RTLS_add_field(buff[buf_ptr%NUM_BUFS], lix, " | ");
      lix = evR_RTLS_add_field(buff[buf_ptr%NUM_BUFS], lix, evR_PT_bit_field(ii));
    }
  return(buff[buf_ptr++%NUM_BUFS]);
}

/* ***************************************************************************** */

const char *evR_get_patt_control(int32 pt_control)
{
  switch(pt_control) {
      case EV_PATT_NORM:	return("EV_PATT_NORM");
      case EV_PATT_FAILS:	return("EV_PATT_FAILS");
      case EV_PATT_PINS:	return("EV_PATT_PINS");
      case EV_PATT_WF:		return("EV_PATT_WF");
      case EV_NO_DLOG:		return("EV_NO_DLOG");
      case EV_PATT_ALL:		return("EV_PATT_ALL");
      case PC_NC:		return("PC_NC");
      default:			return("???");
  }
}

/* *****************************************************************************
   Routine: evR_get_tester_name
   Purpose: Get ASCII representation of tester type.
   ***************************************************************************** */

const char *evR_get_tester_name (int32 tester)
{
  // Unison platform only supports Diamond tester for now.
  // Additional logic will be needed to signature different type of testers.
  return "Diamond";
}

static struct EVc_DigInstTypeName {
    evC_inst_type Instrument;
    const char *Name;
} evc_DigInstTypeName[] = {
    {EVc_DIG_VX2,	"VX2"},
    {EVc_DIG_DDP,	"DDP"},
    {EVc_DIG_VX3,	"VX3"},
    {EVc_DIG_VX4,	"VX4"},
    {EVc_DIG_VX5,	"VX5"},
    {EVc_DIG_FX1,	"FX1"},
    {EVc_DIG_FXHV,	"FXHV"},
    {EVc_DIG_FXHD,	"FXHD"},
    {EVc_VI_DPS,	"DPS"},
    {EVc_VI_CPS,	"CPS"},
    {EVc_VI_AP,	        "AP"},
    {EVc_VI_ECPS,	"ECPS"},
    {EVc_VI_OVI,	"OVI"},
    {EVc_VI_HCOVI,	"HCOVI"},
    {EVc_VI_VI16,	"VI16"},
    {EVc_VI_VI16B,	"VI16B"},
    {EVc_FX_TMU,	"TMP"},
    {EVc_QTMU,	   "QTMP"},    
    {EVc_VI_GND,	"GND"},
    {EVc_DIGHSB,    "DIGHSB"},
    {EVc_AWGHSB,    "AWGHSB"},
    {EVc_DIG_HR,    "DIGHR"},  // droth spr119757
    {EVc_DIG_HS,    "DIGHS"},  // droth spr119757
    {EVc_DIG_STD,   "DIGSTD"}, // droth spr119757
    {EVc_CBIT,      "CBIT"},    // CBIT compatibility driver
    {EVc_SERDES_HSIO, "HSIO"}
};

int evD_get_instrument_type(int chan)
{
    // temporary hack to have something returned
    int inst_type = EVc_MAX_INST_TYPES;
    if (chan < EV_NUM_LOGIC_PINS)
    {  
        // If the pin is a digital pin
      evC_board_types_t bd_type = ev_ts->TesterHWConfig.tester_config.head[0].pe_type[(FX1_512PIN_MASK&chan)/PINS_PER_PE];
	    switch (bd_type ) 
	    {
	       case EVb_PECHF:
		   break;
	       case EVb_PECVX:
		   inst_type = EVc_DIG_VX4;
		   break;
	       case EVb_JPEC:
		   inst_type = EVc_DIG_VX5;
		   break;
	       case EVb_PECFX:
		   inst_type = EVc_DIG_FX1;
		   break;
	       case EVb_PECHS:
	       case EVb_PECFX2:
		   inst_type = EVc_DIG_FXHD;
		   break;
	       case EVb_PECFXHV:
		   inst_type = EVc_DIG_FXHV;
		   break;
	       default:
		   inst_type = EVc_DIG_DDP;
	}
    } 
    else if (EV_IS_VALID_DPS (chan))
        inst_type = EVc_VI_DPS;
    else if (EV_IS_VALID_CPS (chan))
        inst_type = EVc_VI_CPS;
    else if (EV_IS_VALID_AP (chan))
        inst_type = EVc_VI_AP;
    else if (EV_IS_VALID_ECPS (chan))
        inst_type = EVc_VI_ECPS;
    else if (EV_IS_VALID_OVI (chan))
        inst_type = EVc_VI_OVI;
    else if (EV_IS_VALID_HCOVI (chan))
        inst_type = EVc_VI_HCOVI;
    else if (EV_IS_VALID_VI16 (chan))
        inst_type = EVc_VI_VI16;
    else if (EV_IS_VALID_VI16B (chan))
        inst_type = EVc_VI_VI16B;
    else if (EV_IS_VALID_FXTMU (chan))
        inst_type = EVc_FX_TMU;
     else if (EV_IS_VALID_QTMU (chan))
        inst_type = EVc_QTMU;       
    else if (chan == THGND)
	inst_type = EVc_VI_GND;
    else if (EV_IS_VALID_DIGHSB(chan))
        inst_type = EVc_DIGHSB;
    else if (EV_IS_VALID_AWGHSB(chan))
        inst_type = EVc_AWGHSB;
    else if (EV_IS_VALID_DIGHR(chan)) // droth spr119757
        inst_type = EVc_DIG_HR;
    else if (EV_IS_VALID_DIGHS(chan)) // droth spr119757
        inst_type = EVc_DIG_HS;
    else if (EV_IS_VALID_DIGSTD(chan)) // droth spr119757
        inst_type = EVc_DIG_STD;
    else if (EV_IS_VALID_CBIT(chan))
        inst_type = EVc_CBIT;
    else if (EV_IS_VALID_HSIO(chan))
	inst_type = EVc_SERDES_HSIO;
    return inst_type;
}

const char* evD_get_instrument_name(int inst_type)
{
    const char* inst_name = "Unknown";
    for (int ii = 0; ii < EVc_MAX_INST_TYPES; ii++) {
        if (evc_DigInstTypeName[ii].Instrument == inst_type) {
	    inst_name = evc_DigInstTypeName[ii].Name;
	    break;
	}
    }
    return inst_name;
}


const char * evD_GetDigitalHWTypeName(evD_DigitalTypes dig_type)
{
	switch (dig_type) {
	// this should come from idriver. But it is not completed yet.
	// this is the temp solution.
	case evD_FX1Digital:    return "FX1";
        case evD_FXHVDigital:   return "FXHV";
        case evD_FXHSDigital:   return "FXHS";
        case evD_FXHDDigital:	return "FXHD";
	default: break ;
	}
	return NULL;
}

const char *evC_PinResourceTypeName (evC_PinResourceType res)
{
    switch (res) {
        case EVc_LogicPin:              return "LogicPin";
        case EVc_DPSPin:                return "DPSPin";
        case EVc_CBitPin:               return "CBitPin";
        case EVc_AnalogPin:             return "AnalogPin";
        case EVc_GroundPin:             return "GroundPin";
        case EVc_HiddenLogicPin:        return "HLogicPin";
        case EVc_SerDesLoopBack:        return "SerdesPin";
        case EVc_NoPinResource:
        default:                        return "NotUsed";
    }
}


