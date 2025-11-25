 /******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 */

static const char sccsidname   [] = "%Z% \n%Z%FCS Wrapper - %M%\n";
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

#include "fcs_ops.h"
#include "extm_fcs_wrapper.h"

#include "Fcs/Fcs.h"
#include "Fcs/FcsIDriver.h"
 
#include "InitTester.h"
#include "TraceMessage.h"

unsigned short ExtmID = TM_EXTM_10;
PINMAP_STRUCT    extm_pinmap;

CHANNEL_MAP * fcs_map = NULL;

unsigned short MaxFcsChannels;

unsigned short StartOpcode = FCS_FIRST_OPCODE;
unsigned short EndOpcode   = FCS_LAST_OPCODE;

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
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: fcs. freeing pinmap buf: %0*p\n", 2 + int(sizeof(WORD*)<<1), extm_pinmap.data);
        free((void *)extm_pinmap.data);
	extm_pinmap.data=NULL;
        }

}

bool extm_init_wrapper ( void )
{
  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_FCS, TM_EXTM_10 ) )
    return false;

  if ( ( MaxFcsChannels = LoadBoardList ( "fcs", &fcs_map ) ) == 0 )
    return false;
  
  if ( MaxFcsChannels > FCS_MAX_CHANS )
  {
    StiTraceForEnvision ( "Syntax channel limitation encountered for FCS.",
    STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    printf ( "Syntax channel limitation encountered for FCS.\n" );
    return false;
  }

  ValidateDriver ( ExtmID );
  return true;
}

bool extm_reset_wrapper ( void )
{
    StiFcs* fcsPtr = (StiFcs *)GetIDriverPointer(TH_SLOT_FCS);
    if (!fcsPtr)
        return false;
    fcsPtr->StoreChannelMap(fcs_map, MaxFcsChannels, TH_SLOT_FCS); 

    ValidateDriver ( ExtmID );
    return true;
}

bool VerifyChannelMap (BOOL SecondMap = FALSE)
{
  StiFcs fcs;

  USHORT nchans = (SecondMap) ? num_chans2 : num_chans;
  USHORT *clist = (SecondMap) ? chan_list2 : chan_list;

  if ( nchans==0 || nchans > MaxFcsChannels )
  {
    StiTraceForEnvision ("Invalid number of channels specified",
    STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    return false;
  }
  
  for ( int i = 0; i < nchans; i++ )
  {
    if ( clist[i] > MaxFcsChannels ) 
    {
      StiTraceForEnvision ( "Invalid FCS channel found", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
      return false;
    }
    else if ( ! fcs.IsFcs ( fcs_map[clist[i]-1].slot ) )
    {
      StiTraceForEnvision ( "Non-existent FCS channel found.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
      return false;
    }
  }

  return true;
}

EXTM_FPTR extm_func[] = 
{ 
  fcs_init,                 // FCS_OP_INIT
  fcs_gate,                 // FCS_OP_GATE
  fcs_connect,              // FCS_OP_CONNECT
  fcs_disconnect,           // FCS_OP_DISCONNECT
  fcs_connectms,            // FCS_OP_CONNECTMS
  fcs_disconnectms,         // FCS_OP_DISCONNECTMS
  fcs_setmeasure,           // FCS_OP_SETMEASURE
  fcs_setcurrent,           // FCS_OP_SETCURRENT

  fcs_measure,              // FCS_OP_MEAS
  fcs_measure_average,      // FCS_OP_MEASAVE
  fcs_measure_setup,        // FCS_OP_MEASSETUP
  fcs_read_measure,         // FCS_OP_READMEAS
  fcs_read_measure_average, // FCS_OP_READMEASAVE

  fcs_readalarms,           // FCS_OP_READALARMS
  fcs_clearalarm,           // FCS_OP_CLEARALARM
  fcs_shutdown_enable,      // FCS_OP_SHUTDOWN_ENABLE

  fcs_measure_fifo,         // FCS_OP_MEASFIFO
  fcs_wait_pulse,           // FCS_OP_WAITPULSE

  fcs_check_calibration,    // FCS_CHECK_CAL
  fcs_set_pulse             // FCS_OP_SETPULSE
};

/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   FCS drivers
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
				    StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);                          \
                                    return (EXTM_FAULT);                                                                                \
				  }                                                                                                     \
                                }


