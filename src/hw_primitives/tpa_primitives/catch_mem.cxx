/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: catch_mem.cxx

    Created:  Mark Deome,  Date: 1/24/90

    Purpose: Catch memory standard and exception routines. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	2-23-90 .MED. Added tester_config include and dynamic config structure.
	3-23-90 .MED. Fixed memory allocation bug in catch_mem_init routine.
	4-4-90  .MED. Added all pin write affect to catch memory.
	6-1-90  .MED. Added some more pseudo registers.
      12-13-96  .vas. Removed short read/write for Delta Series.

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <reg_exceptions.h>
#include <ev_stored_state.h>


int32 *catch_mem_base = NULL;

/* ***************************************************************************** */
/* Catch memory and dynamic config initialization routines. */
/* ***************************************************************************** */
 
int32
catch_mem_init()
{
  int32 ii;
  int32 *my_ptr;

  tr_assert(catch_mem_base == NULL);

  catch_mem_base = new int32[reg_info[LAST_REG].catch_off + 1];


  if (catch_mem_base == NULL)
    return(0);				/* return failure */

  my_ptr = catch_mem_base;
  for (ii = 0; ii < reg_info[LAST_REG].catch_off; ii++)
    *my_ptr++ = 0;			/* fill used catch memory with zeros */

  return(1);				/* return success */
}




/* *****************************************************************************
   Routine: wr_catch_std
   Purpose: Default or standard write routine for write only registers to CATCH
	    the value for read-back. This routine does not support write protect bits.
   ***************************************************************************** */

void wr_catch_std(reg_names reg_name, int32 instance, int32 value)
{
  int32 *elem_addr;

  CATCH_POSITION(elem_addr,reg_name,instance);	/* calculate catch memory position */

  tr_write(reg_name,instance,value);	/* do the write to tester first so catch update
					 * can be done during the tester write (takes 1uS). */
  value &= reg_info[reg_name].write_mask;
  *elem_addr = value;			/* write value into catch */
}

void wr_catch_std_allpin (reg_names reg_name, int32 instance, int32 value)
{
  int32 *elem_addr;
  CATCH_POSITION(elem_addr,reg_name,instance);	/* calculate catch memory position */
  if (second_tpat)
  	tr_write_2TP (reg_name,instance,value);
  else
  	tr_write (reg_name,instance,value);

  value &= reg_info[reg_name].write_mask;
  for (int ii = 0; ii < reg_info[reg_name].elements; ii++)
      *elem_addr++ = value;		/* write value into catch */
}

void wr_catch_std_SS(reg_names reg_name, int32 instance, int32 value)
{
  int32 *elem_addr;
  int32 ii;

  CATCH_POSITION(elem_addr,reg_name,instance);	/* calculate catch memory position */

  /* this write will cause the write to be stored stated */
  tr_write_SS(reg_name,instance,value);	/* do the write to tester first so catch update
					 * can be done during the tester write (takes 1uS). */

  value &= reg_info[reg_name].write_mask;
  if (ev_conf.GetAllPinWrite()) {		/* all pin write asserted */
    for (ii = 0; ii < reg_info[reg_name].elements; ii++) {
      Current_SS_Open->Write(ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(elem_addr), value); // 32_to_64_porting
      *elem_addr++ = value;
    }
  } else {
    Current_SS_Open->Write(ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(elem_addr), value);  // 32_to_64_porting
    *elem_addr = value;
  }
}

void wr_catch_std_allpin_SS (reg_names reg_name, int32 instance, int32 value)
{
  int32 *elem_addr;
  CATCH_POSITION(elem_addr,reg_name,instance);	/* calculate catch memory position */

  if (second_tpat)
  	tr_write_2TP_SS(reg_name,instance,value);	
  else
  	tr_write_SS(reg_name,instance,value);	

  value &= reg_info[reg_name].write_mask;
  for (int ii = 0; ii < reg_info[reg_name].elements; ii++) {
      Current_SS_Open->Write(ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(elem_addr), value); // 32_to_64_porting
      *elem_addr++ = value;
  }
}

/* *****************************************************************************
   Routine: rd_catch_std
   Purpose: Default or standard read routine for write only registers to readback
	    the contents of the CATCH memory.
   ***************************************************************************** */

int32 rd_catch_std(reg_names reg_name, int32 instance)
{
  int32 *elem_addr;

  CATCH_POSITION(elem_addr,reg_name,instance);	/* calculate catch memory position */
  return(*elem_addr);				/* return value in that position */
}
