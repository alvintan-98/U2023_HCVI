/* 
 *  laser_stmts.h -- Prototype include file for laser_stmts.c
 *
 *  Revision History:
 *  				04-Nov-91   Wendy	Created 
 *  
 */
#ifndef LASER_STMTS_H 
#define LASER_STMTS_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern   VOID laser_clear_stmts (STMT	*s);
extern   VOID laser_disable_stmts (STMT *s);
extern   VOID laser_enable_stmts (STMT *s);
extern   VOID laser_fast_clear_stmts (STMT *s);
extern   VOID laser_fast_meas_stmts (STMT *s);
extern   VOID laser_fast_read_stmts (STMT *s);
extern   VOID laser_gate_stmts 
	(
	STMT *s, 
	WORD g_state
	);
extern   VOID laser_load_stmts (STMT *s);
extern   VOID laser_move_stmts (STMT *s);
extern   VOID laser_prepare_stmts (STMT   	*s);
extern   VOID laser_pulse_stmts (STMT	*s);
extern   VOID laser_read_stmts (STMT *s);
extern   VOID laser_set_stmts (STMT *s);
extern   VOID laser_start_stmts (STMT *s);
extern   VOID laser_stop_stmts (STMT *s);
extern   VOID laser_store_stmts (STMT	*s);
extern   VOID las_set_beam_opt 
	(
	STMT *s, 
	WORD beam_trim
	);
extern   E_LIST *las_set_beam_from (STMT *s);
extern   E_LIST *trim_to_by_at_opt 
	(
	STMT *s, 
	WORD  *option
	);
extern   E_LIST *bite_clk_qrate_opt 
	(
	STMT *s, 
	E_LIST	*el_lst
	);
extern   E_LIST *suppr_event_opt 
	(STMT *s, 
	E_LIST	*el_head, 
	E_LIST	*el_list
	);
extern   E_LIST *floats_at_opt 
	(
	STMT *s, 
	E_LIST *el_lst,
	WORD option
	);
extern   E_LIST *train_options 
	(
	STMT *s, 
	E_LIST *el_lst
	);
extern   E_LIST *fast_meas_read (STMT	*s);
extern   E_LIST *put_result_into (STMT *s);

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern   VOID laser_clear_stmts ();
extern   VOID laser_disable_stmts ();
extern   VOID laser_enable_stmts ();
extern   VOID laser_fast_clear_stmts ();
extern   VOID laser_fast_meas_stmts ();
extern   VOID laser_fast_read_stmts ();
extern   VOID laser_gate_stmts ();
extern   VOID laser_load_stmts ();
extern   VOID laser_move_stmts ();
extern   VOID laser_prepare_stmts ();
extern   VOID laser_pulse_stmts ();
extern   VOID laser_read_stmts ();
extern   VOID laser_set_stmts ();
extern   VOID laser_start_stmts ();
extern   VOID laser_stop_stmts ();
extern   VOID laser_store_stmts ();
extern   VOID las_set_beam_opt ();
extern   E_LIST *las_set_beam_from ();
extern   E_LIST *trim_to_by_at_opt ();
extern   E_LIST *bite_clk_qrate_opt ();
extern   E_LIST *suppr_event_opt ();
extern   E_LIST *floats_at_opt ();
extern   E_LIST *train_options ();
extern   E_LIST *fast_meas_read ();
extern   E_LIST *put_result_into ();
 
#endif /* _LTX_PROTOTYPES */
 
 
#ifdef _LTX_CXX
    }
#endif

#endif




