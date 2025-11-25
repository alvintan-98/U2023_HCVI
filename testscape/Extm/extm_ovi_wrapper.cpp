 /******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 */

static const char sccsidname   [] = "%Z% \n%Z%OVI Wrapper - %M%\n";
static const char sccsidversion[] = "%Z%\tVersion: %I%\n";
static const char sccsiddate   [] = "%Z%\tLast Modified: %G%";

#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <math.h>

#include "extm_tm_types.h"

#include "extm_common.h"

#include "ovi_ops.h"
#include "extm_ovi_wrapper.h"
 

#include "SystemInit.h"

#include "Ovi/Ovi.h"
#include "InitTester.h"

static Ovi ovi;

#define DEBUG_CODE( c ) c

#define OVI_PINS_PER_SLOT 8
#define OVI_NUM_SLOTS (OVI_MAX_CHANS/OVI_PINS_PER_SLOT)

unsigned short ExtmID = TM_EXTM_01;
PINMAP_STRUCT    extm_pinmap;

typedef enum
{
  ABUS_OPEN=0,
  ABUS_CHAN1=0x1,
  ABUS_CHAN2=0x2,
  ABUS_MODULATION=0x4
} OVI_ABUS_ENUM;

CHANNEL_MAP * ovi_map = NULL;
CHANNEL_MAP * hvi_map = NULL;

unsigned short MaxOviChannels;
unsigned short MaxHviChannels;

unsigned short StartOpcode = OVI_FIRST_OPCODE;
unsigned short EndOpcode   = OVI_LAST_OPCODE;

static char * OviValidate;
static char * HviValidate;

