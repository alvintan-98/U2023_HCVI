//---------------------------------------------------------------------------------------------------------------------
// extm_awghr_driver.c
//---------------------------------------------------------------------------------------------------------------------
//
// 2004-05-05 jvf   SPR 81994      - update channel mapping for CXe
// 2003-10-06 jvf   SPR 70564      - fixed markers
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-03-06 jvf   SPR LTXun26011 - fix sync start
// 2003-02-26 jvf   SPR LTXun25859 - select same DDS when set sample rate for both channels in the same slot
// 2003-02-18 jvf   SPR LTXun25723 - fix generic code
// 2003-01-20 jvf   SPR LTXun25252 - change notch filter to bandpass
// 2003-01-08 jvf   SPR LTXun24890 - add connect marker syntax
// 2003-01-07 jvf   SPR LTXun25009 - add analog bus connections
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
// wrapper
#include "extm_awghr_driver.h"

// driver
#include "StepBusIo.h"
#include "TraceMessage.h"

// resources
#include "tester_resource.h"



//---------------------------------------------------------------------------------------------------------------------
// GLOBAL 
//---------------------------------------------------------------------------------------------------------------------
bool                awghrDebug;



//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------
extern CHANNEL_MAP  awghr_map[AWGHR_MAX_CHANS];


//---------------------------------------------------------------------------------------------------------------------
// MACROS
//---------------------------------------------------------------------------------------------------------------------
#define SLOT(x)   ((UINT)(awghr_map[x-1].slot))
#define PIN(x)    ((UINT)(awghr_map[x-1].pin))
#define CHAN_A(x) (awghr_map[x-1].pin % 2 ? true : false)



//---------------------------------------------------------------------------------------------------------------------
// WRAPPER CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// CLEAR AWGHR MARKER
//---------------------------------------------------------------------------------------------------------------------
int clear_awghr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_clear_awghr_marker *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: clear_awghr_marker_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // set marker bits
    if (STISTATUS_OK != AwgHrSetMarker(SLOT(*chan), PIN(*chan), (DSPHR_MARKERTYPE)fp->marker, fp->pattern, 0))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// CONNECT AWGHR TO
