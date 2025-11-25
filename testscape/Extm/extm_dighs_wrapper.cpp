 /******************************************************************************
 *             Copyright 2002, StepTech Inc, Hopkinton, MA
 */

static const char sccsidname   [] = "%Z% \n%Z%DIGHS Wrapper - %M%\n";
static const char sccsidversion[] = "%Z%\tVersion: %I%\n";
static const char sccsiddate   [] = "%Z%\tLast Modified: %G%";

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

#include "dighs_ops.h"
 
#include "TraceMessage.h"
#include "SystemInit.h"

#include "DspHs/DigHs.h"
#include "DspHs/GDspHs.h"
#include "DspHs/DspHsIDriver.h"
#include "InitTester.h"

#define DIGHS_RESOURCE(chan)  (chan + DIGHS1 - 1)

#define STITRACE_WRAPPER_WDS STITRACE_WRAPPER_DIGHS

static DigHS wds;
unsigned short ExtmID = TM_EXTM_07;
PINMAP_STRUCT    extm_pinmap;

CHANNEL_MAP * wds_map = NULL;

unsigned short MaxWdsChannels;

unsigned short StartOpcode = WDS_FIRST_OPCODE;
unsigned short EndOpcode   = WDS_LAST_OPCODE;

static CHANNEL_MAP wds_chan_list[WDS_MAX_CHANS];
static int wds_num_chans;

static int  TranslatePinList ( )
{
  int k,x,p,slot,pin,scan;
	
  if(num_chans==0 || num_chans> MaxWdsChannels)
  {
    StiTraceForEnvision( "Channel list contains duplicate or no channels.\n", STITRACE_WRAPPER_WDS, STITRACE_STATUS_ERROR );
    return(EXTM_FAULT);
  }
	
  for (x = 0; x < MaxWdsChannels; x++)
  {
    wds_chan_list[x].slot = 0;
    wds_chan_list[x].pin = 0;
  }
	
  p = 0;
	
  for (x=0; x < num_chans; x++)
  {
    if(chan_list[x]==0 || chan_list[x]>MaxWdsChannels)
    {
      StiTraceForEnvision( "Invalid channel specified.\n", STITRACE_WRAPPER_WDS, STITRACE_STATUS_ERROR );
      return(EXTM_FAULT);
    }
		
    slot = wds_map[chan_list[x]-1].slot;
    pin  = wds_map[chan_list[x]-1].pin;
		
    if ( pin == 1 )
      scan = 2;
    else
      scan = 1;
		
    for (k = 0; k < p; k++)
    {
      if ( wds_chan_list[k].slot == slot && wds_chan_list[k].pin == scan )
      {
	wds_chan_list[k].pin = DIGHS_CHAN_DUAL;
	scan = 0;
	break;
      }
    }
		
    if ( scan )
    {
      wds_chan_list[p].slot = slot;
      wds_chan_list[p].pin = pin;
      p++;
    }
  }
	
  if ( p == 0 )
  {
    StiTraceForEnvision( "DIGHS TranslatePinList Internal Error.\n", STITRACE_WRAPPER_WDS, STITRACE_STATUS_ERROR );
    return (EXTM_FAULT);
  }
	
  wds_num_chans = p;
	
  return (EXTM_PASS);
}

static void CreateFullPinList ()
{
  int x, p = 0;
	
  for ( x = 0;  x < MaxWdsChannels;  x++ )	
  {
    wds_chan_list[x].slot = 0;
    wds_chan_list[x].pin = 0;
  }
	
  for ( x = 0;  x < MaxWdsChannels;  x += 2 )
  {
    int slot;
    slot = wds_map[x].slot;

    if ( !wds.IsDigHs(slot) )
      continue;

    wds_chan_list[p].slot = slot;
    wds_chan_list[p].pin = DIGHS_CHAN_DUAL;
    p++;
  }
	
  wds_num_chans = p;
	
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
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: dighs. freeing pinmap buf: %0*p\n", 2 + int(sizeof(WORD*)<<1), extm_pinmap.data);
        free((void *)extm_pinmap.data);
	extm_pinmap.data=NULL;
        }
}

bool extm_init_wrapper ( void )
{
  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_WDS, TM_EXTM_07 ) )
    return false;

  if ( ( MaxWdsChannels = LoadBoardList ( "dighs", &wds_map ) ) == 0 )
    return false;
  
  if ( MaxWdsChannels > WDS_MAX_CHANS )
  {
    StiTraceForEnvision ( "Invalid number of channels loaded for DIGHS boards.", STITRACE_WRAPPER_WDS, STITRACE_STATUS_ERROR);
    printf ( "Invalid number of channels loaded for DIGHS.\n" );
    return false;
  }
  
  extm_reset_wrapper();
  return true;
}

