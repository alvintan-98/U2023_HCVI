//--------------------------------------------------------------------------------------------------------------------
// extm_dighr_driver.c
//--------------------------------------------------------------------------------------------------------------------
// 
// 2005-09-14 jvf   SPR 103545     - added waveform support
// 2004-05-05 jvf   SPR 81994      - update channel mapping for CXe
// 2003-03-06 jvf   SPR LTXun26011 - fix sync start
// 2003-02-26 jvf   SPR LTXun25859 - select same DDS when set sample rate for both channels of slot
// 2003-02-18 jvf   SPR LTXun24888 - fix marker load
// 2003-02-18 jvf   SPR LTXun25723 - fix generic code
// 2003-01-07 jvf   SPR LTXun25009 - add analog bus connections 
//--------------------------------------------------------------------------------------------------------------------



//--------------------------------------------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------------------------------------------
// wrapper
#include "extm_dighr_driver.h"

// driver
#include "StepBusIo.h"
#include "TraceMessage.h"

// resources
#include "tester_resource.h"


//--------------------------------------------------------------------------------------------------------------------
// GLOBAL 
//--------------------------------------------------------------------------------------------------------------------
bool                dighrDebug;



//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------
extern CHANNEL_MAP  dighr_map[DIGHR_MAX_CHANS];


//--------------------------------------------------------------------------------------------------------------------
// MACROS
//--------------------------------------------------------------------------------------------------------------------
#define SLOT(x)   ((UINT)(dighr_map[x-1].slot))
#define PIN(x)    ((UINT)(dighr_map[x-1].pin))
#define CHAN_A(x) (dighr_map[x-1].pin % 2 ? true : false)



