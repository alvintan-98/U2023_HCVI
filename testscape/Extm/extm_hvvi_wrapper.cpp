 /******************************************************************************
 *             Copyright 2003, StepTech Inc., Hopkinton, MA
 */

static const char sccsidname   [] = "%Z% \n%Z%HVVI Wrapper - %M%\n";
static const char sccsidversion[] = "%Z%\tVersion: %I%\n";
static const char sccsiddate   [] = "%Z%\tLast Modified: %G%\n%Z% ";

#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <math.h>

#include "extm_tm_types.h"

#include "extm_common.h"

#include "hvvi_ops.h"

#include "Hvvi/Hvvi.h"
#include "InitTester.h"
 

unsigned short ExtmID = TM_EXTM_09;
PINMAP_STRUCT    extm_pinmap;

CHANNEL_MAP * hvvi_map = NULL;

unsigned short MaxHvviChannels;

unsigned short StartOpcode = HVVI_FIRST_OPCODE;
unsigned short EndOpcode   = HVVI_LAST_OPCODE;
static StiHvvi hvvi;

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
      tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: hvvi. freeing pinmap buf: %0*p\n", 2 + int(sizeof(WORD*)<<1), extm_pinmap.data);
      free((void *)extm_pinmap.data);
	  extm_pinmap.data=NULL;
    }
}

bool extm_init_wrapper ( void )
{
  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_HVVI, TM_EXTM_09 ) )
    return false;

  if ( ( MaxHvviChannels = LoadBoardList ( "hvvi", &hvvi_map ) ) == 0 )
    return false;
  
  if ( MaxHvviChannels > HVVI_MAX_CHANS )
  {
    StiTraceForEnvision ( "Syntax channel limitation encountered for HVVI.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    printf ( "Syntax channel limitation encountered for HVVI.\n" );
    return false;
  }

  extm_reset_wrapper ();
  return true;
}

bool extm_reset_wrapper ( void )
{
  Hvvi* hvviPtr = (Hvvi *)GetIDriverPointer(TH_SLOT_HVVI);
  if (!hvviPtr)
    return false;
  hvviPtr->StoreChannelMap(hvvi_map, MaxHvviChannels, TH_SLOT_HVVI); 

  ValidateDriver ( ExtmID );
  return true;
}


