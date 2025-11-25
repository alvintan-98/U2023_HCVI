 /******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 */

static const char sccsidname   [] = "%Z% \n%Z%PPVI Wrapper - %M%\n";
static const char sccsidversion[] = "%Z%\tVersion: %I%\n";
static const char sccsiddate   [] = "%Z%\tLast Modified: %G%\n%Z% ";

#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <math.h>

#include "extm_opcodes.h"
#include "extm_tm_types.h"

#include "sti.h"
#include "MSVSDefs.h"
#include "./extm_wrappers.h"
#include "extm_common.h"

#include "ppvi_ops.h"
#include "extm_ppvi_wrapper.h"

#include "Ppvi/Ppvi.h"
#include "Ppvi/PpviIDriver.h"
#include "InitTester.h"
 
#include "TraceMessage.h"

unsigned short ExtmID = TM_EXTM_06;
PINMAP_STRUCT    extm_pinmap;

CHANNEL_MAP * ppvi_map = NULL;

unsigned short MaxPpviChannels;

unsigned short StartOpcode = PPVI_FIRST_OPCODE;
unsigned short EndOpcode   = PPVI_LAST_OPCODE;

void extm_activate_head(unsigned short head)
{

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
    if (extm_pinmap.data)
        {
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: ppvi. freeing pinmap buf: %0*p\n", 2 + int(sizeof(WORD*)<<1), extm_pinmap.data);
        free((void *)extm_pinmap.data);
	extm_pinmap.data=NULL;
        }

}

bool extm_init_wrapper ( void )
{
  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_PPVI, TM_EXTM_06 ) )
    return false;

  if ( ( MaxPpviChannels = LoadBoardList ( "ppvi", &ppvi_map ) ) == 0 )
    return false;
  
  if ( MaxPpviChannels > PPVI_MAX_CHANS )
  {
    StiTraceForEnvision ( "Syntax channel limitation encountered for PPVI.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    printf ( "Syntax channel limitation encountered for PPVI.\n" );
    return false;
  }

  extm_reset_wrapper();
  return true;
}

bool extm_reset_wrapper ( void )
{
  Ppvi* ppviPtr = (Ppvi *)GetIDriverPointer(TH_SLOT_PPVI);
  if (!ppviPtr)
    return false;
  ppviPtr->StoreChannelMap(ppvi_map, MaxPpviChannels, TH_SLOT_PPVI); 

  ValidateDriver ( ExtmID );
  return true;
}

bool VerifyChannelMap (BOOL SecondMap = FALSE)
{
  Ppvi ppvi;

  USHORT nchans = (SecondMap) ? num_chans2 : num_chans;
  USHORT *clist = (SecondMap) ? chan_list2 : chan_list;

  if ( nchans==0 || nchans > MaxPpviChannels )
  {
    StiTraceForEnvision ("Invalid number of channels specified", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    return false;
  }
  
  for ( int i = 0; i < nchans; i++ )
  {
    if ( clist[i] > MaxPpviChannels ) 
    {
      StiTraceForEnvision ( "Invalid PPVI channel found", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
      return false;
    }
    else if ( ! ppvi.IsPpvi ( ppvi_map[clist[i]-1].slot ) )
    {
      StiTraceForEnvision ( "Non-existent PPVI channel found.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
      return false;
    }
  }

  return true;
}

EXTM_FPTR extm_func[] = 
{ 
  ppvi_init,                 // PPVI_OP_INIT
  ppvi_gate,                 // PPVI_OP_GATE
  ppvi_connect,              // PPVI_OP_CONNECT
  ppvi_disconnect,           // PPVI_OP_DISCONNECT
  ppvi_connectms,            // PPVI_OP_CONNECTMS
  ppvi_disconnectms,         // PPVI_OP_DISCONNECTMS
  ppvi_modconnect_incomplete,// PPVI_OP_MODCONNECT_INCOMPLETE
  ppvi_modconnect,           // PPVI_OP_MODCONNECT
  ppvi_conn_ground_sense,    // PPVI_OP_CONN_GROUND_SENSE,
  ppvi_connect_cal_bus,      // PPVI_OP_CONNECT_CAL,
  ppvi_disconnect_cal_bus,   // PPVI_OP_DISCONNECT_CAL,
  ppvi_setclamps,            // PPVI_OP_SETCLAMPS      -- Obsolete
  ppvi_setmeasure,           // PPVI_OP_SETMEASURE
  ppvi_setvoltage,           // PPVI_OP_SETVOLTAGE
  ppvi_setcurrent,           // PPVI_OP_SETCURRENT

  ppvi_measure,              // PPVI_OP_MEAS
  ppvi_measure_average,      // PPVI_OP_MEASAVE
  ppvi_measure_setup,        // PPVI_OP_MEASSETUP
  ppvi_read_measure,         // PPVI_OP_READMEAS
  ppvi_read_measure_average, // PPVI_OP_READMEASAVE

  ppvi_readalarms,           // PPVI_OP_READALARMS
  ppvi_clearalarm,           // PPVI_OP_CLEARALARM
  ppvi_ammeter,              // PPVI_OP_AMMETER

  ppvi_measure_fifo,         // PPVI_OP_MEASFIFO
  ppvi_wait_pulse,           // PPVI_OP_WAITPULSE

  ppvi_set_bandwidth,        // PPVI_OP_SETBANDWIDTH
  ppvi_set_iclamps,          // PPVI_OP_ICLAMPS
  ppvi_set_vclamps,          // PPVI_OP_VCLAMPS

  ppvi_set_rails,            // PPVI_OP_SETRAIL
  ppvi_check_calibration,    // PPVI_CHECK_CAL
  ppvi_set_pulse,            // PPVI_OP_SETPULSE
  ppvi_read_fifo_capture_count // PPVI_OP_READ_FIFO_CAPTURE_COUNT SPR114552_DROTH
};

/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   PPVI drivers
 ***    
 **************************************************************************
 **************************************************************************
 */

#define CHECK_STATUS(a) {                               \
                           if ( (a) != STISTATUS_OK )   \
                              return (EXTM_FAULT);      \
                        }

#define CHECK_STATUS_CHAN(c,a)  {                                                                                                       \
                                  if ( (a) != STISTATUS_OK )                                                                            \
                                  {                                                                                                     \
				    char tbuff[256];                                                                                    \
                                    sprintf (tbuff, "WARNING: Fault occured on channel %d. All previous channels are processed!", (c)); \
				    StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);                          \
                                    return (EXTM_FAULT);                                                                                \
				  }                                                                                                     \
                                }