int fcs_init ()
{
  UINT flag;
  StiFcs fcs;
  int i;

  bool * localMap;
  bool t = false;

  flag = getLWdFrmAP();

  if ( flag )
  {
    if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

    localMap = (bool *) malloc ( sizeof (bool) * MaxFcsChannels / 2 );
    memset ( localMap, 0, sizeof (bool) * MaxFcsChannels / 2 );

    for ( i = 0; i < num_chans; i++ )
    {
      if ( !(localMap[(chan_list[i]-1)/2]) )
      {
	{
	  localMap[(chan_list[i]-1)/2] = true;
	  CHECK_STATUS_CHAN( chan_list[i],fcs.BoardInit ( fcs_map[chan_list[i]-1].slot ) )
	}
      }
    }

    free ( localMap );
  }
  else
  {
    for ( i = 0; i < MaxFcsChannels; i+=2 )
    {
      if ( fcs.IsFcs ( fcs_map[i].slot ) )
      {
	CHECK_STATUS( fcs.BoardInit ( fcs_map[i].slot ) )
	t = true;
      }
    }

    if ( ! t )
    {
      StiTraceForEnvision ("No FCS boards found.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }
  }

  return (EXTM_PASS);
}

int fcs_gate ()
{
  UINT flag;
  StiFcs fcs;
  FCS_GATEOFF_MODE mode;


  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();

  if ( flag == FCS_GATE_OFF )
    mode = (FCS_GATEOFF_MODE) getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( flag == FCS_GATE_ON )
      CHECK_STATUS_CHAN ( chan_list[i], fcs.GateOn ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin ) )
    else
      CHECK_STATUS_CHAN ( chan_list[i], fcs.GateOff ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin, mode ) )
  }

  return (EXTM_PASS);
}

int fcs_connect ()
{
//  UINT flag;
//  FCS_CONNECTION_MODE mode;
  StiFcs fcs;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

//  flag = getLWdFrmAP();
//  mode = FCS_CONNECTED; //(FCS_CONNECTION_MODE) getLWdFrmAP();

  UINT * slots = new UINT [num_chans];
  UINT * pins  = new UINT [num_chans];

  for ( int i = 0; i < num_chans; i++ )
  {
    slots[i] = fcs_map[chan_list[i]-1].slot;
    pins[i]  = fcs_map[chan_list[i]-1].pin;

//    if ( flag )
//      CHECK_STATUS_CHAN ( chan_list[i], fcs.ConnectMeasureSense ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin ) )
  }

  CHECK_STATUS ( fcs.Connect ( slots, pins, num_chans) )

  delete [] slots;
  delete [] pins;

  return (EXTM_PASS);
}

int fcs_disconnect ()
{
//  UINT flag;
  StiFcs fcs;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

//  flag = getLWdFrmAP();

  UINT * slots = new UINT [num_chans];
  UINT * pins  = new UINT [num_chans];

  for ( int i = 0; i < num_chans; i++ )
  {
    slots[i] = fcs_map[chan_list[i]-1].slot;
    pins[i]  = fcs_map[chan_list[i]-1].pin;

//    CHECK_STATUS_CHAN ( chan_list[i], fcs.DisconnectMeasureSense ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin ) )
  }

  CHECK_STATUS ( fcs.Disconnect ( slots, pins, num_chans ) )

  delete [] slots;
  delete [] pins;

  return (EXTM_PASS);
}

int fcs_connectms ()
{
//  UINT flag;
  StiFcs fcs;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

//  flag = getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], fcs.ConnectMeasureSense ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin ) )
  }

  return (EXTM_PASS);
}

int fcs_disconnectms ()
{
//  UINT flag;
  StiFcs fcs;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

//  flag = getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], fcs.DisconnectMeasureSense ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin ) )
  }

  return (EXTM_PASS);
}

