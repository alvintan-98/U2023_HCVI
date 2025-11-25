//--------------------------------------------------------------------------------------------------------------------
//	extm_qtmu_driver.cpp 
//	Copyright 2006, LTX Corporation, Westwood, MA
//  All Rights Reserved
//
//  Revision history:
//  2006-02-??       cheil      Created.
//--------------------------------------------------------------------------------------------------------------------

#include <float.h>
#include "extm_qtmu_driver.h"
#include "qtmu/extm_wrapper_auto.h"
#include "qtmu/extm_status_code_auto.h"
#include "Qtmu/QtmuIDriver.h"
#include "IDrivers.h"
#include "InitTester.h"
#include "mtplib/evx_typedefs.hxx"

// resources
#include "tester_resource.h"

inline unsigned int trigger_channel(unsigned int channel);
inline bool         isSupported(UINT slot);

#define RESOURCE(x) ((QTMU1_A + /*chan_list[x]*/ x-1))

//--------------------------------------------------------------------------------------------------------------------
// INITIALIZE QTMU
//--------------------------------------------------------------------------------------------------------------------

/*	Function for initialize_qtmu_initialize - non PC version	*/

int initialize_qtmu_channels_s(const unsigned short *chan, const unsigned short cnt, const FP_initialize_qtmu_channels *fp_initialize_qtmu_channels)
{
	int sts = EXTM_PASS;
    int total_chan;
    int i;
    unsigned int channels[QTMU_MAX_INPUTS];
    unsigned int channel;
    const FP_initialize_qtmu_channels *fp = fp_initialize_qtmu_channels;

    total_chan = 0;

	if (cnt == 0) {
      // No pin/channel was specified at the initialize statement.
      for (i = 0; i < QTMU_MAX_SIGNAL_INPUTS; i += QTMU_SIGNAL_INPUTS_PER_BOARD) {
        if (qtmu_map[i].slot != 0)
          QtmuInitialize(qtmu_map[i].slot);
      }
    }
    else {
      for (i = 0; i < cnt; i++) {
        // make sure all channels are in valid range
        if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
          return QTMU_INVALID_CHANNEL_STS;
        
        // make sure that the channel hardware is actually available in the tester configuration
        if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
          return QTMU_CHANNEL_NOT_AVAILABLE_STS;
      }

      // Pin/channel was specified at the initialize statement.
      // Just copy them to our internal "channels" variable
      for (i = 0; i < cnt; i++)
        channels[i] = chan[i];
      total_chan = i;

      for (i = 0; i < total_chan; i++) {
        // check if we want to connect the trigger path
        // instead of the actual signal path specified
        if (fp->flags & flag_initialize_qtmu_channels_trigger)
          channel = trigger_channel(channels[i]);
        else 
          channel = channels[i];
        
        QtmuDebugMessage("Initializing channel %d (Slot %d, pin %d)", channel, SLOT(channel), PIN(channel));
        
        // Call the initialization routine.
        if (QtmuInitialize(SLOT(channel), PIN(channel)) != STISTATUS_OK)
          return QTMU_INITIALIZE_ERROR_STS;
      }
    }
      
	return sts;
}

//--------------------------------------------------------------------------------------------------------------------
// CONNECT QTMU [DIRECT PATH | BUFFERED PATH]
//--------------------------------------------------------------------------------------------------------------------

/*	Function for connect_qtmu_path - non PC version	*/

int connect_qtmu_path_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_qtmu_path *fp_connect_qtmu_path)
{

  double      Filter     = FilterNotSpecified;
  double      MinVoltage = 0.0;
  double      MaxVoltage = 0.0;
  int         i;
  unsigned short channel;
  boolean FilterSpecified;
  eQtmuPath   SelectedPath   = InvalidPath;
  eQtmuFilter SelectedFilter = FilterNotSpecified;
  const FP_connect_qtmu_path *fp = fp_connect_qtmu_path;

  for (i = 0; i < cnt; i++) 
  {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) 
  {

    // check if we want to connect the trigger path
    // instead of the actual signal path specified
    if (fp->flags & flag_connect_qtmu_path_trigger)
      channel = trigger_channel(chan[i]);
    else 
      channel = chan[i];
      

    // check which path we want to connect to
    if (fp->flags & flag_connect_qtmu_path_direct)
      SelectedPath = DirectPath;
    else if (fp->flags & flag_connect_qtmu_path_buffered)
      SelectedPath = BufferedPath;
  //  else if (fp->flags & flag_connect_qtmu_path_timebus)
  //    SelectedPath = TimeBusPath;


    // Filter and voltage specification do not
    // apply for a timebus connection
    if (SelectedPath != TimeBusPath) 
	{

      // Now check if there is a filter selection
      // (convert it to double if necessary)
      FilterSpecified = true;
      if (fp->flags & flag_connect_qtmu_path_filterf) 
        Filter = (double) (fp->filterf);
      else if (fp->flags & flag_connect_qtmu_path_filterd)
        Filter = fp->filterd;
      else 
	  {
        FilterSpecified = false;
        SelectedFilter = FilterNotSpecified;
      }


      // Convert the user specified filter value to
      // known enumerations
      if (FilterSpecified) 
	  {
        // First check if the filter is within the valid range
        if ((Filter < QTMU_FILTER_MIN) || (Filter > QTMU_FILTER_MAX))
          return QTMU_INVALID_FILTER_STS;

        // Find the right filter enumeration
        if (Filter <= 100.0E3)
          SelectedFilter = Filter100KHz;
        else if (Filter <= 1.0E6)
          SelectedFilter = Filter1MHz;
        else if (Filter <= 10.0E6)
          SelectedFilter = Filter10MHz;
      }
      else 
	  {
        if (SelectedPath == BufferedPath) 
		{
          SelectedFilter = Filter10MHz;
          FilterSpecified = true;
        }
      }
      
      // Get the max voltage specified by the user
      if (fp->flags & flag_connect_qtmu_path_maxf)
        MaxVoltage = (double) fp->maxf;
      else if (fp->flags & flag_connect_qtmu_path_maxd)
        MaxVoltage = fp->maxd;

      // Get the min voltage specified by the user
      if (fp->flags & flag_connect_qtmu_path_minf)
        MinVoltage = (double) fp->minf;
      else if (fp->flags & flag_connect_qtmu_path_mind)
        MinVoltage = fp->mind;

      if (MinVoltage > MaxVoltage)
        return QTMU_MIN_VOLTAGE_GREATER_THAN_MAX_STS;
    }

    // Validate max voltage against selected path and if everything is ok
    // establish the connection
    switch (SelectedPath) 
	{
    case DirectPath:
      if ( ((MaxVoltage < QTMU_MIN_DIRECT_PATH_VOLTAGE) || (MaxVoltage > QTMU_MAX_DIRECT_PATH_VOLTAGE)) ||
           ((MinVoltage < QTMU_MIN_DIRECT_PATH_VOLTAGE) || (MinVoltage > QTMU_MAX_DIRECT_PATH_VOLTAGE)) )    
        return QTMU_DIRECT_PATH_VOLTAGE_OUT_OF_RANGE_STS;

      if(QtmuConnectDutPath(SLOT(channel), PIN(channel)) != STISTATUS_OK) 
        return QTMU_CONNECT_DUT_ERROR_STS;

      if (QtmuConnectDirectPath(SLOT(channel), PIN(channel), SelectedFilter, MinVoltage, MaxVoltage) != STISTATUS_OK) 
        return QTMU_DIRECT_PATH_CONNECTION_ERROR_STS;
      break;

    case BufferedPath:
      if ( ((MaxVoltage < QTMU_MIN_BUFFERED_PATH_VOLTAGE) || (MaxVoltage > QTMU_MAX_BUFFERED_PATH_VOLTAGE)) ||
           ((MinVoltage < QTMU_MIN_BUFFERED_PATH_VOLTAGE) || (MinVoltage > QTMU_MAX_BUFFERED_PATH_VOLTAGE)) )
        return QTMU_BUFFERED_PATH_VOLTAGE_OUT_OF_RANGE_STS;

      if(QtmuConnectDutPath(SLOT(channel), PIN(channel)) != STISTATUS_OK) 
        return QTMU_CONNECT_DUT_ERROR_STS;

      if (QtmuConnectBufferedPath(SLOT(channel), PIN(channel), SelectedFilter, MinVoltage, MaxVoltage) != STISTATUS_OK)
        return QTMU_BUFFERED_PATH_CONNECTION_ERROR_STS;
      break;
/*
    case TimeBusPath:
      if (QtmuConnectTimeBus(SLOT(channel), PIN(channel)) != STISTATUS_OK)
        return QTMU_TIMEBUS_CONNECTION_ERROR_STS;
      break;
*/
    default:
      return QTMU_INTERNAL_DRIVER_ERROR_STS;
      break;
    }

  }
    IDriver::WaituSec(QTMU_RELAY_DELAY);
  return EXTM_PASS;
}
   
/*	Function for connect_qtmu_path - PC version	*/

int connect_qtmu_path_m(const unsigned short *chan, const unsigned short cnt, const FP_connect_qtmu_path fp_connect_qtmu_path[])
{
  int i;
  int sts = EXTM_PASS;

  for (i = 0 ; i < cnt ; i++, chan++)
    {
    sts = connect_qtmu_path_s(chan, 1, &fp_connect_qtmu_path[i]);
    if (sts != EXTM_PASS)
      return sts;
  }

  return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// DISCONNECT QTMU
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for disconnect_qtmu_path - non PC version	*/

int disconnect_qtmu_path_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_qtmu_path *fp_disconnect_qtmu_path)
{
	int sts = EXTM_PASS;
    int total_chan;
    int i;
    unsigned int channels[QTMU_MAX_INPUTS];
    unsigned int channel;
    const FP_disconnect_qtmu_path *fp = fp_disconnect_qtmu_path;

    total_chan = 0;
	if (cnt == 0) {
      // No pin/channel was specified at the disconnect statement.
      // This means we need to figure out all the channels that
      // are currently present
      for (i = 1; i <= QTMU_MAX_INPUTS; i++)
        if (qtmu_map[i-1].slot != 0)
          channels[total_chan++] = i;
    }
    else {
      for (i = 0; i < cnt; i++) {
        // make sure all channels are in valid range
        if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
          return QTMU_INVALID_CHANNEL_STS;

        // make sure that the channel hardware is actually available in the tester configuration
        if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
          return QTMU_CHANNEL_NOT_AVAILABLE_STS;
      }

      for (i = 0; i < cnt; i++)
        channels[i] = chan[i];
      total_chan = i;
    }

    for (i = 0; i < total_chan; i++) {
      // check if we want to connect the trigger path
      // instead of the actual signal path specified
      if (fp->flags & flag_disconnect_qtmu_path_trigger)
        channel = trigger_channel(channels[i]);
      else 
        channel = channels[i];

       QtmuDebugMessage("Disconnecting channel %d (Slot %d, pin %d)", channel, SLOT(channel), PIN(channel));

       // Disconnect
       if (QtmuDisconnectPath(SLOT(channel), PIN(channel)) != STISTATUS_OK)
         return QTMU_DISCONNECT_ERROR_STS;
    }
    IDriver::WaituSec(QTMU_RELAY_DELAY);  
	return sts;

}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU LEVEL
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_level - non PC version	*/

