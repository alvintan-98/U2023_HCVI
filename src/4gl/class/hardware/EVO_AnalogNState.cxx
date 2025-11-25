/* *****************************************************************************
    Copyright (C) LTX 1992.  All rights reserved.      

    File: HardwareAnalog.cxx

    Created:  B. Sharma,  Date 5/20/92

    Purpose: Tester specific command routines

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	Jan. 6, 1993 vas Revised call of ev_get_pin_mode() for added parameter
	09/20/00  vas  Revised to call ETICs instead of obsolete RTTSs (SPR LTXunxxxxx)

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/etic/EVe_CurrentPmu.hxx"
#include "include/etic/EVe_Levels.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "rtus_stubs.h"
#include "HWT_Primitives.hxx"
#include "memory.h"


#include "HardwareAnalogNState.hxx"
extern const char * EVH_SPACES;
#define MAX_PINDEF_CHARS(size) ((size>8)?(size-6):2)
#define MAX_PIN_CHARS(size) ((size>8)?size:8)
#define EVh_ROUND_UP(data) (data)

#define NUM_BUFS 30
#define MAX_STR_LENGTH 25
static char buff[NUM_BUFS][MAX_STR_LENGTH];
static int buf_ptr = 0;


/* ***************************************************************************** */
const char *evH_format(const char *fmt_float, const char *fmt_string, float value, float mult = 1.0)
{
TR_DEBUG2(HARDWARE_SUPPORT, BIT_1, FALSE, "index =%g, TR_NO_FLOAT = %g",value, TR_NO_FLOAT);
  const char *msg_local = NULL;
  if (value == TR_NO_FLOAT)
    msg_local = " TR_NO_FLOAT";
  else
    if (value == BAD_FLOAT_NUMBER)
      msg_local = " ------- "; 
  else
    if (value == TR_AUTO_RANGE)
      msg_local = " TR_AUTO_RANGE";
  else
    if (value == EV_MIN_CONSTRAINT)
      msg_local = " MIN_CONSTRAINT";
  else
    if (value == EV_MAX_CONSTRAINT)
      msg_local = " MAX_CONSTRAINT";
  if (msg_local) sprintf( buff[buf_ptr%NUM_BUFS], fmt_string,msg_local); else sprintf( buff[buf_ptr%NUM_BUFS], fmt_float, value*mult);
  return (buff[buf_ptr++%NUM_BUFS]);
}
/* ***************************************************************************** */
EVO_AnalogNState::EVO_AnalogNState()
{
  TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "Enter EVO_AnalogNState()");
  number_of_pins = 0;
  ParallelDisplayMode = FALSE;   // disable mode until optimization routines are done
  /* make a EV_Pgid from a pin group name */
  error_count = evH_GetPinGroup(evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);
  MaxPinNameLen =  evh_MaxPinNameLen(number_of_pins, pin_list_array);
  TR_DEBUG1(HARDWARE_SUPPORT, BIT_1, FALSE, "Exit EVO_AnalogNState(), MaxPinLen= %d",MaxPinNameLen);
}
/* ***************************************************************************** */
EVO_AnalogNState::~EVO_AnalogNState()
{
}
/* ***************************************************************************** */
void EVO_AnalogNState::PMUDisplay()
{
if (error_count) 	return;
//evH_display_data display_data_I[6];
int *pin_list_I = new int[number_of_pins];
float *pmu_value_I = new float[number_of_pins];
float *range_I = new float[number_of_pins];
float *m_range_I = new float[number_of_pins];
float *v_lim_lo = new float[number_of_pins];
float *v_lim_hi = new float[number_of_pins];
int *state_I = new int[number_of_pins];
//display_data_I[0].data_type = evH_FLOAT_DATA; 
//display_data_I[0].data_ptr = pmu_value_I;
//display_data_I[1].data_type = evH_FLOAT_DATA; 
//display_data_I[1].data_ptr = range_I;
//display_data_I[2].data_type = evH_FLOAT_DATA; 
//display_data_I[2].data_ptr = m_range_I;
//display_data_I[3].data_type = evH_FLOAT_DATA; 
//display_data_I[3].data_ptr = v_lim_lo;
//display_data_I[4].data_type = evH_FLOAT_DATA; 
//display_data_I[4].data_ptr = v_lim_hi;
//display_data_I[5].data_type = evH_INT_DATA; 
//display_data_I[5].data_ptr = state_I;

//evH_display_data display_data_V[6];
int *pin_list_V = new int[number_of_pins];
float *pmu_value_V = new float[number_of_pins];
float *range_V = new float[number_of_pins];
float *m_range_V = new float[number_of_pins];
float *clamp_lo = new float[number_of_pins];
float *clamp_hi = new float[number_of_pins];
int *state_V = new int[number_of_pins];
//display_data_V[0].data_type = evH_FLOAT_DATA; 
//display_data_V[0].data_ptr = pmu_value_V;
//display_data_V[1].data_type = evH_FLOAT_DATA; 
//display_data_V[1].data_ptr = range_V;
//display_data_V[2].data_type = evH_FLOAT_DATA; 
//display_data_V[2].data_ptr = m_range_V;
//display_data_V[3].data_type = evH_FLOAT_DATA; 
//display_data_V[3].data_ptr = clamp_lo;
//display_data_V[4].data_type = evH_FLOAT_DATA; 
//display_data_V[4].data_ptr = clamp_hi;
//display_data_V[5].data_type = evH_INT_DATA; 
//display_data_V[5].data_ptr = state_V;

int index_V =0; 
int index_I =0; 
int NumErrors = 0;
int error_val = TR_NO_INT;
int hi_range_sign_mult = 1;
int mode = 0;
ev_multi_float pmu_value = 0.0;
float delay = 0.0;
int site = EV_CURTP->GetDisplayableSite();  /* only one site at a time is selected to be displayed */

  int index = 0;
  for (index = 0; index < number_of_pins; index++)
  {
    mode = 1;
    TR_DEBUG2(HARDWARE_SUPPORT, BIT_1, FALSE, "index =%d, pin_list_array[index] =%d",index,pin_list_array[index]); 
    pin_list_I[index_I] = pin_list_array[index];
    if (mode == 1)  //current force mode
    {
      if (!get_current_pmu(pin_list_I[index_I], pmu_value, range_I[index_I], m_range_I[index_I], 
      v_lim_lo[index_I], v_lim_hi[index_I], (ev_RTLS_on_off &)state_I[index_I], delay))
      {
        fprintf( evH_file, "Error in getting PMU values (current force mode) for Pin :");
        evH_OutputPinNames(index, pin_list_array);
        fprintf( evH_file, "\n");
        NumErrors++;
        break;
      }

       pmu_value_I[index_I] = pmu_value[site];  /* get the PMU force value for the displayed site */

      if (pmu_value_I[index_I] == TR_NO_FLOAT)
        mode = 0;     //must be in voltage force mode
      else
        index_I++;    //valid results
    }
    if (mode == 0)    //voltage force mode
    {
      pin_list_V[index_V] = pin_list_array[index];
      if (!get_voltage_pmu(pin_list_V[index_V], pmu_value, range_V[index_V], m_range_V[index_V], 
      clamp_lo[index_V], clamp_hi[index_V], (ev_RTLS_on_off &)state_V[index_V], delay))
      {
        fprintf( evH_file, "Error in getting PMU values (voltage force mode) for Pin :");
        evH_OutputPinNames(index, pin_list_array);
        fprintf( evH_file, "\n");
        NumErrors++;
        break;
      }

      pmu_value_V[index_V] = pmu_value[site];  /* get the PMU force value for the displayed site */

      index_V++;
    }
  }
  if (NumErrors ==0) 
  {
    // ** add statements to optimize the data collected for display

    PMUDisplayHeader(MaxPinNameLen);
    for (index = 0; index < index_I; index++)
    {
      evH_OutputPinNames(index, pin_list_I, MAX_PIN_CHARS(MaxPinNameLen));
      fprintf(evH_file,"%14s%10s%13s%10s%10s%3s%s\n", EV_NS(evH_format("%12.5fmA","%14s",pmu_value_I[index],1e3)), 
      EV_NS(evH_format("%8.3fmA","%10s",range_I[index],1e3)), 
      EV_NS(evH_format("%12.0fV", "%13s",m_range_I[index])),
      EV_NS(evH_format("%9.5fV","%10s",v_lim_lo[index])), EV_NS(evH_format("%9.5fV","%10s",v_lim_hi[index])), EV_NS(EVH_SPACES),
      EV_NS(evR_get_state(state_I[index])));
//    fprintf(evH_file,"%12.5fmA%8.3fmA%12.0fV%9.5fV%9.5fV%3s%s\n", pmu_value_I[index]*1e3, range_I[index]*1e3,
//    EVh_ROUND_UP(m_range_I[index]), v_lim_lo[index], v_lim_hi[index], EVH_SPACES, evR_get_state(state_I[index]));

    }
    for (index = 0; index < index_V; index++)
    {
      evH_OutputPinNames(index, pin_list_V, MAX_PIN_CHARS(MaxPinNameLen));
      fprintf(evH_file,"%13s%9s%14s%11s%11s%3s%s\n", 
      EV_NS(evH_format("%12.4fV", "%13s",pmu_value_V[index])),  EV_NS(evH_format("%8.0fV","%9s",range_V[index])),
      EV_NS(evH_format("%12.3fmA","14s",m_range_V[index],1e3)),  EV_NS(evH_format("%9.0fmA","%11s",clamp_lo[index],1e3)), EV_NS(evH_format("%9.0fmA","%11s",clamp_hi[index],1e3)), 
      EV_NS(EVH_SPACES), EV_NS(evR_get_state(state_V[index])));
//    fprintf(evH_file,"%12.4fV%8.0fV%12.3fmA%9.0fmA%9.0fmA%3s%s\n", pmu_value_V[index], EVh_ROUND_UP(range_V[index]), 
//    m_range_V[index]*1e3, EVh_ROUND_UP(clamp_hi[index]*hi_range_sign_mult*(1e3)), EVh_ROUND_UP(clamp_lo[index]*1e3),
//    EVH_SPACES, evR_get_state(state_V[index]));
    }
  }
delete []pin_list_I;
delete []pmu_value_I;
delete []range_I;
delete []m_range_I;
delete []v_lim_lo;
delete []v_lim_hi;
delete []state_I;
delete []pin_list_V;
delete []pmu_value_V;
delete []range_V; 
delete []m_range_V;
delete []clamp_lo;
delete []clamp_hi;
delete []state_V;
}
/* ***************************************************************************** */
void EVO_AnalogNState::PMUDisplayHeader(int PinDefLen)
{
  evH_OutputSpacesNText(0, "pin-def", MAX_PINDEF_CHARS(PinDefLen));
  fprintf(evH_file,"  PMU value%2sforce range%2smeas range%3slo-limit%2shi-limit%2sstate\n", 
  EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES));
}
/* ***************************************************************************** */