int ppvi_init ()
{
  UINT flag;
  Ppvi ppvi;
  int i;

  bool * localMap;
  bool t = false;

  flag = getLWdFrmAP();

  if ( flag )
  {
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

    localMap = (bool *) malloc ( sizeof (bool) * MaxPpviChannels / 2 );
    memset ( localMap, 0, sizeof (bool) * MaxPpviChannels / 2 );

    for ( i = 0; i < num_chans; i++ )
    {
      if ( !(localMap[(chan_list[i]-1)/2]) )
      {
	{
	  localMap[(chan_list[i]-1)/2] = true;
	  CHECK_STATUS_CHAN( chan_list[i],ppvi.BoardInit ( ppvi_map[chan_list[i]-1].slot ) )
	}
      }
    }

    free ( localMap );
  }
  else
  {
    for ( i = 0; i < MaxPpviChannels; i+=2 )
    {
      if ( ppvi.IsPpvi ( ppvi_map[i].slot ) )
      {
	CHECK_STATUS( ppvi.BoardInit ( ppvi_map[i].slot ) )
	t = true;
      }
    }

    if ( ! t )
    {
      StiTraceForEnvision ("No PPVI boards found.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }
  }

  return (EXTM_PASS);
}

int ppvi_gate ()
{
  UINT flag;
  Ppvi ppvi;
  PPVI_GATEOFF_MODE mode;


  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  if ( flag == PPVI_GATE_OFF )
    mode = (PPVI_GATEOFF_MODE) getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( flag == PPVI_GATE_ON )
      CHECK_STATUS_CHAN ( chan_list[i], ppvi.GateOn ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin ) )
    else
      CHECK_STATUS_CHAN ( chan_list[i], ppvi.GateOff ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, mode ) )
  }

  return (EXTM_PASS);
}

int ppvi_connect ()
{
  UINT flag;
  PPVI_CONNECTION_MODE mode;
  Ppvi ppvi;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();
  mode = (PPVI_CONNECTION_MODE) getLWdFrmAP();

  UINT * slots = new UINT [num_chans];
  UINT * pins  = new UINT [num_chans];

  for ( int i = 0; i < num_chans; i++ )
  {
    slots[i] = ppvi_map[chan_list[i]-1].slot;
    pins[i]  = ppvi_map[chan_list[i]-1].pin;

    if ( flag )
      CHECK_STATUS_CHAN ( chan_list[i], ppvi.ConnectMeasureSense ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin ) )
  }

  CHECK_STATUS ( ppvi.Connect ( slots, pins, num_chans, mode ) )

  delete [] slots;
  delete [] pins;

  return (EXTM_PASS);
}