bool TestList ( ULONG instrument )
{
  ULONG max_chans = ( instrument == INSTRUMENT_OVI ) ? MaxOviChannels : MaxHviChannels;
  char * valid = ( instrument == INSTRUMENT_OVI ) ? OviValidate : HviValidate;
  int i;

  if ( num_chans==0 || num_chans > max_chans )
  {
    StiTraceForEnvision ("Invalid number of channels specified", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return false;
  }
  
  for ( i = 0; i < num_chans; i++ )
  {
    if ( (chan_list[i] > max_chans) || (!valid[chan_list[i]-1]) )
    {
      StiTraceForEnvision ( "Invalid channel found.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
      return false;
    }
  }

  return true;
}

#define CHAN(x) ((instrument == INSTRUMENT_OVI)?(ovi_map[chan_list[x]-1].pin):(hvi_map[chan_list[x]-1].pin))
#define SLOT(x) ((instrument == INSTRUMENT_OVI)?(ovi_map[chan_list[x]-1].slot):(hvi_map[chan_list[x]-1].slot))
#define RESOURCE(x) ((instrument == INSTRUMENT_OVI)?(OVI1 + chan_list[x]-1):(VI16_1 + chan_list[x]-1))

struct ABusStatusStruct
{
  int abus;
};

ABusStatusStruct abus_status[OVI_NUM_SLOTS];

static void init_abus_array(void);

void extm_activate_head(unsigned short head)
{
  //Stub for now until we figure out what we need to do 
  // to activate/deactivate a head

}

//Following functions were added for PMOS to control TIP light
//because they stopped using activate head
//Only CX tm uses it
int extm_set_tip(void)
{
    return(EXTM_PASS);
}
int extm_clr_tip(void)
{
    return(EXTM_PASS);
}
void extm_reinitialize_cookie(void)
{
  //Stub for now until we figure out what to do when
  // a test program is unloaded

    tcLog(EXTM_P_FILE|EXTM_P_PRT, "Got OVI Reinitialize cookie\n");
    if (extm_pinmap.data)
        {
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: ovi. freeing pinmap buf: %0*p\n", 2 + int(sizeof(WORD*)<<1), extm_pinmap.data);
        free((void *)extm_pinmap.data);
	extm_pinmap.data=NULL;
        }
}

void init_abus_array(void)
{
    int x;
    for (x=0; x<OVI_NUM_SLOTS; x++)
	    abus_status[x].abus=ABUS_OPEN;
}

bool extm_init_wrapper ( void )
{
  int i;
  int calyes = -1;
  char buffer[156];

  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_OVI, TM_EXTM_01 ) )
    return false;

  init_abus_array();

  if ( ( MaxOviChannels = LoadBoardList ( OVI_MAP_NAME, &ovi_map ) ) == 0 )
    return false;
  
  if ( MaxOviChannels > OVI_MAX_CHANS )
  {
    StiTraceForEnvision ( "Invalid number of channels loaded for OVI.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    printf ( "Invalid number of channels loaded for OVI.\n" );
    return false;
  }

  if ( ( MaxHviChannels = LoadBoardList ( HVI_MAP_NAME, &hvi_map ) ) == 0 )
    return false;
  
  if ( MaxHviChannels > HVI_MAX_CHANS )
  {
    StiTraceForEnvision ( "Invalid number of channels loaded for VI16.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    printf ( "Invalid number of channels loaded for VI16.\n" );
    return false;
  }

  OviValidate = ( char * ) malloc ( sizeof ( char ) * MaxOviChannels );
  HviValidate = ( char * ) malloc ( sizeof ( char ) * MaxHviChannels );
  
  return extm_reset_wrapper ();
}

bool extm_reset_wrapper ( void )
{
  int i;
  StiVi* oviPtr = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
    if (!oviPtr)
        return false;


  if (IsSystemStarted())
  {
    memset ( OviValidate, false, sizeof ( char ) * MaxOviChannels );
    memset ( HviValidate, false, sizeof ( char ) * MaxHviChannels );

    for ( i = 0; i < MaxOviChannels; i++ )
      if ( oviPtr->IsOvi (ovi_map[i].slot) )
        OviValidate[i] = true;

    for ( i = 0; i < MaxHviChannels; i++ )
      if ( oviPtr->IsVi16 (hvi_map[i].slot) )
        HviValidate[i] = true;

    oviPtr->StoreChannelMap(ovi_map, MaxOviChannels,TH_SLOT_OVI); 
    oviPtr->StoreChannelMap(hvi_map, MaxHviChannels,TH_SLOT_VI16); 
  }

  extm_init_status();
  ValidateDriver ( ExtmID );
  return true;
}

EXTM_FPTR extm_func[] = 
{ 
  set_ovi_v,                   // OVI_SETV
  set_ovi_i,                   // OVI_SETI
  set_ovi_normal,              // OVI_SET_NORMAL,
  set_ovi_normal_no_chan,      // OVI_SET_NORMAL_NO_CHAN,
  set_ovi_extended,            // OVI_SET_EXTENDED,
  set_ovi_extended_no_chan,    // OVI_SET_EXTENDED_NO_CHAN,
  conn_modulation,             // OVI_CONN_MODULATION
  disconn_modulation,          // OVI_DISCONN_MODULATION
  measure_ovi_v,               // OVI_MEASV
  measure_ovi_diff,            // OVI_MEASV_DIFF
  measure_ovi_i,               // OVI_MEASI
  read_ovi_measurement,        // OVI_MEAS_SYNCREAD
  reset_ovi,                   // OVI_RESET
  read_ovi,                    // OVI_READ_REGISTER
  set_ovi_reg,                 // OVI_SET_REGISTER

  conn_output_local,           // OVI_CONN_LOCAL
  conn_output_remote,          // OVI_CONN_REMOTE
  conn_output_vm,              // OVI_CONN_VM
  conn_output_remotehiz,       // OVI_CONN_REMOTEHIZ
  disconn_output,              // OVI_DISCONN_OUTPUT
  conn_ground_sense,           // OVI_CONN_GROUND_SENSE
  set_cbits_ovi_open,          // OVI_OPEN
  set_cbits_ovi_close,         // OVI_CLOSE
  set_cbits_ovi,               // OVI_CBITS
  set_cbits_ovi_no_chan,       // OVI_CBITS_NO_CHAN
  gate_ovi_on,                 // OVI_GATE_ON
  gate_ovi_off,                // OVI_GATE_OFF
  
  read_alarms,                 // OVI_READ_ALARMS
  clear_alarms,                // OVI_CLEAR_ALARMS

  check_calibration,	       // OVI_CHECK_CAL

  ovi_connect_cal_bus,         //OVI_CONNECT_CAL
  ovi_disconnect_cal_bus,      //OVI_DISCONNECT_CAL

  ovi_read_all_alarms,         // OVI_READ_ALLALARMS
  ovi_read_range,               // OVI_OP_READRANGE

  ovi_read_fifo_capture_count // OVI_OP_READ_FIFO_CAPTURE_COUNT
};

/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   OVI drivers
 ***    
 **************************************************************************
 **************************************************************************
 */

/******************************************************************
 *    int  set_ovi_v(void)
 *
 * Function to parse OVI_SETV action packet and call Step Tech
 * OVI driver function to program OVI hardware.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int set_ovi_v(void)
{
    UINT x, slot, pin, flag, instrument;
    float force_v, meas_i_max, imax_clamp, imin_clamp, fvrange;
    OVI_CONTROL_MODE cm;
    STISTATUS code;
    VI_RANGES irange, vrange;
    
    flag       = getLWdFrmAP();

    instrument = getLWdFrmAP();
    if (!TestList(instrument))
      return (EXTM_FAULT);
    
    force_v    = getFltFrmAP();

    if ( flag & OVI_SET_VRANGE )
      fvrange = getFltFrmAP();

    meas_i_max = getFltFrmAP();
    imax_clamp = getFltFrmAP();
    imin_clamp = getFltFrmAP();

    if(flag&OVI_SET_LARGECAP)
      cm=OVI_LOBAND;
    else if (flag&OVI_SET_SMALLCAP)
      cm=OVI_HIBAND;
    else
      cm=OVI_BAND_DEFAULT;
    
    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);

	irange = ovi.GetCurrentRange(slot, (double) meas_i_max);

	if ( irange == VI_RANGE_AUTO )
	{
	  StiTraceForEnvision ( "Max current value is illegal.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
	  return (EXTM_FAULT);
	}

	if ( flag & OVI_SET_VRANGE )
	  vrange = ovi.GetVoltageRange ( slot, ( double ) fvrange );
	else
	  vrange = VI_RANGE_AUTO;
	
        code = ovi.SetVoltage(slot,pin,(double)force_v, (double)imax_clamp,
                              (double)imin_clamp, irange,
			      vrange, cm);
        if (code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

/******************************************************************
 *    int  set_ovi_i(void)
 *
 * Function to parse OVI_SETI action packet and call Step Tech
 * OVI driver function to program OVI hardware.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int set_ovi_i(void)
{
    STISTATUS code;
    UINT x, slot, pin, flag, instrument;
    float force_i, vmax_clamp, vmin_clamp, fvrange, firange;
    /*    float meas_v_max=16.0;*/
    VI_RANGES vrange, irange;

    flag       = getLWdFrmAP();
    
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
      return (EXTM_FAULT);
    
    force_i = getFltFrmAP();

    if ( flag & OVI_SET_IRANGE )
      firange = getFltFrmAP();

    if ( flag & OVI_SET_VRANGE )
      fvrange = getFltFrmAP();

    vmax_clamp     = getFltFrmAP();
    vmin_clamp     = getFltFrmAP();

    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);

	if ( flag & OVI_SET_VRANGE )
	  vrange = ovi.GetMeasureVoltageRange ( slot, ( double ) fvrange );
	else
	  vrange = VI_RANGE_16V;

	if ( flag & OVI_SET_IRANGE )
	  irange = ovi.GetCurrentRange ( slot, ( double ) firange );
	else
	  irange = OVI_RANGE_AUTO;

        code = ovi.SetCurrent(slot,pin,(double)force_i,(double)vmax_clamp,
			      (double)vmin_clamp, irange, vrange, OVI_BAND_DEFAULT);

        if(code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

/******************************************************************
 *    int  conn_modulation(OVI_MODULATION)
 *
 * Function to loop through list of channels and call Step Tech
 * OVI driver function to connect/disconnect OVI modulation hardware.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int conn_modulation(void)
{
    OVI_MODULATION modulation;
    bool code = FALSE;
    UINT x, slot, pin, flag, instrument;
    
    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();

    if ( instrument != INSTRUMENT_OVI )
    {
      StiTraceForEnvision ( "Modulation called with non-OVI instrument", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    if (!TestList(instrument))
      return (EXTM_FAULT);
    

    if(flag&OVI_CONN_INVERT)
        modulation = OVI_INVERTED;
    else
        modulation = OVI_NORMAL;

    
    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);

        code |= (ovi.ConnectModulation(slot, pin, modulation) != STISTATUS_OK);

        if(code)
	  return(EXTM_FAULT);
    }

    return(EXTM_PASS);
}

int disconn_modulation(void)
{
    bool code = FALSE;
	bool last_mod = false;
    UINT x, slot, pin, /*flag,*/ instrument;
    
    /*flag     =*/ getLWdFrmAP();
    instrument = getLWdFrmAP();

    if ( instrument != INSTRUMENT_OVI )
    {
      StiTraceForEnvision ( "Modulation called with non-OVI instrument", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    if (!TestList(instrument))
      return (EXTM_FAULT);
    	
    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);
		
        code |= (ovi.DisconnectModulation(slot, pin) != STISTATUS_OK);
    }
	
    if(code)
      return(EXTM_FAULT);
	
    return(EXTM_PASS);
}

/******************************************************************
 *    int  gate_ovi(unsigned short opcode)
 *
 * Function to loop through list of channels and call Step Tech
 * OVI driver function to gate on/off OVI hardware.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int gate_ovi(bool gate_on)
{
    STISTATUS code = STISTATUS_OK;
    UINT x, slot, pin, /*flag,*/ instrument;

    /*flag     =*/ getLWdFrmAP();
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
      return (EXTM_FAULT);
    
    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);
	
	if (gate_on)
        {
            code = ovi.GateOn(slot, pin);
        }
	else
        {
            code = ovi.GateOff(slot, pin);
        }
        
        if(code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int gate_ovi_on(void)
{
  return gate_ovi(true);
}

int gate_ovi_off(void)
{
  return gate_ovi(false);
}

/******************************************************************
 *    int  conn_output(unsigned short)
 *
 * Function to parse OVI_CONN/DISCONN action packets and call Step Tech
 * OVI driver function to program OVI hardware.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/

int conn_output(OVI_CONNECTION_MODE conn)
{
    bool code =false ;
    UINT x, slot, pin, flag, instrument;
    VI_SWITCH_MODE switch_mode;
    BOOL hot_switch_relay_delay, delay_set;
    double hot_switch_relay_delay_time = 0.0;
    
    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
        return (EXTM_FAULT);
    
    switch_mode = (flag&OVI_CONN_HOTSWITCH) ? VI_HOT_SWITCH : VI_GATE_SWITCH;
    hot_switch_relay_delay = (flag&OVI_CONN_HOTSWITCH_DELAY) ? TRUE : FALSE;
    delay_set = (flag&OVI_CONN_HOTSWITCH_DELAY_TIME) ? TRUE : FALSE;
    if (hot_switch_relay_delay && delay_set)
        hot_switch_relay_delay_time = getFltFrmAP();

    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);

        if (flag&OVI_CONN_ANALOG_BUS)
        {
            if(pin>2)
            {
                StiTraceForEnvision ("Analog bus can be used only for channels 1 and 2", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR );
                return(EXTM_FAULT);
            }
            if(pin==2)
            {
                if(abus_status[slot].abus & ABUS_MODULATION)
                {
                    StiTraceForEnvision ("Analog bus being used for ripple source", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR );
                    return(EXTM_FAULT);
                }
                else
                    abus_status[slot].abus=ABUS_CHAN2;
            }
            code |= (ovi.ConnectAnalog(slot,pin,conn, switch_mode) != STISTATUS_OK);
        }
        else
        {
            if (hot_switch_relay_delay && ! delay_set)
            {   // default delay time.
                hot_switch_relay_delay_time = 0.001;
                StiViBoard* board = ovi.GetBoard (slot);
                if (board && pin >= 1 && pin <= VI16_PINS)
                    if (board->GetShadow().GetBandWidth(pin - 1) == VI_LOBAND)
                        hot_switch_relay_delay_time = 0.01;
            }
            code |= (ovi.Connect(slot, pin, conn, switch_mode, hot_switch_relay_delay_time) != STISTATUS_OK);
        }

        if(code)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

/* Wrappers for conn_output to be used from dispatcher */
int conn_output_local(void)
{
  return conn_output(OVI_LOCAL);
}

int conn_output_remote(void)
{
  return conn_output(OVI_REMOTE);
}

int conn_output_remotehiz(void)
{
  return conn_output(VI_REMOTE_HIZ);
}

int conn_output_vm(void)
{
  return conn_output(OVI_VM);
}

int disconn_output(void)
{
    bool code =false ;
    bool last_mod = false;
    UINT x, slot, pin, /*flag,*/ instrument;
    
    /*flag     = */ getLWdFrmAP();/*Not used*/
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
      return (EXTM_FAULT);
    
    UINT * slots = new UINT [num_chans];
    UINT * pins  = new UINT [num_chans];

    for ( x = 0; x < num_chans; x++ )
    { 
        slots[x] = SLOT(x);
        pins[x]  = CHAN(x);
    }

    code = ovi.Disconnect ( slots, pins, num_chans );

    delete [] slots;
    delete [] pins;
    if(code)
        return(EXTM_FAULT);
    return(EXTM_PASS);
}

int conn_ground_sense(void)
{
    bool code =false ;
    UINT x, slot, pin, flag, instrument;
    VI_RELAY_COMMAND command = VI_RELAY_OPEN;
    
    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
      return (EXTM_FAULT);

	if (flag & OVI_CONN_GS_LOCAL)
        command = VI_RELAY_CLOSE;

    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        code = (ovi.ConnectLocalGroundSense(slot, command) != STISTATUS_OK);
        if(code)
	        return(EXTM_FAULT);
    }
    return (EXTM_PASS);
}

