/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.

    File: HardwareTester.cxx

    Created:  Mark Deome,  Date 9/12/90

    Purpose: Tester specific command routines

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-16-93   vas   Modified for Delta Series
	 4-2-93   vas   Modified for Delta Series again
	 4-5-93   vas   Modified to rely on merge within 'tr_read_int()' RPC wrapper
	6-22-93   vas   Changed #ifdef MM/DS for multiple TPAs
	2-15-94   vas   Deleted dependency on config for pin_def check in rw_bad_param()
	7-31-97   MWS   Remove `#ifdef S_TPA #else' code.  Remove unneeded S_TPA #defines.
        3-25-99   vas   Added evH_get_response_log_status() (LTXun03157)
        5-03-00   vas   Revised call of ev_PT_mod_flat() for VX500 (LTXun10606)
        5-22-00   vas   Revised call of ev_PT_get_flat() for VX500 (LTXun10606)
        5-26-00   vas   Revised for Scope Sync for VX500 (LTXun10606)
       12-01-00   jcp   Revised to pass TSINT_NUM to ev_PT_get_flat (LTXun14655).
        6-04-01   eyy   Added trignt_log for the Action Bus (LTXun16803)

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <rtls_stubs.h>
#include "include/rtts_stubs.h"
#include <rtts_macros.h>
#include <TIPattern.hxx>
#include <HWT_Primitives.hxx>
#include <memory.h>
#include <RunTimeData.hxx>
#include <etic/EVe_Sites.hxx>

#include "HardwareAnalogNState.hxx"
#include "HardwarePattern.hxx"

#if 1//TX/RX SEQ, SDRAM/BRAM, Pattern/Response logs are supported only for HSIO and only under Linux

//>>header files needed for HSIO memory dump
#include <iostream>
#include <vector>
#include <map>
#include <deque>
#include <algorithm>
#include <functional>
#include <sstream>
#include "FX1/HsioLogData.hxx"
#include "FX1/HsioSequencerData.hxx"
//<<header files needed for HSIO memory dump

#endif//#if !defined ( sun4 )//TX/RX SEQ, SDRAM/BRAM, Pattern/Response logs are supported only for HSIO and only under Linux 

#define EVh_USING_TOGGLE	-2
extern int evC__HWBBUSx( );

const char * evh_pattern_mode_cmds[] = {
"DISPLAY_NORMAL",
"DISPLAY_HFM"
};

/* ***************************************************************************** */
tr_tpa_number evH_GetTPAs(int32 p_def)
{
if (p_def == TR_NO_INT) return(ALL_TPAS);  //be able to r/w to all tpas if no parameter is specified (used in fmt_00)
//if ((p_def == TR_NO_INT) || (p_def == -1)) return(ALL_TPAS);  //be able to r/w to all tpas if no parameter is specified (used in fmt_00)

return ev_PG_GetTPAs(p_def);
}
/* ***************************************************************************** */
boolean rw_bad_param(reg_names reg, int32 pd, int i_val, float f_val)
{
  int32 pin_def = 0;
  if (pd > 0) pin_def = pd;  //if pin_def is -ve, use 0; -ve is for actual tester channels

  reg_names reg_id=(reg_names)EVp_REG_NAME;
  ev_param_union_t val;
  val.iv = (int) reg;
  tr_error_codes_t result= reg_limits[reg_id].sp_limits(val, &reg_id, pin_def);
  if (result != EVe_NO_ERROR) {
    fprintf(evH_file, "ERROR: Bad register name\n");
    return TRUE;
  }

  if (!IS_PIN(pin_def) && !IS_PGID(pin_def)) {
    fprintf(evH_file, "ERROR: Bad pin/group name\n");
    return TRUE;
  }

  if (F_SPECIFIED(f_val) || I_SPECIFIED(i_val))
      {
	  if (F_SPECIFIED(f_val))
	      {
		  val.fv=f_val;
		  result = reg_limits[reg].sp_limits(val, &reg, pd);
	      }
	  if (I_SPECIFIED(i_val))
	      {
		  result = EVe_NO_ERROR;   // int parameter checking is being temporarily turned off.  rdbu needs to be modified with long term fix.
	      }
	  if (result != EVe_NO_ERROR)
	      {
		  fprintf(evH_file, "ERROR: Bad register data\n");
		  return TRUE;
	      }
      }
  return (FALSE);
}
/* ***************************************************************************** */

boolean evH_reg_write()
{
  int32 i_value = 0;
  float f_value = 0;
  boolean dec_num = TRUE;
  TR_DEBUG0(PCBB, BIT_0, FALSE, "Enter reg_write()");
  boolean pin_def_not_specified = evH_reg_parse(1);

  reg_names reg = (reg_names)evH_reg_name_lookup(evH_db_com.tokens[1]);
  int32 pin_def = evH_get_pin_def(evH_db_com.tokens[2]);
  int tpa_pin_def = pin_def;
  if (pin_def_not_specified) tpa_pin_def = TR_NO_INT;
  if(evH_db_com.tokens[3][1] == 'X')
    evH_db_com.tokens[3][1] = tolower(evH_db_com.tokens[3][1]);
  
  TR_DEBUG4(PCBB, BIT_1, FALSE, "reg = %s - pin_def = %d, tpa_pin_def = %d, evH_GetTPAs(tpa_pin_def) = %d", reg_limits[reg].name, pin_def, tpa_pin_def,evH_GetTPAs(tpa_pin_def));
  if ((evH_db_com.tokens[3][0] == '0') && (evH_db_com.tokens[3][1] == 'x')) {		/* hex number */
    sscanf(evH_db_com.tokens[3], "0x%X", (unsigned int*)&i_value);   //SPR 161389
    TR_DEBUG1(PCBB, BIT_1, FALSE, "hex value = %d", i_value);
    if (rw_bad_param(reg, pin_def, i_value, TR_NO_FLOAT)) return FALSE;
    if (reg_limits[reg].sp_func != NULL) {  // invoke any special function
        ev_param_union_t param_value;
        param_value.iv = i_value;
        reg_limits[reg].sp_func(reg, pin_def, param_value);
    }
    if (reg_limits[reg].sp_func_1 != NULL) {  // invoke any special function
        reg_limits[reg].sp_func_1(reg, pin_def, i_value, EV_SP_INT);
    }

    if ( reg_limits[reg].format == EVt_FMT0) {
        if (pin_def < -1) 
	  pin_def = -1;
    }

    tr_write_int_tpa(evH_GetTPAs(tpa_pin_def),reg, pin_def, i_value, TR_SECURITY_CODE);
    return FALSE;
  }

  for (int ii = 0; ii < strlen(evH_db_com.tokens[3]); ii++)
      if ((evH_db_com.tokens[3][ii] < '0') || (evH_db_com.tokens[3][ii] > '9')) {
	  dec_num = FALSE;
	  break;
      }
  if(strlen(evH_db_com.tokens[3]) == 0){
      fprintf(evH_file,"ERROR: Please specify the value to be written \n");
      return TRUE;
  }


  if (dec_num) {
    sscanf(evH_db_com.tokens[3], "%d", &i_value);
    TR_DEBUG1(PCBB, BIT_1, FALSE, "decimal value = %d", i_value);
    if (rw_bad_param(reg, pin_def, i_value, TR_NO_FLOAT)) return FALSE;
    if (reg_limits[reg].sp_func != NULL) {  // invoke any special function
        ev_param_union_t param_value;
        param_value.iv = i_value;
        reg_limits[reg].sp_func(reg, pin_def, param_value);
    }
    if (reg_limits[reg].sp_func_1 != NULL) {  // invoke any special function
        reg_limits[reg].sp_func_1(reg, pin_def, i_value, EV_SP_INT);
    }
    tr_write_int_tpa(evH_GetTPAs(tpa_pin_def),reg, pin_def, i_value, TR_SECURITY_CODE);
  }
  else {
    f_value = evH_get_float(evH_db_com.tokens[3]);
    if (f_value == TR_NO_FLOAT) return FALSE;
    TR_DEBUG1(PCBB, BIT_1, FALSE, "value = %g", f_value);
    if (rw_bad_param(reg, pin_def, TR_NO_INT, f_value)) return FALSE;
    if (reg_limits[reg].sp_func != NULL) {  // invoke any special function
        ev_param_union_t param_value;
        param_value.fv = f_value;
        reg_limits[reg].sp_func(reg, pin_def, param_value);
    }
    if (reg_limits[reg].sp_func_1 != NULL) {  // invoke any special function
        reg_limits[reg].sp_func_1(reg, pin_def, f_value, EV_SP_FLOAT);
    }
    tr_write_float_tpa(evH_GetTPAs(tpa_pin_def),reg, pin_def, f_value, TR_SECURITY_CODE);
  }
  return FALSE;
}

/* ***************************************************************************** */

boolean evH_reg_read()
{
  int32 i_value = 0;

  TR_DEBUG0(PCBB, BIT_0, FALSE, "Enter reg_read()");
  boolean pin_def_not_specified = evH_reg_parse(1);

  reg_names reg = (reg_names)evH_reg_name_lookup(evH_db_com.tokens[1]);
  int32 pin_def = evH_get_pin_def(evH_db_com.tokens[2]);
  int tpa_pin_def = pin_def;
  if (pin_def_not_specified) tpa_pin_def = TR_NO_INT;

  TR_DEBUG3(PCBB, BIT_1, FALSE, "pin_def = %-d, tpa_pin_def = %d, evH_GetTPAs(tpa_pin_def) = %d", pin_def, tpa_pin_def, evH_GetTPAs(tpa_pin_def));

  if (rw_bad_param(reg, pin_def, TR_NO_INT, TR_NO_FLOAT)) return FALSE;

  int error_val = TR_NO_INT;

  if (reg == _HWBBUSD)
      i_value  = evC__HWBBUSx (); 
  else
      i_value = tr_read_int(TPA_0, reg, pin_def, &error_val);
  
   fprintf(evH_file, "         [%s.%s] == %d (0x%X)", EV_NS(evH_db_com.tokens[1]), EV_NS(evH_db_com.tokens[2]), i_value, i_value);

  if (reg_limits[reg].min_limit != TR_MIN_PARAM_LIMIT) {
    float f_value = tr_read_float(TPA_0,reg, pin_def);
    fprintf(evH_file, " [ %g ]", f_value);
  }
  fprintf(evH_file, "\n");
  return FALSE;
}

/* ***************************************************************************** */

struct evH_fail_char_struct {
    const char *token;
    const char *help_name;
    ev_RTLS_func_results enum_val;
    boolean status;                  /* TRUE = PASS, FALSE = FAIL */
};

					/* This has to match the ev_RTLS_func_results enum in rtls_bit_codes.h */
static struct evH_fail_char_struct evH_fail_chars[] = {
{	".",	"Don't Care",		  	FR_DONT_CARE,             TRUE	},
{	"0",	"Pass Window Lo",  		PASS_ACTIVE_WINDOW_LOW,   TRUE	},
{	"1",	"Pass Window Hi",		PASS_ACTIVE_WINDOW_HI,    TRUE	},
{	"0",	"Pass Edge Lo / Float",		PASS_EDGE_LOW_FLOAT,      TRUE	},
{	"1",	"Pass Edge Hi / Float",		PASS_EDGE_HI_FLOAT,       TRUE	},
{	"0",	"Pass Edge Lo",			PASS_EDGE_LOW,            TRUE	},
{	"1",	"Pass Edge Hi",			PASS_EDGE_HI,             TRUE	},
{	"~",	"Pass Edge Float",		PASS_EDGE_FLOAT,          TRUE	},
{	"~",	"Pass Float Window",		PASS_FLOAT_WINDOW,        TRUE	},
{	"=",	"Pass Valid Level",		PASS_VALID_LEVEL,         TRUE	},
{	"=",	"Pass Edge Valid",		PASS_EDGE_VALID,          TRUE	},
{	"*",	"Fail Active Window Lo",	FAIL_ACTIVE_WINDOW_LOW,   FALSE	},
{	"-",	"Fail Active Window Hi",	FAIL_ACTIVE_WINDOW_HI,    FALSE	},
{	"*",	"Fail Edge Lo",			FAIL_EDGE_LOW,            FALSE	},
{	"*",	"Fail Edge Lo / Float",		FAIL_EDGE_LOW_FLOAT,      FALSE	},
{	"-",	"Fail Edge Hi",			FAIL_EDGE_HI,	          FALSE	},
{	"-",	"Fail Edge Hi / Float",		FAIL_EDGE_HI_FLOAT,       FALSE	},
{	"F",	"Fail Edge Float",		FAIL_EDGE_FLOAT,          FALSE	},
{	"F",	"Fail Float Window",		FAIL_FLOAT_WINDOW,        FALSE	},
{	"V",	"Fail Valid Level",		FAIL_VALID_LEVEL,         FALSE	},
{	"V",	"Fail Edge Valid",		FAIL_EDGE_VALID,          FALSE	},
{	"?",	"Invalid Result",		FR_INVALID_RESULT,        FALSE	},
{	"D",	"Multiple Fails Per Cycle",	MULTIPLE_STROBES_FAILED,  FALSE	},
{	"P",	"Multiple Passes Per Cycle",	MULTIPLE_STROBES_PASSES,  TRUE	},
{       "n",    "Pass Nondeterministic Format", PASS_NONDETERMINISTIC,    TRUE  }, 
{       "N",    "Fail Nondeterministic Format", FAIL_NONDETERMINISTIC,    FALSE },
{       "L",    "Fail level higher than CVL",   FAIL_LEVEL_HI_THAN_CVL,   FALSE },
{       "H",    "Fail level lower than CVH",    FAIL_LEVEL_LOW_THAN_CVH,  FALSE },
{       "F",    "Fail TriStrobe level > CVH",   FAIL_TRISTROBE_LEVEL_HI_THAN_CVH, FALSE }, 
{       "f",    "Fail Tristrobe level < CVL",   FAIL_TRISTROBE_LEVEL_LOW_THAN_CVL,FALSE }
};

void evH_response_log_help()
{
    fprintf (evH_file,     "  Token            Description\n");
    fprintf (evH_file,     "  -----            ------------------------------------------\n");
    for (int ii = 0; ii < sizeof(evH_fail_chars) / sizeof (struct evH_fail_char_struct); ii++)
	fprintf (evH_file, "    %s		%s\n", EV_NS(evH_fail_chars[ii].token), EV_NS(evH_fail_chars[ii].help_name));
}

const char *evH_get_response_log_token(ev_RTLS_func_results enum_val)
{
    if (enum_val < sizeof(evH_fail_chars) / sizeof (struct evH_fail_char_struct)) {
	tr_assert (enum_val == evH_fail_chars[enum_val].enum_val);
	return evH_fail_chars[enum_val].token;
    }
    else
	return evH_fail_chars[FR_INVALID_RESULT].token;
}


/* ***************************************************************************** */
boolean evH_hsio_sdram()
{
    bool status = false;
#if 1//TX/RX SEQ, SDRAM/BRAM, Pattern/Response logs are supported only for HSIO and only under Linux

    //>>
    fprintf( evH_file, "%s\n\n", HsioMemoryUtils::reportDescription );
    //<<
    
    PatternSdramHsioData sdramData( 
                                evH_file 
                                , evH_db_com.tokens[1]  //pin-group expression string
                                , evH_db_com.tokens[2]  //start location expression string
                                , evH_db_com.tokens[3]  //stop location expression string    
                            );         
    
    //In case of successfull completion the PatternSdramHsioData::DisplayData returns TRUE
    //but the evH_hsio_sdram - FALSE                                                                       
    status = sdramData.DisplayData();  
   
    if( true == status )
    {
        fprintf( evH_file, "\n" );
    }
    
#endif

    return status;      
}

boolean evH_hsio_bram()
{
    //>>the inversed inversedRetValue value will be returned: this is to accommulate all FALSE values
    bool inversedRetValue = false;
#if 1//TX/RX SEQ, SDRAM/BRAM, Pattern/Response logs are supported only for HSIO and only under Linux
  
    //>>
    fprintf( evH_file, "%s\n\n", HsioMemoryUtils::reportDescription );
    //<<

    bool status;
    //Call the TX BRAM dump
    PatternTxBramHsioData bramTxData( 
                            evH_file 
                            , evH_db_com.tokens[1]  //pin-group expression string
                            , evH_db_com.tokens[2]  //start location expression string
                            , evH_db_com.tokens[3]  //stop location expression string    
                        );   
                                                 
    status = bramTxData.DisplayData();  
    
    if( true == status )
    {
        fprintf( evH_file, "\n" );
    }  
    
    //accomulate status values: if status is False, inversedRetValue will become True
    inversedRetValue |= ( !status );  
    
    //Call the RX BRAM dump    
    PatternRxBramHsioData bramRxData( 
                                evH_file 
                                , evH_db_com.tokens[1]  //pin-group expression string
                                , evH_db_com.tokens[2]  //start location expression string
                                , evH_db_com.tokens[3]  //stop location expression string    
                            );  
                                                      
    status = bramRxData.DisplayData();  
    if( true == status )
    {
        fprintf( evH_file, "\n" );
    }    
    
    //accomulate status values: if status is False, inversedRetValue will become True
    inversedRetValue |= ( !status );     

#endif
    //inverse the inversedRetValue: return True if none of the ORed status-values were Falses
    return ( !inversedRetValue );     
}

boolean evH_hsio_tx_sequencer()
{
    bool status = false;

#if 1//TX/RX SEQ, SDRAM/BRAM, Pattern/Response logs are supported only for HSIO and only under Linux

    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE,TRUE)) return (FALSE);
    
    //>>display RX SEQUENCER report description
    fprintf( evH_file, "%s\n\n", HsioSequencerUtil::txSeqFormatDescription ); 
    //<<
    
    HsioTxSequencerData txSeq( 
                                evH_file 
                                , evH_db_com.tokens[1]  //pin-group expression string
                                , evH_db_com.tokens[2]  //start location expression string
                                , evH_db_com.tokens[3]  //stop location expression string    
                            );
                         
    //In case of successfull completion the HsioTxSequencerData::DisplayData returns TRUE 
    //but the evH_hsio_tx_sequencer - FALSE
    status = ( txSeq.DisplayData() ? false : true ); 
    if( true == status )
    {
        fprintf( evH_file, "\n" );
    }
            
#endif
    
    return status;   
}

boolean evH_hsio_rx_sequencer()
{
    bool status = false;

#if 1//TX/RX SEQ, SDRAM/BRAM, Pattern/Response logs are supported only for HSIO and only under Linux

    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE,TRUE)) return (FALSE);
      
    //>>display RX SEQUENCER report description
    fprintf( evH_file, "%s\n\n", HsioSequencerUtil::rxSeqFormatDescription ); 
    //<<
    
    HsioRxSequencerData rxSeq( 
                                evH_file 
                                , evH_db_com.tokens[1]  //pin-group expression string
                                , evH_db_com.tokens[2]  //start location expression string
                                , evH_db_com.tokens[3]  //stop location expression string    
                            );
                         
    //In case of successfull completion the HsioRxSequencerData::DisplayData returns TRUE
    //but the evH_hsio_rx_sequencer - FALSE
    status = ( rxSeq.DisplayData() ? false : true );
    if( true == status )
    {
        fprintf( evH_file, "\n" );
    } 
    
#endif
    
    return status;   
}

boolean evH_hsio_sequencer()
{
    bool status = false;

#if 1//SEQUENCER dump is not supported only for HSIO and only under Linux 
    
    //>>display SEQUENCER report description
    fprintf( evH_file, "%s\n\n", PinSequencesUtil::reportDescription ); 
    //<<
    
    PinBasedSequencesReport sequencesReport( 
                                evH_file 
                                , evH_db_com.tokens[1]  //pin-group expression string
                            );
                            
    status = sequencesReport.DisplayData(); 
    if( true == status )
    {
        fprintf( evH_file, "\n" );
    } 
       
#endif
    
    return status;   
}

boolean evH_response_log()
{
    //>>the inversed inversedRetValue value will be returned: this is to accommulate all FALSE values
    bool inversedRetValue = false;
    bool status;
    //<<

    EvH_FLOG fail_log;
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE,TRUE)) return (FALSE);
    
    //>>Digital pins' Response log display: only fails of Digital pins will be displayed
    status = fail_log.DisplayData(); //this is only for digital-pin display
    
    //accomulate status values: if status is False, inversedRetValue will become True
    inversedRetValue |= ( !status );
    //<<
    //<<Digital pins' Response log display
  
#if 1//TX/RX SEQ, SDRAM/BRAM, Pattern/Response logs are supported only for HSIO and only under Linux
    
    //>>display RX SEQUENCER report description
    fprintf( evH_file, "%s\n\n", ResponseLogUtil::dataLogFormatDescription ); 
    //<<

    //>>Hsio Response log display: only fails of Hsio pins will be displayed       
    ResponseHsioLogData failHsioLog( 
                                evH_file 
                                , evH_db_com.tokens[1]  //pin-group expression string
                                , evH_db_com.tokens[2]  //start location expression string
                                , evH_db_com.tokens[3]  //stop location expression string    
                            );
                            
    status = failHsioLog.DisplayData();  
    if( true == status )
    {
        fprintf( evH_file, "\n" );
    }  
  
    //accomulate status values: if status is False, inversedRetValue will become True
    inversedRetValue |= ( !status );
    //<<
    //<<Hsio Response log display

#endif

    //inverse the inversedRetValue: return True if none of the ORed status-values were Falses
    return ( !inversedRetValue );
}

/* ***************************************************************************** */
        /* This was put here because the define in tester_config.h is incorrect but affects other
           places in enVision that have to be resolved. This needs to be correct here now. The
           following protection should correct itself when tester_config.h is fixed. */
#if EV_MAX_WTM_SIZE < 32768
#undef EV_MAX_WTM_SIZE
#define EV_MAX_WTM_SIZE 32768
#endif


/* ***************************************************************************** */

void EVh_StuffThreadPattern (EVO_TIPattern *SubPat, int t_pin, int trigger_offset, tr_float_t PhaseOffset = TR_NO_FLOAT)
{
}

/* ***************************************************************************** */

boolean evH_toggle()
{
  int t_pin = 0, ii = 0;

  if ((strlen(evH_db_com.tokens[1]) < 1)  || (strlen(evH_db_com.tokens[2]) < 1)) {
      fprintf(evH_file, "correct syntax is \"toggle tester_chan pattern_name\"\n");
      return(FALSE);
  }

  if (sscanf(evH_db_com.tokens[1], "%i", &t_pin) != 1) {
       evH_display_error(evH_db_com.tokens[1], "Bad format for tester channel .. expect integer");
       return(FALSE);
  }

  EVO_TIPattern *SubPat = (EVO_TIPattern *)TR_FindSymbol(evH_db_com.tokens[2], EV_TI_PATTERN);
  if (SubPat == NULL) {
       evH_display_error(evH_db_com.tokens[2], "Pattern not found in symbol table");
       return(FALSE);
  }

  for (ii = 0; ii < MAX_PINS; ii++)
      if (EV_CURTP->GetPinLog(ii) == t_pin)
          if (evH_display_warning(evH_db_com.tokens[1], "Tester channel already in use") == FALSE)
              return(FALSE);
  EVh_StuffThreadPattern (SubPat, t_pin, EVh_USING_TOGGLE);

  fprintf(evH_file, "toggle set to tester channel %d\n", t_pin);
  return(FALSE);
}

/* ***************************************************************************** */

boolean evH_trigger()
{
  if ((strlen(evH_db_com.tokens[1]) < 1)  || (strlen(evH_db_com.tokens[2]) < 1) || (strlen(evH_db_com.tokens[3]) < 1)) {
      fprintf(evH_file, "correct syntax is \"trigger tester_chan pattern_name addr_offset\"\n");
      return(FALSE);
  }

  int t_pin = 0;
  if (sscanf(evH_db_com.tokens[1], "%i", &t_pin) != 1) {
       evH_display_error(evH_db_com.tokens[1], "Bad format for tester channel .. expect integer");
       return(FALSE);
  }

  int offset;
  EVO_TIPattern *SubPat = (EVO_TIPattern *)TR_FindSymbol(evH_db_com.tokens[2], EV_TI_PATTERN);
  if (SubPat == NULL) {
       evH_display_error(evH_db_com.tokens[2], "Pattern not found in symbol table");
       return(FALSE);
  }

  if (sscanf(evH_db_com.tokens[3], "%i", &offset) != 1) {
       evH_display_error(evH_db_com.tokens[3], "Bad format for pattern offset .. expect integer");
       return(FALSE);
  }

  if (t_pin < 0) {					/* find open pin */
	char ValidPins[MAX_TESTER_PINS_ARRAYSIZE];
	memset (ValidPins, char (FALSE), MAX_TESTER_PINS_ARRAYSIZE);
        int ii = 0;
        for ( ii = 0; ii < MAX_PINS; ii++) {
	    int tester_pin = EV_CURTP->GetPinLog(ii);
	    if ((tester_pin >= 0) && (tester_pin < MAX_TESTER_PINS))
		ValidPins[tester_pin] = char (TRUE);
	}
        for (ii = 0; ii < MAX_TESTER_PINS; ii++) {
	    if (ValidPins[ii] == char (FALSE)) {
		t_pin = ii;
		break;
	    }
	}
	if (t_pin < 0) {
	    evH_display_error (evH_db_com.tokens[1], "Unable to find free tester channel for trigger operation");
	    return FALSE;
	}
  }
  else {						/* use one selected */
      for (int ii = 0; ii < MAX_PINS; ii++)
      	  if (EV_CURTP->GetPinLog(ii) == t_pin)
              if (evH_display_warning(evH_db_com.tokens[1], "Tester channel already in use") == FALSE)
                  return(FALSE);
  }

  EVh_StuffThreadPattern (SubPat, t_pin, offset);

  fprintf(evH_file, "trigger set to tester channel %d\n", t_pin);

  return(FALSE);
}

/* ***************************************************************************** */

boolean evH_loop_pat()
{
  boolean error_shutoff = FALSE;

  if (strlen(evH_db_com.tokens[1])) {
     if (strcmp(evH_db_com.tokens[1], "all") == 0)
        error_shutoff = TRUE;
  }
  if (error_shutoff)
     tr_write_int (TSSMODE, ~0, 0xCF, TR_SECURITY_CODE);
  else
     tr_write_int (TSSMODE, ~0, 0xF, TR_SECURITY_CODE);

   return FALSE;
}

/* ***************************************************************************** */

boolean evH_stop_pat()
{

    tr_write_int (TSSMODE, ~0, 0x28B, TR_SECURITY_CODE);
   return FALSE;
}

 /* ***************************************************************************** */

 /* ***************************************************************************** */

boolean evH_pin_setup()
{
  TR_DEBUG3(HARDWARE_SUPPORT, BIT_1, FALSE, "Enter evH_pin_setup(), tokens [1] = %s, [2] = %s, [3] = %s",
            evH_db_com.tokens[1],evH_db_com.tokens[2],evH_db_com.tokens[3]);
  ev_SiteInfo old_active_sites = EV_CURTP->GetActiveSites();
  set_active_sites(EV_CURTP->GetDisplayableSite());
  EVO_AnalogNState analog;
  if      (strcmp(evH_db_com.tokens[2], "PMU") ==0)    analog.PMUDisplay();
  else if (strcmp(evH_db_com.tokens[2], "PS") ==0)     analog.PSDisplay();
  else if (strcmp(evH_db_com.tokens[2], "levels") ==0) analog.LevelsDisplay();
  else if (strcmp(evH_db_com.tokens[2], "pin_state") ==0)  analog.StateDisplay();
  else fprintf( evH_file,"Invalid option selected\n");
  set_active_sites(old_active_sites);

  TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "Exit evH_pin_setup()");
  return (FALSE);
}

/* ***************************************************************************** */
boolean evH_GetStopLabelIsSame()
{
    int pid1 = EVr_PT_NO_PMID;
    int pid2 = EVr_PT_NO_PMID;
    Expr start_label (evH_db_com.tokens[2]);
    Expr stop_label( evH_db_com.tokens[3]);
    if(stop_label.GetFundementalType ()== EXPR_PAT_LABEL){
	EV_Plid Start_Label = start_label.GetPlid ();
	EV_Plid Stop_Label = stop_label.GetPlid ();

	if (Start_Label.Valid ()) 
	    pid1 = pid2 = Start_Label.Pid ();
	if (Stop_Label.Valid ())
	    pid2 = Stop_Label.Pid ();

	if(pid1 != pid2){
	    fprintf(evH_file,"\n Start and Stop locations must be from the same pattern memory.\n");
	    return (TRUE);
	}
    }
    return (FALSE);
}
/* ***************************************************************************** */
boolean evH_CheckNegativeValue()
{
  	if((evH_db_com.tokens[2][0] == '-') || (evH_db_com.tokens[3][0] == '-'))
	{
	  fprintf(evH_file,"\n *******Start and Stop locations must be positive.******\n");
	  return (TRUE);
	}

	return (FALSE);
}
/* ***************************************************************************** */
boolean evH_GetPatMemoryType(EV_PatternType &memory_type, boolean &StartLabelIsLabel, boolean address_allowed,
boolean StartMustBeNumber)
{
  memory_type = EV_PatternType(UTL_LOGIC_PAT, EVP_DigitalId(), EVP_ExecuteNormal);
  StartLabelIsLabel = TRUE;
  Expr start_label( evH_db_com.tokens[2] );
  if ((strlen(evH_db_com.tokens[2]) != 0) && (start_label.GetFundementalType() ==
  EXPR_REAL)) {
	if (address_allowed) {
	  StartLabelIsLabel = FALSE;
	  int error = 0;
	  int ExecModeVal = tr_read_int (TPA_0, EXECMODE, ~0, &error);
	  memory_type = (EV_PatternType) ExecModeVal;
	  return (FALSE);
    }
    else {
	  fprintf(evH_file,"Start must be a label and not number\n");
      return (TRUE);
	}
  }

  if (StartMustBeNumber) {
	fprintf(evH_file,"Start location cannot be a label\n");
	return (TRUE);
  }

  EV_Plid Start_Label = start_label.GetPlid();
  if ( ! Start_Label.Valid() ) {
	fprintf (evH_file,"Invalid start location\n");
	return (TRUE);
  }
  const char *name = Start_Label.PatObjName();
  EVO_TIPattern *Pat = ( EVO_TIPattern * )TR_FindSymbol( name, EV_TI_PATTERN );
  if ( Pat == NULL ) {
	fprintf(evH_file,"Invalid Pattern Name in start label (%s)\n", EV_NS(evH_db_com.tokens[2]));
	return (TRUE);
  }

  memory_type = Pat->GetPatternType ();
  return (FALSE);
}
/* ***************************************************************************** */

boolean evH_vectors()
{

 if (strncmp (evH_db_com.tokens[2], "AutoGen", 7) == 0) {
    EvH_CPM cpm_memory;

    return(cpm_memory.ModeDisplayData());
  }
  EV_PatternType memory_type;
  boolean StartLabelIsLabel = FALSE;
  if (evH_GetPatMemoryType(memory_type, StartLabelIsLabel, FALSE, FALSE)) return (FALSE);

  if (StartLabelIsLabel == true) {
      if(evH_GetStopLabelIsSame()) return (FALSE);
      if(evH_CheckNegativeValue()) return (FALSE);
      EvH_CPM cpm_memory;

      return(cpm_memory.ModeDisplayData());
  }
  else
    {
	if(evH_GetStopLabelIsSame()) return (FALSE);
	if(evH_CheckNegativeValue()) return (FALSE);
        EvH_DPM dpm_memory;

        return(dpm_memory.ModeDisplayData());
    }

  return (FALSE);
}
/* ***************************************************************************** */
boolean evH_cpm()
{
    TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "Enter evH_cpm()");
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE, FALSE)) return (FALSE);
    if(evH_GetStopLabelIsSame()) return (FALSE);
    if(evH_CheckNegativeValue()) return (FALSE);
    EvH_CPM cpm_memory;

    return(cpm_memory.ModeDisplayData());
}
/* ***************************************************************************** */
boolean evH_dpm()
{
    TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "Enter evH_dpm()");
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE,FALSE)) return (FALSE);
    if (StartLabelIsLabel) {
	fprintf(evH_file,"Start label is not in DPM pattern\n");
	return (FALSE);
    }
    if(evH_GetStopLabelIsSame()) return (FALSE);
    if(evH_CheckNegativeValue()) return (FALSE);
    EvH_DPM dpm_memory;

    return(dpm_memory.ModeDisplayData());
}
/* ***************************************************************************** */
/* ***************************************************************************** */
boolean evH_markers()
{
  EV_PatternType memory_type;
  boolean StartLabelIsLabel;
  if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE,TRUE)) return (FALSE);

  EvH_MARKERS markers_memory; 
  return(markers_memory.DisplayData());
}
/* ***************************************************************************** */
boolean evH_ss_markers()
{
  EvH_SS_MARKERS markers_memory;
  return(markers_memory.DisplayData());
}
//* ***************************************************************************** */
boolean evH_pattern_log()
{
    //>>the inversed inversedRetValue value will be returned: this is to accommulate all FALSE values
    bool inversedRetValue = false;
    bool status;
    //<<

    EvH_PAT_LOG pat_log;
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE,TRUE)) return (FALSE);
    
    //>>Digital pins' Pattern log display: only fails of Digital pins will be displayed
    status = pat_log.DisplayData(); //this is only for digital-pin display
    
    //accomulate status values: if status is False, inversedRetValue will become True
    inversedRetValue |= ( !status );
    //<<    
    //<<Digital pins' Pattern log display

#if 1//TX/RX SEQ, SDRAM/BRAM, Pattern/Response logs are supported only for HSIO and only under Linux

    //>>Display PatternLog display format
    fprintf( evH_file, "%s\n\n", PatternLogUtil::patLogFormatDescription );
    //<<
    
    //>>Hsio Pattern log display: only fails of Hsio pins will be displayed
    PatternHsioLogData patternHsioLog( 
                                evH_file
                                , evH_db_com.tokens[1]  //pin-group expression string
                                , evH_db_com.tokens[2]  //start location expression string
                                , evH_db_com.tokens[3]  //stop location expression string         
                            );
                            
    status = patternHsioLog.DisplayData();
    if( true == status )
    {
        fprintf( evH_file, "\n" );
    }    
    
    //accomulate status values: if status is False, inversedRetValue will become True
    inversedRetValue |= ( !status );
    //<<
    //<<Hsio Response log display

#endif

    //inverse the inversedRetValue: return True if none of the ORed status-values were Falses
    return ( !inversedRetValue );  
}
/* ***************************************************************************** */
boolean evH_action_log()
{
  EV_PatternType memory_type;
  boolean StartLabelIsLabel = FALSE;
  if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE,TRUE)) return (FALSE);

  EvH_ACTION_LOG action_log;
  return(action_log.DisplayData());

}
/* ***************************************************************************** */
boolean evH_pattern_select()
{
  TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "Enter evH_pattern_select() ");
  EV_PatternType memory_type;
  boolean StartLabelIsLabel;
  if (evH_GetPatMemoryType(memory_type,StartLabelIsLabel,TRUE, FALSE)) return (FALSE);
  if(evH_GetStopLabelIsSame()) return (FALSE);
  if(evH_CheckNegativeValue()) return (FALSE);
  EvH_PATTERN_SELECT pat_sel;
  return(pat_sel.DisplayData());
}
/* ***************************************************************************** */
boolean evH_apg()
{
    EvH_APG apg;
    return(apg.DisplayData());
}
/* ***************************************************************************** */
//boolean evH_apg_alog()
//{
//  EvH_APGALog apg_alog;
//  return(apg_alog.DisplayData());
//}
///* ***************************************************************************** */
//boolean evH_apg_shadow()
//{
//  EvH_APGShadowMem apg_shadow;
//  return(apg_shadow.DisplayData());
//}
/* ***************************************************************************** */
//boolean evH_apg_scr_mem()
//{
//  EvH_APGScrMem apg_scr_mem;
//  return(apg_scr_mem.DisplayData());
//}
/* ***************************************************************************** */
boolean evH_seq()
{
    EvH_SEQ seq;
    return(seq.DisplayData());
}
/* ***************************************************************************** */
boolean evH_tsint()
{
    int num = atoi (evH_db_com.tokens[1]);

	if((num < -1) || (num > 63))  // currently in VX4 0 thru 63 tsints(one for each PE boards)
	    // -1 to display all TSINTS
	    num = 0;
    fprintf(evH_file, "TSINT set to %d\n", num);
    EvH_Pattern::TSINT_NUM = num;
    return(FALSE);
}


/* ***************************************************************************** */
boolean evH_which_tsint()
{
  fprintf(evH_file, "TSINT selected = %d\n", EvH_Pattern::TSINT_NUM);
  return(FALSE);
}
/* ***************************************************************************** */
boolean evH_domain()
{
  int num = atoi(evH_db_com.tokens[1]);
  if((num < 0) || (num > 5))  // currently only 0 thru 5 domains available.
    num = -1;
  fprintf(evH_file, "DOMAIN set to %d\n", num);
  EvH_Pattern::DOMAIN_NUM = num;
  return(FALSE);
}
/* ***************************************************************************** */
boolean evH_which_domain()
{
  fprintf(evH_file, "DOMAIN selected = %d\n", EvH_Pattern::DOMAIN_NUM);
  return(FALSE);
}
/* ***************************************************************************** */
boolean evH_mode()
{

  char mode_string[100] = "";
  snprintf (mode_string, sizeof(mode_string), "%s", EV_NS(evH_db_com.tokens[1]));
  if (strcmp (mode_string, evh_pattern_mode_cmds[0]) == 0)
    EvH_Pattern::DISPLAY_MODE = EVH_DISPLAY_NORMAL;
  else if (strcmp (mode_string, evh_pattern_mode_cmds[1]) == 0)
    EvH_Pattern::DISPLAY_MODE = EVH_DISPLAY_HFM;
  
  fprintf(evH_file, "DISPLAY_MODE set to %d\n", EvH_Pattern::DISPLAY_MODE);
  return(FALSE);
}
/* ***************************************************************************** */
boolean evH_which_mode()
{

  fprintf(evH_file, "DISPLAY_MODE selected = %s\n", evh_pattern_mode_cmds[EvH_Pattern::DISPLAY_MODE]);
  return(FALSE);
}
/* ***************************************************************************** */

/* ***************************************************************************** */
boolean evH_measured_values()
{
  TR_DEBUG2(HARDWARE_SUPPORT, BIT_1, FALSE, "Enter evH_measured_values(), tokens [1] = %s, [2] = %s, [3] = %s",evH_db_com.tokens[1],evH_db_com.tokens[2]);

//  fprintf(evH_file,"EV_RESULT_SIZE = %d\n",EV_RESULT_SIZE);
//  for (int index = 0; index < EV_RESULT_SIZE; index++)
//  {
//    fprintf(evH_file,"index = %-d, EV_RESULT_PINS(index) = %-d, EV_RESULT_ATTR(index) = %-d",EV_RESULT_PINS(index), EV_RESULT_ATTR(index));
//    if (strcmp(evH_db_com.tokens[1], "FLOAT") == 0) fprintf(evH_file,"EV_RESULT_FLOAT(index) = %-g\n",EV_RESULT_FLOAT(index));
//    else if (strcmp(evH_db_com.tokens[1], "INT") == 0) fprintf(evH_file,"EV_RESULT_INT(index) = %-d\n",EV_RESULT_INT(index));
//  }
//  if (strcmp(evH_db_com.tokens[1], "FLOAT") == 0) fprintf(evH_file,"EV_RESULT_FLOAT(EV_RESULT_SUM) = %-g\n",EV_RESULT_FLOAT(EV_RESULT_SUM));
//  else if (strcmp(evH_db_com.tokens[1], "INT") == 0) fprintf(evH_file,"EV_RESULT_INT(EV_RESULT_SUM) = %-d\n",EV_RESULT_INT(EV_RESULT_SUM));
//
//  TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "Exit evH_measured_values()");
  return (FALSE);
}
