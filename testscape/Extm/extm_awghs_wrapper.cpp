 /******************************************************************************
 *             Copyright 2002, StepTech Inc, Hopkinton, MA
 */

static const char sccsidname   [] = "@(#) \n@(#)DIGHS Wrapper - extm_dighs_wrapper.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.16\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 08/08/02";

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

#include "awghs_ops.h"
 
#include "TraceMessage.h"
#include "SystemInit.h"

#include "AwgHs/AwgHs.h"
#include "AwgHs/GAwgHs.h"
#include "AwgHs/AwgHsIDriver.h"
#include "InitTester.h"

#define AWGHS_RESOURCE(chan)  (chan + AWGHS1 - 1)
//#define STITRACE_WRAPPER_AWGHS STITRACE_WRAPPER_DIGHR

static StiAwgHs awg;
unsigned short ExtmID = TM_EXTM_08;
PINMAP_STRUCT    extm_pinmap;

CHANNEL_MAP * awghs_map = NULL;

unsigned short MaxAwgHsChannels;

unsigned short StartOpcode = AWGHS_FIRST_OPCODE;
unsigned short EndOpcode   = AWGHS_LAST_OPCODE;

static CHANNEL_MAP awghs_chan_list[AWGHS_MAX_CHANS];
static int awghs_num_chans;

static int  TranslatePinList ( )
{
  int k,x,p,slot,pin,scan;
	
  if(num_chans==0 || num_chans> MaxAwgHsChannels)
  {
    StiTraceForEnvision( "Channel list contains duplicate or no channels.\n", STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
    return(EXTM_FAULT);
  }
	
  for (x = 0; x < MaxAwgHsChannels; x++)
  {
    awghs_chan_list[x].slot = 0;
    awghs_chan_list[x].pin = 0;
  }
	
  p = 0;
	
  for (x=0; x < num_chans; x++)
  {
    if(chan_list[x]==0 || chan_list[x]>MaxAwgHsChannels)
    {
      StiTraceForEnvision( "Invalid channel specified.\n", STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
      return(EXTM_FAULT);
    }
		
    slot = awghs_map[chan_list[x]-1].slot;
    pin  = awghs_map[chan_list[x]-1].pin;
		
    if ( pin == 1 )
      scan = 2;
    else
      scan = 1;
		
    for (k = 0; k < p; k++)
    {
      if ( awghs_chan_list[k].slot == slot && awghs_chan_list[k].pin == scan )
      {
	awghs_chan_list[k].pin = AWGHS_CHAN_DUAL;
	scan = 0;
	break;
      }
    }
		
    if ( scan )
    {
      awghs_chan_list[p].slot = slot;
      awghs_chan_list[p].pin = pin;
      p++;
    }
  }
	
  if ( p == 0 )
  {
    StiTraceForEnvision( "AWGHS TranslatePinList Internal Error.\n", STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
    return (EXTM_FAULT);
  }
	
  awghs_num_chans = p;
	
  return (EXTM_PASS);
}

static void CreateFullPinList ()
{
  int x, p = 0;
	
  for ( x = 0;  x < MaxAwgHsChannels;  x++ )	
  {
    awghs_chan_list[x].slot = 0;
    awghs_chan_list[x].pin = 0;
  }
	
  for ( x = 0;  x < MaxAwgHsChannels;  x += 2 )
  {
    int slot;
    slot = awghs_map[x].slot;

    if ( !awg.IsAwgHs(slot) )
      continue;

    awghs_chan_list[p].slot = slot;
    awghs_chan_list[p].pin = AWGHS_CHAN_DUAL;
    p++;
  }
	
  awghs_num_chans = p;
	
  return;
}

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
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: dighs. freeing pinmap buf: %0*p\n", 2+int(sizeof(WORD*)<<1) , extm_pinmap.data);
        free((void *)extm_pinmap.data);
	extm_pinmap.data=NULL;
        }
}

bool extm_init_wrapper ( void )
{
  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_AWGHS, TM_EXTM_08) )
    return false;

  if ( ( MaxAwgHsChannels = LoadBoardList ( "awghs", &awghs_map ) ) == 0 )
    return false;
  
  if ( MaxAwgHsChannels > AWGHS_MAX_CHANS )
  {
    StiTraceForEnvision ( "Invalid number of channels loaded for AWGHS boards.", STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR);
    printf ( "Invalid number of channels loaded for AWGHS.\n" );
    return false;
  }
  
  extm_reset_wrapper();
  return true;
}

