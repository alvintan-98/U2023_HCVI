/* for pr_laser_hw.c
 *  10-29-91    DRE     cloned from pr_pvi_hw.h
*/

#ifndef PR_LASER_HW_H
#define PR_LASER_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern COUNT  pr_laser_beam_85 (COUNT cur_row, COUNT col);
extern COUNT  pr_laser_cond (COUNT cur_row, COUNT col);
extern COUNT  pr_laser_data_85 (COUNT cur_row, COUNT col);
extern COUNT  pr_laser_manual_85 (COUNT cur_row, COUNT col);
extern COUNT  pr_laser_beam_100 (COUNT cur_row, COUNT col);
extern COUNT  pr_laser_data_100 (COUNT cur_row, COUNT col);
extern COUNT  pr_laser_wafer_100 (COUNT cur_row, COUNT col);
extern BOOL   parse_laser_switches (TOK_LINE *line, STA_TYP *s);

#else /* not_LTX_PROTOTYPES */ 
extern COUNT  pr_laser_beam_85 ();
extern COUNT  pr_laser_cond ();
extern COUNT  pr_laser_data_85 ();
extern COUNT  pr_laser_manual_85 ();
extern COUNT  pr_laser_beam_100 ();
extern COUNT  pr_laser_data_100 ();
extern COUNT  pr_laser_wafer_100 ();
extern BOOL   parse_laser_switches ();

#endif  
extern TEXT_TAB laser_name_tab[];
extern TEXT_TAB laser_galvo_status[];
extern TEXT_TAB laser_trim_term[];
extern TEXT_TAB laser_limit_crossing[];
extern TEXT_TAB laser_temp[];
extern TEXT_TAB laser_collimator[];
extern TEXT_TAB laser_modes[];
extern TEXT_TAB laser_status[];
extern TEXT_TAB laser_wafer_tab[];
extern TEXT_TAB laser_edge_sense[];
extern HTTAB laser_tab[];
extern TEXT_TAB pm_bidir_laser_tab[];

extern RNGS pm_bidir_laser_rng;

#ifdef  _LTX_CXX
    }
#endif          
#endif