bool VerifyChannelMap ( bool secondMap = false )
{
  unsigned short   nchans = ( secondMap ) ? num_chans2 : num_chans;
  unsigned short * chlist = ( secondMap ) ? chan_list2 : chan_list;

  if ( nchans==0 || nchans > MaxHvviChannels )
  {
    StiTraceForEnvision ("Invalid number of channels specified", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    return false;
  }
  
  for ( int i = 0; i < nchans; i++ )
  {
    if ( chlist[i] > MaxHvviChannels ) 
    {
      StiTraceForEnvision ( "Invalid HVVI channel found", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
      return false;
    }
    else if ( ! hvvi.IsHvvi ( hvvi_map[chlist[i]-1].slot ) )
    {
      StiTraceForEnvision ( "Non-existent HVVI channel found.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
      return false;
    }
  }

  return true;
}


extern int hvvi_init                 ( void );
extern int hvvi_connect              ( void );
extern int hvvi_disconnect           ( void );
extern int hvvi_modconnect_incomplete( void );
extern int hvvi_modconnect           ( void );
extern int hvvi_conn_ground_sense    ( void );
extern int hvvi_connect_cal_bus      ( void );
extern int hvvi_disconnect_cal_bus   ( void );
extern int hvvi_gate                 ( void );
extern int hvvi_set_measure          ( void );
extern int hvvi_set_voltage          ( void );
extern int hvvi_set_current          ( void );
extern int hvvi_measure              ( void );
extern int hvvi_measure_average      ( void );
extern int hvvi_measure_setup        ( void );
extern int hvvi_measure_fifo         ( void );
extern int hvvi_read_measure         ( void );
extern int hvvi_read_measure_average ( void );
extern int hvvi_set_vclamps          ( void );
extern int hvvi_set_iclamps          ( void );
extern int hvvi_set_bandwidth        ( void );
extern int hvvi_read_alarms          ( void );
extern int hvvi_clear_alarms         ( void );
extern int hvvi_wait_pulse           ( void );
extern int hvvi_check_calibration    ( void );
extern int hvvi_set_pulse            ( void );
extern int hvvi_read_fifo_capture_count (void); // SPR114552_DROTH

EXTM_FPTR extm_func[] = 
{ 
  hvvi_init,                  // HVVI_OP_INIT
  hvvi_gate,                  // HVVI_OP_GATE
  hvvi_connect,               // HVVI_OP_CONNECT
  hvvi_disconnect,            // HVVI_OP_DISCONNECT
  hvvi_modconnect_incomplete, // HVVI_OP_MODCONNECT_INCOMPLETE
  hvvi_modconnect,            // HVVI_OP_MODCONNECT
  hvvi_conn_ground_sense,     // HVVI_OP_CONN_GROUND_SENSE,
  hvvi_connect_cal_bus,       // HVVI_OP_CONNECT_CAL,
  hvvi_disconnect_cal_bus,    // HVVI_OP_DISCONNECT_CAL,
  hvvi_set_measure,           // HVVI_OP_SETMEASURE
  hvvi_set_voltage,           // HVVI_OP_SETVOLTAGE
  hvvi_set_current,           // HVVI_OP_SETCURRENT
 
  hvvi_measure,               // HVVI_OP_MEAS
  hvvi_measure_average,       // HVVI_OP_MEAS_AVE
  hvvi_measure_setup,         // HVVI_OP_MEASSETUP
  hvvi_measure_fifo,          // HVVI_OP_MEASFIFO
  hvvi_read_measure,          // HVVI_OP_READMEAS
  hvvi_read_measure_average,  // HVVI_OP_READMEASAVE

  hvvi_read_alarms,           // HVVI_OP_READALARMS
  hvvi_clear_alarms,          // HVVI_OP_CLEARALARM

  hvvi_wait_pulse,            // HVVI_OP_WAITPULSE

  hvvi_set_bandwidth,         // HVVI_OP_SETBANDWIDTH
  hvvi_set_iclamps,           // HVVI_OP_ICLAMPS
  hvvi_set_vclamps,           // HVVI_OP_VCLAMPS

  hvvi_check_calibration,     // HVVI_CHECK_CAL

  hvvi_set_pulse,              // HVVI_OP_SETPULSE
  
  hvvi_read_fifo_capture_count // OVI_OP_READ_FIFO_CAPTURE_COUNT
};

/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   HVVI drivers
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
				    StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);                          \
                                    return (EXTM_FAULT);                                                                                \
				  }                                                                                                     \
                                }


int hvvi_init ()
{
  UINT flag;
  int i;

  bool * localMap;
  bool t = false;

  flag = getLWdFrmAP();

  if ( flag )
  {
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

    localMap = (bool *) malloc ( sizeof (bool) * MaxHvviChannels / 2 );
    memset ( localMap, 0, sizeof (bool) * MaxHvviChannels / 2 );

    for ( i = 0; i < num_chans; i++ )
    {
      if ( !(localMap[(chan_list[i]-1)/2]) )
      {
		{
	       localMap[(chan_list[i]-1)/2] = true;
	       CHECK_STATUS_CHAN( chan_list[i],hvvi.BoardInit ( hvvi_map[chan_list[i]-1].slot ) )
		}
      }
    }

    free ( localMap );
  }
  else
  {
    for ( i = 0; i < MaxHvviChannels; i+=2 )
    {
      if ( hvvi.IsHvvi ( hvvi_map[i].slot ) )
      {
	     CHECK_STATUS( hvvi.BoardInit ( hvvi_map[i].slot ) )
	     t = true;
      }
    }

    if ( ! t )
    {
      StiTraceForEnvision ("No HVVI boards found.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }
  }

  return (EXTM_PASS);
}

int hvvi_gate ()
{
  UINT flag;
  HVVI_GATEOFF_MODE mode;


  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  if ( flag == HVVI_GATE_OFF )
    mode = (HVVI_GATEOFF_MODE) getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( flag == HVVI_GATE_ON )
      CHECK_STATUS_CHAN ( chan_list[i], hvvi.GateOn ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin ) )
    else
      CHECK_STATUS_CHAN ( chan_list[i], hvvi.GateOff ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, mode ) )
  }

  return (EXTM_PASS);
}