//---------------------------------------------------------------------------------------------------------------------
int connect_awghr_to_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_awghr_to *fp)
{
  // local variables
  AWGHR_CONNECTIONTYPE connection;
  bool                 aux, ana, cal;
  short                i;

  // debug information
  AWGHR_DEBUG("AWGHR: connect_awghr_to_s()");

  // define connections
  aux = fp->flags & flag_connect_awghr_to_aux;
  ana = fp->flags & flag_connect_awghr_to_ana;
  cal = fp->flags & flag_connect_awghr_to_cal;
  if (fp->flags & flag_connect_awghr_to_sep)
  {
    if (fp->low == local)
    {
      connection = (aux ? AWGHR_AUX_SINGLE_ENDED_POS_LOC : (ana ? AWGHR_ANA_SINGLE_ENDED_POS_LOC : 
                   (cal ? AWGHR_CAL_SINGLE_ENDED_POS_LOC : AWGHR_SINGLE_ENDED_POS_LOC)));
    }
    else
    {
      connection = (aux ? AWGHR_AUX_SINGLE_ENDED_POS_REM : (ana ? AWGHR_ANA_SINGLE_ENDED_POS_REM :
                   (cal ? AWGHR_CAL_SINGLE_ENDED_POS_REM : AWGHR_SINGLE_ENDED_POS_REM)));
    }
  }
  else if (fp->flags & flag_connect_awghr_to_sen)
  {
    connection = (aux ? AWGHR_AUX_SINGLE_ENDED_NEG : (ana ? AWGHR_ANA_SINGLE_ENDED_NEG :
                 (cal ? AWGHR_CAL_SINGLE_ENDED_NEG : AWGHR_SINGLE_ENDED_NEG)));
  }
  else if (fp->flags & flag_connect_awghr_to_bal)
  {
    connection = (aux ? AWGHR_AUX_DIFFERENTIAL : (ana ? AWGHR_ANA_DIFFERENTIAL :
                 (cal ? AWGHR_CAL_DIFFERENTIAL : AWGHR_DIFFERENTIAL)));
  }

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // make connections
    if (STISTATUS_OK != AwgHrConnect(SLOT(*chan), PIN(*chan), connection))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// CONNECT AWGHR MARKER
//---------------------------------------------------------------------------------------------------------------------
int connect_awghr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_awghr_marker *fp)
{
  // local variables
  SYNCBUS_LINE sync;
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: connect_awghr_marker_s()");

  // define sync line
  if (fp->flags & flag_connect_awghr_marker_sync)
    sync = (SYNCBUS_LINE)(SYNCBUS_LINE_1 + fp->sync - 1);
  else if (fp->flags & flag_connect_awghr_marker_syncnum)
    sync = (SYNCBUS_LINE)(SYNCBUS_LINE_1 + fp->syncnum - 1);

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // define sync if syncref
    if (fp->flags & flag_connect_awghr_marker_syncref)
    {
      int line = 0;	//	evm_get_syncref_source_line(fp->syncref, AWGHR1 + *chan - 1);
      if (line <= 0 || line > 8)
        return AWGHR_INVALID_SYNCREF_STS;
      sync = (SYNCBUS_LINE)(SYNCBUS_LINE_1 + line - 1);
    }

    // make connections
    if (STISTATUS_OK != AwgHrConnectMarker(SLOT(*chan), PIN(*chan), (DSPHR_MARKERTYPE)(fp->flags &
                                           flag_connect_awghr_marker_marker1 ? DSPHR_MARKER_1 : DSPHR_MARKER_2), sync))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// DISABLE AWGHR MARKER
//---------------------------------------------------------------------------------------------------------------------
int disable_awghr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_disable_awghr_marker *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: disable_awghr_marker_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // disabel marker
    if (STISTATUS_OK != AwgHrDisableMarker(SLOT(*chan), PIN(*chan), (DSPHR_MARKERTYPE)fp->marker))
      return AWGHR_DRIVER_ERROR_STS;
  }
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// DISCONNECT AWGHR 
//---------------------------------------------------------------------------------------------------------------------
int disconnect_awghr_disconnect_s(const unsigned short *chan, const unsigned short cnt,
                                  const FP_disconnect_awghr_disconnect *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: disconnect_awghr_disconnect_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // remove all connections
    if (STISTATUS_OK != AwgHrDisconnect(SLOT(*chan), PIN(*chan)))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// ENABLE AWGHR MARKER
//---------------------------------------------------------------------------------------------------------------------
int enable_awghr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_enable_awghr_marker *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: enable_awghr_marker_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // enable marker
    if (STISTATUS_OK != AwgHrEnableMarker(SLOT(*chan), PIN(*chan), (DSPHR_MARKERTYPE)fp->marker))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// GENERATE AWGHR TRIGGER
//---------------------------------------------------------------------------------------------------------------------
int generate_awghr_sw_trigger_s(const unsigned short *chan, const unsigned short cnt, const FP_generate_awghr_sw_trigger *fp)
{
  // local variables
  unsigned short chan_list[AWGHR_MAX_CHANS];
  short    i, j;
  bool     trigger;

  // debug information
  AWGHR_DEBUG("AWGHR: generate_awghr_sw_trigger_s()");

  // save channel list 
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // save channel list
    chan_list[i] = *chan;
  }

  // for all channels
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
      if (STISTATUS_OK != AwgHrTrigger(SLOT(chan_list[i]), PIN(chan_list[i])))
        return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// INITIALIZE AWGHR HARDWARE
//---------------------------------------------------------------------------------------------------------------------
int initialize_awghr_hardware_s(const FP_initialize_awghr_hardware *fp)
{
  // local variables
  unsigned short chan[AWGHR_MAX_CHANS];
  unsigned short chans;
  short          i;
  bool           init_memory;

  // debug information
  AWGHR_DEBUG("AWGHR: initialize_awghr_hardware_s()");

  // get first channel of each slot present
  // initializing channel A of a slot also initializes channel B)
  chans = 0;
  for (i = 1 ; i <= AWGHR_MAX_CHANS ; i+=2)
  {
    if (awghr_map[i-1].slot > 0)
      chan[chans++] = i+1; 
  }

  // check init memory
  init_memory = true;
  if ((fp->flags & flag_initialize_awghr_hardware_hardware) && (!(fp->flags & flag_initialize_awghr_hardware_memory)))
    init_memory = false;

  // for all channels
  for (i = 0 ; i < chans ; i++)
  {
    // initialize board (based on the first channel)
    if (STISTATUS_OK != AwgHrBoardInit(SLOT(chan[i]), init_memory))
      return AWGHR_DRIVER_ERROR_STS;
  }
	
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// LOAD AWGHR MARKER
//---------------------------------------------------------------------------------------------------------------------
int load_awghr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_load_awghr_marker *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: load_awghr_marker_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // load marker
    if (STISTATUS_OK != AwgHrLoadMarker(SLOT(*chan), PIN(*chan), (DSPHR_MARKERTYPE)fp->marker, fp->pattern,
                                        fp->with_m_len, fp->with_m))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


int load_awghr_marker_m(const unsigned short *chan, const unsigned short cnt, const FP_load_awghr_marker fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: load_awghr_marker_m()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = load_awghr_marker_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// LOAD AWGHR WAVEFORM
//---------------------------------------------------------------------------------------------------------------------
int load_awghr_waveform_s(const unsigned short *chan, const unsigned short cnt, const FP_load_awghr_waveform *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: load_awghr_waveform_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // load waveform data
    if (STISTATUS_OK != AwgHrLoadWaveform(SLOT(*chan), PIN(*chan), fp->waveform, fp->with_len, fp->with,
                                          (fp->flags & flag_load_awghr_waveform_maxvolt ? fp->maxvolt : 0.0)))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


int load_awghr_waveform_m(const unsigned short *chan, const unsigned short cnt, const FP_load_awghr_waveform fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: load_awghr_waveform_m()");

  // for each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = load_awghr_waveform_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR DUT CLOCK
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_dut_clock_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_dut_clock *fp)
{
  // local variables
  DSPHR_PCLOCKMODE mode;
  double           frequency;
  short            i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_dut_clock_s()");

  // define mode and frequency
  frequency = AWGHR_MAX_FREQUENCY;
  mode = DSPHR_PCLOCK_OFF;
  if (fp->flags & flag_set_awghr_dut_clock_to)
  {
    frequency = fp->to;
    switch (fp->mode)
    {
      case sinewave:   mode = DSPHR_PCLOCK_SINE;   break;
      case squarewave: mode = DSPHR_PCLOCK_SQUARE; break;
    }
  }

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // set the clock
    if (STISTATUS_OK != AwgHrSetDutClock(SLOT(*chan), mode, frequency))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR DC OUTPUT
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_dc_output_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_dc_output *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_dc_output_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // set the DC output
    if (STISTATUS_OK != AwgHrSetDCOutput(SLOT(*chan), PIN(*chan), fp->dc_output))
      return AWGHR_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


int set_awghr_dc_output_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_dc_output fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_dc_output_m()");

  // for all channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = set_awghr_dc_output_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR GAIN
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_gain_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_gain *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_gain_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // set the gain
    if (STISTATUS_OK != AwgHrSetGain(SLOT(*chan), PIN(*chan), fp->gain))
      return AWGHR_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


int set_awghr_gain_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_gain fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_gain_m()");

  // for each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = set_awghr_gain_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR FILTER
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_filter_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_filter *fp)
{
  // local variables
  AWGHR_FILTERTYPE filter;
  short            i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_filter_s()");

  // define filter
  if (fp->flags & flag_set_awghr_filter_reconstruction)
    filter = AWGHR_FILTER_RECONSTRUCTION;
  else if (fp->flags & flag_set_awghr_filter_noise_reduction)
    filter = AWGHR_FILTER_NOISE_REDUCTION;
  else if (fp->flags & flag_set_awghr_filter_bandpass)
    filter = AWGHR_FILTER_BANDPASS;
  else
    filter = AWGHR_FILTER_BYPASS;
  
  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // set the filter
    if (STISTATUS_OK != AwgHrSetFilter(SLOT(*chan), PIN(*chan), filter))
      return AWGHR_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR MARKER
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_marker *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_marker_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // set marker
    if (STISTATUS_OK != AwgHrSetMarker(SLOT(*chan), PIN(*chan), (DSPHR_MARKERTYPE)fp->marker, fp->pattern, 1))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR OFFSET
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_offset_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_offset *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_offset_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // set the offset
    if (STISTATUS_OK != AwgHrSetOffset(SLOT(*chan), PIN(*chan), fp->offset))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


int set_awghr_offset_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_offset fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_offset_m()");

  // for each channel
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = set_awghr_offset_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR SAMPLE CLOCK
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_sample_clock_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_sample_clock *fp)
{
  // local variables
  DSPHR_CLOCKSELECT clock;
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_sample_clock_s()");

  // define clock line
  if (fp->flags & flag_set_awghr_sample_clock_sync)
    clock = (DSPHR_CLOCKSELECT)(DSPHR_CLOCK_SYNC_1 + fp->sync - 1);
  else if (fp->flags & flag_set_awghr_sample_clock_syncnum)
    clock = (DSPHR_CLOCKSELECT)(DSPHR_CLOCK_SYNC_1 + fp->syncnum - 1);

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // define clock line if syncref
    if (fp->flags & flag_set_awghr_sample_clock_syncref)
    {
      int line = 0;	//	evm_get_syncref_destination_line(fp->syncref, AWGHR1+ *chan -1);
      if (line <= 0 || line > 8)
        return AWGHR_INVALID_SYNCREF_STS;
      clock = (DSPHR_CLOCKSELECT)(DSPHR_CLOCK_SYNC_1 + line - 1);
    }

    // set the clock
    if (STISTATUS_OK != AwgHrSelectClock(SLOT(*chan), PIN(*chan), clock))
      return AWGHR_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR SAMPLE RATE
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_sample_rate_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_sample_rate *fp)
{
  // local variables
  DSPHR_CLOCKSELECT    clock;
  const unsigned short *chan_save, *chan_list;
  short                i, j;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_sample_rate_s()");

  // save channel list
  chan_save = chan;

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // select default clock
    clock = CHAN_A(*chan) ? DSPHR_CLOCK_A : DSPHR_CLOCK_B;

    // check if channel is B and channel A is in the list
    if (!CHAN_A(*chan))
    {
      chan_list = chan_save;
      for (j = 0 ; j < cnt ; j++, chan_list++)
        if (CHAN_A(*chan_list) && (SLOT(*chan_list) == SLOT(*chan)))
          clock = DSPHR_CLOCK_A;
    }

    // set the sample rate
    if (CHAN_A(*chan) || (clock == DSPHR_CLOCK_B))
      if (STISTATUS_OK != AwgHrSetClock(SLOT(*chan), CHAN_A(*chan) ? DSPHR_DDS_A : DSPHR_DDS_B, fp->sample_rate))
        return AWGHR_DRIVER_ERROR_STS;

    // select the clock
    if (STISTATUS_OK != AwgHrSelectClock(SLOT(*chan), PIN(*chan), clock))
      return AWGHR_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


int set_awghr_sample_rate_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_sample_rate fp[])
{
  // local variables
  int status;
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_sample_rate_m()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    status = set_awghr_sample_rate_s(chan, 1, &fp[i]);
    if (EXTM_PASS != status)
      return status;
  }
	
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// START AWGHR
//---------------------------------------------------------------------------------------------------------------------
int start_awghr_from_s(const unsigned short *chan, const unsigned short cnt, const FP_start_awghr_from *fp)
{
  // local variables
  DSPHR_TRIGGERSRC trigger;
  unsigned short   chan_list[AWGHR_MAX_CHANS];
  short            i, j;
  bool             chan_sync[AWGHR_MAX_CHANS];

  // debug information
  AWGHR_DEBUG("AWGHR: start_awghr_from_s()");

  // define trigger
  trigger = DSPHR_TRIGGER_CPU;
  if (fp->flags & flag_start_awghr_from_sync)
    trigger = (DSPHR_TRIGGERSRC)(DSPHR_TRIGGER_SYNC_1 + fp->sync - 1);
  else if (fp->flags & flag_start_awghr_from_syncnum)
    trigger = (DSPHR_TRIGGERSRC)(DSPHR_TRIGGER_SYNC_1 + fp->syncnum -1);
  else if ((fp->flags & flag_start_awghr_from_software_trigger) || (fp->flags & flag_start_awghr_from_sw_trigger))
    trigger = DSPHR_TRIGGER_SW;

  // save channel list
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // svae channel
    chan_list[i] = *chan;
  }

  // organize channel list (channel B first)
  for (i = 0 ; i < cnt ; i++)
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

  // stop all channels first
  for (i = 0 ; i < cnt ; i++)
    if (STISTATUS_OK != AwgHrStop(SLOT(chan_list[i]), PIN(chan_list[i])))
      return AWGHR_DRIVER_ERROR_STS;

  // for every channel
  for (i = 0 ; i < cnt ; i++)
  {
    // define trigger if syncref
    if (fp->flags & flag_start_awghr_from_syncref)
    {
      int line = 0;	//	evm_get_syncref_destination_line(fp->syncref, AWGHR1 + chan_list[i] - 1);
      if (line <= 0 || line > 8)
        return AWGHR_INVALID_SYNCREF_STS;
      trigger = (DSPHR_TRIGGERSRC)(DSPHR_TRIGGER_SYNC_1 + line - 1);
    }

    // start waveform
    if (STISTATUS_OK != AwgHrStart(SLOT(chan_list[i]), PIN(chan_list[i]), fp->waveform, trigger, 
                                   fp->flags & flag_start_awghr_from_loop ? fp->loop : 0, chan_sync[i]))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// STOP AWGHR 
//---------------------------------------------------------------------------------------------------------------------
int stop_awghr_stop_s(const unsigned short *chan, const unsigned short cnt, const FP_stop_awghr_stop *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: stop_awghr_stop_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // stop waveform
    if (STISTATUS_OK != AwgHrStop(SLOT(*chan), PIN(*chan)))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// UNLOAD AWGHR PATTERNS
//---------------------------------------------------------------------------------------------------------------------
int unload_awghr_waveforms_s(const unsigned short *chan, const unsigned short cnt, const FP_unload_awghr_waveforms *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: unload_awghr_waveform_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;
 
    // unload waveforms/patterns
    if (STISTATUS_OK != AwgHrUnloadWaveform(SLOT(*chan), PIN(*chan),
                                            fp->flags & flag_unload_awghr_waveforms_waveform ? fp->waveform : NULL))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// WAIT AWGHR TIMEOUT
//---------------------------------------------------------------------------------------------------------------------
int wait_awghr_timeout_s(const unsigned short *chan, const unsigned short cnt, const FP_wait_awghr_timeout *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: wait_awghr_timeout_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // wait for finish
    if (STISTATUS_OK != AwgHrWait(SLOT(*chan), PIN(*chan), fp->timeout))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}




//---------------------------------------------------------------------------------------------------------------------
// CALIBRATION 
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// LOAD AWGHR CAL FACTORS 
//---------------------------------------------------------------------------------------------------------------------
int load_awghr_cal_factors_s(const unsigned short *chan, const unsigned short cnt, const FP_load_awghr_cal_factors *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: load_awghr_cal_factors_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // set actual/nominal cal factors 
    if (STISTATUS_OK != AwgHrSetNominalCalFactors(SLOT(*chan), PIN(*chan),
                                                  fp->flags & flag_load_awghr_cal_factors_nominal ? true : false))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}




//---------------------------------------------------------------------------------------------------------------------
// LTX_INTERNAL_USE_ONLY
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// READ AWGHR LTX REG
//---------------------------------------------------------------------------------------------------------------------
int read_awghr_ltx_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_read_awghr_ltx_reg *fp)
{
  // local variables
  unsigned short value;
  int            push_error;
  short          i;
  
  // debug information
  AWGHR_DEBUG("AWGHR: read_awghr_ltx_reg_s()");

  // begin data transfer
  push_error = PUSH_START(cnt * sizeof (unsigned short));
  if (EXTM_PASS != push_error)
    return push_error;

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // read register
    ReadRegister(SLOT(*chan), fp->ltx_read_reg, &value, fp->flags & flag_read_awghr_ltx_reg_twice ? true : false);

    // transfer data
    push_error = PUSH_WORD(value);
    if (EXTM_PASS != push_error)
      return push_error;
  }

  // finish data transfer
  push_error = PUSH_END();
  if (EXTM_PASS != push_error)
    return push_error;
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR LTX REG
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_ltx_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghr_ltx_reg *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_ltx_reg_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // write the register
    WriteRegister(SLOT(*chan), fp->ltx_set_reg, fp->to_s);
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// LOAD AWGHR LTX WAVEFORM
//---------------------------------------------------------------------------------------------------------------------
int load_awghr_ltx_waveform_s(const unsigned short *chan, const unsigned short cnt,
                              const FP_load_awghr_ltx_waveform *fp)
{
  // local variables
  short i;

  // debug information
  AWGHR_DEBUG("AWGHR: load_awghr_ltx_waveform_s()");

  // for all channels
  for (i = 0 ; i < cnt ; i++, chan++)
  {
    // check channels
    if ((0 == *chan) || (AWGHR_MAX_CHANS < *chan))
      return AWGHR_INVALID_CHANNEL_STS;

    // load raw data
    if (STISTATUS_OK != AwgHrLoadData(SLOT(*chan), PIN(*chan), fp->ltx_waveform, fp->ltx_with_len, fp->ltx_with))
      return AWGHR_DRIVER_ERROR_STS;
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// SET AWGHR LTX DEBUG
//---------------------------------------------------------------------------------------------------------------------
int set_awghr_ltx_debug_s(const FP_set_awghr_ltx_debug *fp)
{
  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_ltx_debug_s()"); 

  // set/clear debug flag
  awghrDebug = (fp->flags & flag_set_awghr_ltx_debug_debug_on ? true : false);
  AwgHrDebug (fp->flags & flag_set_awghr_ltx_debug_debug_on ? true : false);
  
  // debug information
  AWGHR_DEBUG("AWGHR: set_awghr_ltx_debug_s()"); 

  return EXTM_PASS;
}



//---------------------------------------------------------------------------------------------------------------------
// AWGHR_DEBUG
//---------------------------------------------------------------------------------------------------------------------
void AWGHR_DEBUG(char *format, ...)
{
  // local variables
  va_list args;
  char    str[1000];

  // check if debug is on
  if (awghrDebug)
  {
    // process list
    va_start(args, format);
    vsprintf(str, format, args);
    va_end(args);

    // output message
    StiTraceForEnvision(str);
  }
}