/******************************************************************
 *    int  measure_ovi_v(void)
 *
 * Function to parse OVI_SETV action packet and call Step Tech
 * OVI driver function to program OVI hardware.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int measure_ovi_v(void)
{
    STISTATUS code = STISTATUS_OK;
    UINT x, l, slot,pin;
    UINT flag, instrument;
    unsigned short average=1;
    double sampled=SAMPLE_PERIOD_MINIMUM;
    float * measurement = NULL;
    unsigned long * ans_len;
    SYNCBUS_LINE sync = SYNCBUS_LINE_DISABLED;
    VI_MEASURE_MODE mode = VI_INTERNAL;
    double * rmeas = NULL;
    BOOL resetFifo = TRUE;
    //const char* syncref = NULL;

    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();

    if (!TestList(instrument))
        return (EXTM_FAULT);
    
    if(flag&OVI_MEAS_POINTS)
    {
        average = getWdFrmAP();
        sampled = (double) getFltFrmAP();
    }
        
    if ( flag & OVI_MEAS_CPU )
    {
        if ( flag & OVI_MEAS_AVERAGE )
        {
            measurement = (float *) malloc(sizeof(float)*num_chans);
        }
        else
        {
            if ( (rmeas = (double *) malloc (sizeof(double)*average)) == NULL )
            {
                StiTraceForEnvision("SW detected error: unable to allocate memory.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
                if ( measurement != NULL )
                    free (measurement);
                if ( rmeas != NULL )
                    free (rmeas);
                return(EXTM_FAULT);
            }
            measurement = (float *) malloc(sizeof(float)*num_chans*average);
        }

        if(measurement==NULL)
        {
            StiTraceForEnvision("SW detected error: unable to allocate memory.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
            if ( rmeas != NULL )
                free (rmeas);
            return(EXTM_FAULT);
        }   
    }

    if ( flag & (OVI_MEAS_STRIG | OVI_MEAS_SSAMP))
    {
        if (flag & OVI_MEAS_SYNCBUS_NUMBER)         // number
            sync = (SYNCBUS_LINE) (getWdFrmAP() - 1);
        else if (flag & OVI_MEAS_SYNCBUS_STRING)    // string ref
        {
            /*syncref =*/ get_string();
            sync = SYNCBUS_LINE_1;                  // Temp setting, changed per site later. 
        }
        else
            sync = (SYNCBUS_LINE) getLWdFrmAP();    // enum

        if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
        {
            StiTraceForEnvision("Invalid syncbus line number specified.  Valid range 1-8.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
            if ( measurement != NULL )
                free (measurement);
            if ( rmeas != NULL )
                free (rmeas);
            return(EXTM_FAULT);
        }
    }
    if ( flag & OVI_MEAS_STRIG)
        mode = VI_ASYNC_TRIGGER;
    if ( flag & OVI_MEAS_SSAMP )
        mode = VI_SYNC;
    if ( flag & OVI_MEAS_NO_RESET_FIFO )
      resetFifo = FALSE;

    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);

        if (flag & OVI_MEAS_SYNCBUS_STRING)  // string ref
        {
            //int resx = RESOURCE(x);
            //if(ovi.IsVi16B(slot))
                //resx = (VI16B1 + chan_list[x]-1);
            sync = SYNCBUS_LINE_1;
            if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
            {
                StiTraceForEnvision("Syncbus reference string did not resolve to a syncbus line.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
                if ( measurement != NULL )
                    free (measurement);
                if ( rmeas != NULL )
                    free (rmeas);
                return(EXTM_FAULT);
            }
        }
        if ( flag & OVI_MEAS_CPU )
        {
            if ( flag & OVI_MEAS_AVERAGE )
            {
                measurement[x] = ovi.MeasureAverageVoltage(slot,pin, (int)average, sampled);

                if ( measurement[x] == INVALID_FLOAT )
            {
                    free (measurement);
                    if ( rmeas != NULL )
                        free (rmeas);
                    return (EXTM_FAULT);
                }
            }
            else
            {
                code = ovi.MeasureVoltage ( slot, pin, rmeas, (int)average, sampled);

                if ( code != STISTATUS_OK )
                {
                    if ( measurement != NULL )
                        free (measurement);
                    if ( rmeas != NULL )
                        free (rmeas);
                    return (EXTM_FAULT);
                }

                for ( l=0; l < average; l++)
                    measurement[x*average+l]=rmeas[l];
            }
        }
        else
        {
            code = ovi.MeasureSetup (slot, pin, VI_MODE_VOLTAGE, mode, average, sampled, sync, resetFifo);
        }

        if(code==STISTATUS_ERROR)
        {
            if ( measurement != NULL )
                free (measurement);
            if ( rmeas != NULL )
                free (rmeas);
            return(EXTM_FAULT);
        }
    }

    if ( flag & OVI_MEAS_CPU )
        add_pin_data ( measurement, sizeof(float)*((flag&OVI_MEAS_AVERAGE)?1:average) );

    if ( rmeas != NULL )
        free (rmeas);
    
    return(EXTM_PASS);
}

