/* *****************************************************************************
    Copyright (C) LTX 1992.  All rights reserved.      

    File:     FX1_EVO_AnalogNState.cxx

    Created:  Rajshri Kumar

    Purpose: Tester specific command routines

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
           12-16-02 vas Revised pins expansion to 2048 pins.(SPR LTXun23525)


   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include "include/rtts_stubs.h"
#include "include/etic/EVe_PinMode.hxx"
#include "include/etic/EVe_CBits.hxx"
#include "rtus_stubs.h"
#include "HWT_Primitives.hxx"
#include "memory.h"


#include "../HardwareAnalogNState.hxx"
#include <FX1_tester_specific.hxx>
extern const char * EVH_SPACES;
#define MAX_PINDEF_CHARS(size) ((size>8)?(size-6):2)
#define MAX_PIN_CHARS(size) ((size>8)?size:8)

/* ***************************************************************************** */
void EVO_AnalogNState::StateDisplay()
{
  const int DCL1_RELAY = 0;
  const int PMU1_RELAY = 1;
  const int PPMU1_RELAY = 2;
  const int CAL2_RELAY = 3;     // BUS relay
  const int MEAS1_RELAY = 4;
  const int PE1_RELAY = 5;
  const int DUT_RELAY = 6;
  const int ATTEON_RELAY = 7;
  const int ATTEBP_RELAY = 8;
  const int ABUS1_RELAY = 9;
  const int ABUS3_RELAY = 10;
  const int NUM_OF_RELAY = 11;
  
  const int SCLK = 0;  
  const int NUM_OF_DRIVE =1;
  
  const int COMP_DIFF   = 0;
  const int NUM_OF_COMP  = 1;

  const int CBIT = 0;
  const int MUX_MODE =  1;
  const int NUM_OTHER_STATES = 2;


  if (error_count) 	return;
  int error_val = TR_NO_INT;
  int *pin_list = new int[number_of_pins];
  CBitValue *cbit_data = new CBitValue[number_of_pins];
  
  char  **relay_data = new char*[number_of_pins];
  int count = 0;
  for ( count = 0; count <number_of_pins; count++) relay_data[count] = new char[2*NUM_OF_RELAY];
  char **other_drive_data = new char*[number_of_pins];
  for ( count = 0; count <number_of_pins; count++) other_drive_data[count] = new char[2*NUM_OF_DRIVE];
  char **other_comp_data = new char*[number_of_pins];
  for (count = 0; count <number_of_pins; count++) other_comp_data[count] = new char[2*NUM_OF_COMP];	
  char **other_state_data  = new char*[number_of_pins];
  for (count = 0; count <number_of_pins; count++) other_state_data[count] = new char[2*NUM_OTHER_STATES];
  
  ev_RTLS_strobe_mode *strobe_mode = new ev_RTLS_strobe_mode[number_of_pins];
  ev_RTLS_driver_state *driver_state_HL = new ev_RTLS_driver_state[number_of_pins];
  ev_RTLS_driver_state *driver_state_IO = new ev_RTLS_driver_state[number_of_pins];
  ev_RTLS_load_state *load_state = new ev_RTLS_load_state[number_of_pins];
  int site = EV_CURTP->GetDisplayableSite();  /* only one site at a time is selected to be displayed */
  int index = 0;
  for ( index = 0; index < number_of_pins; index++)
  {   
      int t_pin = (EV_CURTP->GetPinLog(pin_list_array[index], site)) ;
      relay_data[index][0] = '\0';
      relay_data[index] = strcpy(relay_data[index],". . . .           . ."); 
      other_drive_data[index][0] = '\0';
      other_drive_data[index] = strcpy(other_drive_data[index]," -");
      other_comp_data[index] =  strcpy(other_comp_data[index],"-");
      other_state_data[index] = strcpy(other_state_data[index],". .");	
      TR_DEBUG2(HARDWARE_SUPPORT, BIT_1, FALSE, "index =%d, pin_list_array[index] =%d",index,pin_list_array[index]); 
      cbit_data[index] = -1;

      if ((pin_list_array[index] >= 0) && (pin_list_array[index] < MAX_PINS))
      {
	  int32 pin_log = EV_CURTP->GetPinLog(pin_list_array[index]);
	  if ((pin_log >= FIRST_CBIT) && (pin_log <= LAST_CBIT)) 
	  {
	      cbit_data[index] = get_cbits ((EV_Pgid &)pin_list_array[index]);
	      other_state_data[index][CBIT] = (char)(int ('0')+cbit_data[index]);
	  }
	  else if (pin_log >= EV_NUM_LOGIC_PINS) cbit_data[index] = -2;
      }
      TR_DEBUG1(HARDWARE_SUPPORT, BIT_1, FALSE, "cbit_data[index] =%d", (int)cbit_data[index]); 
      if (cbit_data[index]==-1)
      {
	   //Drive Mode Control

	  int rdata     = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), TGMODE, pin_list_array[index], &error_val);
	  int readmux  = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), PSTMUX, pin_list_array[index], &error_val);
	  int sclk_data = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), VXSCMD, pin_list_array[index], &error_val);
	  int compdiff_data     = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), DCLCR, pin_list_array[index], &error_val);

	//     int drive_mode_control_data = rdata & 0xF;
	int rpstmux = readmux >> 28;
	if((rdata >>20) & 0x7)
	  { 
	    if (rpstmux&0x1) other_state_data[index][MUX_MODE*2] = 'Q'; 
	    else other_state_data[index][MUX_MODE*2] = 'D' ;
	  }	  
	if ((sclk_data >> ((t_pin % 4) * 2)) & 0x1) other_drive_data[index][SCLK*2] = 'X';
	//     Comparator Mode Control
	if((compdiff_data >>16) & 0x1)    other_comp_data[index][COMP_DIFF*2] = 'X';

	  // For getting relay on Pins
	  int perly_data = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), PERLY , pin_list_array[index], &error_val);
	  int pecal_data = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), PECAL , pin_list_array[index], &error_val);
	  if (perly_data & EVr_DUT_RELAY_MASK)       relay_data[index][DCL1_RELAY*2] = 'X';
	  if (pecal_data & EVr_PMU_RELAY_MASK )      relay_data[index][PMU1_RELAY*2] = 'X';
	  if (perly_data & EVr_PPMU_RELAY_MASK )     relay_data[index][PPMU1_RELAY*2] = 'X';
	  if (pecal_data & EVr_ABUS1_RELAY_MASK )    relay_data[index][ABUS1_RELAY*2] = 'X';
	  if (pecal_data & EVr_ABUS3_RELAY_MASK )    relay_data[index][ABUS3_RELAY*2] = 'X';

	  EV_Pgid pg(pin_list_array[index]);
	  if (EV_CURTP -> HasPinAttr (pg, evAttr_PECHV) == TRUE) {
	      if (perly_data & EVr_HVPE_RELAY_MSK)       relay_data[index][PE1_RELAY*2]    = 'X';   else relay_data[index][PE1_RELAY*2]    = '.';
	      if (perly_data & EVr_HVCAL_RELAY_MSK)      relay_data[index][CAL2_RELAY*2]   = 'X';   else relay_data[index][CAL2_RELAY*2]   = '.';
	      if (perly_data & EVr_ATTN_ENABLE_MSK )     relay_data[index][ATTEON_RELAY*2] = 'X';   else relay_data[index][ATTEON_RELAY*2] = '.';
	      if (perly_data & EVr_ATTN_BP_MSK )         relay_data[index][ATTEBP_RELAY*2] = 'X';   else relay_data[index][ATTEBP_RELAY*2] = '.';
	      if (perly_data & EVr_FXHV_DUT_RELAY_MASK)  relay_data[index][DUT_RELAY*2]    = 'X';   else relay_data[index][DUT_RELAY*2]    = '.';
	  }
	  else {
	      if (perly_data & EVr_CAL_RELAY_MASK )      relay_data[index][CAL2_RELAY*2]  = 'X';  else relay_data[index][CAL2_RELAY*2]   = '.';
	      if (perly_data & EVr_MEAS_RELAY_MASK )     relay_data[index][MEAS1_RELAY*2] = 'X';  else relay_data[index][MEAS1_RELAY*2] = '.';
	  }

	  TR_DEBUG4(HARDWARE_SUPPORT, BIT_1, FALSE, "relay_data[index] =%d,other_drive_data[index]: %s,other_comp_data[index]: %s, other_state_data : %s",
		    relay_data[index],other_drive_data[index], other_comp_data[index], other_state_data[index]); 
	 
	  get_pin_mode(pin_list_array[index], strobe_mode[index],driver_state_HL[index],driver_state_IO[index],load_state[index]);
      }
  }

  // ** add statements to optimize the data collected for display
  fprintf(evH_file,"MUX mode column: Q = Quad Channel  D =  Dual Channel \n");
  fprintf(evH_file,"'.' Relay open; 'X' Relay closed; ' ' (Space)Relay not applicable to pin; \n");
  StateDisplayHeader(MaxPinNameLen);
  for (index = 0; index < number_of_pins; index++)
  {
      const char *strobe_mode_string = evR_get_strobe_mode(strobe_mode[index]);  
      if (strncmp("EV_STROBE_",strobe_mode_string,10)==0) strobe_mode_string+=10;
    
      const char *driver_state_string_HL = evR_get_driver_state(driver_state_HL[index]);
      if (strncmp("EV_DRIVE_",driver_state_string_HL,9)==0) driver_state_string_HL+=9;
    
      const char *driver_state_string_IO = evR_get_driver_state(driver_state_IO[index]);
      if (strncmp("EV_DRIVE_",driver_state_string_IO,9)==0) driver_state_string_IO+=9;
    
      const char *load_state_string =  evR_get_load_state(load_state[index]); 
      if (strncmp("EV_LOAD_",load_state_string,8)==0) load_state_string+=8;

      int read_data     = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), DCLCR, pin_list_array[index], &error_val);
      char Vtt_string[10];
      char Hvtt_string[10];
      if (( read_data >> 24) &0x1)
      {
	  strcpy(Hvtt_string,"NORM");
	  strcpy(Vtt_string,"OFF");
      }
      else 
      {
	  strcpy(Hvtt_string,"OFF");
	  if (( read_data >> 7) &0x1) 
	      strcpy(Vtt_string,"NORM"); 
	  else 
	      strcpy(Vtt_string,"OFF");
      }

      evH_OutputPinNames(index, pin_list_array, MAX_PIN_CHARS(MaxPinNameLen));	
      switch (cbit_data[index])
      {
      case -2:               // not a cbit nor a tester pin
      case 0:               // cbit
      case 1:               // cbit
	  TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "NOT A TESTER PIN OR A CBIT"); 
	  fprintf(evH_file,"   . . . . . . .  . . . . .  . . . . . . .  %s\n", EV_NS(other_state_data[index]));

	  break;
      default:
	  TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "IS A TESTER PIN");
	  fprintf(evH_file,"%3s%s%2s%s%s%s%s%s%2s%s%s%2s%s%s", EV_NS(EVH_SPACES),
		  EV_NS(relay_data[index]),EV_NS(EVH_SPACES),EV_NS(other_drive_data[index]), 
		  EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES), EV_NS(other_comp_data[index]), EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),other_state_data[index],EV_NS(EVH_SPACES),EV_NS(EVH_SPACES),EV_NS(EVH_SPACES));
	  evH_OutputSpacesNText(0,strobe_mode_string,8-strlen(strobe_mode_string)); 
	  evH_OutputSpacesNText(0,driver_state_string_HL,11-strlen(driver_state_string_HL)); 
	  evH_OutputSpacesNText(0,driver_state_string_IO,10-strlen(driver_state_string_IO)); 
	  evH_OutputSpacesNText(0,load_state_string,7-strlen(load_state_string));
	  evH_OutputSpacesNText(0,Vtt_string,5-strlen(Vtt_string));
	  evH_OutputSpacesNText(0,Hvtt_string,5-strlen(Hvtt_string));
	  fprintf(evH_file,"%5s%s", EV_NS(EVH_SPACES),evH_OutputHWTypeNames(index, pin_list_array));	
	  fprintf(evH_file,"\n");
      }
  }  
  delete [] pin_list;pin_list = NULL;
  delete [] cbit_data;cbit_data = NULL;
  delete [] driver_state_HL;driver_state_HL = NULL;
  delete [] strobe_mode;strobe_mode = NULL;
  delete[] driver_state_IO ;driver_state_IO = NULL;
  delete []load_state;load_state = NULL;
  for (count =0; count <number_of_pins; count++) delete [] relay_data[count];
  delete [] relay_data; relay_data = NULL;
  for (count = 0; count <number_of_pins; count++) delete [] other_state_data[count];
  delete [] other_state_data;other_state_data = NULL;
  for (count = 0; count <number_of_pins; count++) delete [] other_drive_data[count];
  delete [] other_drive_data;other_drive_data = NULL;
  for (count = 0; count <number_of_pins; count++) delete []  other_comp_data[count];
  delete []  other_comp_data;other_comp_data = NULL;
}
/* ***************************************************************************** */
void EVO_AnalogNState::StateDisplayHeader(int PinDefLen)
{
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file,"       - Relays-        Drive  Comp  Other  \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file,"                                            \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file,"               O O A A                      \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file,"     P   M     V V B B   S      D    C      \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file," D P P B E   D P P U U   C      I    B M    \n");
  evH_OutputSpacesNText(0, "pin-def", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file," C M M U A P U O B S S   L      F    I U      --------------------- Pin Mode -------------------- \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file," L U U S S E T N P 1 3   K      F    T X      Strobe   Driver HL   Driver IO   Load    VTT   HVTT      X-Series  \n\n");
}

/* ***************************************************************************** */
