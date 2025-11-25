/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 */

static const char sccsidname   [] = "@(#) \n@@(#)DSP Wrapper - extm_dsp_wrapper.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.2\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 03/07/02\n@(#) ";

#include <stdlib.h>
#include <stdio.h>

#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <math.h>

#include "extm_opcodes.h"
#include "extm_tm_types.h"

#include "sti.h"
#include "dsp_ops.h"
#include "MSVSDefs.h"
#include "./extm_wrappers.h"
#include "extm_dsp_wrapper.h"
#include "dsp.h"
#include "extm_common.h"

#include "Dsp/AwgIDriver.h"
#include "Dsp/DigIDriver.h"
#include "Dsp/Awg.h"
#include "Dsp/Dig.h"

#include "TraceMessage.h"
#include "SystemInit.h"
#include "InitTester.h"

#include "tester_resource.h"

#define DEBUG_CODE( c ) c

#define SLOT (dsp_chan_list[x].slot)
#define PIN  (dsp_chan_list[x].pin)
#define CHAN (dsp_chan_list[x].pin - 1)

static unsigned short instrument;
static      Awg awg;
static      Dig dig;

EXTM_FPTR extm_func[] = 
{ 
  initialize_dig,        /* DIG_OP_INIT */
  connect_dig,           /* DIG_OP_CONNECT */
  disconnect_dig,        /* DIG_OP_DISCONN */
  setrange_dig,          /* DIG_OP_SETRANGE */
  setclock_dig,          /* DIG_OP_SETCLOCK */
  setpclock_dig,         /* DIG_OP_SETPCLOCK */
  settimeout_dig,        /* DIG_OP_SETTIMEOUT */
  trigger_dig,           /* DIG_OP_GENTRIGGER */
  measure_dig,           /* DIG_OP_MEASURE */
  readwave_dig,          /* DIG_OP_READWAVE */
  readmarker_dig,        /* DIG_OP_READMARKER */
  enablemarker_dig,      /* DIG_OP_ENABLEMARKER */
  disablemarker_dig,     /* DIG_OP_DISABLEMARKER */
  debug_dsp,             /* DSP_OP_DEBUG */
  checkcal_dig,          /* DIG_OP_CHECKCAL */

  connect_awg,       /* AWG_OP_CONNECT */
  disconnect_awg,    /* AWG_OP_DISCONN */
  setfs_awg,         /* AWG_OP_SETFS */
  setdcoutput_awg,   /* AWG_OP_SETDCOUTPUT */
  setclock_awg,      /* AWG_OP_SETCLOCK */
  setpclock_awg,     /* AWG_OP_SETPCLOCK */
  setmarker_awg,     /* AWG_OP_SETMARKER */
  trigger_awg,       /* AWG_OP_GENTRIGGER */
  readmarker_awg,    /* AWG_OP_READMARKER */
  loaddata_awg,      /* AWG_OP_LOADWAVE */
  loadmarker_awg,    /* AWG_OP_LOADMARKER */
  start_awg,         /* AWG_OP_START */
  stop_awg,          /* AWG_OP_STOP */
  clearmarker_awg,   /* AWG_OP_CLEARMARKER */
  enablemarker_awg,  /* AWG_OP_ENABLEMARKER */
  disablemarker_awg, /* AWG_OP_DISABLEMARKER */
  wait_awg,          /* AWG_OP_WAIT */
  initialize_awg,    /* AWG_OP_INIT */
  sync_connect_awg,  /* AWG_OP_SYNCCONN */
  sync_disconnect_awg,/* AWG_OP_SYNCDISCONN */
  checkcal_awg       /*DIG_OP_CHECKCAL*/
};

unsigned short StartOpcode = DSP_FIRST_OPCODE;
unsigned short EndOpcode   = DSP_LAST_OPCODE;

unsigned short ExtmID = TM_EXTM_02;
PINMAP_STRUCT    extm_pinmap;

//EXTM_BUFF * dsp_data_buff = NULL ;

//unsigned long * dsp_abort_flag=NULL;

/* indexed by Cadence Channel number to get slot and pin*/
//  DSP_MAP dig_map[DSP_MAX_CHANS] =
//  {
//    {6,1,FALSE}, {6,2,FALSE},
//    {14,1,FALSE},{14,2,FALSE},
//    {7,1,FALSE}, {7,2,FALSE},
//    {15,1,FALSE},{15,2,FALSE},
//    {8,1,FALSE}, {8,2,FALSE},
//    {16,1,FALSE},{16,2,FALSE}
//  };

//  DSP_MAP awg_map[DSP_MAX_CHANS] =
//  {
//    {16,1,FALSE},{16,2,FALSE},
//    {8,1,FALSE}, {8,2,FALSE},
//    {15,1,FALSE},{15,2,FALSE},
//    {7,1,FALSE}, {7,2,FALSE},
//    {14,1,FALSE},{14,2,FALSE},
//    {6,1,FALSE}, {6,2,FALSE}
//  };

CHANNEL_MAP * dig_map;
CHANNEL_MAP * awg_map;

unsigned short MaxDigChannels;
unsigned short MaxAwgChannels;

/*
StiTraceForEnvision("msg",STITRACE_WRAPPER_AWG,STITRACE_STATUS_DEBUG);
*/

void extm_activate_head(unsigned short head)
{
  //Stub for now until we figure out what we need to do 
  // to activate/deactivate a head
    
  //    char buf[80];
  //    sprintf(buf,"Activate head=%x\n",head);
  //    StiTraceForEnvision(buf,STITRACE_WRAPPER_AWG,STITRACE_STATUS_DEBUG); //DSP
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
  StiTraceForEnvision("Got DSP Reinitialize cookie\n",STITRACE_WRAPPER_AWG,STITRACE_STATUS_DEBUG); //DSP
    /* free existing data buffer, if any */
    if (extm_pinmap.data)
        {
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: dsp. freeing pinmap buf: %0*p\n", 2 + int(sizeof(WORD*)<<1), extm_pinmap.data);
        free((void *)extm_pinmap.data);
    extm_pinmap.data=NULL;
        }
}

bool extm_reset_wrapper ( void )
{
  Dig* digPtr = (Dig*) GetIDriverPointer (TH_SLOT_DIG);
  if (digPtr)
    digPtr->StoreChannelMap (dig_map, MaxDigChannels, TH_SLOT_DIG);
  Awg* awgPtr = (Awg*) GetIDriverPointer (TH_SLOT_AWG);
  if (awgPtr)
    awgPtr->StoreChannelMap (awg_map, MaxAwgChannels, TH_SLOT_AWG);
  ValidateDriver ( ExtmID );
  return true;
}    


