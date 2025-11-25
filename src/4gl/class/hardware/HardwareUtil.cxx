/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: HardwareUtil.cxx

    Created:  Mark Deome,  Date 9/12/90

    Purpose:  HardwareTool utilities

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    06-17-97  vas  Revised to improved register R/W handling (SPR LTXtr11584)
    06-12-98  jmd  Replaced PS1 with DPS1 for DNT
    

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
//#include "tester_config.h"
#include "rtus_stubs.h"
#include "Device.hxx"
#include "HWT_Primitives.hxx"
#include "memory.h"

/* ***************************************************************************** */

void evH_init_comms()
{
  memset((void*)&evH_db_com, '\0', sizeof(evH_db_com));
  memset((void*)&evH_globs, '\0', sizeof(evH_globs));
  evH_globs.com_ptr = EVh_MAX_BUFF;
}
/* ***************************************************************************** */
/* generate display header for specified pin list */

boolean evH_gen_pin_list_header(FILE *fileId, int *pg_nums, int pg_size, int pad, int num_spaces_bet_pins, int add_return_at_end)
{
  if (pg_size < 1) return(FALSE);
  const char **names = (const char **)malloc(sizeof(char *) * pg_size);
  int *na_len = (int *)malloc(sizeof(int) * pg_size);

  int max_len = 0;
  int ii = 0;
  for ( ii = 0; ii < pg_size; ii++) {
      names[ii] = evR_get_pin_name(pg_nums[ii]);
      na_len[ii] = strlen(names[ii]);
      if (na_len[ii] > max_len) max_len = na_len[ii];		// calculate length of largest string
  }
						// generate header 
  fprintf(fileId, "\n");
  for (int zz = 0; zz < max_len; zz++) {
      for (int aa = 0; aa < pad; aa++)
          fprintf(fileId, " ");
      for (ii = 0; ii < pg_size; ii++) {
          int offset = na_len[ii] - (max_len - zz);
          if (offset >= 0)
             fprintf(fileId, "%c", names[ii][offset]);
          else
             fprintf(fileId, " ");
          if (num_spaces_bet_pins > 0) for (int space_count = 0; space_count < num_spaces_bet_pins; space_count++) fprintf(fileId, " ");
      }
      fprintf(fileId, "\n");
  }

  for (ii = 0; ii < pad; ii++)
      fprintf(fileId, " ");
  for (ii = 0; ii < ((pg_size - 1)*(num_spaces_bet_pins+1) + 1); ii++)
      fprintf(fileId, "-");
  if (add_return_at_end) fprintf(fileId, "\n");

  free((char *)na_len);
  free((char *)names);
  return TRUE;
}
/* ***************************************************************************** */
/* generate display header for specified pin group */

boolean evH_gen_pin_header(FILE *fileId, int32 pg, int pad, int num_spaces_bet_pins, int add_return_at_end)
{
  int pg_size = 0;

  int *pg_nums = ev_PG_Get_Pin_List(pg, pg_size);
  if (pg_size < 1) return(FALSE);
  evH_gen_pin_list_header(fileId, pg_nums, pg_size, pad, num_spaces_bet_pins, add_return_at_end);
  return(TRUE);
}

/* ***************************************************************************** */
/* interpret a float in engineering or scientific format. */

float evH_get_float(const char *tk)
{
  int size = strlen(tk);
  float f_value = 0.0;

  if (size > 0) {
    Expr *ee = new(BASE_SHMINFO) Expr();
    if (ee != NULL) {
        ee->Change(tk);
        TR_DEBUG1(PCBB, BIT_1, FALSE, "Before IsStatusFlagSet, UNRESOLVED (0x%08X)\n",UNRESOLVED);
	    if (ee->IsStatusFlagSet(UNRESOLVED)) {
           TR_DEBUG1(PCBB, BIT_1, FALSE, "IsStatusFlagSet, UNRESOLVED (0x%08X)\n",UNRESOLVED);
    		fprintf(evH_file ,"ERROR: Bad data\n");
    		return(TR_NO_FLOAT);
    	}
        f_value = ee->GetValue();
        TR_DEBUG2(PCBB, BIT_1, FALSE, "%g = evH_get_float(%s)", f_value, tk);
        delete(ee);
        return(f_value);
    }
  }

 return(TR_NO_FLOAT);
}