int hvvi_connect ()
{
  //UINT flag;
  HVVI_CONNECTION_MODE mode;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  /*flag =*/ getLWdFrmAP();
  mode = (HVVI_CONNECTION_MODE) getLWdFrmAP();

  UINT * slots = new UINT [num_chans];
  UINT * pins  = new UINT [num_chans];

  for ( int i = 0; i < num_chans; i++ )
  {
    slots[i] = hvvi_map[chan_list[i]-1].slot;
    pins[i]  = hvvi_map[chan_list[i]-1].pin;
  }

  CHECK_STATUS ( hvvi.Connect ( slots, pins, num_chans, mode ) )

  delete [] slots;
  delete [] pins;

  return (EXTM_PASS);
}

int hvvi_disconnect ()
{
  //UINT flag;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  /*flag =*/ getLWdFrmAP();

  UINT * slots = new UINT [num_chans];
  UINT * pins  = new UINT [num_chans];

  for ( int i = 0; i < num_chans; i++ )
  {
    slots[i] = hvvi_map[chan_list[i]-1].slot;
    pins[i]  = hvvi_map[chan_list[i]-1].pin;
  }

  CHECK_STATUS ( hvvi.Disconnect ( slots, pins, num_chans ) )

  delete [] slots;
  delete [] pins;

  return (EXTM_PASS);
}

int hvvi_modconnect_incomplete ()
{
  //UINT flag;
  HVVI_MODULATION_SOURCE_INCOMPLETE source;
  HVVI_MODULATION mode;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  /*flag =*/ getLWdFrmAP();
  source = (HVVI_MODULATION_SOURCE_INCOMPLETE) getLWdFrmAP();
  mode = (HVVI_MODULATION) getLWdFrmAP();

  for ( int i=0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.ConnectModulationIncomplete ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, source, mode ) )
  }

  return (EXTM_PASS);
}

int hvvi_modconnect ()
{
  //UINT flag;
  HVVI_MODULATION_SOURCE source;
  HVVI_MODULATION mode;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  /*flag =*/ getLWdFrmAP();
  source = (HVVI_MODULATION_SOURCE) getLWdFrmAP();
  mode = (HVVI_MODULATION) getLWdFrmAP();

  for ( int i=0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.ConnectModulation ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, source, mode ) )
  }

  return (EXTM_PASS);
}

int hvvi_conn_ground_sense(void)
{
    bool code =false ;
    UINT x, slot, flag;
    HVVI_RELAY_COMMAND command = HVVI_RELAY_OPEN;
    
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

    flag       = getLWdFrmAP();

	if (flag & HVVI_CONN_GS_LOCAL)
        command = HVVI_RELAY_CLOSE;

    for (x=0; x<num_chans; x++)
    {
        code = (hvvi.ConnectLocalGroundSense(hvvi_map[chan_list[x]-1].slot, command) != STISTATUS_OK);
        if(code)
	        return(EXTM_FAULT);
    }
    return (EXTM_PASS);
}