bool extm_reset_wrapper ( void )
{
  StiAwgHs* awghs = (StiAwgHs*) GetIDriverPointer (TH_SLOT_AWGHS);
  if(!awghs)
    return false;
  awghs->StoreChannelMap(awghs_map, MaxAwgHsChannels, TH_SLOT_AWGHS);

  ValidateDriver ( ExtmID );
  return true;
}

extern int awghs_init ( void );                // AWGHS_OP_INIT
extern int awghs_connect ( void );             // AWGHS_OP_CONNECT
extern int awghs_disconnect ( void );          // AWGHS_OP_DISCONNECT
extern int awghs_setrange ( void );            // AWGHS_OP_SETRANGE
extern int awghs_setfilter ( void );           // AWGHS_OP_SETFILTER
extern int awghs_setclock ( void );            // AWGHS_OP_SETCLOCK
extern int awghs_selectclock ( void );         // AWGHS_OP_SELECTCLOCK
extern int awghs_loadbinary ( void );          // AWGHS_OP_LOAD_BINARY
extern int awghs_loaddata ( void );            // AWGHS_OP_LOAD_DATA
extern int awghs_trigger ( void );             // AWGHS_OP_TRIGGER
extern int awghs_set_reference ( void );       // AWGHS_OP_SETREF
extern int awghs_set_gain ( void );            // AWGHS_OP_SETGAIN
extern int awghs_set_dc_output ( void );       // AWGHS_OP_SETDC

extern int awghs_pattern_start ( void );       // AWGHS_OP_START
extern int awghs_wait ( void );                // AWGHS_OP_WAIT
extern int awghs_stop ( void );                // AWGHS_OP_STOP

extern int awghs_marker_connect ( void );      // AWGHS_OP_MARKER_CONNECT
extern int awghs_marker_disconnect ( void );   // AWGHS_OP_MARKER_DISCONNECT
extern int awghs_marker_enable ( void );       // AWGHS_OP_MARKER_ENABLE
extern int awghs_marker_disable ( void );      // AWGHS_OP_MARKER_DISABLE
extern int awghs_marker_load ( void );         // AWGHS_OP_MARKER_LOAD
extern int awghs_marker_set ( void );          // AWGHS_OP_MARKER_SET
extern int awghs_marker_clear ( void );        // AWGHS_OP_MARKER_CLEAR

extern int awghs_waveform_define ( void );     // AWGHS_OP_DEFINE
extern int awghs_syncbus_arm ( void );         // AWGHS_OP_SYNCARM
extern int awghs_waveform_prescale ( void );   // AWGHS_OP_PRESCALE_WAVEFORM

extern int awghs_pattern_unload ( void );      // AWGHS_OP_UNLOAD
extern int awghs_reset_list ( void );          // AWGHS_OP_RESETLIST


EXTM_FPTR extm_func[] = 
{ 
  awghs_init,                // AWGHS_OP_INIT
  awghs_connect,             // AWGHS_OP_CONNECT
  awghs_disconnect,          // AWGHS_OP_DISCONNECT
  awghs_setrange,            // AWGHS_OP_SETRANGE
  awghs_setfilter,           // AWGHS_OP_SETFILTER
  awghs_setclock,            // AWGHS_OP_SETCLOCK
  awghs_selectclock,         // AWGHS_OP_SELECTCLOCK
  awghs_loadbinary,          // AWGHS_OP_LOAD_BINARY
  awghs_loaddata,            // AWGHS_OP_LOADD_DATA
  awghs_trigger,             // AWGHS_OP_TRIGGER

  awghs_marker_connect,      // AWGHS_OP_MARKER_CONNECT
  awghs_marker_disconnect,   // AWGHS_OP_MARKER_DISCONNECT
  awghs_marker_enable,       // AWGHS_OP_MARKER_ENABLE
  awghs_marker_disable,      // AWGHS_OP_MARKER_DISABLE
  awghs_marker_load,         // AWGHS_OP_MARKER_LOAD
  awghs_marker_set,          // AWGHS_OP_MARKER_SET
  awghs_marker_clear,        // AWGHS_OP_MARKER_CLEAR

  awghs_set_reference,       // AWGHS_OP_SETREF
  awghs_set_gain,            // AWGHS_OP_SETGAIN
  awghs_set_dc_output,       // AWGHS_OP_SETDC

  awghs_pattern_start,       // AWGHS_OP_START
  awghs_wait,                // AWGHS_OP_WAIT
  awghs_stop,                // AWGHS_OP_STOP
  awghs_waveform_define,     // AWGHS_OP_DEFINE
  awghs_syncbus_arm,         // AWGHS_OP_SYNCARM
  awghs_waveform_prescale,   // AWGHS_OP_PRESCALE_WAVEFORM
  awghs_pattern_unload,      // AWGHS_OP_UNLOAD
  awghs_reset_list           // AWGHS_OP_RESETLIST
};

