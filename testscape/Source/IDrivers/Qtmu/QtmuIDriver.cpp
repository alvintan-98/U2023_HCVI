
 //--------------------------------------------------------------------------------------------------------------------
//	QtmuIDriver.cpp
//	Copyright 2006, LTX Corporation, Westwood, MA
//  All Rights Reserved
//
//  Revision history:
//  2006-02-??       cheil      Created.
//--------------------------------------------------------------------------------------------------------------------

#include <stdarg.h>
#include "../StepBusIo.h"
#include "../IDriver.h"
#include "QtmuIDriver.h"
#include "../Sba/Dtt.h"
#include "../Sba/SbaIDriver.h"

#include "TraceMessage.h"

#include <math.h>			    // For sqrt(), pow()

#if defined WIN32
  #define TR_NO_FLOAT 8.589934592e9 // 2**33
#else
#endif
#include "mtplib/mtp_endian.hxx"
#include <byteswap.h>
//
// GLOBAL VARIABLES
//
#define QTMU_TMUA0 0
#define QTMU_TMUA1 1
#define QTMU_TMUB0 2
#define QTMU_TMUB1 3

#if 0
#define	CPU_WAIT
#endif


void SetQtmuResults(UINT slot, UINT pin, double* measurement, unsigned int EventsPerSample, bool done);
const unsigned int tmu_base_address[QTMU_RIDER_CARDS_PER_BOARD] = { TMUA_BASE_ADDRESS, TMUB_BASE_ADDRESS };

const unsigned int tmu_channel_base_address[TMU_CHANNELS_PER_RIDER_CARD] = { TMU_CH0_BASE_ADDRESS, TMU_CH1_BASE_ADDRESS };

// These are register offsets for commonly used registers.
// These arrays are indexed by channel number
const unsigned int qtmu_analog_front_register_offset[QTMU_TOTAL_INPUTS_PER_BOARD] = 
  { QTMU_STRT_0,   // Channel 1, Start Path
    QTMU_STOP_0,   // Channel 1, Stop Path
    QTMU_STRT_1,   // Channel 2, Start Path
    QTMU_STOP_1,   // Channel 2, Stop Path
    QTMU_STRT_2,   // Channel 3, Start Path
    QTMU_STOP_2,   // Channel 3, Stop Path
    QTMU_STRT_3,   // Channel 4, Start Path
    QTMU_STOP_3,   // Channel 4, Stop Path
    QTMU_TRIG_0,   // Channel 1, Trigger Path
    QTMU_TRIG_1,   // Channel 2, Trigger Path
    QTMU_TRIG_2,   // Channel 3, Trigger Path
    QTMU_TRIG_3 }; // Channel 4, trigger Path

const unsigned int tmu_tubdctl_offset[QTMU_SIGNAL_INPUTS_PER_BOARD] =
  { TMUA_TUBDCTL,
    TMUA_TUBDCTL,
    TMUA_TUBDCTL,
    TMUA_TUBDCTL,
    TMUB_TUBDCTL,
    TMUB_TUBDCTL,
    TMUB_TUBDCTL,
    TMUB_TUBDCTL };

const unsigned int tmu_tuchctrl_offset[QTMU_TOTAL_INPUTS_PER_BOARD] =
  { TMUA_TUCH0CTRL,
    TMUA_TUCH0CTRL,
    TMUA_TUCH1CTRL,
    TMUA_TUCH1CTRL,
    TMUB_TUCH0CTRL,
    TMUB_TUCH0CTRL,
    TMUB_TUCH1CTRL,
    TMUB_TUCH1CTRL,
    TMUA_TUCH0CTRL,
    TMUA_TUCH1CTRL,
    TMUB_TUCH0CTRL,
    TMUB_TUCH1CTRL
  };

const unsigned int tmu_tuchmeas_offset[QTMU_SIGNAL_INPUTS_PER_BOARD] =
  { TMUA_TUCH0MEAS,
    TMUA_TUCH0MEAS,
    TMUA_TUCH1MEAS,
    TMUA_TUCH1MEAS,
    TMUB_TUCH0MEAS,
    TMUB_TUCH0MEAS,
    TMUB_TUCH1MEAS,
    TMUB_TUCH1MEAS };



// Global QTMU error code
unsigned int qtmu_error_code = QTMU_NO_ERROR;

// QTMU debug flag
unsigned int qtmu_dbg_flag = 0;




//-----------------------------------------------------------------------------
// Qtmu primitive level functions.
// Each function maps to one instrument action.
//-----------------------------------------------------------------------------

//------------------------------------------------------------------------------
//
// STISTATUS QtmuInitialize(UINT slot, UINT pin)
//
// Initializes only channel-specific elements to their default (initial)
// state. Only the channel specified is affected.
//
//------------------------------------------------------------------------------