int hvvi_connect_cal_bus (void)         //OVI_CONNECT_CAL
{
    BOOL code = FALSE ;
    UINT x, slot, pin, flag;
    int boards[OEM_TOTAL_SLOTS];
    
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

    flag       = getLWdFrmAP();
    memset (boards, 0, sizeof(boards));
    
    for (x=0; x<num_chans; x++)
    {
        slot = hvvi_map[chan_list[x]-1].slot;
        pin  = hvvi_map[chan_list[x]-1].pin;
      
        if (flag & HVVI_CONN_CAL_HI)
            code |= (hvvi.SetRelays(slot, pin, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION) != STISTATUS_OK);

        if (code)
            return(EXTM_FAULT);

        if ((flag & HVVI_CONN_CAL_LO) && !boards[slot]) 
        {
            code |= hvvi.ConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);
            boards[slot] = 1;
        }

        if (code)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int hvvi_disconnect_cal_bus (void)          //OVI_DISCONNECT_CAL
{
    BOOL code = FALSE ;
    UINT x, slot, pin/*, flag*/;
    int boards[OEM_TOTAL_SLOTS];
    
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

    /*flag       =*/ getLWdFrmAP();
    memset (boards, 0, sizeof(boards));
    
    for (x=0; x<num_chans; x++)
    {
        slot = hvvi_map[chan_list[x]-1].slot;
        pin  = hvvi_map[chan_list[x]-1].pin;

        code |= (hvvi.SetRelays(slot,pin, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION) != STISTATUS_OK);

        if (code)
            return(EXTM_FAULT);

        if (!boards[slot]) 
        {
            code |= hvvi.ConnectLocalGroundSense(slot, HVVI_RELAY_OPEN);
            boards[slot] = 1;
        }

        if (code)
    	    return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int hvvi_set_measure ()
{
  //UINT flag;
  HVVI_RANGES range = HVVI_RANGE_AUTO;
  HVVI_CHANNEL_MODE mode;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  /*flag =*/ getLWdFrmAP();
  mode = (HVVI_CHANNEL_MODE) getLWdFrmAP();

  float frange = getFltFrmAP();
  range = hvvi.GetMeasureVoltageRange(frange);
  
  if ( range == HVVI_RANGE_AUTO )
  {
    StiTraceForEnvision ("Illigal range specified.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.SetMeasure ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, mode, range ) )
  }

  return (EXTM_PASS);  
}

int hvvi_set_voltage ()
{
  UINT flag;
  float value;

  HVVI_RANGES range = HVVI_RANGE_AUTO;
  float bandwidth = HVVI_BAND_DEFAULT;
  bool ammeterCompensation = 0;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag  = getLWdFrmAP();
  value = getFltFrmAP();
  
  if ( flag & HVVI_SET_VRANGE )
  {
    range = (HVVI_RANGES) getLWdFrmAP();
  }
    
  if ( flag & HVVI_SET_AMMETER_COMPENSATION )
  {
     ammeterCompensation = 1;
  }

  if ( flag & HVVI_SET_BANDARRAY )
  {
    bandwidth = ( getWdFrmAP() * 1000.0) ;
  }

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.SetVoltage(hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, value,range,bandwidth,ammeterCompensation) )
  }

  return (EXTM_PASS);
}

int hvvi_set_current ()
{
  UINT flag;
  float value;

  HVVI_RANGES range = HVVI_RANGE_AUTO;
  float bandwidth = HVVI_BAND_DEFAULT;
  bool ammeterCompensation = 0;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag  = getLWdFrmAP();
  value = getFltFrmAP();

  if ( flag & HVVI_SET_IRANGE )
  {
    range = (HVVI_RANGES) getLWdFrmAP();
  }
     
  if ( flag & HVVI_SET_AMMETER_COMPENSATION )
  {
     ammeterCompensation = 1;
  }

  if ( flag & HVVI_SET_BANDARRAY )
  {
    bandwidth = ( getWdFrmAP() * 1000.0 );
  }

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.SetCurrent(hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, value,range,bandwidth, ammeterCompensation) )
  }

  return (EXTM_PASS);
}

