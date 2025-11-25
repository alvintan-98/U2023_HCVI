//--------------------------------------------------------------------------------------------------------------------
//	extm_qtmu_status.cpp 
//	Copyright 2006, LTX Corporation, Westwood, MA
//  All Rights Reserved
//
//  Revision history:
//  2006-04-10       cheil      Created.
//--------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------------------------------------
#include "qtmu/extm_wrapper_auto.h"
#include "extm_qtmu_driver.h"
#include "../ltx_drivers/extm_common/extm_status_display.h"

//---------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL
//---------------------------------------------------------------------------------------------------------------------------------------------------
ExtmSDTable QtmuSignalConnections;
ExtmSDTable QtmuTriggerConnections;
ExtmSDTable QtmuMeasurementSetup;
ExtmSDTable QtmuMeasurementResult;

//--------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES 
//--------------------------------------------------------------------------------------------------------------------
extern void         IncrementTMCount (void);


/*	Initialize the status page	*/

int init_extm_status()
{
  // Install driver (if simulator)
  if (EXTM_SIM)
    IncrementTMCount();

  // Initialize tables
  QtmuSignalConnections.Init("QTMU Signal Connections", 4, 1, true);
  QtmuTriggerConnections.Init("QTMU Trigger Connections", 6, 1, true);
  QtmuMeasurementSetup.Init("QTMU Measurement Setup", 7, 2, true); 
  QtmuMeasurementResult.Init("TMU Measurement Results", 6, 1, true);
  
  return EXTM_PASS;
}

/*	Fill status page	*/