int ppvi_disconnect ()
{
  UINT flag;
  Ppvi ppvi;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  UINT * slots = new UINT [num_chans];
  UINT * pins  = new UINT [num_chans];

  for ( int i = 0; i < num_chans; i++ )
  {
    slots[i] = ppvi_map[chan_list[i]-1].slot;
    pins[i]  = ppvi_map[chan_list[i]-1].pin;

    CHECK_STATUS_CHAN ( chan_list[i], ppvi.DisconnectMeasureSense ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin ) )
  }

  CHECK_STATUS ( ppvi.Disconnect ( slots, pins, num_chans ) )

  delete [] slots;
  delete [] pins;

  return (EXTM_PASS);
}

int ppvi_connectms ()
{
  UINT flag;
  Ppvi ppvi;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.ConnectMeasureSense ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin ) )
  }

  return (EXTM_PASS);
}

int ppvi_disconnectms ()
{
  UINT flag;
  Ppvi ppvi;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.DisconnectMeasureSense ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin ) )
  }

  return (EXTM_PASS);
}

int ppvi_modconnect_incomplete ()
{
  Ppvi ppvi;
  UINT flag;
  PPVI_MODULATION_SOURCE_INCOMPLETE source;
  PPVI_MODULATION mode;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();
  source = (PPVI_MODULATION_SOURCE_INCOMPLETE) getLWdFrmAP();
  mode = (PPVI_MODULATION) getLWdFrmAP();

  for ( int i=0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.ConnectModulationIncomplete ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, source, mode ) )
  }

  return (EXTM_PASS);
}

int ppvi_modconnect ()
{
  Ppvi ppvi;
  UINT flag;
  PPVI_MODULATION_SOURCE source;
  PPVI_MODULATION mode;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();
  source = (PPVI_MODULATION_SOURCE) getLWdFrmAP();
  mode = (PPVI_MODULATION) getLWdFrmAP();

  for ( int i=0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.ConnectModulation ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, source, mode ) )
  }

  return (EXTM_PASS);
}

int ppvi_conn_ground_sense(void)
{
    Ppvi ppvi;
    bool code =false ;
    UINT x, flag;
    PPVI_RELAY_COMMAND command = PPVI_RELAY_OPEN;
    
    if ( !VerifyChannelMap() )
        return (EXTM_FAULT);

    flag = getLWdFrmAP();

	if (flag & PPVI_CONN_GS_LOCAL)
        command = PPVI_RELAY_CLOSE;

    for (x=0; x<num_chans; x++)
    {
        code = (ppvi.ConnectLocalGroundSense(ppvi_map[chan_list[x]-1].slot, command) != STISTATUS_OK);
        if(code)
	        return(EXTM_FAULT);
    }
    return (EXTM_PASS);
}