int hvvi_read_alarms ()
{
  ULONG alarms;
  USHORT * astatus;
  HVVI_CLAMP_ALARM_STATE calarm;
  HVVI_GATE_ALARM_STATE  galarm;
  //UINT flag;
  USHORT chan, slot;

  /*flag =*/ getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  alarms = getLWdFrmAP();

  astatus = (USHORT *) malloc (sizeof(USHORT) * num_chans);
  memset (astatus, 0, sizeof(USHORT) * num_chans);

  for ( int i = 0; i < num_chans; i++ )
  {
    slot = hvvi_map[chan_list[i]-1].slot;
    chan = hvvi_map[chan_list[i]-1].pin;

    if ( alarms & HVVI_BOTH_ALARMS )
      galarm = hvvi.GateAlarms(slot, chan);

    if ( alarms & HVVI_CLAMP_ALARMS )
      calarm = hvvi.ClampAlarms(slot, chan);

    switch ( alarms )
    {
    case HVVI_GATE_ALARM:
      if ( galarm == HVVI_ALARM_GATE || galarm == HVVI_ALARM_GATE_BOTH )
	astatus[i] = TRUE;
      break;

    case HVVI_DUTY_ALARM:
      if ( galarm == HVVI_ALARM_DUTY || galarm == HVVI_ALARM_GATE_BOTH )
	astatus[i] = TRUE;
      break;

    case HVVI_POS_ALARM:
      if ( calarm == HVVI_ALARM_POSITIVE || calarm == HVVI_ALARM_BOTH )
	astatus[i] = TRUE;
      break;

    case HVVI_NEG_ALARM:
      if ( calarm == HVVI_ALARM_NEGATIVE || calarm == HVVI_ALARM_BOTH )
	astatus[i] = TRUE;
      break;

    case HVVI_CLAMP_ALARMS:
      if ( calarm != HVVI_ALARM_NONE )
	astatus[i] = TRUE;
      break;

    case HVVI_ALL_ALARMS:
      if ( calarm != HVVI_ALARM_NONE || galarm != HVVI_ALARM_OK )
	astatus[i] = TRUE;
      break;
    }
  }

  add_pin_data ( astatus, sizeof(USHORT) );

  return (EXTM_PASS);
}

int hvvi_clear_alarms ()
{
  UINT flag;
  ULONG state;
  int i;

  bool * localMap;
  bool t = false;

  flag = getLWdFrmAP();
  state = getLWdFrmAP();

  if ( ( flag & HVVI_NUSE_CHANNELS ) == 0 )
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

  localMap = (bool *) malloc ( sizeof (bool) * MaxHvviChannels / 8 );
  memset ( localMap, 0, sizeof (bool) * MaxHvviChannels / 8 );

  if ( flag & HVVI_NUSE_CHANNELS )
  {
     for ( i = 0; i < MaxHvviChannels; i+=8 )
     {
       if ( hvvi.IsHvvi ( hvvi_map[i].slot ) )
       {
	 if ( state & HVVI_CLAMP_ALARMS )
           CHECK_STATUS_CHAN ( i, hvvi.ClearClampAlarms ( hvvi_map[i].slot ) )

	 if ( state & HVVI_GATE_ALARM )
           CHECK_STATUS_CHAN ( i, hvvi.ClearGateAlarms ( hvvi_map[i].slot ) )
       }
     }
  }
  else
  {
     for ( i = 0; i < num_chans; i++ )
	 {
        if ( !(localMap[(chan_list[i]-1)/8]) )
		{
           localMap[(chan_list[i]-1)/8] = true;

           if ( state & HVVI_CLAMP_ALARMS )
	          CHECK_STATUS_CHAN ( chan_list[i], hvvi.ClearClampAlarms ( hvvi_map[chan_list[i]-1].slot ) )

		   if ( state & HVVI_GATE_ALARM )
	          CHECK_STATUS_CHAN ( chan_list[i], hvvi.ClearGateAlarms ( hvvi_map[chan_list[i]-1].slot ) )
		}
	 } 
  }

  free ( localMap );

  return (EXTM_PASS);
}

