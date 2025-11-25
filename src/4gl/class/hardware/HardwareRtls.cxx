/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: HardwareRtls.cxx

    Created:  Mark Deome,  Date 9/13/90

    Purpose: Dispatch of RTLS calls from reg_debug.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	11/03/92  vas  Added pin mode EFM
	 3/23/93  vas  Revised for Delta Series
	  4/2/93  vas  Corrected #ifdef error
	  7/7/93  vas  Added PPMU RTLSs
     5/11/94  bs   Added DumpTCal call
     5/31/94  bs   Changed DumpTcal to DumpTimingCal
     9/27/94  vas  Revised PMU/PPMU RTLSs parameters
    10/12/94  vas  Revised "test_current_ps" parameters
    10/13/94  vas  Revised "test/measure_voltage_adc" parameters
     7/24/97  vas  Deleted obsolete RTLSs (SPR LTXtr12059)

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include "rtls_stubs.h"
#include "include/rtts_stubs.h"
#include "rtus_stubs.h"
#include "HWT_Primitives.hxx"
#include "ev_bft_contents.hxx"  //For DumpTimingCal prototype.


/* ***************************************************************************** */

void evH_fire_statement(int index)
{
  TR_DEBUG1(PCBB, BIT_0, FALSE, "evH_fire_statement(%d)", index);
  void evH_display_results(int index);

  TR_DEBUG1(PCBB, BIT_0, FALSE, "statement (%d)", evH_rtls_stub[index].statement);
  switch(evH_rtls_stub[index].statement) {
    case WRITE_FLOAT:
      write_float((reg_names)evH_d[2].iv, evH_d[3].iv, evH_d[4].fv, __FILE__, __LINE__, TRUE);
      break;

    case READ_FLOAT:
      evH_d[0].fv = read_float((reg_names)evH_d[2].iv, evH_d[3].iv, __FILE__, __LINE__, TRUE);
      evH_display_results(index);
      break;

    case WRITE_INT:
      write_int((reg_names)evH_d[2].iv, evH_d[3].iv, evH_d[4].iv, __FILE__, __LINE__, TRUE);
      break;

    case READ_INT:
      evH_d[0].iv = read_int((reg_names)evH_d[2].iv, evH_d[3].iv, __FILE__, __LINE__, TRUE);
      evH_display_results(index);
      break;

    case SYSTEM_RESET:
      system_reset((ev_RTLS_sys_resources)evH_d[2].iv, __FILE__, __LINE__, TRUE);
      tr_tpa_cxt_set(current_test_program->GetProgNumber());		/* set TPA contexts */
      tr_tester_start(CONN);
      break;

    case FOCUS_CAL:
	  TR_DEBUG4(PCBB, BIT_5, FALSE, "DumpTimingCal %d, %d, %d, %d, %d",evH_d[2].iv, evH_d[3].iv, evH_d[4].iv, evH_d[5].iv);
      DumpTimingCal(evH_d[2].iv, evH_d[3].iv, evH_d[4].iv, evH_d[5].iv);
      break;
    default:
      fprintf(evH_file," Statement %s not implemented yet!\n", EV_NS(evH_rtls_stub[index].name));
      break;
  }
  TR_DEBUG0(PCBB, BIT_0, FALSE, "exit evH_fire_statement");
}

/* ***************************************************************************** */

boolean return_result(evH_db_type_t res_type, int ii)
{
  if (ii == 0)
    return(TRUE);
  switch(res_type) {
    case EVH_PINT:
    case EVH_PFLOAT:
    case EVH_PENUM:
    case EVH_PBOOL:
      return(TRUE);
    default:
      return(FALSE);
  }
}

/* ***************************************************************************** */

const char *evH_get_result_num(int ii)
{
  switch(ii) {
    case 0: return("RSLT");
    case 2: return("P 01");
    case 3: return("P 02");
    case 4: return("P 03");
    case 5: return("P 04");
    case 6: return("P 05");
    case 7: return("P 06");
    case 8: return("P 07");
    case 9: return("P 08");
    case 10: return("P 09");
    case 11: return("P 10");
    case 12: return("P 11");
    case 13: return("P 12");
    case 14: return("P 13");
    default: return("????");
  }
}

/* ***************************************************************************** */

void evH_display_results(int index)
{
  for (int ii = 0; ii < EVh_MAX_PARAMS; ii++)
    if (return_result(evH_rtls_stub[index].Template[ii], ii))
      switch(evH_rtls_stub[index].Template[ii]) {
        case EVH_PFLOAT:
        case EVH_FLOAT:
          printf(" result %s =          %s\n", 
			EV_NS(evH_get_result_num(ii)),EV_NS(evR_get_float(evH_d[ii].fv, evH_rtls_stub[index].term[ii])));
          break;
        case EVH_PINT:
        case EVH_INT:
        case EVH_PIN:
          printf(" result %s =          %s (%s)\n", 
			EV_NS(evH_get_result_num(ii)),EV_NS(evR_get_int(evH_d[ii].iv,TRUE)), EV_NS(evR_get_int(evH_d[ii].iv,FALSE)));
          break;
        case EVH_PENUM:
        case EVH_ENUM:
          printf(" result %s =          %s\n", 
			EV_NS(evH_get_result_num(ii)),EV_NS(evH_rtls_stub[index].enum_funct[ii](evH_d[ii].iv)));
          break;
        case EVH_PBOOL:
        case EVH_BOOL:
          printf(" result %s =          %s\n", 
			EV_NS(evH_get_result_num(ii)),EV_NS(evR_get_boolean(evH_d[ii].bv)));
          break;
        default:
          fprintf(evH_file,"    No data type found for result %s\n", EV_NS(evH_get_result_num(ii)));
          break;
      }
}