int ppvi_connect_cal_bus (void)         //OVI_CONNECT_CAL
{
    Ppvi ppvi;
    BOOL code = FALSE ;
    UINT x, slot, pin, flag;
    int boards[OEM_TOTAL_SLOTS];
    
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

    flag       = getLWdFrmAP();
    memset (boards, 0, sizeof(boards));
    
    for (x=0; x<num_chans; x++)
    {
        slot = ppvi_map[chan_list[x]-1].slot;
        pin  = ppvi_map[chan_list[x]-1].pin;
      
        if (flag & PPVI_CONN_CAL_HI)
            code |= (ppvi.SetRelays(slot,pin,PPVI_RELAY_CLOSE, PPVI_RELAY_CALIBRATION) != STISTATUS_OK);

        if (code)
            return(EXTM_FAULT);

        if ((flag & PPVI_CONN_CAL_LO) && !boards[slot]) 
        {
            code |= ppvi.ConnectLocalGroundSense(slot, PPVI_RELAY_CLOSE);
            boards[slot] = 1;
        }

        if (code)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int ppvi_disconnect_cal_bus (void)          //OVI_DISCONNECT_CAL
{
    Ppvi ppvi;
    BOOL code = FALSE ;
    UINT x, slot, pin, flag;
    int boards[OEM_TOTAL_SLOTS];
    
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

    flag       = getLWdFrmAP();
    memset (boards, 0, sizeof(boards));
    
    for (x=0; x<num_chans; x++)
    {
        slot = ppvi_map[chan_list[x]-1].slot;
        pin  = ppvi_map[chan_list[x]-1].pin;

        code |= (ppvi.SetRelays(slot,pin, PPVI_RELAY_OPEN, PPVI_RELAY_CALIBRATION) != STISTATUS_OK);

        if (code)
            return(EXTM_FAULT);

        if (!boards[slot])
        {
            code |= ppvi.ConnectLocalGroundSense(slot, PPVI_RELAY_OPEN);
            boards[slot] = 1;
        }

        if (code)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int ppvi_setclamps ()
{
  StiTraceForEnvision ( "Obsolete opcode PPVI_OP_SETCLAMPS encountered.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
  return (EXTM_FAULT);
}

int ppvi_setmeasure ()
{
  UINT flag;
  Ppvi ppvi;
  PPVI_RANGES range = PPVI_RANGE_AUTO;
  PPVI_CHANNEL_MODE mode;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();
  mode = (PPVI_CHANNEL_MODE) getLWdFrmAP();

  float frange = getFltFrmAP();
  range = ppvi.GetMeasureVoltageRange(frange);
  
  if ( range == PPVI_RANGE_AUTO )
  {
    StiTraceForEnvision ("Illigal range specified.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.SetMeasure ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, mode, range ) )
  }

  return (EXTM_PASS);  
}

int ppvi_setvoltage ()
{
  UINT flag;
  Ppvi ppvi;
  float value;
  BOOL ammeter = FALSE;

  PPVI_RANGES range = PPVI_RANGE_AUTO;
  float bandwidth = PPVI_BAND_DEFAULT;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag  = getLWdFrmAP();
  value = getFltFrmAP();
  
  if ( flag & PPVI_SET_VRANGE )
  {
    range = (PPVI_RANGES) getLWdFrmAP();
  }
    
  if ( flag & PPVI_SET_BANDARRAY )
  {
    bandwidth = ( getWdFrmAP() * 1000.0) ;
  }
  
  if ( flag & PPVI_SET_AMMETER )
    ammeter = TRUE;

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.SetVoltage(ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, \
						      value, range, bandwidth, ammeter) )
  }

  return (EXTM_PASS);
}

int ppvi_setcurrent ()
{
  UINT flag;
  Ppvi ppvi;
  float value;
  BOOL ammeter = FALSE;

  PPVI_RANGES range = PPVI_RANGE_AUTO;
  float bandwidth = PPVI_BAND_DEFAULT;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag  = getLWdFrmAP();
  value = getFltFrmAP();
  

  if ( flag & PPVI_SET_IRANGE )
  {
    range = (PPVI_RANGES) getLWdFrmAP();
  }
     
  if ( flag & PPVI_SET_BANDARRAY )
  {
    bandwidth = ( getWdFrmAP() * 1000.0 );
  }

  if ( flag & PPVI_SET_AMMETER )
    ammeter = TRUE;

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.SetCurrent(ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, \
						      value, range, bandwidth, ammeter) )
  }

  return (EXTM_PASS);
}

int ppvi_readalarms ()
{
  Ppvi ppvi;
  ULONG alarms;
  USHORT * astatus;
  PPVI_CLAMP_ALARM_STATE calarm;
  PPVI_GATE_ALARM_STATE  galarm;
  UINT flag;
  USHORT chan, slot;

  flag = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  alarms = getLWdFrmAP();

  astatus = (USHORT *) malloc (sizeof(USHORT) * num_chans);
  memset (astatus, 0, sizeof(USHORT) * num_chans);

  for ( int i = 0; i < num_chans; i++ )
  {
    slot = ppvi_map[chan_list[i]-1].slot;
    chan = ppvi_map[chan_list[i]-1].pin;

    if ( alarms & PPVI_BOTH_ALARMS )
      galarm = ppvi.GateAlarms(slot, chan);

    if ( alarms & PPVI_CLAMP_ALARMS )
      calarm = ppvi.ClampAlarms(slot, chan);

    switch ( alarms )
    {
    case PPVI_GATE_ALARM:
      if ( galarm == PPVI_ALARM_GATE || galarm == PPVI_ALARM_GATE_BOTH )
	astatus[i] = TRUE;
      break;

    case PPVI_DUTY_ALARM:
      if ( galarm == PPVI_ALARM_DUTY || galarm == PPVI_ALARM_GATE_BOTH )
	astatus[i] = TRUE;
      break;

    case PPVI_POS_ALARM:
      if ( calarm == PPVI_ALARM_POSITIVE || calarm == PPVI_ALARM_BOTH )
	astatus[i] = TRUE;
      break;

    case PPVI_NEG_ALARM:
      if ( calarm == PPVI_ALARM_NEGATIVE || calarm == PPVI_ALARM_BOTH )
	astatus[i] = TRUE;
      break;

    case PPVI_CLAMP_ALARMS:
      if ( calarm != PPVI_ALARM_NONE )
	astatus[i] = TRUE;
      break;

    case PPVI_ALL_ALARMS:
      if ( calarm != PPVI_ALARM_NONE || galarm != PPVI_ALARM_OK )
	astatus[i] = TRUE;
      break;
    }
  }

  add_pin_data ( astatus, sizeof(USHORT) );

  return (EXTM_PASS);
}

int ppvi_clearalarm ()
{
  UINT flag;
  Ppvi ppvi;
  ULONG state;
  int i;

  bool * localMap;
  bool t = false;

  flag = getLWdFrmAP();
  state = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  localMap = (bool *) malloc ( sizeof (bool) * MaxPpviChannels / 2 );
  memset ( localMap, 0, sizeof (bool) * MaxPpviChannels / 2 );

  for ( i = 0; i < num_chans; i++ )
  {
    if ( !(localMap[(chan_list[i]-1)/2]) )
    {
      localMap[(chan_list[i]-1)/2] = true;

      if ( state & PPVI_CLAMP_ALARMS )
	CHECK_STATUS_CHAN ( chan_list[i], ppvi.ClearClampAlarms ( ppvi_map[chan_list[i]-1].slot ) )

      if ( state & PPVI_GATE_ALARM )
	CHECK_STATUS_CHAN ( chan_list[i], ppvi.ClearGateAlarms ( ppvi_map[chan_list[i]-1].slot ) )
    }
  }

  free ( localMap );

  return (EXTM_PASS);
}

int ppvi_ammeter ( void )
{
  UINT flag;
  //  Ppvi ppvi;

  StiTraceForEnvision ("Ammeter syntax is no longer supported. See set ... fv/fi syntax.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
  return (EXTM_FAULT);
  
  //  if ( !VerifyChannelMap() )
  //    return (EXTM_FAULT);

  //  flag = getLWdFrmAP();

  //  for ( int i = 0; i < num_chans; i++ )
  //  {
  //    if ( flag == PPVI_AMMETER_ON )
  //      CHECK_STATUS_CHAN ( chan_list[i], ppvi.SetAmpMeterCompensation ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin ) )
  //    else
  //     CHECK_STATUS_CHAN ( chan_list[i], ppvi.ClearAmpMeterCompensation ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin ) )
  //  }

  //  return (EXTM_PASS);
}

int ppvi_measure ( void )
{
  UINT flag;
  Ppvi ppvi;
  USHORT samples;
  double period;
  double * value;
  float * result;

  flag    = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  if ( flag & PPVI_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(TRUE) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Hi/Lo channel lists must be of the same size.", 
			    STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    for (int c=0; c < num_chans; c++)
      if (ppvi_map[chan_list[c]-1].slot != ppvi_map[chan_list2[c]-1].slot)
      {
	StiTraceForEnvision ( "Both pins in the pair must belong to the same board.",
			      STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
  }

  samples = getWdFrmAP();
  period  = getDblFrmAP();

  if ( samples == 0x4321 )
  {
    samples = 1;
  }
  else if ( samples == 0 || samples > PPVI_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & PPVI_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  result = (float  *) malloc ( sizeof (float)  * num_chans * samples );
  memset ( result, 0, sizeof (float)  * num_chans * samples );

  value  = (double *) malloc ( sizeof (double) * samples );

  for ( int i = 0; i < num_chans; i++ )
  {
    memset ( value, 0, sizeof (double) * samples );

    if ( flag & PPVI_MEASURE_DIFF )
    {
      if (ppvi.MeasureSetup ( ppvi_map[chan_list[i]-1].slot, 
			      ppvi_map[chan_list[i]-1].pin, ppvi_map[chan_list2[i]-1].pin,
			      PPVI_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, 
			      resetFifo ) != STISTATUS_OK )
      {
	char tbuff[256];
	sprintf (tbuff, 
		 "WARNING: Fault occured on channel pair %d, %d. All previous channel pairs are processed!",
		 chan_list[i], chan_list2[i]);
	StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
    }
    else
      CHECK_STATUS_CHAN ( chan_list[i], ppvi.MeasureSetup ( ppvi_map[chan_list[i]-1].slot,        \
							    ppvi_map[chan_list[i]-1].pin,         \
							    PPVI_INTERNAL, samples, period,       \
							    SYNCBUS_LINE_DISABLED, resetFifo ) )
      
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.ReadMeasured ( ppvi_map[chan_list[i]-1].slot, value ) )

    for ( int j = 0; j < samples; j++ )
    {
      result[i*samples+j] = value[j];
    }
  }

  add_pin_data ( result, sizeof (float) * samples );
  free ( value );

  return (EXTM_PASS);
}

int ppvi_measure_average ( void )
{
  UINT flag;
  Ppvi ppvi;
  USHORT samples;
  double period;
  double value;
  float * result;

  flag    = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  if ( flag & PPVI_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(TRUE) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Hi/Lo channel lists must be of the same size.", 
			    STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    for (int c=0; c < num_chans; c++)
      if (ppvi_map[chan_list[c]-1].slot != ppvi_map[chan_list2[c]-1].slot)
      {
	StiTraceForEnvision ( "Both pins in the pair must belong to the same board.",
			      STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
  }

  samples = getWdFrmAP();
  period  = getDblFrmAP();

  if ( samples == 0 || samples > PPVI_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & PPVI_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  result = (float  *) malloc ( sizeof (float)  * num_chans );
  memset ( result, 0, sizeof (float)  * num_chans );

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( flag & PPVI_MEASURE_DIFF )
    {
      if (ppvi.MeasureSetup ( ppvi_map[chan_list[i]-1].slot, 
			      ppvi_map[chan_list[i]-1].pin, ppvi_map[chan_list2[i]-1].pin,
			      PPVI_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, 
			      resetFifo ) != STISTATUS_OK )
      {
	char tbuff[256];
	sprintf (tbuff, 
		 "WARNING: Fault occured on channel pair %d, %d. All previous channel pairs are processed!",
		 chan_list[i], chan_list2[i]);
	StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
    }
    else
      CHECK_STATUS_CHAN ( chan_list[i], ppvi.MeasureSetup ( ppvi_map[chan_list[i]-1].slot,      \
							    ppvi_map[chan_list[i]-1].pin,       \
							    PPVI_INTERNAL, samples, period,     \
							    SYNCBUS_LINE_DISABLED, resetFifo ) )

    value = ppvi.ReadMeasuredAverage ( ppvi_map[chan_list[i]-1].slot );

    result[i] = value;
  }

  add_pin_data ( result, sizeof (float) );

  return (EXTM_PASS);
}

int ppvi_measure_setup ( void )
{
  UINT flag;
  Ppvi ppvi;
  USHORT samples;
  double period;
  PPVI_MEASURE_MODE mode;
  SYNCBUS_LINE sync = SYNCBUS_LINE_1;
  const char* syncref = NULL;

  flag    = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  if ( flag & PPVI_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(TRUE) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Hi/Lo channel lists must be of the same size.", 
			    STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    for (int c=0; c < num_chans; c++)
      if (ppvi_map[chan_list[c]-1].slot != ppvi_map[chan_list2[c]-1].slot)
      {
	StiTraceForEnvision ( "Both pins in the pair must belong to the same board.",
			      STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
  }

  samples = getWdFrmAP();
  period  = getDblFrmAP();
  unsigned int periodValid;
  memcpy (&periodValid, &period, 4);

  if ( samples == 0x4321 )
  {
    samples = 1;
  }
  else if ( samples == 0 || samples > PPVI_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  if ( periodValid == 0x87654321 )
  {
    period = SAMPLE_PERIOD_MINIMUM;
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & PPVI_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  mode = (PPVI_MEASURE_MODE) getLWdFrmAP();
  if (flag & PPVI_MEAS_SYNCBUS_NUMBER)         // number
  {
      sync = (SYNCBUS_LINE) (getWdFrmAP() - 1);
      if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
      {
          StiTraceForEnvision("Invalid syncbus line number specified.  Valid range 1-8.", STITRACE_WRAPPER_PPVI,STITRACE_STATUS_ERROR);
          return(EXTM_FAULT);
      }
  }
  else if (flag & PPVI_MEAS_SYNCBUS_STRING)    // string ref
  {
      syncref = get_string();
      sync = SYNCBUS_LINE_1;                  // Temp setting, changed per site later. 
  }
  else
      sync = (SYNCBUS_LINE) getLWdFrmAP();    // enum

  for ( int i = 0; i < num_chans; i++ )
  {
      if (flag &PPVI_MEAS_SYNCBUS_STRING)  // string ref
      {
          sync = SYNCBUS_LINE_1;
          if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
          {
              StiTraceForEnvision("Syncbus reference string did not resolve to a syncbus line.", STITRACE_WRAPPER_PPVI,STITRACE_STATUS_ERROR);
              return(EXTM_FAULT);
          }
      }
    if ( flag & PPVI_MEASURE_DIFF )
    {
      if (ppvi.MeasureSetup ( ppvi_map[chan_list[i]-1].slot, 
			      ppvi_map[chan_list[i]-1].pin, ppvi_map[chan_list2[i]-1].pin,
			      mode, samples, period, sync, resetFifo ) != STISTATUS_OK )
      {
	char tbuff[256];
	sprintf (tbuff, 
		 "WARNING: Fault occured on channel pair %d, %d. All previous channel pairs are processed!",
		 chan_list[i], chan_list2[i]);
	StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
    }
    else
      CHECK_STATUS_CHAN ( chan_list[i], ppvi.MeasureSetup ( ppvi_map[chan_list[i]-1].slot,             \
							    ppvi_map[chan_list[i]-1].pin,              \
							    mode, samples, period, sync, resetFifo ) )
  }

  return (EXTM_PASS);
}

int ppvi_read_measure ( void )
{
  UINT flag;
  Ppvi ppvi;
  ULONG samples, totalSamples, resultSize, programedSamples = 0;
  USHORT readSamples;
  double value[PPVI_FIFO_SIZE];
  float * result;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag    = getLWdFrmAP();

  readSamples = getWdFrmAP();

  totalSamples = 0;
  resultSize = 0;

  if ( readSamples )
    programedSamples = readSamples;

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( readSamples == 0 )
    {
      samples = ppvi.GetProgramedSamples ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin );

      if ( samples == 0 )
      {
	char tbuff[256];
	sprintf (tbuff, "Channel %d was not previously programmed to measure.", chan_list[i]);
	StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
      
      if ( programedSamples == 0 )
	programedSamples = samples;
      else if ( programedSamples != samples )
      {
	StiTraceForEnvision ( "Requested channels programmed with different sample counts.", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
    }
    else
      samples = readSamples;

    resultSize += samples;
  }

  result = (float *) malloc (sizeof (float) * resultSize);
  memset ( result, 0, sizeof (float) * resultSize );

  for ( int i = 0; i < num_chans; i++ )
  {
    memset ( value, 0, sizeof (double) * PPVI_FIFO_SIZE );

    if ( readSamples == 0 )
    {
      samples = ppvi.GetProgramedSamples ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin );

      CHECK_STATUS_CHAN ( chan_list[i], ppvi.ReadMeasured ( ppvi_map[chan_list[i]-1].slot, /*ppvi_map[chan_list[i]-1].pin,*/ value ) )
    }
    else
    {
      samples = readSamples;

      CHECK_STATUS_CHAN ( chan_list[i], ppvi.ReadMeasured ( ppvi_map[chan_list[i]-1].slot/*, ppvi_map[chan_list[i]-1].pin*/, value, samples ) )
    }
    
    for ( int j = 0; j < samples; j++ )
    {
      result[totalSamples+j] = value[j];
    }

    totalSamples += samples;
  }

  if ( totalSamples != resultSize )
    StiTraceForEnvision ( "Something is really screwed here...", STITRACE_WRAPPER_PPVI, STITRACE_STATUS_ERROR);

  add_pin_data ( result, sizeof (float) * programedSamples );

  return (EXTM_PASS);
}

int ppvi_read_measure_average ( void )
{
  UINT flag;
  Ppvi ppvi;
  double value;
  USHORT samples;
  float * result;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag    = getLWdFrmAP();

  samples = getWdFrmAP();

  result = (float  *) malloc ( sizeof (float)  * num_chans );
  memset ( result, 0, sizeof (float)  * num_chans );

  for ( int i = 0; i < num_chans; i++ )
  {
    value = ppvi.ReadMeasuredAverage ( ppvi_map[chan_list[i]-1].slot, /*ppvi_map[chan_list[i]-1].pin,*/ samples );

    result[i] = value;
  }

  add_pin_data ( result, sizeof (float) );

  return (EXTM_PASS);
}


int ppvi_measure_fifo ( void )
{
  Ppvi ppvi;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  getLWdFrmAP();            // Flag
  getWdFrmAP();             // Ignore samples and period.
  getDblFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.MeasureIntoFifo ( ppvi_map[chan_list[i]-1].slot ) )
  }

  return (EXTM_PASS);
}

int ppvi_wait_pulse ( void )
{
  Ppvi ppvi;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  getLWdFrmAP();        // Flag

  for ( int i=0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.WaitForPulseReady ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin) )
  }

  return (EXTM_PASS);
}

int ppvi_set_iclamps ()
{
  UINT flag;
  PPVI_RANGES range = PPVI_RANGE_AUTO;
  Ppvi ppvi;

  float imax, imin;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  if ( flag & PPVI_SET_IRANGE )
    range = (PPVI_RANGES) getLWdFrmAP();

  imax = getFltFrmAP();
  imin = getFltFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.SetIClamps ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, imax,imin,range ) )
  }

  return (EXTM_PASS);
}

int ppvi_set_vclamps ()
{
  UINT flag;
  PPVI_RANGES range = PPVI_RANGE_AUTO;
  Ppvi ppvi;

  float vmax, vmin;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  if ( flag & PPVI_SET_VRANGE )
    range = (PPVI_RANGES) getLWdFrmAP();

  vmax = getFltFrmAP();
  vmin = getFltFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.SetVClamps ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, vmax,vmin,range ) )
  }

  return (EXTM_PASS);
}

int ppvi_set_bandwidth ( void )
{
  UINT flag;
  Ppvi ppvi;
  USHORT bandwidth;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();
  bandwidth = getWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.SetBandWidth ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, (bandwidth*1000.0) ) )
  }

  return (EXTM_PASS);
}

int ppvi_set_rails ( void )
{
  UINT flag;
  Ppvi ppvi;
  USHORT bandwidth;
  PPVI_POWER_RAIL posrail, negrail;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();
  posrail = (PPVI_POWER_RAIL) getWdFrmAP();
  negrail = (PPVI_POWER_RAIL) getWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], ppvi.SetPowerRails ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, posrail, negrail ) )
  }

  return (EXTM_PASS);
}