int gen_extm_status()
{

  char *connected_path[]   = {"Direct<br>(-2.5V/+2.5V)", "Direct<br>(-2.5V/+2.5V)", "Buffered<br>(-5.0V/+25.0V)", "Buffered<br>(-15.0V/+100.0V)", 
                              "Timebus", "Buffered", "Disconnected", "Invalid"};
  char *selected_filter[]  = {"100 KHz", "1 MHz", "10 MHz", "Open", "None", "Invalid"};
  char *measurement_mode[] = {"Invalid", "Not selected", "Rise time", "Fall time", "Pulse Width", "Frequency", "Period", "Duty Cycle", "Delay", "TED"};

  UINT slot;
  UINT pin;
  short chan;
  unsigned int ReferenceChannel;
  char strbuf[500];
  eQtmuMeasurementMode MeasurementMode;

  // display signal connection header
  QtmuSignalConnections.DisplayHeader("Selected Path", 1, 1);
  QtmuSignalConnections.DisplayHeader("Min Voltage", 1, 1);
  QtmuSignalConnections.DisplayHeader("Max Voltage", 1, 1);
  QtmuSignalConnections.DisplayHeader("Filter", 1, 1);

  for (chan = 1; chan <= QTMU_MAX_SIGNAL_INPUTS; chan++) 
  {
    slot = qtmu_map[chan-1].slot;
    if (slot > 0) 
    {
      pin = qtmu_map[chan-1].pin;

      QtmuSignalConnections.DisplayChannel(chan);
      QtmuSignalConnections.Display(connected_path[Shadow(slot)->ConnectedPath(pin)]);
      switch (Shadow(slot)->ConnectedPath(pin)) 
      {
      case DirectPath:
      case IndirectPath:
      case BufferedPath_25V:
      case BufferedPath_100V:
	  case BufferedPath:
        QtmuSignalConnections.Display("%5.3fV", Shadow(slot)->MinVoltage(pin));
        QtmuSignalConnections.Display("%5.3fV", Shadow(slot)->MaxVoltage(pin));
        QtmuSignalConnections.Display(selected_filter[Shadow(slot)->SelectedFilter(pin)]);
        break;
      case TimeBusPath:
      case PathDisconnected:
      case InvalidPath:
	  default:
        QtmuSignalConnections.Display("N/A");
        QtmuSignalConnections.Display("N/A");
        QtmuSignalConnections.Display("N/A");
        break;        
      }//switch
    }//if (slot > 0)
  }//for (chan = 1;
 
  // display trigger connection header
  QtmuTriggerConnections.DisplayHeader("Selected Path", 1, 1);
  QtmuTriggerConnections.DisplayHeader("Vtrig", 1, 1);
  QtmuTriggerConnections.DisplayHeader("Vhyst", 1, 1);
  QtmuTriggerConnections.DisplayHeader("Min Voltage", 1, 1);
  QtmuTriggerConnections.DisplayHeader("Max Voltage", 1, 1);
  QtmuTriggerConnections.DisplayHeader("Filter", 1, 1);

  for (chan = QTMU_MAX_SIGNAL_INPUTS+1; chan <= QTMU_MAX_INPUTS; chan++) {
    slot = qtmu_map[chan-1].slot;
    if (slot > 0) {
      pin = qtmu_map[chan-1].pin;

      QtmuTriggerConnections.DisplayChannel(chan);
      QtmuTriggerConnections.Display(connected_path[Shadow(slot)->ConnectedPath(pin)]);
      switch (Shadow(slot)->ConnectedPath(pin)) {
      case DirectPath:
      case IndirectPath:
      case BufferedPath_25V:
      case BufferedPath_100V:
	  case BufferedPath:
        QtmuTriggerConnections.Display("%5.3fV", Shadow(slot)->vtrig(pin));
        QtmuTriggerConnections.Display("%5.3fmV", Shadow(slot)->trig_hyst(pin)*1000.);
        QtmuTriggerConnections.Display("%5.3fV", Shadow(slot)->MinVoltage(pin));
        QtmuTriggerConnections.Display("%5.3fV", Shadow(slot)->MaxVoltage(pin));
        QtmuTriggerConnections.Display(selected_filter[Shadow(slot)->SelectedFilter(pin)]);
        break;
      case TimeBusPath:
      case PathDisconnected:
      case InvalidPath:
	  default:
        QtmuTriggerConnections.Display("N/A");
        QtmuTriggerConnections.Display("N/A");
        QtmuTriggerConnections.Display("N/A");
        QtmuTriggerConnections.Display("N/A");
        QtmuTriggerConnections.Display("N/A");
        break;        
      }//switch
    }//if slot > 0
  }//for chan 

  // Display measurement setup header

  QtmuMeasurementSetup.DisplayHeader("Measurement<br>Type", 1, 2);
  QtmuMeasurementSetup.DisplayHeader("Arming<br>Mode", 1, 2);
  QtmuMeasurementSetup.DisplayHeader("Start", 2, 1);
  QtmuMeasurementSetup.DisplayHeader("Stop", 2, 1);
  QtmuMeasurementSetup.DisplayHeader("Samples/<br>Average", 1, 2);
  QtmuMeasurementSetup.SkipHeader();
  QtmuMeasurementSetup.SkipHeader();
  QtmuMeasurementSetup.DisplayHeader("Edge", 1, 1);
  QtmuMeasurementSetup.DisplayHeader("Threshold<br>(Hyst)", 1, 1);
  QtmuMeasurementSetup.DisplayHeader("Edge", 1, 1);
  QtmuMeasurementSetup.DisplayHeader("Threshold<br>(Hyst)", 1, 1);
  QtmuMeasurementSetup.SkipHeader();

  for (chan = 1; chan <= QTMU_MAX_SIGNAL_INPUTS; chan++) 
   {
    slot = qtmu_map[chan-1].slot;
    if (slot > 0) 
    {
      pin = qtmu_map[chan-1].pin;

      QtmuMeasurementSetup.DisplayChannel(chan);

      MeasurementMode = Shadow(slot)->MeasurementMode(pin);
      
      strcpy(strbuf, measurement_mode[MeasurementMode]);
      
      switch (MeasurementMode) 
      {
      case RiseMode:
      case FallMode:
      case PulseWidthMode:
        break;
      case DelayMode:
        for (ReferenceChannel = 1; ReferenceChannel <= QTMU_MAX_SIGNAL_INPUTS; ReferenceChannel++) 
        {
          if (qtmu_map[ReferenceChannel-1].slot == slot &&
              qtmu_map[ReferenceChannel-1].pin  == Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel)
            break;
        }//for loop
        sprintf(strbuf, "Delay<br>(referenced to <ch_number = %d>)", ReferenceChannel);  
        break;
      case FrequencyMode:
        if (Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->MuxMode)
          strcat(strbuf, "<br>(Mux Mode)");
        break;
      case PeriodMode:
        if (Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->MuxMode)
          strcat(strbuf, "<br>(Mux Mode)");
        break;
      case DutyCycleMode:
        if (Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->MuxMode)
          strcat(strbuf, "<br>(Mux Mode)");
        break;
      case TEDMode:
        if (Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->TimeFormat == TimeRelative)
          strcat(strbuf, "&nbsp;(relative)");
        else    
          strcat(strbuf, "&nbsp;(absolute)");

        if (Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->MuxMode)
          strcat(strbuf, "<br>(Mux&nbsp;Mode)");
        else
          if (Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->SynchronousMode)
            strcat(strbuf, "<br>(Synchronous&nbsp;Mode)");
        break;
      }//switch stmt

      QtmuMeasurementSetup.Display(strbuf);    

      switch(Shadow(slot)->ArmParameters(pin)->ArmingMode) 
     {
      case ArmNotSelected:
        sprintf(strbuf,"Not selected");
       break;
      case ArmImmediate:
        sprintf(strbuf,"Immediate");
        break;
      case ArmSelf:
        sprintf(strbuf, "On&nbsp;<ch_number = %d><br>%s", chan, 
                 Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmStartParameters.ArmingEdge == RisingEdge ? "Rising" : "Falling");
        break;
      case ArmStartPath:      
          sprintf(strbuf, "On&nbsp;<ch_number = %d><br>%s&nbsp;edge<br>%s", chan-1,
                  Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmStartParameters.ArmingEdge == RisingEdge ? "Rising" : "Falling");
        break;
      case ArmStopPath:
        sprintf(strbuf, "On&nbsp;<ch_number = %d><br>%s&nbsp;edge<br>%s", chan+1,
                  Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmStopParameters.ArmingEdge == RisingEdge ? "Rising" : "Falling");

        break;
      case ArmTriggerPath:
        sprintf(strbuf, "On&nbsp;<ch_number = %d><br>%s&nbsp;edge",
                  Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmTriggerParameters.TriggerChannel,
                  Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmTriggerParameters.ArmingEdge == RisingEdge ? "Rising" : "Falling");
  
        break;
      case ArmSyncBus:
        sprintf(strbuf, "On&nbsp;SyncBus trigger&nbsp;%d<br>%s&nbsp;edge", Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSyncBusParameters.SyncBusLine,
                Shadow(slot)->ArmParameters(pin)->ArmingParameters.ArmSyncBusParameters.ArmingEdge == RisingEdge ? "Rising" : "Falling");
        break;
      }//switch stmt

      if (Shadow(slot)->ArmParameters(pin)->EventDelay) 
      {
        sprintf(&strbuf[strlen(strbuf)], "<br>Event&nbsp;Delay&nbsp;%d", Shadow(slot)->ArmParameters(pin)->EventDelay);
      }

      if (Shadow(slot)->ArmParameters(pin)->TimeDelay !=0) 
      {
        sprintf(&strbuf[strlen(strbuf)], "<br>Time&nbsp;Delay&nbsp;%5.3fus", (Shadow(slot)->ArmParameters(pin)->TimeDelay + (25.0E-9))*1.0E6);
      }


      QtmuMeasurementSetup.Display(strbuf);

      switch(MeasurementMode) 
      {
      case InvalidMode:
        QtmuMeasurementSetup.Display("N/A");
        QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);
        QtmuMeasurementSetup.Display("N/A");
        QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        QtmuMeasurementSetup.Display("N/A");
        break;
      case ModeNotSelected:
        QtmuMeasurementSetup.Display("N/A");
        QtmuMeasurementSetup.Display("N/A");
        QtmuMeasurementSetup.Display("N/A");
        QtmuMeasurementSetup.Display("N/A");
        QtmuMeasurementSetup.Display("N/A");
        break;

      case RiseMode:
        QtmuMeasurementSetup.Display("Rising");
        QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);
        QtmuMeasurementSetup.Display("Rising");
        QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        QtmuMeasurementSetup.Display("%d", Shadow(slot)->MeasurementParameters<QtmuRiseParameters>(pin)->Samples);
        break;

      case FallMode:
        QtmuMeasurementSetup.Display("Falling");
        QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        QtmuMeasurementSetup.Display("Falling");
        QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);
        QtmuMeasurementSetup.Display("%d", Shadow(slot)->MeasurementParameters<QtmuFallParameters>(pin)->Samples);
        break;

      case PulseWidthMode:
        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->StartEdge == RisingEdge) ? "Rising" : "Falling")); 

        if (Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->StartThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);

        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->StartEdge == RisingEdge) ? "Falling" : "Rising"));
 
        if (Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->StopThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);

        QtmuMeasurementSetup.Display("%d", Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(pin)->Samples);
        break;

      case FrequencyMode:
        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->StartEdge == RisingEdge) ? "Rising" : "Falling")); 

        if (Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->StartThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);

        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->StartEdge == RisingEdge) ? "Rising" : "Falling")); 

        if (Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->StartThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);
 
        QtmuMeasurementSetup.Display("%d", Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(pin)->EventsPerSample);
        break;

      case PeriodMode:
        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->StartEdge == RisingEdge) ? "Rising" : "Falling")); 

        if (Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->StartThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);

        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->StartEdge == RisingEdge) ? "Rising" : "Falling")); 

        if (Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->StartThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);
 
        QtmuMeasurementSetup.Display("%d", Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(pin)->EventsPerSample);
        break;

      case DutyCycleMode:
        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->StartEdge == RisingEdge) ? "Rising" : "Falling")); 

        if (Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->StartThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);

        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->StartEdge == RisingEdge) ? "Falling" : "Rising")); 
        if (Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->StartThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);
 
        QtmuMeasurementSetup.Display("%d", Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(pin)->EventsPerSample);
        break;

      case DelayMode:
        ReferenceChannel = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel;
        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StartEdge == RisingEdge) ? "Rising" : "Falling")); 

        if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StartThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(ReferenceChannel), Shadow(slot)->voh_hyst(ReferenceChannel)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(ReferenceChannel), Shadow(slot)->vol_hyst(ReferenceChannel)*1000.);

        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StopEdge == RisingEdge) ? "Rising" : "Falling"));
 
        if (Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->StopThreshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);

        QtmuMeasurementSetup.Display("%d", Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->Samples);
        break;

      case TEDMode:
        QtmuMeasurementSetup.Display((char *) ((Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->StartEdge == RisingEdge) ? "Rising" : "Falling")); 

        if (Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->Threshold == Voh)
          QtmuMeasurementSetup.Display("VOH:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->voh(pin), Shadow(slot)->voh_hyst(pin)*1000.);
        else    
          QtmuMeasurementSetup.Display("VOL:&nbsp;%5.3fV<br>(%1.0fmV)", Shadow(slot)->vol(pin), Shadow(slot)->vol_hyst(pin)*1000.);

        QtmuMeasurementSetup.Display("N/A"); 
        QtmuMeasurementSetup.Display("N/A");
 
        QtmuMeasurementSetup.Display("%d", Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(pin)->Events);
        break;
      }//switch stmt
     
    }//if (slot > 0)
  }//for (chan = 1; chan <= QTMU_MAX_SIGNAL_INPUTS; chan++)
   
  // display measurement result header

  QtmuMeasurementResult.DisplayHeader("Ref Pin", 1, 1);
  QtmuMeasurementResult.DisplayHeader("Result",  1, 1);  
  QtmuMeasurementResult.DisplayHeader("Mean",    1, 1);
  QtmuMeasurementResult.DisplayHeader("Min",     1, 1);
  QtmuMeasurementResult.DisplayHeader("Max",     1, 1);  
  QtmuMeasurementResult.DisplayHeader("Stddev",  1, 1);  
  bool done = FALSE;
  QtmuMeasurementStatus(slot, pin, &done);
  for (chan = 1; chan <= QTMU_MAX_SIGNAL_INPUTS; chan++) 
  {
    slot = qtmu_map[chan-1].slot;
    if (slot > 0) 
    {
      pin = qtmu_map[chan-1].pin;
      MeasurementMode = Shadow(slot)->MeasurementMode(pin);
      QtmuMeasurementResult.DisplayChannel(chan);

      switch(MeasurementMode) 
      {   
      case InvalidMode:
      case ModeNotSelected:    
        QtmuMeasurementResult.Display("N/A");
        QtmuMeasurementResult.Display("N/A");        
        QtmuMeasurementResult.Display("N/A");                  
        QtmuMeasurementResult.Display("N/A"); 
        QtmuMeasurementResult.Display("N/A");   
        QtmuMeasurementResult.Display("N/A");                      
      break;      
      case DelayMode:
          for (ReferenceChannel = 1; ReferenceChannel <= QTMU_MAX_SIGNAL_INPUTS; ReferenceChannel++) 
          {
              if (qtmu_map[ReferenceChannel-1].slot == slot &&
                  qtmu_map[ReferenceChannel-1].pin  == Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(pin)->ReferenceChannel)
                  break;
                  
          }//for loop
          sprintf(strbuf, "Delay<br>(referenced to <ch_number = %d>)", ReferenceChannel);
          if(Shadow(slot)->Results(pin) != TR_NO_FLOAT && done) 
                QtmuMeasurementResult.Display(" %5.3fns", Shadow(slot)->Results(pin));  
            else        
                QtmuMeasurementResult.Display("N/A");
                      
            if(Shadow(slot)->Mean(pin) != TR_NO_FLOAT && done)
                QtmuMeasurementResult.Display("%5.3fns", Shadow(slot)->Mean(pin)); 
            else        
                QtmuMeasurementResult.Display("N/A");
                   
            if(Shadow(slot)->Min(pin) != TR_NO_FLOAT && done)
                QtmuMeasurementResult.Display("%5.3fns", Shadow(slot)->Min(pin));
            else        
                QtmuMeasurementResult.Display("N/A");
                        
            if(Shadow(slot)->Max(pin) != TR_NO_FLOAT && done)
                QtmuMeasurementResult.Display("%5.3fns", Shadow(slot)->Max(pin));
            else        
                QtmuMeasurementResult.Display("N/A");
               
            if(Shadow(slot)->Stddev(pin) != TR_NO_FLOAT && done)
                QtmuMeasurementResult.Display("%5.3fns", Shadow(slot)->Stddev(pin));
            else        
                QtmuMeasurementResult.Display("N/A");
           
      break;
      case RiseMode:
      case FallMode:          
      case PulseWidthMode:                     
      case TEDMode:
      case PeriodMode:                       
         QtmuMeasurementResult.Display("N/A"); //refpin
        if(Shadow(slot)->Results(pin) != TR_NO_FLOAT && done) 
            QtmuMeasurementResult.Display(" %5.3fns", Shadow(slot)->Results(pin));  
        else        
            QtmuMeasurementResult.Display("N/A");
                      
        if(Shadow(slot)->Mean(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3fns", Shadow(slot)->Mean(pin)); 
        else        
            QtmuMeasurementResult.Display("N/A");
                   
        if(Shadow(slot)->Min(pin) != TR_NO_FLOAT && done)
             QtmuMeasurementResult.Display("%5.3fns", Shadow(slot)->Min(pin));
        else        
            QtmuMeasurementResult.Display("N/A");
                        
        if(Shadow(slot)->Max(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3fns", Shadow(slot)->Max(pin));
         else        
            QtmuMeasurementResult.Display("N/A");
               
        if(Shadow(slot)->Stddev(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3fns", Shadow(slot)->Stddev(pin));
        else        
            QtmuMeasurementResult.Display("N/A");
        break;
     case DutyCycleMode:
          QtmuMeasurementResult.Display("N/A"); //refpin
        if(Shadow(slot)->Results(pin) != TR_NO_FLOAT && done) 
            QtmuMeasurementResult.Display(" %5.3f'%'", Shadow(slot)->Results(pin));  
        else        
            QtmuMeasurementResult.Display("N/A");
                      
        if(Shadow(slot)->Mean(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3f'%'", Shadow(slot)->Mean(pin)); 
        else        
            QtmuMeasurementResult.Display("N/A");
                   
        if(Shadow(slot)->Min(pin) != TR_NO_FLOAT && done)
             QtmuMeasurementResult.Display("%5.3f'%'", Shadow(slot)->Min(pin));
        else        
            QtmuMeasurementResult.Display("N/A");
                        
        if(Shadow(slot)->Max(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3f'%'", Shadow(slot)->Max(pin));
         else        
            QtmuMeasurementResult.Display("N/A");
               
        if(Shadow(slot)->Stddev(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3f'%'", Shadow(slot)->Stddev(pin));
        else        
            QtmuMeasurementResult.Display("N/A");
        break;         

     case FrequencyMode:
          QtmuMeasurementResult.Display("N/A"); //refpin

        if(Shadow(slot)->Results(pin) != TR_NO_FLOAT && done) 
            QtmuMeasurementResult.Display(" %5.3fHz", Shadow(slot)->Results(pin));  
        else        
            QtmuMeasurementResult.Display("N/A");
                      
        if(Shadow(slot)->Mean(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3fHz", Shadow(slot)->Mean(pin)); 
        else        
            QtmuMeasurementResult.Display("N/A");
                   
        if(Shadow(slot)->Min(pin) != TR_NO_FLOAT && done)
             QtmuMeasurementResult.Display("%5.3fHz", Shadow(slot)->Min(pin));
        else        
            QtmuMeasurementResult.Display("N/A");
                        
        if(Shadow(slot)->Max(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3fHz", Shadow(slot)->Max(pin));
         else        
            QtmuMeasurementResult.Display("N/A");
               
        if(Shadow(slot)->Stddev(pin) != TR_NO_FLOAT && done)
            QtmuMeasurementResult.Display("%5.3fHz", Shadow(slot)->Stddev(pin));
        else        
            QtmuMeasurementResult.Display("N/A");
         break;                     
     }//switch
    //QtmuMeasurementResultSetup.Display(strbuf);                                      
    }//if (slot > 0)
  }//for (chan = 1;
  //display measurement result header
  
  return EXTM_PASS;
}

/*	Forward switch information for status page	*/

int extm_switches(char *ap)
{
	int sts = EXTM_PASS;

	/* Implement the function here */

	return sts;
}

