/* *****************************************************************************
Copyright (C) LTX 1989.  All rights reserved.

File: HardwareTester.cxx

Created:  B. Sharma,  Date 2/28/92

Purpose: Support routines for the HardwareTool routine

Example:
    
Performance:

Bugs:

Limitations and Side Effects:

Coding and Maintenance Information:

History:
       05-22-00  vas  Revised call of ev_PT_get_flat() for VX500 (SPR LTXun1606)
       12-01-00  jcp  Revised call of ev_PT_get_flat() for VX500 (SPR LTXun14655)


***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include "rtls_stubs.h"
#include "include/rtts_stubs.h"
#include "HWT_Primitives.hxx"
#include "memory.h"
#include "HardwarePattern.hxx"

#define MAX_NUN_NULLPINS_BUFFERS 32
static int NonNullPins[MAX_NUN_NULLPINS_BUFFERS][EV_MAX_POSSIBLE_TESTER_PINS];
static int CurrentNonNullPinsIndex = 0;


/* ***************************************************************************** */
int evH_GetPinGroup(char *token, EV_Pgid &PGroup, int &NumPins, int **PinListPtr)
{
    PGroup = (EV_Pgid)evH_get_pin_def(token);
    if ( PGroup.Valid() )
    {
	*PinListPtr = PGroup.GetPinList( NumPins );
	boolean ContainsNullPins = FALSE;
	int NonNullPinsCount = 0;
	for (int ii = 0; ii < NumPins; ii++) {
	    int32 skip_null_pin_flag = EV_CURTP -> GetPinFlag ((*PinListPtr)[ii]);
	    if((skip_null_pin_flag == 0) || (skip_null_pin_flag & PT_NULL)) {
		ContainsNullPins = TRUE;
	    }
	    else {
		NonNullPins[CurrentNonNullPinsIndex][NonNullPinsCount++] = (*PinListPtr)[ii];
	    }
	}
	if (ContainsNullPins == TRUE) {
	    NumPins = NonNullPinsCount;
	    *PinListPtr = NonNullPins[CurrentNonNullPinsIndex];
	    CurrentNonNullPinsIndex = (CurrentNonNullPinsIndex + 1) % MAX_NUN_NULLPINS_BUFFERS;
	}
    }
    else
    {
      evH_display_error(token, (char*)"Invalid pin group");
	return (1);
    } 
    return 0;
}
/* ***************************************************************************** */
#define EVh_AUTOGEN_NAME	"AutoGen"
#define EVh_AUTOGEN_LEN		7

boolean evH_GetAutoGenVec (char *token, int &pid1, int &offset1)
{
  return FALSE;
}

/* ***************************************************************************** */
int evh_MaxPinNameLen(int number_of_pins, int *pin_list_array)
{
  const char *PinName = NULL;
  int PinNameLen = 0, MaxPinNameLen = 0;
  for ( int pin = 0; pin < number_of_pins ; pin++ )
  {
    EV_Pgid pg(pin_list_array[pin]);
    PinName = pg.GetName();
    PinNameLen = strlen(PinName);
    if (PinNameLen > MaxPinNameLen) MaxPinNameLen = PinNameLen + 1;
    TR_DEBUG3(HARDWARE_SUPPORT, BIT_1, FALSE, "MaxPinNameLen = %d, PinNameLen = %d, PinName = %s", MaxPinNameLen, PinNameLen, PinName);
  }
  TR_DEBUG1(HARDWARE_SUPPORT, BIT_1, FALSE, "Exit evh_MaxPinNameLen, MaxPinNameLen = %d", MaxPinNameLen);
  return (MaxPinNameLen);
}
/* ***************************************************************************** */
void evH_OutputSpacesNText(int leading_spaces, const char *msg_local, int trailing_spaces)
{
  int s = 0;
  for (s = 0; s < leading_spaces; s++ ) fprintf(evH_file," ");
  fprintf( evH_file," %s", EV_NS(msg_local));
  for (s = 0; s < trailing_spaces; s++ ) fprintf(evH_file," ");
}
/* ***************************************************************************** */
void evH_OutputPinNames(int pin, int *pin_list_array, int max_pin_name_len)
{
  EV_Pgid pg(pin_list_array[pin]);
  const char * PinName = NULL;
  fprintf(evH_file,"%s", EV_NS(PinName = pg.GetName()));
  for (int space_count = strlen(PinName); space_count < max_pin_name_len; space_count ++) fprintf(evH_file," ");
 } 

/* ***************************************************************************** */

void evh_GetPID(int memory_type, int abs_address, int &pid, int &start_addr, int &offset)
{
  int data_buf[2];
  ev_PT_get_flat(TPA_0, FALSE, EVr_PT_GET_PID, memory_type, abs_address, 1, data_buf, sizeof(data_buf), 0, EvH_Pattern::TSINT_NUM);
  pid = data_buf[0];
  offset = data_buf[1];
  start_addr = abs_address - offset;
  TR_DEBUG4(HARDWARE_SUPPORT, BIT_1, FALSE, "evh_GetPID(), Input address = %d, output pid = %d, start addr = %d, offset = %d", abs_address, pid, start_addr, offset);

}
/* ***************************************************************************** */

const char * evH_OutputHWTypeNames ( int pin, int *pin_list_array )
{  
  EV_Pgid pg(pin_list_array[pin]);
  if (EV_CURTP -> HasPinAttr (pg, evAttr_PECFX) == TRUE)
      return ("FX1");
  else if (EV_CURTP -> HasPinAttr (pg, evAttr_PECHS) == TRUE)
      return ("FXHS");
  else if (EV_CURTP -> HasPinAttr (pg, evAttr_PECHV) == TRUE)
      return("FXHV");
  else if (EV_CURTP -> HasPinAttr (pg, evAttr_MD32CH) == TRUE)
      return("FX2-32");
  else if (EV_CURTP -> HasPinAttr (pg, evAttr_PECHD) == TRUE)
      return("FX2-16");
  else
    return(" ");

} 

/* ***************************************************************************** */