/* ***************************************************************************** */

boolean evH_set_float(char *param, int FOR_DEBUG( statement ), int index)
{
  TR_DEBUG3(PCBB, BIT_5, FALSE, "evH_set_float(%s, %d, %d)", param, statement, index);
  if (strcmp(param, "TR_NO_FLOAT") == 0)
    return(TRUE);
  if (strcmp(param, "TR_AUTO_RANGE") == 0) {
      evH_d[index].fv = TR_AUTO_RANGE;
      return(TRUE);
  }
  evH_d[index].fv = evH_get_float(param);
  if (evH_d[index].fv == BAD_FLOAT_NUMBER)
    return(FALSE);
  TR_DEBUG1(PCBB, BIT_5, FALSE, "evH_set_float() got %g", evH_d[index].fv);
  return(TRUE);
}

/* ***************************************************************************** */

boolean evH_check_int(char *param, int FOR_DEBUG( statement ), int index)
{
  int32 dummy = 0;

  if (strlen(param) > 0)				/* if anything in string */
    {
      TR_DEBUG3(PCBB, BIT_5, FALSE, "evH_check_int(%s, %d, %d)", param, statement, index);
      if (strcmp(param, "TR_NO_INT") == 0)
        return(TRUE);
      if (sscanf(param,"%i",&dummy) != 1)
        return(FALSE);
      evH_d[index].iv = dummy;
    }
  return(TRUE);
}

/* ***************************************************************************** */

boolean evH_set_int(char *param, int statement, int index)
{
  if (evH_check_int(param, statement, index) == FALSE)
    {
      evH_display_error(param, "Illegal or bad formatted parameter!");
      fprintf(evH_file,"Expect : %s\n", EV_NS(evH_rtls_stub[statement].help));
      return(FALSE);
    }
  return(TRUE);
}

/* ***************************************************************************** */

boolean evH_set_pin_def(char *param, int, int index)
{
  int pin_def = evH_get_pin_def(param);
  if ((IS_PIN(pin_def)) || (IS_PGID(pin_def))) {
    evH_d[index].iv = pin_def;
    return(TRUE);
  }
  return(FALSE);
}

/* ***************************************************************************** */

boolean evH_set_bool(char *param, int statement, int index)
{
  int32 ii = 0;

  if (evH_check_int(param, statement, index) == FALSE)	/* not integer format */
    {
      if ((strcmp(param, "TRUE") == 0) || (strcmp(param, "true") == 0))
        {
           evH_d[index].bv = TRUE;
           return(TRUE);
        }
      if ((strcmp(param, "FALSE") == 0) || (strcmp(param, "false") == 0))
        {
           evH_d[index].bv = FALSE;
           return(TRUE);
        }
      evH_display_error(param, "Boolean not found for this parameter");
      fprintf(evH_file,"Expect : %s\n", EV_NS(evH_rtls_stub[statement].help));
      return(FALSE);
    }
  return(TRUE);
}

/* ***************************************************************************** */

boolean evH_set_reg(char *param, int statement, int index)
{
  evH_str_to_upper(param);
  int32 ii = evH_reg_name_lookup(param);

  if (ii < 0)				/* failed lookup */
    {
      evH_display_error(param, "Register not found!");
      fprintf(evH_file,"Expect : %s\n", EV_NS(evH_rtls_stub[statement].help));
      return(FALSE);
    }
  evH_d[index].iv = ii;
  return(TRUE);
}

/* ***************************************************************************** */

boolean evH_set_enum(char *param, int statement, int index)
{
  int32 ii = 0;
  int32 reg = 0;
  const char *enum_str = NULL;

  if (evH_check_int(param, statement, index) == FALSE)	/* not integer format */
    {							/* start enum search */
      enum_str = param;
      if (evH_rtls_stub[statement].enum_funct == NULL)
        {
          evH_display_error(param, "No enumeration support for this parameter");
          return(FALSE);
        }
      while (evH_enum_lookup[ii].index < EVp_PARAM_END)
        {
          if (evH_enum_lookup[ii].enum_funct == evH_rtls_stub[statement].enum_funct[index])
            break;
          ii++;
        }
      if (evH_enum_lookup[ii].index >= EVp_PARAM_END)
        {
          evH_display_error(param, "Enumeration not configured for this parameter");
          return(FALSE);
        }
      reg = evH_enum_lookup[ii].index;
      for (ii = (int32)reg_limits[reg].min_limit; ii <= (int32)reg_limits[reg].max_limit; ii++)
        {
          enum_str = evH_rtls_stub[statement].enum_funct[index](ii);
          if (strcmp(param, enum_str) == 0)
            {
              evH_d[index].iv = ii;
              return(TRUE);
            }
        }
      evH_display_error(param, "Enumeration not found for this parameter");
      fprintf(evH_file,"Expect : %s\n", EV_NS(evH_rtls_stub[statement].help));
      return(FALSE);
    }
  return(TRUE);
}