bool extm_reset_wrapper ( void )
{
  DigHS* dighs = (DigHS *)GetIDriverPointer(TH_SLOT_DIGHS);
  if (!dighs)
    return false;
  dighs->StoreChannelMap(wds_map, MaxWdsChannels, TH_SLOT_DIGHS); 

  ValidateDriver ( ExtmID );
  return true;
}

extern int wds_init ( void );                // WDS_OP_INIT
extern int wds_connect ( void );             // WDS_OP_CONNECT
extern int wds_disconnect ( void );          // WDS_OP_DISCONNECT
extern int wds_setrange ( void );            // WDS_OP_SETRANGE
extern int wds_setfilter ( void );           // WDS_OP_SETFILTER
extern int wds_setclock ( void );            // WDS_OP_SETCLOCK
extern int wds_selectclock ( void );         // WDS_OP_SELECTCLOCK
extern int wds_settimeout ( void );          // WDS_OP_SETTIMEOUT
extern int wds_measuresetup ( void );        // WDS_OP_MEASURESETUP
extern int wds_readbinary ( void );          // WDS_OP_READ_BINARY
extern int wds_readdata ( void );            // WDS_OP_READ_DATA
extern int wds_trigger ( void );             // WDS_OP_TRIGGER
extern int wds_set_reference ( void );       // WDS_OP_SETREF

extern int wds_marker_connect ( void );      // WDS_OP_MARKER_CONNECT
extern int wds_marker_disconnect ( void );   // WDS_OP_MARKER_DISCONNECT
extern int wds_marker_read ( void );         // WDS_OP_MARKER_READ
extern int wds_marker_enable ( void );       // WDS_OP_MARKER_ENABLE
extern int wds_marker_disable ( void );      // WDS_OP_MARKER_DISABLE
extern int wds_marker_clear ( void );        // WDS_OP_MARKER_CLEAR
extern int wds_tmu_connect ( void );        // WDS_OP_TMU_CONNECT
extern int wds_tmu_disconnect ( void );        // WDS_OP_TMU_DISCONNECT
extern int wds_checkcal ( void );        // WDS_OP_CHECKCAL


EXTM_FPTR extm_func[] = 
{ 
  wds_init,                // WDS_OP_INIT
  wds_connect,             // WDS_OP_CONNECT
  wds_disconnect,          // WDS_OP_DISCONNECT
  wds_setrange,            // WDS_OP_SETRANGE
  wds_setfilter,           // WDS_OP_SETFILTER
  wds_setclock,            // WDS_OP_SETCLOCK
  wds_selectclock,         // WDS_OP_SELECTCLOCK
  wds_settimeout,          // WDS_OP_SETTIMEOUT
  wds_measuresetup,        // WDS_OP_MEASURESETUP
  wds_readbinary,          // WDS_OP_READ_BINARY
  wds_readdata,            // WDS_OP_READ_DATA
  wds_trigger,             // WDS_OP_TRIGGER

  wds_marker_connect,      // WDS_OP_MARKER_CONNECT
  wds_marker_disconnect,   // WDS_OP_MARKER_DISCONNECT
  wds_marker_read,         // WDS_OP_MARKER_READ
  wds_marker_enable,       // WDS_OP_MARKER_ENABLE
  wds_marker_disable,      // WDS_OP_MARKER_DISABLE
  wds_marker_clear,        // WDS_OP_MARKER_CLEAR

  wds_set_reference,        // WDS_OP_SETREF
  wds_tmu_connect,			// WDS_OP_TMU_CONNECT
  wds_tmu_disconnect,		// WDS_OP_TMU_DISCONNECT
  wds_checkcal				// WDS_OP_CHECKCAL
};

/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   DIGHS drivers
 ***    
 **************************************************************************
 **************************************************************************
 */