int ppvi_check_calibration ( void )
{
    UINT flag, x ,slot;
	USHORT status;
	CCV_STATE ccv;
	Ppvi ppvi;

    if (!VerifyChannelMap())
      return (EXTM_FAULT);

	flag       = getLWdFrmAP();

	status = TRUE;

   for (x=0; x<num_chans; x++)
    {
        slot = ppvi_map[chan_list[x]-1].slot;
		ccv = ppvi.GetCalibrationState (slot);
		if (ccv!=CCV_PASSED)
			status=FALSE;
	}
   add_data_buffer (&status, sizeof (USHORT), false);
   return(EXTM_PASS);
}

int ppvi_set_pulse ( void )
{
  Ppvi ppvi;
  UINT flag;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  double onTime = 0.0;
  flag = getLWdFrmAP();        // Flag

  if (flag & PPVI_PULSE_SYNC)
      onTime = getDblFrmAP();
  PPVI_GATE_SOURCE source = (PPVI_GATE_SOURCE) getLWdFrmAP();

  SYNCBUS_LINE sync = SYNCBUS_LINE_1;
  const char* syncref = NULL;

  if (flag & PPVI_MEAS_SYNCBUS_NUMBER)         // number
  {
      sync = (SYNCBUS_LINE) (getWdFrmAP() - 1);
      if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
      {
          StiTraceForEnvision("Invalid syncbus line number specified.  Valid range 1-8.", STITRACE_WRAPPER_PPVI,STITRACE_STATUS_ERROR);
          return(EXTM_FAULT);
      }
  }
  else if (flag & PPVI_MEAS_SYNCBUS_STRING)    // string ref
  {
      syncref = get_string();
      sync = SYNCBUS_LINE_1;                  // Temp setting, changed per site later. 
  }
  else
  {
      sync = (SYNCBUS_LINE) getLWdFrmAP();    // enum
  }
  PPVI_GATE_TRIG_MODE trigger = (PPVI_GATE_TRIG_MODE) getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
      if (flag & PPVI_MEAS_SYNCBUS_STRING)  // string ref
      {
          sync = SYNCBUS_LINE_1;
          if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
          {
              StiTraceForEnvision("Syncbus reference string did not resolve to a syncbus line.", STITRACE_WRAPPER_PPVI,STITRACE_STATUS_ERROR);
              return(EXTM_FAULT);
          }
	  }
	  CHECK_STATUS_CHAN ( chan_list[i], ppvi.PulseSetup ( ppvi_map[chan_list[i]-1].slot, ppvi_map[chan_list[i]-1].pin, onTime, source, trigger, sync ) )
  }

  return (EXTM_PASS);
}

// SPR114552_DROTH
int ppvi_read_fifo_capture_count (void) // PPVI_OP_READ_FIFO_CAPTURE_COUNT
{
    Ppvi ppvi;
    UINT x, slot, chan;
                      
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);
                                                                                  
    getLWdFrmAP();  // Flag
                                                                                  
    int * capture_count = (int *) malloc( sizeof(int) * num_chans );
                                                                                  
    for (x=0; x<num_chans; x++) 
    {
      capture_count[x] = ppvi.GetFIFOCount ( 
        ppvi_map[chan_list[x]-1].slot, 
        ppvi_map[chan_list[x]-1].pin 
      );
    }
                                                                                  
    add_pin_data( capture_count, sizeof (int) );
                                                                                  
    return(EXTM_PASS);
}