void EVO_AnalogNState::PSDisplay()
{
  if (error_count) 	return;

  int site = EV_CURTP->GetDisplayableSite();  /* only one site at a time is selected to be displayed */
  ev_multi_float vcc = 0.0;
  float delay = 0.0;

  if (ParallelDisplayMode)
  {
    if (!get_voltage_ps(Pin_Group, vcc, evH_d[4].fv, evH_d[5].fv, (ev_RTLS_on_off &)evH_d[6].iv, delay))
    {
      fprintf( evH_file, "Error in getting PS values\n\n");
      return;
    }

    evH_d[3].fv = vcc[site];  /* get the displayed site's voltage value */

    if ((evH_d[3].fv == TR_MULTI_FLOAT) || (evH_d[4].fv == TR_MULTI_FLOAT) || (evH_d[5].fv == TR_MULTI_FLOAT) ||
      (evH_d[6].fv == TR_MULTI_INT)) ParallelDisplayMode = FALSE;
  }
  if (!ParallelDisplayMode)
  {
    //evH_display_data display_data[4];
    int *pin_list = new int[number_of_pins];
    float *ps_value = new float[number_of_pins];
    float *measure_range = new float[number_of_pins];
    float *i_clamp = new float[number_of_pins];
    int *state = new int[number_of_pins];

    //display_data[0].data_type = evH_FLOAT_DATA; 
    //display_data[0].data_ptr = ps_value;
    //display_data[1].data_type = evH_FLOAT_DATA; 
    //display_data[1].data_ptr = measure_range;
    //display_data[2].data_type = evH_FLOAT_DATA; 
    //display_data[2].data_ptr = i_clamp;
    //display_data[3].data_type = evH_INT_DATA; 
    //display_data[3].data_ptr = state;
    int NumErrors =0; 
    
    int index = 0;
    for (index = 0; index < number_of_pins; index++)
    {  
      TR_DEBUG2(HARDWARE_SUPPORT, BIT_1, FALSE, "index =%d, pin_list_array[index] =%d",index,pin_list_array[index]); 
      if (!get_voltage_ps(pin_list_array[index], vcc, measure_range[index], i_clamp[index],
			 (ev_RTLS_on_off &)state[index], delay))
      {
        fprintf( evH_file, "Error in getting PS values for Pin :");
        evH_OutputPinNames(index, pin_list_array);
        fprintf( evH_file, "\n");
        NumErrors++;
        break;
      }
      ps_value[index] = vcc[site];
    }
    // ** add statements to optimize the data collected for display

    if (NumErrors ==0) 
    {
      PSDisplayHeader(MaxPinNameLen);
      for (index = 0; index < number_of_pins; index++)
      {
        evH_OutputPinNames(index, pin_list_array, MAX_PIN_CHARS(MaxPinNameLen));
        fprintf(evH_file,"%13s%13s%15s%8s%s\n", EV_NS(evH_format("%12.3fV","%13s",ps_value[index])), 
        EV_NS(evH_format("%11.4fmA","%13s",measure_range[index],1e3)), EV_NS(evH_format("%14.3fA","%15s",i_clamp[index])), EV_NS(EVH_SPACES), EV_NS(evR_get_state(state[index])));
//        fprintf(evH_file,"%12.3fV%11.4fmA%14.3fA%8s%s\n", ps_value[index], measure_range[index]*1e3, i_clamp[index], EVH_SPACES, evR_get_state(state[index]));
      }
    }
    delete []pin_list;
    delete []ps_value;
    delete []measure_range;
    delete []i_clamp;
    delete []state;
  } 
  else
  {
    int pin_group_len = strlen(evH_db_com.tokens[1]); 
    PSDisplayHeader(pin_group_len);
    evH_OutputSpacesNText(0,evH_db_com.tokens[1], 1);
    fprintf(evH_file,"%10.5fV%11.5fmA%14.5fmA%8s%s\n",  evH_d[3].fv, evH_d[4].fv*1e3, 
    evH_d[5].fv*1e3, EV_NS(EVH_SPACES), EV_NS(evR_get_state(evH_d[6].iv)));
  }
}
/* ***************************************************************************** */
void EVO_AnalogNState::PSDisplayHeader(int PinDefLen)
{
    evH_OutputSpacesNText(0, "pin-def", MAX_PINDEF_CHARS(PinDefLen));
    fprintf(evH_file,"   PS value%2smeasure range%3scurrent clamp%6sstate\n", EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES));
}
/* ***************************************************************************** */
void EVO_AnalogNState::LevelsDisplay()
{
  TR_DEBUG1(HARDWARE_SUPPORT, BIT_1, FALSE, "Enter AnalogNState, MaxPinLen= %d",MaxPinNameLen);
  if (error_count) 	return;

  if (ParallelDisplayMode)
  {
    if (!get_levels(Pin_Group, evH_d[3].fv, evH_d[6].fv, evH_d[7].fv, evH_d[4].fv, evH_d[5].fv,
     evH_d[8].fv, evH_d[9].fv, evH_d[10].fv, evH_d[11].fv, evH_d[12].fv, evH_d[13].fv))
    {
      fprintf( evH_file, "Error in getting levels values\n\n");
      return;
    }

  if ((evH_d[3].fv == TR_MULTI_FLOAT) || (evH_d[4].fv == TR_MULTI_FLOAT) || (evH_d[5].fv == TR_MULTI_FLOAT) ||
    (evH_d[6].fv == TR_MULTI_FLOAT) || (evH_d[7].fv == TR_MULTI_FLOAT) || (evH_d[8].fv == TR_MULTI_FLOAT) || (evH_d[9].fv == TR_MULTI_FLOAT) || (evH_d[10].fv == TR_MULTI_FLOAT)
    || (evH_d[11].fv == TR_MULTI_FLOAT) || (evH_d[12].fv == TR_MULTI_FLOAT)
    || (evH_d[13].fv == TR_MULTI_FLOAT)) ParallelDisplayMode = FALSE; 
  }
  if (!ParallelDisplayMode)
  {
    //evH_display_data display_data[11];
    int *pin_list = new int[number_of_pins];
    float *vil = new float[number_of_pins];
    float *vih = new float[number_of_pins];
    float *vol = new float[number_of_pins];
    float *voh = new float[number_of_pins];
    float *ioh = new float[number_of_pins];
    float *ioh_range = new float[number_of_pins];
    float *iol = new float[number_of_pins];
    float *iol_range = new float[number_of_pins];
    float *vref = new float[number_of_pins];
    float *cll = new float[number_of_pins];
    float *clh = new float[number_of_pins];

    //display_data[0].data_ptr = vil;
    //display_data[0].data_type= evH_FLOAT_DATA;
    //display_data[1].data_ptr = vih;
    //display_data[1].data_type= evH_FLOAT_DATA;
    //display_data[2].data_ptr = vol;
    //display_data[2].data_type= evH_FLOAT_DATA;
    //display_data[3].data_ptr = voh;
    //display_data[3].data_type= evH_FLOAT_DATA;
    //display_data[4].data_ptr = ioh;
    //display_data[4].data_type= evH_FLOAT_DATA;
    //display_data[5].data_ptr = ioh_range;
    //display_data[5].data_type= evH_FLOAT_DATA;
    //display_data[6].data_ptr = iol;
    //display_data[6].data_type= evH_FLOAT_DATA;
    //display_data[7].data_ptr = iol_range;
    //display_data[7].data_type= evH_FLOAT_DATA;
    //display_data[8].data_ptr = vref;
    //display_data[8].data_type= evH_FLOAT_DATA;
    //display_data[9].data_ptr = cll;
    //display_data[9].data_type= evH_FLOAT_DATA;
    //display_data[10].data_ptr = clh;
    //display_data[10].data_type= evH_FLOAT_DATA;
    int NumErrors =0; 
    
    int index = 0;
    for (index = 0; index < number_of_pins; index++)
    {
      TR_DEBUG2(HARDWARE_SUPPORT, BIT_1, FALSE, "index =%d, pin_list_array[index] =%d",index,pin_list_array[index]); 
      if (!get_levels(pin_list_array[index], vil[index], vih[index], vol[index], voh[index],
		     iol[index], iol_range[index], ioh[index], ioh_range[index], vref[index],
		     cll[index],  clh[index]))
      {
        fprintf( evH_file, "Error in getting levels for Pin :");
        evH_OutputPinNames(index, pin_list_array);
        fprintf( evH_file, "\n");
        NumErrors++;
        break;
      }
    }
    if (NumErrors ==0) 
    {
      // ** add statements to optimize the data collected for display
      LevelsDisplayHeader(MaxPinNameLen);
      for (index = 0; index < number_of_pins; index++)
      {
        evH_OutputPinNames(index, pin_list_array, MAX_PIN_CHARS(MaxPinNameLen));


	if(evC_VX5_TESTER){
	    fprintf(evH_file,"%9s%9s%9s%9s%9s%9s%9s\n", 
		    EV_NS(evH_format("%8.4fV","%9s",vil[index])), EV_NS(evH_format("%8.4fV","%9s",vih[index])),
		    EV_NS(evH_format("%8.4fV","%9s",vol[index])), EV_NS(evH_format("%8.4fV","%9s",voh[index])),
		    EV_NS(evH_format("%8.4fV","%9s",vref[index])),
		    EV_NS(evH_format("%8.4fV","%9s",cll[index])), EV_NS(evH_format("%8.4fV","%9s",clh[index])));
	}
	else{	
	    fprintf(evH_file,"%9s%9s%9s%9s%12s @%4s%12s @%4s%9s%9s%9s\n", 
		    EV_NS(evH_format("%8.4fV","%9s",vil[index])), EV_NS(evH_format("%8.4fV","%9s",vih[index])),
		    EV_NS(evH_format("%8.4fV","%9s",vol[index])), EV_NS(evH_format("%8.4fV","%9s",voh[index])),
		    EV_NS(evH_format("%10.4fmA","%12s",ioh[index],1.E3)),
		    EV_NS(evH_format("%2.0fmA","%4s",ioh_range[index],1.E3)),
		    EV_NS(evH_format("%10.4fmA","%12s",iol[index],1.E3)),
		    EV_NS(evH_format("%2.0fmA","%4s",iol_range[index],1.E3)),
		    EV_NS(evH_format("%8.4fV","%9s",vref[index])),
		    EV_NS(evH_format("%8.4fV","%9s",cll[index])), EV_NS(evH_format("%8.4fV","%9s",clh[index])));
	}
      }
    }
    delete []pin_list;
    delete []vil;
    delete []vih;
    delete []vol;
    delete []voh;
    delete []iol;
    delete []iol_range;
    delete []ioh;
    delete []ioh_range; 
    delete []vref;
    delete []cll;
    delete []clh;
  } 
  else
  {
    int pin_group_len = strlen(evH_db_com.tokens[1]); 
    LevelsDisplayHeader(pin_group_len);
    evH_OutputSpacesNText(0,evH_db_com.tokens[1], 1);
    fprintf(evH_file,"%9s%9s%9s%9s%12s @%4s%12s @%4s%9s%9s%9s\n", 
	EV_NS(evH_format("%8.4fV","%9s",evH_d[3].fv)), EV_NS(evH_format("%8.4fV","%9s",evH_d[4].fv)),
    EV_NS(evH_format("%8.4fV","%9s",evH_d[5].fv)), EV_NS(evH_format("%8.4fV","%9s",evH_d[6].fv)),
    EV_NS(evH_format("%10.4fmA","%12s",evH_d[7].fv,1.E3)),
	EV_NS(evH_format("%2.0fmA","%4s",evH_d[8].fv,1.E3)),
    EV_NS(evH_format("%10.4fmA","%12s",evH_d[9].fv,1.E3)),
    EV_NS(evH_format("%2.0fmA","%4s",evH_d[10].fv,1.E3)),
    EV_NS(evH_format("%8.4fV","%9s",evH_d[11].fv)),
	EV_NS(evH_format("%8.4fV","%9s",evH_d[12].fv)), EV_NS(evH_format("%8.4fV","%9s",evH_d[13].fv)));
  }
TR_DEBUG1(HARDWARE_SUPPORT, BIT_1, FALSE, "Exit AnalogNState(), MaxPinLen= %d",MaxPinNameLen);
}
/* ***************************************************************************** */
void EVO_AnalogNState::LevelsDisplayHeader(int PinDefLen)
{
  evH_OutputSpacesNText(0, "pin-def", MAX_PINDEF_CHARS(PinDefLen));

  if(evC_VX5_TESTER)
      fprintf(evH_file,"%2svil%6svih%6svol%6svoh%6sVterm  clamp-lo clamp-hi\n", EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES));
  else
      fprintf(evH_file,"%2svil%6svih%6svol%6svoh%9sIoh%15sIol%11sVref  clamp-lo clamp-hi\n", EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES));
}

/* ***************************************************************************** */
 