/******************************************************************
 *    int  measure_ovi_i(void)
 *
 * Function to parse EXTM_OVIextm_ovi_SETV action packet and call Step Tech
 * OVI driver function to program OVI hardware.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int measure_ovi_i(void)
{
    STISTATUS code = STISTATUS_OK;
    UINT x, l, slot,pin;
    UINT flag, instrument;
    unsigned short average=1;
    double sampled=SAMPLE_PERIOD_MINIMUM;
    float * measurement = NULL;
    unsigned long * ans_len;
    SYNCBUS_LINE sync = SYNCBUS_LINE_DISABLED;
    VI_MEASURE_MODE mode = VI_INTERNAL;
    BOOL resetFifo = TRUE;
    double * rmeas = NULL;
    //const char* syncref = NULL;

    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
        return (EXTM_FAULT);
    
    if(flag&OVI_MEAS_POINTS)
    {
        average = getWdFrmAP();
        sampled = (double) getFltFrmAP();
    }

    if ( flag & OVI_MEAS_CPU )
    {
        if ( flag & OVI_MEAS_AVERAGE )
        {
            measurement = (float *) malloc(sizeof(float)*num_chans);
        }
        else
        {
            if ( (rmeas = (double *) malloc (sizeof(double)*average)) == NULL )
            {
                StiTraceForEnvision("SW detected error: unable to allocate memory.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
                if ( measurement != NULL )
                    free (measurement);
                if ( rmeas != NULL )
                    free (rmeas);

                return(EXTM_FAULT);
            }
            measurement = (float *) malloc(sizeof(float)*num_chans*average);
        }

        if(measurement==NULL)
        {
            StiTraceForEnvision("SW detected error: unable to allocate memory.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
            if ( measurement != NULL )
                free (measurement);
            if ( rmeas != NULL )
                free (rmeas);
            return(EXTM_FAULT);
        }   
    }

    if ( flag & (OVI_MEAS_STRIG | OVI_MEAS_SSAMP))
    {
        if (flag & OVI_MEAS_SYNCBUS_NUMBER)         // number
            sync = (SYNCBUS_LINE) (getWdFrmAP() - 1);
        else if (flag & OVI_MEAS_SYNCBUS_STRING)    // string ref
        {
            /*syncref =*/ get_string();
            sync = SYNCBUS_LINE_1;                  // Temp setting, changed per site later. 
        }
        else
            sync = (SYNCBUS_LINE) getLWdFrmAP();    // enum

        if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
        {
            StiTraceForEnvision("Invalid syncbus line number specified.  Valid range 1-8.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
            if ( measurement != NULL )
                free (measurement);
            if ( rmeas != NULL )
                free (rmeas);
            return(EXTM_FAULT);
        }
    }
    if ( flag & OVI_MEAS_STRIG )
        mode = VI_ASYNC_TRIGGER;
    if ( flag & OVI_MEAS_SSAMP )
        mode = VI_SYNC;
    if ( flag & OVI_MEAS_NO_RESET_FIFO )
        resetFifo = FALSE;

    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);

        if (flag & OVI_MEAS_SYNCBUS_STRING)  // string ref
        {
            //int resx = RESOURCE(x);
            //if(ovi.IsVi16B(slot))
                //resx = (VI16B1 + chan_list[x]-1);
            sync = SYNCBUS_LINE_1;
            if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
            {
                StiTraceForEnvision("Syncbus reference string did not resolve to a syncbus line.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
                if ( measurement != NULL )
                    free (measurement);
                if ( rmeas != NULL )
                    free (rmeas);
                return(EXTM_FAULT);
            }
        }
        if ( flag & OVI_MEAS_CPU )
        {
            if ( flag & OVI_MEAS_AVERAGE )
            {
                measurement[x] = ovi.MeasureAverageCurrent(slot,pin, (int)average, sampled);

                if ( measurement[x] == INVALID_FLOAT )
                {
                    free (measurement);
                    if ( rmeas != NULL )
                        free (rmeas);
                    return (EXTM_FAULT);
                }
            }
            else
            {
                code = ovi.MeasureCurrent ( slot, pin, rmeas, (int)average, sampled);
                if ( code != STISTATUS_OK )
                {
                    if ( measurement != NULL )
                        free (measurement);
                    if ( rmeas != NULL )
                        free (rmeas);
                    return (EXTM_FAULT);
                }

                for ( l=0; l < average; l++)
                    measurement[x*average+l]=rmeas[l];
            }
        }
        else
        {
            code = ovi.MeasureSetup (slot, pin, VI_MODE_CURRENT, mode, average, sampled, sync, resetFifo);
        }

        if(code==STISTATUS_ERROR)
        {
            if ( measurement != NULL )
                free (measurement);
            if ( rmeas != NULL )
                free (rmeas);

            return(EXTM_FAULT);
        }
    }

    if ( flag & OVI_MEAS_CPU )
        add_pin_data ( measurement, sizeof(float)*((flag&OVI_MEAS_AVERAGE)?1:average) );

    if ( rmeas != NULL )
        free (rmeas);

    return(EXTM_PASS);
}
/******************************************************************
 *    int  measure_ovi_diff(void)
 *
 * Function to parse OVI_MEASV_DIFF action packet and call Step Tech
 * OVI driver function to program OVI hardware.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int measure_ovi_diff(void)
{
    STISTATUS code = STISTATUS_OK;
    int sts =EXTM_PASS;
    UINT flag, instrument;
    unsigned short average=1;
    double sampled = SAMPLE_PERIOD_MINIMUM;
    UINT x, l, slot,pin;
    UINT slot2,pin2;
    float * measurement = NULL;
    unsigned long * ans_len;
    SYNCBUS_LINE sync = SYNCBUS_LINE_DISABLED;
    ULONG max_chans;
    VI_MEASURE_MODE mode = VI_INTERNAL;
    double * rmeas = NULL;
    BOOL resetFifo = TRUE;
    int i;
    //const char* syncref = NULL;

    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
        return (EXTM_FAULT);
    
    max_chans = ( instrument == INSTRUMENT_OVI ) ? MaxOviChannels : MaxHviChannels;

    if ( num_chans2==0 || num_chans2 > max_chans )
    {
        StiTraceForEnvision ("Invalid number of channels specified",STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
        if ( measurement != NULL )
            free (measurement);
        return (EXTM_FAULT);
    }
  
    for ( i = 0; i < num_chans2; i++ )
    {
        if ( (instrument == INSTRUMENT_OVI) && (!ovi.IsOvi(ovi_map[chan_list2[i]-1].slot) ) )
        {
            StiTraceForEnvision ( "Invalid OVI channel found", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
            if ( measurement != NULL )
                free (measurement);
            return (EXTM_FAULT);
        }
        else if ( (instrument == INSTRUMENT_HVI) && (!ovi.IsVi16(hvi_map[chan_list2[i]-1].slot) ) )
        {
            StiTraceForEnvision ( "Invalid VI16 channel found", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
            if ( measurement != NULL )
                free (measurement);
            return (EXTM_FAULT);
        }
    }

    if(flag&OVI_MEAS_POINTS)
    {
        average = getWdFrmAP();
        sampled = (double) getFltFrmAP();
    }

//      if ( ( measurement = (float *) malloc ( sizeof(float) * num_chans ) ) == NULL )
//      {
//        StiTraceForEnvision("SW: Memory allocation failure.",STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
//        if ( measurement != NULL )
//  	free (measurement);
//        return (EXTM_FAULT);
//      }

    if ( flag & OVI_MEAS_CPU )
    {
        if ( flag & OVI_MEAS_AVERAGE )
        {
            measurement = (float *) malloc(sizeof(float)*num_chans);
        }
        else
        {
            if ( (rmeas = (double *) malloc (sizeof(double)*average)) == NULL )
            {
                StiTraceForEnvision("SW detected error: unable to allocate memory.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
                if ( measurement != NULL )
                    free (measurement);
                if ( rmeas != NULL )
                    free (rmeas);
                return(EXTM_FAULT);
            }
            measurement = (float *) malloc(sizeof(float)*num_chans*average);
        }

        if(measurement==NULL)
        {
            StiTraceForEnvision("SW detected error: unable to allocate memory.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
            if ( rmeas != NULL )
                free (rmeas);
            return(EXTM_FAULT);
        }   
    }

    if ( flag & (OVI_MEAS_STRIG | OVI_MEAS_SSAMP))
    {
        if (flag & OVI_MEAS_SYNCBUS_NUMBER)         // number
            sync = (SYNCBUS_LINE) (getWdFrmAP() - 1);
        else if (flag & OVI_MEAS_SYNCBUS_STRING)    // string ref
        {
            /*syncref =*/ get_string();
            sync = SYNCBUS_LINE_1;                  // Temp setting, changed per site later. 
        }
        else
            sync = (SYNCBUS_LINE) getLWdFrmAP();    // enum

        if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
        {
            StiTraceForEnvision("Invalid syncbus line number specified.  Valid range 1-8.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
            if ( measurement != NULL )
                free (measurement);
            if ( rmeas != NULL )
                free (rmeas);
            return(EXTM_FAULT);
        }
    }
    if ( flag & OVI_MEAS_STRIG )
      mode = VI_ASYNC_TRIGGER;
    if ( flag & OVI_MEAS_SSAMP )
      mode = VI_SYNC;
    if ( flag & OVI_MEAS_NO_RESET_FIFO )
      resetFifo = FALSE;
    
    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
        pin  = CHAN(x);

        if (flag & OVI_MEAS_SYNCBUS_STRING)  // string ref
        {
            //int resx = RESOURCE(x);
            //if(ovi.IsVi16B(slot))
                //resx = (VI16B1 + chan_list[x]-1);
            sync = SYNCBUS_LINE_1;
            if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
            {
                StiTraceForEnvision("Syncbus reference string did not resolve to a syncbus line.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
                if ( measurement != NULL )
                    free (measurement);
                if ( rmeas != NULL )
                    free (rmeas);
                return(EXTM_FAULT);
            }
        }
        pin2  = ((instrument==INSTRUMENT_OVI)?(ovi_map[chan_list2[x]-1].pin):(hvi_map[chan_list2[x]-1].pin));
        slot2 = ((instrument==INSTRUMENT_OVI)?(ovi_map[chan_list2[x]-1].slot):(hvi_map[chan_list2[x]-1].slot));
	
        if ( slot != slot2 )
        {
            StiTraceForEnvision("Channels must be on the same board.",STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
            if ( measurement != NULL )
                free (measurement);
            return (EXTM_FAULT);
        }	

//        measurement[x] = ovi.MeasureDifferential(slot,pin,pin2);

//        if ( measurement[x] == INVALID_FLOAT )
//        {
//  	if ( measurement != NULL )
//  	  free (measurement);
//  	return (EXTM_FAULT);
//        }

        if ( flag & OVI_MEAS_CPU )
        {
            if ( flag & OVI_MEAS_AVERAGE )
            {
                measurement[x] = ovi.MeasureAverageDifferential (slot,pin,pin2, (int)average, sampled);

                if ( measurement[x] == INVALID_FLOAT )
                {
                    free (measurement);
                    if ( rmeas != NULL )
                        free (rmeas);
                    return (EXTM_FAULT);
                }
            }
            else
            {
                code = ovi.MeasureDifferential ( slot, pin,pin2, rmeas, (int)average, sampled);

                if ( code != STISTATUS_OK )
                {
                    if ( measurement != NULL )
                        free (measurement);
                    if ( rmeas != NULL )
                        free (rmeas);
                    return (EXTM_FAULT);
                }

                for ( l=0; l < average; l++)
                    measurement[x*average+l]=rmeas[l];
            }
        }
        else
        {
          code = ovi.MeasureSetup (slot, pin, pin2, mode, average, sampled, sync, resetFifo);
        }

        if(code==STISTATUS_ERROR)
        {
            if ( measurement != NULL )
                free (measurement);
            if ( rmeas != NULL )
                free (rmeas);
            return(EXTM_FAULT);
        }
    }

    if ( flag & OVI_MEAS_CPU )
        add_pin_data ( measurement, sizeof(float)*((flag&OVI_MEAS_AVERAGE)?1:average) );

    if ( rmeas != NULL )
        free (rmeas);

    //    add_pin_data (measurement, sizeof(float));

    return(sts);
}

