/* for sd_cmds.c
 *  11/15/91    Ruth TASK FORCE ANSI
 *  02/01/91    Ruth created for ansi and c++
*/
#include "include/StatusDisplay.hxx"
#include "include/StatusDisplay.hxx"

#ifndef SD_CMDS_H 
#define SD_CMDS_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern VOID     init_sd_cmds (void);
extern BOOL     sd_cmds (TOK_VAL *tok, TOK_LINE *cmd_line, BOOL *quit);
extern VOID     sd_del_multisites_from_group(StatusPageGroup* grp);
#else /* not_LTX_PROTOTYPES */ 
extern VOID     init_sd_cmds ();
extern BOOL     sd_cmds ();
extern VOID     sd_del_multisites_from_group();
#endif  

extern VOID      memorized_group_has_changed();
extern VOID      memorize_group();
extern VOID      unmemorize_group();

extern char*     get_mallocd_active_site_list(); /* don't forget to free!! */
#ifdef UNUSED_CADENCE
extern char*     get_selected_site_list(); 
#endif // UNUSED_CADENCE
extern char*     get_multisite_selections();
extern int       is_active_site_selected();
extern int       is_printed_for_multisite();
extern void      update_led_active_site_list(BOOL force_update=FALSE,BOOL refresh_display=TRUE);
extern DOUBLE    get_ratio_active_to_max_sites(BOOL update_site_list=FALSE);
extern void      set_printed_for_multisite(BOOL input);
extern void      ignore_next_memorized_change();
extern VOID      apply_sd_site_settings(char* site_list);
extern int       is_site_selected(int site);

#ifdef  _LTX_CXX
    }
#endif          

#endif