STISTATUS QtmuInitialize(UINT slot, UINT pin)
{
  reg_qtmu_misc_rlys qtmu_misc_rlys;
  QtmuArmParameters InitialArmMode;

  InitialArmMode.ArmingMode = ArmNotSelected;
  InitialArmMode.TimeDelay  = 0.0;
  InitialArmMode.EventDelay = 0;

  QtmuDebugMessage("In QtmuInitialize(slot, pin)");

  // Initialize DC levels for the input channel
  if (pin <= QTMU_SIGNAL_INPUTS_PER_BOARD) {
    // If it is a signal input, initialize voh, vol and voh/vol hysteresis
    Shadow(slot)->InputType(pin, SignalInput);
    Shadow(slot)->voh     (pin, TMU_DEFAULT_VOH);
    Shadow(slot)->vol     (pin, TMU_DEFAULT_VOL);
    Shadow(slot)->voh_hyst(pin, TMU_DEFAULT_VOH_HYST);
    Shadow(slot)->vol_hyst(pin, TMU_DEFAULT_VOL_HYST);
    Shadow(slot)->MeasurementMode(pin, FrequencyMode);
    Shadow(slot)->ArmParameters(pin, &InitialArmMode);
    Shadow(slot)->Results     (pin, TR_NO_FLOAT);
    Shadow(slot)->Min         (pin, TR_NO_FLOAT);   
    Shadow(slot)->Mean        (pin, TR_NO_FLOAT);        
    Shadow(slot)->Max         (pin, TR_NO_FLOAT);
    Shadow(slot)->Stddev      (pin, TR_NO_FLOAT);
		if(pin < 256){
      Shadow(slot)->GDTStartPin(pin, (pin %2 == 0) ? pin - 1  : pin  );   // (if pin is A) set Start to Pin else calculate A
      Shadow(slot)->GDTStopPin (pin, (pin %2 == 0) ? pin  : pin + 1 );   // (if pin is A) set Stop to Calculated B else set Pin
    }
          
    // Add some the appropriate delay (if any) to start/stop paths
    switch (pin) {
    case QTMU_SIGNAL1_A:
    case QTMU_SIGNAL2_A:
    case QTMU_SIGNAL3_A:
    case QTMU_SIGNAL4_A:
      QtmuSetStartECLDelay  (slot, pin, TMU_START_ECL_DELAY);
      break;
    case QTMU_SIGNAL1_B:
    case QTMU_SIGNAL2_B:
    case QTMU_SIGNAL3_B:
    case QTMU_SIGNAL4_B:
      QtmuSetStopECLDelay  (slot, pin, TMU_STOP_ECL_DELAY);
      break;
    }
  }
  else {
    // If it is a trigger input, initialize the trigger level and hysteresis
    Shadow(slot)->InputType(pin, TriggerInput);
    Shadow(slot)->vtrig    (pin, TMU_DEFAULT_VTRIG);
    Shadow(slot)->trig_hyst(pin, TMU_DEFAULT_TRIG_HYST);

    // Add some delay (if any)to the trigger path
    QtmuSetTriggerECLDelay(slot, pin, TMU_TRIGGER_ECL_DELAY);
  }
  
  Shadow(slot)->MinVoltage(pin, QTMU_DEFAULT_MIN_VOLTAGE);
  Shadow(slot)->MaxVoltage(pin, QTMU_DEFAULT_MAX_VOLTAGE);


  // Disconnect channel from DUT
  if (QtmuDisconnectPath(slot, pin) != STISTATUS_OK) {
    QtmuDebugMessage("Error while disconnecting channel from dut");
    return STISTATUS_ERROR;
  }

  // Leave the default filter selected
  if (QtmuSelectFilter(slot, pin, FilterNotSpecified) != STISTATUS_OK) {
    QtmuDebugMessage("Error while connecting default filter");
    return STISTATUS_ERROR;
  }

  // Leave the channel prepared for a DUT connection 
  // (rather than a TMU bus connection)
  if (QtmuSelectDutInput(slot, pin)  != STISTATUS_OK) {
    QtmuDebugMessage("Error while selecting dut input");
    return STISTATUS_ERROR;
  }

 //this is from Hoai's code:
   // Connect DZ to ground
  qtmu_misc_rlys.contents = 0;
  qtmu_misc_rlys.field.W4 = 1;
  qtmu_misc_rlys.field.DG = QTMU_DG_DISABLE_DZ;

  if (QtmuSetRegister(slot, QTMU_MISC_RLYS,  qtmu_misc_rlys.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error connecting DZ to GND");
    return STISTATUS_ERROR;
  }

  // Wait a bit to allow any relays flicked to settle
#ifdef	CPU_WAIT
  WaituSec(QTMU_RELAY_DELAY);						//	soft delay in the CPU
#else
  WaitWithSlotWrite(QTMU_RELAY_DELAY * 10, slot);		//	hard delay in the hardware
#endif

  //QtmuApplyMeasurementMode(slot,  pin); //initialize TDC's
    
  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuInitialize(UINT slot)
//
// Initializes the whole board to its default state.
// All board-level initialization is performed here.
//
//------------------------------------------------------------------------------

STISTATUS QtmuInitialize(UINT slot)
{
  reg_qtmu_bdctrl qtmu_bdctrl;
  reg_qtmu_sync_bus_en qtmu_sync_bus_en;
  reg_qtmu_sync_mode   qtmu_sync_mode;
  reg_qtmu_misc_rlys qtmu_misc_rlys;
  int i;


  QtmuDebugMessage("In QtmuInitialize(slot)");

  // Initialize digital thermometers on both TMUs
  StiIDriver::InitDtt(slot, 1, TMUA_TUBDEEPRM);
  StiIDriver::InitDtt(slot, 1, TMUB_TUBDEEPRM);

  // Stop any self-test waveform that migh be running
  QtmuStopSelfTestWaveform(slot);

  // Enable sync bus receivers (all eight lines)
  qtmu_sync_bus_en.contents = 0;
  qtmu_sync_bus_en.field.RE1 = 1;
  qtmu_sync_bus_en.field.RE2 = 1;
  qtmu_sync_bus_en.field.RE3 = 1;
  qtmu_sync_bus_en.field.RE4 = 1;
  qtmu_sync_bus_en.field.RE5 = 1;
  qtmu_sync_bus_en.field.RE6 = 1;
  qtmu_sync_bus_en.field.RE7 = 1;
  qtmu_sync_bus_en.field.RE8 = 1;

  if (QtmuSetRegister(slot, QTMU_SYNC_BUS_EN, qtmu_sync_bus_en.contents) != STISTATUS_OK) {
    return STISTATUS_ERROR;
  }

  // Select edge-mode for sync bus triggering
  qtmu_sync_mode.contents = 0;
  qtmu_sync_mode.field.M1 = 1;
  qtmu_sync_mode.field.M2 = 1;
  qtmu_sync_mode.field.M3 = 1;
  qtmu_sync_mode.field.M4 = 1;
  qtmu_sync_mode.field.M5 = 1;
  qtmu_sync_mode.field.M6 = 1;
  qtmu_sync_mode.field.M7 = 1;
  qtmu_sync_mode.field.M8 = 1;

  if (QtmuSetRegister(slot, QTMU_SYNC_MODE, qtmu_sync_mode.contents) != STISTATUS_OK) {
    return STISTATUS_ERROR;
  }

  if (QtmuDisconnectCalbusFromBackplane(slot) != STISTATUS_OK) {
    return STISTATUS_ERROR;
  }

  // Connect DZ to ground
  qtmu_misc_rlys.contents = 0;
  qtmu_misc_rlys.field.W4 = 1;
  qtmu_misc_rlys.field.DG = QTMU_DG_DISABLE_DZ;

  if (QtmuSetRegister(slot, QTMU_MISC_RLYS,  qtmu_misc_rlys.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error connecting DZ to GND");
    return STISTATUS_ERROR;
  }

  // Enable both TMU cards
  qtmu_bdctrl.contents = 0;
  
  qtmu_bdctrl.field.BUS_ENABLE = QTMU_TMUA_ENABLE | QTMU_TMUB_ENABLE;
  if (QtmuSetRegister(slot, QTMU_BDCTRL, qtmu_bdctrl.contents) != STISTATUS_OK) {
    return STISTATUS_ERROR;
  }

  // Initialize all channels in this board to their default state
  for (i = 1; i <= QTMU_TOTAL_INPUTS_PER_BOARD; i++) 
    if (QtmuInitialize(slot, i) != STISTATUS_OK)
      return STISTATUS_ERROR;

  // Wait a bit to allow any flipped relays to settle
#ifdef	CPU_WAIT
  WaituSec(QTMU_RELAY_DELAY);
#else
  WaitWithSlotWrite(QTMU_RELAY_DELAY * 10, slot);
#endif

  return STISTATUS_OK;

}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuResetChannel(UINT slot, UINT pin)
//
// Resets a TMU channel
//
//------------------------------------------------------------------------------

STISTATUS QtmuResetChannel(UINT slot, UINT pin)
{
  STISTATUS retVal = STISTATUS_OK;

  // SPR 112116 : Must set  tmu_chmeas.field.FM (MuxMode)
  //              before tmu_bdctl.field.MI0 or MI1 (Measure Init)
  //this needs to be set for all measurements otherwise the first single shot
  //measurement after a digitize mux mode measurement with fail.

  // SPR 124253 : The above test cases checker failures with new FPGA rev
  //              Instead of setting the FM bit we can detect if it is a mux mode             
  //              measurement and if so use the global measure init for the rider card.
  //              We need to do this because of a bug in the firmware.
  
 //new rev of firmwaredoesnt like this bozo
  bool MuxMode = false;  
  //if the measurement is a mux mode then do a global measure init
  switch (Shadow(slot)->MeasurementMode(pin)) 
  {
  case FrequencyMode:
    MuxMode = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->MuxMode;
    break;
  case PeriodMode:
    MuxMode = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->MuxMode;
    break;
  case DutyCycleMode:
    MuxMode = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->MuxMode;
    break;
  case TEDMode:
    MuxMode = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->MuxMode;
    break;
  default:
    MuxMode = false;
  }

  reg_tmu_tubdctl  tmu_bdctl;

  // Find the right bit field based on the channel to be reset
  tmu_bdctl.contents = 0;
  
  if(MuxMode)
  {
    tmu_bdctl.field.WP9 = 1;
    tmu_bdctl.field.MI = 1; //global measure init for current tmu rider card
  }
  
  switch (pin) {
  case QTMU_SIGNAL1_A:
  case QTMU_SIGNAL1_B:
    tmu_bdctl.field.WP2 = 1;
    tmu_bdctl.field.MI0 = 1;
    break;
  case QTMU_SIGNAL2_A:
  case QTMU_SIGNAL2_B:
    tmu_bdctl.field.WP1 = 1;
    tmu_bdctl.field.MI1 = 1;
    break;
  case QTMU_SIGNAL3_A:
  case QTMU_SIGNAL3_B:
    tmu_bdctl.field.WP2 = 1;
    tmu_bdctl.field.MI0 = 1;
    break;
  case QTMU_SIGNAL4_A:
  case QTMU_SIGNAL4_B:
    tmu_bdctl.field.WP1 = 1;
    tmu_bdctl.field.MI1 = 1;
    break;
  default:
    return STISTATUS_ERROR;
  }

  if (QtmuSetRegister(slot,tmu_tubdctl_offset[pin-1], tmu_bdctl.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while resetting measurement during start");
    return STISTATUS_ERROR;
  }
  return retVal;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuStart(UINT slot, UINT pin)
//
// Starts a measurement on the specified channel.
//
//------------------------------------------------------------------------------

STISTATUS QtmuStart(UINT slot, UINT pin)
{
  reg_tmu_tuchmeas tmu_chmeas;

  QtmuDebugMessage("In QtmuStart");

  qtmu_error_code = QTMU_NO_ERROR;
 
  if (Shadow(slot)->ConnectedPath(pin) == PathDisconnected) {
    qtmu_error_code = QTMU_ERROR_CHANNEL_NOT_CONNECTED;
    return STISTATUS_ERROR;
  }
  
  // Disable any triggering on the channel until we completely setup the measurement
  if (QtmuEnableTrigger(slot, pin, false) != STISTATUS_OK) {
    QtmuDebugMessage("Error while disabling trigger during start");
    return STISTATUS_ERROR;
  }
  
  // Reset the TMU channel where we will be performing the measurement
  if (QtmuResetChannel(slot, pin) != STISTATUS_OK) {
    QtmuDebugMessage("Error while resetting TMU channel during start");
    return STISTATUS_ERROR;
  }
 
  // Connect the signal input (start/stop path) to the TMU channel
  if (QtmuConnectSignalInput(slot, pin) != STISTATUS_OK) {
    QtmuDebugMessage("Error while connecting signal input during start");
    return STISTATUS_ERROR;
  }

  // Apply the comparator and hysteresis levels associated with the specified channel
  if (QtmuApplySignalLevels(slot, pin) != STISTATUS_OK) {
    QtmuDebugMessage("Error while applying signal levels");
    return STISTATUS_ERROR;
  }

  if (Shadow(slot)->ArmParameters(pin)->ArmingMode == ArmTriggerPath) {
    if (QtmuApplyTriggerLevels(slot, QTMU_SIGNAL_INPUTS_PER_BOARD+((pin+1)/2)) != STISTATUS_OK) {
      QtmuDebugMessage("Error while applying trigger levels");
      return STISTATUS_ERROR;
    }
  }

#ifdef	CPU_WAIT
   WaituSec(20); // SPR 131519 intermittent failures with multiple samples
#else
   WaitWithSlotWrite(20 * 10, slot); // SPR 131519 intermittent failures with multiple samples
#endif

  // Set up the arming mode currently specified for the channel
  if (QtmuApplyArmMode(slot, pin) != STISTATUS_OK) {
	QtmuDebugMessage("Error while applying arm mode during start");
	return STISTATUS_ERROR;
  }


  // Set up the actual measurement mode
  if (QtmuApplyMeasurementMode(slot, pin) != STISTATUS_OK) {
    QtmuDebugMessage("Error while applying measurement mode during start");
    return STISTATUS_ERROR;
  }

  WaitWithSlotWrite(20, slot);

  // We are ready to make the measurement now...
  // Enable the trigger
  if (QtmuEnableTrigger(slot, pin, true) != STISTATUS_OK) {
    QtmuDebugMessage("Error while enabling trigger during start");
    return STISTATUS_ERROR;
  }


  if (Shadow(slot)->ArmParameters(pin)->ArmingMode == ArmImmediate) {


    tmu_chmeas.contents  = 0;
    tmu_chmeas.field.WP2 = 1;
    tmu_chmeas.field.CT  = 1;      
    
    if (QtmuSetRegister(slot, tmu_tuchmeas_offset[pin-1], tmu_chmeas.contents) != STISTATUS_OK) {
      QtmuDebugMessage("Error while applying immediate arm mode - CHMEAS set register");
      return STISTATUS_ERROR;
    }
  }
  
  return STISTATUS_OK;
}


//------------------------------------------------------------------------------
//
// STISTATUS QtmuConnectDirectPath(UINT slot, UINT pin, eQtmuFilter SelectedFilter, double MinVoltage, double MaxVoltage)
//
// Connects the channel's "direct path". The direct path can be either the
// "real" 50-ohm direct path or the 1Mohm path that also has a filter. Both
// paths are rated for a +/- 2.8V connection
//
//------------------------------------------------------------------------------

STISTATUS QtmuConnectDirectPath(UINT slot, UINT pin, eQtmuFilter SelectedFilter, double MinVoltage, double MaxVoltage)
{
  reg_qtmu_strt relay_reg;
  int offset;

  QtmuDebugMessage("In QtmuConnectDirectPath");

  // Find the right register offset depending on 
  // the pin number specified
  offset = qtmu_analog_front_register_offset[pin-1]; 
  
  relay_reg.contents = 0;
  relay_reg.field.W1 = 1;
  // If no filter is selected then use the "real" direct path
  if (SelectedFilter == FilterNotSpecified) {
    relay_reg.field.Range_setting = QTMU_PATH_DIRECT_2_8V;
  }
  else {
    // If there is a filter specified, use the "indirect" path 
    // and connect the selected filter
    relay_reg.field.Range_setting = QTMU_PATH_INDIRECT_2_8V;
  }


  // Filter_NotSpecified leaves the filter selection unchanged.
  if (SelectedFilter != FilterNotSpecified)
  {
    relay_reg.field.W0  = 1; //write protect for filters 
    // Figure out which filter was selected and get the
    // right bit-field encoding
    switch (SelectedFilter) 
    {
    case FilterNotSpecified:
         Shadow(slot)->SelectedFilter(pin, SelectedFilter);
         //should never get here!
    break;
    case FilterOpen:
        relay_reg.field.Filter_setting = QTMU_FILTER_OPEN;
     break;
    case Filter100KHz:
         relay_reg.field.Filter_setting = QTMU_FILTER_100KHZ;
    break;
    case Filter1MHz:
        relay_reg.field.Filter_setting = QTMU_FILTER_1MHZ;
    break;
    case Filter10MHz:
        relay_reg.field.Filter_setting = QTMU_FILTER_10MHZ;
    break;
    default:
        return STISTATUS_ERROR;
    break;
  }
}

  if (QtmuSetRegister(slot, offset, relay_reg.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while connecting direct path");
    return STISTATUS_ERROR;
  }
 
  // Store the selected path for later use (e.g., status display)
  if (SelectedFilter == FilterNotSpecified) 
    Shadow(slot)->ConnectedPath(pin, DirectPath);
  else
    Shadow(slot)->ConnectedPath(pin, IndirectPath);

  // Store the min/max voltage specified for later use
  Shadow(slot)->MinVoltage(pin, MinVoltage);
  Shadow(slot)->MaxVoltage(pin, MaxVoltage);
  
    // Store info about the selected filter for later use
  Shadow(slot)->SelectedFilter(pin, SelectedFilter);

  return STISTATUS_OK;
}

 
//------------------------------------------------------------------------------
//
// STISTATUS QtmuConnectBufferedPath(UINT slot, UINT pin, eQtmuFilter SelectedFilter, double MinVoltage, double MaxVoltage)
//
// Connects the DUT through one of the "buffered paths". There are two buffered paths: one for voltages in 
// the range of -5V to 25V and another for voltages between -25V and 100V. This routine selects the
// appropriate path depending on the min/max voltage specified.
//
// Both paths require a filter to be selected.
//
//------------------------------------------------------------------------------

STISTATUS QtmuConnectBufferedPath(UINT slot, UINT pin, eQtmuFilter SelectedFilter, double MinVoltage, double MaxVoltage)
{
  reg_qtmu_strt relay_reg;
  int offset;

  QtmuDebugMessage("In QtmuConnectBufferedPath");

  // Find the right register offset depending on 
  // the pin number specified
  offset = qtmu_analog_front_register_offset[pin-1]; 
  QtmuDebugMessage("In QtmuConnectBufferedPath - pin %d, offset %x", pin, offset);
  
  relay_reg.contents = 0;
  relay_reg.field.W1 = 1;  //write protect for relays 
  
  // Check if the max voltage is in the range of the 25V buffered path
  if ( ((MaxVoltage >= QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE) && (MaxVoltage <= QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE)) && 
       ((MinVoltage >= QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE) && (MinVoltage <= QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE)) ) {
    relay_reg.field.Range_setting = QTMU_PATH_BUFFERED_25V;
    Shadow(slot)->ConnectedPath(pin, BufferedPath_25V);
  }
  // Now check if the max voltage is in the rage of the 100V buffered path
  else if ( ((MaxVoltage >= QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE) && (MaxVoltage <= QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE)) &&
            ((MinVoltage >= QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE) && (MinVoltage <= QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE)) ) {
    relay_reg.field.Range_setting = QTMU_PATH_BUFFERED_100V;
    Shadow(slot)->ConnectedPath(pin, BufferedPath_100V);
  }
  // Sorry no can do!
  else {    
    QtmuDebugMessage("Error while connecting buffered path - specified voltage out of range");
    return STISTATUS_ERROR;
  }

   // Filter_NotSpecified leaves the filter selection unchanged.
  if (SelectedFilter != FilterNotSpecified)
  {
    relay_reg.field.W0  = 1; //write protect for filters 
    
    // Figure out which filter was selected and get the
    // right bit-field encoding
    switch (SelectedFilter) 
    {
    case FilterNotSpecified:
         Shadow(slot)->SelectedFilter(pin, SelectedFilter);
        //return STISTATUS_OK;
    break;
    case FilterOpen:
        relay_reg.field.Filter_setting = QTMU_FILTER_OPEN;
     break;
    case Filter100KHz:
         relay_reg.field.Filter_setting = QTMU_FILTER_100KHZ;
    break;
    case Filter1MHz:
        relay_reg.field.Filter_setting = QTMU_FILTER_1MHZ;
    break;
    case Filter10MHz:
        relay_reg.field.Filter_setting = QTMU_FILTER_10MHZ;
    break;
    default:
        return STISTATUS_ERROR;
    break;
   }
}

    // Connect the relays to the selected buffered path and the filter
  if (QtmuSetRegister(slot, offset, relay_reg.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while connecting buffered path - set register");
    return STISTATUS_ERROR;
  }

  // Store the min/max voltage specified for later use
  Shadow(slot)->MinVoltage(pin, MinVoltage);
  Shadow(slot)->MaxVoltage(pin, MaxVoltage);

  // Store info about the selected filter for later use
  Shadow(slot)->SelectedFilter(pin, SelectedFilter);

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuSelectFilter(UINT slot, UINT pin, eQtmuFilter SelectedFilter)
//
// Connects/disconnects filters associated with the buffered paths and the 
// indirect path.
//
// This routine supports the following filter specifications:
//
// FilterNotSpecified - Doesn't do anything other than shadowing the information
//                      that no filters have been selected yet.
// FilterOpen         - Opens all filter relays (making the buffered paths
//                      and the indirect path unusable)
// Filter100KHz       - Selects the 100KHz filter
// Filter1MHz         - Selects the 1MHz filter
// Filter10MHz        - Selects the 10MHz filter
//
//------------------------------------------------------------------------------
STISTATUS QtmuSelectFilter(UINT slot, UINT pin, eQtmuFilter SelectedFilter)
{
  reg_qtmu_strt relay;
  int offset;

   QtmuDebugMessage("In QtmuSelectFilter");

  relay.contents = 0;
  relay.field.W0  = 1;

  // Figure out which filter was selected and get the
  // right bit-field encoding
  switch (SelectedFilter) {
  case FilterNotSpecified:
    Shadow(slot)->SelectedFilter(pin, SelectedFilter);
    return STISTATUS_OK;
    break;
  case FilterOpen:
    relay.field.Filter_setting = QTMU_FILTER_OPEN;
    break;
  case Filter100KHz:
    relay.field.Filter_setting = QTMU_FILTER_100KHZ;
    break;
  case Filter1MHz:
    relay.field.Filter_setting = QTMU_FILTER_1MHZ;
    break;
  case Filter10MHz:
    relay.field.Filter_setting = QTMU_FILTER_10MHZ;
    break;
  default:
    return STISTATUS_ERROR;
    break;
  }

  // Find the right register offset depending on 
  // the pin number specified
  offset = qtmu_analog_front_register_offset[pin-1]; 
  QtmuDebugMessage("In QtmuSelectFilter - pin %d, offset %x", pin, offset);

  // Connect the filter
  if (QtmuSetRegister(slot, offset, relay.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while selecting filter - set register");
    return STISTATUS_ERROR;
  } 

  // Store info about the selected filter for later use
  Shadow(slot)->SelectedFilter(pin, SelectedFilter);
  return STISTATUS_OK;
}


//------------------------------------------------------------------------------
//
// STISTATUS QtmuSelectDutInput(UINT slot, UINT pin)
//
// This routine sets up both the QTMU and TMU rider card to receive
// input from the DUT path (as opposed to the TMU bus path)
//
//------------------------------------------------------------------------------
STISTATUS QtmuSelectDutInput(UINT slot, UINT pin)
{
  reg_tmu_tuchctrl     tmu_chctrl;
  reg_qtmu_bus_trg_sel bus_trg_sel;

  QtmuDebugMessage("In QtmuSelectDutInput");

  // First set the QTMU trigger selection mux to
  // connect the DUT or Sync bus (i.e. not Timebus)
  bus_trg_sel.contents = 0;

  if (pin >= QTMU_TRIGGER1) {
    switch (pin) {
    case QTMU_TRIGGER1:
      bus_trg_sel.field.W0    = 1;
      bus_trg_sel.field.Sel_0 = 0;
      break;
    case QTMU_TRIGGER2:
      bus_trg_sel.field.W1    = 1;
      bus_trg_sel.field.Sel_1 = 0;
      break;
    case QTMU_TRIGGER3:
      bus_trg_sel.field.W2    = 1;
      bus_trg_sel.field.Sel_2 = 0;
      break;
    case QTMU_TRIGGER4:
      bus_trg_sel.field.W3    = 1;
      bus_trg_sel.field.Sel_3 = 0;
      break;
    }

    if (QtmuSetRegister(slot, QTMU_BUS_TRG_SEL, bus_trg_sel.contents) != STISTATUS_OK) {
      QtmuDebugMessage("Error while selecting dut input - set *QTMU* register");
      return STISTATUS_ERROR;
    }
  }

  // Now figure out which bits to set in the tmu chctrl register
  tmu_chctrl.contents = 0;
  switch (pin) {
  case QTMU_SIGNAL1_A :
  case QTMU_SIGNAL2_A :
  case QTMU_SIGNAL3_A :
  case QTMU_SIGNAL4_A :
    // Channels on the "start path" connect through STS_DUT_A
    tmu_chctrl.field.WP9 = 1;
    tmu_chctrl.field.STS = TMU_CHCTRL_STS_DUT_A;
    break;
  case QTMU_SIGNAL1_B :
  case QTMU_SIGNAL2_B :
  case QTMU_SIGNAL3_B :
  case QTMU_SIGNAL4_B :
    // Channels on the "stop path" connect through SPS_DUT_B
    tmu_chctrl.field.WP8 = 1;
    tmu_chctrl.field.SPS = TMU_CHCTRL_SPS_DUT_B;
    break;
  case QTMU_TRIGGER1 :
  case QTMU_TRIGGER2 :
  case QTMU_TRIGGER3 :
  case QTMU_TRIGGER4 :
    tmu_chctrl.field.WP7 = 1;
    tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_DUT;
    break;
  default:
    return STISTATUS_ERROR;
  }

  if (QtmuSetRegister(slot, tmu_tuchctrl_offset[pin-1], tmu_chctrl.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while selecting dut input - set *TMU* register");
    return STISTATUS_ERROR;
  }

  // Store information that we are connected to receive input from the DUT
  Shadow(slot)->InputSource(pin,DUT);

  return STISTATUS_OK;

}


//------------------------------------------------------------------------------
//
// STISTATUS QtmuDisconnectPath(UINT slot, UINT pin)
//
// This routine completely disconnects the QTMU channel from the DUT and
// Calbus
//------------------------------------------------------------------------------
STISTATUS QtmuDisconnectPath(UINT slot, UINT pin)
{
  reg_qtmu_strt dut_relay;
  unsigned int offset;

  QtmuDebugMessage("In QtmuDisconnectPath");

  // Find the right register offset depending on 
  // the pin number specified
  offset = qtmu_analog_front_register_offset[pin-1]; 

  // Open all relays connecting that connect the channel to the DUT
  // and calbus
  dut_relay.contents        = 0;
  dut_relay.field.W2        = 1;
  dut_relay.field.Input_sel = QTMU_INPUT_OPEN;

  if (QtmuSetRegister(slot, offset, dut_relay.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while disconnecting path - set register");
    return STISTATUS_ERROR;
  }


  // Store information that we are no longer connected
  Shadow(slot)->ConnectedPath(pin, PathDisconnected);
  return STISTATUS_OK;

}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuReadMeasurements(UINT slot, UINT pin, unsigned int *num_measurements, unsigned int **events, double **measurement)
//
// This routine returns measurements performed on a channel.
// 
// Returns:
// num_measurements :
//      For Streaming TED measurements : the number of events *requested* by the user
//      For all other measurements: the number of (autoretrigger) samples *requested* by the user
// events:
//      An array containing the number of events *actually* obtained during the measurement
//          For single shot measurements : 
//              Always an array of size 1.Currently returning always 1. 
//              When autoretrigger is implemented events will contain the actual number of samples obtained.
//          For frequency, period, duty cycle measurements:
//              An array of size equal to num_measurements. Each element of the array will contain the
//              number of periods actually captured for that particular sample.
//          For Streaming TED measurements :
//              An array of size 1 returning the number of actual edges that were captured.
//              As currently implemented, there is no support for autoretrigger on Streaming TED measurements.
//      The array returned is dynamically allocated with the appropriate size by this routine. It is the calling
//      routine responsibility to delete this array when no longer needed.
// measurement:
//      An array containing the actual measurement results.
//         For single shot, frequency, period and duty cycle measurements:
//             An array of size num_measurements. Each element of the array contains the actual measurement value.
//             If not all requested samples were obtained (e.g., timeout) or was out-of-range then the last few elements of the array
//             will contain TR_NO_FLOAT (e.g., user requests 10 samples, TMU obtains only 6 samples, first 6 elements
//             of "measurement" will contain the 6 measurement samples, last 4 elements will contain TR_NO_FLOAT)
//         For Streaming TED measurements:
//             An array of size num_measurements. Each element of the array corresponds to a captured  edge timestamp. 
//             Last few elements of the array will contain TR_NO_FLOAT if the number of events requested is less than
//             the actual number of events captured.
//      The array returned is dynamically allocated with the appropriate size by this routine. It is the calling
//      routine responsibility to delete this array when no longer needed.
//------------------------------------------------------------------------------
STISTATUS QtmuReadMeasurements(UINT slot, UINT pin, unsigned int *num_measurements, unsigned int **events, double **measurement, unsigned int **st0data, unsigned int **td0data)
{

  STISTATUS sts;
  reg_tmu_tutdcsp   start_time;
  reg_tmu_tutdcsp   stop_time;
  reg_tmu_tutdccnt  count;
  reg_tmu_tutdcad10 tdcad10;
  reg_tmu_tutdcst0  tdcst0;
  reg_tmu_tutdcst1  tdcst1;
  reg_tmu_tutdctd0  tdctd0;
  reg_tmu_tutdctd1  tdctd1;
  reg_tmu_tuchevcnt chevcnt;  
  reg_tmu_tuchstat tmu_chstat;
  
  double real_start_time          = 0.0;
  double real_stop_time           = 0.0;
  double FirstEdge                = 0.0;
  double LastEdge                 = 0.0;
  double TEDMeasurement           = 0.0;
  double PreviousEdge             = 0.0;
  double CurrentEdge              = 0.0;
  double AboveThresholdTime       = 0.0;
  double ElapsedTime              = 0.0;
  unsigned int clk_count          = 0;  
  unsigned int tmu_chdat_offset   = 0;
  unsigned int tmu_chrst_offset   = 0;  
  unsigned int tmu_chevcnt_offset = 0;
  unsigned int tmu_tdcad10_offset[TMU_CHANNELS_PER_RIDER_CARD*TMU_TDC_CHIPS_PER_CHANNEL] = {0, 0, 0, 0};
  unsigned int EventsCaptured    = 0;
  unsigned int Samples           = 0;
  unsigned int i                 = 0;
  unsigned int j                 = 0;
  unsigned int EventsPerSample   = 0;
  bool MuxMode                    = false;
  bool OutOfRange                 = false;
  bool done                       = false;
  int  error_code                 = 0;  
  int  eventsToBurst              = 1;   
   
  QtmuDebugMessage("In QtmuReadMeasurements - slot %d, pin %d", slot, pin);
  qtmu_error_code = QTMU_NO_ERROR; 
  // Readback of raw measurement data is supported only for duty cycle
  // measurements, at this time.
  if (st0data) {
    *st0data = NULL;
  }
  if (td0data) {
    *td0data = NULL;
  }
          
  // Find out details about what was request on the last measurement made on this pin
  switch (Shadow(slot)->MeasurementMode(pin)) {
  case RiseMode:
    Samples = Shadow(slot)->MeasurementParameters<QtmuRiseParameters>(pin)->Samples;
    MuxMode = false;
    eventsToBurst =  Samples * 3 * 2;  // read requires 3 peices of data per edge (which is 2 here)
    break;
  case FallMode:
    Samples = Shadow(slot)->MeasurementParameters<QtmuFallParameters>(pin)->Samples;
    MuxMode = false;
    eventsToBurst =  Samples * 3 * 2;  // read requires 3 peices of data per edge (which is 2 here)
    break;
  case PulseWidthMode:
    Samples = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->Samples;
    MuxMode = false;
    eventsToBurst = Samples * 3 * 2;  // read requires 3 peices of data per edge (which is 2 here)
    break;
  case DelayMode:
    Samples = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->Samples;
    MuxMode = false;
    eventsToBurst =  Samples * 3 * 2;  // read requires 3 peices of data per edge (which is 2 here)
    break;
  case FrequencyMode:
    Samples = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->Samples;
    EventsPerSample = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->EventsPerSample+1;
    MuxMode = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->MuxMode;
    eventsToBurst = 2 * 2 * 2;  //the first 2 is the two pieces of data read back from hardware (first and last edge)
    break;
  case PeriodMode:
    Samples = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->Samples;
    EventsPerSample = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->EventsPerSample+1;
    MuxMode = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->MuxMode;
    eventsToBurst = 2 * 2 * 2;  //the first 2 is the two pieces of data read back from hardware (first and last edge)
    break;
  case DutyCycleMode:
    Samples = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->Samples;
    EventsPerSample = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->EventsPerSample*2+1;
    MuxMode = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->MuxMode;
    eventsToBurst = EventsPerSample * 2 * 2;
    break;
  case TEDMode:
    EventsPerSample = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->Events;
    MuxMode = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->MuxMode;
    eventsToBurst = EventsPerSample * 2 * 2;
    break;
  default:
    *num_measurements = 0;
    *measurement = NULL;
    *events = NULL;
    return STISTATUS_ERROR;
  }

  //check for timeout 
  sts = QtmuMeasurementStatus(slot, pin, &done, &error_code);
  if(!done)
  {
    QtmuDebugMessage("Timeout in QtmuReadMeasurements - slot %d, pin %d - error_code = %d", slot, pin, error_code); 
    if(measurement) 
    {
    	*measurement = new double[Samples];
    	*measurement[0] = TR_NO_FLOAT; 

      if (st0data)
      {
         *st0data = new unsigned int[1];
         *st0data[0] = 0;
      }
      if (td0data)
      {
         *td0data = new unsigned int[1];
         *td0data[0] = 0;
      }
    }

    if(Shadow(slot)->MeasurementMode(pin) == TEDMode)
      *num_measurements = EventsPerSample;
    else 
      *num_measurements = Samples;
    if(*events == NULL){
			*events  = new unsigned int[1]; 
			(*events)[0] = 1;
    }

  
    return STISTATUS_OK;
  }  
  
  
  //pad the data array size based on measurement type.
  //SS is n*3*2 and ted is n*2*2   
  //int32 burstPad = eventsToBurst;  
  int32 burstPad = eventsToBurst ;
  ULONG* dataArray = new ULONG[burstPad];  
  bool burstread = false;
  UINT which_tmu = QTMU_TMUA0;
    
  QtmuDebugMessage("Samples = %d", Samples);

  // Figure out which register offsets to use to obtain the measurement
  // If the measurement was done in muxed mode, then we need to obtain
  // start offset information from each individual TDC. Otherwise, we just
  // read from the TDC assigned to the particular path.
  switch (pin) {
  case QTMU_SIGNAL1_A:
  case QTMU_SIGNAL1_B:
    which_tmu = QTMU_TMUA0;  
    tmu_chdat_offset   = TMUA_TUCH0DAT;
    tmu_chrst_offset   = TMUA_TUCH0RST;
    tmu_chevcnt_offset =  TMUA_TUCH0EVCNT;
    if (MuxMode) {
      tmu_tdcad10_offset[0] = TMUA_TUTDC0AD10;
      tmu_tdcad10_offset[1] = TMUA_TUTDC1AD10;
      tmu_tdcad10_offset[2] = TMUA_TUTDC2AD10;
      tmu_tdcad10_offset[3] = TMUA_TUTDC3AD10;
    }
    else {
      for (i = 0; i < TMU_CHANNELS_PER_RIDER_CARD*TMU_TDC_CHIPS_PER_CHANNEL; i++)
        tmu_tdcad10_offset[i] = TMUA_TUTDC1AD10;
    }
    break;
  case QTMU_SIGNAL2_A:
  case QTMU_SIGNAL2_B:
    which_tmu = QTMU_TMUA1;  
    tmu_chdat_offset   = TMUA_TUCH1DAT;
    tmu_chrst_offset   = TMUA_TUCH1RST;
    tmu_chevcnt_offset = TMUA_TUCH1EVCNT;
    for (i = 0; i < TMU_CHANNELS_PER_RIDER_CARD*TMU_TDC_CHIPS_PER_CHANNEL; i++)
      tmu_tdcad10_offset[i] = TMUA_TUTDC3AD10;
    break;
  case QTMU_SIGNAL3_A:
  case QTMU_SIGNAL3_B:
    which_tmu = QTMU_TMUB0;  
    tmu_chdat_offset   = TMUB_TUCH0DAT;
    tmu_chrst_offset   = TMUB_TUCH0RST;
    tmu_chevcnt_offset = TMUB_TUCH0EVCNT;
    if (MuxMode) {
      tmu_tdcad10_offset[0] = TMUB_TUTDC0AD10;
      tmu_tdcad10_offset[1] = TMUB_TUTDC1AD10;
      tmu_tdcad10_offset[2] = TMUB_TUTDC2AD10;
      tmu_tdcad10_offset[3] = TMUB_TUTDC3AD10;
    }
    else {
      for (i = 0; i < TMU_CHANNELS_PER_RIDER_CARD*TMU_TDC_CHIPS_PER_CHANNEL; i++)
        tmu_tdcad10_offset[i] = TMUB_TUTDC1AD10;
    }
    break;
  case QTMU_SIGNAL4_A:
  case QTMU_SIGNAL4_B:
    which_tmu = QTMU_TMUB1;
    tmu_chdat_offset   = TMUB_TUCH1DAT;
    tmu_chrst_offset   = TMUB_TUCH1RST;
    tmu_chevcnt_offset = TMUB_TUCH1EVCNT;
    for (i = 0; i < TMU_CHANNELS_PER_RIDER_CARD*TMU_TDC_CHIPS_PER_CHANNEL; i++)
      tmu_tdcad10_offset[i] = TMUB_TUTDC3AD10;
    break;
  default:
    return STISTATUS_ERROR;
  }

  //based on which_tmu we can now do the burst read and set the burst flag true
  // We use the threshold "50" so QTMP checker tests won't fail.  Need to
  // figure out why.   BJW, 2008-01-31.
     if (50 < eventsToBurst  && QtmuGoodForBurst(slot) ) 
     {
         sts = ReadQtmuData(slot, which_tmu, burstPad, dataArray, false);     
         burstread =true;
     }  
  
  
  // Process the measurement based on the last measurement mode used on that channel
  switch (Shadow(slot)->MeasurementMode(pin)) {
  // Single shot measurements
  case RiseMode:
  case FallMode:
  case PulseWidthMode:
  case DelayMode:
       
    // Allocate space for the measurements and the number of samples captured
    *measurement = new double[Samples];
    *events      = new unsigned int[1];
    *num_measurements = Samples;

    (*events)[0] = Samples;

    for (i = 0; i < Samples; i++) {

      // Read the measurement data from the hardware
      if(burstread)
      {
          //we read 3 pieces of data for each sample
          //check if our index is out of bounds  removed
          start_time.contents = dataArray[i * 3];
          stop_time.contents = dataArray[(i  * 3) + 1];
          count.contents = dataArray[(i  * 3) + 2];
 
      }  
      else
      {
          QtmuReadRegister(slot, tmu_chdat_offset, &start_time.contents);
          QtmuReadRegister(slot, tmu_chdat_offset, &stop_time.contents);
          QtmuReadRegister(slot, tmu_chdat_offset, &count.contents);  
	  
      }

      // Calculate the actual measurement result
      real_start_time = TMU_BIN_RMODE * start_time.field.TDC_SP;
      real_stop_time = TMU_BIN_RMODE * stop_time.field.TDC_SP;
      clk_count = count.field.TDC_CNT;
     
      //check fpga count to see if the measurement it out of range
      //tutdc01count
      
       if (count.field.TDC_CNT < TMU_MAX_FPGA_COUNT)         
       { 
           if (count.field.NEG)         
            {   
         //QtmuDebugMessage("fpga count is negative");      
            (*measurement)[i] = (real_start_time - clk_count*TMU_TREF) - real_stop_time;
            }                   
            else
            (*measurement)[i] = (real_start_time + clk_count*TMU_TREF) - real_stop_time;   //old eq

            // Check if the stop signal showed up before the start signal.
            // If so, then return a negative measurement

            QtmuDebugMessage("fpga count=  %d", clk_count);
    
            QtmuDebugMessage("Measurement is %fus", (*measurement)[i]*1.0e6);           
      }//if (count.field.TDC_CNT < TMU_MAX_FPGA_COUNT)
       else   
       {
          qtmu_error_code = QTMU_ERROR_MEASUREMENT_OUT_OF_RANGE;
          QtmuDebugMessage("Out of range freq/period measurement - st0");
       }//else

    }//for (i = 0; i < Samples; i++) 
    break;

  case FrequencyMode:
  case PeriodMode:
    // Allocate space for the measurements and the number of events captured
    // per sample
    *measurement = new double[Samples];
    *events      = new unsigned int[Samples];
    *num_measurements = Samples;

    // Loop through all the number of samples requested
    for (i = 0; i < Samples; i++) {
      // Obtain the number of events captured for this sample
      QtmuReadRegister(slot, tmu_chevcnt_offset, &chevcnt.contents);
      EventsCaptured = chevcnt.field.Cnt_evnts;
      QtmuDebugMessage("CHEVCNT is %d", EventsCaptured);
      // Check if we captured at least one complete period
      // (number of events returned is the number of *periods* captured)
      if (EventsCaptured >= 2)
        (*events)[i] = EventsCaptured-1;
      else
        (*events)[i] = 0;
       
      // Assume the measurement was not successful 
      (*measurement)[i] = TR_NO_FLOAT;

      if (EventsCaptured == EventsPerSample) {
        QtmuReadRegister(slot, tmu_tdcad10_offset[i%4], &tdcad10.contents);
        QtmuReadRegister(slot, tmu_chrst_offset,  &tdcst0.contents);    
        QtmuReadRegister(slot, tmu_chdat_offset,  &tdctd0.contents);

        // If restart count reached the maximum count, then consider that
        // we are out of range (i.e., measurement took too long) and get out
        if (tdcst0.field.RC < TMU_MAX_RESTART_COUNT) {

          if (Shadow(slot)->ArmParameters(pin)->EventDelay == 0)
            FirstEdge = 0.0;
          else
            FirstEdge = QtmuEdgeTime(tdctd0.field.TID, tdcst0.field.RC, tdcad10.field.Start_01);

          QtmuDebugMessage("First Edge is %fus (%e)", FirstEdge*1.0e6, FirstEdge);

          QtmuReadRegister(slot, tmu_chrst_offset, &tdcst1.contents);    
          QtmuReadRegister(slot, tmu_chdat_offset,  &tdctd1.contents);    

          // If restart count reached the maximum count, then consider that
          // we are out of range (i.e., measurement took too long) and get out
          if (tdcst1.field.RC < TMU_MAX_RESTART_COUNT) {
            LastEdge = QtmuEdgeTime(tdctd1.field.TID, tdcst1.field.RC, tdcad10.field.Start_01);
            QtmuDebugMessage("Last Edge is %fus (%e)", LastEdge*1.0e6, LastEdge);

            TEDMeasurement = LastEdge - FirstEdge;
            QtmuDebugMessage("TED Measurement is  LastEdge %fus -  FirstEdge %fus =  %fus (%e)", LastEdge, FirstEdge ,  TEDMeasurement*1.0e6, TEDMeasurement);
            if (Shadow(slot)->MeasurementMode(pin) == FrequencyMode) {
              (*measurement)[i] = 1./(TEDMeasurement/(EventsCaptured-1));
              QtmuDebugMessage("Average frequency is %fHz (%e)", (*measurement)[i], (*measurement)[i]);
            }
            else {
              (*measurement)[i] = TEDMeasurement/(EventsCaptured-1);
              QtmuDebugMessage("Average period is %fus (%e)", (*measurement)[i]*1.0e6, (*measurement)[i]);
            }
          }
          else {
            qtmu_error_code = QTMU_ERROR_MEASUREMENT_OUT_OF_RANGE;
            QtmuDebugMessage("Out of range freq/period measurement - st1");
          }
        }
        else {
          qtmu_error_code = QTMU_ERROR_MEASUREMENT_OUT_OF_RANGE;
          QtmuDebugMessage("Out of range freq/period measurement - st0");
        }
      }
    }
    break;

  case DutyCycleMode:
    {
    *measurement = new double[Samples];
    *events      = new unsigned int[Samples];
    *num_measurements = Samples;
    if (st0data) {
       *st0data     = new unsigned int[EventsPerSample];
       //printf("allocating %d words for st0data\n", EventsPerSample);
    }
    if (td0data) {
       *td0data     = new unsigned int[EventsPerSample];
    }

    for (i = 0; i < Samples; i++) {
      QtmuReadRegister(slot, tmu_chevcnt_offset, &chevcnt.contents);
      EventsCaptured = chevcnt.field.Cnt_evnts;
      QtmuDebugMessage("CHEVCNT is %d", EventsCaptured);
      (*events)[i] = (EventsCaptured-1)/2;

      (*measurement)[i] = TR_NO_FLOAT;
       if (st0data) {
          (*st0data)[i]     = 0;
       }
       if (td0data) {
          (*td0data)[i]     = 0;
       }

      //this is the offset for the first edge, it only needs to be read once.
      QtmuReadRegister(slot, tmu_tdcad10_offset[i%4], &tdcad10.contents);
	    
      if (EventsCaptured == EventsPerSample) {
        AboveThresholdTime = 0.0;
        for (j = 0; j < EventsCaptured; j++) {
            // Read the measurement data from the hardware
            if(burstread)
            {
                 tdcst0.contents = dataArray[j * 2];
                 tdctd0.contents = dataArray[(j  * 2) + 1];         
                 if (st0data) {
                    (*st0data)[j] = dataArray[j * 2];
                 }
                 if (td0data) {
                    (*td0data)[j] = dataArray[(j * 2) + 1];
                 }
            }  
            else
            {
 
             QtmuReadRegister(slot, tmu_chrst_offset,  &tdcst0.contents);    
             QtmuReadRegister(slot, tmu_chdat_offset,  &tdctd0.contents);  
             if (st0data) {
                (*st0data)[j] = tdcst0.contents;
             }
             if (td0data) {
                (*td0data)[j] = tdctd0.contents;
             }
             } 
        
          // If restart count reached the maximum count, then consider that
          // we are out of range (i.e., measurement took too long) and get out
          if (tdcst0.field.RC < TMU_MAX_RESTART_COUNT) {
            if ( (j==0) && (Shadow(slot)->ArmParameters(pin)->EventDelay == 0)) {
              PreviousEdge = 0.0;
              FirstEdge = 0.0;
            }
            else {
              if ((j % 2) == 0) {
                PreviousEdge = QtmuEdgeTime(tdctd0.field.TID, tdcst0.field.RC, tdcad10.field.Start_01);
                if (j == 0)
                  FirstEdge = PreviousEdge;
              }
              else {  
                CurrentEdge = QtmuEdgeTime(tdctd0.field.TID, tdcst0.field.RC, tdcad10.field.Start_01);
                QtmuDebugMessage("Curr = %e, Prev = %e, Time =%e", CurrentEdge, PreviousEdge, CurrentEdge - PreviousEdge);
                AboveThresholdTime += CurrentEdge - PreviousEdge;
              }
            }
          }
          else {
            qtmu_error_code = QTMU_ERROR_MEASUREMENT_OUT_OF_RANGE;
            QtmuDebugMessage("Out of range duty cycle measurement");
            OutOfRange = true;
            break;
          }
        }
        if (!OutOfRange)
          (*measurement)[i] = (AboveThresholdTime/(PreviousEdge - FirstEdge)*100);
      }
    }
    break;
    } // case DutyCycleMode

  case TEDMode:
    QtmuReadRegister(slot, tmu_chevcnt_offset, &chevcnt.contents);
    EventsCaptured = chevcnt.field.Cnt_evnts;
    QtmuDebugMessage("CHEVCNT is %d", EventsCaptured);
    *measurement = new double[EventsPerSample];
    *num_measurements = EventsPerSample;
    *events = new unsigned int[1];

    (*events)[0] = EventsCaptured;

    i = 0;
    //this is the offset for the first edge, it only needs to be read once.
    QtmuReadRegister(slot, tmu_tdcad10_offset[i%4], &tdcad10.contents); 
    
    if (EventsCaptured <= EventsPerSample) {
      for (; i < EventsCaptured; i++) {
        
      // Read the measurement data from the hardware
      burstread = false; // added SPR155930
      if(burstread)
      {
          tdcst0.contents = dataArray[i * 2];
          //printf("st0 = %x \n", tdcst0.contents);
          tdctd0.contents = dataArray[(i  * 2) + 1]; 
          //printf("td0 = %x \n", tdctd0.contents);
           // printf("I am here");                          
      }  
      else
      { 
        QtmuReadRegister(slot, tmu_chrst_offset,  &tdcst0.contents);    
        QtmuReadRegister(slot, tmu_chdat_offset,  &tdctd0.contents);  
      } 
      
      
        // If restart count reached the maximum count, then consider that
        // we are out of range (i.e., measurement took too long) and get out
        if (tdcst0.field.RC >= TMU_MAX_RESTART_COUNT) 
          break;

        if ( (i==0) && (Shadow(slot)->ArmParameters(pin)->EventDelay == 0))
          (*measurement)[i] = 0.0;
        else    
          (*measurement)[i] = QtmuEdgeTime(tdctd0.field.TID, tdcst0.field.RC, tdcad10.field.Start_01);

        if (Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->TimeFormat == TimeRelative) {
          if (i == 0) {
            ElapsedTime =  (*measurement)[i];
          }
          else {
            (*measurement)[i] -=  ElapsedTime;
            ElapsedTime +=  (*measurement)[i];
            //printf("ElapsedTime = %7.6fns \n", ElapsedTime*1e9);
          }
        }
 
        QtmuDebugMessage("Event at %fus (%e)", (*measurement)[i]*1.0e6, (*measurement)[i]);
      }    
    }
    else {
      qtmu_error_code = QTMU_ERROR_INVALID_NUMBER_OF_EDGES;
      QtmuDebugMessage("Invalid number of edges captured!");
    }

    for ( ; i < EventsPerSample; i++)
      (*measurement)[i] = TR_NO_FLOAT;
      
    break;

  default:
    *num_measurements = 0;
    *measurement = NULL;
    *st0data = NULL;
    *td0data = NULL;
    *events = NULL;
    qtmu_error_code = QTMU_ERROR_MEASURE_MODE_NOT_SELECTED;
    return STISTATUS_ERROR;
  }
  Shadow(slot)->setResult(pin, (*measurement)[0]);
  //store results for status display
  if(!OutOfRange && ((*measurement)[0] != TR_NO_FLOAT)) 
      SetQtmuResults(slot, pin, (*measurement), Samples, true);
  else
      SetQtmuResults(slot, pin, (*measurement), Samples, false);
  
  return STISTATUS_OK;
}   

//------------------------------------------------------------------------------
//
// STISTATUS QtmuConnectDutPath(UINT slot, UINT pin)
//
// Connects a channel to the DUT 
//
//------------------------------------------------------------------------------
STISTATUS QtmuConnectDutPath(UINT slot, UINT pin)
{
  reg_qtmu_strt dut_relay;
  unsigned int offset;

  QtmuDebugMessage("In QtmuConnectDutPath");

  // Find the right register offset depending on 
  // the pin number specified
  offset = qtmu_analog_front_register_offset[pin-1]; 

  // Select input coming from the DUT
  dut_relay.contents        = 0;
  dut_relay.field.W2        = 1;
  dut_relay.field.Input_sel = QTMU_INPUT_FROM_DUT;

  if (QtmuSetRegister(slot, offset, dut_relay.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while connecting DUT path - set register");
    return STISTATUS_ERROR;
  }


  // Store current input source for future use
  Shadow(slot)->InputSource(pin, DUT);

  return STISTATUS_OK;

}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuConnectCalBusPath(UINT slot, UINT pin)
//
// Connects a channel to the internal QTMU cal bus
//
//------------------------------------------------------------------------------
STISTATUS QtmuConnectCalBusPath(UINT slot, UINT pin)
{
  reg_qtmu_strt dut_relay;
  unsigned int offset;

  QtmuDebugMessage("In QtmuConnectCalBusPath");

  // Find the right register offset depending on 
  // the pin number specified
  offset = qtmu_analog_front_register_offset[pin-1]; 

  // Connect the channel to the cal bus
  dut_relay.contents        = 0;
  dut_relay.field.W2        = 1;
  dut_relay.field.Input_sel = QTMU_INPUT_FROM_CALBUS;

  if (QtmuSetRegister(slot, offset, dut_relay.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while connecting calbus  - set register");
    return STISTATUS_ERROR;
  }

  Shadow(slot)->InputSource(pin, Calbus);

  return STISTATUS_OK;

}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuSetRegister(UINT slot, UINT offset, STEPREG value)
//
// Writes a 16-bit hardware register
//
//------------------------------------------------------------------------------
STISTATUS QtmuSetRegister(UINT slot, UINT offset, STEPREG value)
{
  STISTATUS sts;

  WriteRegister(slot, offset, value);

  QtmuDebugMessage("WriteRegister: (Addr: 0x%4.4x) Slot %2.2d, offset 0x%4.4x  - 0x%4.4x", slot*0x400+offset, slot, offset, value);

  // WriteRegister doesn't really return anything meaningful...
  // So we have to believe everything went fine...
  sts = STISTATUS_OK;
  return sts;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuSetRegister(UINT slot, UINT offset, unsigned int value)
//
// Writes a 32-bit hardware register (one that is mapped from huge space)
//
//------------------------------------------------------------------------------
STISTATUS QtmuSetRegister(UINT slot, UINT offset, unsigned int value)
{
  // This routine assumes we are writing to the TMU rider card
  // since we got a 32-bit value.

  huge_value hvalue;

  hvalue.contents = value;

#if defined Linux  | defined WIN32

  // Write the most significant word to the QTMU high-half register
  if (QtmuSetRegister(slot, QTMU_HIHALF, hvalue.words.msw) != STISTATUS_OK)
    return STISTATUS_ERROR;

  // Write the least significant word to the actual register we want
  if (QtmuSetRegister(slot, offset, hvalue.words.lsw) != STISTATUS_OK)
    return STISTATUS_ERROR;

#else
  #error "Platform/OS not supported"
#endif

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuReadRegister(UINT slot, UINT offset, STEPREG *value)
//
// Reads a 16-bit register
//
//------------------------------------------------------------------------------
STISTATUS QtmuReadRegister(UINT slot, UINT offset, STEPREG *value)
{
  STISTATUS sts;

  ReadRegister(slot, offset, value);

  QtmuDebugMessage("ReadRegister:  (Addr: 0x%4.4x) Slot %2.2d, offset 0x%4.4x  - 0x%4.4x", slot*0x400+offset, slot, offset, *value);

  // ReadRegister doesn't really return anything meaningful...
  // So we have to believe everything went fine...
  sts = STISTATUS_OK;
  return sts;

}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuReadRegister(UINT slot, UINT offset, unsigned int *value)
//
// Reads a 32-bit register (one that is mapped from huge space)
//
//------------------------------------------------------------------------------
STISTATUS QtmuReadRegister(UINT slot, UINT offset, unsigned int  *value)
{
  huge_value hvalue;

#if defined Linux  | defined WIN32

  if (QtmuReadRegister(slot, offset, &hvalue.words.lsw) != STISTATUS_OK)
    return STISTATUS_ERROR;

  if (QtmuReadRegister(slot, QTMU_HIHALF, &hvalue.words.msw) != STISTATUS_OK)
    return STISTATUS_ERROR;

#else
  #error "Platform/OS not supported"
#endif

  *value = hvalue.contents;

  QtmuDebugMessage("ReadRegister:  (Addr: 0x%4.4x) Slot %2.2d, offset 0x%4.4x  - 0x%8.8x", slot*0x400+offset, slot, offset, *value);

  return STISTATUS_OK; 
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuSetCalpot(UINT slot, UINT pin, eQtmuCalpotRegister calpot_reg, unsigned char value)
//
//------------------------------------------------------------------------------
STISTATUS QtmuSetCalpot(UINT slot, UINT pin, eQtmuCalpotRegister calpot_reg, unsigned char value)
{
  reg_qtmu_pot_chan pot_selection;
  reg_qtmu_pot_data pot_data;

  QtmuDebugMessage("In QtmuSetCalpot"); 
 
  pot_selection.contents = 0;
  pot_data.contents = 0;

  switch (pin) {
  case QTMU_SIGNAL1_A:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL0;
    pot_selection.field.Line = QTMU_POT_LINE_START;
    break;
  case QTMU_SIGNAL1_B:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL0;
    pot_selection.field.Line = QTMU_POT_LINE_STOP;
    break;
  case QTMU_TRIGGER1:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL0;
    pot_selection.field.Line = QTMU_POT_LINE_TRIGGER;
    break;
  case QTMU_SIGNAL2_A:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL1;
    pot_selection.field.Line = QTMU_POT_LINE_START;
    break;
  case QTMU_SIGNAL2_B:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL1;
    pot_selection.field.Line = QTMU_POT_LINE_STOP;
    break;
  case QTMU_TRIGGER2:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL1;
    pot_selection.field.Line = QTMU_POT_LINE_TRIGGER;
    break;
  case QTMU_SIGNAL3_A:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL2;
    pot_selection.field.Line = QTMU_POT_LINE_START;
    break;
  case QTMU_SIGNAL3_B:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL2;
    pot_selection.field.Line = QTMU_POT_LINE_STOP;
    break;
  case QTMU_TRIGGER3:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL2;
    pot_selection.field.Line = QTMU_POT_LINE_TRIGGER;
    break;
  case QTMU_SIGNAL4_A:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL3;
    pot_selection.field.Line = QTMU_POT_LINE_START;
    break;
  case QTMU_SIGNAL4_B:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL3;
    pot_selection.field.Line = QTMU_POT_LINE_STOP;
    break;
  case QTMU_TRIGGER4:
    pot_selection.field.Chan = QTMU_POT_CHAN_CHANNEL3;
    pot_selection.field.Line = QTMU_POT_LINE_TRIGGER;
    break;
  default:
    return STISTATUS_ERROR;
  }

  if (QtmuSetRegister(slot, QTMU_POT_CHAN, pot_selection.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while selecting calpot");
    return STISTATUS_ERROR;
  }

  switch (calpot_reg) {
  case wiperA:
    pot_data.field.A0 = QTMU_POT_WIPERA;
    break;
  case wiperB:
    pot_data.field.A0 = QTMU_POT_WIPERB;
    break;
  }

  pot_data.field.data = value;

  if (QtmuSetRegister(slot, QTMU_POT_DATA, pot_data.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while writing calpot data  set calpot");
    return STISTATUS_ERROR;
  }

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuDisconnectCalbusFromBackplane(UINT slot)
//
//------------------------------------------------------------------------------
STISTATUS QtmuDisconnectCalbusFromBackplane(UINT slot)
{
  reg_qtmu_misc_rlys relay_reg;

  QtmuDebugMessage("In QtmuDisconnectCalbusFromBackplane");

  relay_reg.contents = 0;
  relay_reg.field.W0       = 1;
  relay_reg.field.Calbus   = 0;

  if (QtmuSetRegister(slot, QTMU_MISC_RLYS, relay_reg.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while disconnecting calbus from backplane - set register");
    return STISTATUS_ERROR;
  }

  return STISTATUS_OK;

}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuConnectCalbusToBackplane(UINT slot)
//
//------------------------------------------------------------------------------
STISTATUS QtmuConnectCalbusToBackplane(UINT slot)
{
  reg_qtmu_misc_rlys relay_reg;

  QtmuDebugMessage("In QtmuConnectCalbusToBackplane");

  relay_reg.contents = 0;
  relay_reg.field.W0       = 1;
  relay_reg.field.Calbus   = QTMU_CAL_HI | QTMU_CAL_LO;

  if (QtmuSetRegister(slot, QTMU_MISC_RLYS, relay_reg.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while connecting calbus to backplane - set register");
    return STISTATUS_ERROR;
  }

  return STISTATUS_OK;
}


// Do a "synchronizing read;" that is, read from a register on the same rider
// card (and controlled by the same FPGA) as the channel currently being
// programmed.  This is done to ensure that the any previous serial DAC
// write(s) is complete before beginning a new DAC write.  We don't care about
// the value; just doing the read forces the FPGA to "sync" with the CPU.  See
// SPR 146225.
STISTATUS SynchRead(UINT slot, UINT pin)
{
  STEPREG data;
  unsigned int tmu_chstat_offset = 0;
  // This determines which status register to read.  In other words, it picks
  // a TUCHxSTAT register controlled by the same FPGA as the "current" QTMU
  // pin.
  switch (pin) {
  case QTMU_SIGNAL1_A:
  case QTMU_SIGNAL1_B:
    tmu_chstat_offset = TMUA_TUCH0STAT;
    break;
  case QTMU_SIGNAL2_A:
  case QTMU_SIGNAL2_B:
    tmu_chstat_offset = TMUA_TUCH1STAT;
    break;
  case QTMU_SIGNAL3_A:
  case QTMU_SIGNAL3_B:
    tmu_chstat_offset = TMUB_TUCH0STAT;
    break;
  case QTMU_SIGNAL4_A:
  case QTMU_SIGNAL4_B:
    tmu_chstat_offset = TMUB_TUCH1STAT;
    break;    
  default:
    return STISTATUS_ERROR;
  }

  QtmuReadRegister(slot, tmu_chstat_offset, &data);
  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuApplySignalLevels(UINT slot, UINT pin)
//
//------------------------------------------------------------------------------
STISTATUS QtmuApplySignalLevels(UINT slot, UINT pin)
{
  double StartThreshold            = 0.0;
  double StartHysteresis           = 0.0;
  double StopThreshold             = 0.0;
  double StopHysteresis            = 0.0;
  unsigned int ReferenceChannel    = 0;
  unsigned short start_thd_dac     = 0;
  unsigned short start_hyst_dac    = 0;
  unsigned short stop_thd_dac      = 0;
  unsigned short stop_hyst_dac     = 0;
  unsigned int start_thd_offset    = 0;
  unsigned int start_hyst_offset   = 0;
  unsigned int stop_thd_offset     = 0;
  unsigned int stop_hyst_offset    = 0;
  bool isChanA = true;
  UINT start_pin;
  
  reg_tmu_tuchstthd start_threshold_register;
  reg_tmu_tuchsthya start_hysteresis_register;
  reg_tmu_tuchsphya stop_hysteresis_register;
  reg_tmu_tuchspthd stop_threshold_register;

  QtmuDebugMessage("In QtmuApplySignalLevels");

  qtmu_error_code = QTMU_NO_ERROR;

  switch(Shadow(slot)->MeasurementMode(pin)) {
  case RiseMode:
  case FallMode:
  case PulseWidthMode:
    if (Shadow(slot)->vol(pin) > Shadow(slot)->MaxVoltage(pin))
      qtmu_error_code = QTMU_ERROR_VOL_GREATER_THAN_MAX;
    else if (Shadow(slot)->vol(pin) < Shadow(slot)->MinVoltage(pin)) 
      qtmu_error_code = QTMU_ERROR_VOL_LESS_THAN_MIN;
    else if (Shadow(slot)->voh(pin) > Shadow(slot)->MaxVoltage(pin))
      qtmu_error_code = QTMU_ERROR_VOH_GREATER_THAN_MAX;
    else if (Shadow(slot)->voh(pin) < Shadow(slot)->MinVoltage(pin)) 
      qtmu_error_code = QTMU_ERROR_VOH_LESS_THAN_MIN;
    break;

  case DelayMode:
    ReferenceChannel = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel;
    if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StartThreshold == Voh) {
      if (Shadow(slot)->voh(ReferenceChannel) > Shadow(slot)->MaxVoltage(ReferenceChannel))
        qtmu_error_code = QTMU_ERROR_VOH_GREATER_THAN_MAX;
      else if (Shadow(slot)->voh(ReferenceChannel) < Shadow(slot)->MinVoltage(ReferenceChannel)) 
        qtmu_error_code = QTMU_ERROR_VOH_LESS_THAN_MIN;      
    }
    else {
      if (Shadow(slot)->vol(ReferenceChannel) > Shadow(slot)->MaxVoltage(ReferenceChannel))
        qtmu_error_code = QTMU_ERROR_VOL_GREATER_THAN_MAX;
      else if (Shadow(slot)->vol(ReferenceChannel) < Shadow(slot)->MinVoltage(ReferenceChannel)) 
        qtmu_error_code = QTMU_ERROR_VOL_LESS_THAN_MIN;      
    }

    if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StopThreshold == Voh) {
      if (Shadow(slot)->voh(pin) > Shadow(slot)->MaxVoltage(pin))
        qtmu_error_code = QTMU_ERROR_VOH_GREATER_THAN_MAX;
      else if (Shadow(slot)->voh(pin) < Shadow(slot)->MinVoltage(pin)) 
        qtmu_error_code = QTMU_ERROR_VOH_LESS_THAN_MIN;      
    }
    else {
      if (Shadow(slot)->vol(pin) > Shadow(slot)->MaxVoltage(pin))
        qtmu_error_code = QTMU_ERROR_VOL_GREATER_THAN_MAX;
      else if (Shadow(slot)->vol(pin) < Shadow(slot)->MinVoltage(pin)) 
        qtmu_error_code = QTMU_ERROR_VOL_LESS_THAN_MIN;      
    }
    break;

  case FrequencyMode:
  case PeriodMode:
  case DutyCycleMode:
  case TEDMode:
    if (Shadow(slot)->voh(pin) > Shadow(slot)->MaxVoltage(pin))
      qtmu_error_code = QTMU_ERROR_VOH_GREATER_THAN_MAX;
    else if (Shadow(slot)->voh(pin) < Shadow(slot)->MinVoltage(pin)) 
      qtmu_error_code = QTMU_ERROR_VOH_LESS_THAN_MIN;
    break;

  default:
    QtmuDebugMessage("Error while applying signal levels - invalid measurement mode");
    qtmu_error_code = QTMU_ERROR_MEASUREMENT_MODE_NOT_SELECTED;
    break;
  }

  if (qtmu_error_code != QTMU_NO_ERROR)
    return STISTATUS_ERROR;

  switch(Shadow(slot)->MeasurementMode(pin)) {
  case RiseMode:
    StartThreshold       = Shadow(slot)->vol(pin);
    StartHysteresis      = Shadow(slot)->vol_hyst(pin);
    StopThreshold        = Shadow(slot)->voh(pin);
    StopHysteresis       = Shadow(slot)->voh_hyst(pin);
    break;

  case FallMode:
    StartThreshold       = Shadow(slot)->voh(pin);
    StartHysteresis      = Shadow(slot)->voh_hyst(pin);
    StopThreshold        = Shadow(slot)->vol(pin);
    StopHysteresis       = Shadow(slot)->vol_hyst(pin);
    break;

  case PulseWidthMode:
    if (Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->StartThreshold == Voh) {
      StartThreshold       = Shadow(slot)->voh(pin);
      StartHysteresis      = Shadow(slot)->voh_hyst(pin);
    }
    else {
      StartThreshold       = Shadow(slot)->vol(pin);
      StartHysteresis      = Shadow(slot)->vol_hyst(pin);
    }

    if (Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->StopThreshold == Voh) {
      StopThreshold        = Shadow(slot)->voh(pin);
      StopHysteresis       = Shadow(slot)->voh_hyst(pin);
    }
    else {
      StopThreshold        = Shadow(slot)->vol(pin);
      StopHysteresis       = Shadow(slot)->vol_hyst(pin);
    }
    break;

  case DelayMode:
    ReferenceChannel = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel;
    if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StartThreshold == Voh) {
      StartThreshold       = Shadow(slot)->voh(ReferenceChannel);
      StartHysteresis      = Shadow(slot)->voh_hyst(ReferenceChannel);
    }
    else {
      StartThreshold       = Shadow(slot)->vol(ReferenceChannel);
      StartHysteresis      = Shadow(slot)->vol_hyst(ReferenceChannel);
    }  
    if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StopThreshold == Voh) {
      StopThreshold        = Shadow(slot)->voh(pin);
      StopHysteresis       = Shadow(slot)->voh_hyst(pin);
    }
    else {
      StopThreshold        = Shadow(slot)->vol(pin);
      StopHysteresis       = Shadow(slot)->vol_hyst(pin);
    }  
    break;

  case FrequencyMode:
    if (Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->StartThreshold == Voh) {
      StopThreshold       = Shadow(slot)->voh(pin);
      StopHysteresis      = Shadow(slot)->voh_hyst(pin);
      StartThreshold      = Shadow(slot)->vol(pin);
      StartHysteresis     = Shadow(slot)->vol_hyst(pin);
    }
    else {
      StopThreshold       = Shadow(slot)->vol(pin);
      StopHysteresis      = Shadow(slot)->vol_hyst(pin);
      StartThreshold      = Shadow(slot)->voh(pin);
      StartHysteresis     = Shadow(slot)->voh_hyst(pin);
    } 
    break;

  case PeriodMode:
    if (Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->StartThreshold == Voh) {
      StopThreshold       = Shadow(slot)->voh(pin);
      StopHysteresis      = Shadow(slot)->voh_hyst(pin);
      StartThreshold      = Shadow(slot)->vol(pin);
      StartHysteresis     = Shadow(slot)->vol_hyst(pin);
    }
    else {
      StopThreshold       = Shadow(slot)->vol(pin);
      StopHysteresis      = Shadow(slot)->vol_hyst(pin);
      StartThreshold      = Shadow(slot)->voh(pin);
      StartHysteresis     = Shadow(slot)->voh_hyst(pin);
    }
    break;

  case DutyCycleMode:
    if (Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->StartThreshold == Voh) {
      StopThreshold       = Shadow(slot)->voh(pin);
      StopHysteresis      = Shadow(slot)->voh_hyst(pin);
      StartThreshold      = Shadow(slot)->vol(pin);
      StartHysteresis     = Shadow(slot)->vol_hyst(pin);
    }
    else {
      StopThreshold       = Shadow(slot)->vol(pin);
      StopHysteresis      = Shadow(slot)->vol_hyst(pin);
      StartThreshold      = Shadow(slot)->voh(pin);
      StartHysteresis     = Shadow(slot)->voh_hyst(pin);
    } 
    break;

  case TEDMode:
    if (Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->Threshold == Voh) {
      StopThreshold       = Shadow(slot)->voh(pin);
      StopHysteresis      = Shadow(slot)->voh_hyst(pin);
      StartThreshold      = Shadow(slot)->vol(pin);
      StartHysteresis     = Shadow(slot)->vol_hyst(pin);
    }
    else {
      StopThreshold       = Shadow(slot)->vol(pin);
      StopHysteresis      = Shadow(slot)->vol_hyst(pin);
      StartThreshold      = Shadow(slot)->voh(pin);
      StartHysteresis     = Shadow(slot)->voh_hyst(pin);
    }
    break;

  default:
    qtmu_error_code = QTMU_ERROR_MEASUREMENT_MODE_NOT_SELECTED;
    QtmuDebugMessage("Error while applying signal levels - invalid measurement mode");
    return STISTATUS_ERROR;
  }
  
  switch (pin) {
  case QTMU_SIGNAL1_A:
    start_thd_offset  = TMUA_TUCH0STTHD;
    start_hyst_offset = TMUA_TUCH0STHYA;
    stop_thd_offset   = TMUA_TUCH0SPTHD;
    stop_hyst_offset  = TMUA_TUCH0SPHYA;
    isChanA = true;
    break;
  case QTMU_SIGNAL1_B:
    start_thd_offset  = TMUA_TUCH0STTHD;
    start_hyst_offset = TMUA_TUCH0STHYB;
    stop_thd_offset   = TMUA_TUCH0SPTHD;
    stop_hyst_offset  = TMUA_TUCH0SPHYB;
    isChanA = false;
    break;
  case QTMU_SIGNAL2_A:
    start_thd_offset  = TMUA_TUCH1STTHD;
    start_hyst_offset = TMUA_TUCH1STHYA;
    stop_thd_offset   = TMUA_TUCH1SPTHD;
    stop_hyst_offset  = TMUA_TUCH1SPHYA;
    isChanA = true;    
    break;
  case QTMU_SIGNAL2_B:
    start_thd_offset  = TMUA_TUCH1STTHD;
    start_hyst_offset = TMUA_TUCH1STHYB;
    stop_thd_offset   = TMUA_TUCH1SPTHD;
    stop_hyst_offset  = TMUA_TUCH1SPHYB;
    isChanA = false;    
    break;
  case QTMU_SIGNAL3_A:
    start_thd_offset  = TMUB_TUCH0STTHD;
    start_hyst_offset = TMUB_TUCH0STHYA;
    stop_thd_offset   = TMUB_TUCH0SPTHD;
    stop_hyst_offset  = TMUB_TUCH0SPHYA;
    isChanA = true;    
    break;
  case QTMU_SIGNAL3_B:
    start_thd_offset  = TMUB_TUCH0STTHD;
    start_hyst_offset = TMUB_TUCH0STHYB;
    stop_thd_offset   = TMUB_TUCH0SPTHD;
    stop_hyst_offset  = TMUB_TUCH0SPHYB;
    isChanA = false;    
   break;
  case QTMU_SIGNAL4_A:
    start_thd_offset  = TMUB_TUCH1STTHD;
    start_hyst_offset = TMUB_TUCH1STHYA;
    stop_thd_offset   = TMUB_TUCH1SPTHD;
    stop_hyst_offset  = TMUB_TUCH1SPHYA;
    isChanA = true;    
    break;
  case QTMU_SIGNAL4_B:
    start_thd_offset  = TMUB_TUCH1STTHD;
    start_hyst_offset = TMUB_TUCH1STHYB;
    stop_thd_offset   = TMUB_TUCH1SPTHD;
    stop_hyst_offset  = TMUB_TUCH1SPHYB;
    isChanA = false;   
    break;
  default:
    QtmuDebugMessage("Error while applying signal levels - invalid signal pin");
    return STISTATUS_ERROR;
  }

  if (Shadow(slot)->MeasurementMode(pin) == DelayMode) {
    switch (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel) {
    case QTMU_SIGNAL1_A:
      start_thd_offset  = TMUA_TUCH0STTHD;
      start_hyst_offset = TMUA_TUCH0STHYA;
      break;
    case QTMU_SIGNAL1_B:
      start_thd_offset  = TMUA_TUCH0STTHD;
      start_hyst_offset = TMUA_TUCH0STHYB;
      break;
    case QTMU_SIGNAL2_A:
      start_thd_offset  = TMUA_TUCH1STTHD;
      start_hyst_offset = TMUA_TUCH1STHYA;
      break;
    case QTMU_SIGNAL2_B:
      start_thd_offset  = TMUA_TUCH1STTHD;
      start_hyst_offset = TMUA_TUCH1STHYB;
      break;
    case QTMU_SIGNAL3_A:
      start_thd_offset  = TMUB_TUCH0STTHD;
      start_hyst_offset = TMUB_TUCH0STHYA;
      break;
    case QTMU_SIGNAL3_B:
      start_thd_offset  = TMUB_TUCH0STTHD;
      start_hyst_offset = TMUB_TUCH0STHYB;
      break;
    case QTMU_SIGNAL4_A:
      start_thd_offset  = TMUB_TUCH1STTHD;
      start_hyst_offset = TMUB_TUCH1STHYA;
      break;
    case QTMU_SIGNAL4_B:
      start_thd_offset  = TMUB_TUCH1STTHD;
      start_hyst_offset = TMUB_TUCH1STHYB;
      break;
    }
  }
  
    if (Shadow(slot)->MeasurementMode(pin) == DelayMode)
        start_pin = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel;
    else
        start_pin = pin;
    
    if(isChanA)
    {
        start_thd_dac  = QtmuLevelDACCode(slot, start_pin, InputA_Start, StartThreshold);
        start_hyst_dac = QtmuHystDACCode(slot, start_pin,InputA_StartHyst , StartHysteresis);
    }
    else
    {
        start_thd_dac  = QtmuLevelDACCode(slot, start_pin, InputB_Start, StartThreshold);
        start_hyst_dac = QtmuHystDACCode(slot, start_pin,InputB_StartHyst , StartHysteresis); 
    }  

    start_threshold_register.contents     = 0;
    start_threshold_register.field.WP1    = 1;
    start_threshold_register.field.ST_THD = start_thd_dac;
    
    SynchRead(slot, start_pin);
    if (QtmuSetRegister(slot, start_thd_offset, start_threshold_register.contents) != STISTATUS_OK) {
        QtmuDebugMessage("Error while applying signal levels - writing start threshold register");
        return STISTATUS_ERROR;
    }
    
    start_hysteresis_register.contents     = 0;
    start_hysteresis_register.field.WP1    = 1;
    start_hysteresis_register.field.ST_HYS = start_hyst_dac;
    
    SynchRead(slot, start_pin);
    if (QtmuSetRegister(slot, start_hyst_offset, start_hysteresis_register.contents) != STISTATUS_OK) {
        QtmuDebugMessage("Error while applying signal levels - writing start hysteresis register");
        return STISTATUS_ERROR;
    }
   
    
  if(isChanA)
  {  
    stop_thd_dac   = QtmuLevelDACCode(slot, pin, InputA_Stop, StopThreshold);
    stop_hyst_dac  = QtmuHystDACCode(slot, pin, InputA_StopHyst, StopHysteresis);
  }
  else
  {
    stop_thd_dac   = QtmuLevelDACCode(slot, pin, InputB_Stop, StopThreshold);
    stop_hyst_dac  = QtmuHystDACCode(slot, pin, InputB_StopHyst, StopHysteresis);      
  }
  
  stop_threshold_register.contents     = 0;
  stop_threshold_register.field.WP1    = 1;
  stop_threshold_register.field.SP_THD = stop_thd_dac;
  
  SynchRead(slot, pin);
  if (QtmuSetRegister(slot, stop_thd_offset, stop_threshold_register.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while applying signal levels - writing stop threshold register");
    return STISTATUS_ERROR;
  }

  stop_hysteresis_register.contents     = 0;
  stop_hysteresis_register.field.WP1    = 1;
  stop_hysteresis_register.field.SP_HYS = stop_hyst_dac;

  SynchRead(slot, pin);
  if (QtmuSetRegister(slot, stop_hyst_offset, stop_hysteresis_register.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while applying signal levels - writing stop hysteresis register");
    return STISTATUS_ERROR;
  }
  SynchRead(slot, pin);

#ifdef	CPU_WAIT
  WaituSec(QTMU_LEVEL_DAC_DELAY);
#else
  WaitWithSlotWrite(QTMU_LEVEL_DAC_DELAY * 10, slot);
#endif
    
  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuApplyTriggerLevels(UINT slot, UINT pin)
//
//------------------------------------------------------------------------------
STISTATUS QtmuApplyTriggerLevels(UINT slot, UINT pin)
{
  unsigned short trigger_thd_dac   = 0;
  unsigned short trigger_hyst_dac  = 0;
  unsigned int trigger_thd_offset  = 0;
  unsigned int trigger_hyst_offset = 0;
  reg_tmu_tuchtrthd trigger_threshold_register;
  reg_tmu_tuchtrhys trigger_hysteresis_register;

  QtmuDebugMessage("In QtmuApplyTriggerLevels");

  if (Shadow(slot)->vtrig(pin) > Shadow(slot)->MaxVoltage(pin)) {
    qtmu_error_code = QTMU_ERROR_VTRIG_GREATER_THAN_MAX;
    return STISTATUS_ERROR;
  }
  else if (Shadow(slot)->vtrig(pin) < Shadow(slot)->MinVoltage(pin)) {
    qtmu_error_code = QTMU_ERROR_VTRIG_LESS_THAN_MIN;
    return STISTATUS_ERROR;
  }

  trigger_thd_dac  = QtmuLevelDACCode(slot, pin, Trigger, Shadow(slot)->vtrig(pin));
  trigger_hyst_dac = QtmuHystDACCode(slot, pin, TriggerHyst, Shadow(slot)->trig_hyst(pin));
      
  switch(pin) {
  case QTMU_TRIGGER1:
    trigger_thd_offset  = TMUA_TUCH0TRTHD;
    trigger_hyst_offset = TMUA_TUCH0TRHYS; 
    break;
  case QTMU_TRIGGER2:
    trigger_thd_offset  = TMUA_TUCH1TRTHD;
    trigger_hyst_offset = TMUA_TUCH1TRHYS; 
    break;
  case QTMU_TRIGGER3:
    trigger_thd_offset  = TMUB_TUCH0TRTHD;
    trigger_hyst_offset = TMUB_TUCH0TRHYS; 
    break;
  case QTMU_TRIGGER4:
    trigger_thd_offset  = TMUB_TUCH1TRTHD;
    trigger_hyst_offset = TMUB_TUCH1TRHYS; 
    break;
  default:
    QtmuDebugMessage("Error while applying trigger levels - invalid trigger pin");    
    return STISTATUS_ERROR;
  }
      
  trigger_threshold_register.contents = 0;
  trigger_threshold_register.field.WP1 = 1;
  trigger_threshold_register.field.TR_THD = trigger_thd_dac;

  SynchRead(slot, pin);
  if (QtmuSetRegister(slot, trigger_thd_offset, trigger_threshold_register.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while applying trigger levels - writing threshold register");    
    return STISTATUS_ERROR;
  }

  trigger_hysteresis_register.contents = 0;
  trigger_hysteresis_register.field.WP1 = 1;
  trigger_hysteresis_register.field.TR_HYS = trigger_hyst_dac;

  SynchRead(slot, pin);
  if (QtmuSetRegister(slot, trigger_hyst_offset, trigger_hysteresis_register.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while applying trigger levels - writing hysteresis register");    
    return STISTATUS_ERROR;
  }

  // Synchronize again, to make sure the last DAC write is complete, before
  // going on to execute other code.
  SynchRead(slot, pin);

  return STISTATUS_OK;
}

static void SyncBusConnection (UINT slot, UINT pin, BOOL enable, SYNCBUS_LINE line)
{
    int pinNumber = Shadow(slot)->pinNumber(pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_QTMU;

    if (pinNumber > 0)
    {
        if (pinNumber < 256)
        {
            if (pinNumber % 2 == 0)
                snprintf (connection.pinName, PIN_NAME_LENGTH, "QTMU%d_A, Arm", pinNumber / 2);
            else
                snprintf (connection.pinName, PIN_NAME_LENGTH, "QTMU%d_B, Arm", pinNumber / 2);
        }
        else
            snprintf (connection.pinName, PIN_NAME_LENGTH, "QTMU%d_TRIG, Arm", pinNumber - 256);
    }
    else
        connection.pinName[0] = '\0';

    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = enable;

    if (enable)
        SbaAddSyncBusConnection    (slot, line, connection);
    else
        SbaRemoveSyncBusConnection (slot, line, connection);
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuApplyArmMode(UINT slot, UINT pin)
//
//------------------------------------------------------------------------------
STISTATUS QtmuApplyArmMode(UINT slot, UINT pin)
{
  reg_tmu_tubdctl  tmu_bdctl;
  reg_tmu_tuchctrl tmu_chctrl;
  reg_tmu_tuchmeas tmu_chmeas;
  reg_qtmu_sync_trg_sel qtmu_sync_trg_sel;
  eQtmuThreshold ArmingThreshold = Voh;
 
  QtmuDebugMessage("In QtmuApplyArmMode");

  tmu_bdctl.contents  = 0;
  tmu_chctrl.contents = 0;
  tmu_chmeas.contents = 0;
  qtmu_sync_trg_sel.contents = 0;

  if (Shadow(slot)->InputType(pin) == SignalInput) 
  {
	  QtmuDebugMessage("Shadow(slot)->InputType(pin) == SignalInput");

    switch (Shadow(slot)->ArmParameters(pin)->ArmingMode) 
	{
	case ArmImmediate:
		QtmuDebugMessage("Case ArmImmediate");
      tmu_chctrl.field.WP7 = 1;
      tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_CPU;       
      break;

	case ArmStartPath:
       QtmuDebugMessage("Case ArmStartPath:");
      tmu_chctrl.field.WP7 = 1;
      tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_START;

	  switch (Shadow(slot)->MeasurementMode(pin)) 
	  {
		case RiseMode:
		case FallMode:
		case PulseWidthMode:
		case DelayMode:
			Shadow(slot)->ArmParameters(pin)->ArmingMode = ArmSelf;
		  QtmuDebugMessage("should be self arm");
        break;
	  default:
		  break;

	  }
	    tmu_chctrl.field.WP4 = 1;	  
        if (Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmStopParameters.ArmingEdge == RisingEdge)
		{
          tmu_chctrl.field.TRSL = 0;
		}

        else
		{
          tmu_chctrl.field.TRSL = 1;
		}
	  break;

	case ArmStopPath:
       QtmuDebugMessage("Case ArmStopPath:");
      tmu_chctrl.field.WP7 = 1;

	  switch (Shadow(slot)->MeasurementMode(pin)) 
	  {
		case RiseMode:
		case FallMode:
	    case PulseWidthMode:
		case DelayMode:
			Shadow(slot)->ArmParameters(pin)->ArmingMode = ArmSelf;
		  QtmuDebugMessage("should be self arm");
        break;
	  }

	  // If the measurement mode is a delay measurement and we end up here, we know
      // we are not self-arming and that the arming signal should be on the
      // "stop" path.Since we are not self-arming, we know that the "stop condition"
      // for the delay measurement is on the "start" path. Turns out the signal
      // path for a delay measurement puts flips the start/stop paths so that the
      // TDC chips get the start/stop signals where it expects.
      // In this case, this means that the "start signal" (that is coming through 
      // the "stop path") is routed to the "internal stop path" (the one that the
      // TDC expects to have the "stop signal") and the "stop signal" is routed
      // to the "internal start path".
      // I know this is clear as mud, but look at the schematic for the
      // FX TMU and QtmuConnectSignalInput and this will be somewhat more clear...
      // The bottom line is that for delay measurements in this arming arrangement
      // we need to connect our trigger source to the "start path."
      if (Shadow(slot)->MeasurementMode(pin) != DelayMode) 
        tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_STOP;
      else
        tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_START;

	  tmu_chctrl.field.WP4 = 1;	  
      if (Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmStopParameters.ArmingEdge == RisingEdge)
	  {
         tmu_chctrl.field.TRSL = 0;
	  }

      else
	  {
         tmu_chctrl.field.TRSL = 1;
	  }

      break;

    case ArmSelf:
		QtmuDebugMessage("Case ArmSelf"); 
      tmu_chctrl.field.WP7 = 1;
      tmu_chctrl.field.WP4 = 1;
	  ArmingThreshold = Voh;

	  if(Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSelfParameters.ArmingEdge == RisingEdge)
		  tmu_chctrl.field.TRSL = 0;
	  else
		  tmu_chctrl.field.TRSL = 1;

      switch (Shadow(slot)->MeasurementMode(pin)) {
		case RiseMode:
          tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_START;
        break;
 
		case FallMode:
          tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_STOP;
        break;

		case PulseWidthMode:
          tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_STOP;
        break;

		case DelayMode:
            QtmuDebugMessage("Case DelayMode ");
			if(Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSelfParameters.ArmingPath == SelfArmStart) 
			{
				if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel % 2) //DutA
				{
					QtmuDebugMessage("Case DelayMode arm START");//DutA
					tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_START;
				}
				else //dutB
				{
					QtmuDebugMessage("Case DelayMode arm STOP DutB");//dutB
					tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_STOP;
				}

				//if the arm pin is the same as refernece arm on start 
			}
			else
			{
				if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel % 2) //DutA
				{
					QtmuDebugMessage("Case DelayMode arm STOP");//DutA
					tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_STOP;
					//otherwise arm on stop
				}
				else
				{
					QtmuDebugMessage("Case DelayMode arm START DutB");//dutB
					tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_START;
				}
			}
        break;

	  case FrequencyMode:
	  case PeriodMode:
	  case DutyCycleMode:
	  case TEDMode:
		  tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_STOP; 
        break;          
          
      default:
        qtmu_error_code = QTMU_ERROR_MEASUREMENT_MODE_NOT_SELECTED;
        QtmuDebugMessage("Error while applying arming mode - invalid measurement mode");
        return STISTATUS_ERROR;        
      }
      break;
    
	case ArmTriggerPath:
		QtmuDebugMessage("Case ArmTriggerPath");
      tmu_chctrl.field.WP7 = 1;
      tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_DUT;

      tmu_chctrl.field.WP4 = 1;
      if (Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmTriggerParameters.ArmingEdge == RisingEdge)
          tmu_chctrl.field.TRSL = 0;
      else
          tmu_chctrl.field.TRSL = 1;

      break;

	case ArmSyncBus:
		QtmuDebugMessage("Case ArmSyncBus");
      switch (pin) {
      case QTMU_SIGNAL1_A:
      case QTMU_SIGNAL1_B:
        qtmu_sync_trg_sel.field.W0 = 1;
        qtmu_sync_trg_sel.field.Sync_Trg_Sel_0 = Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSyncBusParameters.SyncBusLine - 1;
        break;
      case QTMU_SIGNAL2_A:
      case QTMU_SIGNAL2_B:
        qtmu_sync_trg_sel.field.W1 = 1;
        qtmu_sync_trg_sel.field.Sync_Trg_Sel_1 = Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSyncBusParameters.SyncBusLine - 1;
        break;
      case QTMU_SIGNAL3_A:
      case QTMU_SIGNAL3_B:
        qtmu_sync_trg_sel.field.W2 = 1;
        qtmu_sync_trg_sel.field.Sync_Trg_Sel_2 = Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSyncBusParameters.SyncBusLine - 1;
        break;
      case QTMU_SIGNAL4_A:
      case QTMU_SIGNAL4_B:
        qtmu_sync_trg_sel.field.W3 = 1;
        qtmu_sync_trg_sel.field.Sync_Trg_Sel_3 = Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSyncBusParameters.SyncBusLine - 1;
        break;
      default:
        return STISTATUS_ERROR;
      }
      if (QtmuSetRegister(slot, QTMU_SYNC_TRG_SEL, qtmu_sync_trg_sel.contents) != STISTATUS_OK) 
	  {
        QtmuDebugMessage("Error while applying arm mode - writing qtmu sync_trg_sel register");
        return STISTATUS_ERROR;
      } 
      SyncBusConnection (slot, pin, TRUE, (SYNCBUS_LINE) (Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSyncBusParameters.SyncBusLine - 1)); 
      tmu_chctrl.field.WP7 = 1;
      tmu_chctrl.field.TGS = TMU_CHCTRL_TGS_TMU;

      tmu_chctrl.field.WP4 = 1;
      if (Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSyncBusParameters.ArmingEdge == RisingEdge)
        tmu_chctrl.field.TRSL = 0;
      else
        tmu_chctrl.field.TRSL = 1;

      break; 

    case ArmNotSelected:
      break; 
 /*  
      qtmu_error_code = QTMU_ERROR_ARM_MODE_NOT_SELECTED;
      return STISTATUS_ERROR;
      break;
  
      //This path is used in the checker for bus testing,  
      //The default setup works for hoais test we dont want to error out -kg
*/    
    }
	QtmuDebugMessage("Case Default");
    tmu_chmeas.field.WP7 = 1;

    if (QtmuSetRegister(slot, tmu_tuchctrl_offset[pin-1], tmu_chctrl.contents) != STISTATUS_OK) 
	{
      QtmuDebugMessage("Error while applying arm mode - CHCTRL set register");
      return STISTATUS_ERROR;
    } 
    
    if (QtmuSetRegister(slot, tmu_tuchmeas_offset[pin-1], tmu_chmeas.contents) != STISTATUS_OK) 
	{
      QtmuDebugMessage("Error while applying arm mode - CHMEAS set register");
      return STISTATUS_ERROR;
    } 
    
    return STISTATUS_OK;
  }
  else 
  {
    QtmuDebugMessage("Error while applying arm mode - invalid signal type");
    return STISTATUS_ERROR;
  }
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuApplyMeasurementMode(UINT slot, UINT pin)
//
//------------------------------------------------------------------------------
STISTATUS QtmuApplyMeasurementMode(UINT slot, UINT pin)
{
  const unsigned int tmu_tdcad0_offset [QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] = 
    { { { TMUA_TUTDC0AD0, TMUA_TUTDC1AD0 }, 
        { TMUA_TUTDC2AD0, TMUA_TUTDC3AD0 } }, 
      { { TMUB_TUTDC0AD0, TMUB_TUTDC1AD0 },
        { TMUB_TUTDC2AD0, TMUB_TUTDC3AD0 } } };
  
  const unsigned int tmu_tdcad1_offset [QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD1, TMUA_TUTDC1AD1 }, 
        { TMUA_TUTDC2AD1, TMUA_TUTDC3AD1 } }, 
      { { TMUB_TUTDC0AD1, TMUB_TUTDC1AD1 },
        { TMUB_TUTDC2AD1, TMUB_TUTDC3AD1 } } };

  const unsigned int tmu_tdcad2_offset [QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD2, TMUA_TUTDC1AD2 },
        { TMUA_TUTDC2AD2, TMUA_TUTDC3AD2 } },
      { { TMUB_TUTDC0AD2, TMUB_TUTDC1AD2 }, 
        { TMUB_TUTDC2AD2, TMUB_TUTDC3AD2 } } };

  const unsigned int tmu_tdcad3_offset [QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD3, TMUA_TUTDC1AD3 }, 
        { TMUA_TUTDC2AD3, TMUA_TUTDC3AD3 } }, 
      { { TMUB_TUTDC0AD3, TMUB_TUTDC1AD3 }, 
        { TMUB_TUTDC2AD3, TMUB_TUTDC3AD3 } } };

  const unsigned int tmu_tdcad4_offset [QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][ TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD4, TMUA_TUTDC1AD4 }, 
        { TMUA_TUTDC2AD4, TMUA_TUTDC3AD4 } }, 
      { { TMUB_TUTDC0AD4, TMUB_TUTDC1AD4 }, 
        { TMUB_TUTDC2AD4, TMUB_TUTDC3AD4 } } };

  const unsigned int tmu_tdcad5_offset [QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD5, TMUA_TUTDC1AD5 }, 
        { TMUA_TUTDC2AD5, TMUA_TUTDC3AD5 } }, 
      { { TMUB_TUTDC0AD5, TMUB_TUTDC1AD5 },
        { TMUB_TUTDC2AD5, TMUB_TUTDC3AD5 } } };

  const unsigned int tmu_tdcad6_offset [QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD6, TMUA_TUTDC1AD6 }, 
        { TMUA_TUTDC2AD6, TMUA_TUTDC3AD6 } }, 
      { { TMUB_TUTDC0AD6, TMUB_TUTDC1AD6 }, 
        { TMUB_TUTDC2AD6, TMUB_TUTDC3AD6 } } };

  const unsigned int tmu_tdcad7_offset [QTMU_RIDER_CARDS_PER_BOARD][ TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD7, TMUA_TUTDC1AD7 },
        { TMUA_TUTDC2AD7, TMUA_TUTDC3AD7 } }, 
      { { TMUB_TUTDC0AD7, TMUB_TUTDC1AD7 }, 
        { TMUB_TUTDC2AD7, TMUB_TUTDC3AD7 } } };

  const unsigned int tmu_tdcad11_offset[QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD11, TMUA_TUTDC1AD11 }, 
        { TMUA_TUTDC2AD11, TMUA_TUTDC3AD11 } }, 
      { { TMUB_TUTDC0AD11, TMUB_TUTDC1AD11 },
        { TMUB_TUTDC2AD11, TMUB_TUTDC3AD11 } } };
 
  const unsigned int tmu_tdcad12_offset[QTMU_RIDER_CARDS_PER_BOARD][TMU_CHANNELS_PER_RIDER_CARD][TMU_TDC_CHIPS_PER_CHANNEL] =
    { { { TMUA_TUTDC0AD12, TMUA_TUTDC1AD12 }, 
        { TMUA_TUTDC2AD12, TMUA_TUTDC3AD12 } }, 
      { { TMUB_TUTDC0AD12, TMUB_TUTDC1AD12 }, 
        { TMUB_TUTDC2AD12, TMUB_TUTDC3AD12 } } };

    
  bool single_shot_measurement   = false;
  bool MuxMode                   = false;
  bool SynchronousMode           = false;
  unsigned int ReferenceChannel  = 0;
  unsigned int Samples           = 0;
  unsigned int EventsPerSample  = 0;
  unsigned int tmu_card          = 0;
  unsigned int tmu_channel       = 0;
  unsigned int first_tmu_channel = 0;
  unsigned int last_tmu_channel  = 0;
  unsigned int tdc_chip          = 0;

  reg_tmu_tuchmeas  tmu_chmeas;
  reg_tmu_tuchctrl  tmu_chctrl;
  reg_tmu_tuchtiskp tmu_chtiskp;
  reg_tmu_tuchevskp tmu_chevskp;
  reg_tmu_tuchssavg tmu_chssavg;
  reg_tmu_tuchtdevt tmu_chtdevt;
  reg_tmu_tutdcad0  tmu_tdcad0;
  reg_tmu_tutdcad1  tmu_tdcad1;
  reg_tmu_tutdcad2  tmu_tdcad2;
  reg_tmu_tutdcad3  tmu_tdcad3;
  reg_tmu_tutdcad4  tmu_tdcad4;
  reg_tmu_tutdcad5  tmu_tdcad5;
  reg_tmu_tutdcad6  tmu_tdcad6;
  reg_tmu_tutdcad7  tmu_tdcad7;
  reg_tmu_tutdcad11 tmu_tdcad11;
  reg_tmu_tutdcad12 tmu_tdcad12;

  unsigned int tmu_chtiskp_offset = 0;
  unsigned int tmu_chevskp_offset = 0;
  unsigned int tmu_chssavg_offset = 0;
  unsigned int tmu_chtdevt_offset = 0;
 
  QtmuDebugMessage("In QtmuApplyMeasurementMode");

  tmu_chmeas.contents  = 0;
  tmu_chctrl.contents  = 0;
  tmu_chtiskp.contents = 0;
  tmu_chtdevt.contents = 0;
  tmu_tdcad0.contents  = 0;
  tmu_tdcad1.contents  = 0;
  tmu_tdcad2.contents  = 0;
  tmu_tdcad3.contents  = 0;
  tmu_tdcad4.contents  = 0;
  tmu_tdcad5.contents  = 0;
  tmu_tdcad6.contents  = 0;
  tmu_tdcad7.contents  = 0;
  tmu_tdcad11.contents = 0;
  tmu_tdcad12.contents = 0;

  if (Shadow(slot)->InputType(pin) == SignalInput) {
    tmu_chmeas.field.WP9 = 1;
    tmu_chctrl.field.WP2 = 1;
    tmu_chctrl.field.WP3 = 1;
    switch(Shadow(slot)->MeasurementMode(pin)) {
    case RiseMode:
      single_shot_measurement = true;
      tmu_chmeas.field.type   = TMU_MEAS_type_Rise;
      Samples                 = Shadow(slot)->MeasurementParameters<QtmuRiseParameters>(pin)->Samples;
      QtmuFlipEdges(slot, pin, RisingEdge, RisingEdge); 
      break;

    case FallMode:
      single_shot_measurement = true;
      tmu_chmeas.field.type   = TMU_MEAS_type_Fall;
      Samples                 = Shadow(slot)->MeasurementParameters<QtmuFallParameters>(pin)->Samples;
      QtmuFlipEdges(slot, pin, FallingEdge, FallingEdge); 
      break;

    case PulseWidthMode:
      single_shot_measurement = true;
      tmu_chmeas.field.type   = TMU_MEAS_type_Pulse_width;
      Samples                 = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->Samples;

      if (Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->StartEdge == RisingEdge)
        QtmuFlipEdges(slot, pin, RisingEdge, FallingEdge); 
      else
        QtmuFlipEdges(slot, pin, FallingEdge, RisingEdge);

      break;

    case FrequencyMode:
      single_shot_measurement = false;
      tmu_chmeas.field.type   = TMU_MEAS_type_Frequency;
      EventsPerSample         = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->EventsPerSample;
      MuxMode                 = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->MuxMode;
      Samples                 = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->Samples;
      if (Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->StartEdge == RisingEdge)
        QtmuFlipEdges(slot, pin, EdgeNotSelected, RisingEdge); 
      else
        QtmuFlipEdges(slot, pin, EdgeNotSelected, FallingEdge);
      break;

    case PeriodMode:
      single_shot_measurement = false;
      tmu_chmeas.field.type   = TMU_MEAS_type_Period;
      Samples                 = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->Samples;
      EventsPerSample         = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->EventsPerSample;
      MuxMode                 = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->MuxMode;
      if (Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->StartEdge == RisingEdge)
        QtmuFlipEdges(slot, pin, EdgeNotSelected, RisingEdge); 
      else
        QtmuFlipEdges(slot, pin, EdgeNotSelected, FallingEdge);
      break;

    case DutyCycleMode:
      single_shot_measurement = false;
      tmu_chmeas.field.type   = TMU_MEAS_type_Duty_Cycle;
      EventsPerSample         = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->EventsPerSample;
      MuxMode                 = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->MuxMode;
      Samples                 = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->Samples;
      if (Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->StartEdge == RisingEdge)
        QtmuFlipEdges(slot, pin, EdgeNotSelected, RisingEdge); 
      else
        QtmuFlipEdges(slot, pin, EdgeNotSelected, FallingEdge);
      break;

    case DelayMode:
      single_shot_measurement = true;
      tmu_chmeas.field.type   = TMU_MEAS_type_Delay;
      ReferenceChannel        = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel;
      Samples                 = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->Samples;

      if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StartEdge == RisingEdge)
        QtmuFlipEdges(slot, ReferenceChannel, RisingEdge, EdgeNotSelected);
      else
        QtmuFlipEdges(slot, ReferenceChannel, FallingEdge, EdgeNotSelected);

      if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StopEdge == RisingEdge)
        QtmuFlipEdges(slot, pin, EdgeNotSelected, RisingEdge);
      else
        QtmuFlipEdges(slot, pin, EdgeNotSelected, FallingEdge);

      break;

    case TEDMode:

      single_shot_measurement = false;
      tmu_chmeas.field.type   = TMU_MEAS_type_SSSD;
      EventsPerSample         = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->Events;
      MuxMode                 = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->MuxMode;
      SynchronousMode         = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->SynchronousMode;
      QtmuFlipEdges(slot, pin,  Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->StartEdge,
                                Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->StartEdge); 
      Samples = 1;
   
      break;

    default:
      QtmuDebugMessage("Invalid measurement mode in QtmuApplyMeasurementMode");
      return STISTATUS_ERROR;
      break;
    }

    if (single_shot_measurement) {
      tmu_chctrl.field.WP10       = 1;
      tmu_chctrl.field.SS01       = 0;

      tmu_tdcad0.field.R0         = 1;
      tmu_tdcad0.field.RE0        = 1;
      tmu_tdcad0.field.RE1        = 1;
      tmu_tdcad0.field.RE2        = 1;
      tmu_tdcad0.field.HQS        = 1;

      tmu_tdcad1.field.Adj0       = 0;
      tmu_tdcad1.field.Adj1       = 2;
      tmu_tdcad1.field.Adj2       = 6;
      tmu_tdcad1.field.Adj3       = 0;
      tmu_tdcad1.field.Adj4       = 2;
      tmu_tdcad1.field.Adj5       = 6;
      tmu_tdcad1.field.Adj6       = 0;

      tmu_tdcad2.field.Adj7       = 2;
      tmu_tdcad2.field.Adj8       = 6;
      tmu_tdcad2.field.RM         = 1;
 
      tmu_tdcad3.contents         = 0;

      tmu_tdcad4.field.MST        = 1;
      tmu_tdcad4.field.EF         = 1;

      tmu_tdcad5.field.StartOff_1 = TMU_START_OFFSET;
      tmu_tdcad5.field.SPD        = 1;
      tmu_tdcad5.field.SDS        = 1;
      tmu_tdcad5.field.PAT        = 1;      

      tmu_tdcad6.field.POE        = 1;
      tmu_tdcad6.field.FIL        = 1;
      
      tmu_tdcad7.field.HSD        = TMU_HSDIV;
      tmu_tdcad7.field.RCD        = TMU_REF_CLK_DIV;
      tmu_tdcad7.field.RA         = 1;
      tmu_tdcad7.field.NP_        = 1;
      tmu_tdcad7.field.MT         = 0x28; // 40 decimal
      
      tmu_tdcad11.field.NLE       = 1;

      tmu_tdcad12.contents        = 0;

    }
    else {
      tmu_chctrl.field.WP10       = 1;
      tmu_chctrl.field.SS01       = 1;

      tmu_tdcad0.field.R0         = 1;
      tmu_tdcad0.field.HQS        = 1;
      tmu_tdcad0.field.TRE        = 0x003;
      tmu_tdcad0.field.TFE        = 0x100;


      tmu_tdcad1.contents         = 0;

      tmu_tdcad2.field.IM_        = 1;

      tmu_tdcad3.contents         = 0;

      tmu_tdcad4.field.MST        = 1;
      tmu_tdcad4.field.EF         = 1;
      if(!IsQtmp(slot))
      {
        tmu_tdcad4.field.STT        = TMU_START_TIMER_OLD;   
      }
      else
        tmu_tdcad4.field.STT        = TMU_START_TIMER;

      tmu_tdcad5.field.StartOff_1 = TMU_START_OFFSET;
      tmu_tdcad5.field.SPD        = 1;
      tmu_tdcad5.field.SDS        = 1;

      tmu_tdcad6.field.POE        = 1;
      tmu_tdcad6.field.ISE        = 1;
      tmu_tdcad6.field.FIL        = 1;
      
      tmu_tdcad7.field.HSD        = TMU_HSDIV;
      tmu_tdcad7.field.RCD        = TMU_REF_CLK_DIV;
      tmu_tdcad7.field.RA         = 1;
      tmu_tdcad7.field.NP_        = 1;
      tmu_tdcad7.field.MT         = 0x28; // 40 decimal
      
      tmu_tdcad11.field.NLE       = 1;

      tmu_tdcad12.field.SU        = 1;
    }

    tmu_chmeas.field.WP8              = 1;
    if (Samples > 1) {
      tmu_chmeas.field.auto_          = 1;
      tmu_chssavg.field.Num_measmnts  = Samples;
    }
    else {
      tmu_chmeas.field.auto_          = 0;
      tmu_chssavg.field.Num_measmnts  = 0;
    }


    // Deal with time delay
    if (Shadow(slot)->ArmParameters(pin)->TimeDelay != 0.0) {
      tmu_chmeas.field.WP5           = 1;
      tmu_chmeas.field.tim           = 1;
      tmu_chtiskp.contents           = 0;
      tmu_chtiskp.field.WP1          = 1;
      tmu_chtiskp.field.Time_to_skip = int((Shadow(slot)->ArmParameters(pin)->TimeDelay / TMU_TIME_DELAY_TICK_LENGTH));
      tmu_chctrl.field.WP1           = 1;
      tmu_chctrl.field.DSL           = 1;
	 // QtmuDebugMessage("reg write time delay = %7.9fns \n", Shadow(slot)->ArmParameters(pin)->TimeDelay);
  	  //QtmuDebugMessage("write this time delay = %d \n", int((Shadow(slot)->ArmParameters(pin)->TimeDelay /
      //        TMU_TIME_DELAY_TICK_LENGTH)));    
    }
    else {
      tmu_chmeas.field.WP5           = 1;
      tmu_chmeas.field.tim           = 0;
      tmu_chctrl.field.WP1           = 1;
      tmu_chctrl.field.DSL           = 0;
    }

    // Take care of event delay

	switch (Shadow(slot)->MeasurementMode(pin)) 
	{
	case RiseMode:
	case FallMode:
	case PulseWidthMode:
	case DelayMode:
		if(Shadow(slot)->ArmParameters(pin)->EventDelay !=0)
		{
			QtmuDebugMessage("Event delay not valid with Measurement mode. Only valid with Period, Frequency, DutyCycle and Digitize modes");
          		qtmu_error_code = QTMU_EVENT_DELAY_NOT_VALID;
			return STISTATUS_ERROR;
		}

        break;
	default:  //any TED measurement
	  //we let the Event Delay get setup
	 break; 
	}   
    
    if (Shadow(slot)->ArmParameters(pin)->EventDelay) {
      tmu_chmeas.field.WP6           = 1;
      tmu_chmeas.field.evt           = 1;
      tmu_chevskp.contents           = 0;
      tmu_chevskp.field.WP1          = 1;
      tmu_chevskp.field.Evnts_to_skip = Shadow(slot)->ArmParameters(pin)->EventDelay;
    }
    else {
      tmu_chmeas.field.WP6           = 1;
      tmu_chmeas.field.evt           = 0;
    }

    if (MuxMode) {
      tmu_chmeas.field.WP1  = 1;
      tmu_chmeas.field.FM   = 1;
    }
    else {
      tmu_chmeas.field.WP1  = 1;
      tmu_chmeas.field.FM   = 0;
      tmu_chctrl.field.WP2  = 1;
      tmu_chctrl.field.TROS = 1;      
      tmu_chctrl.field.WP3  = 1;
      tmu_chctrl.field.SSOS = 1;
    }

    switch (pin) {
    case QTMU_SIGNAL1_A:
    case QTMU_SIGNAL1_B:
      tmu_chevskp_offset      = TMUA_TUCH0EVSKP;
      tmu_chtiskp_offset      = TMUA_TUCH0TISKP;
      tmu_chssavg_offset      = TMUA_TUCH0SSAVG;
      tmu_chtdevt_offset      = TMUA_TUCH0TDEVT;
      tmu_card                = QTMU_TMUA;
      first_tmu_channel       = 0;
      break;
    case QTMU_SIGNAL2_A:
    case QTMU_SIGNAL2_B:
      tmu_chevskp_offset      = TMUA_TUCH1EVSKP;
      tmu_chtiskp_offset      = TMUA_TUCH1TISKP;
      tmu_chssavg_offset      = TMUA_TUCH1SSAVG;
      tmu_chtdevt_offset      = TMUA_TUCH1TDEVT;
      tmu_card                = QTMU_TMUA;
      first_tmu_channel       = 1;
     break;
    case QTMU_SIGNAL3_A:
    case QTMU_SIGNAL3_B:
      tmu_chevskp_offset      = TMUB_TUCH0EVSKP;
      tmu_chtiskp_offset      = TMUB_TUCH0TISKP;
      tmu_chssavg_offset      = TMUB_TUCH0SSAVG;
      tmu_chtdevt_offset      = TMUB_TUCH0TDEVT;
      tmu_card                = QTMU_TMUB;
      first_tmu_channel       = 0;
      break;
    case QTMU_SIGNAL4_A:
    case QTMU_SIGNAL4_B:
      tmu_chevskp_offset      = TMUB_TUCH1EVSKP;
      tmu_chtiskp_offset      = TMUB_TUCH1TISKP;
      tmu_chssavg_offset      = TMUB_TUCH1SSAVG;
      tmu_chtdevt_offset      = TMUB_TUCH1TDEVT;
      tmu_card                = QTMU_TMUB;
      first_tmu_channel       = 1;
      break;
    default:
      return STISTATUS_ERROR;
    }

    if (MuxMode)
      last_tmu_channel = 1;
    else
      last_tmu_channel = first_tmu_channel;
    

    for (tmu_channel = first_tmu_channel; tmu_channel <= last_tmu_channel; tmu_channel++) {
      for (tdc_chip = 0; tdc_chip < TMU_TDC_CHIPS_PER_CHANNEL; tdc_chip++) {
        if (QtmuSetRegister(slot, tmu_tdcad0_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad0.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD0");
          return STISTATUS_ERROR;
        }

        if (QtmuSetRegister(slot, tmu_tdcad1_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad1.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD1");
          return STISTATUS_ERROR;
        }
        if (QtmuSetRegister(slot, tmu_tdcad2_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad2.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD2");
          return STISTATUS_ERROR;
        }
        if (QtmuSetRegister(slot, tmu_tdcad3_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad3.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD3");
          return STISTATUS_ERROR;
        }
        if (QtmuSetRegister(slot, tmu_tdcad4_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad4.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD4");
          return STISTATUS_ERROR;
        }
        if (QtmuSetRegister(slot, tmu_tdcad5_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad5.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD5");
          return STISTATUS_ERROR;
        }
        if (QtmuSetRegister(slot, tmu_tdcad6_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad6.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD6");
          return STISTATUS_ERROR;
        }
        if (QtmuSetRegister(slot, tmu_tdcad7_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad7.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD7");
          return STISTATUS_ERROR;
        }
        if (QtmuSetRegister(slot, tmu_tdcad11_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad11.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD11");
          return STISTATUS_ERROR;
        }
        if (QtmuSetRegister(slot, tmu_tdcad12_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad12.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD12");
          return STISTATUS_ERROR;
        }
      }
    }

    if (Shadow(slot)->ArmParameters(pin)->TimeDelay != 0.0) {
      if (QtmuSetRegister(slot, tmu_chtiskp_offset, tmu_chtiskp.contents) != STISTATUS_OK) {
        QtmuDebugMessage("Error while writing to TMU_CHTISKP");
        return STISTATUS_ERROR;
      }
    }

    if (Shadow(slot)->ArmParameters(pin)->EventDelay) {
      if (QtmuSetRegister(slot, tmu_chevskp_offset, tmu_chevskp.contents) != STISTATUS_OK) {
        QtmuDebugMessage("Error while writing to TMU_CHEVSKP");
        return STISTATUS_ERROR;
      }
    }

//    if (Samples > 1) {
      if (QtmuSetRegister(slot, tmu_chssavg_offset, tmu_chssavg.contents) != STISTATUS_OK) {
        QtmuDebugMessage("Error while writing to TMU_CHSSAVG");
        return STISTATUS_ERROR;
      }
//    }

    
    if (EventsPerSample) {
      tmu_chtdevt.field.WP1       = 1;      
      switch (Shadow(slot)->MeasurementMode(pin)) {
      case PeriodMode:
      case FrequencyMode:
        tmu_chtdevt.field.Num_evnts = EventsPerSample+1;
        break;

      case TEDMode:
        tmu_chtdevt.field.Num_evnts = EventsPerSample;  
        break;

      case DutyCycleMode:
        tmu_chtdevt.field.Num_evnts = 2*EventsPerSample+1;        
        break;

      default:
        qtmu_error_code = QTMU_ERROR_INTERNAL_DRIVER_ERROR;
        QtmuDebugMessage("Error while applying measurement mode - invalid measurement mode");
        return STISTATUS_ERROR;        

      }
      if (QtmuSetRegister(slot, tmu_chtdevt_offset, tmu_chtdevt.contents) != STISTATUS_OK) {
        QtmuDebugMessage("Error while writing to TMU_CHTDEVT");
        return STISTATUS_ERROR;
      }
    }



    tmu_tdcad4.contents  = 0;
    tmu_tdcad4.field.MST = 1;
    tmu_tdcad4.field.EF  = 1;
    tmu_tdcad4.field.MR  = 1;

    if (!single_shot_measurement) {
      tmu_tdcad4.field.STT = TMU_START_TIMER;
    }

    for (tmu_channel = first_tmu_channel; tmu_channel <= last_tmu_channel; tmu_channel++) {
      for (tdc_chip = 0; tdc_chip < TMU_TDC_CHIPS_PER_CHANNEL; tdc_chip++) {
        if (QtmuSetRegister(slot, tmu_tdcad4_offset[tmu_card][tmu_channel][tdc_chip], tmu_tdcad4.contents) != STISTATUS_OK) {
          QtmuDebugMessage("Error while writing to TMU_TDCAD4 - flushing fifo");
          return STISTATUS_ERROR;
        }
      }
    }

    if (QtmuSetRegister(slot, tmu_tuchctrl_offset[pin-1], tmu_chctrl.contents) != STISTATUS_OK) {
      QtmuDebugMessage("Error while writing to TMU_CHCTRL");
      return STISTATUS_ERROR;
    }

    if (QtmuSetRegister(slot, tmu_tuchmeas_offset[pin-1], tmu_chmeas.contents) != STISTATUS_OK) {
      QtmuDebugMessage("Error while writing to TMU_CHMEAS");
      return STISTATUS_ERROR;
    }

  }
  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// unsigned int QtmuHystDACCode(UINT slot, UINT pin, eQtmuLevelDAC DAC, double Level)
//
//------------------------------------------------------------------------------
unsigned int QtmuHystDACCode(UINT slot, UINT pin, eQtmuLevelDAC DAC, double Level)
{
  double ScaledLevel = 0.0;
  unsigned int dac_code = 0;
  double CalibratedLevel = 0.0;
  eQtmuPath path;
  eQtmuFilter filter;

  path = Shadow(slot)->ConnectedPath(pin);
  filter = Shadow(slot)->SelectedFilter(pin);
  
  if (Level < QTMU_MIN_USER_HYSTERESIS)
    Level = QTMU_MIN_USER_HYSTERESIS;

  CalibratedLevel = QtmuCalibrateLevel(slot, pin, path, filter, DAC,  Level);
  
  switch (Shadow(slot)->ConnectedPath(pin)) {
  case DirectPath:
  case IndirectPath:
    if(QTMU_MAX_DIRECT_PATH_HYST < Level)
    {
        QtmuDebugMessage("Max Hyst for direct path is 100mV");
        return STISTATUS_ERROR;
    }
    else 
    ScaledLevel = CalibratedLevel;
    break;
  case BufferedPath_25V:
    if(QTMU_MAX_25V_HYST < Level)
    {
        QtmuDebugMessage("Max Hyst for 25V path is 500mV");
        return STISTATUS_ERROR;
    }
    else      
        ScaledLevel = CalibratedLevel * QTMU_BUFFERED_PATH_25V_ATTENUATION;
    break;
  case BufferedPath_100V:
    if(QTMU_MAX_100V_HYST < Level)
    {
        QtmuDebugMessage("Max Hyst for 100V path is 2V");
        return STISTATUS_ERROR;
    }
    else   
        ScaledLevel = CalibratedLevel * QTMU_BUFFERED_PATH_100V_ATTENUATION;
    break;
  default:
    QtmuDebugMessage("Error while scaling hysteresis level - invalid path");
    ScaledLevel = 0.0;
    break;
  }

  if (ScaledLevel < QTMU_MIN_HYSTERESIS)
    dac_code = 0;
  else
    dac_code = int((((QTMU_PAD_FACTOR*ScaledLevel)/80E-3 + 0.25)*QTMU_HYST_DAC_CODES)/QTMU_VREF);

  return dac_code;
}
//------------------------------------------------------------------------------
//
// unsigned int QtmuLevelDACCode(double Level, eQtmuPath Path)
//
//------------------------------------------------------------------------------
unsigned int QtmuLevelDACCode(UINT slot, UINT pin, eQtmuLevelDAC DAC, double Level)
{
  double ScaledLevel = 0.0;
  unsigned int dac_code = 0;
  double CalibratedLevel = 0.0;
  eQtmuPath path;
  eQtmuFilter filter;

  path = Shadow(slot)->ConnectedPath(pin);
  filter = Shadow(slot)->SelectedFilter(pin);

  CalibratedLevel = QtmuCalibrateLevel(slot, pin, path, filter, DAC,  Level);

  switch (path) {
  case DirectPath:
  case IndirectPath:
    ScaledLevel = CalibratedLevel;
    break;
  case BufferedPath_25V:
    ScaledLevel = (CalibratedLevel + QTMU_BUFFERED_PATH_25V_OFFSET)*QTMU_BUFFERED_PATH_25V_ATTENUATION;
    break;
  case BufferedPath_100V:
    ScaledLevel = (CalibratedLevel + QTMU_BUFFERED_PATH_100V_OFFSET)*QTMU_BUFFERED_PATH_100V_ATTENUATION;
    break;
  default:
    QtmuDebugMessage("Error while scaling level - invalid path");
    ScaledLevel = 0.0;
    break;
  }

  dac_code = int((QTMU_LEVEL_DAC_CODES*(ScaledLevel*QTMU_PAD_FACTOR+QTMU_VREF))/(2*QTMU_VREF)+0.5);

  return dac_code;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuEnableTrigger(UINT slot, UINT pin, bool enable)
//
//------------------------------------------------------------------------------
STISTATUS QtmuEnableTrigger(UINT slot, UINT pin, bool enable)
{
  reg_tmu_tubdctl tmu_bdctl;

  tmu_bdctl.contents = 0;

  switch (pin) {
  case QTMU_SIGNAL1_A:
  case QTMU_SIGNAL1_B:
  case QTMU_SIGNAL3_A:
  case QTMU_SIGNAL3_B:
    tmu_bdctl.field.WP5 = 1;
    tmu_bdctl.field.DT0 = (enable ? 0 : 1);
    break;
  case QTMU_SIGNAL2_A:
  case QTMU_SIGNAL2_B:
  case QTMU_SIGNAL4_A:
  case QTMU_SIGNAL4_B:
    tmu_bdctl.field.WP4 = 1;
    tmu_bdctl.field.DT1 = (enable ? 0 : 1);
    break;
  default:
    return STISTATUS_ERROR;
   }

  if (QtmuSetRegister(slot, tmu_tubdctl_offset[pin-1], tmu_bdctl.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error enabling/disabling trigger for signal %d", pin);
    return STISTATUS_ERROR;
  }
   
  return STISTATUS_OK;
}   
//------------------------------------------------------------------------------
//
// STISTATUS QtmuConnectSignalInput(UINT slot, UINT pin) 
//
//------------------------------------------------------------------------------
STISTATUS QtmuConnectSignalInput(UINT slot, UINT pin)
{ 
  reg_tmu_tuchctrl tmu_chctrl;

  QtmuDebugMessage("In QtmuConnectSignalInput");

  tmu_chctrl.contents = 0;
 
  tmu_chctrl.field.WP8 = 1;
  tmu_chctrl.field.WP9 = 1;

  switch (pin) {
  case QTMU_SIGNAL1_A:   
  case QTMU_SIGNAL2_A:   
  case QTMU_SIGNAL3_A:   
  case QTMU_SIGNAL4_A:   
    if (Shadow(slot)->MeasurementMode(pin) != DelayMode) {
      tmu_chctrl.field.STS = TMU_CHCTRL_STS_DUT_A;
      tmu_chctrl.field.SPS = TMU_CHCTRL_SPS_DUT_A;
    }
    else {
      tmu_chctrl.field.SPS = TMU_CHCTRL_SPS_DUT_A;
      if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel % 2)
        tmu_chctrl.field.STS = TMU_CHCTRL_STS_DUT_A;
      else
        tmu_chctrl.field.STS = TMU_CHCTRL_STS_DUT_B;
    } 
    break;
  case QTMU_SIGNAL1_B:   
  case QTMU_SIGNAL2_B:   
  case QTMU_SIGNAL3_B:   
  case QTMU_SIGNAL4_B:   
    if (Shadow(slot)->MeasurementMode(pin) != DelayMode) {
      tmu_chctrl.field.STS = TMU_CHCTRL_STS_DUT_B;
      tmu_chctrl.field.SPS = TMU_CHCTRL_SPS_DUT_B;
    }
    else {
      tmu_chctrl.field.SPS = TMU_CHCTRL_SPS_DUT_B;
      if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel % 2)
        tmu_chctrl.field.STS = TMU_CHCTRL_STS_DUT_A;
      else
        tmu_chctrl.field.STS = TMU_CHCTRL_STS_DUT_B;
    } 
    break;
  default:
    return STISTATUS_ERROR;
  }
 
  if (QtmuSetRegister(slot, tmu_tuchctrl_offset[pin-1], tmu_chctrl.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error selecting signal input");
    return STISTATUS_ERROR;
  }

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuMeasurementStatus(UINT slot, UINT pin, bool *done)
//
//------------------------------------------------------------------------------
STISTATUS QtmuMeasurementStatus(UINT slot, UINT pin, bool *done, int *errorCode)
{
  reg_tmu_tuchstat tmu_chstat;
  unsigned int tmu_chstat_offset = 0;
  switch (pin) {
  case QTMU_SIGNAL1_A:
  case QTMU_SIGNAL1_B:
    tmu_chstat_offset = TMUA_TUCH0STAT;
    break;
  case QTMU_SIGNAL2_A:
  case QTMU_SIGNAL2_B:
    tmu_chstat_offset = TMUA_TUCH1STAT;
    break;
  case QTMU_SIGNAL3_A:
  case QTMU_SIGNAL3_B:
    tmu_chstat_offset = TMUB_TUCH0STAT;
    break;
  case QTMU_SIGNAL4_A:
  case QTMU_SIGNAL4_B:
    tmu_chstat_offset = TMUB_TUCH1STAT;
    break;    
  default:
    return STISTATUS_ERROR;
  }

  if (QtmuReadRegister(slot, tmu_chstat_offset, &tmu_chstat.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while reading channel status");
    return STISTATUS_ERROR;
  }

  if (tmu_chstat.field.BSY)
  {
    *done = false;
    if(DelayMode == Shadow(slot)->MeasurementMode(pin))
    {
        if(0 == tmu_chstat.field.Sp && NULL != errorCode ) *errorCode = 3;    
        if(0 == tmu_chstat.field.St && NULL != errorCode ) *errorCode = 2;    
        if(0 == tmu_chstat.field.Tr && NULL != errorCode ) *errorCode = 1;
    }
    else    
    {        
        if(0 == tmu_chstat.field.St && NULL != errorCode) *errorCode = 2;    
        if(0 == tmu_chstat.field.Tr && NULL != errorCode) *errorCode = 1;
  
    }    
  }
  else
  {
    *done = true;
    if( NULL != errorCode) *errorCode = 0;
  }

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuTriggerStatus(UINT slot, UINT pin, bool *trig_rec)
//
//------------------------------------------------------------------------------
STISTATUS QtmuTriggerStatus(UINT slot, UINT pin, bool *trig_rec)
{
  reg_tmu_tuchstat tmu_chstat;
  unsigned int tmu_chstat_offset = 0;

  switch (pin) {
  case QTMU_SIGNAL1_A:
  case QTMU_SIGNAL1_B:
    tmu_chstat_offset = TMUA_TUCH0STAT;
    break;
  case QTMU_SIGNAL2_A:
  case QTMU_SIGNAL2_B:
    tmu_chstat_offset = TMUA_TUCH1STAT;
    break;
  case QTMU_SIGNAL3_A:
  case QTMU_SIGNAL3_B:
    tmu_chstat_offset = TMUB_TUCH0STAT;
    break;
  case QTMU_SIGNAL4_A:
  case QTMU_SIGNAL4_B:
    tmu_chstat_offset = TMUB_TUCH1STAT;
    break;    
  default:
    return STISTATUS_ERROR;
  }

  if (QtmuReadRegister(slot, tmu_chstat_offset, &tmu_chstat.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while reading channel status");
    return STISTATUS_ERROR;
  }

  if (tmu_chstat.field.Tr)
    *trig_rec = true;
  else
    *trig_rec = false;

  return STISTATUS_OK;
}




//------------------------------------------------------------------------------
//
// STISTATUS QtmuFlipEdges(UINT slot, UINT pin, eQtmuEdge StartEdge, eQtmuEdge StopEdge)
//
//------------------------------------------------------------------------------
STISTATUS QtmuFlipEdges(UINT slot, UINT pin, eQtmuEdge StartEdge, eQtmuEdge StopEdge)
{
  reg_tmu_tuchctrl tmu_chctrl;

  QtmuDebugMessage("In QtmuFlipEdges");

  tmu_chctrl.contents = 0;


  if (StartEdge != EdgeNotSelected) {
    tmu_chctrl.field.WP6  = 1;
    if (StartEdge == RisingEdge)
      tmu_chctrl.field.STSL = 0;
    else 
      tmu_chctrl.field.STSL = 1;
  }

  if (StopEdge != EdgeNotSelected) {
    tmu_chctrl.field.WP5  = 1;
    if (StopEdge == RisingEdge)
      tmu_chctrl.field.SPSL = 0;
    else 
      tmu_chctrl.field.SPSL = 1;
  }

  if (QtmuSetRegister(slot, tmu_tuchctrl_offset[pin-1], tmu_chctrl.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while flipping edges");
    return STISTATUS_ERROR;
  }

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuSetTriggerECLDelay(UINT slot, UINT pin, UINT delay)
//
// Sets the ECL trigger delay on a particular channel. Delay is specified
// in nanoseconds.
//
//------------------------------------------------------------------------------
STISTATUS QtmuSetTriggerECLDelay(UINT slot, UINT pin, UINT delay) 
{
  reg_tmu_tuchtrdly trg_ecl_delay;
  unsigned int trg_ecl_delay_offset;
  

  // Find the register offset
  switch (pin) {
  case QTMU_TRIGGER1:
    trg_ecl_delay_offset = TMUA_TUCH0TRDLY;
    break;
  case QTMU_TRIGGER2:
    trg_ecl_delay_offset = TMUA_TUCH1TRDLY;
    break;
  case QTMU_TRIGGER3:
    trg_ecl_delay_offset = TMUB_TUCH0TRDLY;
    break;
  case QTMU_TRIGGER4:
    trg_ecl_delay_offset = TMUB_TUCH1TRDLY;
    break;
  default:
    return STISTATUS_ERROR;
  }

  // The resolution of the delay is in tens of picoseconds so
  // convert from nanoseconds into tens of picoseconds 
  trg_ecl_delay.field.WP1 = 1;
  trg_ecl_delay.field.ch_trig_dly = delay*100;

  if (QtmuSetRegister(slot, trg_ecl_delay_offset , trg_ecl_delay.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error connecting setting trigger ECL delay");
    return STISTATUS_ERROR;
  }

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuSetStartECLDelay(UINT slot, UINT pin, UINT delay)
//
// Sets the ECL start delay on a particular channel. Delay is specified
// in nanoseconds.
//
//------------------------------------------------------------------------------
STISTATUS QtmuSetStartECLDelay(UINT slot, UINT pin, UINT delay) 
{
  reg_tmu_tuchstdly start_ecl_delay;
  unsigned int start_ecl_delay_offset;
  
  // Find the register offset
  switch (pin) {
  case QTMU_SIGNAL1_A:
  case QTMU_SIGNAL1_B:      
    start_ecl_delay_offset = TMUA_TUCH0STDLY;
    break;
  case QTMU_SIGNAL2_A:
  case QTMU_SIGNAL2_B:      
    start_ecl_delay_offset = TMUA_TUCH1STDLY;
    break;
  case QTMU_SIGNAL3_A:
  case QTMU_SIGNAL3_B:      
    start_ecl_delay_offset = TMUB_TUCH0STDLY;
    break;
  case QTMU_SIGNAL4_A:
  case QTMU_SIGNAL4_B:     
    start_ecl_delay_offset = TMUB_TUCH1STDLY;
    break;
  default:
    return STISTATUS_ERROR;
  }

  // The resolution of the delay is in tens of picoseconds so
  // convert from nanoseconds into tens of picoseconds 
  start_ecl_delay.field.WP1 = 1;
  start_ecl_delay.field.ch_start_dly = delay*100;

  if (QtmuSetRegister(slot, start_ecl_delay_offset , start_ecl_delay.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error connecting setting start ECL delay");
    return STISTATUS_ERROR;
  }

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuSetStopECLDelay(UINT slot, UINT pin)
//
// Sets the ECL stop delay on a particular channel. Delay is specified
// in nanoseconds.
//
//------------------------------------------------------------------------------
STISTATUS QtmuSetStopECLDelay(UINT slot, UINT pin, UINT delay) 
{
  reg_tmu_tuchspdly stop_ecl_delay;
  unsigned int stop_ecl_delay_offset;
  
  // Find the register offset
  switch (pin) {
  case QTMU_SIGNAL1_A:      
  case QTMU_SIGNAL1_B:
    stop_ecl_delay_offset = TMUA_TUCH0SPDLY;
    break;
  case QTMU_SIGNAL2_A:    
  case QTMU_SIGNAL2_B:
    stop_ecl_delay_offset = TMUA_TUCH1SPDLY;
    break;
  case QTMU_SIGNAL3_A:    
  case QTMU_SIGNAL3_B:
    stop_ecl_delay_offset = TMUB_TUCH0SPDLY;
    break;
  case QTMU_SIGNAL4_A:    
  case QTMU_SIGNAL4_B:
    stop_ecl_delay_offset = TMUB_TUCH1SPDLY;
    break;
  default:
    return STISTATUS_ERROR;
  }

  // The resolution of the delay is in tens of picoseconds so
  // convert from nanoseconds into tens of picoseconds 
  stop_ecl_delay.field.WP1 = 1;
  stop_ecl_delay.field.ch_stop_dly = delay*100;

  if (QtmuSetRegister(slot, stop_ecl_delay_offset , stop_ecl_delay.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error connecting setting stop ECL delay");
    return STISTATUS_ERROR;
  }

  return STISTATUS_OK;
}


//------------------------------------------------------------------------------
//
// STISTATUS QtmuStartSelfTestWaveform(UINT slot)
//
//------------------------------------------------------------------------------
STISTATUS QtmuStartSelfTestWaveform(UINT slot)
{
  reg_qtmu_wav_mod   qtmu_wav_mod;
  reg_qtmu_self_sel  qtmu_self_sel;

  QtmuDebugMessage("In QtmuStartSelfTestWaveform");


  qtmu_self_sel.contents = 0;
  qtmu_self_sel.field.Self_test_sel = 1;
  if (QtmuSetRegister(slot, QTMU_SELF_SEL, qtmu_self_sel.contents) != STISTATUS_OK)
    return STISTATUS_ERROR;

  qtmu_wav_mod.contents = 0;
  qtmu_wav_mod.field.En1 = QTMU_WAV_MOD_FREE;
  if (QtmuSetRegister(slot, QTMU_WAV_MOD, qtmu_wav_mod.contents) != STISTATUS_OK)
    return STISTATUS_ERROR;
  

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuStopSelfTestWaveform(UINT slot)
//
//------------------------------------------------------------------------------
STISTATUS QtmuStopSelfTestWaveform(UINT slot)
{
  reg_qtmu_wav_mod   qtmu_wav_mod;
  reg_qtmu_misc_rlys qtmu_misc_rlys;

  qtmu_wav_mod.contents = 0;
  if (QtmuSetRegister(slot, QTMU_WAV_MOD, qtmu_wav_mod.contents) != STISTATUS_OK)
    return STISTATUS_ERROR;

  qtmu_misc_rlys.contents  = 0;
  qtmu_misc_rlys.field.W3  = 1;
  qtmu_misc_rlys.field.ST  = QTMU_ST_OPEN;
  qtmu_misc_rlys.field.W2  = 1;
  qtmu_misc_rlys.field.ST2 = 0;
  if (QtmuSetRegister(slot, QTMU_MISC_RLYS, qtmu_misc_rlys.contents) != STISTATUS_OK)
    return STISTATUS_ERROR;

#ifdef	CPU_WAIT
  WaituSec(QTMU_RELAY_DELAY);
#else
  WaitWithSlotWrite(QTMU_RELAY_DELAY * 10, slot);
#endif

  return STISTATUS_OK;
}

//------------------------------------------------------------------------------
//
// STISTATUS QtmuSetSelfTestWaveform(UINT slot, QtmuSelfTestWaveformParameters *waveform_parameters)
//
//------------------------------------------------------------------------------
STISTATUS QtmuSetSelfTestWaveform(UINT slot, QtmuSelfTestWaveformParameters *waveform_parameters)
{
  reg_qtmu_misc_rlys qtmu_misc_rlys;
  reg_qtmu_wav_per qtmu_wav_per;
  reg_qtmu_wav_pwd qtmu_wav_pwd;

  qtmu_misc_rlys.contents  = 0;

  switch (waveform_parameters->DC_Mode) {
  case SelfTestHighCurrent:
    qtmu_misc_rlys.field.W2  = 1;
    qtmu_misc_rlys.field.ST2 = 1;
    qtmu_misc_rlys.field.W3  = 1;
    qtmu_misc_rlys.field.ST  = QTMU_ST_OPEN;
    break;
  case SelfTestHighVoltage:
    qtmu_misc_rlys.field.W2  = 1;
    qtmu_misc_rlys.field.ST2 = 0;
    qtmu_misc_rlys.field.W3  = 1;
    qtmu_misc_rlys.field.ST  = QTMU_ST_TEST_HV;
    break;
  case SelfTestLowVoltage:
    qtmu_misc_rlys.field.W2  = 1;
    qtmu_misc_rlys.field.ST2 = 0;
    qtmu_misc_rlys.field.W3  = 1;
    qtmu_misc_rlys.field.ST  = QTMU_ST_TEST_CON;
    break;
  }

  if (QtmuSetRegister(slot, QTMU_MISC_RLYS, qtmu_misc_rlys.contents) != STISTATUS_OK)
    return STISTATUS_ERROR;

#ifdef	CPU_WAIT
  WaituSec(QTMU_RELAY_DELAY);
#else
  WaitWithSlotWrite(QTMU_RELAY_DELAY * 10, slot);
#endif

  if (waveform_parameters->Period >= 0.0) {
    qtmu_wav_per.contents = 0;
    qtmu_wav_per.field.Period = int(waveform_parameters->Period/QTMU_SELF_TEST_PERIOD - 1);
    if (QtmuSetRegister(slot, QTMU_WAV_PER, qtmu_wav_per.contents) != STISTATUS_OK) {
      return STISTATUS_ERROR;
    }
  }

  if (waveform_parameters->PulseWidth >= 0.0) {
    qtmu_wav_pwd.contents = 0;
    qtmu_wav_pwd.field.PulseWidth = int(waveform_parameters->PulseWidth/QTMU_SELF_TEST_PERIOD - 1);
    if (QtmuSetRegister(slot, QTMU_WAV_PWD, qtmu_wav_pwd.contents) != STISTATUS_OK) {
      return STISTATUS_ERROR;
    }
  }

  return STISTATUS_OK;
    
}

//------------------------------------------------------------------------------
//
// void QtmuLoadNominalCalFactors(UINT slot)
//
//------------------------------------------------------------------------------
void QtmuLoadNominalCalFactors(UINT slot)
{
  int i;

  for (i = 1; i < QTMU_TOTAL_INPUTS_PER_BOARD; i++)
    QtmuLoadNominalCalFactors(slot, i);
}

//------------------------------------------------------------------------------
//
//void QtmuLoadNominalCalFactors(UINT slot, UINT chan) 
//
//------------------------------------------------------------------------------
void QtmuLoadNominalCalFactors(UINT slot, UINT pin) 
{
  // eQtmuPath path;
  // eQtmuLevelDAC DAC;
  // eQtmuFilter filter; 

    int chan = qtmuConvertPinToChan(pin);
    for (int i_DAC = InputA_Start; i_DAC < InvalidDAC; i_DAC++) 
    {
     for (int i_path = DirectPath; i_path < InvalidPath; i_path++) 
     {
        for (int i_filter = Filter100KHz; i_filter < InvalidFilter; i_filter++) 
        {
          eQtmuPath       path = eQtmuPath    (i_path);
          eQtmuLevelDAC   DAC  = eQtmuLevelDAC(i_DAC);
          eQtmuFilter   filter = eQtmuFilter  (i_filter);
          CalFactors(slot)->SetLevelGain  (chan, path, filter, DAC, QTMU_NOMINAL_LEVEL_GAIN);
          CalFactors(slot)->SetLevelOffset(chan, path, filter, DAC, QTMU_NOMINAL_LEVEL_OFFSET);
       }
      }
    }
   QtmuSetTrimpot25VCal(slot, pin, QTMU_BUFFERED_PATH_25V_NOM_TRIM ); 
#ifdef	CPU_WAIT
   WaituSec(10000);
#else
   WaitWithSlotWrite(10000, slot);
#endif
   QtmuSetTrimpot100VCal(slot, pin, QTMU_BUFFERED_PATH_100V_NOM_TRIM ); 
#ifdef	CPU_WAIT
   WaituSec(10000);
#else
   WaitWithSlotWrite(10000, slot);
#endif

}

//------------------------------------------------------------------------------
//
// double QtmuEdgeTime(unsigned int hit, unsigned int Startnumber, unsigned int Start01)
//
//------------------------------------------------------------------------------
double QtmuEdgeTime(unsigned int Hit, unsigned int StartNumber, unsigned int Start01)
{
  double time;

  QtmuDebugMessage(" Hit = %d, Start# = %d, StartOff1 = %d", Hit, StartNumber, Start01);

  if (StartNumber) {
    time =  TMU_BIN_IMODE * (Hit - TMU_START_OFFSET + Start01) + (StartNumber-1) * (TMU_START_TIMER+1) * TMU_TREF;
   // QtmuDebugMessage( " time %7.7f =  TMU_BIN_IMODE %7.7f * (Hit %d - TMU_START_OFFSET %7.7f + Start01 %d) + (StartNumber %d -1) * (TMU_START_TIMER %7.7f +1) * TMU_TREF %7.7f \n"  , time,  TMU_BIN_IMODE,  Hit,  TMU_START_OFFSET, Start01, StartNumber, TMU_START_TIMER, TMU_TREF );
  }
  else {
    time =  TMU_BIN_IMODE *  (((int) Hit) - TMU_START_OFFSET);
   // QtmuDebugMessage( "  time   %7.7f =  TMU_BIN_IMODE  %7.7f*  (((int) Hit %d) - TMU_START_OFFSET %7.7f)  \n", time, TMU_BIN_IMODE, Hit, TMU_START_OFFSET  );    
  }

  return time;
}

//------------------------------------------------------------------------------
//
// double QtmuCalibrateLevel(UINT slot, UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double Level)
//
//------------------------------------------------------------------------------
double QtmuCalibrateLevel(UINT slot, UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double Level)
{ 
  double CalibratedLevel;
  int chan =  qtmuConvertPinToChan(pin);
  QtmuBoard* board = QtmuGetBoard(slot);
  double gain   = QTMU_NOMINAL_LEVEL_GAIN;
  double offset = QTMU_NOMINAL_LEVEL_OFFSET;
  if(board->GetCalibrated() != CCV_NOT_RUN){
    gain   = CalFactors(slot)->GetLevelGain  (chan, path, filter, DAC);
	offset = CalFactors(slot)->GetLevelOffset(chan, path, filter, DAC); 
  }
  CalibratedLevel = gain * (Level + offset);
  QtmuDebugMessage("CalibrateLevel : slot %d, pin %d, path %d, filter %d, DAC %d, level %f, gain %f, offset %f, cald level %f",
                   slot, pin, path, filter, DAC, Level, gain, offset,
                   CalibratedLevel);  
  return CalibratedLevel;
}

//------------------------------------------------------------------------------
//
// void QtmuSetVoh(UINT slot, UINT pin, double voh) 
//
//------------------------------------------------------------------------------
void QtmuSetVoh(UINT slot, UINT pin, double voh) 
{
  Shadow(slot)->voh(pin, voh);
}

//------------------------------------------------------------------------------
//
// void QtmuSetVol(UINT slot, UINT pin, double vol) 
//
//------------------------------------------------------------------------------
void QtmuSetVol(UINT slot, UINT pin, double vol) 
{
  Shadow(slot)->vol(pin, vol);
}

//------------------------------------------------------------------------------
//
// void QtmuSetVohHyst(UINT slot, UINT pin, double voh_hyst) 
//
//------------------------------------------------------------------------------
void QtmuSetVohHyst(UINT slot, UINT pin, double voh_hyst) 
{
  Shadow(slot)->voh_hyst(pin, voh_hyst);
}

//------------------------------------------------------------------------------
//
// void QtmuSetVolHyst(UINT slot, UINT pin, double vol_hyst)
//
//------------------------------------------------------------------------------
void QtmuSetVolHyst(UINT slot, UINT pin, double vol_hyst) 
{
  Shadow(slot)->vol_hyst(pin, vol_hyst);
}

//------------------------------------------------------------------------------
//
// void QtmuSetVrig(UINT slot, UINT pin, double vtrig)
//
//------------------------------------------------------------------------------
void QtmuSetVtrig(UINT slot, UINT pin, double vtrig) 
{
  Shadow(slot)->vtrig(pin, vtrig);
}

//------------------------------------------------------------------------------
//
// void QtmuSetTrigHyst(UINT slot, UINT pin, double trig_hyst) 
//
//------------------------------------------------------------------------------
void QtmuSetTrigHyst(UINT slot, UINT pin, double trig_hyst) 
{
  Shadow(slot)->trig_hyst(pin, trig_hyst);
}


void SetDefaultGDTPin(UINT slot, UINT pin)
{
	Shadow(slot)->GDTStartPin(pin, pin );   // If it is A or B set the pin
	Shadow(slot)->GDTStopPin (pin, (pin %2 == 0) ? pin - 1    : pin + 1  );   // if (A) calculated and store B else set A
  if((pin %2 == 1)){  //pin is A pin so store values in the B (SPR163655 - pin is one-based and should be compared with 1 instead of 0)
    Shadow(slot)->GDTStartPin(pin + 1, pin );  
    Shadow(slot)->GDTStopPin (pin + 1, pin + 1 );
  }
  else{  //pin is B pin so store values in the A 
    Shadow(slot)->GDTStartPin(pin - 1, pin );  
    Shadow(slot)->GDTStopPin (pin - 1, pin - 1 );
  }
}

//------------------------------------------------------------------------------
//
// void QtmuSetRiseMeasurementMode(UINT slot, UINT pin, QtmuRiseParameters *rise_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetRiseMeasurementMode(UINT slot, UINT pin, QtmuRiseParameters *rise_parameters) 
{
  SetDefaultGDTPin (slot, pin);
  Shadow(slot)->MeasurementMode(pin, RiseMode);
  Shadow(slot)->MeasurementParameters<QtmuRiseParameters>(pin, rise_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetFallMeasurementMode(UINT slot, UINT pin, QtmuFallParameters *fall_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetFallMeasurementMode(UINT slot, UINT pin, QtmuFallParameters *fall_parameters) 
{
  SetDefaultGDTPin (slot, pin);

  Shadow(slot)->MeasurementMode(pin, FallMode);
  Shadow(slot)->MeasurementParameters<QtmuFallParameters>(pin, fall_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetPulseWidthMode(UINT slot, UINT pin, QtmuPulseWidthParameters *pulse_width_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetPulseWidthMode(UINT slot, UINT pin, QtmuPulseWidthParameters *pulse_width_parameters) 
{
  SetDefaultGDTPin (slot, pin);

  Shadow(slot)->MeasurementMode(pin, PulseWidthMode);
  Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin, pulse_width_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetFrequencyMode(UINT slot, UINT pin, QtmuFrequencyParameters *frequency_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetFrequencyMode(UINT slot, UINT pin, QtmuFrequencyParameters *frequency_parameters) 
{
  SetDefaultGDTPin (slot, pin);

  Shadow(slot)->MeasurementMode(pin, FrequencyMode);
  Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin, frequency_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetPeriodMode(UINT slot, UINT pin, QtmuPeriodParameters *period_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetPeriodMode(UINT slot, UINT pin, QtmuPeriodParameters *period_parameters) 
{
  SetDefaultGDTPin (slot, pin);

  Shadow(slot)->MeasurementMode(pin, PeriodMode);
  Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin, period_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetDutyCycleMode(UINT slot, UINT pin, QtmuDutyCycleParameters *duty_cycle_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetDutyCycleMode(UINT slot, UINT pin, QtmuDutyCycleParameters *duty_cycle_parameters) 
{
  SetDefaultGDTPin (slot, pin);

  Shadow(slot)->MeasurementMode(pin, DutyCycleMode);
  Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin, duty_cycle_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetDelayMode(UINT slot, UINT pin, QtmuDelayParameters *delay_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetDelayMode(UINT slot, UINT pin, QtmuDelayParameters *delay_parameters) 
{

  Shadow(slot)->GDTStartPin(pin, delay_parameters->ReferenceChannel );  
  Shadow(slot)->GDTStopPin (pin, pin );

  Shadow(slot)->GDTStartPin(delay_parameters->ReferenceChannel, delay_parameters->ReferenceChannel );  
  Shadow(slot)->GDTStopPin (delay_parameters->ReferenceChannel, pin );


  Shadow(slot)->MeasurementMode(pin, DelayMode);
  Shadow(slot)->MeasurementMode(delay_parameters->ReferenceChannel, DelayMode);
  Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin, delay_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetTEDMode(UINT slot, UINT pin, QtmuTEDParameters *TED_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetTEDMode(UINT slot, UINT pin, QtmuTEDParameters *TED_parameters) 
{
  SetDefaultGDTPin (slot, pin);

  Shadow(slot)->MeasurementMode(pin, TEDMode);
  Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin, TED_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetArmMode(UINT slot, UINT pin, QtmuArmParameters *arm_parameters) 
//
//------------------------------------------------------------------------------
void QtmuSetArmMode(UINT slot, UINT pin, QtmuArmParameters *arm_parameters) 
{
  Shadow(slot)->ArmParameters(pin, arm_parameters);
}

//------------------------------------------------------------------------------
//
// void QtmuSetDebugFlag(UINT flag)
//
//------------------------------------------------------------------------------
void QtmuSetDebugFlag(UINT flag)
{
  qtmu_dbg_flag = flag;

  return;
}

//------------------------------------------------------------------------------
//
// QtmuShadow* Shadow(UINT slot)
//
//------------------------------------------------------------------------------
QtmuShadow* Shadow(UINT slot)
{
    return (((QtmuBoard*) GetTestHeadBoard (slot, TH_SLOT_QTMU))->Shadow());
}
	
//------------------------------------------------------------------------------
//
// inline QtmuCalFactors* CalFactors(UINT slot)
//
//------------------------------------------------------------------------------
inline QtmuCalFactors* CalFactors(UINT slot)
{
         return (((QtmuBoard*) GetTestHeadBoard (slot, TH_SLOT_QTMU))->CalFactors());
}

	
//------------------------------------------------------------------------------
//
// void QtmuSetTrimpot25VCal(UINT slot, UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, int value)
//
//------------------------------------------------------------------------------
void QtmuSetTrimpot25VCal(UINT slot, UINT pin, int value)
{
  CalFactors(slot)->SetTrimpot25VCal(pin,value);
}

//------------------------------------------------------------------------------
//
// void QtmuSetTrimpot100VCal(UINT slot, UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, int value)
//
//------------------------------------------------------------------------------
void QtmuSetTrimpot100VCal(UINT slot, UINT pin,  int value)
{
  CalFactors(slot)->SetTrimpot100VCal(pin, value);
}



STISTATUS QtmuBoardInit (UINT slot, BOOL memory)
{  
  QtmuDebugMessage("In QtmuBoardInit");
  int pin;
  STISTATUS sts =  QtmuInitialize(slot);  
  QtmuBoard* board = QtmuGetBoard(slot); 
   
    for (pin = 1; pin <= QTMU_TOTAL_INPUTS_PER_BOARD; pin++) 
   { 
       if(board->GetCalibrated() != CCV_NOT_RUN)
         QtmuSetCalpot(slot ,pin,  wiperA, CalFactors(slot)->GetTrimpot25VCal(pin-1));
       else
         QtmuSetCalpot(slot ,pin,  wiperA, QTMU_BUFFERED_PATH_25V_NOM_TRIM);      
   }
   // Wait a bit to allow for the eeprom write
#ifdef	CPU_WAIT
    WaituSec(10000);   
#else
    WaitWithSlotWrite(10000, slot);   
#endif
   for (pin = 1; pin <= QTMU_TOTAL_INPUTS_PER_BOARD; pin++) 
   { 
       if(board->GetCalibrated() != CCV_NOT_RUN)       
         QtmuSetCalpot(slot ,pin,  wiperB, CalFactors(slot)->GetTrimpot100VCal(pin-1));
       else
         QtmuSetCalpot(slot ,pin,  wiperB, QTMU_BUFFERED_PATH_100V_NOM_TRIM);        
   }
    // Wait a bit to allow for the eeprom write
#ifdef	CPU_WAIT
    WaituSec(10000);   
#else
    WaitWithSlotWrite(10000, slot);   
#endif
    // To resolve problem of SPRs 143836,143896
    // that is in a dependency work beetween QTMP channels (1-4).
    // After tester cycle power, correct working of QTMP2 and QTMP4 channels
    // established only after initiating QTMP1 and QTMP3 channels
    // by calling next lines of code
    static bool exec_one_time = false;
    if ( !exec_one_time )
    {
      exec_one_time = true;
      QtmuConnectDirectPath(slot, QTMU_SIGNAL1_A, FilterNotSpecified, 0.0,0.0);
      QtmuStart(slot, QTMU_SIGNAL1_A);
      QtmuConnectDirectPath(slot, QTMU_SIGNAL3_A, FilterNotSpecified, 0.0,0.0);
      QtmuStart(slot, QTMU_SIGNAL3_A);
    }

  return sts;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuBoard* QtmuGetBoard (UINT slot)
//---------------------------------------------------------------------------------------------------------------------
QtmuBoard* QtmuGetBoard (UINT slot)
{

    return(QtmuBoard*) GetTestHeadBoard (slot, TH_SLOT_QTMU);
          
        
}

// QtmuHardwareStatus* QtmuGetHs (UINT slot)
// {
//     QtmuHardwareStatus* hs = NULL;
//     slot = ValidQtmuSlot (slot);

//     if (slot != INVALIDSLOT)
//     {
//         QtmuBoard* board = QtmuGetTestHeadBoard (slot);
//         if (board)
//             hs = board->GetHs();
//     }
//     return hs;
// }


//------------------------------------------------------------------------------
//
// unsigned int QtmuErrorCode()
//
//------------------------------------------------------------------------------
unsigned int QtmuErrorCode()
{
  unsigned int error;
  
  error = qtmu_error_code; 
  qtmu_error_code = QTMU_NO_ERROR;

  return error;
}

// ========================================================================= 
// Rider board inventory support
// =========================================================================
BOOL QtmuDetectRider(UINT slot, UINT rider)
{
    STEPREG id;
    STEPREG address = static_cast<STEPREG>(TMU_TUBDID + tmu_base_address[rider]);
    ReadRegister (slot, address, &id);
    return id == 0x03F3;
}


STISTATUS QtmuReadRiderEEPromHeader  (UINT slot, StiFlashHeader& eeprom, UINT rider)
{
    STEPREG address = static_cast<STEPREG>(TMU_TUBDEEPRM +  tmu_base_address[rider]);
    return ReadEEPromHeader (slot, eeprom, address);
}

STEPREG QtmuReadRiderFpgaRev (UINT slot, UINT rider)
{
    STEPREG fpgaRev;
    STEPREG address = static_cast<STEPREG>(TMU_TUREV +  tmu_base_address[rider]);
    ReadRegister (slot, address, &fpgaRev);
    return fpgaRev;
}

BOOL QtmuInitRiderDtt (UINT slot, UINT rider)
{
    STEPREG address = static_cast<STEPREG>(TMU_TUBDEEPRM +  tmu_base_address[rider]);
    return SbaInitDtt (slot, 1, address);
}


STEPREG QtmuReadInterfaceFpgaRev (UINT slot) 
{
    STEPREG fpgaRev;
    ReadRegister (slot, QTMU_TMREV, &fpgaRev);
    return fpgaRev;
}

BOOL QtmuIsRiderPresent (UINT slot, UINT rider)
{
    QtmuBoard* board = QtmuGetBoard(slot);
    if (board)
        return board->IsRiderPresent(rider);
    return FALSE;
}

BOOL IsQtmp(UINT slot)
{
    bool isQTMP = true;   
    StiFlashHeader  eeProm; 
    QtmuBoard* board = QtmuGetBoard(slot);     
    const char *eeString;
    const char *qtmp_partNumber = "974-1111-00";
        
    eeProm = board->GetEEProm();
    eeString = eeProm.GetPartNumber();
    if (strncmp(qtmp_partNumber, eeString, 8) == 0) {
        isQTMP = true;
    }
    else isQTMP = false;    

    return isQTMP;
}


//------------------------------------------------------------------------------
//
// void QtmuDebugMessage(const char *format, ...)
//
//------------------------------------------------------------------------------
void QtmuDebugMessage(const char *format, ...)
{
  // local variables
  va_list args;
  char    str[256];

  // check if debug is on
  if (qtmu_dbg_flag)
    {
      va_start(args, format);
      vsprintf(str, format, args);
      va_end(args);

      // show debug message
#ifdef WIN32
      TraceIDriver(str, TH_SLOT_QTMU);
#else
      StiTraceForEnvision (str);
#endif
    }
}



//------------------------------------------------------------------------------
//
// STISTATUS QtmuReadComparatorState(UINT slot, UINT pin, UINT* state)
//  CmpState bit[0] is trigger cmp bit[1] is start and bit [2] is stop
//
//------------------------------------------------------------------------------
STISTATUS QtmuReadComparatorState(UINT slot, UINT pin, UINT* state)
{
  reg_tmu_tuchstat tmu_chstat;
  unsigned int tmu_chstat_offset = 0;

  switch (pin) {
  case QTMU_SIGNAL1_A:
  case QTMU_SIGNAL1_B:
    tmu_chstat_offset = TMUA_TUCH0STAT;
    break;
  case QTMU_SIGNAL2_A:
  case QTMU_SIGNAL2_B:
    tmu_chstat_offset = TMUA_TUCH1STAT;
    break;
  case QTMU_SIGNAL3_A:
  case QTMU_SIGNAL3_B:
    tmu_chstat_offset = TMUB_TUCH0STAT;
    break;
  case QTMU_SIGNAL4_A:
  case QTMU_SIGNAL4_B:
    tmu_chstat_offset = TMUB_TUCH1STAT;
    break;    
  default:
    return STISTATUS_ERROR;
  }

  if (QtmuReadRegister(slot, tmu_chstat_offset, &tmu_chstat.contents) != STISTATUS_OK) {
    QtmuDebugMessage("Error while reading comparator status");
    return STISTATUS_ERROR;
  }

    *state = tmu_chstat.field.CmpState; 
                 


  return STISTATUS_OK;
}


    



int qtmuConvertPinToChan(int pin)
{
    
    if (1 == pin || 2  == pin || 9 == pin)
        return  0;
    if (3 == pin || 4  == pin || 10 == pin)        
        return  1;       
    if (5 == pin || 6  == pin || 11 == pin) 
        return  2;               
    if (7 == pin || 8  == pin || 12 == pin) 
        return  3;                         
    
    ASSERT(0);
    return -1;
}     


/**********************************************
* Burst read functions
**********************************************/
#define QTMU_BD_BCNT_H              0x0004
#define QTMU_BD_BCNT_L              0x0005
#define HIGHHALF		    0x000A

void ReadQtmuBurstLet (UINT slot, UINT which_tmu,  ULONG startAddress, ULONG numPoints, USHORT *buffer, bool diag_mode)
{   
    // Uses SB2 burst transfer
    STEPREG     regValue;
    ULONG TUCAPDATA, TUCPUBLKSZ, TUCAPADDR ;
 
    if(QTMU_TMUB0 == which_tmu || QTMU_TMUB1 == which_tmu)
    {
		TUCAPDATA  = 0x1E0;
		TUCPUBLKSZ = 0x1DE;
		TUCAPADDR  = 0x1DF;       
    }
    else
    {
		TUCAPDATA  = 0x0E0;		
		TUCPUBLKSZ = 0x0DE;
		TUCAPADDR  = 0x0DF;         
    } 
    
    if(QTMU_TMUA1 == which_tmu || QTMU_TMUB1 == which_tmu)
        startAddress = 0x1800000 | startAddress;
	else
        startAddress = 0x1000000 | startAddress;
	
	if(diag_mode)                            //SPR   126929 burst diag mode.  Forces upacking of data
          startAddress = 0xC0000000 | startAddress;	
	  
	QtmuSetRegister(slot,  TUCAPADDR, (unsigned int) startAddress);
	QtmuSetRegister(slot, TUCPUBLKSZ, (unsigned int) (numPoints - 1));

    // Burst length
    regValue = (STEPREG) ((numPoints - 1) >> 16);
    QtmuSetRegister(slot, QTMU_BD_BCNT_H, regValue);

    regValue = (STEPREG) ((numPoints - 1) & 0xffff);
    QtmuSetRegister(slot,  QTMU_BD_BCNT_L, regValue);


    ReadBurst (slot, TUCAPDATA, numPoints, buffer); // add 0x100 for channels 3&4
    if(diag_mode)
    {  
       startAddress = 0x80000000 | startAddress;//SPR   126929 burst diag mode.  Forces packing (default state)
       QtmuSetRegister(slot,  TUCAPADDR, (unsigned int) startAddress);  
    } 
}

void ReadQtmuBurstDataRaw (UINT slot, UINT which_tmu,  ULONG startAddress, ULONG numPoints, USHORT *buffer , bool diag_mode)
{
    int blockSize;
    int pointsLeft = numPoints;
    USHORT* block = buffer;

    while (pointsLeft)
    {
         if(diag_mode)
            blockSize = min (pointsLeft, (int)MAX_BURST_SAMPLES);  //diag mode reads memory with no packing
         else
             blockSize = min (pointsLeft, (int)(MAX_BURST_SAMPLES/12) * 12);            
        // blockSize must be a multiple of 12!   (because things increment by 4*3)
        pointsLeft -= blockSize;
        ReadQtmuBurstLet (slot, which_tmu, startAddress, blockSize, block, diag_mode);
        if(diag_mode)
            startAddress = startAddress + (blockSize ) ;//diag mode reads memory with no packing
        else
             startAddress = startAddress + (blockSize / 3 ) ;           
        block += blockSize;
    }
   
}

STISTATUS ReadQtmuData (UINT slot, UINT which_tmu, ULONG numPoints, ULONG* samples, bool diag_mode)
{
    ULONG startAddress = 0;
    STISTATUS status = STISTATUS_ERROR;
  
    if (QtmuGoodForBurst(slot) && startAddress == 0 )//&& numPoints <= (1024 * 1024 * 16 / 8))
    {
        ReadQtmuBurstDataRaw (slot, which_tmu, startAddress, numPoints, (USHORT*) samples,  diag_mode);
        SWAP_2_SHORTS_ARRAY (samples, numPoints);
        status = STISTATUS_OK;
    }

    return status;
}

BOOL QtmuGoodForBurst (UINT slot)
{
    if (GetBusType() != STEPBUS_2)
        return FALSE;
    if (QtmuReadInterfaceFpgaRev(slot) < 22)
        return FALSE;
    if (QtmuReadRiderFpgaRev(slot, 0) < 102  || QtmuReadRiderFpgaRev(slot, 1) < 102)
        return FALSE;

    return TRUE;
}


//Functions for GDT 

//This function stores the measurement results for the status display
void SetQtmuResults(UINT slot, UINT pin, double *measurement, unsigned int EventsPerSample, bool done)
{
    unsigned int event;
    double average = 0.0;
    double stddev  = 0.0;
    double min     = 0.0; 
    double max     = 0.0;
    double mean    = 0.0;
    
    if(done)
    {    
        min     = measurement[0]; 
        max     = measurement[0];
        mean    = measurement[0];        
        Shadow(slot)->Results(pin, measurement[0]); 
    
        for (event = 0; event < EventsPerSample; event++) 
        {
            average += measurement[event];
            if(measurement[event] < min)
                min = measurement[event];            
            if(measurement[event] > max)
                max = measurement[event];                
        }
        average /= EventsPerSample;
        
        for (event = 0; event < EventsPerSample; event++) 
        {
            stddev += pow((measurement[event] - average), 2);
            stddev /= EventsPerSample;
            stddev  = sqrt(stddev);    
        }    
    }
    Shadow(slot)->Min(pin, min);
    Shadow(slot)->Max(pin, max);
    Shadow(slot)->Mean(pin, average);  
    Shadow(slot)->Stddev(pin, stddev); 
              
}