/******************************************************************
 *    int read_ovi_measurement(void)
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int read_ovi_measurement(void)
{
    STISTATUS code = STISTATUS_OK;
    UINT x, l, slot,pin;
    UINT flag, instrument;
    float sampled=SAMPLE_PERIOD_MINIMUM;
    USHORT points = 1;
    float * measurement;
    double * rmeas;
    unsigned long * ans_len;

    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
      return (EXTM_FAULT);    

    if ( flag & OVI_MEAS_POINTS )
      points = getWdFrmAP();

    if ( flag & OVI_MEAS_OBSOLETE )
    {
      points = 0;
      flag |= OVI_MEAS_AVERAGE;
    }

    if ( flag & OVI_MEAS_AVERAGE )
      measurement = (float *) malloc (sizeof(float)*num_chans);
    else
    {
      measurement = (float *) malloc (sizeof(float)*num_chans*points);
      rmeas = (double *) malloc (sizeof(double)*points);

      if(rmeas==NULL)
      {  
	StiTraceForEnvision("SW detected error: unable to allocate memory.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
	return(EXTM_FAULT);
      }   
    }

    if(measurement==NULL)
    {  
      StiTraceForEnvision("SW detected error: unable to allocate memory.", STITRACE_WRAPPER_OVI,STITRACE_STATUS_ERROR);
      if ( ( flag & OVI_MEAS_AVERAGE ) == 0 )
	free ( rmeas );

      return(EXTM_FAULT);
    }   

    for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
/* not used        pin  = CHAN(x);*/
	
	if ( flag & OVI_MEAS_AVERAGE )
	{
	  measurement[x] = ovi.ReadMeasuredAverage(slot,points);

	  if ( measurement[x] == INVALID_FLOAT )
	  {
	    free (measurement);
	    return (EXTM_FAULT);
	  }
	}
	else
	{
	  code = ovi.ReadMeasured(slot,rmeas, points);
	  if ( code != STISTATUS_OK )
	  {
	    free (measurement);
	    free (rmeas);
	    return (EXTM_FAULT);
	  }

	  for ( l=0; l<points; l++ )
	    measurement[x*points+l] = rmeas[l];
	}
    }

    if ( flag & OVI_MEAS_AVERAGE )
      add_pin_data (measurement, sizeof(float));
    else
    {
      add_pin_data (measurement, sizeof(float)*points);
      free (rmeas);
    }

    return(EXTM_PASS);
}