int hvvi_measure ( void )
{
  UINT flag;
  USHORT samples;
  double period;
  double * value;
  float * result;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag    = getLWdFrmAP();

  if ( flag & HVVI_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(true) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Both channel lists should be of equal length.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }
  }

  samples = getWdFrmAP();
  period  = getDblFrmAP();

  if ( samples == 0x4321 )
  {
    samples = 1;
  }
  else if ( samples == 0 || samples > HVVI_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & HVVI_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  result = (float  *) malloc ( sizeof (float)  * num_chans * samples );
  memset ( result, 0, sizeof (float)  * num_chans * samples );

  value  = (double *) malloc ( sizeof (double) * samples );

  for ( int i = 0; i < num_chans; i++ )
  {
    memset ( value, 0, sizeof (double) * samples );

    if ( flag & HVVI_MEASURE_DIFF )
    {
      if ( hvvi_map[chan_list[i]-1].slot != hvvi_map[chan_list2[i]-1].slot )
      {
	StiTraceForEnvision ( "Unable to perform differential measurement on different boards.", \
			      STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }

      CHECK_STATUS_CHAN ( chan_list[i], hvvi.MeasureSetup ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, \
			  hvvi_map[chan_list2[i]-1].pin, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, resetFifo ) )
    }
    else
    {
      CHECK_STATUS_CHAN ( chan_list[i], hvvi.MeasureSetup ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, \
			  HVVI_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, resetFifo ) )
    }

    CHECK_STATUS_CHAN ( chan_list[i], hvvi.ReadMeasured ( hvvi_map[chan_list[i]-1].slot, value ) )

    for ( int j = 0; j < samples; j++ )
    {
      result[i*samples+j] = value[j];
    }
  }

  add_pin_data ( result, sizeof (float) * samples );
  free ( value );

  return (EXTM_PASS);
}

int hvvi_measure_average ( void )
{
  UINT flag;
  USHORT samples;
  double period;
  double value;
  float * result;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag    = getLWdFrmAP();

  if ( flag & HVVI_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(true) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Both channel lists should be of equal length.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }
  }

  samples = getWdFrmAP();
  period  = getDblFrmAP();

  if ( samples == 0 || samples > HVVI_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & HVVI_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  result = (float  *) malloc ( sizeof (float)  * num_chans );
  memset ( result, 0, sizeof (float)  * num_chans );

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( flag & HVVI_MEASURE_DIFF )
    {
      if ( hvvi_map[chan_list[i]-1].slot != hvvi_map[chan_list2[i]-1].slot )
      {
	StiTraceForEnvision ( "Unable to perform differential measurement on different boards.", \
			      STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }

      CHECK_STATUS_CHAN ( chan_list[i], hvvi.MeasureSetup ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, \
			  hvvi_map[chan_list2[i]-1].pin, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, resetFifo ) )
    }
    else
    {
      CHECK_STATUS_CHAN ( chan_list[i], hvvi.MeasureSetup ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, \
                          HVVI_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, resetFifo ) )
    }

    value = hvvi.ReadMeasuredAverage ( hvvi_map[chan_list[i]-1].slot );

    result[i] = value;
  }

  add_pin_data ( result, sizeof (float) );

  return (EXTM_PASS);
}

int hvvi_measure_setup ( void )
{
  UINT flag;
  USHORT samples;
  double period;
  HVVI_MEASURE_MODE mode;
  SYNCBUS_LINE sync = SYNCBUS_LINE_1;
  //const char* syncref = NULL;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag    = getLWdFrmAP();

  if ( flag & HVVI_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(true) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Both channel lists should be of equal length.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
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
  else if ( samples == 0 || samples > HVVI_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  if ( periodValid == 0x87654321 )
  {
    period = SAMPLE_PERIOD_MINIMUM;
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & HVVI_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  mode = (HVVI_MEASURE_MODE) getLWdFrmAP();
  if (flag & HVVI_MEAS_SYNCBUS_NUMBER)         // number
  {
      sync = (SYNCBUS_LINE) (getWdFrmAP() - 1);
      if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
      {
          StiTraceForEnvision("Invalid syncbus line number specified.  Valid range 1-8.", STITRACE_WRAPPER_HVVI,STITRACE_STATUS_ERROR);
          return(EXTM_FAULT);
      }
  }
  else if (flag & HVVI_MEAS_SYNCBUS_STRING)    // string ref
  {
      /*syncref =*/ get_string();
      sync = SYNCBUS_LINE_1;                  // Temp setting, changed per site later. 
  }
  else
      sync = (SYNCBUS_LINE) getLWdFrmAP();    // enum


  for ( int i = 0; i < num_chans; i++ )
  {
      if (flag & HVVI_MEAS_SYNCBUS_STRING)  // string ref
      {
          sync = SYNCBUS_LINE_1;
          if (sync < SYNCBUS_LINE_1 || sync > SYNCBUS_LINE_8)
          {
              StiTraceForEnvision("Syncbus reference string did not resolve to a syncbus line.", STITRACE_WRAPPER_HVVI,STITRACE_STATUS_ERROR);
              return(EXTM_FAULT);
          }
      }
    if ( flag & HVVI_MEASURE_DIFF )
    {
      if ( hvvi_map[chan_list[i]-1].slot != hvvi_map[chan_list2[i]-1].slot )
      {
	StiTraceForEnvision ( "Unable to perform differential measurement on different boards.", \
			      STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }

      CHECK_STATUS_CHAN ( chan_list[i], hvvi.MeasureSetup ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, \
                          hvvi_map[chan_list2[i]-1].pin, mode, samples, period, sync, resetFifo ) )
    }
    else
    {
      CHECK_STATUS_CHAN ( chan_list[i], hvvi.MeasureSetup ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, \
                          mode, samples, period, sync, resetFifo ) )
    }
  }

  return (EXTM_PASS);
}

int hvvi_measure_fifo ( void )
{
  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  getLWdFrmAP();            // Flag
  getWdFrmAP();             // Ignore samples and period.
  getDblFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.MeasureIntoFifo ( hvvi_map[chan_list[i]-1].slot ) )
  }

  return (EXTM_PASS);
}