/* ***************************************************************************** */
/* interpret a pin_def by name, expression, or number */

int evH_get_pin_def(const char *tk)
{
  int i_value = 0;
  int size = strlen(tk);

  if (size < 1) {
    TR_DEBUG2(PCBB, BIT_1, FALSE, " size<1,%d = evH_get_pin_def(%s)", i_value, tk);
    return(i_value);
  }

  if (((strncmp(tk, "DPS", 3) == 0) || (strncmp(tk, "dps", 3) == 0)) && (size <= 5)) {
    i_value = DPS1 + atoi (&tk[3]);
    TR_DEBUG2(PCBB, BIT_1, FALSE, "DPS, %d = evH_get_pin_def(%s)", i_value, tk);
    return(i_value);
  }
  if (((strncmp(tk, "CPS", 3) == 0) || (strncmp(tk, "cps", 3) == 0)) && (size <= 5)) {
    i_value = CPS1 + atoi (&tk[3]);
    TR_DEBUG2(PCBB, BIT_1, FALSE, "CPS, %d = evH_get_pin_def(%s)", i_value, tk);
    return(i_value);
  }
  if (((strncmp(tk, "ECPS", 4) == 0) || (strncmp(tk, "ecps", 4) == 0)) && (size <= 6)) {
    i_value = ECPS13 + atoi (&tk[4]) - 12;
    TR_DEBUG2(PCBB, BIT_1, FALSE, "ECPS, %d = evH_get_pin_def(%s)", i_value, tk);
    return(i_value);
  }
  if (((strncmp(tk, "PPS", 3) == 0) || (strncmp(tk, "pps", 3) == 0)) && (size <= 5)) {
    i_value = PPS1 + atoi (&tk[3]);
    TR_DEBUG2(PCBB, BIT_1, FALSE, "PPS, %d = evH_get_pin_def(%s)", i_value, tk);
    return(i_value);
  }

  boolean is_int = TRUE;
  for (int ii = 0; ii < size; ii++)
    if ((tk[ii] < '0') || (tk[ii] > '9')) {
      is_int = FALSE;
      break;
    }
  
  if (is_int) {
    sscanf(tk, "%d", &i_value);
    TR_DEBUG2(PCBB, BIT_1, FALSE, "is_int, %d = evH_get_pin_def(%s)", i_value, tk);
//    EV_Pgid pgid;
//    pgid.TCToPgid(i_value);
//    return(-1-(int)pgid);  //if an integer, send it to RTTS as itself with -ve sign -1
      return(-1-i_value);    //if an integer, send it to RTTS as itself with -ve sign -1
  }

  ev_type type = EV_BEGIN_TYPES;
  if (TR_SymbolExists(tk)) {
    BaseSymbol *pd = TR_FindSymbol(tk, EV_NOTHING);
    tr_assert(pd != NULL);
    type = pd->GetType();
    if (type == EV_PIN_GROUP) {	
      EVO_PinGroup *pg = (EVO_PinGroup *)pd;
      i_value = pg->GetGroupID();
	  if (IS_PIN(i_value)); //do nothing
      else if (IS_PGID(i_value)) {
         EV_PinGroupData *result = ev_PG_Get_Group_Data(i_value);
         if (!(result->GetStatus())) {			// load group to hardware	
            load_pin_group(i_value, (tr_int_array)result->GetPinArray(), result->NumOfPins(), __FILE__, __LINE__);
            result->SetStatus(TRUE);
         }
      }
      TR_DEBUG2(PCBB, BIT_1, FALSE, "EV_PIN_GROUP, %d = evH_get_pin_def(%s)", i_value, tk);
      return(i_value);
    }
    if (type == EV_PIN) {
      EVO_Pin *pn = (EVO_Pin *)pd;
      i_value = pn->GetPinNumber();
      TR_DEBUG2(PCBB, BIT_1, FALSE, "EV_PIN, %d = evH_get_pin_def(%s)", i_value, tk);
      return(i_value);
    }
  }
  if ((!TR_SymbolExists(tk)) || (type == EV_PARAM)) {			/* create a pin_group expression */
    Expr *npg = new(BASE_SHMINFO) Expr();
    if (npg != NULL) {
      npg->Change(tk);
      if (npg->GetFundementalType() == EXPR_PIN) {
        TR_DEBUG2(PCBB, BIT_1, FALSE, "new expr, %d = evH_get_pin_def(%s)", i_value, tk);
        float f_value = npg->GetValue();
        if (f_value == BAD_FLOAT_NUMBER)
          i_value = -1;
        else if (f_value == TR_NO_FLOAT)
          i_value = 0;
        else {
           i_value = (int)f_value;
	       if (IS_PIN(i_value)); //do nothing
	       else if (IS_PGID(i_value)) {
             EV_PinGroupData *result = ev_PG_Get_Group_Data(i_value);
             if (!(result->GetStatus())) {			// load group to hardware	
                load_pin_group(i_value, (tr_int_array)result->GetPinArray(), result->NumOfPins(), __FILE__, __LINE__);
                result->SetStatus(TRUE);
             }
           }
        }
        return(i_value);
      }
    }
  }

  TR_DEBUG2(PCBB, BIT_1, FALSE, "%d = evH_get_pin_def(%s)", i_value, tk);
  return(i_value);
}