/******************************************************************
 *    int  read_ovi(void)
 *
 * Function to parse OVI_READ_REGISTER action packet.
 *
 * chan_list must have previously been initialized with a list of channels.
 * This is typically done within this action packet by one of the EXTM_CHAN_XXX
 * or EXTM_PIN_XXX function packets
 ****************************************************************/
int read_ovi(void)
{
    int sts =EXTM_PASS;
    unsigned short value;
    UINT flag, reg/*, instrument*/;

    flag       = getLWdFrmAP();
    /*instrument = */ getLWdFrmAP();

    if((flag>0x61) ||
       (flag>1 && flag<8)||
       (flag>0xf && flag<0x20)||
       (flag>0x21 && flag<0x48)||
       (flag>0x4c && flag<0x50)||
       (flag>0x50 && flag<0x58)||
       (flag>0x58 && flag<0x60))
              return(EXTM_FAULT);
    if(flag<0x50)
      reg=flag;
    else if(flag<0x60)
	reg=flag+ovi_map[chan_list[0]-1].pin-1;
    else
      reg=flag+((ovi_map[chan_list[0]-1].pin-1)*2);

    ovi.ReadRegister(ovi_map[chan_list[0]-1].slot,reg,&value);

    add_data_buffer (&value, sizeof(unsigned short), false);

    return(sts);
}

int set_ovi_reg(void)
{
    int sts =EXTM_PASS;
    UINT flag, reg, value/*, instrument*/;

    flag       = getLWdFrmAP();
    /*instrument =*/ getLWdFrmAP();
    
    value      = getLWdFrmAP();

    if((flag>0x61) ||
       (flag>1 && flag<8)||
       (flag>0xf && flag<0x20)||
       (flag>0x21 && flag<0x48)||
       (flag>0x4c && flag<0x50)||
       (flag>0x50 && flag<0x58)||
       (flag>0x58 && flag<0x60))
              return(EXTM_FAULT);
    if(flag<0x50)
      reg=flag;
    else if(flag<0x60)
	reg=flag+ovi_map[chan_list[0]-1].pin-1;
    else
      reg=flag+((ovi_map[chan_list[0]-1].pin-1)*2);

    ovi.WriteRegister(ovi_map[chan_list[0]-1].slot,reg,value);

    return(sts);
}

static bool set_cbits_ovi_opclose(OVI_RELAY_COMMAND cmd, unsigned short clist[], unsigned short cnum )
{
  STISTATUS sti_sts;
  UINT x;

  if ( !cnum )
    return false;

  for (x = 0; x < cnum; x++)
  {
    sti_sts=ovi.SetCBits(ovi_map[clist[x]-1].slot, ovi_map[clist[x]-1].pin, cmd);
    if(sti_sts==STISTATUS_ERROR)
      return false;
  }

  return true;
}