int fcs_setmeasure ()
{
  UINT flag;
  StiFcs fcs;
  FCS_RANGES range = FCS_RANGE_AUTO;
  FCS_CHANNEL_MODE mode;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();
  mode = (FCS_CHANNEL_MODE) getLWdFrmAP();

  float frange = getFltFrmAP();
  range = fcs.GetMeasureVoltageRange(frange);
  
  if ( range == FCS_RANGE_AUTO )
  {
    StiTraceForEnvision ("Illigal range specified.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], fcs.SetMeasure ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin, mode, range ) )
  }

  return (EXTM_PASS);  
}

int fcs_setcurrent ()
{
  UINT flag;
  StiFcs fcs;
  float value;
  BOOL ammeter = FALSE;

  FCS_RANGES range = FCS_RANGE_AUTO;
  float bandwidth = FCS_BAND_DEFAULT;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag  = getLWdFrmAP();
  value = getFltFrmAP();
  

  if ( flag & FCS_SET_IRANGE )
  {
    range = (FCS_RANGES) getLWdFrmAP();
  }
     
  if ( flag & FCS_SET_BANDARRAY )
  {
    bandwidth = ( getWdFrmAP() * 1000.0 );
  }

  if ( flag & FCS_SET_AMMETER )
    ammeter = TRUE;

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], fcs.SetCurrent(fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin, \
						      value, range) )
  }

  return (EXTM_PASS);
}

int fcs_readalarms ()
{
  StiFcs fcs;
  ULONG alarms;
  USHORT * astatus;
  FCS_OVER_DRIVE_ALARM_STATE calarm;
  FCS_GATE_ALARM_STATE  galarm;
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
    slot = fcs_map[chan_list[i]-1].slot;
    chan = fcs_map[chan_list[i]-1].pin;

    if ( alarms & FCS_BOTH_ALARMS )
      galarm = fcs.GateAlarms(slot, chan);

    if ( alarms & FCS_OVERDRIVE_ALARMS )
      calarm = fcs.OverDriveAlarms(slot, chan);

    switch ( alarms )
    {
    case FCS_GATE_ALARM:
      if ( galarm == FCS_ALARM_GATE || galarm == FCS_ALARM_GATE_BOTH )
	astatus[i] = TRUE;
      break;

    case FCS_DUTY_ALARM:
      if ( galarm == FCS_ALARM_DUTY || galarm == FCS_ALARM_GATE_BOTH )
	astatus[i] = TRUE;
      break;

    case FCS_POSO_ALARM:
      if ( calarm == FCS_ALARM_POSITIVE || calarm == FCS_ALARM_BOTH )
	astatus[i] = TRUE;
      break;

    case FCS_NEGO_ALARM:
      if ( calarm == FCS_ALARM_NEGATIVE || calarm == FCS_ALARM_BOTH )
	astatus[i] = TRUE;
      break;

    case FCS_OVERDRIVE_ALARMS:
      if ( calarm != FCS_ALARM_NONE )
	astatus[i] = TRUE;
      break;

    case FCS_ALL_ALARMS:
      if ( calarm != FCS_ALARM_NONE || galarm != FCS_ALARM_OK )
	astatus[i] = TRUE;
      break;
    }
  }

  add_pin_data ( astatus, sizeof(USHORT) );

  return (EXTM_PASS);
}

int fcs_clearalarm ()
{
  UINT flag;
  StiFcs fcs;
  ULONG state;
  int i;

  bool * localMap;
  bool t = false;

  flag = getLWdFrmAP();
  state = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  localMap = (bool *) malloc ( sizeof (bool) * MaxFcsChannels / 2 );
  memset ( localMap, 0, sizeof (bool) * MaxFcsChannels / 2 );

  for ( i = 0; i < num_chans; i++ )
  {
    if ( !(localMap[(chan_list[i]-1)/2]) )
    {
      localMap[(chan_list[i]-1)/2] = true;

      if ( state & FCS_OVERDRIVE_ALARMS )
	CHECK_STATUS_CHAN ( chan_list[i], fcs.ClearOverDriveAlarms ( fcs_map[chan_list[i]-1].slot ) )

      if ( state & FCS_GATE_ALARM )
	CHECK_STATUS_CHAN ( chan_list[i], fcs.ClearGateAlarms ( fcs_map[chan_list[i]-1].slot ) )
    }
  }

  free ( localMap );

  return (EXTM_PASS);
}