int hvvi_read_measure ( void )
{
  //UINT flag;
  ULONG samples, totalSamples, resultSize, programedSamples = 0;
  USHORT readSamples;
  double value[HVVI_FIFO_SIZE];
  float * result;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  /*flag    =*/ getLWdFrmAP();

  readSamples = getWdFrmAP();

  totalSamples = 0;
  resultSize = 0;

  if ( readSamples )
    programedSamples = readSamples;

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( readSamples == 0 )
    {
      samples = hvvi.GetProgramedSamples ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin );

      if ( samples == 0 )
      {
		char tbuff[256];
		sprintf (tbuff, "Channel %d was not previously programmed to measure.", chan_list[i]);
		StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
		return (EXTM_FAULT);
      }
      
      if ( programedSamples == 0 )
		programedSamples = samples;
      else if ( programedSamples != samples )
      {
		StiTraceForEnvision ( "Requested channels programmed with different sample counts.", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);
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
    memset ( value, 0, sizeof (double) * HVVI_FIFO_SIZE );

    if ( readSamples == 0 )
    {
      samples = hvvi.GetProgramedSamples ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin );

      CHECK_STATUS_CHAN ( chan_list[i], hvvi.ReadMeasured ( hvvi_map[chan_list[i]-1].slot, value ) )
    }
    else
    {
      samples = readSamples;

      CHECK_STATUS_CHAN ( chan_list[i], hvvi.ReadMeasured ( hvvi_map[chan_list[i]-1].slot, value, samples ) )
    }
    
    for ( int j = 0; j < samples; j++ )
    {
      result[totalSamples+j] = value[j];
    }

    totalSamples += samples;
  }

  if ( totalSamples != resultSize )
    StiTraceForEnvision ( "Something is really screwed here...", STITRACE_WRAPPER_HVVI, STITRACE_STATUS_ERROR);

  add_pin_data ( result, sizeof (float) * programedSamples );

  return (EXTM_PASS);
}

int hvvi_read_measure_average ( void )
{
  //UINT flag;
  double value;
  USHORT samples;
  float * result;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  /*flag    =*/ getLWdFrmAP();

  samples = getWdFrmAP();

  result = (float  *) malloc ( sizeof (float)  * num_chans );
  memset ( result, 0, sizeof (float)  * num_chans );

  for ( int i = 0; i < num_chans; i++ )
  {
    value = hvvi.ReadMeasuredAverage ( hvvi_map[chan_list[i]-1].slot, samples );

    result[i] = value;
  }

  add_pin_data ( result, sizeof (float) );

  return (EXTM_PASS);
}

int hvvi_wait_pulse ( void )
{
  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  getLWdFrmAP();        // Flag

  for ( int i=0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.WaitForPulseReady ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin) )
  }

  return (EXTM_PASS);
}