/* ***************************************************************************** */

void evH_default_params(int index)
{
  for (int ii = 0; ii < EVh_MAX_PARAMS; ii++)
    switch(evH_rtls_stub[index].Template[ii]) {
      case EVH_ENUM:
      case EVH_BOOL:
      case EVH_INT: 	evH_d[ii].iv = TR_NO_INT; break;
      case EVH_PIN:	evH_d[ii].iv = TR_NULL_PIN; break;
      case EVH_FLOAT:	evH_d[ii].fv = TR_NO_FLOAT; break;
      default:		evH_d[ii].iv = 0; break;
    }
}

/* ***************************************************************************** */

int evH_get_statement(const char *param)
{
  int ii = 0;

  TR_DEBUG1(PCBB, BIT_0, FALSE, "evH_get_statement ( %s)",param);
  while (evH_rtls_stub[ii].statement < LAST_ID)
    {
      TR_DEBUG2(PCBB, BIT_0, FALSE, "index = %d, evH_rtls_stub[ii].statement = %d ",ii, evH_rtls_stub[ii].statement);
      if (strcmp(param, evH_rtls_stub[ii].name) == 0)		/* match found */
        {
          TR_DEBUG1(PCBB, BIT_4, FALSE, "RTLS match found - statement = %s", evH_rtls_stub[ii].name);
          return(ii);
        }
      ii++;
    }
  return(-1);
}

/* ***************************************************************************** */

boolean evH_not_valid_rtls()
{
  int rtls_index = 0;

  TR_DEBUG0(PCBB, BIT_0, FALSE, "evH_not_valid_rtls()");

  if ((rtls_index = evH_get_statement(evH_db_com.tokens[0])) < 0)
    return(TRUE);

  TR_DEBUG0(PCBB, BIT_0, FALSE, "before evH_default_params()");
  evH_default_params(rtls_index);				/* setup all default settings */
  TR_DEBUG0(PCBB, BIT_0, FALSE, "after evH_default_params()");

  for (int ii = 1; ii < evH_db_com.size; ii++)		/* for each parameter */
    if (strlen(evH_db_com.tokens[ii]) > 0) {			/* specified parameter */
      switch(evH_rtls_stub[rtls_index].Template[ii + 1]) {
        case EVH_INT:
          if (evH_set_int(evH_db_com.tokens[ii], rtls_index, ii + 1) == FALSE)
            return(FALSE);
          break;
        case EVH_FLOAT:
          if (evH_set_float(evH_db_com.tokens[ii], rtls_index, ii + 1) == FALSE)
            return(FALSE);
          break;
        case EVH_ENUM:
          if (evH_set_enum(evH_db_com.tokens[ii], rtls_index, ii + 1) == FALSE)
            return(FALSE);
          break;
        case EVH_REG:
          if (evH_set_reg(evH_db_com.tokens[ii], rtls_index, ii + 1) == FALSE)
            return(FALSE);
          break;
        case EVH_BOOL:
          if (evH_set_bool(evH_db_com.tokens[ii], rtls_index, ii + 1) == FALSE)
            return(FALSE);
          break;
        case EVH_PIN:
          if (evH_set_pin_def(evH_db_com.tokens[ii], rtls_index, ii + 1) == FALSE)
            return(FALSE);
          break;
        default: break;
      }
    }
  TR_DEBUG0(PCBB, BIT_0, FALSE, "before evH_fire_statement()");
  evH_fire_statement(rtls_index);
  TR_DEBUG0(PCBB, BIT_0, FALSE, "after evH_fire_statement()");
  return(FALSE);
}

/* ***************************************************************************** */

void evH_rtls_listing()
{
  int ii = 0;

  fprintf(evH_file, "---- RTLS Statements ----\n");
  while (evH_rtls_stub[ii].statement < LAST_ID)
    fprintf(evH_file, "%s\n", EV_NS(evH_rtls_stub[ii++].name)); 
  fprintf(evH_file,"\n");
}

/* ***************************************************************************** */

void evH_rtls_template(const char *token)
{
  int rtls_index = evH_get_statement(token);

  if (rtls_index < 0)
    evH_display_error(token, "RTLS not supported by HardwareTool!");
  else
    fprintf(evH_file, "%s\n", EV_NS(evH_rtls_stub[rtls_index].help));
}

/* ***************************************************************************** */