int fcs_shutdown_enable ( void )
{
  UINT flag;
  StiFcs fcs;

  if ( !VerifyChannelMap() )
      return (EXTM_FAULT);

  flag = getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
      BOOL enable = FALSE;
      if ( flag == FCS_SHUTDOWN_ON )
        enable = TRUE;
      CHECK_STATUS_CHAN ( chan_list[i], fcs.ShutdownEnable ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin, enable ) )
  }

  return (EXTM_PASS);
}

int fcs_measure ( void )
{
  UINT flag;
  StiFcs fcs;
  USHORT samples;
  double period;
  double * value;
  float * result;

  flag    = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  if ( flag & FCS_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(TRUE) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Hi/Lo channel lists must be of the same size.", 
			    STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    for (int c=0; c < num_chans; c++)
      if (fcs_map[chan_list[c]-1].slot != fcs_map[chan_list2[c]-1].slot)
      {
	StiTraceForEnvision ( "Both pins in the pair must belong to the same board.",
			      STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
  }

  samples = getWdFrmAP();
  period  = getDblFrmAP();

  if ( samples == 0x4321 )
  {
    samples = 1;
  }
  else if ( samples == 0 || samples > FCS_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & FCS_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  result = (float  *) malloc ( sizeof (float)  * num_chans * samples );
  memset ( result, 0, sizeof (float)  * num_chans * samples );

  value  = (double *) malloc ( sizeof (double) * samples );

  for ( int i = 0; i < num_chans; i++ )
  {
    memset ( value, 0, sizeof (double) * samples );

    if ( flag & FCS_MEASURE_DIFF )
    {
      if (fcs.MeasureSetup ( fcs_map[chan_list[i]-1].slot, 
			      fcs_map[chan_list[i]-1].pin, fcs_map[chan_list2[i]-1].pin,
			      FCS_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, 
			      resetFifo ) != STISTATUS_OK )
      {
	char tbuff[256];
	sprintf (tbuff, 
		 "WARNING: Fault occured on channel pair %d, %d. All previous channel pairs are processed!",
		 chan_list[i], chan_list2[i]);
	StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
    }
    else
      CHECK_STATUS_CHAN ( chan_list[i], fcs.MeasureSetup ( fcs_map[chan_list[i]-1].slot,        \
							    fcs_map[chan_list[i]-1].pin,         \
							    FCS_INTERNAL, samples, period,       \
							    SYNCBUS_LINE_DISABLED, resetFifo ) )
      
    CHECK_STATUS_CHAN ( chan_list[i], fcs.ReadMeasured ( fcs_map[chan_list[i]-1].slot, value ) )

    for ( int j = 0; j < samples; j++ )
    {
      result[i*samples+j] = value[j];
    }
  }

  add_pin_data ( result, sizeof (float) * samples );
  free ( value );

  return (EXTM_PASS);
}

int fcs_measure_average ( void )
{
  UINT flag;
  StiFcs fcs;
  USHORT samples;
  double period;
  double value;
  float * result;

  flag    = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  if ( flag & FCS_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(TRUE) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Hi/Lo channel lists must be of the same size.", 
			    STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    for (int c=0; c < num_chans; c++)
      if (fcs_map[chan_list[c]-1].slot != fcs_map[chan_list2[c]-1].slot)
      {
	StiTraceForEnvision ( "Both pins in the pair must belong to the same board.",
			      STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
  }

  samples = getWdFrmAP();
  period  = getDblFrmAP();

  if ( samples == 0 || samples > FCS_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & FCS_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  result = (float  *) malloc ( sizeof (float)  * num_chans );
  memset ( result, 0, sizeof (float)  * num_chans );

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( flag & FCS_MEASURE_DIFF )
    {
      if (fcs.MeasureSetup ( fcs_map[chan_list[i]-1].slot, 
			      fcs_map[chan_list[i]-1].pin, fcs_map[chan_list2[i]-1].pin,
			      FCS_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, 
			      resetFifo ) != STISTATUS_OK )
      {
	char tbuff[256];
	sprintf (tbuff, 
		 "WARNING: Fault occured on channel pair %d, %d. All previous channel pairs are processed!",
		 chan_list[i], chan_list2[i]);
	StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
    }
    else
      CHECK_STATUS_CHAN ( chan_list[i], fcs.MeasureSetup ( fcs_map[chan_list[i]-1].slot,      \
							    fcs_map[chan_list[i]-1].pin,       \
							    FCS_INTERNAL, samples, period,     \
							    SYNCBUS_LINE_DISABLED, resetFifo ) )

    value = fcs.ReadMeasuredAverage ( fcs_map[chan_list[i]-1].slot );

    result[i] = value;
  }

  add_pin_data ( result, sizeof (float) );

  return (EXTM_PASS);
}

int fcs_measure_setup ( void )
{
  UINT flag;
  StiFcs fcs;
  USHORT samples;
  double period;
  FCS_MEASURE_MODE mode;
  SYNCBUS_LINE sync;

  flag    = getLWdFrmAP();

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  if ( flag & FCS_MEASURE_DIFF )
  {
    if ( !VerifyChannelMap(TRUE) )
      return (EXTM_FAULT);

    if ( num_chans != num_chans2 )
    {
      StiTraceForEnvision ( "Hi/Lo channel lists must be of the same size.", 
			    STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
      return (EXTM_FAULT);
    }

    for (int c=0; c < num_chans; c++)
      if (fcs_map[chan_list[c]-1].slot != fcs_map[chan_list2[c]-1].slot)
      {
	StiTraceForEnvision ( "Both pins in the pair must belong to the same board.",
			      STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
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
  else if ( samples == 0 || samples > FCS_FIFO_SIZE )
  {
    StiTraceForEnvision ( "Invalid number of samples.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  if ( periodValid == 0x87654321 )
  {
    period = SAMPLE_PERIOD_MINIMUM;
  }
  else if ( period < SAMPLE_PERIOD_MINIMUM || period > SAMPLE_PERIOD_MAXIMUM )
  {
    StiTraceForEnvision ( "Invalid period.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
    return (EXTM_FAULT);
  }

  BOOL resetFifo = TRUE;

  if ( flag & FCS_MEASURE_KEEP_FIFO )
    resetFifo = FALSE;

  mode = (FCS_MEASURE_MODE) getLWdFrmAP();
  sync = (SYNCBUS_LINE) getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    if ( flag & FCS_MEASURE_DIFF )
    {
      if (fcs.MeasureSetup ( fcs_map[chan_list[i]-1].slot, 
			      fcs_map[chan_list[i]-1].pin, fcs_map[chan_list2[i]-1].pin,
			      mode, samples, period, sync, resetFifo ) != STISTATUS_OK )
      {
	char tbuff[256];
	sprintf (tbuff, 
		 "WARNING: Fault occured on channel pair %d, %d. All previous channel pairs are processed!",
		 chan_list[i], chan_list2[i]);
	StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
    }
    else
      CHECK_STATUS_CHAN ( chan_list[i], fcs.MeasureSetup ( fcs_map[chan_list[i]-1].slot,             \
							    fcs_map[chan_list[i]-1].pin,              \
							    mode, samples, period, sync, resetFifo ) )
  }

  return (EXTM_PASS);
}

int fcs_read_measure ( void )
{
  UINT flag;
  StiFcs fcs;
  ULONG samples, totalSamples, resultSize, programedSamples = 0;
  USHORT readSamples;
  double value[FCS_FIFO_SIZE];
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
      samples = fcs.GetProgramedSamples ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin );

      if ( samples == 0 )
      {
	char tbuff[256];
	sprintf (tbuff, "Channel %d was not previously programmed to measure.", chan_list[i]);
	StiTraceForEnvision ( tbuff, STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
	return (EXTM_FAULT);
      }
      
      if ( programedSamples == 0 )
	programedSamples = samples;
      else if ( programedSamples != samples )
      {
	StiTraceForEnvision ( "Requested channels programmed with different sample counts.", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);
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
    memset ( value, 0, sizeof (double) * FCS_FIFO_SIZE );

    if ( readSamples == 0 )
    {
      samples = fcs.GetProgramedSamples ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin );

      CHECK_STATUS_CHAN ( chan_list[i], fcs.ReadMeasured ( fcs_map[chan_list[i]-1].slot, /*fcs_map[chan_list[i]-1].pin,*/ value ) )
    }
    else
    {
      samples = readSamples;

      CHECK_STATUS_CHAN ( chan_list[i], fcs.ReadMeasured ( fcs_map[chan_list[i]-1].slot/*, fcs_map[chan_list[i]-1].pin*/, value, samples ) )
    }
    
    for ( int j = 0; j < samples; j++ )
    {
      result[totalSamples+j] = value[j];
    }

    totalSamples += samples;
  }

  if ( totalSamples != resultSize )
    StiTraceForEnvision ( "Something is really screwed here...", STITRACE_WRAPPER_FCS, STITRACE_STATUS_ERROR);

  add_pin_data ( result, sizeof (float) * programedSamples );

  return (EXTM_PASS);
}

int fcs_read_measure_average ( void )
{
  UINT flag;
  StiFcs fcs;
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
    value = fcs.ReadMeasuredAverage ( fcs_map[chan_list[i]-1].slot, /*fcs_map[chan_list[i]-1].pin,*/ samples );

    result[i] = value;
  }

  add_pin_data ( result, sizeof (float) );

  return (EXTM_PASS);
}


int fcs_measure_fifo ( void )
{
  StiFcs fcs;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  getLWdFrmAP();            // Flag
  getWdFrmAP();             // Ignore samples and period.
  getDblFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], fcs.MeasureIntoFifo ( fcs_map[chan_list[i]-1].slot ) )
  }

  return (EXTM_PASS);
}

int fcs_wait_pulse ( void )
{
  StiFcs fcs;

  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  getLWdFrmAP();        // Flag

  for ( int i=0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], fcs.WaitForPulseReady ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin) )
  }

  return (EXTM_PASS);
}

int fcs_check_calibration ( void )
{
    UINT flag, instrument, x ,slot;
	USHORT status;
	CCV_STATE ccv;
	StiFcs fcs;

    if (!VerifyChannelMap())
      return (EXTM_FAULT);

	flag       = getLWdFrmAP();

	status = TRUE;

   for (x=0; x<num_chans; x++)
    {
        slot = fcs_map[chan_list[x]-1].slot;
		ccv = fcs.GetCalibrationState (slot);
		if (ccv!=CCV_PASSED)
			status=FALSE;
	}
   add_data_buffer (&status, sizeof (USHORT), false);
   return(EXTM_PASS);
}

int fcs_set_pulse ( void )
{
  StiFcs fcs;
  UINT flag;
  double onTime = 0.0;
  if ( !VerifyChannelMap() )
    return (EXTM_FAULT);

  flag = getLWdFrmAP();        // Flag

  if (flag == FCS_PULSE_SYNC)
      onTime = getDblFrmAP();
  FCS_GATE_SOURCE source = (FCS_GATE_SOURCE) getLWdFrmAP();
  SYNCBUS_LINE line = (SYNCBUS_LINE) getLWdFrmAP();
  FCS_GATE_TRIG_MODE trigger = (FCS_GATE_TRIG_MODE) getLWdFrmAP();

  for ( int i = 0; i < num_chans; i++ )
  {
    CHECK_STATUS_CHAN ( chan_list[i], fcs.PulseSetup ( fcs_map[chan_list[i]-1].slot, fcs_map[chan_list[i]-1].pin, onTime, source, trigger, line ) )
  }

  return (EXTM_PASS);
}