bool extm_init_wrapper ( void )
{
  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_DSP, TM_EXTM_02 ) )
    return false;

  if ( ( MaxDigChannels = LoadBoardList ( "dig", &dig_map ) ) == 0 )
    return false;
  
  if ( MaxDigChannels > DSP_MAX_CHANS )
  {
    StiTraceForEnvision ( "Invalid number of channels loaded for Digitizer.", STITRACE_WRAPPER_DIG, STITRACE_STATUS_ERROR);
    printf ( "Invalid number of channels loaded for DIG.\n" );
    return false;
  }

  if ( ( MaxAwgChannels = LoadBoardList ( "awg", &awg_map ) ) == 0 )
    return false;

  if ( MaxAwgChannels > DSP_MAX_CHANS )
  {
    StiTraceForEnvision ( "Invalid number of channels loaded for AWG.", STITRACE_WRAPPER_AWG, STITRACE_STATUS_ERROR);
    printf ( "Invalid number of channels loaded for AWG.\n" );
    return false;
  }

  extm_reset_wrapper ();
  return true;
}


struct DSP_PINLIST
{
  int slot;
  int pin;
};

static struct DSP_PINLIST dsp_chan_list[DSP_MAX_CHANS];
static int dsp_num_chans;

#define MAXDSPCHANNELS(type) (((type)==DSP_DIG)?MaxDigChannels:MaxAwgChannels)

static int  TranslatePinList ( int type )
{
    int k,x,p,slot,pin,scan;
    
    if(num_chans==0 || num_chans> MAXDSPCHANNELS(type))
        return(EXTM_FAULT);
    
    for (x = 0; x < MAXDSPCHANNELS(type); x++)
    {
        dsp_chan_list[x].slot = 0;
        dsp_chan_list[x].pin = 0;
    }
    
    p = 0;
    
    for (x=0; x < num_chans; x++)
    {
        if(chan_list[x]==0 || chan_list[x]>MAXDSPCHANNELS(type))
        {
            StiTraceForEnvision( "Invalid channel specified.\n",STITRACE_WRAPPER_AWG,STITRACE_STATUS_ERROR ); //DSP
            return(EXTM_FAULT);
        }
        
        if ( type == DSP_DIG )
        {
            slot = dig_map[chan_list[x]-1].slot;
            pin  = dig_map[chan_list[x]-1].pin;
        }
        else
        {
            slot = awg_map[chan_list[x]-1].slot;
            pin  = awg_map[chan_list[x]-1].pin;
        }
        
        
        if ( !awg.GetBoard(slot)  &&  !dig.GetBoard(slot) ) {
            StiTraceForEnvision( "Invalid channel specified.\n", STITRACE_WRAPPER_AWG, STITRACE_STATUS_ERROR );
            return EXTM_FAULT;
        }
        /*
        if ( (AllowNotCalibratedSystem!=1) && (type == DSP_DIG) && (dig.GetCalibrationState(slot)!=CCV_PASSED) )  
        {
            char buffer[80];
            sprintf(buffer, "DIG channel %d not calibrated. Continue?",chan_list[x]); 
            if ( AllowNotCalibratedSystem==0 || (AllowNotCalibratedSystem==-1 && PromptBox(buffer) == PBR_NO))
            {
                sprintf(buffer, "DIG channel %d not calibrated",chan_list[x]); 
                StiTraceForEnvision (buffer , STITRACE_WRAPPER_AWG, STITRACE_STATUS_ERROR);
                return EXTM_FAULT;
            }       
        }

        if ( (AllowNotCalibratedSystem!=1) && (type == DSP_AWG) && (awg.GetCalibrationState(slot)!=CCV_PASSED) )  
        {
            char buffer[80];
            sprintf(buffer, "AWG channel %d not calibrated. Continue?",chan_list[x]); 
            if ( AllowNotCalibratedSystem==0 || (AllowNotCalibratedSystem==-1 && PromptBox(buffer) == PBR_NO))
            {
                sprintf(buffer, "AWG channel %d not calibrated",chan_list[x]); 
                StiTraceForEnvision (buffer , STITRACE_WRAPPER_AWG, STITRACE_STATUS_ERROR);
                return EXTM_FAULT;
            }       
        }
        */
        if ( pin == 1 )
            scan = 2;
        else
            scan = 1;
        
        for (k = 0; k < p; k++)
        {
            if ( dsp_chan_list[k].slot == slot && dsp_chan_list[k].pin == scan )
            {
                dsp_chan_list[k].pin = DSP_DUAL_CHAN;
                scan = 0;
                break;
            }
        }
        
        if ( scan )
        {
            dsp_chan_list[p].slot = slot;
            dsp_chan_list[p].pin = pin;
            p++;
        }
    }
    
    if ( p == 0 )
        return (EXTM_FAULT);
    
    dsp_num_chans = p;
    
    return (EXTM_PASS);
}

static void CreateFullPinList ( int type )
{
    int x, p = 0;
    
    for ( x = 0;  x < MAXDSPCHANNELS(type);  x++ )  {
        dsp_chan_list[x].slot = 0;
        dsp_chan_list[x].pin = 0;
    }
    
    for ( x = 0;  x < MAXDSPCHANNELS(type);  x += 2 ) {
        int slot;

        if ( type == DSP_DIG ) {

            slot = dig_map[x].slot;

            if ( !dig.GetBoard(slot) )
                continue;

        } else {
            slot = awg_map[x].slot;
            
            if ( !awg.GetBoard(slot) )
                continue;
        }
        
        dsp_chan_list[p].slot = slot;
        dsp_chan_list[p].pin = DSP_DUAL_CHAN;
        p++;
    }
    
    dsp_num_chans = p;
    
    return;
}

/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   DIG drivers
 ***    
 **************************************************************************
 **************************************************************************
 */
int debug_dsp(void)
{
    UINT flag;
    
    // instrument = getWdFrmAP();
    flag       = getLWdFrmAP();
    
    if (flag & DSP_DEBUG_ON)
      EnableStepBusTraceMessages(STITRACE_ALL);
    else
      DisableStepBusTraceMessages();

    return(EXTM_PASS);
}



int initialize_dig(void)
{
    UINT flag = getLWdFrmAP();
    bool memflag = false;

    if ( flag & DIG_INIT_PERCHAN ) {
        if ( TranslatePinList(DSP_DIG) == EXTM_FAULT )
            return EXTM_FAULT;
    }
    else
        CreateFullPinList( DSP_DIG );

    if ( flag & DIG_INIT_MEMORY )
        memflag = true;

    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ )
        if ( dig.BoardInit(dsp_chan_list[x].slot, memflag) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}