/* ***************************************************************************** */

void evH_display_error(const char *pstr, const char *err_str)
{
   tr_error_handler(ERR_CONTINUE, HARDWARE_TOOL, ERR_TR, "EVH_ERROR", 0, 
		__FILE__, __LINE__, EV_NS(pstr), EV_NS(err_str));
}

/* ***************************************************************************** */

boolean evH_display_warning(const char *pstr, const char *err_str)
{
   boolean status = (boolean)tr_error_handler(ERR_YES_NO, HARDWARE_TOOL, ERR_TR, "EVH_WARNING", 0, 
		__FILE__, __LINE__, EV_NS(pstr), EV_NS(err_str));
   return status;
}

/* ***************************************************************************** */

void evH_str_to_upper(char *msg_local)
{
  int ii = 0;

  for (ii = 0; ii < strlen(msg_local); ii++)
    if ((msg_local[ii] >= 'a') && (msg_local[ii] <= 'z'))	/* lower case */
      msg_local[ii] = msg_local[ii] + ('A' - 'a');
}
  
/* ***************************************************************************** */

int evH_reg_name_lookup(const char *name)
{
  int ii = 0;

  TR_DEBUG1(PCBB, BIT_0, FALSE, "evH_reg_name_lookup(%s)",name);

  for (ii = 0; evH_reg_info[ii].reg_enum > 0; ii++)
    if (strcmp(name, evH_reg_info[ii].name) == 0)	/* match found */
      break;

  if (evH_reg_info[ii].reg_enum <= 0)			/* register not found */
    return(-1);

  TR_DEBUG1(PCBB, BIT_0, FALSE, "reg found = %s",evH_reg_info[ii].name);
  return(evH_reg_info[ii].reg_enum);
}

/* ***************************************************************************** */

boolean evH_reg_parse(int index)
{
  int size = strlen(evH_db_com.tokens[index]);
  boolean pin_not_specified = TRUE;

  strcpy(evH_db_com.tokens[index + 2], evH_db_com.tokens[index + 1]);

  strcpy(evH_db_com.tokens[index + 1], "0");	/* set pin number to zero */

  for (int ii = 0; ii < size; ii++)		/* search for user defined pin number */
    if (evH_db_com.tokens[index][ii] == EVh_PERIOD) {
      evH_db_com.tokens[index][ii] = EVh_ENDCH;		/* terminate reg_name section */
	  pin_not_specified = FALSE;
      strcpy(evH_db_com.tokens[index + 1], &evH_db_com.tokens[index][ii + 1]);
      break;
    }
  evH_str_to_upper(evH_db_com.tokens[index]);
  return (pin_not_specified);
}

/* ***************************************************************************** */