//--------------------------------------------------------------------------------------------------------------------
// WRAPPER CALLS
//--------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------
// CLEAR WAVEFORMS
//--------------------------------------------------------------------------------------------------------------------
int clear_dighr_waveforms_s(const unsigned short *chan, const unsigned short cnt, const FP_clear_dighr_waveforms *)
{
  // local variables
  short i;

  // handle each channel
  for (i = 0 ; i < cnt ; i++)
  {
    // check channels
    if ((chan[i] == 0) || (chan[i] > DIGHR_MAX_CHANS))
      return DIGHR_INVALID_CHANNEL_STS;

    // make connections
    if (STISTATUS_OK != DigHrClearWaveforms(SLOT(*chan), PIN(*chan)))
      return DIGHR_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// CONNECT DIGHR TO
//--------------------------------------------------------------------------------------------------------------------
int connect_dighr_to_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_dighr_to *fp)
{
  // local variables
  DIGHR_CONNECTIONTYPE connection;
  bool                 aux, ana, cal;
  short                i;

  // debug information
  DIGHR_DEBUG("DIGHR: connect_dighr_to_s()");

  // define connections
  aux = fp->flags & flag_connect_dighr_to_aux;
  ana = fp->flags & flag_connect_dighr_to_ana;
  cal = fp->flags & flag_connect_dighr_to_cal;
  if (fp->flags & flag_connect_dighr_to_sep)
    connection = (aux ? DIGHR_AUX_SINGLE_ENDED_POS : (ana ? DIGHR_ANA_SINGLE_ENDED_POS : 
                 (cal ? DIGHR_CAL_SINGLE_ENDED_POS : DIGHR_SINGLE_ENDED_POS))); 
  else if (fp->flags & flag_connect_dighr_to_sen)
    connection = (aux ? DIGHR_AUX_SINGLE_ENDED_NEG : (ana ? DIGHR_ANA_SINGLE_ENDED_NEG : 
                 (cal ? DIGHR_CAL_SINGLE_ENDED_NEG : DIGHR_SINGLE_ENDED_NEG))); 
  else if (fp->flags & flag_connect_dighr_to_bal)
    connection = (aux ? DIGHR_AUX_DIFFERENTIAL : (ana ? DIGHR_ANA_DIFFERENTIAL : 
                 (cal ? DIGHR_CAL_DIFFERENTIAL : DIGHR_DIFFERENTIAL))); 

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // make connections
    if (STISTATUS_OK != DigHrConnect(SLOT(*chan), PIN(*chan), connection))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// DISABLE DIGHR MARKER
//--------------------------------------------------------------------------------------------------------------------
int disable_dighr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_disable_dighr_marker *fp)
{
  // local variables
  DSPHR_MARKERTYPE marker;
  short            i;

  // debug information
  DIGHR_DEBUG("DIGHR: disable_dighr_marker_s()");

  // define marker bits
  if (fp->flags & flag_disable_dighr_marker_marker1)
    marker = DSPHR_MARKER_1;
  else if (fp->flags & flag_disable_dighr_marker_marker2)
    marker = DSPHR_MARKER_2;
  else
    marker = DSPHR_MARKER_BOTH;

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // disable markers
    if (STISTATUS_OK != DigHrDisableMarker(SLOT(*chan), PIN(*chan), marker))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// DISCONNECT DIGHR 
//--------------------------------------------------------------------------------------------------------------------
int disconnect_dighr_disconnect_s(const unsigned short *chan, const unsigned short cnt,
                                  const FP_disconnect_dighr_disconnect *fp)
{
  // local variables
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: disconnect_dighr_disconnect_s()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // disconnect
    if (STISTATUS_OK != DigHrDisconnect(SLOT(*chan), PIN(*chan)))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// ENABLE DIGHR MARKER
//--------------------------------------------------------------------------------------------------------------------
int enable_dighr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_enable_dighr_marker *fp)
{
  // local variables
  DSPHR_MARKERTYPE marker;
  short i;
  
  // debug information
  DIGHR_DEBUG("DIGHR: enable_dighr_marker_s()");

  // define marker bits
  if (fp->flags & flag_enable_dighr_marker_marker1)
    marker = DSPHR_MARKER_1;
  else if (fp->flags & flag_enable_dighr_marker_marker2)
    marker = DSPHR_MARKER_2;
  else
    marker = DSPHR_MARKER_BOTH;

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // enable markers
    if (STISTATUS_OK != DigHrEnableMarker(SLOT(*chan), PIN(*chan), marker))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// GENERATE DIGHR TRIGGER
//--------------------------------------------------------------------------------------------------------------------
int generate_dighr_trigger_s(const unsigned short *chan, const unsigned short cnt, const FP_generate_dighr_trigger *fp)
{
  // local variables
  unsigned short chan_list[DIGHR_MAX_CHANS];
  short          i, j;
  bool           trigger;

  // debug information
  DIGHR_DEBUG("DIGHR: generate_dighr_trigger_s()");

  // save channel list 
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // save channel list
    chan_list[i] = *chan;
  }

  // handle each channel
  for (i = 0 ; i < cnt ; i++)
  {
    // set trigger as true
    trigger = true;

    // if channel is B and channel A is in the list don't trigger
    if (!CHAN_A(chan_list[i]))
      for (j = 0 ; j < cnt ; j++)
        if (CHAN_A(chan_list[j]) && (SLOT(chan_list[j]) == SLOT(chan_list[i])))
        {
          trigger = false;
          break;
        }

    // generate trigger
    if (trigger)
      if (STISTATUS_OK != DigHrTrigger(SLOT(chan_list[i]), PIN(chan_list[i])))
        return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// INITIALIZE DIGHR HARDWARE
//--------------------------------------------------------------------------------------------------------------------
int initialize_dighr_hardware_s(const FP_initialize_dighr_hardware *fp)
{
  // local variables
  unsigned short chan[DIGHR_MAX_CHANS];
  unsigned short chans;
  short          i;
  bool           init_memory;

  // debug information
  DIGHR_DEBUG("DIGHR: initialize_dighr_hardware_s()");

  // get list of all available channels
  chans = 0;
  for (i = 1 ; i <= DIGHR_MAX_CHANS ; i+=2)
  {
    if (dighr_map[i-1].slot > 0)
      chan[chans++] = i+1; 
  }

  // check init memory
  init_memory = true;
  if ((fp->flags & flag_initialize_dighr_hardware_hardware) && (!(fp->flags & flag_initialize_dighr_hardware_memory)))
    init_memory = false;

  // handle each channel
  for (i = 0 ; i < chans ; i++)
  {
    // initialize board
    if (STISTATUS_OK != DigHrBoardInit(SLOT(chan[i]), init_memory))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// MEASURE DIGHR FOR
//--------------------------------------------------------------------------------------------------------------------
int measure_dighr_for__s(const unsigned short *chan, const unsigned short cnt, const FP_measure_dighr_for_ *fp)
{
  // local variables
  DSPHR_TRIGGERSRC     trigger;
  STISTATUS            status;
  const unsigned short *chan_save;
  unsigned short       timeout[DIGHR_MAX_CHANS];
  unsigned short       chan_list[DIGHR_MAX_CHANS];
  float                *float_data = NULL;
  short                *short_data = NULL;
  short                i;
  bool                 chan_sync[DIGHR_MAX_CHANS];
  bool                 is_float;
  long                 j;
  int                  push_error;

  // debug information
  DIGHR_DEBUG("DIGHR: measure_dighr_for__s()");

  // define trigger
  trigger = DSPHR_TRIGGER_CPU;
  if ((fp->flags & flag_measure_dighr_for__sw_trigger) || (fp->flags & flag_measure_dighr_for__software_trigger))
    trigger = DSPHR_TRIGGER_SW;
  else if (fp->flags & flag_measure_dighr_for__sync)
    trigger = (DSPHR_TRIGGERSRC)(DSPHR_TRIGGER_SYNC_1 + fp->sync - 1);
  else if (fp->flags & flag_measure_dighr_for__syncnum)
    trigger = (DSPHR_TRIGGERSRC)(DSPHR_TRIGGER_SYNC_1 + fp->syncnum - 1);

  // save channel list pointer
  chan_save = chan;

  // save channel list 
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // save channel
    chan_list[i] = *chan;
  }

  // organize channel list (B first)
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // define sync as false
    chan_sync[i] = false;

    // check if channel is B and channel A is in the list to set sync true
    if (!CHAN_A(chan_list[i]))
      for (j = 0 ; j < cnt ; j++)
        if (CHAN_A(chan_list[j]) && (SLOT(chan_list[j]) == SLOT(chan_list[i])))
        {
          if (i < j)
            chan_sync[i] = true;
          else
          {
            chan_list[j] = chan_list[i];
            chan_sync[j] = true;
            chan_list[i] = chan_list[j] - 1;
          }
          break;
        }
  }

  // handle each channel
  for (i = 0 ; i < cnt ; i++)
  {
    // define trigger if syncref
    if (fp->flags & flag_measure_dighr_for__syncref)
      trigger = (DSPHR_TRIGGERSRC)(DSPHR_TRIGGER_SYNC_1 + 0);	//	evm_get_syncref_destination_line(fp->syncref, DIGHR1 + chan_list[i] - 1) - 1);

    // start measure
    if (STISTATUS_OK != DigHrStart(SLOT(chan_list[i]), PIN(chan_list[i]), fp->for_, trigger, chan_sync[i], 
                                   fp->flags & flag_measure_dighr_for__waveform ? fp->waveform : NULL))
      return DIGHR_DRIVER_ERROR_STS;
  }

  // check for read
  if (DSPHR_TRIGGER_CPU == trigger)
  {
    // check for type of data
    is_float = false;
    if (fp->flags & flag_measure_dighr_for__into_float)
      is_float = true;

    // init transfer data
    push_error = PUSH_START(cnt * fp->for_ * (is_float ? sizeof (float) : sizeof(short)));
    if (EXTM_PASS != push_error)
      return push_error;

    // alloc data
    if (is_float)
      float_data = (float *)malloc(fp->for_ * sizeof(float));
    else
      short_data = (short *)malloc(fp->for_ * sizeof(short));

    if ((NULL == float_data) && (NULL == short_data))
      return DIGHR_MEMORY_ALLOCATION_STS;

    // get original list
    chan = chan_save;

    // handle each channel (read)
    for (i = 0 ; i < cnt ; i++, chan++)
    {
      // read data 
      if (is_float)
        status = DigHrReadWaveform(SLOT(*chan), PIN(*chan), fp->for_, float_data, fp->timeout, 
                                   fp->flags & flag_measure_dighr_for__waveform ? fp->waveform : NULL);
      else
        status = DigHrReadData(SLOT(*chan), PIN(*chan), fp->for_, short_data, fp->timeout, 
                                   fp->flags & flag_measure_dighr_for__waveform ? fp->waveform : NULL);

      if (STISTATUS_ERROR == status)
      {
        free (is_float ? (void *)float_data : (void *)short_data);
        return DIGHR_DRIVER_ERROR_STS;
      }

      // check timeout
      timeout[i] = (STISTATUS_WARNING == status ? 1 : 0);

      // transfer data
      for (j = 0 ; j < fp->for_ ; j++)
      {
        push_error = is_float ? PUSH_FLOAT(float_data[j]) : PUSH_WORD(short_data[j]);
        if (EXTM_PASS != push_error)
        {
          free (is_float ? (void *)float_data : (void *)short_data);
          return push_error;
        }
      }
    }

    // free data
    free(is_float ? (void *)float_data : (void *)short_data);
    
    // finish transfer data
    push_error = PUSH_END();
    if (EXTM_PASS != push_error)
      return push_error;

    // transfer timeout flags
    push_error = PUSH_START(cnt * sizeof(short));
    if (EXTM_PASS != push_error)
      return push_error;

    for (i = 0 ; i < cnt ; i++)
    {
      push_error = PUSH_BOOL(timeout[i]);
      if (EXTM_PASS != push_error)
        return push_error;
    }

    push_error = PUSH_END();
    if (EXTM_PASS != push_error)
      return push_error;
  }
  
  return EXTM_PASS;
}

int measure_dighr_for__m(const unsigned short *chan, const unsigned short cnt, const FP_measure_dighr_for_ fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: measure_dighr_for__m()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = measure_dighr_for__s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// READ DIGHR FOR
//--------------------------------------------------------------------------------------------------------------------
int read_dighr_for__s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighr_for_ *fp)
{
  // local variables
  STISTATUS      status;
  unsigned short timeout[DIGHR_MAX_CHANS];
  float         *float_data = NULL;
  short          *short_data = NULL;
  bool           is_float;
  int            push_error;
  long           j;
  short          i;

  // debug information
  DIGHR_DEBUG("DIGHR: read_dighr_for__s()");

  // check for type of data
  is_float = false;
  if (fp->flags & flag_read_dighr_for__into_float)
    is_float = true;

  // init transfer data
  push_error = PUSH_START(cnt * fp->for_ * (is_float ? sizeof (float) : sizeof(short)));
  if (EXTM_PASS != push_error)
    return push_error;

  // alloc data
  if (is_float)
    float_data = (float *)malloc(fp->for_ * sizeof(float));
  else
    short_data = (short *)malloc(fp->for_ * sizeof(short));

  if ((NULL == float_data) && (NULL == short_data))
    return DIGHR_MEMORY_ALLOCATION_STS;

  // handle each channel (read)
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
    {
      free (is_float ? (void *)float_data : (void *)short_data);
      return DIGHR_INVALID_CHANNEL_STS;
    }

    // read data 
    if (is_float)
      status = DigHrReadWaveform(SLOT(*chan), PIN(*chan), fp->flags & flag_read_dighr_for__for_ ? fp->for_ : 0, 
                                 float_data, fp->timeout, 
                                 fp->flags & flag_read_dighr_for__waveform ? fp->waveform : NULL);
    else
      status = DigHrReadData(SLOT(*chan), PIN(*chan), fp->flags & flag_read_dighr_for__for_ ? fp->for_ : 0, 
                             short_data, fp->timeout, 
                             fp->flags & flag_read_dighr_for__waveform ? fp->waveform : NULL);

    if (STISTATUS_ERROR == status)
    {
      free (is_float ? (void *)float_data : (void *)short_data);
      return DIGHR_DRIVER_ERROR_STS;
    }

    // check timeout
    timeout[i] = (STISTATUS_WARNING == status ? 1 : 0);

    // transfer data
    for (j = 0 ; j < fp->for_ ; j++)
    {
      push_error = is_float ? PUSH_FLOAT(float_data[j]) : PUSH_WORD(short_data[j]);
      if (EXTM_PASS != push_error)
      {
        free (is_float ? (void *)float_data : (void *)short_data);
        return push_error;
      }
    }
  }

  // free data
  free(is_float ? (void *)float_data : (void *)short_data);

  // finish transfer data
  push_error = PUSH_END();
  if (EXTM_PASS != push_error)
    return push_error;

  // transfer timeout flags
  push_error = PUSH_START(cnt * sizeof(short));
  if (EXTM_PASS != push_error)
    return push_error;

  for (i = 0 ; i < cnt ; i++)
  {
    push_error = PUSH_BOOL(timeout[i]);
    if (EXTM_PASS != push_error)
      return push_error;
  }

  push_error = PUSH_END();
  if (EXTM_PASS != push_error)
    return push_error;
  
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// READ DIGHR MARKER
//--------------------------------------------------------------------------------------------------------------------
int read_dighr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighr_marker *fp)
{
  // local variables
  DSPHR_MARKERTYPE marker;
  STISTATUS        status;
  unsigned short   timeout[DIGHR_MAX_CHANS];
  short            *data;
  short            i;
  long             j;
  int              push_error;

  // debug information
  DIGHR_DEBUG("DIGHR: read_dighr_marker_s()");

  // define marker bits
  if (fp->flags & flag_read_dighr_marker_marker1)
    marker = DSPHR_MARKER_1;
  else if (fp->flags & flag_read_dighr_marker_marker2)
    marker = DSPHR_MARKER_2;
  else
    marker = DSPHR_MARKER_BOTH;

  // init data transfer
  push_error = PUSH_START(cnt * fp->for_m * (sizeof (unsigned short)));
  if (EXTM_PASS != push_error)
    return push_error;

  // alloc data
  data = (short *)malloc(fp->for_m * (sizeof (unsigned short)));
  if (NULL == data)
    return DIGHR_MEMORY_ALLOCATION_STS;
  
  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
    {
      free(data);
      return DIGHR_INVALID_CHANNEL_STS;
    }

    // wait for measure
    status = DigHrWait(SLOT(*chan), PIN(*chan), fp->timeout_m);
    if (STISTATUS_ERROR == status)
    {
      free(data);
      return DIGHR_DRIVER_ERROR_STS;
    }
    
    // check timeout
    timeout[i] = (STISTATUS_WARNING == status ? 1 : 0);

    // read marker data
    if (!timeout[i])
      DspHrReadData(SLOT(*chan), PIN(*chan), 0x000000, fp->for_m, data, marker);

    // transfer data
    for (j = 0 ; j < fp->for_m ; j++)
    {
      push_error = PUSH_WORD(data[j]);
      if (EXTM_PASS != push_error)
      {
        free(data);
        return push_error;
      }
    }
  }
  
  // free data
  free(data);
	
  // finish data transfer
  push_error = PUSH_END();
  if (EXTM_PASS != push_error)
    return push_error;
  
  // transfer timeout flags
  push_error = PUSH_START(cnt * sizeof(short));
  if (EXTM_PASS != push_error)
    return push_error;

  for (i = 0 ; i < cnt ; i++)
  {
    push_error = PUSH_BOOL(timeout[i]);
    if (EXTM_PASS != push_error)
      return push_error;
  }

  push_error = PUSH_END();
  if (EXTM_PASS != push_error)
    return push_error;
  
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// SET DIGHR DUT CLOCK
//--------------------------------------------------------------------------------------------------------------------
int set_dighr_dut_clock_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_dut_clock *fp)
{
  // local variables
  DSPHR_PCLOCKMODE  mode;
  double            frequency;
  short             i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_dut_clock_s()");

  // define mode and frequency
  frequency = DIGHR_MAX_FREQUENCY;
  mode = DSPHR_PCLOCK_OFF;
  if (fp->flags & flag_set_dighr_dut_clock_to)
  {
    frequency = fp->to;
    mode = DSPHR_PCLOCK_SQUARE;
    
    switch (fp->mode)
    {
      case sinewave:   mode = DSPHR_PCLOCK_SINE;   break;
      case squarewave: mode = DSPHR_PCLOCK_SQUARE; break;
    }
  }

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // set clock mode and frequency
    if (STISTATUS_OK != DigHrSetDutClock(SLOT(*chan), mode, frequency))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// SET DIGHR FILTER
//--------------------------------------------------------------------------------------------------------------------
int set_dighr_filter_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_filter *fp)
{
  // local variables
  DIGHR_FILTERTYPE filter;
  bool             notch;
  short            i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_filter_s()");

  // define filter type
  notch = fp->flags & flag_set_dighr_filter_notch;
  if (fp->flags & flag_set_dighr_filter_lp_off)
    filter = notch ? DIGHR_FILTER_LP_BYPASS_BR_NOTCH : DIGHR_FILTER_LP_BYPASS_BR_BYPASS;
  else if (fp->flags & flag_set_dighr_filter_antialias)
    filter = notch ? DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH : DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS;
  else if (fp->flags & flag_set_dighr_filter_noise_reduction)
    filter = notch ? DIGHR_FILTER_LP_NOISE_BR_NOTCH : DIGHR_FILTER_LP_NOISE_BR_BYPASS;

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // set the filter
    if (STISTATUS_OK != DigHrSetFilter(SLOT(*chan), PIN(*chan), filter))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// SET DIGHR OFFSET
//--------------------------------------------------------------------------------------------------------------------
int set_dighr_offset_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_offset *fp)
{
  // local variables
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_offset_s()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // set the offset
    if (STISTATUS_OK != DigHrSetOffset(SLOT(*chan), PIN(*chan), fp->offset))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}

int set_dighr_offset_m(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_offset fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_offset_m()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = set_dighr_offset_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// SET DIGHR RANGE
//--------------------------------------------------------------------------------------------------------------------
int set_dighr_range_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_range *fp)
{
  // local variables
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_range_s()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // set the range
    if (STISTATUS_OK != DigHrSetRange(SLOT(*chan), PIN(*chan), fp->range))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}

int set_dighr_range_m(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_range fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_range_m()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = set_dighr_range_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// SET DIGHR SAMPLE CLOCK
//--------------------------------------------------------------------------------------------------------------------
int set_dighr_sample_clock_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_sample_clock *fp)
{
  // local variables
  DSPHR_CLOCKSELECT clock;
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_sample_clock_s()");

  // define clock line
  if (fp->flags & flag_set_dighr_sample_clock_sync)
    clock = (DSPHR_CLOCKSELECT)(DSPHR_CLOCK_SYNC_1 + fp->sync - 1);
  else if (fp->flags & flag_set_dighr_sample_clock_syncnum)
    clock = (DSPHR_CLOCKSELECT)(DSPHR_CLOCK_SYNC_1 + fp->syncnum - 1);

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // define clock line if syncref
    if (fp->flags & flag_set_dighr_sample_clock_syncref)
      clock = (DSPHR_CLOCKSELECT)(DSPHR_CLOCK_SYNC_1 + 0);	//	evm_get_syncref_destination_line(fp->syncref, DIGHR1+ *chan -1) - 1);

    // select the clock
    if (STISTATUS_OK != DigHrSelectClock(SLOT(*chan), PIN(*chan), clock))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// SET DIGHR SAMPLE RATE
//--------------------------------------------------------------------------------------------------------------------
int set_dighr_sample_rate_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_sample_rate *fp)
{
  // local variables
  DSPHR_CLOCKSELECT clock;
  const unsigned short    *chan_save, *chan_list;
  short             i, j;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_sample_rate_s()");

  // save channel list
  chan_save = chan;

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // select default DDS
    clock = CHAN_A(*chan) ? DSPHR_CLOCK_A : DSPHR_CLOCK_B;

    // check if channel is B and channel A also in the list
    if (!CHAN_A(*chan))
    {
      chan_list = chan_save;
      for (j = 0 ; j < cnt ; j++, chan_list++)
        if (CHAN_A(*chan_list) && (SLOT(*chan_list) == SLOT(*chan)))
          clock = DSPHR_CLOCK_A; 
    }

    // set clock rate
    if (CHAN_A(*chan) || (clock == DSPHR_CLOCK_B))
      if (STISTATUS_OK != DigHrSetClock(SLOT(*chan), CHAN_A(*chan) ? DSPHR_DDS_A : DSPHR_DDS_B, fp->sample_rate))
        return DIGHR_DRIVER_ERROR_STS;

    // select clock
    if (STISTATUS_OK != DigHrSelectClock(SLOT(*chan), PIN(*chan), clock))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


int set_dighr_sample_rate_m(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_sample_rate fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_sample_rate_m()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = set_dighr_sample_rate_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// STOP DIGHR
//--------------------------------------------------------------------------------------------------------------------
int stop_dighr_stop_s(const unsigned short *chan, const unsigned short cnt, const FP_stop_dighr_stop *fp)
{
  // local variables
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: stop_dighr_stop_s()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // stop measure
    if (STISTATUS_OK != DigHrStop(SLOT(*chan), PIN(*chan)))
      return DIGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}




//--------------------------------------------------------------------------------------------------------------------
// CALIBRATION 
//--------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------
// LOAD DIGHR CAL FACTORS 
//--------------------------------------------------------------------------------------------------------------------
int load_dighr_cal_factors_s(const unsigned short *chan, const unsigned short cnt, const FP_load_dighr_cal_factors *fp)
{
  // local variables
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: load_dighr_cal_factors_s()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // stop measure
    if (STISTATUS_OK != DigHrSetNominalCalFactors(SLOT(*chan), PIN(*chan),
                                                  fp->flags & flag_load_dighr_cal_factors_nominal ? true : false))
      return DIGHR_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}




//--------------------------------------------------------------------------------------------------------------------
// LTX_INTERNAL_USE_ONLY
//--------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------
// READ DIGHR LTX REG
//--------------------------------------------------------------------------------------------------------------------
int read_dighr_ltx_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighr_ltx_reg *fp)
{
  // local variables
  unsigned short value;
  int            push_error;
  short          i;

  // debug information
  DIGHR_DEBUG("DIGHR: read_dighr_ltx_reg_s()");

  // init transfer
  push_error = PUSH_START(cnt * sizeof (unsigned short));
  if (EXTM_PASS != push_error)
    return push_error;

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
      return DIGHR_INVALID_CHANNEL_STS;

    // read register
    ReadRegister(SLOT(*chan), fp->reg, &value, fp->flags & flag_read_dighr_ltx_reg_twice ? true : false);

    // transfer data
    push_error = PUSH_WORD(value);
    if (EXTM_PASS != push_error)
      return push_error;
  }

  // finish transfer
  push_error = PUSH_END();
  if (EXTM_PASS != push_error)
    return push_error;

  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// SET DIGHR LTX REG
//--------------------------------------------------------------------------------------------------------------------
int set_dighr_ltx_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighr_ltx_reg *fp)
{
  // local variables
  short i;

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_ltx_reg_s()");

  // handle each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (DIGHR_MAX_CHANS < *chan))
     return DIGHR_INVALID_CHANNEL_STS;

    // write register
    WriteRegister(SLOT(*chan), fp->reg_s, fp->to_s);
  }
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// SET DIGHR LTX DEBUG 
//--------------------------------------------------------------------------------------------------------------------
int set_dighr_ltx_debug_s(const FP_set_dighr_ltx_debug *fp)
{
  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_ltx_debug_s()");

  // set/clear debug flag
  dighrDebug = (fp->flags & flag_set_dighr_ltx_debug_debug_on ? true : false);
  DigHrDebug (fp->flags & flag_set_dighr_ltx_debug_debug_on ? true : false);

  // debug information
  DIGHR_DEBUG("DIGHR: set_dighr_ltx_debug_s()");

  return EXTM_PASS;
}



//--------------------------------------------------------------------------------------------------------------------
// DIGHR_DEBUG 
//--------------------------------------------------------------------------------------------------------------------
void DIGHR_DEBUG(char *format, ...)
{
  // local variables
  va_list args;
  char    str[1000];

  // check if debug is on
  if (dighrDebug)
  {
    // process list
    va_start(args, format);
    vsprintf(str, format, args);
    va_end(args);

    // output debug message
    StiTraceForEnvision(str);
  }
}