int connect_dig(void)
{
    UINT x, slot, pin, flag;
    DIG_CONNECTIONTYPE connect;
    DIG_FILTERTYPE     filter = DIG_FILTER_NO_CHANGE;
    DIG_RANGETYPE      range = DIG_RANGE_NO_CHANGE;
    DIG_COUPLERTYPE    coupled = DIG_AC_COUPLED;
    DIG_IMPEDTYPE      imped = DIG_IMPED_HIGH;
    STISTATUS code;
    
    if ( TranslatePinList (DSP_DIG) == EXTM_FAULT )
        return EXTM_FAULT;
    
    flag       = getLWdFrmAP();
    
    switch ( flag & 0x7 ) {
    case DIG_CONN_SINGLE_PLUS:
        if (flag & DIG_CONN_ANALOG_BUS)
            connect = DIG_ABUS_SINGLE_ENDED_POS;
                else if(flag & DIG_CONN_CAL_BUS)
                        connect = DIG_CALBUS_SINGLE_ENDED_POS;
                else
            connect = DIG_SINGLE_ENDED_POS;
        break;
        
    case DIG_CONN_SINGLE_MINUS:
        if (flag & DIG_CONN_ANALOG_BUS)
            connect = DIG_ABUS_SINGLE_ENDED_NEG;
                else if(flag & DIG_CONN_CAL_BUS)
            connect = DIG_CALBUS_SINGLE_ENDED_NEG;
        else
            connect = DIG_SINGLE_ENDED_NEG;
        break;
        
    case DIG_CONN_BALANCED:
        if (flag & DIG_CONN_ANALOG_BUS)
            connect = DIG_ABUS_DIFFERENTIAL;
                else if(flag & DIG_CONN_CAL_BUS)
            connect = DIG_CALBUS_DIFFERENTIAL;
        else
            connect = DIG_DIFFERENTIAL;
        break;
        
    case DIG_CONN_COAX1:
        connect = DIG_AUX_J1;
        break;
        
    case DIG_CONN_COAX2:
        connect = DIG_AUX_J2;
        break;
        
    default:
        StiTraceForEnvision("CONNECT DIG - unknown connection type.\n",STITRACE_WRAPPER_DIG,STITRACE_STATUS_ERROR);
        return (EXTM_FAULT);
    }
    
    if ( flag & 0x4 ) 
    {
    if ( flag & DIG_CONN_DC )
       coupled = DIG_DC_COUPLED;
    }
        
    if (flag & DIG_CONN_50OHM)
       imped = DIG_50OHM;
    
    
    for ( x = 0;  x < dsp_num_chans;  x++ ) 
    {
    code = dig.Connect ( SLOT, PIN, connect, filter, range, coupled, imped );
                
        if ( code == STISTATUS_ERROR )
            return EXTM_FAULT;
    }
    
    return EXTM_PASS;
}

int disconnect_dig (void)
{
    if ( TranslatePinList(DSP_DIG) == EXTM_FAULT )
        return EXTM_FAULT;

    UINT flag = getLWdFrmAP();

    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ ) {

        int slot = dsp_chan_list[x].slot,
            pin  = dsp_chan_list[x].pin;

        if ( dig.Disconnect(slot, pin) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }

    return EXTM_PASS;
}