/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   AWGHS drivers
 ***    
 **************************************************************************
 **************************************************************************
 */

int awghs_init ( void )                // AWGHS_OP_INIT
{
  UINT flag = getLWdFrmAP();

  if ( flag & AWGHS_INIT_PERCHAN ) {
    if ( TranslatePinList() == EXTM_FAULT )
      return EXTM_FAULT;
  }
  else
    CreateFullPinList();

  BOOL memflag = (flag & AWGHS_INIT_SW);
  BOOL hwflag  = (flag & AWGHS_INIT_HW);

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.BoardInit(awghs_chan_list[x].slot, hwflag, memflag) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int awghs_connect ( void )             // AWGHS_OP_CONNECT
{
  getLWdFrmAP();		// Flag
  AWGHS_CONN_TYPE type = (AWGHS_CONN_TYPE) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.Connect(awghs_chan_list[x].slot, awghs_chan_list[x].pin, type) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int awghs_disconnect ( void )          // AWGHS_OP_DISCONNECT
{
  getLWdFrmAP();		// Flag

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.Disconnect(awghs_chan_list[x].slot, awghs_chan_list[x].pin) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int awghs_setclock ( void )            // AWGHS_OP_SETCLOCK
{
  getLWdFrmAP();		// Flag
  double clock = getDblFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.SetClock(awghs_chan_list[x].slot, AWGHS_CLKSEL_REF_DDS, clock) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int awghs_selectclock ( void )         // AWGHS_OP_SELECTCLOCK
{
  UINT line;
  char buff[256];
  AWGHS_CLKSEL clock;
  const char *syncref;

  UINT flag = getLWdFrmAP();		// Flag

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  if(flag & AWGHS_SYNCREF)
      syncref = get_string();
  else if(flag &  AWGHS_SYNCW)
      line = getWdFrmAP();
  else
      clock = (AWGHS_CLKSEL) getLWdFrmAP();

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
  {
      if(flag & (AWGHS_SYNCREF|AWGHS_SYNCW))
      {
          if(flag & AWGHS_SYNCREF)
              line = 0;	//	evm_get_syncref_destination_line(syncref, AWGHS_RESOURCE(chan_list[x]));

          if(line < 1 || line > 8)
          {
              sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
              StiTraceForEnvision( buff, STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
              return(EXTM_FAULT);
          }
          clock = (AWGHS_CLKSEL)(line - 1 + (UINT)(AWGHS_CLKSEL_REF_SYNC_1));
      }

      if ( awg.SelectClock(awghs_chan_list[x].slot, clock) == STISTATUS_ERROR )
          return EXTM_FAULT;
  }
  return EXTM_PASS;
}

int awghs_pattern_start ( void )
{
  ULONG flag = getLWdFrmAP();
  ULONG offset, points;
  USHORT loop;
  UINT line;
  char buff[256];
  AWGHS_TRIGGER trigger;
  const char *syncref;

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  char * wave = get_string();

  if ( flag & AWGHS_START_PARTIAL )
  {
	  offset = getLWdFrmAP();
	  points = getLWdFrmAP();
  }

  if ( flag & AWGHS_START_LOOP )
	  loop = getWdFrmAP();
  else
	  loop = 0;

  if(flag & AWGHS_SYNCREF)
      syncref = get_string();
  else if(flag &  AWGHS_SYNCW)
      line = getWdFrmAP();
  else
      trigger = (AWGHS_TRIGGER) getLWdFrmAP();

  AWGHS_TRIGGER chantrig;

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( awghs_map[chan_list[x]-1].pin == 2 && (flag & AWGHS_START_DUAL) )
      chantrig = AWGHS_TRIGGER_CHAN_1;
    else
      chantrig = trigger;

    if(flag & (AWGHS_SYNCREF|AWGHS_SYNCW))
    {
        if(flag & AWGHS_SYNCREF)
            line = 0;	//	evm_get_syncref_destination_line(syncref, AWGHS_RESOURCE(chan_list[x]));

        if(line < 1 || line > 8)
        {
            sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
            StiTraceForEnvision( buff, STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
            return(EXTM_FAULT);
        }
        chantrig = (AWGHS_TRIGGER)(line - 1 + (UINT)(AWGHS_TRIGGER_SYNC_1));
    }
    if ( flag & AWGHS_START_PARTIAL )
    {
      if ( awg.StartWaveName(awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, 
			     wave, offset, points, loop, chantrig) == STISTATUS_ERROR )
	return EXTM_FAULT;
    }
    else
    {
      if ( awg.StartWaveName(awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, wave, loop, chantrig) == STISTATUS_ERROR )
	return EXTM_FAULT;
    }
  }

  return EXTM_PASS;
}

int awghs_loaddata ( void )
{
  UINT flag    = getLWdFrmAP();
  char * name  = get_string();

  ULONG length = getLWdFrmAP();
  void * data  = getVptrFrmAP();
  
  ULONG points   = length / sizeof (float);
  float * fdata    = (float *) malloc (length);
      
  memcpy ( fdata, data, length );

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( awg.LoadWaveName(awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, name, points, fdata ) == STISTATUS_ERROR )
    {
      free ( fdata );
      return EXTM_FAULT;
    }
  }

  free ( fdata );

  return EXTM_PASS;
}

int awghs_loadbinary ( void )
{
  StiTraceForEnvision( "Functionality not implemented.\n", STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
  return(EXTM_FAULT);
}

int awghs_trigger ( void )             // AWGHS_OP_TRIGGER
{
  USHORT loop;
  AWGHS_TRIGGER replayTrigger;
  USHORT dualTrigger;

  UINT flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;
  
  if ( flag & AWGHS_START_LOOP )
  {
      loop = getWdFrmAP();
      replayTrigger = (AWGHS_TRIGGER) getWdFrmAP();  
      dualTrigger = getWdFrmAP();
  }
  else
  {
      loop = 1;
      replayTrigger = AWGHS_TRIGGER_LIST;  
      dualTrigger = 0;
  }

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.Trigger(awghs_chan_list[x].slot, awghs_chan_list[x].pin,AWGHS_TRIGGER_CPU,loop,replayTrigger,dualTrigger) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}


int awghs_marker_connect ( void )
{
  UINT line;
  char buff[256];
  const char *syncref;

  UINT flag = getLWdFrmAP();		// Flag
  AWGHS_SBUS_MSTR mstrbit = (AWGHS_SBUS_MSTR) getLWdFrmAP();

  if(flag & AWGHS_SYNCREF)
      syncref = get_string();
  else if(flag & AWGHS_SYNCW) 
      line = getWdFrmAP();
  else
      line = getLWdFrmAP() + 1;

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
  {
    if(flag & AWGHS_SYNCREF)
        line = 0;	//	evm_get_syncref_source_line(syncref, AWGHS_RESOURCE(chan_list[x]));
    if(line < 1 || line > 8)
    {
        sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
        StiTraceForEnvision( buff, STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
        return(EXTM_FAULT);
    }
    if ( awg.SyncBusMasterEnable(awghs_chan_list[x].slot, awghs_chan_list[x].pin, (SYNCBUS_LINE)(line-1), mstrbit ) == STISTATUS_ERROR )
        return EXTM_FAULT;   
  }
  return EXTM_PASS;
}

int awghs_marker_disconnect ( void )
{
  UINT line;
  char buff[256];
  const char *syncref;
  UINT flag = getLWdFrmAP();		// Flag

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  if(flag & AWGHS_SYNCREF)
      syncref = get_string();
  else if(flag & AWGHS_SYNCW) 
      line = getWdFrmAP();
  else
      line = getLWdFrmAP() + 1;
  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
  {
    if(flag & AWGHS_SYNCREF)
        line = 0;	//	evm_get_syncref_source_line(syncref, AWGHS_RESOURCE(chan_list[x]));

    if(line < 1 || line > 8)
    {
        sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
        StiTraceForEnvision( buff, STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
        return(EXTM_FAULT);
    }  

    if ( awg.SyncBusMasterDisable(awghs_chan_list[x].slot, awghs_chan_list[x].pin, (SYNCBUS_LINE)(line-1)) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }
  return EXTM_PASS;
}

int awghs_marker_enable ( void )
{
  getLWdFrmAP();		// Flag

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.EnableMarker(awghs_chan_list[x].slot, awghs_chan_list[x].pin) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int awghs_marker_disable ( void )
{
  getLWdFrmAP();		// Flag

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.DisableMarker(awghs_chan_list[x].slot, awghs_chan_list[x].pin) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int awghs_marker_load ( void )
{
  UINT flag    = getLWdFrmAP();
  char * name  = get_string();

  ULONG length = getLWdFrmAP();
  void * data  = getVptrFrmAP();
  
  ULONG points   = length / sizeof (USHORT);
  USHORT * mdata    = (USHORT *) malloc (length);
      
  memcpy ( mdata, data, length );

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( awg.LoadMarker(awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, name, mdata, points ) == STISTATUS_ERROR )
    {
      free ( mdata );
      return EXTM_FAULT;
    }
  }

  free ( mdata );

  return EXTM_PASS;
}

int awghs_marker_set ( void )
{
  UINT flag    = getLWdFrmAP();
  char * name  = get_string();

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( awg.SetMarker(awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, name ) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int awghs_marker_clear ( void )
{
  UINT flag    = getLWdFrmAP();
  char * name  = get_string();

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( awg.ClearMarker(awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, name ) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }

  return EXTM_PASS;
}



int awghs_set_reference ( void )
{
  float fref;
  getLWdFrmAP();                 // Flag
  AWGHS_OFFSET_REF ref = (AWGHS_OFFSET_REF) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  if ( ref == AWGHS_OFFSET_REF_LOCAL )
    fref = getFltFrmAP();

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( ref == AWGHS_OFFSET_REF_LOCAL )
    {
        if ( awg.SetOffset (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, fref) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }
    else 
    {
        if ( awg.SetOffsetReference(awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, ref) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }
  }

  return EXTM_PASS;
}

int awghs_setrange ( void )
{
  float frange;
  getLWdFrmAP();                 // Flag
  AWGHS_RANGE range = (AWGHS_RANGE) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  if ( range == AWGHS_RANGE_NONE )
    frange = getFltFrmAP();

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( range == AWGHS_RANGE_NONE )
    {
        if ( awg.SetRange (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, frange) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }
    else 
    {
        if ( awg.SetRange (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, range) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }
  }

  return EXTM_PASS;
}

int awghs_setfilter ( void )
{
  float ffilter;
  getLWdFrmAP();                 // Flag
  AWGHS_FILTER filter = (AWGHS_FILTER) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  if ( filter == AWGHS_FILTER_NO_CHANGE )
    ffilter = getFltFrmAP();

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( filter == AWGHS_FILTER_NO_CHANGE )
    {
        if ( awg.SetFilter (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, ffilter) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }
    else 
    {
        if ( awg.SetFilter (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, filter) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }
  }

  return EXTM_PASS;
}

int awghs_set_gain ( void )
{
  getLWdFrmAP();                 // Flag
  float gain = getFltFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( awg.SetGain (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, gain) == STISTATUS_ERROR )
       return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int awghs_set_dc_output ( void )
{
  getLWdFrmAP();                 // Flag
  float dc = getFltFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( awg.SetDcOutput (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, dc) == STISTATUS_ERROR )
       return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int awghs_wait ( void )
{
  getLWdFrmAP();		// Flag

  BOOL status = FALSE;
  STISTATUS code;

  float timeout = getFltFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
	code = awg.Wait(awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, timeout);

    if ( code == STISTATUS_ERROR )
       return EXTM_FAULT;
	else if ( code == STISTATUS_WARNING )
	   status = TRUE;
  }

  add_data_buffer (&status, sizeof (BOOL), false);

  return EXTM_PASS;
}

int awghs_stop ( void )
{
  getLWdFrmAP();                 // Flag

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( awg.Stop (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin) == STISTATUS_ERROR )
       return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int awghs_waveform_define ( void )
{
  getLWdFrmAP();                 // Flag

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  char * wave = get_string();
  USHORT loop = getWdFrmAP();
  AWGHS_TRIGGER trigger = (AWGHS_TRIGGER) getWdFrmAP();
  AWGHS_LIST list = (AWGHS_LIST) getWdFrmAP();

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.AddToList(awghs_chan_list[x].slot, awghs_chan_list[x].pin, wave, loop, trigger, list ) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int awghs_syncbus_arm ( void )         // AWGHS_OP_SYNCARM
{
   USHORT loop;
   AWGHS_TRIGGER replayTrigger;
   UINT line;
   char buff[256];
   AWGHS_TRIGGER trigger;
   const char *syncref;

   UINT flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  if(flag & AWGHS_SYNCREF)
      syncref = get_string();
  else if(flag &  AWGHS_SYNCW)
      line = getWdFrmAP();
  else
      trigger = (AWGHS_TRIGGER) getLWdFrmAP();
  if ( flag & AWGHS_START_LOOP )
  {
      loop = getWdFrmAP();
      replayTrigger = (AWGHS_TRIGGER) getWdFrmAP();  
  }
  else
  {
	  loop = 0;
      replayTrigger = AWGHS_TRIGGER_LIST;  
  }

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
  {
    if(flag & (AWGHS_SYNCREF|AWGHS_SYNCW))
    {
        if(flag & AWGHS_SYNCREF)
            line = 0;	//	evm_get_syncref_destination_line(syncref, AWGHS_RESOURCE(chan_list[x]));

        if(line < 1 || line > 8)
        {
            sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
            StiTraceForEnvision( buff, STITRACE_WRAPPER_AWGHS, STITRACE_STATUS_ERROR );
            return(EXTM_FAULT);
        }
        trigger = (AWGHS_TRIGGER)(line - 1 + (UINT)(AWGHS_TRIGGER_SYNC_1));
    }
    if ( awg.Trigger(awghs_chan_list[x].slot, awghs_chan_list[x].pin, trigger, loop, replayTrigger) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }
  return EXTM_PASS;  
}

int awghs_waveform_prescale ( void )
{
  getLWdFrmAP();               // Flag

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  ULONG length = getLWdFrmAP();
  void * data  = getVptrFrmAP();
  
  ULONG points   = length / sizeof (float);
  float * wdata = (float *) malloc (length);
      
  memcpy ( wdata, data, length );

  float gain = getFltFrmAP();
  float range = getFltFrmAP();
  float filter = getFltFrmAP();

  float * darr = (float *) malloc (points * num_chans * sizeof (float) );

  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
    if ( awg.CalAdjustWaveform (awghs_chan_list[x].slot, awghs_chan_list[x].pin, wdata, &(darr[x*points]),
				points, gain, range, filter ) == STISTATUS_ERROR )
    { 
      free(wdata);
      free(darr);
      return EXTM_FAULT;
    }
  add_pin_data ( darr, points * sizeof (float) );
  //free ( darr );
  free ( wdata );
  
  return EXTM_PASS;  
}

int awghs_pattern_unload ( void )      // AWGHS_OP_UNLOAD
{
  ULONG flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  if ( flag == TRUE )
  {
    for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
      if ( awg.UnloadAllWaveNames (awghs_chan_list[x].slot, awghs_chan_list[x].pin ) == STISTATUS_ERROR )
	return EXTM_FAULT;
  }
  else
  {
    char * name  = get_string();
    
    for ( unsigned int x = 0;  x < num_chans;  x++ )
      if ( awg.UnloadWaveName (awghs_map[chan_list[x]-1].slot, awghs_map[chan_list[x]-1].pin, name ) == STISTATUS_ERROR )
	return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int awghs_reset_list ( void )      // AWGHS_OP_RESETLIST
{
  ULONG flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  
  for ( unsigned int x = 0;  x < awghs_num_chans;  x++ )
     if ( awg.ResetList (awghs_chan_list[x].slot, awghs_chan_list[x].pin ) == STISTATUS_ERROR )
	return EXTM_FAULT;
 
  return EXTM_PASS;
}