int wds_init ( void )                // WDS_OP_INIT
{
  UINT flag = getLWdFrmAP();
  BOOL memflag = (BOOL) getLWdFrmAP();

  if ( flag & WDS_INIT_PERCHAN ) {
    if ( TranslatePinList() == EXTM_FAULT )
      return EXTM_FAULT;
  }
  else
    CreateFullPinList();

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.BoardInit(wds_chan_list[x].slot, memflag) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int wds_connect ( void )             // WDS_OP_CONNECT
{
  UINT flag = getLWdFrmAP();
  DIGHS_CONN_TYPE type = (DIGHS_CONN_TYPE) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.Connect(wds_chan_list[x].slot, wds_chan_list[x].pin, type, DIGHS_RANGE_NO_CHANGE, DIGHS_FILTER_NO_CHANGE) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int wds_disconnect ( void )          // WDS_OP_DISCONNECT
{
  UINT flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.Disconnect(wds_chan_list[x].slot, wds_chan_list[x].pin) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int wds_setrange ( void )            // WDS_OP_SETRANGE
{
  UINT flag = getLWdFrmAP();
  float range = getFltFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.SetRange(wds_chan_list[x].slot, wds_chan_list[x].pin, range) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int wds_setfilter ( void )           // WDS_OP_SETFILTER
{
  float   ffilter;  
  UINT flag = getLWdFrmAP();
  DIGHS_FILTER filter = (DIGHS_FILTER) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  if ( filter == DIGHS_FILTER_NO_CHANGE )
    ffilter = getFltFrmAP();


  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
  {
    if (filter == DIGHS_FILTER_NO_CHANGE)
	{
       if ( wds.SetFilter(wds_chan_list[x].slot, wds_chan_list[x].pin,(double) ffilter) == STISTATUS_ERROR )
          return EXTM_FAULT;
	}
	else
	{
       if ( wds.SetFilter(wds_chan_list[x].slot, wds_chan_list[x].pin, filter) == STISTATUS_ERROR )
          return EXTM_FAULT;
	}
  }

  return EXTM_PASS;
}

int wds_setclock ( void )            // WDS_OP_SETCLOCK
{
  UINT flag = getLWdFrmAP();
  double clock = getDblFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.SetClock(wds_chan_list[x].slot, DIGHS_CLKSEL_REF_DDS, clock) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int wds_selectclock ( void )         // WDS_OP_SELECTCLOCK
{
  UINT line;
  char buff[256];
  const char *syncref;
  DIGHS_CLKSEL clock;

  UINT flag = getLWdFrmAP();
  if(flag & DIGHS_SYNCREF)
      syncref = get_string();
  else if(flag &  DIGHS_SYNCW)
      line = getWdFrmAP();
  else 
      clock = (DIGHS_CLKSEL) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
  {
      if(flag & (DIGHS_SYNCREF|DIGHS_SYNCW))
      {
          if(flag & DIGHS_SYNCREF)
              line = 0;	//	evm_get_syncref_destination_line(syncref, DIGHS_RESOURCE(chan_list[x]));
          
          if(line < 1 || line > 8)
          {
              sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
              StiTraceForEnvision( buff, STITRACE_WRAPPER_DIGHS, STITRACE_STATUS_ERROR );
              return(EXTM_FAULT);
          }
          clock = (DIGHS_CLKSEL)(line - 1 + (UINT)(DIGHS_CLKSEL_REF_SYNC_1));
      }
      if ( wds.SelectClock(wds_chan_list[x].slot, clock) == STISTATUS_ERROR )
          return EXTM_FAULT;
  }
  return EXTM_PASS;
}

int wds_settimeout ( void )          // WDS_OP_SETTIMEOUT
{
  UINT flag = getLWdFrmAP();
  double timeout = getDblFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.SetTimeout(wds_chan_list[x].slot, wds_chan_list[x].pin, timeout) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

static ULONG numpoints = 0;

int wds_measuresetup ( void )        // WDS_OP_MEASURESETUP
{
  UINT line;
  char buff[256];
  const char *syncref;
  UINT flag = getLWdFrmAP();
  ULONG points = getLWdFrmAP();
  ULONG addr = getLWdFrmAP();
  DIGHS_TRIGGER trigger;
  
  if(flag & DIGHS_SYNCREF)
      syncref = get_string();
  else if(flag &  DIGHS_SYNCW)
      line = getWdFrmAP();
  else
      trigger = (DIGHS_TRIGGER) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
  {
    if(flag & (DIGHS_SYNCREF|DIGHS_SYNCW))
    {
        if(flag & DIGHS_SYNCREF)
            line = 0;	//	evm_get_syncref_destination_line(syncref, DIGHS_RESOURCE(chan_list[x]));

        if(line < 1 || line > 8)
        {
            sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
            StiTraceForEnvision( buff, STITRACE_WRAPPER_DIGHS, STITRACE_STATUS_ERROR );
            return(EXTM_FAULT);
        }
        trigger = (DIGHS_TRIGGER)(line - 1 + (UINT)(DIGHS_TRIGGER_SYNC_1));
    }  
    if ( wds.Start(wds_chan_list[x].slot, wds_chan_list[x].pin, addr, points, trigger, 
		   ( ( wds_chan_list[x].pin == DIGHS_CHAN_DUAL) ? TRUE : FALSE ) ) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }
  numpoints = points;

  return EXTM_PASS;
}

int wds_readbinary ( void )          // WDS_OP_READ_BINARY
{
  UINT flag = getLWdFrmAP();
  ULONG points = getLWdFrmAP();
  ULONG addr = getLWdFrmAP();
  BOOL timeout = getLWdFrmAP();
  BOOL overrange = getLWdFrmAP();
  USHORT * data;
  USHORT timeOutReturn=FALSE;
  USHORT overRangeReturn=FALSE;

  if ( points == 0xffff )
    points = numpoints;

  data = (USHORT *) malloc ( sizeof (USHORT) * num_chans * points );

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( wds.ReadBinaryData(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin, addr,points,&(data[x*points]) ) == STISTATUS_ERROR )
    {
      free ( data );
      return EXTM_FAULT;
    }
    else
      {
	timeOutReturn |= wds.GetTimeOutFlag(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin);
	overRangeReturn |= wds.GetOverRangeFlag(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin);
      }
  }

  add_pin_data (data, sizeof (USHORT) * points );

  if ( timeout )
    add_data_buffer (&timeOutReturn, sizeof (USHORT), false);

  if ( overrange )
    add_data_buffer (&overRangeReturn, sizeof (USHORT), false);

  return EXTM_PASS;
}

int wds_readdata ( void )            // WDS_OP_READ_DATA
{
  UINT flag = getLWdFrmAP();
  ULONG points = getLWdFrmAP();
  ULONG addr = getLWdFrmAP();
  BOOL timeout = getLWdFrmAP();
  BOOL overrange = getLWdFrmAP();
  USHORT timeOutReturn = FALSE;
  USHORT overRangeReturn = FALSE;
  float * data;
  STISTATUS  status;

  if ( points == 0xffff )
    points = numpoints;

  data = (float *) malloc ( sizeof (float) * num_chans * points );

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    status = wds.ReadWaveform(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin, addr, points, &(data[x*points]));
    if (status == STISTATUS_ERROR)
      {
	free(data);
	return EXTM_FAULT;
      }
    timeOutReturn |= wds.GetTimeOutFlag(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin);
    overRangeReturn |= wds.GetOverRangeFlag(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin);
  }

  add_pin_data (data, sizeof (float) * points );

  if ( timeout )
    add_data_buffer (&timeOutReturn, sizeof (USHORT), false);

  if ( overrange )
    add_data_buffer (&overRangeReturn, sizeof (USHORT), false);

  return EXTM_PASS;
}

int wds_trigger ( void )             // WDS_OP_TRIGGER
{
  UINT flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.Trigger(wds_chan_list[x].slot, wds_chan_list[x].pin) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}


int wds_marker_connect ( void )      // WDS_OP_MARKER_CONNECT
{
  UINT line;
  char buff[256];
  const char *syncref;

  UINT flag = getLWdFrmAP();
  if(flag & DIGHS_SYNCREF)
      syncref = get_string();
  else if(flag & DIGHS_SYNCW) 
      line = getWdFrmAP();
  else
      line = getLWdFrmAP() + 1;

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
  {
    if(flag & DIGHS_SYNCREF)
        line = 0;	//	evm_get_syncref_source_line(syncref, DIGHS_RESOURCE(chan_list[x]));
    if(line < 1 || line > 8)
    {
        sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
        StiTraceForEnvision( buff, STITRACE_WRAPPER_DIGHS, STITRACE_STATUS_ERROR );
        return(EXTM_FAULT);
    }
    if ( wds.SyncBusMasterEnable(wds_chan_list[x].slot, wds_chan_list[x].pin, (SYNCBUS_LINE)(line-1), DIGHS_MEAS_COMPLETE) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }
  return EXTM_PASS;
}

int wds_marker_disconnect ( void )   // WDS_OP_MARKER_DISCONNECT
{
  UINT line;
  char buff[256];
  const char *syncref;
  UINT flag = getLWdFrmAP();
  
  if(flag & DIGHS_SYNCREF)
      syncref = get_string();
  else if(flag & DIGHS_SYNCW) 
      line = getWdFrmAP();
  else
      line = getLWdFrmAP() + 1;

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
  {
    if(flag & DIGHS_SYNCREF)
        line = 0;	//	evm_get_syncref_source_line(syncref, DIGHS_RESOURCE(chan_list[x]));
    if(line < 1 || line > 8)
    {
        sprintf(buff, "Invalid syncbus line specified: %d.\n",line);
        StiTraceForEnvision( buff, STITRACE_WRAPPER_DIGHS, STITRACE_STATUS_ERROR );
        return(EXTM_FAULT);
    }
    if ( wds.SyncBusMasterDisable(wds_chan_list[x].slot, (SYNCBUS_LINE)(line-1), DIGHS_MEAS_COMPLETE) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }
  return EXTM_PASS;
}

int wds_marker_read ( void )         // WDS_OP_MARKER_READ
{
  UINT flag = getLWdFrmAP();
  USHORT points = getLWdFrmAP();
  USHORT addr = getLWdFrmAP();
  BOOL timeout = getLWdFrmAP();
  USHORT * data;

  USHORT rtv = FALSE;

  data = (USHORT *) malloc ( sizeof (USHORT) * num_chans * points );

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( wds.ReadMarker(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin, addr, points, &(data[x*points]) ) == STISTATUS_ERROR )
    {
      free ( data );
      return EXTM_FAULT;
    }
  }

  add_pin_data (data, sizeof (USHORT) * points );

  if ( timeout )
    add_data_buffer (&rtv, sizeof (USHORT), false);

  return EXTM_PASS;
}

int wds_marker_enable ( void )       // WDS_OP_MARKER_ENABLE
{
  UINT flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.EnableMarker(wds_chan_list[x].slot, wds_chan_list[x].pin) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int wds_marker_disable ( void )      // WDS_OP_MARKER_DISABLE
{
  UINT flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
    if ( wds.DisableMarker(wds_chan_list[x].slot, wds_chan_list[x].pin) == STISTATUS_ERROR )
      return EXTM_FAULT;

  return EXTM_PASS;
}

int wds_marker_clear ( void )        // WDS_OP_MARKER_CLEAR
{
  UINT flag = getLWdFrmAP();
  USHORT points = getLWdFrmAP();
  USHORT addr = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( wds.ClearMarker(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin, addr, points) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int wds_set_reference ( void )
{
  getLWdFrmAP();                 // Flag
  DIGHS_OFFSET_TYPE ref = (DIGHS_OFFSET_TYPE) getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( wds.SetOffsetReference(wds_map[chan_list[x]-1].slot, wds_map[chan_list[x]-1].pin, ref) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int wds_tmu_connect ( void )          // WDS_OP_TMU_CONNECT
{
  UINT flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
  {
    if ( wds_chan_list[x].pin == DIGHS_CHAN_DUAL )
    {
      StiTraceForEnvision( "Unable to connect TMU to two channels on the same board.\n", STITRACE_WRAPPER_WDS, STITRACE_STATUS_ERROR );
      return (EXTM_FAULT);
    }
  
    if ( wds.TmuConnect(wds_chan_list[x].slot, wds_chan_list[x].pin) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int wds_tmu_disconnect ( void )       // WDS_OP_TMU_DISCONNECT
{
  UINT flag = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

  for ( unsigned int x = 0;  x < wds_num_chans;  x++ )
  {
    if ( wds_chan_list[x].pin == DIGHS_CHAN_DUAL )
    {
      StiTraceForEnvision( "Only one channel per board can be connected to TMU.\n", STITRACE_WRAPPER_WDS, STITRACE_STATUS_DEBUG );
      return (EXTM_FAULT);
    }
  
    if ( wds.TmuDisconnect(wds_chan_list[x].slot) == STISTATUS_ERROR )
      return EXTM_FAULT;
  }

  return EXTM_PASS;
}

int wds_checkcal ( void )
{
    UINT flag, x ,slot;
	USHORT status;
	CCV_STATE ccv;

    flag       = getLWdFrmAP();

  if ( TranslatePinList() == EXTM_FAULT )
    return EXTM_FAULT;

	status = TRUE;

   for (x=0; x<wds_num_chans; x++)
    {
        slot = wds_chan_list[x].slot;
		ccv = wds.GetCalibrationState (slot);
		if (ccv!=CCV_PASSED)
			status=FALSE;
	}
   add_data_buffer (&status, sizeof (USHORT), false);
   return(EXTM_PASS);
}