int set_cbits_ovi_close(void)
{
  UINT /*flag,*/ instrument;

  /*flag     =*/ getLWdFrmAP();
  instrument = getLWdFrmAP();

  if ( instrument == INSTRUMENT_HVI )
  {
    StiTraceForEnvision ( "Vi16 does not support cbits.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  if (!TestList(instrument))
    return (EXTM_FAULT);
    
  return ((set_cbits_ovi_opclose(OVI_RELAY_CLOSE, chan_list, num_chans)) ? (EXTM_PASS) : (EXTM_FAULT));
}

int set_cbits_ovi_open(void)
{
  UINT /*flag,*/ instrument;

  /*flag     =*/ getLWdFrmAP();
  instrument = getLWdFrmAP();

  if ( instrument == INSTRUMENT_HVI )
  {
    StiTraceForEnvision ( "Vi16 does not support cbits.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  if (!TestList(instrument))
    return (EXTM_FAULT);
    
  return ((set_cbits_ovi_opclose(OVI_RELAY_OPEN, chan_list, num_chans)) ? (EXTM_PASS) : (EXTM_FAULT));
}

/******************************************
 * If no channels specified, close all channels in set,
 * and open all other OVI's.
 */

int set_cbits_ovi_no_chan(void)
{
  UINT /*flag,*/ instrument;
  UINT x, i;
  unsigned short open_list[OVI_MAX_CHANS], open_num, full_list[OVI_MAX_CHANS];

  /*flag = */ getLWdFrmAP();/* Throw it away*/
  instrument = getLWdFrmAP();

  for ( i = 0; i < MaxOviChannels; i++ )
    full_list[i] = i+1;

  if ( instrument == INSTRUMENT_HVI )
  {
    StiTraceForEnvision ( "Vi16 does not support cbits.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  get_set2(); /* Get set from action packet*/

  if ( num_chans2 > MaxOviChannels )
  {
    StiTraceForEnvision ("Invalid number of channels specified", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  
  for ( i = 0; i < num_chans2; i++ )
  {
    if ( !ovi.IsOvi(ovi_map[chan_list2[i]-1].slot) ) 
    {
      StiTraceForEnvision ( "Invalid OVI channel found", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }
    else
    {
      full_list[chan_list2[i]-1] = 0;
    }
  }

  open_num = 0;

  for ( x = 0; x < MaxOviChannels; x++ )
  {
    if ( ( full_list[x] ) && ( ovi.IsOvi(ovi_map[x].slot) ) )
    {
      open_list[open_num] = x+1;
      open_num++;
    }
  }

  set_cbits_ovi_opclose(OVI_RELAY_OPEN, open_list, open_num);
  set_cbits_ovi_opclose(OVI_RELAY_CLOSE, chan_list2, num_chans2);

  return (EXTM_PASS);
}



#define HVI_MAX_SLOT 32*4 //32 slots * 4 cages
/******************************************
 * If set specified VI16 channels(VI16 and VI16B)
 * to normal mode
 */

int set_ovi_normal(void)
{
  UINT /*flag,*/ instrument;
  UINT x, slot;     
  unsigned short hvi_slots[HVI_MAX_SLOT + 1];

  /*flag =*/ getLWdFrmAP();/* Throw it away*/
  instrument = getLWdFrmAP();

  if ( instrument != INSTRUMENT_HVI )
  {
    StiTraceForEnvision ( "Supports only Vi16.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  if (!TestList(instrument))
      return (EXTM_FAULT); 
  memset(hvi_slots, 0, sizeof(unsigned short) * HVI_MAX_SLOT);
  for (x=0; x<num_chans; x++)
  {
    slot = SLOT(x);
    if(slot > HVI_MAX_SLOT)
        return EXTM_FAULT;
    if(hvi_slots[slot] != 1)
    {
        if(ovi.IsVi16B(slot))
            ovi.SetVi16BExtended(slot, false);
        hvi_slots[slot] = 1;
    }
  }

  return (EXTM_PASS);
}
/******************************************
 * If no channels specified, set all VI16 and VI16B channels
 * to normal mode
 */

int set_ovi_normal_no_chan(void)
{
  UINT /*flag,*/ instrument;
  UINT x, slot;     
  unsigned short hvi_slots[HVI_MAX_SLOT + 1];

  /*flag =*/ getLWdFrmAP();/* Throw it away*/
  instrument = getLWdFrmAP();

  if ( instrument != INSTRUMENT_HVI )
  {
    StiTraceForEnvision ( "Supports only Vi16.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  memset(hvi_slots, 0, sizeof(unsigned short) * HVI_MAX_SLOT);
  for ( x = 0; x < MaxHviChannels; x++ )
  {
      slot = hvi_map[x].slot;
      if(slot > HVI_MAX_SLOT)
      {
          printf("Invalid slot: %d - Max expected slot: %d\n", slot, HVI_MAX_SLOT); 
          return EXTM_FAULT;
      }
      if(hvi_slots[slot] != 1)
      {
          if(ovi.IsVi16B(slot))
              ovi.SetVi16BExtended(slot, false);
          hvi_slots[slot] = 1;
      }
  }
  return (EXTM_PASS);
}

/******************************************
 * If set specified VI16B channels
 * to extended mode
 */

int set_ovi_extended(void)
{
  UINT /*flag,*/ instrument;
  UINT x, slot;
  unsigned short hvi_slots[HVI_MAX_SLOT + 1];

  /*flag =*/ getLWdFrmAP();/* Throw it away*/
  instrument = getLWdFrmAP();

  if ( instrument != INSTRUMENT_HVI )
  {
    StiTraceForEnvision ( "Supports only Vi16.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  if (!TestList(instrument))
      return (EXTM_FAULT); 
  memset(hvi_slots, 0, sizeof(unsigned short) * HVI_MAX_SLOT);
  for (x=0; x<num_chans; x++)
  {
    slot = SLOT(x);
    if(slot > HVI_MAX_SLOT)
        return EXTM_FAULT;
    if(hvi_slots[slot] != 1)
    {
        if(ovi.IsVi16B(slot))
            ovi.SetVi16BExtended(slot, true);
        hvi_slots[slot] = 1;
    }
  }

  return (EXTM_PASS);
}

/******************************************
 * If no channels specified, set all VI16B channels
 * to extended mode
 */

int set_ovi_extended_no_chan(void)
{
  UINT /*flag,*/ instrument;
  UINT x, slot;
  unsigned short hvi_slots[HVI_MAX_SLOT + 1];

  /*flag =*/ getLWdFrmAP();/* Throw it away*/
  instrument = getLWdFrmAP();

  if ( instrument != INSTRUMENT_HVI )
  {
    StiTraceForEnvision ( "Supports only Vi16.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  memset(hvi_slots, 0, sizeof(unsigned short) * HVI_MAX_SLOT);
  for ( x = 0; x < MaxHviChannels; x++ )
  {
      slot = hvi_map[x].slot;
      if(slot > HVI_MAX_SLOT)
      {
          printf("Invalid slot: %d - Max expected slot: %d\n", slot, HVI_MAX_SLOT); 
          return EXTM_FAULT;
      }
      if(hvi_slots[slot] != 1)
      {
          if(ovi.IsVi16B(slot))
              ovi.SetVi16BExtended(slot, true);
          hvi_slots[slot] = 1;
      }
  }

  return (EXTM_PASS);
}


/********************************************
 * opcode must be OVI_CBITS
 *
 * If:
 *    No chans in list, done.
 *    Chan list, but set empty, OPEN chans in list
 */

int set_cbits_ovi (void)
{
  UINT /*flag,*/ instrument;
  UINT x;
  USHORT close_list[OVI_MAX_CHANS], open_list[OVI_MAX_CHANS];
  UINT num_close=0, num_open=0;

  /*flag =*/ getLWdFrmAP();/* Throw it away*/
  instrument = getLWdFrmAP();

  if ( instrument == INSTRUMENT_HVI )
  {
    StiTraceForEnvision ( "Vi16 does not support cbits.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  if (!TestList(instrument))
    return (EXTM_FAULT);

  get_set2();/* Get set from action packet*/

  if(num_chans2>MaxOviChannels)
    return(EXTM_FAULT);

  if(!num_chans2)
    return ((set_cbits_ovi_opclose(OVI_RELAY_OPEN, chan_list, num_chans)) ? (EXTM_PASS) : (EXTM_FAULT));

  /* chan_list2 is a set that contains a list of indexs into chan_list.
   * Each channel in chan_list whose index is contained in chan_list2 is closed.
   * All other channels in chan_list are opened.
   *
   *  That is, for following syntax:
   *
   *   set ovi chan<:2,7,12,25,30:> cbits [2,3,5]
   *
   *  The 2nd, 3rd, and 5th channels in the list should be closed 
   *    channels 7,12, and 30. 
   *  Since the 1st and 4th channels are not mentioned in the set, Channels 2, and 25
   *    are opened.
   */

  num_open=0;
  num_close=0;

  for ( x = 0; x < num_chans2; x++ )
  {
    if ( chan_list2[x] > num_chans )
    {
      StiTraceForEnvision ( "Index is out of range.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    close_list[num_close] = chan_list[chan_list2[x]-1];
    num_close++;
    chan_list[chan_list2[x]-1] = 0;
  }

  for ( x = 0; x < num_chans; x++ )
  {
    if ( chan_list[x] )
    {
      open_list[num_open] = chan_list[x];
      num_open++;
    }
  }

  if ( !num_open )
  {
    if ( !num_close )
      return (EXTM_FAULT); // Nothing to do?
    else if ( set_cbits_ovi_opclose(OVI_RELAY_CLOSE, close_list, num_close) )
      return (EXTM_PASS);
  }
  else if ( set_cbits_ovi_opclose(OVI_RELAY_OPEN, open_list, num_open) )
  {
    if ( !num_close )
      return (EXTM_PASS);
    else if ( set_cbits_ovi_opclose(OVI_RELAY_CLOSE, close_list, num_close) )
      return (EXTM_PASS);
  }

  return (EXTM_FAULT);
}

int reset_ovi (void)
{
    UINT /*flag,*/ instrument;
    UINT x, slot;
    int boards_reset[VI_MAX_CHANS];
    UINT MaxChannels;

    /*flag     =*/ getLWdFrmAP();
    instrument = getLWdFrmAP();

    MaxChannels = ( instrument == INSTRUMENT_OVI ) ? MaxOviChannels : MaxHviChannels;

    memset (boards_reset, 0, sizeof(int)*MaxChannels);

    for (x=0; x<MaxChannels; x++)
    {
      if ( instrument == INSTRUMENT_OVI )
      {
	if( ovi.IsOvi(ovi_map[x].slot) )
	{
	  slot = ovi_map[x].slot;
	
	  if ( boards_reset[slot] == 0 )
	  {
	    boards_reset[slot] = 1;
	    ovi.BoardInit (slot);
	  }
	}
      }
      else
      {
	if( ovi.IsVi16(hvi_map[x].slot) )
	{
	  slot = hvi_map[x].slot;
	
	  if ( boards_reset[slot] == 0 )
	  {
	    boards_reset[slot] = 1;
	    ovi.BoardInit (slot);
	  }
	}
      }
    }

    ovi.GateOff();      /* Gate off all channels*/
    init_abus_array();

    return(EXTM_PASS);
}

int clear_alarms (void)
{
    UINT flag, instrument;
    UINT x, slot;
    int boards[VI_MAX_CHANS];
    UINT MaxChannels;

    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();

    MaxChannels = ( instrument == INSTRUMENT_OVI ) ? MaxOviChannels : MaxHviChannels;
    memset (boards, 0, sizeof(int)*MaxChannels);

    if ( flag & OVI_ALARM_NOCHAN )
    {
      if ( flag & OVI_ALARM_CLAMP )
	ovi.ClearClampAlarms ();

      if ( flag & OVI_ALARM_TEMP )
	ovi.ClearTemperatureAlarms ();
    }
    else
    {
      if (!TestList(instrument))
	return (EXTM_FAULT);
      
      for ( x = 0; x < num_chans; x++ )
      {
	slot = SLOT(x);

	if (boards[slot])
	{
	  StiTraceForEnvision ("More then one channel specified for the slot.", STITRACE_WRAPPER_OVI, STITRACE_STATUS_DEBUG);
	  continue;
	}
	else
	  boards[slot] = 1;

	if ( flag & OVI_ALARM_CLAMP )
	  ovi.ClearClampAlarms (slot);

	if ( flag & OVI_ALARM_TEMP )
	  ovi.ClearTemperatureAlarms (slot);
      }
    }

    return(EXTM_PASS);
}

int read_alarms (void)
{
    UINT flag, instrument;
    UINT x, slot, pin;
    int boards_reset[VI_MAX_CHANS];
    VI_ALARM_STATE calarms;
    BOOL talarms;
    USHORT * alarms;

    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();

    if (!TestList(instrument))
      return (EXTM_FAULT);
      
    alarms = (USHORT *) malloc (sizeof(USHORT) * num_chans);
    memset (alarms, 0, sizeof(USHORT) * num_chans);

    for ( x = 0; x < num_chans; x++ )
    {
      if ( flag & OVI_ALARM_CLAMP )
	calarms = ovi.ClampAlarms (SLOT(x), CHAN(x));

      if ( flag & OVI_ALARM_TEMP )
	talarms = ovi.TemperatureAlarms (SLOT(x), CHAN(x));

      switch ( flag & OVI_ALARM_ALL )
      {
      case OVI_ALARM_CLAMP_POS:
	alarms[x] = (calarms == VI_ALARM_POSITIVE ) ? TRUE : FALSE;
	break;

      case OVI_ALARM_CLAMP_NEG:
	alarms[x] = (calarms == VI_ALARM_NEGATIVE ) ? TRUE : FALSE;
	break;

      case OVI_ALARM_CLAMP:
	alarms[x] = (calarms != VI_ALARM_NONE ) ? TRUE : FALSE;
	break;

      case OVI_ALARM_TEMP:
	alarms[x] = talarms;
	break;

      case OVI_ALARM_ALL:
	alarms[x] = (calarms != VI_ALARM_NONE || talarms) ? TRUE : FALSE;
	break;
      }
    }

    add_pin_data (alarms, sizeof(USHORT));

    return(EXTM_PASS);
}

int ovi_read_all_alarms (void)
{
    UINT flag/*, instrument*/;
    UINT x, slot, pin;
    int boards_reset[VI_MAX_CHANS];
    BOOL calarms;
    BOOL talarms;
    USHORT alarms;

    flag       = getLWdFrmAP();
    /*instrument =*/ getLWdFrmAP();

    if ( flag & OVI_ALARM_CLAMP )
      calarms = ovi.ClampAlarms ();

    if ( flag & OVI_ALARM_TEMP )
      talarms = ovi.TemperatureAlarms ();

    switch ( flag & OVI_ALARM_ALL )
    {
    case OVI_ALARM_CLAMP:
      alarms = calarms;
      break;

    case OVI_ALARM_TEMP:
      alarms = talarms;
      break;

    case OVI_ALARM_ALL:
      alarms = (calarms || talarms) ? TRUE : FALSE;
      break;
    }

    add_pin_data (&alarms, sizeof(USHORT), false);

    return(EXTM_PASS);
}

int check_calibration (void)
{
    UINT /*flag,*/ instrument, x ,slot;
	USHORT status;
	CCV_STATE ccv;

    /*flag     =*/ getLWdFrmAP();
    instrument = getLWdFrmAP();

    if (!TestList(instrument))
      return (EXTM_FAULT);

	status = TRUE;

   for (x=0; x<num_chans; x++)
    {
        slot = SLOT(x);
		ccv = ovi.GetCalibrationState (slot);
		if (ccv!=CCV_PASSED)
			status=FALSE;
	}
   add_data_buffer (&status, sizeof (USHORT), false);
   return(EXTM_PASS);
}

int ovi_connect_cal_bus (void)         //OVI_CONNECT_CAL
{
    BOOL code = FALSE ;
    UINT x, slot, pin, flag, instrument;
    int boards[OEM_TOTAL_SLOTS];
    
    flag       = getLWdFrmAP();
    instrument = getLWdFrmAP();

    if (!TestList(instrument))
      return (EXTM_FAULT);
    memset (boards, 0, sizeof(boards));
    
    for (x=0; x<num_chans; x++)
    {
      slot = SLOT(x);
      pin  = CHAN(x);
      
      if (flag & OVI_CONN_CAL_HI)
	  code |= (ovi.SetRelays(slot,pin,OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION) != STISTATUS_OK);

      if (code)
	return(EXTM_FAULT);

      if ((flag & OVI_CONN_CAL_LO) && !boards[slot]) {
	  code |= ovi.ConnectLocalGroundSense(slot, OVI_RELAY_CLOSE);
	  boards[slot] = 1;
      }

      if (code)
	return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int ovi_disconnect_cal_bus (void)          //OVI_DISCONNECT_CAL
{
    BOOL code = FALSE ;
    UINT x, slot, pin, /*flag,*/ instrument;
    int boards[OEM_TOTAL_SLOTS];
    
    /*flag     =*/ getLWdFrmAP();
    instrument = getLWdFrmAP();
    if (!TestList(instrument))
      return (EXTM_FAULT);
    memset (boards, 0, sizeof(boards));
    
    for (x=0; x<num_chans; x++)
    {
      slot = SLOT(x);
      pin  = CHAN(x);

      code |= (ovi.SetRelays(slot,pin,OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION) != STISTATUS_OK);

      if (code)
	return(EXTM_FAULT);

      if (!boards[slot]) {
	  code |= ovi.ConnectLocalGroundSense(slot, OVI_RELAY_OPEN);
	  boards[slot] = 1;
      }

      if (code)
	return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int ovi_read_range (void) // OVI_OP_READRANGE
{
    UINT x, slot, pin;
    
    getLWdFrmAP();  // Flag
    UINT instrument = getLWdFrmAP();

    if (!TestList(instrument))
      return (EXTM_FAULT);

    float * ranges = (float *) malloc ( sizeof (float) * num_chans );
    
    for (x=0; x<num_chans; x++)
    {
      slot = SLOT(x);
      pin  = CHAN(x);

      ranges[x] = (float) ovi.RangeMaximum ( ovi.GetRange ( slot, pin ) );
    }

    add_pin_data ( ranges, sizeof (float) );

    return(EXTM_PASS);
}

// SPR114552_DROTH
int ovi_read_fifo_capture_count (void) // OVI_OP_READ_FIFO_CAPTURE_COUNT
{
    UINT x, slot, chan;
                                                                                  
    getLWdFrmAP();  // Flag
    UINT instrument = getLWdFrmAP();
                                                                                  
    if (!TestList(instrument))
      return (EXTM_FAULT);
                                                                                  
    WORD * capture_count = (WORD *) malloc( sizeof(WORD) * num_chans );
                                                                                  
    for (x=0; x<num_chans; x++) // num_chans is really #pins, x is index into array of pin#s
    {
      slot = SLOT(x);
      chan  = CHAN(x);
                
      capture_count[x] = (WORD) ovi.GetFIFOCount( slot, chan ); 
    }
                                                                                  
    add_pin_data( capture_count, sizeof (WORD) /* * num_chans */);
                                                                                  
    return(EXTM_PASS);
}

