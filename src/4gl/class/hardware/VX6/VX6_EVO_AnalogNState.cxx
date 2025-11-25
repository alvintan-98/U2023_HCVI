/* *****************************************************************************
    Copyright (C) LTX 1992.  All rights reserved.      

    File:     VX6_EVO_AnalogNState.cxx 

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
#include "tester_config.h"
#include "tr_error_codes.h"
#include "rtls_stubs.h"
#include "rtus_stubs.h"
#include "rtts_stubs.h"
#include "primitives.h"
#include "TestProg.hxx"
#include "Device.hxx"
#include "rtm.hxx"
#include "HWT_Primitives.hxx"
#include "memory.h"
#include "utility_macros.h"
#include "PatFileStructs.h"
#include "pattern_load.h"
#include "symtab.hxx"

#include <etic/EVe_Connect.hxx>
#include <etic/EVe_CBits.hxx>
#include <etic/EVe_Levels.hxx>
#include <etic/EVe_CurrentPmu.hxx>
#include <etic/EVe_PinMode.hxx>
#include <etic/EVe_VoltagePmu.hxx>
#include <etic/EVe_VoltagePs.hxx>

#include "../HardwareAnalogNState.hxx"
#include <VX6_tester_specific.hxx>
extern const char * EVH_SPACES;
#define MAX_PINDEF_CHARS(size) ((size>8)?(size-6):2)
#define MAX_PIN_CHARS(size) ((size>8)?size:8)

/* ***************************************************************************** */
void EVO_AnalogNState::StateDisplay()
{
  const int DCL1_RELAY = 0;
  const int PMU1_RELAY = 1;
  const int PPMU1_RELAY = 2;
  const int CAL2_RELAY = 3;
  const int MEAS1_RELAY = 4;
  const int AUX1_RELAY  = 5;
  const int KELVIN1_RELAY = 6;
  const int NUM_OF_RELAY = 7;
  
  const int DRIVE_MUX    = 0;
  const int LV           = 1;
  const int DRIVE_RECLK  = 2;
  const int DRIVE_SOURCE = 3;
  const int INVERT       = 4;
  const int NUM_OF_DRIVE   = 5;

  const int COMP_MUX    = 0;
  const int DIFF        = 1;
  const int COMP_SS     = 2;
  const int COMP_RECLK  = 3;
  const int COMP_SOURCE = 4;
  const int SWAP        = 5;
  const int ZRTD        = 6;
  const int NUM_OF_COMP  = 7;

  const int CBIT = 0;
  const int SCLK = 1;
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
      relay_data[index] = strcpy(relay_data[index],". . . . . . ."); 
      other_drive_data[index][0] = '\0';
      other_drive_data[index] = strcpy(other_drive_data[index],"- - - - -");
      other_comp_data[index] =  strcpy(other_comp_data[index],"- - - - - - -");
      other_state_data[index] = strcpy(other_state_data[index],". -");	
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
	  int  rdata = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), PEDIFF, pin_list_array[index], &error_val);
	  int drive_mode_control_data = rdata & 0xF;
	  switch(drive_mode_control_data){
	  case 2:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      if(!(t_pin%2))
		  other_drive_data[index][DRIVE_SOURCE*2] = 'X';
	      break;
	  case 3:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      if(t_pin%2)
		  other_drive_data[index][DRIVE_SOURCE*2] = 'X';
	      break;
	  case 4:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      other_drive_data[index][DRIVE_RECLK*2] = 'X';
	      if(!(t_pin%2))
		  other_drive_data[index][DRIVE_SOURCE*2] = 'X';
	      break;
	  case 5:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      other_drive_data[index][DRIVE_RECLK*2] = 'X';
	      if(t_pin%2)
		  other_drive_data[index][DRIVE_SOURCE*2] = 'X';
	      break;
	  case 6:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      other_drive_data[index][DRIVE_RECLK*2] = 'X';
	      break;
	  case 8:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      other_drive_data[index][LV*2] = 'X';
	      if(!(t_pin%2))
		  other_drive_data[index][DRIVE_SOURCE*2] = 'X';
	      break;
	  case 9:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      other_drive_data[index][LV*2] = 'X';
	      if(t_pin%2)
		  other_drive_data[index][DRIVE_SOURCE*2] = 'X';
	      break;
	  case 12:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      other_drive_data[index][LV*2] = 'X';
	      other_drive_data[index][DRIVE_RECLK*2] = 'X';
	      if(!(t_pin%2))
		  other_drive_data[index][DRIVE_SOURCE*2] = 'X';
	      break;
	  case 13:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      other_drive_data[index][LV*2] = 'X';
	      other_drive_data[index][DRIVE_RECLK*2] = 'X';
	      if(t_pin%2)
		  other_drive_data[index][DRIVE_SOURCE*2] = 'X';
	      break;
	  case 14:
	      other_drive_data[index][DRIVE_MUX*2] = 'X';
	      other_drive_data[index][LV*2] = 'X';
	      other_drive_data[index][DRIVE_RECLK*2] = 'X';
	      break;
	  }

	  if (evC_VX5_TESTER) {

	      // Driver Low Voltage Mode
	      int  pemode_data = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), PEMODE, pin_list_array[index], &error_val);
	      other_drive_data[index][LV*2] = (pemode_data & 0x40000) ? 'X' : '-';

	      //Comparator Source Sync Mode
	      int comparator_ss_data = (rdata>>16) & 0x3;
	      switch(comparator_ss_data){
	      case 2:
		  other_comp_data[index][COMP_SS*2] = 'S'; // SDR Source Sync
		  break;
	      case 3:
		  other_comp_data[index][COMP_SS*2] = 'D'; // DDR Source Sync
		  break;
	      }
	  }

	  //Invert Data Control
	  int invert_data = (rdata>>5) & 0x3;
	  switch(invert_data){
	  case 1:
	      if(!(t_pin%2))    
		  other_drive_data[index][INVERT*2] = 'X';
	      break;
	  case 2:
	      if(t_pin%2)
		  other_drive_data[index][INVERT*2] = 'X'; 
	      break;
	  case 3:
	      other_drive_data[index][INVERT*2] = 'X';
	      break;
	  }
	  //Comparator Reclock Mode
	  int comparator_rclk_data = (rdata>>13) & 0x3;
	  switch(comparator_rclk_data){
	  case 1:
	      if(!(t_pin%2))   
		  other_comp_data[index][COMP_RECLK*2] = 'X';
	      break;
	  case 2:
	      if(t_pin%2)
		  other_comp_data[index][COMP_RECLK*2] = 'X';
	      break;
	  case 3:
	      other_comp_data[index][COMP_RECLK*2] = 'X';
	      break;
	  }
	  //Comparator Mode Control
	  int comparator_mode_data = (rdata>>8) & 0xF;
	  switch(comparator_mode_data){
	  case 4:
	      other_comp_data[index][DIFF*2] = 'X';
	      break;
	  case 5:
	      if(!(t_pin%2))  
	      other_comp_data[index][ZRTD*2] = 'X';
	      break;
	  case 6:
	      if(t_pin%2) 
		  other_comp_data[index][ZRTD*2] = 'X';
	      break;
	  case 7:
	      other_comp_data[index][ZRTD*2] = 'X';
	      break;
	  case 9:
	      other_comp_data[index][COMP_MUX*2] = 'X';
	      if(!(t_pin%2))
		  other_comp_data[index][COMP_SOURCE*2] = 'X';
	      break;
	  case 10:
	      other_comp_data[index][COMP_MUX*2] = 'X';
	      if(t_pin%2)
		  other_comp_data[index][COMP_SOURCE*2] = 'X';
	      break;
	  case 11:
	      other_comp_data[index][SWAP*2] = 'X';
	      break;
	  case 13:
	      other_comp_data[index][ZRTD*2] = 'X';
	      other_comp_data[index][COMP_MUX*2] = 'X';
	      if(!(t_pin%2))  
		  other_comp_data[index][COMP_SOURCE*2] = 'X'; 
	      break;
	  case 14:
	      other_comp_data[index][ZRTD*2] = 'X';
	      other_comp_data[index][COMP_MUX*2] = 'X';
	      if(t_pin%2)
		  other_comp_data[index][COMP_SOURCE*2] = 'X';
	      break;
	  case 15:
	      other_comp_data[index][ZRTD*2] = 'X';
	      other_comp_data[index][SWAP*2] = 'X';
	      break;
	  }
	  // For getting relay on Pins
	  int perly_data = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), PERLY , pin_list_array[index], &error_val);
	  int pecal_data = tr_read_int(ev_PG_GetTPAs(pin_list_array[index]), PECAL , pin_list_array[index], &error_val);
	  if (perly_data & EVr_DCL_RELAY_MASK ) relay_data[index][DCL1_RELAY*2] = 'X';
	  if ((pecal_data & EVr_MEAS_KELVIN_MASK ) && (pecal_data & EVr_DP_MTX_RELAY_MASK)) 
	      relay_data[index][PMU1_RELAY*2] = 'X';
	  if (perly_data & EVr_PPMU_RELAY_MASK ) relay_data[index][PPMU1_RELAY*2] = 'X';
	  if (perly_data & EVr_CAL_RELAY_MASK ) relay_data[index][CAL2_RELAY*2] = 'X';
	  if (perly_data & EVr_MEAS_RELAY_MASK ) relay_data[index][MEAS1_RELAY*2] = 'X';
	  if (pecal_data & EVr_AUX_RELAY_MASK ) relay_data[index][AUX1_RELAY*2] = 'X';
	  if (pecal_data & EVr_MEAS_KELVIN_MASK ) relay_data[index][KELVIN1_RELAY*2] = 'X';

	 
	  TR_DEBUG4(HARDWARE_SUPPORT, BIT_1, FALSE, "relay_data[index] =%d,other_drive_data[index]: %s, other_comp_data[index]: %s, other_state_data : %s",
		    relay_data[index],other_drive_data[index],other_comp_data[index], other_state_data[index]); 
	 
	  get_pin_mode(pin_list_array[index], strobe_mode[index],driver_state_HL[index],driver_state_IO[index],load_state[index]);
      }
  }

  // ** add statements to optimize the data collected for display
  StateDisplayHeader(MaxPinNameLen);
  for (index = 0; index < number_of_pins; index++)
  {
      char *strobe_mode_string = evR_get_strobe_mode(strobe_mode[index]);  
      if (strncmp("EV_STROBE_",strobe_mode_string,10)==0) strobe_mode_string+=10;
    
      char *driver_state_string_HL = evR_get_driver_state(driver_state_HL[index]);
      if (strncmp("EV_DRIVE_",driver_state_string_HL,9)==0) driver_state_string_HL+=9;
    
      char *driver_state_string_IO = evR_get_driver_state(driver_state_IO[index]);
      if (strncmp("EV_DRIVE_",driver_state_string_IO,9)==0) driver_state_string_IO+=9;
    
      char *load_state_string =  evR_get_load_state(load_state[index]); 
      if (strncmp("EV_LOAD_",load_state_string,8)==0) load_state_string+=8;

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
	  fprintf(evH_file,"%3s%s%2s%s%2s%s%2s%s%2s", EV_NS(EVH_SPACES),
		  EV_NS(relay_data[index]),EV_NS(EVH_SPACES),EV_NS(other_drive_data[index]), 
		  EV_NS(EVH_SPACES), EV_NS(other_comp_data[index]), EV_NS(EVH_SPACES),other_state_data[index],EV_NS(EVH_SPACES));
	  evH_OutputSpacesNText(0,strobe_mode_string,8-strlen(strobe_mode_string)); 
	  evH_OutputSpacesNText(0,driver_state_string_HL,11-strlen(driver_state_string_HL)); 
	  evH_OutputSpacesNText(0,driver_state_string_IO,11-strlen(driver_state_string_IO)); 
	  evH_OutputSpacesNText(0,load_state_string,0);    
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
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file," --- Relays---  - Drive -  ---- Comp ---        \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file,"             K        S I          S            \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file,"             E      R O N      S R O            \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file,"     P   M   L      E U V    D S E U S Z  C S   \n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file," D P P C E A V  M   C R E  M I Y C R W R  B C   \n");
  evH_OutputSpacesNText(0, "pin-def", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file," C M M A A U I  U L L C R  U F N L C A T  I L  -------------- Pin Mode --------------\n");
  evH_OutputSpacesNText(0, "       ", MAX_PINDEF_CHARS(PinDefLen));  fprintf(evH_file," L U U L S X N  X V K E T  X F C K E P D  T K   ");
  fprintf(evH_file,"Strobe   ");
  fprintf(evH_file,"Driver HL   ");
  fprintf(evH_file,"Driver IO   ");
  fprintf(evH_file,"Load\n");
}

/* ***************************************************************************** */