int setrange_dig(void)
{
    UINT x, slot, pin, flag;
    DIG_RANGETYPE range = DIG_RANGE_4V;
    float frange;
    STISTATUS code;
    
    if ( TranslatePinList (DSP_DIG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();
    frange     = getFltFrmAP();
    
    DIG_FILTERTYPE filter = (DIG_FILTERTYPE) getLWdFrmAP();

    for (x=0; x < dsp_num_chans; x++)
    {
    code = dig.SetRange ( dsp_chan_list[x].slot, dsp_chan_list[x].pin, dig.RangeLiteral(frange), filter );

        if(code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int setclock_dig(void)
{
    UINT x;
    DSP_CLOCKSELECT clock;
    const char* syncref;
    
    if ( TranslatePinList(DSP_DIG) == EXTM_FAULT )
        return EXTM_FAULT;
    
    UINT flag = getLWdFrmAP();
    
    if ( flag & DSP_TRIGGER_CHANNEL ) {
      if (flag & DSP_TRIGGER_WORD)
        clock = (DSP_CLOCKSELECT)(DSP_CLOCK_SYNC_1 + getWdFrmAP() - 1);
      else  if (flag & DSP_TRIGGER_STRING)
        syncref = get_string();
      else
        clock = (DSP_CLOCKSELECT) ( ( (flag & DSP_TRIGGER_MASK) >> 4 ) + DSP_CLOCK_SYNC_1 );

      for (x=0; x < dsp_num_chans; x++)
      {
        if (flag & DSP_TRIGGER_STRING)
          clock = (DSP_CLOCKSELECT)(DSP_CLOCK_SYNC_1 + 0);	//	evm_get_syncref_destination_line(syncref, DIG1 + chan_list[x] - 1) - 1);
        if ( dig.SelectClock(SLOT, PIN, clock) == STISTATUS_ERROR )
            return EXTM_FAULT;
      }
    } else {
        double freq = getDblFrmAP();    
        
        for (x=0; x < dsp_num_chans; x++) {

            if ( dsp_chan_list[x].pin == 2 )
                clock = DSP_CLOCK_B;
            else
                clock = DSP_CLOCK_A;
            
            if ( dig.SetClock(dsp_chan_list[x].slot, dsp_chan_list[x].pin, clock, freq) == STISTATUS_ERROR )
                return EXTM_FAULT;
            
            if ( dig.SelectClock(dsp_chan_list[x].slot, dsp_chan_list[x].pin, clock) == STISTATUS_ERROR )
                return EXTM_FAULT;
        }
    }
    
    return EXTM_PASS;
}

int setpclock_dig(void)
{
    
    if ( TranslatePinList(DSP_DIG) == EXTM_FAULT )
        return EXTM_FAULT;

    double pclock;
    DIG_PCLOCKMODE mode;
    UINT flag = getLWdFrmAP();

    if ( flag & DIG_SETPCLOCK_OFF ) {
        mode = DIG_PCLOCK_OFF;
        pclock = 0.0;
    } else {
        pclock = getDblFrmAP();
        
        if ( flag & DIG_SETPCLOCK_MODESINE )
            mode = DIG_PCLOCK_SINE;
        else
            mode = DIG_PCLOCK_SQUARE;
    }

    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ )
        if ( dig.SetPClock( dsp_chan_list[x].slot, dsp_chan_list[x].pin, pclock, mode ) == STISTATUS_ERROR )
            return EXTM_FAULT;
        
    return EXTM_PASS;
}

// JACK: Needs verify


int measure_dig(void)
{
    UINT x, p, flag, slot, pin;
    STISTATUS code;
    DIG_TRIGGERSRC trigger;
    ULONG points, address;
    BOOL readback = TRUE;
    USHORT * wdata = (USHORT *)0;
    float * fdata  = (float  *)0;
    USHORT timeout = FALSE, overrange = 0; 
    ULONG buff_size;
    char* syncref;
    
    
    if ( TranslatePinList (DSP_DIG) == EXTM_FAULT )
        return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();    
    points     = getLWdFrmAP();
    
    if (flag & DIG_MEASURE_MEMADR) {
      readback = FALSE;
      address  = getLWdFrmAP();
    } else if ( flag & DIG_MEASURE_WARR ) {
      buff_size = sizeof(USHORT) * points;
      wdata = (USHORT *) malloc ( buff_size * num_chans );
      address = 0;
    } else {
      address = 0;
      buff_size = sizeof(float) * points;
      fdata = (float *) malloc ( buff_size * num_chans );
    }
    
    if ( flag & DIG_MEASURE_SWTRIGGER )
      trigger = DIG_TRIGGER_SW;
    else if ( flag & DSP_TRIGGER_CHANNEL ) {
      if (flag & DSP_TRIGGER_WORD)
        trigger = (DIG_TRIGGERSRC)(DIG_TRIGGER_SYNC_1 + getWdFrmAP() - 1);
      else  if (flag & DSP_TRIGGER_STRING)
        syncref = get_string();
      else
        trigger = (DIG_TRIGGERSRC) (DIG_TRIGGER_SYNC_1 + ((flag & DSP_TRIGGER_MASK) >> 4) );
    } else
      trigger = DIG_TRIGGER_CPU;
    
    if ( readback && ( trigger == DIG_TRIGGER_SW ) ) {
      // We should never get here as long as syntax works ok.
      StiTraceForEnvision("Software trigger found where read expected.\n",STITRACE_WRAPPER_DIG,STITRACE_STATUS_ERROR);  
        if ( fdata ) free ( fdata );
        else if ( wdata ) free ( wdata );
      return (EXTM_FAULT);
    }
    
    for ( x = 0;  x < dsp_num_chans;  x++ )
    {
        if (flag & DSP_TRIGGER_STRING)
          trigger = (DIG_TRIGGERSRC)(DIG_TRIGGER_SYNC_1 + 0);	//	evm_get_syncref_destination_line(syncref, DIG1 + chan_list[x] - 1) - 1);
        if ( dig.Start(SLOT, PIN, address, points, trigger) == STISTATUS_ERROR ) {
            if ( fdata ) free ( fdata );
            else if ( wdata ) free ( wdata );
            return EXTM_FAULT;
    }
      }
        
    if ( readback ) {
        for (x=0; x < num_chans; x++) {
    slot = dig_map[chan_list[x]-1].slot;
    pin  = dig_map[chan_list[x]-1].pin;
                
    if ( flag & DIG_MEASURE_WARR )
      code = dig.ReadData ( slot, pin, address, points, &(wdata[(x*points)]) );
    else
      code = dig.ReadWaveform ( slot, pin, address, points, &(fdata[(x*points)]) );
                
    if(code==STISTATUS_ERROR)
      timeout = TRUE;
    else if(code==STISTATUS_WARNING)
      overrange = TRUE;             
      }
            
      if ( flag & DIG_MEASURE_WARR )
    add_pin_data ( wdata, buff_size );
      else
    add_pin_data ( fdata, buff_size );

    if ( flag & DIG_MEASURE_TIMEOUT )
      add_data_buffer ( &timeout, sizeof (USHORT), false );
        
    if ( flag & DIG_MEASURE_OVERRANGE )
      add_data_buffer ( &overrange, sizeof (USHORT), false );
    }

    return(EXTM_PASS);
}


int settimeout_dig ( void )
{
    
  if ( TranslatePinList(DSP_DIG) == EXTM_FAULT )
    return EXTM_FAULT;
    
  UINT flag     = getLWdFrmAP();
  float timeout = getFltFrmAP();
    
  for ( UINT x = 0;  x < dsp_num_chans;  x++ )
    if ( dig.SetTimeout(dsp_chan_list[x].slot, dsp_chan_list[x].pin, (double) timeout) == STISTATUS_ERROR )
      return EXTM_FAULT;
  
  return EXTM_PASS;
}


int readwave_dig (void)
{
  UINT x, slot, pin, flag;
  STISTATUS code;
  ULONG points, address;
  BOOL readback = TRUE;
  USHORT * wdata = (USHORT *)0;
  float * fdata  = (float  *)0;
  USHORT timeout = 0, overrange = 0; 
  
  if(num_chans==0 || num_chans>MAXDSPCHANNELS(DSP_DIG))
  {
    StiTraceForEnvision("Invalid number of channels or duplicate channels.\n",STITRACE_WRAPPER_DIG,STITRACE_STATUS_ERROR);  
    return(EXTM_FAULT);
  }

  flag       = getLWdFrmAP();
  
  points = getLWdFrmAP();

  address = getLWdFrmAP();

  if ( flag & DIG_READWAVE_FARR)
    fdata = (float *) malloc ( sizeof(float) * num_chans * points );
  else
    wdata = (USHORT *) malloc ( sizeof(USHORT) * num_chans * points );

  for (x=0; x < num_chans; x++)
  {
    if(chan_list[x]==0 || chan_list[x]>MAXDSPCHANNELS(DSP_DIG))
    {
      StiTraceForEnvision("Invalid channel.\n",STITRACE_WRAPPER_DIG,STITRACE_STATUS_ERROR);
      if ( fdata ) free ( fdata ); else if ( wdata ) free ( wdata );
      return(EXTM_FAULT);
    }
    
    slot = dig_map[chan_list[x]-1].slot;
    pin  = dig_map[chan_list[x]-1].pin;

    if ( flag & DIG_READWAVE_FARR)
      code = dig.ReadWaveform ( slot, pin, address, points, &(fdata[x*points]) );
    else
      code = dig.ReadData ( slot, pin, address, points, &(wdata[x*points]) );

    if(code==STISTATUS_ERROR)
      timeout = TRUE;
    else if ( code == STISTATUS_WARNING )
      overrange = TRUE;
  }

  if ( flag & DIG_READWAVE_FARR)
    add_pin_data ( fdata, sizeof(float) * points );
  else
    add_pin_data ( wdata, sizeof(USHORT) * points );

  if ( flag & DIG_READWAVE_TIMEOUT )
    add_data_buffer ( &timeout, sizeof (USHORT), false );
  
  if ( flag & DIG_READWAVE_OVERRANGE )
    add_data_buffer ( &overrange, sizeof (USHORT), false );
  
  return(EXTM_PASS);
}


int trigger_dig(void)
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    
    if ( TranslatePinList (DSP_DIG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();

    for (x=0; x < dsp_num_chans; x++)
    {
    code = dig.Trigger(SLOT, PIN);

        if(code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int readmarker_dig ( void )
{
  if ( num_chans == 0 || num_chans > MAXDSPCHANNELS(DSP_DIG) )
  {
    StiTraceForEnvision("Invalid number of channels or duplicate channels.\n",STITRACE_WRAPPER_DIG,STITRACE_STATUS_ERROR);  
    return EXTM_FAULT;
  }

  UINT flag = getLWdFrmAP();
  DSP_MARKERTYPE marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);
  ULONG points = getLWdFrmAP(), 
    start = getLWdFrmAP();
  USHORT *marker1 = (USHORT*)malloc( sizeof(USHORT) * num_chans * points );

  for ( unsigned int x = 0;  x < num_chans;  x++ )
  {
    if ( chan_list[x] == 0 || chan_list[x] > MAXDSPCHANNELS(DSP_DIG) )
    {
      StiTraceForEnvision("Invalid channel.\n",STITRACE_WRAPPER_DIG,STITRACE_STATUS_ERROR);
      free ( marker1 );
      return EXTM_FAULT;
    }
        
    UINT    slot = dig_map[chan_list[x]-1].slot,
      pin  = dig_map[chan_list[x]-1].pin;
        
    if ( dig.ReadMarker(slot, pin, start, points, marker, &(marker1[x*points]), NULL) == STISTATUS_ERROR )
    {
      free (marker1);
      return EXTM_FAULT;
    }
  }

  add_pin_data( marker1, sizeof (USHORT) * points );

  if ( flag & DIG_READMARKER_TIMEOUT ) {
    USHORT timeout = 0; 
    add_data_buffer ( &timeout, sizeof (USHORT), false );
  }

  return EXTM_PASS;
}

int enablemarker_dig( void )
{
    if ( TranslatePinList(DSP_DIG) == EXTM_FAULT )
        return EXTM_FAULT;
    
    UINT flag = getLWdFrmAP();
    DSP_MARKERTYPE marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);
    
    for ( UINT x = 0;  x < dsp_num_chans;  x++ )
        if ( dig.EnableMarker(SLOT, PIN, marker) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}

int disablemarker_dig ( void )
{
    if ( TranslatePinList(DSP_DIG) == EXTM_FAULT )
        return EXTM_FAULT;
    
    UINT flag = getLWdFrmAP();
    DSP_MARKERTYPE marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);
    
    for ( UINT x = 0;  x < dsp_num_chans;  x++ )
        if ( dig.DisableMarker(SLOT, PIN, marker) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}

/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   AWG drivers
 ***    
 **************************************************************************
 **************************************************************************
 */

int loaddata_awg ( void )
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    void * data;
    float * fdata;
    USHORT * wdata;
    ULONG addr;
    ULONG points;
    ULONG length;
    
    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();

    length     = getLWdFrmAP();
    data       = getVptrFrmAP();
    addr       = getLWdFrmAP();
    
    if ( flag & AWG_LOADWAVE_FARR )
    {
      points   = length / sizeof (float);
      fdata    = (float *) malloc (length);
      memcpy ( fdata, data, length );
    }
    else
    {
      points   = length / sizeof (USHORT);
      wdata    = (USHORT *) malloc (length);
      memcpy ( wdata, data, length );
    }      

    for (x=0; x < dsp_num_chans; x++)
    {
    if ( flag & AWG_LOADWAVE_FARR )
      code = awg.LoadWaveform ( SLOT, PIN, addr, points, fdata );
    else
      code = awg.LoadData ( SLOT, PIN, addr, points, wdata );

        if(code==STISTATUS_ERROR)
    {
      if ( flag & AWG_LOADWAVE_FARR )
        free (fdata);
      else
        free (wdata);

      return(EXTM_FAULT);
    }
    }

    if ( flag & AWG_LOADWAVE_FARR )
      free (fdata);
    else
      free (wdata);

    return(EXTM_PASS);
}

int start_awg ( void )
{
    if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;

    AWG_TRIGGERSRC trigger = AWG_TRIGGER_SW;
    UINT flag   = getLWdFrmAP();
    ULONG addr  = getLWdFrmAP();
    USHORT loopcount = 0;
    ULONG points;
    char* syncref;

    if ( flag & AWG_START_ADDRESS )
        points = getLWdFrmAP() - addr + 1;
    else
        points = getLWdFrmAP();

    if ( flag & AWG_START_LOOP )
        loopcount = getWdFrmAP();

    if ( flag & AWG_START_SWTRIGGER )
        trigger = AWG_TRIGGER_SW;
    else if ( flag & DSP_TRIGGER_CHANNEL ) {
      if (flag & DSP_TRIGGER_WORD)
        trigger = (AWG_TRIGGERSRC) (AWG_TRIGGER_SYNC_1 + getWdFrmAP() - 1);
      else if (flag & DSP_TRIGGER_STRING)
        syncref = get_string();
      else
        trigger = (AWG_TRIGGERSRC) (AWG_TRIGGER_SYNC_1 + ((flag & DSP_TRIGGER_MASK) >> 4));
    } else
        trigger = AWG_TRIGGER_CPU;

    for ( UINT x = 0;  x < dsp_num_chans;  x++ )
    {
        if (flag & DSP_TRIGGER_STRING)
          trigger = (AWG_TRIGGERSRC)(AWG_TRIGGER_SYNC_1 + 0);	//	evm_get_syncref_destination_line(syncref, AWG1 + chan_list[x] - 1) - 1);
        if ( awg.Start(SLOT, PIN, addr, points, trigger, loopcount) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }

    return EXTM_PASS;
}

int stop_awg ( void )
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    
    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();

    for (x=0; x < dsp_num_chans; x++)
    {
    code = awg.Stop ( SLOT, PIN );

        if(code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

#define FS (gain*((range == AWG_RANGE_2V) ? 2.0 : 0.5))

int setfs_awg ( void )
{
    float gain, offset;
    AWG_RANGETYPE range;

    if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;
    
    //#define AWG_SETFS_GAIN            0x10
    //#define AWG_SETFS_RANGE           0x20
    //#define AWG_SETFS_OFFSET          0x40

    UINT flag = getLWdFrmAP();
    
    if ( flag & AWG_SETFS_GAIN )
        gain = getFltFrmAP();
    
    if ( flag & AWG_SETFS_RANGE ) {
        if ( flag & AWG_SETFS_2V )
            range = AWG_RANGE_2V;
        else
            range = AWG_RANGE_0_5V;
    }

    if ( flag & AWG_SETFS_OFFSET )
        offset = getFltFrmAP();
    
    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ ) {
        
        int slot = dsp_chan_list[x].slot,
            pin  = dsp_chan_list[x].pin,
            chan = dsp_chan_list[x].pin - 1;
        StiAwgBoard *bd = awg.GetBoard(slot);
        DspHardwareStatus *hs = 0;
        STISTATUS code;

        if ( flag & AWG_SETFS_GAIN ) {

            if ( ( flag & AWG_SETFS_RANGE ) == 0 ) {

                if ( bd  &&  (hs = bd->GetHs())  &&  bd->HardwareStatusValid() ) {
                    
                    if ( pin == DSP_DUAL_CHAN )
                    {
                        if ( hs->channelStatus[0].range.a == AWG_RANGE_UNKNOWN ) {
                            char buf[255];
                            sprintf (buf,"No previously assigned range value (AWG slot %d, chan 1).\n", slot);
                            StiTraceForEnvision(buf,STITRACE_WRAPPER_AWG,STITRACE_STATUS_ERROR);  
                            return EXTM_FAULT;
                        }
                        
                        if ( hs->channelStatus[1].range.a == AWG_RANGE_UNKNOWN ) {
                            char buf[255];  
                            sprintf (buf,"No previously assigned range value (AWG slot %d, chan 2).\n", slot);
                            StiTraceForEnvision(buf,STITRACE_WRAPPER_AWG,STITRACE_STATUS_ERROR);  
                            return EXTM_FAULT;
                        }
                        
                        if ( hs->channelStatus[0].range.a == hs->channelStatus[1].range.a ) {
                            code = awg.SetFS( slot, DSP_DUAL_CHAN, hs->channelStatus[0].range.a, FS, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
                        } else {
                            code = awg.SetFS( slot, DSP_CHAN1, hs->channelStatus[0].range.a, FS, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
                            code = awg.SetFS( slot, DSP_CHAN2, hs->channelStatus[1].range.a, FS, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
                        }
                    } else {
                        if ( hs->channelStatus[chan].range.a == AWG_RANGE_UNKNOWN ) {
                            char buf[255];
                            sprintf (buf,"No previously assigned range value (AWG slot %d, chan %d).\n", slot, pin);
                            StiTraceForEnvision(buf,STITRACE_WRAPPER_AWG,STITRACE_STATUS_ERROR);  
                            return EXTM_FAULT;
                        }
                        code = awg.SetFS( slot, pin, hs->channelStatus[chan].range.a, FS, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
                    }
                }
            }
            else
                code = awg.SetFS( slot, pin, range, FS, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );

            if ( code == STISTATUS_ERROR )
                return EXTM_FAULT;
        }

        if ( flag & AWG_SETFS_OFFSET ) {

            if ( ( flag & AWG_SETFS_RANGE ) == 0 ) {

                if ( bd  &&  (hs = bd->GetHs())  &&  bd->HardwareStatusValid() ) {

                    if ( pin == DSP_DUAL_CHAN ) {

                        if ( hs->channelStatus[0].range.a == hs->channelStatus[1].range.a )
                            code = awg.SetOffset( slot, DSP_DUAL_CHAN, hs->channelStatus[0].range.a, offset, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
                        else {
                            code = awg.SetOffset ( slot, DSP_CHAN1, hs->channelStatus[0].range.a, offset, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
                            code = awg.SetOffset ( slot, DSP_CHAN2, hs->channelStatus[1].range.a, offset, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
                        }
                    } else {
                        if ( hs->channelStatus[chan].range.a == AWG_RANGE_UNKNOWN ) {
                            char buf[255];
                            sprintf (buf,"No previously assigned range value (AWG slot %d, chan %d).\n", slot, pin);
                            StiTraceForEnvision(buf,STITRACE_WRAPPER_AWG,STITRACE_STATUS_ERROR);  
                            return EXTM_FAULT;
                        }
                        
                        code = awg.SetOffset ( slot, pin, hs->channelStatus[chan].range.a, offset, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
                    }
                }
            }
            else
                code = awg.SetOffset( slot, pin, range, offset, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS );
            
            if ( code == STISTATUS_ERROR )
                return EXTM_FAULT;
        }
        
    }
    return EXTM_PASS;
}

int setdcoutput_awg ( void )
{
    if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;

    UINT flag   = getLWdFrmAP();
    double  offset  = getFltFrmAP();// use offset as the DC output
    float   fs      = 2.0,          // fs is irrelevant
            level   = 0.0;          // force level to 0V

    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ )
        if ( awg.SetDCOutput(dsp_chan_list[x].slot, dsp_chan_list[x].pin, level,
                    AWG_RANGE_2V, fs, offset, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}

int wait_awg ( void )
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    float timeout;
    USHORT timedout = FALSE;
    
    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();

    if ( flag & AWG_WAIT_TIMEOUT )
      timeout  = getFltFrmAP();
    else
      timeout  = 1.0; // Default is 1 sec.

    for (x=0; x < dsp_num_chans; x++)
    {
    code = awg.Wait ( dsp_chan_list[x].slot, dsp_chan_list[x].pin, timeout );

        if(code==STISTATUS_ERROR)
      timedout = TRUE;
    }

    if ( flag & AWG_WAIT_TIMEOUT )
      add_data_buffer ( &timedout, sizeof (USHORT), false );
  
    return(EXTM_PASS);
}

int connect_awg ( void )
{
    AWG_CONNECTIONTYPE connect;
    AWG_FILTERTYPE filter = AWG_FILTER_5MHZ;
    bool nofilter = false;

    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;

    UINT flag = getLWdFrmAP();

    switch ( flag & 0x7 ) {
    case AWG_CONN_SINGLE_PLUS:
        if ( flag & AWG_CONN_ANALOG_BUS )
            connect = AWG_ABUS_SINGLE_ENDED_POS;
                else if( flag & AWG_CONN_CAL_BUS )
            connect = AWG_CALBUS_SINGLE_ENDED_POS;
        else
            connect = AWG_SINGLE_ENDED_POS;
        break;

    case AWG_CONN_SINGLE_MINUS:
        if ( flag & AWG_CONN_ANALOG_BUS )
            connect = AWG_ABUS_SINGLE_ENDED_NEG;
                else if( flag & AWG_CONN_CAL_BUS )
            connect = AWG_CALBUS_SINGLE_ENDED_NEG;
        else
            connect = AWG_SINGLE_ENDED_NEG;
        break;

    case AWG_CONN_BALANCED:
        if ( flag & AWG_CONN_ANALOG_BUS )
            connect = AWG_ABUS_DIFFERENTIAL;
                else if ( flag & AWG_CONN_CAL_BUS )
            connect = AWG_CALBUS_DIFFERENTIAL;
                        
        else
            connect = AWG_DIFFERENTIAL;
        break;

    case AWG_CONN_COAX1:
        connect = AWG_AUX_J1;
        break;

    case AWG_CONN_COAX2:
        connect = AWG_AUX_J2;
        break;

    default:
        StiTraceForEnvision("CONNECT AWG - unknown connection type.\n",STITRACE_WRAPPER_AWG,STITRACE_STATUS_ERROR);  
        return EXTM_FAULT;
    }

    if ( flag & AWG_CONN_LPF7 )
      filter = AWG_FILTER_2MHZ;
    else if ( flag & AWG_CONN_LPF5 )
      filter = AWG_FILTER_5MHZ;
    else if ( flag & AWG_CONN_BYPASS )
      filter = AWG_FILTER_BYPASS;
    else
        nofilter = true;

    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ ) {

        int slot = dsp_chan_list[x].slot,
            pin  = dsp_chan_list[x].pin,
            chan = dsp_chan_list[x].pin - 1;
        
        if ( pin == DSP_DUAL_CHAN  &&  nofilter ) {

            StiAwgBoard *bd = awg.GetBoard(slot);
            DspHardwareStatus *hs = 0;

            if ( bd  &&  (hs = bd->GetHs())  &&  bd->HardwareStatusValid() ) {
                if ( hs->channelStatus[0].filter.a != hs->channelStatus[1].filter.a ) {
                    StiTraceForEnvision("Conflict in filter values, defaulting to 5MHz.\n",STITRACE_WRAPPER_AWG,STITRACE_STATUS_ERROR);
                    filter = AWG_FILTER_5MHZ;
                }
                else
                    filter = hs->channelStatus[0].filter.a;
            }
        }

        if ( awg.Connect(slot, pin, connect, filter) == STISTATUS_ERROR )
            return EXTM_FAULT;
    }

    return EXTM_PASS;
}

int setclock_awg ( void )
{
    if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;

    UINT x, flag;
    DSP_CLOCKSELECT clock;
    char syncref[256];

    flag = getLWdFrmAP();

    if ( flag & DSP_TRIGGER_CHANNEL ) {
      if (flag & DSP_TRIGGER_WORD)
        clock = (DSP_CLOCKSELECT)(DSP_CLOCK_SYNC_1 + getWdFrmAP() - 1);
      else  if (flag & DSP_TRIGGER_STRING)
        strcpy(syncref, get_string());
      else
        clock = (DSP_CLOCKSELECT) ( ( (flag & DSP_TRIGGER_MASK) >> 4 ) + DSP_CLOCK_SYNC_1 );
      for ( x = 0;  x < dsp_num_chans;  x++ )
      {
        if (flag & DSP_TRIGGER_STRING)
          clock = (DSP_CLOCKSELECT)(DSP_CLOCK_SYNC_1 + 0);	//	evm_get_syncref_destination_line(syncref, AWG1 + chan_list[x] - 1) - 1);
        if ( awg.SelectClock(SLOT, PIN, clock) == STISTATUS_ERROR )
            return EXTM_FAULT;
      }
    } else {
        double freq = getDblFrmAP();    
        
        for ( x = 0;  x < dsp_num_chans;  x++ ) {

            int slot = dsp_chan_list[x].slot,
                pin  = dsp_chan_list[x].pin;

            if ( pin == 2 )
                clock = DSP_CLOCK_B;
            else
                clock = DSP_CLOCK_A;

            if ( awg.SetClock(slot, pin, clock, freq) == STISTATUS_ERROR )
                return EXTM_FAULT;
            
            if ( awg.SelectClock(slot, pin, clock) == STISTATUS_ERROR )
                return EXTM_FAULT;
        }
    }

    return EXTM_PASS;
}

int setpclock_awg ( void )
{
    if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;

    UINT flag = getLWdFrmAP();
    AWG_PCLOCKMODE mode;
    float pclock;

    if ( flag & AWG_SETPCLOCK_OFF ) {
        mode = AWG_PCLOCK_OFF;
        pclock = 0.0;
    } else {
        pclock = getDblFrmAP();
        if ( flag & AWG_SETPCLOCK_MODESINE )
            mode = AWG_PCLOCK_SINE;
        else
            mode = AWG_PCLOCK_SQUARE;
    }

    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ )
        if ( awg.SetPClock(dsp_chan_list[x].slot, dsp_chan_list[x].pin, pclock, mode) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}

int trigger_awg(void)
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    
    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();

    for (x=0; x < dsp_num_chans; x++)
    {
    code = awg.Trigger(dsp_chan_list[x].slot, dsp_chan_list[x].pin);

        if(code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int disconnect_awg (void)
{
    if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;
    
    UINT flag = getLWdFrmAP();
    
    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ )
        if ( awg.Disconnect(dsp_chan_list[x].slot, dsp_chan_list[x].pin) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}

int clearmarker_awg ( void )
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    DSP_MARKERTYPE marker;
    ULONG start, points;
    
    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();

    marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);
    
    start = getLWdFrmAP();

    if ( flag & AWG_CLEARMARKER_UNTIL )
      points = getLWdFrmAP() - start;
    else
      points = getLWdFrmAP();

    for (x=0; x < dsp_num_chans; x++)
    {
    code = awg.ClearMarker (dsp_chan_list[x].slot, dsp_chan_list[x].pin, start, points, marker);

        if(code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int setmarker_awg ( void )
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    DSP_MARKERTYPE marker;
    ULONG start, points;
    
    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();

    marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);
    
    start = getLWdFrmAP();

    if ( flag & AWG_CLEARMARKER_UNTIL )
      points = getLWdFrmAP() - start;
    else
      points = getLWdFrmAP();

    for (x=0; x < dsp_num_chans; x++)
    {
    code = awg.SetMarker (SLOT, PIN, start, points, marker);

        if(code==STISTATUS_ERROR)
            return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int readmarker_awg ( void )
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    DSP_MARKERTYPE marker;
    ULONG start, points;
    USHORT * marker1;
    
    if(num_chans==0 || num_chans>MAXDSPCHANNELS(DSP_AWG))
      return(EXTM_FAULT);

    flag       = getLWdFrmAP();

    marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);
    
    points = getLWdFrmAP();
    start = getLWdFrmAP();

    marker1 = (USHORT *) malloc (sizeof (USHORT) * num_chans * points);

    for (x=0; x < num_chans; x++)
    {
      if(chan_list[x]==0 || chan_list[x]>MAXDSPCHANNELS(DSP_AWG))
    return(EXTM_FAULT);
    
      slot = awg_map[chan_list[x]-1].slot;
      pin  = awg_map[chan_list[x]-1].pin;

      code = awg.ReadMarker (slot, pin, start, points, marker, &(marker1[x*points]), NULL);

      if(code==STISTATUS_ERROR)
    return(EXTM_FAULT);
    }

    add_pin_data (marker1, sizeof (USHORT) * points);

    return(EXTM_PASS);
}

int loadmarker_awg ( void )
{
    UINT x, slot, pin, flag;
    STISTATUS code;
    DSP_MARKERTYPE marker;
    ULONG start, points;
    ULONG length;
    void * data;
    USHORT * marker1;
    
    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);
    
    flag       = getLWdFrmAP();

    marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);

    length     = getLWdFrmAP();
    data       = getVptrFrmAP();

    points   = length / sizeof (USHORT);
    marker1  = (USHORT *) malloc (length);
    memcpy ( marker1, data, length );

    start = getLWdFrmAP();

    for (x=0; x < dsp_num_chans; x++)
    {
      if ( marker == DSP_MARKER_BOTH )      
    code = awg.LoadMarker (SLOT, PIN, start, points, marker, marker1, marker1);
      else
    code = awg.LoadMarker (SLOT, PIN, start, points, marker, marker1, NULL);

      if(code==STISTATUS_ERROR)
      {
    free (marker1);
    return(EXTM_FAULT);
      }
    }

    free (marker1);
    return(EXTM_PASS);
}
  
int enablemarker_awg ( void )
{
    if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;
    
    UINT flag = getLWdFrmAP();
    DSP_MARKERTYPE marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);
    
    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ )
        if ( awg.EnableMarker(dsp_chan_list[x].slot, dsp_chan_list[x].pin, marker) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}

int disablemarker_awg ( void )
{
    if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
        return EXTM_FAULT;
    
    UINT flag = getLWdFrmAP();
    DSP_MARKERTYPE marker = (DSP_MARKERTYPE) (flag & DSP_MARKER_BOTH);
    
    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ )
        if ( awg.DisableMarker(dsp_chan_list[x].slot, dsp_chan_list[x].pin, marker) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}

int initialize_awg(void)
{
    UINT flag = getLWdFrmAP();
    bool memFlag = false;
    
    if ( flag & AWG_INIT_PERCHAN ) {
        if ( TranslatePinList(DSP_AWG) == EXTM_FAULT )
            return EXTM_FAULT;
    } else
        CreateFullPinList( DSP_AWG );
    
    if ( flag & AWG_INIT_MEMORY )
        memFlag = true;
    
    for ( unsigned int x = 0;  x < dsp_num_chans;  x++ )
        if ( awg.BoardInit(dsp_chan_list[x].slot, memFlag) == STISTATUS_ERROR )
            return EXTM_FAULT;

    return EXTM_PASS;
}

int sync_connect_awg(void)
{
    UINT x, flag;
    STISTATUS code;
    SYNCBUS_LINE sync;
    AWG_SYNCBUS_TRIGGER trigger;
    char syncref[256];
    
    flag       = getLWdFrmAP();
    trigger    = (AWG_SYNCBUS_TRIGGER)getLWdFrmAP();
    sync       = (SYNCBUS_LINE)getLWdFrmAP();

    if (sync == SYNCBUS_LINE_STRING)
      strcpy(syncref, get_string());
    else if (sync == SYNCBUS_LINE_WORD)
      sync = (SYNCBUS_LINE)(getLWdFrmAP() - 1);

    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);

    for (x=0; x < dsp_num_chans; x++)
    {
      if (sync == SYNCBUS_LINE_STRING)
        sync = (SYNCBUS_LINE)0;		//	(evm_get_syncref_source_line(syncref, AWG1 + chan_list[x] - 1) - 1);
      code = awg.SyncBusMasterEnable(SLOT, PIN, sync, trigger);

      if(code==STISTATUS_ERROR)
    return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int sync_disconnect_awg(void)
{
    UINT x, flag;
    STISTATUS code;
    SYNCBUS_LINE sync;
    char syncref[256];
    
    flag       = getLWdFrmAP();
    sync       = (SYNCBUS_LINE)getLWdFrmAP();

    if (sync == SYNCBUS_LINE_STRING)
      strcpy(syncref, get_string());
    else if (sync == SYNCBUS_LINE_WORD)
      sync = (SYNCBUS_LINE)(getLWdFrmAP() - 1);

    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);

    for (x=0; x < dsp_num_chans; x++)
    {
      if (sync == SYNCBUS_LINE_STRING)
        sync = (SYNCBUS_LINE)0;		//	(evm_get_syncref_source_line(syncref, AWG1 + chan_list[x] - 1) - 1);
      code = awg.SyncBusMasterDisable(SLOT, PIN, sync);

      if(code==STISTATUS_ERROR)
    return(EXTM_FAULT);
    }
    return(EXTM_PASS);
}

int checkcal_dig (void)
{
    UINT flag,  x ,slot;
    USHORT status;
    CCV_STATE ccv;

    flag       = getLWdFrmAP();

    if ( TranslatePinList (DSP_DIG) == EXTM_FAULT )
      return (EXTM_FAULT);

    status = TRUE;

   for (x=0; x<num_chans; x++)
    {
        slot = SLOT;
        ccv = dig.GetCalibrationState (slot);
        if (ccv!=CCV_PASSED)
            status=FALSE;
    }
   add_data_buffer (&status, sizeof (USHORT), false);
   return(EXTM_PASS);
}

int checkcal_awg (void)
{
    UINT flag,  x ,slot;
    USHORT status;
    CCV_STATE ccv;

    flag       = getLWdFrmAP();

    if ( TranslatePinList (DSP_AWG) == EXTM_FAULT )
      return (EXTM_FAULT);

    status = TRUE;

   for (x=0; x<num_chans; x++)
    {
        slot = SLOT;
        ccv = awg.GetCalibrationState (slot);
        if (ccv!=CCV_PASSED)
            status=FALSE;
    }
   add_data_buffer (&status, sizeof (USHORT), false);
   return(EXTM_PASS);
}