int set_qtmu_level_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_level *fp_set_qtmu_level)
{
  int sts = EXTM_PASS;
  const FP_set_qtmu_level *fp = fp_set_qtmu_level;
  int i;
  double voh       = 0.0;
  double voh_hyst  = 0.0;
  double vol       = 0.0;
  double vol_hyst  = 0.0;
  double vhyst     = 0.0;

  bool voh_specified;
  bool voh_hyst_specified;
  bool vol_specified;
  bool vol_hyst_specified;
  bool vhyst_specified;

  // This routine takes care only of signal inputs
  // (trigger levels are taken care of in set_qtmu_trigger_level)

  for (i = 0; i < cnt; i++) {
    // Make sure the user didn't specify a trigger channel
    if (chan[i] == 0 || chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_INVALID_SIGNAL_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {

    // Assume all options were specified.
    // We'll figure out which ones weren't.
    voh_specified       = true;
    voh_hyst_specified  = true;
    vol_specified       = true;
    vol_hyst_specified  = true;
    vhyst_specified     = true;

    // Check if voh was specified 
    if (fp->flags & flag_set_qtmu_level_vohf)
      voh = (double) fp->vohf;
    else if (fp->flags & flag_set_qtmu_level_vohd)
      voh = fp->vohd;
    else 
      voh_specified = false;

    if (voh_specified) {
      // Check if VOH is within an allowable range
      if ((voh < QTMU_MIN_VOH) || (voh > QTMU_MAX_VOH))
        return QTMU_VOH_OUT_OF_RANGE_STS;
      else  
        // If it is a valid value, cache it in the driver
        // for later use
        QtmuSetVoh(SLOT(chan[i]), PIN(chan[i]), voh);
    }   

    // Check if voh_hyst was specified
    if (fp->flags & flag_set_qtmu_level_voh_hystf)
      voh_hyst = (double) fp->voh_hystf;
    else if (fp->flags & flag_set_qtmu_level_voh_hystd)
      voh_hyst = fp->voh_hystd;
    else 
      voh_hyst_specified = false;

    if (voh_hyst_specified) {
        // cache it in the driver check if valid in driver based on 2.8V 25V 100V path
       QtmuSetVohHyst(SLOT(chan[i]), PIN(chan[i]), voh_hyst);
    }

    // Check if vol was specified
    if (fp->flags & flag_set_qtmu_level_volf)
      vol = (double) fp->volf;
    else if (fp->flags & flag_set_qtmu_level_vold)
      vol = fp->vold;
    else 
      vol_specified = false;

    if (vol_specified) {
       // Check if VOL is within an allowable range
      if ((vol < QTMU_MIN_VOL) || (vol > QTMU_MAX_VOL))
        return QTMU_VOL_OUT_OF_RANGE_STS;
      else  
        // If it is a valid value, cache it in the driver
        // for later use
        QtmuSetVol(SLOT(chan[i]), PIN(chan[i]), vol);
    }

    // Check if vol_hyst was specified
    if (fp->flags & flag_set_qtmu_level_vol_hystf)
      vol_hyst = (double) fp->vol_hystf;
    else if (fp->flags & flag_set_qtmu_level_voh_hystd)
      vol_hyst = fp->vol_hystd;
    else 
      vol_hyst_specified = false;

    if (vol_hyst_specified) {
        // cache it in the driver check if valid in driver based on 2.8V 25V 100V path
        QtmuSetVolHyst(SLOT(chan[i]), PIN(chan[i]), vol_hyst);
    }

    // Check if vhyst was specified
    if (fp->flags & flag_set_qtmu_level_vhystf)
      vhyst = (double) fp->vhystf;
    else if (fp->flags & flag_set_qtmu_level_vhystd)
      vhyst = fp->vhystd;
    else 
      vhyst_specified = false;
    
    if (vhyst_specified) {
      // The idea here is that either VOH_HYST or VOL_HYST
      // superseeds the value specified by VHYST
      if (!voh_hyst_specified) {
          // Cache VHYST as VOH_HYST check if valid in driver based on 2.8V 25V 100V path
          voh_hyst = vhyst;
          QtmuSetVohHyst(SLOT(chan[i]), PIN(chan[i]), voh_hyst);
      }

      if (!vol_hyst_specified) {
          // Cache VHYST as VOH_HYST check if valid in driver based on 2.8V 25V 100V path
          vol_hyst = vhyst;
          QtmuSetVolHyst(SLOT(chan[i]), PIN(chan[i]), vol_hyst); 
      }
    }   
  }
  return sts;
}

/*	Function for set_qtmu_level - PC version	*/

int set_qtmu_level_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_level fp_set_qtmu_level[])
{
	int sts = EXTM_PASS;
    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_level_s(chan, 1, &fp_set_qtmu_level[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TRIGGER LEVEL
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_trigger_level - non PC version	*/

int set_qtmu_trigger_level_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_trigger_level *fp_set_qtmu_trigger_level)
{
  int sts = EXTM_PASS;
  const FP_set_qtmu_trigger_level *fp = fp_set_qtmu_trigger_level;
  double vtrig = 0.0;
  double vhyst = 0.0;
  bool vtrig_specified = true;
  bool vhyst_specified = true;
  unsigned short channel;
  int i;


  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }


  for (i = 0; i < cnt; i++) {
    // check if we want to connect the trigger path
    // instead of the actual signal path specified
    if (fp->flags & flag_set_qtmu_trigger_level_trigger) 
        channel = trigger_channel(chan[i]);
      else 
        channel = chan[i];
    
    // Make sure the user didn't specify a signal channel
    if (channel <= QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_INVALID_TRIGGER_CHANNEL_STS;

    // Check if vtrig was specified
    if (fp->flags & flag_set_qtmu_trigger_level_vtrigf)
      vtrig = (double) fp->vtrigf;
    else if (fp->flags & flag_set_qtmu_trigger_level_vtrigd)
      vtrig = fp->vtrigd;
    else 
      vtrig_specified = false;

    if (vtrig_specified) {
      // Cache VTRIG in the driver check if valid in driver based on 2.8V 25V 100V path
      QtmuSetVtrig(SLOT(channel), PIN(channel), vtrig);
    }

    // Check if vhyst was specified
    if (fp->flags & flag_set_qtmu_trigger_level_vhystf)
      vhyst = (double) fp->vhystf;
    else if (fp->flags & flag_set_qtmu_trigger_level_vhystd)
      vhyst = fp->vhystd;
    else 
      vhyst_specified = false;
 
    if (vhyst_specified) {
      // Cache VHYST in the driver check if valid in driver based on 2.8V 25V 100V path
      QtmuSetTrigHyst(SLOT(channel), PIN(channel), vhyst);
    }

  }
  return sts;
}

/*	Function for set_qtmu_trigger_level - PC version	*/

int set_qtmu_trigger_level_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_trigger_level fp_set_qtmu_trigger_level[])
{
	int sts = EXTM_PASS;

    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_trigger_level_s(chan, 1, &fp_set_qtmu_trigger_level[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}


//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TO MEASURE [RISE | FALL] TIME
//------------------------------------------------------------------------------------------------------------------------------------

int set_qtmu_rise_fall_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_rise_fall_mode *fp_set_qtmu_rise_fall_mode)
{
  int i;
  unsigned int Samples;
  const FP_set_qtmu_rise_fall_mode *fp = fp_set_qtmu_rise_fall_mode;
  QtmuRiseParameters rise_mode_parameters;
  QtmuFallParameters fall_mode_parameters;
  
  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We only accept measurements on signal inputs
    if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_MEASUREMENT_ON_TRIGGER_STS;
  }

  for (i = 0; i < cnt; i++) {
    
    // Check if the user specified a number of samples
    if (fp->flags & flag_set_qtmu_rise_fall_mode_samplesw)
		if(isSupported(SLOT(chan[i])))
			Samples = fp->samplesw;
		else
			return QTMU_AUTORETRIG_NOT_SUPPORTED_BY_HDWR_STS;     
    else if (fp->flags & flag_set_qtmu_rise_fall_mode_sampleslw)
		if(isSupported(SLOT(chan[i])))
			Samples = fp->sampleslw;
		else
			return QTMU_AUTORETRIG_NOT_SUPPORTED_BY_HDWR_STS;  
    else    
      // Assume a single sample as the default
      Samples = 1;

    if (Samples > TMU_MAX_RISE_FALL_SAMPLES) 
      return QTMU_INVALID_NUMBER_OF_SAMPLES_STS;

    // If the user wants a rise time measurement...
    if (fp->flags & flag_set_qtmu_rise_fall_mode_rise) {
      rise_mode_parameters.Samples = Samples;
      QtmuSetRiseMeasurementMode(SLOT(chan[i]), PIN(chan[i]), &rise_mode_parameters);
    }
    // It must be a fall time measurement
    else if (fp->flags & flag_set_qtmu_rise_fall_mode_fall) {
      fall_mode_parameters.Samples = Samples;
      QtmuSetFallMeasurementMode(SLOT(chan[i]), PIN(chan[i]), &fall_mode_parameters);
    }
  }

  return EXTM_PASS;
}

int set_qtmu_rise_fall_mode_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_rise_fall_mode fp_set_qtmu_rise_fall_mode[])
{
	int sts = EXTM_PASS;

    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_rise_fall_mode_s(chan, 1, &fp_set_qtmu_rise_fall_mode[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TO MEASURE PULSE WIDTH
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_pulse_width_mode - non PC version	*/

int set_qtmu_pulse_width_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_pulse_width_mode *fp_set_qtmu_pulse_width_mode)
{
  int i;
  const FP_set_qtmu_pulse_width_mode *fp = fp_set_qtmu_pulse_width_mode;
  QtmuPulseWidthParameters pulse_width_parameters;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We only accept measurements on signal inputs
    if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_MEASUREMENT_ON_TRIGGER_STS;
  }

  for (i = 0; i < cnt; i++) {

    // Take care of the starting edge
    if (fp->flags & flag_set_qtmu_pulse_width_mode_rising)
      pulse_width_parameters.StartEdge = RisingEdge;
    else if (fp->flags & flag_set_qtmu_pulse_width_mode_falling)
      pulse_width_parameters.StartEdge = FallingEdge;
    else
      // Use rising edge as the default if not specified
      pulse_width_parameters.StartEdge = RisingEdge;

    // Now take care of the starting comparator
    if (fp->flags & flag_set_qtmu_pulse_width_mode_start_voh)
      pulse_width_parameters.StartThreshold = Voh;
    else if (fp->flags & flag_set_qtmu_pulse_width_mode_start_vol)
      pulse_width_parameters.StartThreshold = Vol;
    else
      // Use VOH as the default
      pulse_width_parameters.StartThreshold = Voh;

    // Ending comparator
    if (fp->flags & flag_set_qtmu_pulse_width_mode_end_voh)
      pulse_width_parameters.StopThreshold = Voh;
    else if (fp->flags & flag_set_qtmu_pulse_width_mode_end_vol)
      pulse_width_parameters.StopThreshold = Vol;
    else
      // Use VOH as the default
      pulse_width_parameters.StopThreshold = Voh;

    // Finally find out how many samples
    if (fp->flags & flag_set_qtmu_pulse_width_mode_samplesw)
		if(isSupported(SLOT(chan[i])))
			pulse_width_parameters.Samples = fp->samplesw;
		else
			return QTMU_AUTORETRIG_NOT_SUPPORTED_BY_HDWR_STS;      
    else if (fp->flags & flag_set_qtmu_pulse_width_mode_sampleslw)
		if(isSupported(SLOT(chan[i])))
			pulse_width_parameters.Samples = fp->sampleslw;
		else
			return QTMU_AUTORETRIG_NOT_SUPPORTED_BY_HDWR_STS;
    else
      // Use 1 as the default
      pulse_width_parameters.Samples = 1;

    if (pulse_width_parameters.Samples > TMU_MAX_PULSE_WIDTH_SAMPLES) 
      return QTMU_INVALID_NUMBER_OF_SAMPLES_STS;

    QtmuSetPulseWidthMode(SLOT(chan[i]), PIN(chan[i]), &pulse_width_parameters);
  }
  
  return EXTM_PASS;

}

/*	Function for set_qtmu_pulse_width_mode - PC version	*/

int set_qtmu_pulse_width_mode_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_pulse_width_mode fp_set_qtmu_pulse_width_mode[])
{
	int sts = EXTM_PASS;

    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_pulse_width_mode_s(chan, 1, &fp_set_qtmu_pulse_width_mode[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TO MEASURE FREQUENCY
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_frequency_mode - non PC version	*/

int set_qtmu_frequency_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_frequency_mode *fp_set_qtmu_frequency_mode)
{
  int i;
  unsigned int chan_mod;
  const FP_set_qtmu_frequency_mode *fp = fp_set_qtmu_frequency_mode;
  QtmuFrequencyParameters frequency_parameters;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We only accept measurements on signal inputs
    if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_MEASUREMENT_ON_TRIGGER_STS;
  }

  for (i = 0; i < cnt; i++) {

    // Check if rising/falling edge was specified
    if (fp->flags & flag_set_qtmu_frequency_mode_rising)
      frequency_parameters.StartEdge = RisingEdge;
    else if (fp->flags & flag_set_qtmu_frequency_mode_falling)
      frequency_parameters.StartEdge = FallingEdge;
    else
      // Use rising edge as default
      frequency_parameters.StartEdge = RisingEdge;

    // Use VOH as default
    frequency_parameters.StartThreshold = Voh;

    // Check over how many evetns we need to measure per sample
    if (fp->flags & flag_set_qtmu_frequency_mode_averagew)
		 frequency_parameters.EventsPerSample = fp->averagew;   

    else if (fp->flags & flag_set_qtmu_frequency_mode_averagelw)
			frequency_parameters.EventsPerSample = fp->averagelw;
    else
      // Use 1 cycle as default
      frequency_parameters.EventsPerSample = 1;

    if (frequency_parameters.EventsPerSample > TMU_MAX_FREQUENCY_EVENTS)
      return QTMU_INVALID_NUMBER_OF_EVENTS_STS;

    // Check for mux mode
    if (fp->flags & flag_set_qtmu_frequency_mode_mux)
		if(isSupported(SLOT(chan[i])))
			frequency_parameters.MuxMode = true;
		else
			return QTMU_MUX_NOT_SUPPORTED_BY_HDWR_STS;
    else
      frequency_parameters.MuxMode = false;

    if (frequency_parameters.MuxMode) {
      // Allow mux mode only on odd-numbered *QTMU* channels (i.e. internal channels 1,2,5,6,9,10, etc)
      chan_mod = chan[i] % 4;
      if ( (chan_mod == 0) || (chan_mod == 3) )
        return QTMU_MUX_MODE_ON_INVALID_CHANNEL_STS;
    }
      
    // Use 1 sample as default
    frequency_parameters.Samples = 1;

    if (frequency_parameters.Samples > TMU_MAX_FREQUENCY_SAMPLES) 
      return QTMU_INVALID_NUMBER_OF_SAMPLES_STS;

    QtmuSetFrequencyMode(SLOT(chan[i]), PIN(chan[i]), &frequency_parameters);

  }

  return EXTM_PASS;
}

/*	Function for set_qtmu_frequency_mode - PC version	*/

int set_qtmu_frequency_mode_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_frequency_mode fp_set_qtmu_frequency_mode[])
{
	int sts = EXTM_PASS;

    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_frequency_mode_s(chan, 1, &fp_set_qtmu_frequency_mode[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TO MEASURE PERIOD
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_period_mode - non PC version	*/

int set_qtmu_period_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_period_mode *fp_set_qtmu_period_mode)
{
  int i;
  unsigned int chan_mod;
  const FP_set_qtmu_period_mode *fp = fp_set_qtmu_period_mode;
  QtmuPeriodParameters period_parameters;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We only accept measurements on signal inputs
    if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_MEASUREMENT_ON_TRIGGER_STS;
  }

  for (i = 0; i < cnt; i++) {

    // Check if rising/falling edge was specified
    if (fp->flags & flag_set_qtmu_period_mode_rising)
      period_parameters.StartEdge = RisingEdge;
    else if (fp->flags & flag_set_qtmu_period_mode_falling)
      period_parameters.StartEdge = FallingEdge;
    else
      // Use rising edge as default
      period_parameters.StartEdge = RisingEdge;

    // Use VOH as default
    period_parameters.StartThreshold = Voh;

    // Check over how many events we need to measure
    if (fp->flags & flag_set_qtmu_period_mode_averagew)
		period_parameters.EventsPerSample = fp->averagew;
    else if (fp->flags & flag_set_qtmu_period_mode_averagelw)
		period_parameters.EventsPerSample = fp->averagelw;
    else
      // Use 1 cycle as default
      period_parameters.EventsPerSample = 1;

    if (period_parameters.EventsPerSample > TMU_MAX_PERIOD_EVENTS)
      return QTMU_INVALID_NUMBER_OF_EVENTS_STS;

    // Check for mux mode
    if (fp->flags & flag_set_qtmu_period_mode_mux)
		if(isSupported(SLOT(chan[i])))
			period_parameters.MuxMode = true;
		else
			return QTMU_MUX_NOT_SUPPORTED_BY_HDWR_STS;
    else
      period_parameters.MuxMode = false;
      
    if (period_parameters.MuxMode) {
      // Allow mux mode only on odd-numbered *QTMU* channels (i.e. internal channels 1,2,5,6,9,10, etc)
      chan_mod = chan[i] % 4;
      if ( (chan_mod == 0) || (chan_mod == 3) )
        return QTMU_MUX_MODE_ON_INVALID_CHANNEL_STS;
    }

    period_parameters.Samples = 1;

    if (period_parameters.Samples > TMU_MAX_PERIOD_SAMPLES) 
      return QTMU_INVALID_NUMBER_OF_SAMPLES_STS;
    
    QtmuSetPeriodMode(SLOT(chan[i]), PIN(chan[i]), &period_parameters);

  }
  return EXTM_PASS;
}

/*	Function for set_qtmu_period_mode - PC version	*/

int set_qtmu_period_mode_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_period_mode fp_set_qtmu_period_mode[])
{
	int sts = EXTM_PASS;

    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_period_mode_s(chan, 1, &fp_set_qtmu_period_mode[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TO MEASURE DUTY CYCLE
//------------------------------------------------------------------------------------------------------------------------------------
//

/*	Function for set_qtmu_duty_cycle_mode - non PC version	*/

int set_qtmu_duty_cycle_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_duty_cycle_mode *fp_set_qtmu_duty_cycle_mode)
{
  int i;
  unsigned int chan_mod;
  const FP_set_qtmu_duty_cycle_mode *fp = fp_set_qtmu_duty_cycle_mode;
  QtmuDutyCycleParameters duty_cycle_parameters;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We only accept measurements on signal inputs
    if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_MEASUREMENT_ON_TRIGGER_STS;
  }

  for (i = 0; i < cnt; i++) {

    // Check if rising/falling edge was specified
    if (fp->flags & flag_set_qtmu_duty_cycle_mode_rising)
      duty_cycle_parameters.StartEdge = RisingEdge;
    else if (fp->flags & flag_set_qtmu_duty_cycle_mode_falling)
      duty_cycle_parameters.StartEdge = FallingEdge;
    else
      // Use rising edge as default 
      duty_cycle_parameters.StartEdge = RisingEdge;

    duty_cycle_parameters.StartThreshold = Voh;

    // Check over how many events we need to measure
    if (fp->flags & flag_set_qtmu_duty_cycle_mode_averagew)
		duty_cycle_parameters.EventsPerSample = fp->averagew;
    else if (fp->flags & flag_set_qtmu_duty_cycle_mode_averagelw)
		duty_cycle_parameters.EventsPerSample = fp->averagelw;
    else
      // Use 1 cycle as default
      duty_cycle_parameters.EventsPerSample = 1;

    if(IsQtmp(SLOT(chan[i])))
    {
        if (duty_cycle_parameters.EventsPerSample > TMU_MAX_DUTY_CYCLE_EVENTS)
            return QTMU_INVALID_NUMBER_OF_EVENTS_STS;
    }
    else
    {
         if (duty_cycle_parameters.EventsPerSample > TMU_MAX_DUTY_CYCLE_EVENTS_OLD)
            return QTMU_INVALID_NUMBER_OF_EVENTS_STS; 
    } 
	         

    // Check for mux mode
    if (fp->flags & flag_set_qtmu_duty_cycle_mode_mux)
		if(isSupported(SLOT(chan[i])))
			duty_cycle_parameters.MuxMode = true;
		else
			return QTMU_MUX_NOT_SUPPORTED_BY_HDWR_STS;
    else
      duty_cycle_parameters.MuxMode = false;
      
    if (duty_cycle_parameters.MuxMode) {
      // Allow mux mode only on odd-numbered *QTMU* channels (i.e. internal channels 1,2,5,6,9,10, etc)
      chan_mod = chan[i] % 4;
      if ( (chan_mod == 0) || (chan_mod == 3) )
        return QTMU_MUX_MODE_ON_INVALID_CHANNEL_STS;
    }

    // Use 1 sample as default
    duty_cycle_parameters.Samples = 1;
    
    if (duty_cycle_parameters.Samples > TMU_MAX_DUTY_CYCLE_SAMPLES) 
      return QTMU_INVALID_NUMBER_OF_SAMPLES_STS;

    QtmuSetDutyCycleMode(SLOT(chan[i]), PIN(chan[i]), &duty_cycle_parameters);

  }
  return EXTM_PASS;
}

/*	Function for set_qtmu_duty_cycle_mode - PC version	*/

int set_qtmu_duty_cycle_mode_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_duty_cycle_mode fp_set_qtmu_duty_cycle_mode[])
{
	int sts = EXTM_PASS;

    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_duty_cycle_mode_s(chan, 1, &fp_set_qtmu_duty_cycle_mode[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TO MEASURE DELAY
//------------------------------------------------------------------------------------------------------------------------------------
//

/*	Function for set_qtmu_delay_mode - non PC version	*/

int set_qtmu_delay_mode_s(const unsigned short *chan1, const unsigned short cnt1, const unsigned short *chan2, const unsigned short cnt2, const FP_set_qtmu_delay_mode *fp_set_qtmu_delay_mode)
{
  int i;
  const  FP_set_qtmu_delay_mode *fp = fp_set_qtmu_delay_mode;
  unsigned int ReferenceChannelSlot = 0;
  QtmuDelayParameters delay_parameters;

  // make sure all channels are in valid range
  for (i = 0; i < cnt1; i++) {
    if ((chan1[i] == 0) || (chan1[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan1[i]) == 0) || PIN(chan1[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We only accept measurements on signal inputs
    if (chan1[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_MEASUREMENT_ON_TRIGGER_STS;
  }

  for (i = 0; i < cnt2; i++) {
    if ((chan2[i] == 0) || (chan2[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan2[i]) == 0) || PIN(chan2[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We only accept measurements on signal inputs
    if (chan2[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_MEASUREMENT_ON_TRIGGER_STS;
  }

  for (i = 0; i < cnt2; i++) {
    
    // Check at what edge we will be stopping the measurement
    // (that's the edge specified for the channel we are measuring)
    if (fp->flags & flag_set_qtmu_delay_mode_rising2)
      delay_parameters.StopEdge = RisingEdge;
    else if (fp->flags & flag_set_qtmu_delay_mode_falling2)
      delay_parameters.StopEdge = FallingEdge;
    else
      // Assume rising edge if not specified
      delay_parameters.StopEdge = RisingEdge;

    // Check what comparator level to use in the channel 
    // we are measuring
    if (fp->flags & flag_set_qtmu_delay_mode_voh2)
      delay_parameters.StopThreshold = Voh;
    else if (fp->flags & flag_set_qtmu_delay_mode_vol2)
      delay_parameters.StopThreshold = Vol;
    else
      delay_parameters.StopThreshold = Voh;

    // Cache the pin that will be used as the reference
    if (cnt1 == 1) {
      delay_parameters.ReferenceChannel = PIN(*chan1);
      ReferenceChannelSlot = SLOT(*chan1);
    }
    else {
      delay_parameters.ReferenceChannel = PIN(chan1[i]);
      ReferenceChannelSlot = SLOT(chan1[i]);
    }


    if (SLOT(chan2[i]) == ReferenceChannelSlot) { 
      if (PIN(chan2[i]) != delay_parameters.ReferenceChannel) {
        if (PIN(chan2[i]) % 2) {
          // This means that the channel is on the start path
          // The reference channel can only be on the associated stop path
          // or be the same (i.e., reference is the same as the channel we are
          // measuring
          if (PIN(chan2[i])+1 != delay_parameters.ReferenceChannel)
            return QTMU_INVALID_DELAY_MEASUREMENT_PAIR_STS;
        }
        else {
          // The channel is on the stop path so the reference channel
          // has to be on the associated start path
          if (PIN(chan2[i]-1) != delay_parameters.ReferenceChannel)
            return QTMU_INVALID_DELAY_MEASUREMENT_PAIR_STS;
        }
      }
    }
    else {
      // Channels have to be on the same card for this measurement to work
      return QTMU_INVALID_DELAY_MEASUREMENT_PAIR_STS;
    }

    // Check at which edge we should start the measurement
    if (fp->flags & flag_set_qtmu_delay_mode_rising1)
      delay_parameters.StartEdge = RisingEdge;
    else if (fp->flags & flag_set_qtmu_delay_mode_falling1)
      delay_parameters.StartEdge = FallingEdge;
    else
      // Assume rising edge if not specified
      delay_parameters.StartEdge = RisingEdge;
   
    // Check which comparator level we should use to start
    // the measurement
    if (fp->flags & flag_set_qtmu_delay_mode_voh1)
      delay_parameters.StartThreshold = Voh;
    else if (fp->flags & flag_set_qtmu_delay_mode_vol1)
      delay_parameters.StartThreshold = Vol;
    else
      // USe VOH if not specified
      delay_parameters.StartThreshold = Voh;

    // Find out how many samples to obtain
    if (fp->flags & flag_set_qtmu_delay_mode_samplesw)
	{
		if(isSupported(SLOT(chan2[i])))
			delay_parameters.Samples = fp->samplesw;
		else
			return QTMU_AUTORETRIG_NOT_SUPPORTED_BY_HDWR_STS;
	}

    else if (fp->flags &  flag_set_qtmu_delay_mode_sampleslw)
	{
		if(isSupported(SLOT(chan2[i])))
			delay_parameters.Samples = fp->sampleslw;
		else
			return QTMU_AUTORETRIG_NOT_SUPPORTED_BY_HDWR_STS;
	}
      
    else
      // If not specified, assume the user wants only one sample
      delay_parameters.Samples = 1;
     
    if (delay_parameters.Samples > TMU_MAX_DELAY_SAMPLES) 
      return QTMU_INVALID_NUMBER_OF_SAMPLES_STS;

    QtmuSetDelayMode(SLOT(chan2[i]), PIN(chan2[i]), &delay_parameters);
    
  }

  return EXTM_PASS;
}

/*	Function for set_qtmu_delay_mode - PC version	*/

int set_qtmu_delay_mode_m(const unsigned short *chan1, const unsigned short cnt1, const unsigned short *chan2, const unsigned short cnt2, const FP_set_qtmu_delay_mode fp_set_qtmu_delay_mode[])
{
	int sts = EXTM_PASS;

    int i;

    if ((cnt1 != cnt2) && (cnt2 != 1))
      return QTMU_DELAY_PIN_COUNT_MISMATCH_STS;

    for (i = 0 ; i < cnt1 ; i++, chan1++) {
      if (cnt2 == 1)
        sts = set_qtmu_delay_mode_s(chan1, 1, chan2, 1, &fp_set_qtmu_delay_mode[i]);
      else
        sts = set_qtmu_delay_mode_s(chan1, 1, chan2+i, 1, &fp_set_qtmu_delay_mode[i]);

      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TO DIGITIZE EVENTS
//------------------------------------------------------------------------------------------------------------------------------------
//

/*	Function for set_qtmu_ted_mode - non PC version	*/

int set_qtmu_ted_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_ted_mode *fp_set_qtmu_ted_mode)
{

    
  int i;
  unsigned int chan_mod;
  const  FP_set_qtmu_ted_mode *fp = fp_set_qtmu_ted_mode;
  QtmuTEDParameters TED_parameters;

  // make sure all channels are in valid range
  for (i = 0; i < cnt; i++) {
  
    if(!isSupported(SLOT(chan[i])))
        return QTMU_NOT_SUPPORTED_BY_HDWR_STS;
      
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We only accept measurements on signal inputs
    if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_MEASUREMENT_ON_TRIGGER_STS;
  }

  for (i = 0; i < cnt; i++) {    

    // Find out how many events to digitize
    if (fp->flags & flag_set_qtmu_ted_mode_digitizew) 
      TED_parameters.Events = fp->digitizew;
    else
      TED_parameters.Events = fp->digitizelw;
    
    if(IsQtmp(SLOT(chan[i])))
    {
        if ( TED_parameters.Events > TMU_MAX_TED_EVENTS)
            return QTMU_INVALID_TED_EVENT_CAPTURE_SIZE_STS;
    }
    else
    {
        if ( TED_parameters.Events > TMU_MAX_TED_EVENTS_OLD)
            return QTMU_INVALID_TED_EVENT_CAPTURE_SIZE_STS; 
    }   
    
    // Check if the user wants absolute or relative time
    if (fp->flags & flag_set_qtmu_ted_mode_absolute)
      TED_parameters.TimeFormat = TimeAbsolute;
    else if (fp->flags & flag_set_qtmu_ted_mode_relative)
      TED_parameters.TimeFormat = TimeRelative;
    else
      TED_parameters.TimeFormat = TimeAbsolute;
    
    // Find the starting edge
    if (fp->flags & flag_set_qtmu_ted_mode_rising)
      TED_parameters.StartEdge = RisingEdge;
    else if (fp->flags & flag_set_qtmu_ted_mode_falling)
      TED_parameters.StartEdge = FallingEdge;
    else 
      TED_parameters.StartEdge = RisingEdge;

    // Use VOH as default
    TED_parameters.Threshold = Voh;      


    // Check if we want muxed mode
    if (fp->flags & flag_set_qtmu_ted_mode_mux)
		if(isSupported(SLOT(chan[i])))
			TED_parameters.MuxMode = true;
		else
			return QTMU_MUX_NOT_SUPPORTED_BY_HDWR_STS;
    else
      TED_parameters.MuxMode = false;

    if (TED_parameters.MuxMode) {
      // Allow mux mode only on odd-numbered *QTMU* channels (i.e. internal channels 1,2,5,6,9,10, etc)
      chan_mod = chan[i] % 4;
      if ( (chan_mod == 0) || (chan_mod == 3) )
        return QTMU_MUX_MODE_ON_INVALID_CHANNEL_STS;
    }

     QtmuSetTEDMode(SLOT(chan[i]), PIN(chan[i]), &TED_parameters);
 }


  return EXTM_PASS;
}

/*	Function for set_qtmu_ted_mode - PC version	*/

int set_qtmu_ted_mode_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_ted_mode fp_set_qtmu_ted_mode[])
{
	int sts = EXTM_PASS;

    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_ted_mode_s(chan, 1, &fp_set_qtmu_ted_mode[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU TO ARM
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_arm_mode - non PC version	*/

int set_qtmu_arm_mode_s(const unsigned short *chan1, const unsigned short cnt1, const unsigned short *chan2, const unsigned short cnt2, const FP_set_qtmu_arm_mode *fp_set_qtmu_arm_mode)
{
  int i;
  const FP_set_qtmu_arm_mode *fp = fp_set_qtmu_arm_mode;
  QtmuArmParameters Arm;
  unsigned int ArmingChannel;
  unsigned int AssociatedStartChannel;
  unsigned int AssociatedStopChannel;
  unsigned int AssociatedTriggerChannel = 0;

  for (i = 0; i < cnt1; i++) 
  {
    // make sure all channels are in valid range
    if ((chan1[i] == 0) || (chan1[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan1[i]) == 0) || PIN(chan1[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt2; i++) 
  {
    // make sure all channels are in valid range
    if ((chan2[i] == 0) || (chan2[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan2[i]) == 0) || PIN(chan2[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt1; i++) 
  {
    // Check if the user wants the TMU to arm immediately
    if (fp->flags & flag_set_qtmu_arm_mode_immediate) 
	{
      Arm.ArmingMode = ArmImmediate;
    }
    // Check if the user is specifying an arm channel
    else if (fp->flags & flag_set_qtmu_arm_mode_on1) 
	{

      // The user may specify a single arm channel for 
      // more than one signal input (e.g. a trigger could
      // arm both a start and stop input paths)
      if (cnt2 == 1)
        // If only one arm channel was specified, use it
        // throughout for all inputs specified
        ArmingChannel = *chan2;
      else if (cnt1 == cnt2)
        // If more than one arm channel was specified,
        // then the count of signal inputs and arm channels
        // has to match in order for us to pair one signal
        // input with one arm channel
        ArmingChannel = chan2[i];
      else
        // Oops.. There is a mismatch between the number
        // of signal inputs and the number of arm channels specified.
        // Don't know how to pair the two...
        return QTMU_ARM_CHANNEL_COUNT_MISMATCH_STS;

      // If the arming channel is the same as the input channel, we will
      // be "self-arming"
      if (chan1[i] == ArmingChannel) 
	  {
		//  printf("chan1[i] == ArmingChannel     ");;
          if (chan2[i] % 2) //if the channel number is odd, then channel is on the start path
		  {
			  QtmuDebugMessage("ArmSelf extm: SelfArmStart ");
			  Arm.ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStart;
          }
		  else
		  {
			  Arm.ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStop;
			  QtmuDebugMessage("ArmSelf extm: SelfArmStop ");
		  }
        Arm.ArmingMode = ArmSelf;
		QtmuDebugMessage("ArmSelf extm:");

      }
	  else
	  {
	  
      if (chan1[i] % 2) 
	  {
          // If the channel number is odd, then channel is on the start path
          // In this case, we can then only arm through the stop or trigger path

          // Find the stop channel associated with this start path
          AssociatedStopChannel = chan1[i]+1;
          if (ArmingChannel == AssociatedStopChannel) 
		  {
            Arm.ArmingMode = ArmStopPath;
			QtmuDebugMessage("ArmStopPath extm:");
          }
          else 
		  {
            // Check if the arm channel is the trigger input associated with 
            AssociatedTriggerChannel = ((chan1[i]+1)/2)+QTMU_MAX_SIGNAL_INPUTS;
            if (ArmingChannel == AssociatedTriggerChannel) 
			{
              Arm.ArmingMode = ArmTriggerPath;
            }
            else
              // The user is trying to use an arm input that is not 
              // supported by the hardware
              return QTMU_INVALID_ARM_CHANNEL_SELECTION_STS;
          }   
      } 
      else 
	  {
			//printf("if NOT  (chan1[i] % 2)");
           // If the channel number is even, then channel is on the stop path
          // In this case, we can then only arm through the start or trigger path

          // Find the start channel associated with this stop path
          AssociatedStartChannel = chan1[i]-1;
          if (ArmingChannel == AssociatedStartChannel) 
		  {
            Arm.ArmingMode = ArmStartPath;
			QtmuDebugMessage("ArmStartPath extm:");
          }
          else 
		  {
            // Check if the arm channel is the trigger input associated with 
            // this stop path
            AssociatedTriggerChannel = (chan1[i]/2)+QTMU_MAX_SIGNAL_INPUTS;
            if (ArmingChannel == AssociatedTriggerChannel) 
			{
              Arm.ArmingMode = ArmTriggerPath;
            }
            else
              // The user is trying to use an arm input that is not 
              // supported by the hardware
              return QTMU_INVALID_ARM_CHANNEL_SELECTION_STS;
           }
        }
      }

  

      // Store arming mode parameters depending on the arming mode selected
      switch (Arm.ArmingMode) 
	  {
      case ArmStartPath:
	  case ArmStopPath:
		  QtmuDebugMessage("Case ArmStartPath or ArmStopPath extm:");
        // If we are arming through the start or stop path, the user can pick:
        // Arming edge (default is rising edge)
        if (fp->flags & flag_set_qtmu_arm_mode_rising)
          Arm.ArmingParameters.ArmStartParameters.ArmingEdge = RisingEdge;
        else if (fp->flags & flag_set_qtmu_arm_mode_falling)
          Arm.ArmingParameters.ArmStartParameters.ArmingEdge = FallingEdge; 
		else
          Arm.ArmingParameters.ArmStartParameters.ArmingEdge = RisingEdge;
        break;

	  case ArmSelf:
		QtmuDebugMessage("Case ArmSelf extm:");
	   //determine if its the start or stop path.
	  
       if (fp->flags & flag_set_qtmu_arm_mode_rising)
          Arm.ArmingParameters.ArmSelfParameters.ArmingEdge = RisingEdge;
        else if (fp->flags & flag_set_qtmu_arm_mode_falling)
          Arm.ArmingParameters.ArmSelfParameters.ArmingEdge = FallingEdge;

        break;

      case ArmTriggerPath:
        // If we are using the trigger path, the user can select:
        QtmuDebugMessage("Case ArmTriggerPath extm:");
        Arm.ArmingParameters.ArmTriggerParameters.TriggerChannel = AssociatedTriggerChannel;

        if (fp->flags & flag_set_qtmu_arm_mode_rising)
          Arm.ArmingParameters.ArmTriggerParameters.ArmingEdge = RisingEdge;
        else if (fp->flags & flag_set_qtmu_arm_mode_falling)
          Arm.ArmingParameters.ArmTriggerParameters.ArmingEdge = FallingEdge; 
        else
          Arm.ArmingParameters.ArmTriggerParameters.ArmingEdge = RisingEdge;
        break;

      default:
        return QTMU_INTERNAL_DRIVER_ERROR_STS;
        break;
	  }
  }
    else 
	{
      // Last arming mode is arming on a sync bus trigger
      // Here the user can select:
      // Syncbus line (1 through 8, no default)
      // Arming edge (default is rising)
      Arm.ArmingMode = ArmSyncBus;
      AssociatedTriggerChannel = ((chan1[i]+1)/2)+QTMU_MAX_SIGNAL_INPUTS;
      if (fp->flags & flag_set_qtmu_arm_mode_syncw ) 
      {
          if(SYNCBUS_LINE_1 > (fp->syncw - 1)  ||  SYNCBUS_LINE_8 < (fp->syncw - 1))
              return(QTMU_SYNCBUS_LINE_INVALID_STS);
          else
            Arm.ArmingParameters.ArmSyncBusParameters.SyncBusLine = fp->syncw;
        }
      if (fp->flags & flag_set_qtmu_arm_mode_synclw)
      {
          if(SYNCBUS_LINE_1 > (fp->synclw - 1)  ||  SYNCBUS_LINE_8 < (fp->synclw - 1))
              return(QTMU_SYNCBUS_LINE_INVALID_STS);
          else
            Arm.ArmingParameters.ArmSyncBusParameters.SyncBusLine = fp->synclw;
        }
      if (fp->flags & flag_set_qtmu_arm_mode_syncrefw)
      {      
          if(SYNCBUS_LINE_1 > (fp->syncrefw - 1)  ||  SYNCBUS_LINE_8 < (fp->syncrefw - 1))
              return(QTMU_SYNCBUS_LINE_INVALID_STS);
          else          
             Arm.ArmingParameters.ArmSyncBusParameters.SyncBusLine = (fp->syncrefw);     
       }    
      
      //need to covert to a string:
      if (fp->flags & flag_set_qtmu_arm_mode_syncref)  
      { 

        int  sync_line = SYNCBUS_LINE_1;
            //printf("sync_line =  %d \n", sync_line);       
            if ((sync_line) < SYNCBUS_LINE_1 || (sync_line) > SYNCBUS_LINE_8) //in the driver we subtract 1 QtmuApplyArmMode
           //printf("syncref =  %s \n", fp->syncref);
                return(QTMU_SYNCBUS_LINE_INVALID_STS);
        Arm.ArmingParameters.ArmSyncBusParameters.SyncBusLine = sync_line ;
      }
          

      // Check if sync line number is valid
      if (Arm.ArmingParameters.ArmSyncBusParameters.SyncBusLine > QTMU_MAX_SYNCBUS_LINE)
        return QTMU_SYNCBUS_LINE_INVALID_STS;

      if (fp->flags & flag_set_qtmu_arm_mode_rising) 
        Arm.ArmingParameters.ArmSyncBusParameters.ArmingEdge = RisingEdge;
      else if (fp->flags & flag_set_qtmu_arm_mode_falling)
        Arm.ArmingParameters.ArmSyncBusParameters.ArmingEdge = FallingEdge;
      else
        Arm.ArmingParameters.ArmSyncBusParameters.ArmingEdge = RisingEdge;      
    }
  
    // Check if time delay was specified
    if (fp->flags & flag_set_qtmu_arm_mode_timef) 
      Arm.TimeDelay = (double) fp->timef;
    else if (fp->flags & flag_set_qtmu_arm_mode_timed)
      Arm.TimeDelay = fp->timed;
    else
      Arm.TimeDelay = 0.0;
/*
USER REQUEST            WHAT THE DRIVER DOES                              RESULTING DLY
===================================================================================
0ns             -->  ecl path chosen fixed 10ns                     -->      10ns
1ns  ..   25ns  -->  fpga path chosen, reg set( 1ns/6.125ns)        -->      ~25ns +/- 6ns
26ns ... MAX    -->  fpga path chosen, reg set( (dly-25ns)/6.125ns) -->     user_delay+/- 6ns 
*/
    if ((Arm.TimeDelay < 0.0) || (Arm.TimeDelay > TMU_MAX_TIME_DELAY))
        return QTMU_TIME_DELAY_OUT_OF_RANGE_STS;

     if (Arm.TimeDelay != 0.0) 
	{
      if (Arm.TimeDelay <= TMU_MIN_TIME_DELAY)
        Arm.TimeDelay = 1;
      else 
        Arm.TimeDelay -= TMU_MIN_TIME_DELAY;
    }
   
    // Check if event delay was specified
    if (fp->flags & flag_set_qtmu_arm_mode_eventw) 
		if(isSupported(SLOT(chan1[i])))
			Arm.EventDelay = fp->eventw;
		else
			return QTMU_EVENTSKP_NOT_SUPPORTED_BY_HDWR_STS;
    else if (fp->flags & flag_set_qtmu_arm_mode_eventlw)
		if(isSupported(SLOT(chan1[i])))
			Arm.EventDelay = fp->eventlw;
		else
			return QTMU_EVENTSKP_NOT_SUPPORTED_BY_HDWR_STS;
    else
      Arm.EventDelay = 0;

    // Check if the event delay is within the allowed range
    if (Arm.EventDelay > TMU_MAX_EVENT_DELAY)
      return QTMU_EVENT_DELAY_OUT_OF_RANGE_STS;
   
    // Cache the arming mode and its parameters for later use
    // (i.e., when we start the measurement)
    QtmuSetArmMode(SLOT(chan1[i]), PIN(chan1[i]), &Arm);

}

  return EXTM_PASS;
}

/*	Function for set_qtmu_arm_mode - PC version	*/

int set_qtmu_arm_mode_m(const unsigned short *chan1, const unsigned short cnt1, const unsigned short *chan2, const unsigned short cnt2, const FP_set_qtmu_arm_mode fp_set_qtmu_arm_mode[])
{
	int sts = EXTM_PASS;

    int i;
    
    for (i = 0 ; i < cnt1 ; i++, chan1++, chan2++) {
      sts = set_qtmu_arm_mode_s(chan1, 1, chan2, cnt2, &fp_set_qtmu_arm_mode[i]);
      if (sts != EXTM_PASS)
        return sts;
    } 

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// START QTMU
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for start_qtmu_measurement - non PC version	*/

int start_qtmu_measurement_s(const unsigned short *chan, const unsigned short cnt, const FP_start_qtmu_measurement *fp_start_qtmu_measurement)
{
    int total_chan;
    int i;
    unsigned int channels[QTMU_MAX_SIGNAL_INPUTS];

    total_chan = 0;
    // If no channels were specified, find out all available
    // QTMU channels in the system
	if (cnt == 0) {
      for (i = 1; i <= QTMU_MAX_SIGNAL_INPUTS; i++)
        if (qtmu_map[i-1].slot != 0)
          channels[total_chan++] = i;
    }
    else {
      for (i = 0; i < cnt; i++) {
        // make sure all channels are in valid range
        if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
          return QTMU_INVALID_CHANNEL_STS;

        // make sure that the channel hardware is actually available in the tester configuration
        if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
          return QTMU_CHANNEL_NOT_AVAILABLE_STS;

        // We can only do measurements on signal inputs
        if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
          return QTMU_START_ON_TRIGGER_STS;
      }

      for (i = 0; i < cnt; i++)
        channels[i] = chan[i];
      total_chan = i;
    }

    // Go through all selected channels and start the measurement
    for (i = 0; i < total_chan; i++) {

       QtmuDebugMessage("Start on channel %d (Slot %d, pin %d)", channels[i], SLOT(channels[i]), PIN(channels[i]));

       if (QtmuStart(SLOT(channels[i]), PIN(channels[i])) != STISTATUS_OK) {
         // Check the error code returned and translate it to the appropriate fault code
         switch (QtmuErrorCode()) {
         case QTMU_ERROR_VOL_GREATER_THAN_MAX:
           return QTMU_VOL_GREATER_THAN_MAX_STS;
         case QTMU_ERROR_VOL_LESS_THAN_MIN:
           return QTMU_VOL_LESS_THAN_MIN_STS;
         case QTMU_ERROR_VOH_GREATER_THAN_MAX:
           return QTMU_VOH_GREATER_THAN_MAX_STS;
         case QTMU_ERROR_VOH_LESS_THAN_MIN:
           return QTMU_VOH_LESS_THAN_MIN_STS;
         case QTMU_ERROR_VTRIG_GREATER_THAN_MAX:
           return QTMU_VTRIG_GREATER_THAN_MAX_STS;
         case QTMU_ERROR_VTRIG_LESS_THAN_MIN:
           return QTMU_VTRIG_LESS_THAN_MIN_STS;
         case QTMU_ERROR_CHANNEL_NOT_CONNECTED:
           return QTMU_CHANNEL_NOT_CONNECTED_STS;
         case QTMU_ERROR_MEASUREMENT_MODE_NOT_SELECTED:
           return QTMU_MEASUREMENT_MODE_NOT_SELECTED_STS;
         case QTMU_ERROR_ARM_MODE_NOT_SELECTED:
           return QTMU_ARM_MODE_NOT_SELECTED_STS;	   
         case QTMU_ERROR_INTERNAL_DRIVER_ERROR:
           return QTMU_INTERNAL_DRIVER_ERROR_STS;
         case QTMU_EVENT_DELAY_NOT_VALID:
           return QTMU_EVENT_DELAY_NOT_VALID_STS;	   
	   
         default:
           return QTMU_START_ERROR_STS;
         }
       }
    }
      
	return EXTM_PASS;
}


//------------------------------------------------------------------------------------------------------------------------------------
// WAIT FOR QTMU 
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for wait_qtmu_wait - non PC version	*/

int wait_qtmu_measurement_s(const unsigned short *chan, const unsigned short cnt, const FP_wait_qtmu_measurement *fp_wait_qtmu_measurement)
{
    const FP_wait_qtmu_measurement *fp = fp_wait_qtmu_measurement;

    int i;
    int sts                         = EXTM_PASS;
    bool *done                      = NULL;
    int  *error_code                = NULL;   
    bool return_status              = false;
    bool single_status              = false;
    bool return_error_flag          = false;
    bool return_error_flag_s        = false;      
    bool all_done                   = false;
    int global_error_code           = 0;
    extm_boolean time_is_out        = false;
    extm_boolean timeout            = false;
    double user_timeout             = 0.0;
    unsigned int user_timeout_secs  = 0;
    unsigned long push_size          = 0;    

    struct timeval current_time;
    struct timeval timeout_time;
    struct timeval user_timeval;
    struct timezone tz;

    for (i = 0; i < cnt; i++) {
      // make sure all channels are in valid range
      if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
        return QTMU_INVALID_CHANNEL_STS;

      // make sure that the channel hardware is actually available in the tester configuration
     if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
        return QTMU_CHANNEL_NOT_AVAILABLE_STS;

      // We can only do measurements on signal inputs
      if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
        return QTMU_WAIT_ON_TRIGGER_STS;
    }

    // Get the user-specified timeout
    if (fp->flags & flag_wait_qtmu_measurement_timeoutf)
      user_timeout = fp->timeoutf;
    else
      user_timeout = fp->timeoutd;

    // Check if the user wants a single timeout indication for all sites
    // or individual indication for each site (i.e., did he pass a multisite
    // boolean or not?)

    if (fp->flags & flag_wait_qtmu_measurement_error )
    // User wants individual error code for each site
    {
        return_error_flag = true;
        push_size = cnt*sizeof(int);
    }
    
     if (fp->flags & flag_wait_qtmu_measurement_ms_error)
     // User wants a single error code for all sites
    {
        return_error_flag_s = true;
        push_size = sizeof(int);
    }   
    
    
    if (fp->flags & flag_wait_qtmu_measurement_into) 
    {
     // User wants individual timeout flags for each site
      return_status = true;
      single_status = false;
      sts = PUSH_START(cnt*sizeof(extm_boolean));
      //push_size = push_size + cnt*sizeof(extm_boolean);
    }
    else 
    {
      if (fp->flags & flag_wait_qtmu_measurement_into_s) 
      {
        // User wants a single indication for all sites
        return_status = true;
        single_status = true;
        //push_size = push_size + sizeof(extm_boolean);
        sts = PUSH_START(sizeof(extm_boolean));
      }
      else 
      {
        // Heck, the user doesn't care about an indication.
        // We will fault if a timeout occurs
        //we should never get here the timeout flag is not an
        //optional argument -Katie
        return_status = false;
      }
    }
    //now call push start with the correct size
    //sts = PUSH_START(push_size);   

    
    // Check if something bad happened when allocating space to return
    // the timeout indication(s).
    if (sts != EXTM_PASS)
      return sts;

    // Allocate space to store the measurement completion flag
    done = new bool[cnt];
    for (i = 0; i < cnt; i++)
      done[i] = false;
    
    // Allocate space to store the measurement error code flag
    error_code = new int[cnt];
    for (i = 0; i < cnt; i++)
      error_code[i] = 0;
    
    // Convert the user timeout into the actual system time when the timeout will occur
    user_timeval.tv_sec  = int(user_timeout);
    user_timeval.tv_usec = int((user_timeout - user_timeout_secs)*1.0E6);
    gettimeofday(&current_time, &tz);

    timeout_time.tv_sec = current_time.tv_sec + user_timeval.tv_sec;
    timeout_time.tv_usec = current_time.tv_usec + user_timeval.tv_usec;
    if (timeout_time.tv_usec >= 1000000) {
      timeout_time.tv_sec++;
      timeout_time.tv_usec -= 1000000;
    }

    // Loop until either all measurements are completed or
    // when the timeout occurs
    time_is_out = false;
    while (!time_is_out) {
      all_done = true;
      // Loop for every site
      for (i = 0; i < cnt; i++) {
        // check if we are  past the timeout time
        gettimeofday(&current_time, &tz);
        if ( timercmp(&current_time, &timeout_time, >) ) {
          QtmuDebugMessage("Timeout occurred");
          time_is_out = true;
        }
        // Check if the measurement has completed even though
        // the timeout has already occurred 
        // (we have to do that because our task might be preempted by the operating system. 
        // If the task is preempted long enough the timeout expires but the measurement
        // may complete as well. So the "right" way to detect a timeout is when *both*
        // the timeout expires *and* the measurement is not finished)

        // If the measurement is not completed yet, check again
        if (!done[i]) {
          if (QtmuMeasurementStatus(SLOT(chan[i]), PIN(chan[i]), &done[i], &error_code[i]) != STISTATUS_OK) {
            return QTMU_STATUS_RETRIEVAL_ERROR_STS;
          }
          if (done[i]) {
            QtmuDebugMessage("Measurement on slot %d, chan %d is completed", SLOT(chan[i]), PIN(chan[i]));
          }
          // Keep track whether  all measurements for all sites are completed or not
          if (all_done && !done[i])
              all_done = false;  
          if(error_code[i] >  global_error_code )
              global_error_code = error_code[i];      
        }
      }

      if (all_done) {
        // All measurements are done, get out of here!
        break;
      }
      else {
        if (!time_is_out)
          // Measurements are not completed yet and the timeout hasn't expired
          // Sleep a little time and allow the system to do something else while we wait
          IDriver::WaituSec(QTMU_TIMEOUT_SLEEP);
      } 
    }

    // If the user wants to know if a timeout occurred or not
    if (return_status) 
    {
      // If the user wants a single timeout indication for all sites
      if (single_status) {
        if (!all_done)
          timeout = true;
        else
          timeout = false;

        sts = PUSH_BOOL(timeout);
        if (sts != EXTM_PASS)
          return sts;
      }
      // Or if the user wants a timeout indication on a per-site basis
      else {
        for (i = 0; i < cnt; i++) {
          timeout = !done[i];
          sts = PUSH_BOOL(timeout);
          if (sts != EXTM_PASS)
            return sts;
        }
      }           
      delete[] done;
      sts = PUSH_END();
    }
 
    //push error code onto stack
    if(return_error_flag_s)
    {
        sts = PUSH_START(push_size);
        sts = PUSH_INT(global_error_code);
        sts = PUSH_END();
        if (sts != EXTM_PASS)
          return sts;          
    }
    
    if(return_error_flag)
    {
        sts = PUSH_START(push_size);
         for (i = 0; i < cnt; i++)       
            sts = PUSH_INT(error_code[i]);
        sts = PUSH_END();
        if (sts != EXTM_PASS)
          return sts;            
    }   
    delete[] error_code; 
    
    if (!return_status && !all_done)
        // The user doesn't care about timeout indications but we do : run-time fault!
        sts = QTMU_MEASUREMENT_TIMEOUT_STS;
      else
        sts =  EXTM_PASS;   
      
   return sts;      
}

//------------------------------------------------------------------------------------------------------------------------------------
// READ QTMU MEASUREMENTS
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for read_qtmu_measurements - non PC version	*/

int read_qtmu_measurements_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qtmu_measurements *fp_read_qtmu_measurements)
{
  int sts = EXTM_PASS;
  unsigned int i;
  unsigned int j;
  unsigned int num_measurements;
  double *measurement;
  unsigned long *event_count = NULL;
  unsigned long *events      = NULL;
  double *average            = NULL;
  double *min_value          = NULL;
  double *max_value          = NULL;
  double *stddev_value       = NULL;
  double **stddev_meas       = NULL;
  bool   meas        = false;
  bool   avg         = false;
  bool   min         = false;
  bool   max         = false;
  bool   stddev      = false;
  bool   stats       = false;
  bool   evnt        = false;

  const FP_read_qtmu_measurements *fp = fp_read_qtmu_measurements;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;

    // We can only read measurements from signal inputs
    if (chan[i] > QTMU_MAX_SIGNAL_INPUTS) 
      return QTMU_READ_ON_TRIGGER_STS;
  }

  // First thing find out how many measurements are to be returned
  // (we also read in the first set of measurements at the same time)
  QtmuReadMeasurements(SLOT(chan[0]), PIN(chan[0]), &num_measurements, &event_count, &measurement);

  QtmuDebugMessage("Num_measurements = %d", num_measurements);

  // Check if the user wants the actual measurements returned
  if ( (fp->flags & flag_read_qtmu_measurements_meas_float)       ||
       (fp->flags & flag_read_qtmu_measurements_meas_array_float) ||
       (fp->flags & flag_read_qtmu_measurements_meas_double)      ||
       (fp->flags & flag_read_qtmu_measurements_meas_array_double) ) {
    meas = true;
  }

  // Check if the user wants the number of events captured returned
  if ( (fp->flags & flag_read_qtmu_measurements_evnt_word) ||
       (fp->flags & flag_read_qtmu_measurements_evnt_array_word) ||
       (fp->flags & flag_read_qtmu_measurements_evnt_lword) ||
       (fp->flags & flag_read_qtmu_measurements_evnt_array_lword) ) {
    evnt = true;
    events = new unsigned long[cnt]; 
  }

  // Check if the user wants the stats associated with the measurement returned
  if ( (fp->flags & flag_read_qtmu_measurements_stats_float) ||
       (fp->flags & flag_read_qtmu_measurements_stats_double) ) {
    stats  = true;
  }

  // Check if the user wants the average returned
  if ( (fp->flags & flag_read_qtmu_measurements_avg_float) ||
       (fp->flags & flag_read_qtmu_measurements_avg_double) ) {
    avg = true;
  }

  // Check if the user wants the minimum measurement value returned
  if ( (fp->flags & flag_read_qtmu_measurements_min_float) ||
       (fp->flags & flag_read_qtmu_measurements_min_double)) {
    min = true;
  }

  // Check if the user wants the maximum value returned
  if ((fp->flags & flag_read_qtmu_measurements_max_float) ||
      (fp->flags & flag_read_qtmu_measurements_max_double)) {
    max = true;
  }

  // Check if the user wants the standard deviation returned
  if ( (fp->flags & flag_read_qtmu_measurements_stddev_float) ||
       (fp->flags & flag_read_qtmu_measurements_stddev_double) ) {
    stddev = true;
  }


  // In case the user wants standard deviation or stats,
  // allocate space for the standard deviation result and also
  // for a copy of the measurements made (used during the std dev 
  // calculation)
  if (stddev || stats) {
    stddev_value = new double[cnt];
    stddev_meas = new double* [cnt];
    for (i = 0; i < cnt; i++) {
      stddev_value[i] = 0.0;
      stddev_meas[i] = new double[num_measurements];
    }
  }

  // In case of average, stddev (we need to know the average to
  // calculate the standard deviation) or stats, allocate space
  // for the average results
  if (avg || stddev || stats) {
    average = new double[cnt];
    for (i = 0; i < cnt; i++)
      average[i] = 0.0;
  }


  // In case on min or stats, allocate space for min values
  if (min || stats) {
    min_value = new double[cnt];
    for (i = 0; i < cnt; i++)
      // Initialize the min results with the largest possible value 
      // (this way the first measurement will be smaller than this)
      min_value[i] = DBL_MAX;
  }

  
  // In case on max or stats, allocate space for max values
  if (max || stats) {
    max_value = new double[cnt];
    for (i = 0; i < cnt; i++)
      // Initialize the max results with the smallest possible value 
      // (this way the first measurement will be greater than this)
      max_value[i] = DBL_MIN;
  }

  // If the user wants the actual measurements returned...
  if ( (fp->flags & flag_read_qtmu_measurements_meas_float) ||
       (fp->flags & flag_read_qtmu_measurements_meas_array_float) ) {
    sts = PUSH_START(cnt * sizeof(float) * num_measurements);
  }
  else if ((fp->flags & flag_read_qtmu_measurements_meas_double) ||
           (fp->flags & flag_read_qtmu_measurements_meas_array_double) ) {
    sts = PUSH_START(cnt * sizeof(double)* num_measurements);
  }

  if (sts != EXTM_PASS)
    return sts;

  // Go through all channels
  i = 0;
  do {
    if (evnt) {
      events[i] = *event_count;
      delete[] event_count;
    }

    // Go through all measurements and calculate what the user wants
    for (j = 0; j < num_measurements; j ++) {
      // If the user wants the measurements returned, push each one of them
      if (meas) {
        QtmuDebugMessage("measurement[%d] = %e", j, measurement[j]);
        if ((fp->flags & flag_read_qtmu_measurements_meas_float) ||
            (fp->flags & flag_read_qtmu_measurements_meas_array_float) ) {
          sts = PUSH_FLOAT(float(measurement[j]));
        }
        else if ((fp->flags & flag_read_qtmu_measurements_meas_double) ||
                 (fp->flags & flag_read_qtmu_measurements_meas_array_double) ) {
          sts = PUSH_DOUBLE(measurement[j]);
        }
    
        if (sts != EXTM_PASS) {
          delete[] measurement;
          return sts;
        }
      }
      
      // If average is required, then calculate the sum of all measurements
      if (avg || stddev || stats)
        average[i] += measurement[j];   

      // If min is required, find out if this is the smallest measurement value so far
      if (min || stats)
        if (measurement[j] < min_value[i])
          min_value[i] = measurement[j];

      // If max is required, find out if this is the largest measurement value so far
      if (max || stats)
        if (measurement[j] > max_value[i])
          max_value[i] = measurement[j];

      // If standard deviation is required, save a copy of the measurement for later use
      if (stddev || stats) {
        stddev_meas[i][j] = measurement[j];
      }
    }
    // We are done with the measurements for this channel, so free up space
    delete[] measurement;
    
    // If there are more channels to process...
    i++;
    if (i < cnt)
      QtmuReadMeasurements(SLOT(chan[i]), PIN(chan[i]), &num_measurements, &event_count, &measurement);
    
  } while (i < cnt); 

  // We are done with reading the measurements. If the user requested the
  // measurement values, finish the transter
  if (meas) {
    sts = PUSH_END();
    if (sts != EXTM_PASS)
      return sts;
  }

  // If the user wants the number of events captured...
  if (evnt) {

    if ( (fp->flags & flag_read_qtmu_measurements_evnt_word) ||
         (fp->flags & flag_read_qtmu_measurements_evnt_array_word) ) {
      sts = PUSH_START(cnt * sizeof(unsigned short));
      }
    else {
      sts = PUSH_START(cnt * sizeof(unsigned long));
    }

    if (sts != EXTM_PASS)
      return sts;

    for (i = 0; i < cnt; i++) {
      if ( (fp->flags & flag_read_qtmu_measurements_evnt_word) ||
           (fp->flags & flag_read_qtmu_measurements_evnt_array_word) ) {
        sts = PUSH_WORD(short(events[i]));
      }
      else {
        sts = PUSH_LWORD(events[i]);
      }                       
    }

    sts = PUSH_END();
    if (sts != EXTM_PASS)
      return sts;
  }

  // If the average is required, calculated the average for all channels
  if (avg || stddev || stats)
    for (i= 0; i < cnt; i++)
      average[i] /= num_measurements;


  // If the user wants the average of the measurements, send it 
  if (avg) {
    if (fp->flags & flag_read_qtmu_measurements_avg_float)
      sts = PUSH_START(cnt * sizeof(float));
    else
      sts = PUSH_START(cnt * sizeof(double));
  
    if (sts != EXTM_PASS)
      return sts;

    for (i = 0; i < cnt; i++) { 
      if (fp->flags & flag_read_qtmu_measurements_avg_float) {
        sts = PUSH_FLOAT(float(average[i]));
      }
      else {
        sts = PUSH_DOUBLE(average[i]);
      }

      if (sts != EXTM_PASS)
        return sts;
    }

    sts = PUSH_END();
    if (sts != EXTM_PASS)
      return sts;

  }

  // If the user wants the minimum measurement value, send it 
  if (min) {
    if (fp->flags & flag_read_qtmu_measurements_min_float)
      sts = PUSH_START(cnt * sizeof(float));
    else
      sts = PUSH_START(cnt * sizeof(double));
  
    if (sts != EXTM_PASS)
      return sts;

    for (i = 0; i < cnt; i++) {
      if (fp->flags & flag_read_qtmu_measurements_min_float) {
        sts = PUSH_FLOAT(float(min_value[i]));
      }
      else {
        sts = PUSH_DOUBLE(min_value[i]);
      }

      if (sts != EXTM_PASS)
        return sts;
    }

    sts = PUSH_END();
    if (sts != EXTM_PASS)
      return sts;
  }

  // If the user wants the maximum measurement value, send it 
  if (max) {
    if (fp->flags & flag_read_qtmu_measurements_max_float)
      sts = PUSH_START(cnt * sizeof(float));
    else
      sts = PUSH_START(cnt * sizeof(double));
  
    if (sts != EXTM_PASS)
      return sts;

    for (i = 0; i < cnt; i++) {
      if (fp->flags & flag_read_qtmu_measurements_max_float) {
        sts = PUSH_FLOAT(float(max_value[i]));
      }
      else {
        sts = PUSH_DOUBLE(max_value[i]);
      }

      if (sts != EXTM_PASS)
        return sts;
    }

    sts = PUSH_END();
    if (sts != EXTM_PASS)
      return sts;
  }

  // Calculate the standard deviation if required
  if (stddev || stats) {
    for (i = 0; i < cnt; i++) {   
      if (num_measurements > 1) {
        for (j = 0; j < num_measurements; j++) {
          stddev_value[i] += pow((stddev_meas[i][j] - average[i]),2);
        }
        stddev_value[i] /= (num_measurements-1);
        stddev_value[i] = sqrt(stddev_value[i]);
      }
      else
        stddev_value[i] = TR_NO_FLOAT;
    }
  }

  // If the user wants the standard deviation, send it...
  if (stddev) {
    if (fp->flags & flag_read_qtmu_measurements_stddev_float)
      sts = PUSH_START(cnt * sizeof(float));
    else
      sts = PUSH_START(cnt * sizeof(double));

    if (sts != EXTM_PASS)
      return sts;

    for (i = 0; i < cnt; i++) {
      if (fp->flags & flag_read_qtmu_measurements_stddev_float) {
        sts = PUSH_FLOAT(float(stddev_value[i]));
      }
      else {
        sts = PUSH_DOUBLE(stddev_value[i]);
      }

      if (sts != EXTM_PASS)
        return sts;
    }

    sts = PUSH_END();
    if (sts != EXTM_PASS)
      return sts;
  }

  // If the user wants the "statistics array", send it
  if (stats) {
    if (fp->flags & flag_read_qtmu_measurements_stats_float)
      sts = PUSH_START(cnt * 4 * sizeof(float));
    else
      sts = PUSH_START(cnt * 4 * sizeof(double));

    for (i = 0; i < cnt; i++) {
      if (fp->flags & flag_read_qtmu_measurements_stats_float) {
        sts = PUSH_FLOAT(float(average[i]));
        sts = PUSH_FLOAT(float(min_value[i]));
        sts = PUSH_FLOAT(float(max_value[i]));
        sts = PUSH_FLOAT(float(stddev_value[i]));    
      }
      else {
        sts = PUSH_DOUBLE(average[i]);
        sts = PUSH_DOUBLE(min_value[i]);
        sts = PUSH_DOUBLE(max_value[i]);
        sts = PUSH_DOUBLE(stddev_value[i]);    
      }
    }

    sts = PUSH_END();
    if (sts != EXTM_PASS)
      return sts;
  }
  
  // Free up space, depending on what was needed
  
  if (evnt)
    delete[] events;

  if (avg || stddev || stats)
    delete[] average;

  if (min || stats)
    delete[] min_value;

  if (max || stats)
    delete[] max_value;

  if (stddev || stats) {
    delete[] stddev_value;

    for (i = 0; i < cnt; i++)
      delete[] stddev_meas[i];

    delete[] stddev_meas;
 }
    
  return EXTM_PASS;
}



//------------------------------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------------------
// LTX INTERNAL USE ONLY
//------------------------------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------------------------------------------------------------------------
// CONNECT QTMU [ CALBUS | DUT ]
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for connect_qtmu_calbus - non PC version	*/

int connect_qtmu_calbus_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_qtmu_calbus *fp_connect_qtmu_calbus)
{
  int sts = EXTM_PASS;
  int i;
  unsigned int channel;
  const FP_connect_qtmu_calbus *fp = fp_connect_qtmu_calbus;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {
    // check if we want to connect the trigger path
    // instead of the actual signal path specified
    if (fp->flags & flag_connect_qtmu_calbus_trigger)
      channel = trigger_channel(chan[i]);
    else 
      channel = chan[i];

    if (fp->flags & flag_connect_qtmu_calbus_dut) {
      if(QtmuConnectDutPath(SLOT(channel), PIN(channel)) != STISTATUS_OK) 
        return QTMU_CONNECT_DUT_ERROR_STS;
    }
    else {
      if (QtmuConnectCalBusPath(SLOT(channel), PIN(channel)) != STISTATUS_OK)
        return QTMU_CONNECT_CALBUS_ERROR_STS;
    }   
  } 
  IDriver::WaituSec(QTMU_RELAY_DELAY);
  return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU REGISTER
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_reg - non PC version	*/

//int set_qtmu_reg_s(const unsigned short *chan, const unsigned short chan_list_cnt, const unsigned short chan_cnt, const FP_set_qtmu_reg *fp_set_qtmu_reg)
int set_qtmu_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_reg *fp_set_qtmu_reg)
{
  int sts = EXTM_PASS;
  unsigned int channel;
  int i;
  STEPREG register_contents;
  const FP_set_qtmu_reg *fp = fp_set_qtmu_reg;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {
    // check if we want to connect the trigger path
    // instead of the actual signal path specified
    if (fp->flags & flag_set_qtmu_reg_trigger)
      channel = trigger_channel(chan[i]);
    else 
      channel = chan[i];

    register_contents = (STEPREG) fp->to;
	if (QtmuSetRegister(SLOT(channel), fp->reg, register_contents ) != STISTATUS_OK)
      return QTMU_WRITE_REGISTER_ERROR_STS;
      
  } 

  return sts;
}

/*	Function for set_qtmu_reg - PC version	*/

//int set_qtmu_reg_g(const unsigned short *chan, const unsigned short chan_list_cnt, const unsigned short chan_cnt, const FP_set_qtmu_reg fp_set_qtmu_reg[])
int set_qtmu_reg_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_reg fp_set_qtmu_reg[])
{
	int sts = EXTM_PASS;

    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_reg_s(chan, 1, &fp_set_qtmu_reg[i]);
      if (sts != EXTM_PASS)
        return sts;
    } 
    
	return sts;
}


//------------------------------------------------------------------------------------------------------------------------------------
// READ QTMU REGISTER
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for read_qtmu_reg - non PC version	*/

int read_qtmu_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qtmu_reg *fp_read_qtmu_reg)
{
  int sts = EXTM_PASS;
  unsigned int channel;
  int i;
  WORD data;
  STEPREG register_contents;
  const FP_read_qtmu_reg *fp = fp_read_qtmu_reg;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  sts = PUSH_START(cnt * sizeof(WORD));
  if (sts == EXTM_PASS) {

    for (i = 0; i < cnt; i++) {
      // check if we want to connect the trigger path
      // instead of the actual signal path specified
      if (fp->flags & flag_read_qtmu_reg_trigger)
        channel = trigger_channel(chan[i]);
      else 
        channel = chan[i];
    
      sts = QtmuReadRegister(SLOT(channel), fp->reg, &register_contents);
      if (sts == STISTATUS_OK) {
        data = (WORD) register_contents;
        sts = PUSH_WORD(data);  
        if (sts != EXTM_PASS)
          return sts;
      }
      else
        return QTMU_READ_REGISTER_ERROR_STS;
    } 
  
    sts = PUSH_END();
  }

  return sts;
}

/*	Function for read_qtmu_reg - PC version	*/

int read_qtmu_reg_m(const unsigned short *chan, const unsigned short cnt, const FP_read_qtmu_reg fp_read_qtmu_reg[])
{
	int sts = EXTM_PASS;
    int i;


    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = read_qtmu_reg_s(chan, 1, &fp_read_qtmu_reg[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU CALPOT  
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_calpot - non PC version	*/

int set_qtmu_calpot_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_calpot *fp_set_qtmu_calpot)
{
  int sts = EXTM_PASS;
  unsigned int channel;
  int i;
  eQtmuCalpotRegister calpot_register = wiperA;

  const FP_set_qtmu_calpot *fp = fp_set_qtmu_calpot;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {

    if (fp->to > QTMU_MAX_CALPOT_SETTING)
      return QTMU_CALPOT_OUT_OF_RANGE_STS;

    // check if we want to connect the trigger path
    // instead of the actual signal path specified
    if (fp->flags & flag_set_qtmu_calpot_trigger)
      channel = trigger_channel(chan[i]);
    else 
      channel = chan[i];
   
    if (fp->flags & flag_set_qtmu_calpot_wiperA)
      calpot_register = wiperA;
    else if (fp->flags & flag_set_qtmu_calpot_wiperB)
      calpot_register = wiperB;


    if (QtmuSetCalpot(SLOT(channel), PIN(channel), calpot_register, fp->to) != STISTATUS_OK)
      return QTMU_SET_CALPOT_ERROR_STS;
  }

  return sts;
}

/*	Function for set_qtmu_calpot - PC version	*/

int set_qtmu_calpot_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_calpot fp_set_qtmu_calpot[])
{
	int sts = EXTM_PASS;
    int i;


    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_calpot_s(chan, 1, &fp_set_qtmu_calpot[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// CONNECT QTMU CALBUS TO BACKPLANE
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for connect_qtmu_calbus_to_backplane - non PC version	*/

int connect_qtmu_calbus_to_backplane_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_qtmu_calbus_to_backplane *fp_connect_qtmu_calbus_to_backplane)
{
  int sts = EXTM_PASS;
  int i;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {
     if (QtmuConnectCalbusToBackplane(SLOT(chan[i])) != STISTATUS_OK) 
       return QTMU_CALBUS_CONNECTION_ERROR_STS;
   }
   IDriver::WaituSec(QTMU_RELAY_DELAY);
   return sts;

}

//------------------------------------------------------------------------------------------------------------------------------------
// DISCONNECT QTMU CALBUS FROM BACKPLANE
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for disconnect_qtmu_calbus - non PC version	*/

int disconnect_qtmu_calbus_from_backplane_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_qtmu_calbus_from_backplane *fp_disconnect_qtmu_calbus_from_backplane)
{
  int sts = EXTM_PASS;
  int i;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {
    if (QtmuDisconnectCalbusFromBackplane(SLOT(chan[i])) != STISTATUS_OK) 
      return QTMU_CALBUS_DISCONNECTION_ERROR_STS;
  }	
    IDriver::WaituSec(QTMU_RELAY_DELAY);
	return sts;

}


//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU SELF TEST
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_selftest - non PC version	*/

int set_qtmu_selftest_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_selftest *fp_set_qtmu_selftest)
{
  int sts = EXTM_PASS;
  int i;
  eQtmuSelfTestWaveformSource source;
  eQtmuSelfTestWaveformDCMode dc_mode;
  QtmuSelfTestWaveformParameters self_test_waveform;

  const FP_set_qtmu_selftest *fp = fp_set_qtmu_selftest;

  for (i = 0; i < cnt; i++) {
   // make sure all channels are in valid range
   if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {
    // Find what self test signal source the user wants
    if (fp->flags & flag_set_qtmu_selftest_source) {
      if (fp->flags & flag_set_qtmu_selftest_pulse) 
        source = SelfTestPulse;
      else
        source = SelfTestSync;
    }
    else 
      // Default is the self test circuitry
      source = SelfTestPulse;

    self_test_waveform.Source = source;

    if (source == SelfTestPulse) {

      // We want to use our own self test signal...
      // Check if any special mode was selected
      if (fp->flags & flag_set_qtmu_selftest_high_curr)
        dc_mode = SelfTestHighCurrent;
      else if (fp->flags & flag_set_qtmu_selftest_high_volt)
        dc_mode = SelfTestHighVoltage;
      else if (fp->flags & flag_set_qtmu_selftest_low_volt)
        dc_mode = SelfTestLowVoltage;
      else
        dc_mode = SelfTestLowVoltage;

      self_test_waveform.DC_Mode = dc_mode;


      // Check if the user wants to change the period
      if (fp->flags & flag_set_qtmu_selftest_periodf)
        self_test_waveform.Period = double(fp->periodf);
      else if (fp->flags & flag_set_qtmu_selftest_periodd)
        self_test_waveform.Period = fp->periodd;
      else
        // No change to the period of the self test signal 
        self_test_waveform.Period = -1.0;

      // Check if the user wants to change the pulse width
      if (fp->flags & flag_set_qtmu_selftest_pulse_widthf)
        self_test_waveform.PulseWidth = double(fp->pulse_widthf);
      else if (fp->flags & flag_set_qtmu_selftest_pulse_widthd)
        self_test_waveform.PulseWidth = fp->pulse_widthd;
      else
        // No change to the pulse width
        self_test_waveform.PulseWidth = -1.0;

      self_test_waveform.Mode = SelfTestFreeRunning;

      if(QtmuSetSelfTestWaveform(SLOT(chan[i]), &self_test_waveform) != STISTATUS_OK) {
        return QTMU_ERROR_SETTING_SELFTEST_WAVEFORM_STS;
      }
    }
  }
      
  return sts;
}

/*	Function for set_qtmu_selftest - PC version	*/

int set_qtmu_selftest_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_selftest fp_set_qtmu_selftest[])
{
	int sts = EXTM_PASS;
    int i;

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_selftest_s(chan, 1, &fp_set_qtmu_selftest[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// START QTMU SELF TEST
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for start_qtmu_selftest - non PC version	*/

int start_qtmu_selftest_s(const unsigned short *chan, const unsigned short cnt, const FP_start_qtmu_selftest *fp_start_qtmu_selftest)
{
  int i;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {
    if (QtmuStartSelfTestWaveform(SLOT(chan[i])) != STISTATUS_OK)
      return QTMU_ERROR_STARTING_SELFTEST_WAVEFORM_STS;
  }

  return EXTM_PASS;
}
//------------------------------------------------------------------------------------------------------------------------------------
// STOP QTMU SELF TEST
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for stop_qtmu_selftest - non PC version	*/

int stop_qtmu_selftest_s(const unsigned short *chan, const unsigned short cnt, const FP_stop_qtmu_selftest *fp_stop_qtmu_selftest)
{
  int i;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {
    if (QtmuStopSelfTestWaveform(SLOT(chan[i])) != STISTATUS_OK)
      return QTMU_ERROR_STOPPING_SELFTEST_WAVEFORM_STS;
  }

  return EXTM_PASS;
}

//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU GAIN | OFFSET
//------------------------------------------------------------------------------------------------------------------------------------

//*	Function for set_qtmu_cal_factor - non PC version	*/

int set_qtmu_cal_factor_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_cal_factor *fp_set_qtmu_cal_factor)
{
  int sts = EXTM_PASS;
  eQtmuPath path    = InvalidPath;
  eQtmuLevelDAC DAC = InvalidDAC;
  eQtmuFilter filter = InvalidFilter;
  double cal_factor  = 0.0;
  int i;

  const FP_set_qtmu_cal_factor *fp = fp_set_qtmu_cal_factor;

  for (i = 0; i < cnt; i++) {
    // make sure all channels are in valid range
    if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
      return QTMU_INVALID_CHANNEL_STS;

    // make sure that the channel hardware is actually available in the tester configuration
    if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
      return QTMU_CHANNEL_NOT_AVAILABLE_STS;
  }

  for (i = 0; i < cnt; i++) {
    // Find out what path this cal factor is to be applied
    if (fp->flags & flag_set_qtmu_cal_factor_direct)
      path = DirectPath;
    else if (fp->flags & flag_set_qtmu_cal_factor_indirect)
      path = IndirectPath;
    else if (fp->flags & flag_set_qtmu_cal_factor_25V)
      path = BufferedPath_25V;
    else if (fp->flags & flag_set_qtmu_cal_factor_100V)
      path = BufferedPath_100V;

    // If it is not the direct path, we need to know what filter path
    if (fp->flags & flag_set_qtmu_cal_factor_100KHz)
      filter = Filter100KHz;
    else if (fp->flags & flag_set_qtmu_cal_factor_1MHz)
      filter = Filter1MHz;
    else if (fp->flags & flag_set_qtmu_cal_factor_10MHz)
      filter = Filter10MHz;
    else
      filter = FilterNotSpecified;

    
    // Check if this is a hysteresis cal factor
    if (fp->flags & flag_set_qtmu_cal_factor_hyst) {
      if (fp->flags & flag_set_qtmu_cal_factor_start)
        DAC = InputA_StartHyst;
      else if (fp->flags & flag_set_qtmu_cal_factor_stop)
        DAC = InputA_StopHyst;
      else if (fp->flags & flag_set_qtmu_cal_factor_trigger)
        DAC = TriggerHyst;
    }
    else {
      // or a level cal factor
      if (fp->flags & flag_set_qtmu_cal_factor_start)
        DAC = InputA_Start;
      else if (fp->flags & flag_set_qtmu_cal_factor_stop)
        DAC = InputA_Stop;
      else if (fp->flags & flag_set_qtmu_cal_factor_trigger)
        DAC = Trigger;
    }

    if (fp->flags & flag_set_qtmu_cal_factor_tof)
      cal_factor = fp->tof;
    else
      cal_factor = fp->tod;

    // Last, check if it is a gain or offset cal factor
    if (fp->flags & flag_set_qtmu_cal_factor_gain)
      QtmuSetLevelGain(SLOT(chan[i]), PIN(chan[i]), path, filter, DAC, cal_factor);
    else
      QtmuSetLevelOffset(SLOT(chan[i]), PIN(chan[i]), path, filter, DAC, cal_factor);
  }

  return sts;
}

/*	Function for set_qtmu_cal_factor - PC version	*/

int set_qtmu_cal_factor_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qtmu_cal_factor fp_set_qtmu_cal_factor[])
{
	int sts = EXTM_PASS;
    int i;

    for (i = 0; i < cnt; i++) {
      // make sure all channels are in valid range
      if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
        return QTMU_INVALID_CHANNEL_STS;

      // make sure that the channel hardware is actually available in the tester configuration
      if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
        return QTMU_CHANNEL_NOT_AVAILABLE_STS;
    }

    for (i = 0 ; i < cnt ; i++, chan++) {
      sts = set_qtmu_cal_factor_s(chan, 1, &fp_set_qtmu_cal_factor[i]);
      if (sts != EXTM_PASS)
        return sts;
    }

	return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// LOAD QTMU NOMINAL CAL FACTORS
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for load_qtmu_nominal_cal_factors - non PC version	*/

int load_qtmu_nominal_cal_factors_s(const unsigned short *chan, const unsigned short cnt, const FP_load_qtmu_nominal_cal_factors *fp_load_qtmu_nominal_cal_factors)
{
	int sts = EXTM_PASS;
    int total_chan;
    int i;
    unsigned int channels[QTMU_MAX_INPUTS];
    unsigned int channel;
    const FP_load_qtmu_nominal_cal_factors *fp = fp_load_qtmu_nominal_cal_factors;

    total_chan = 0;

	if (cnt == 0) {
      // No pin/channel was specified at the statement.
      for (i = 0; i < QTMU_MAX_SIGNAL_INPUTS; i += QTMU_SIGNAL_INPUTS_PER_BOARD) {
        if (qtmu_map[i].slot != 0)
          QtmuLoadNominalCalFactors(qtmu_map[i].slot);
      }
    }
    else {
      for (i = 0; i < cnt; i++) {
        // make sure all channels are in valid range
        if ((chan[i] == 0) || (chan[i] > QTMU_MAX_INPUTS))
          return QTMU_INVALID_CHANNEL_STS;

        // make sure that the channel hardware is actually available in the tester configuration
        if ((SLOT(chan[i]) == 0) || PIN(chan[i]) == 0) 
          return QTMU_CHANNEL_NOT_AVAILABLE_STS;
      }

      // Pin/channel was specified at the  statement.
      // Just copy them to our internal "channels" variable
      for (i = 0; i < cnt; i++)
        channels[i] = chan[i];
      total_chan = i;

      for (i = 0; i < total_chan; i++) {
        // check if we want to connect the trigger path
        // instead of the actual signal path specified
        if (fp->flags & flag_load_qtmu_nominal_cal_factors_trigger)
          channel = trigger_channel(channels[i]);
        else 
          channel = channels[i];
        
        QtmuDebugMessage("Loading nominal cal factors on  channel %d (Slot %d, pin %d)", channel, SLOT(channel), PIN(channel));
        
        // Load the nominal cal factors on the specified channel.
        QtmuLoadNominalCalFactors(SLOT(channel), PIN(channel));
      }
    }
      
	return sts;
}


//------------------------------------------------------------------------------------------------------------------------------------
// SET QTMU DEBUG FLAG
//------------------------------------------------------------------------------------------------------------------------------------

/*	Function for set_qtmu_debug_flag - non PC and non PS version	*/

int set_qtmu_debug_flag_s(const FP_set_qtmu_debug_flag *fp_set_qtmu_debug_flag)
{
	int sts = EXTM_PASS;
    const FP_set_qtmu_debug_flag *fp = fp_set_qtmu_debug_flag;

	QtmuSetDebugFlag(fp->to);

	return sts;
}

//
// Utility functions
//
inline unsigned int trigger_channel(unsigned int channel)
{
      // if we got a signal channel, then convert it to the
      // corresponding trigger channel
      if (channel <= QTMU_MAX_SIGNAL_INPUTS)
        return  ((channel+1)/QTMU_SIGNAL_INPUTS_PER_CHANNEL)+QTMU_MAX_SIGNAL_INPUTS;
      else 
        // the channel specified was already a trigger channel; no change.
        return channel;
}


//check to see if this is QTMP  974-1025(QTMU) vs 1111 QTMP
inline bool isSupported(UINT slot) 
{
	bool isQTMP;
    
    if(!IsQtmp(slot))
        isQTMP = false;
    else 
        isQTMP = true;
    
    return isQTMP; 
}