int hvvi_set_iclamps ()
{
  UINT flag;
  HVVI_RANGES range = HVVI_RANGE_AUTO;

  float imax, imin;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  if ( flag & HVVI_SET_IRANGE )
    range = (HVVI_RANGES) getLWdFrmAP();

  imax = getFltFrmAP();
  imin = getFltFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.SetIClamps ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, imax,imin,range ) )
  }

  return (EXTM_PASS);
}

int hvvi_set_vclamps ()
{
  UINT flag;
  HVVI_RANGES range = HVVI_RANGE_AUTO;

  float vmax, vmin;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  if ( flag & HVVI_SET_VRANGE )
    range = (HVVI_RANGES) getLWdFrmAP();

  vmax = getFltFrmAP();
  vmin = getFltFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.SetVClamps ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, vmax,vmin,range ) )
  }

  return (EXTM_PASS);
}

int hvvi_set_bandwidth ( void )
{
  //UINT flag;
  USHORT bandwidth;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  /*flag =*/ getLWdFrmAP();
  bandwidth = getWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.SetBandWidth ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, (bandwidth*1000.0) ) )
  }

  return (EXTM_PASS);
}

int hvvi_check_calibration ( void )
{
   USHORT status;
   CCV_STATE ccv;

   if (!VerifyChannelMap())
     return (EXTM_FAULT);

   getLWdFrmAP();		// Flag

   status = TRUE;

   for (int x=0; x<num_chans; x++)
   {
     ccv = hvvi.GetCalibrationState (hvvi_map[chan_list[x]-1].slot);
	 if (ccv!=CCV_PASSED)
		status=FALSE;
   }
   
   add_data_buffer (&status, sizeof (USHORT), false);
   return(EXTM_PASS);
}

int hvvi_set_pulse ( void )
{
  UINT flag;
  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  double onTime = 0.0;
  flag = getLWdFrmAP();        // Flag

  if (flag == HVVI_PULSE_SYNC)
      onTime = getDblFrmAP();
  HVVI_GATE_SOURCE source = (HVVI_GATE_SOURCE) getLWdFrmAP();
  SYNCBUS_LINE line = (SYNCBUS_LINE) getLWdFrmAP();
  HVVI_GATE_TRIG_MODE trigger = (HVVI_GATE_TRIG_MODE) getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], hvvi.PulseSetup ( hvvi_map[chan_list[i]-1].slot, hvvi_map[chan_list[i]-1].pin, onTime, source, trigger, line ) )
  }

  return (EXTM_PASS);
}

// SPR114552_DROTH
/*
int ovi_read_fifo_capture_count (void) // OVI_OP_READ_FIFO_CAPTURE_COUNT
{
    UINT x, slot, chan;
                                                                                  
    getLWdFrmAP();  // Flag
    UINT instrument = getLWdFrmAP();
                                                                                  
    if (!TestList(instrument))
      return (EXTM_FAULT);
                                                                                  
    int * capture_count = (int *) malloc( sizeof(int) * num_chans );
                                                                                  
    for (x=0; x<num_chans; x++) // num_chans is really #pins, x is index into array of pin#s
    {
      slot = SLOT(x);
      chan  = CHAN(x);
                
      capture_count[x] = (int) ovi.GetFIFOCount( slot, chan ); 
    }
                                                                                  
    add_pin_data( capture_count, sizeof (int) );
                                                                                  
    return(EXTM_PASS);
}
*/

// SPR114552_DROTH
int hvvi_read_fifo_capture_count (void) // HVVI_OP_READ_FIFO_CAPTURE_COUNT
{
    UINT x, slot, chan;
                      
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);
                                                                                  
    getLWdFrmAP();  // Flag
                                                                                  
    WORD * capture_count = (WORD *) malloc( sizeof(WORD) * num_chans );
                                                                                  
    for (x=0; x<num_chans; x++) 
    {
      capture_count[x] = hvvi.GetFIFOCount ( 
        hvvi_map[chan_list[x]-1].slot, 
        hvvi_map[chan_list[x]-1].pin 
      );
    }
                                                                                  
    add_pin_data( capture_count, sizeof (WORD) );
                                                                                  
    return(EXTM_PASS);
}

