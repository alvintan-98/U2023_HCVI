/* udm.h - defines for user defined menus.
 *
 * 
 *          Copyright 1988, LTX Corporation
 *
 *  Revision:
 *              11/12/93    Alski   - Removing Apollo Dialog Dependencies.
 *              11/18/91    Ruth    - TASK FORCE ANSI
 *              02/05/91    Ruth    - modified for ansi and c++
 *              06/20/89    JRH     - add IDM_PRINTERS define.
 *              05/08/89    JRH     - add callback routines for menu setup
 *                                    and popdown.
 *              11/20/88    JRH     - create file.
 */
#ifndef UDM_H 
#define UDM_H 

#ifdef OLD_EDITOR
#include <util/ltx_trans_path.h>
#include "include/dpm.h"
#endif

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#define MAX_UDM_NAME_LEN    33 
 
/* commands for a popup */
#define UDM_P_CREATE        1
#define UDM_P_REPLACE       2
#define UDM_P_DELETE        3
#define UDM_P_SHOW          4
#define UDM_P_LIST          5
                              
/* types of popups      */
#define UDM_P_1_OF_N        1
#define UDM_P_STRING        2

/* text for types of popups */
#define UDM_P_1_OF_N_TEXT   "1_of_n"
#define UDM_P_STRING_TEXT   "string"

/* commands for menu entries */
#define UDM_ME_DELETE       1
#define UDM_ME_FIRST        2
#define UDM_ME_LAST         3

/* LTX internal menu types */
#define IDM_CMD_FILES       1
#define IDM_HELP            2
#define IDM_MODULES         3
#define IDM_SD_VARS         4
#define IDM_TEAROFFS        5
#define IDM_PRINTERS        6
                           
/* commands allowed with execute */
#define UDM_ECHO            1
#define UDM_NO_ECHO         2    
                
typedef struct udm_p_data   UDM_P_DATA;
typedef struct udm_data     UDM_DATA;

typedef UDM_P_DATA  *UDM_P_ID;
typedef UDM_DATA    *UDM_ID;

typedef struct udm_me UDM_ME;

typedef BYTE *(*UDM_MENU_SETUP_FCN_PTR)
    (
    TEXT    *title,
    TEXT    *entry_data,
    LCOUNT   size
    );
                        
#ifdef _LTX_PROTOTYPES  

extern UDM_ID    udm_init (void);
extern UDM_P_ID  udm_p_create (UDM_ID udm_id, TEXT *name, WORD type);
extern VOID      udm_p_delete (UDM_ID udm_id, UDM_P_ID udm_p_id);
extern UDM_P_ID  udm_p_replace (UDM_ID udm_id, TEXT *name, WORD type);
extern TEXT     *udm_p_popup (UDM_ID udm_id, UDM_P_ID udm_p_id);
extern VOID      udm_p_set_title (UDM_P_ID udm_p_id, TEXT *title);
extern UDM_P_ID  udm_p_find (UDM_ID udm_id, TEXT *name);
extern WORD      udm_p_get_type (UDM_P_ID udm_p_id);
extern VOID      udm_p_add (UDM_ID udm_id, UDM_P_ID udm_p_id);
extern VOID      udm_me_create (UDM_P_ID udm_p_id, TEXT *entry, WORD pos, TEXT *cmd, WORD echo);
extern VOID      udm_me_delete (UDM_P_ID udm_p_id, TEXT *name);
extern TEXT     *idm_popup (WORD idm_type);
extern UDM_ME   *udm_me_find (UDM_ME *me_head, TEXT *name);
extern VOID      udm_list_me (UDM_ID udm_id, TEXT *name);
extern VOID      udm_list_p (UDM_ID udm_id);
extern TEXT     *udm_type_text (WORD type);
#ifdef OLD_EDITOR
extern VOID      udm_popdown (UDM_ID udm_id);
extern VOID      udm_set_popdown_rtn (UDM_ID udm_id, VOID_RTN_PTR popdown_rtn);
#endif
extern VOID      udm_set_menu_id_rtn (UDM_ID udm_id,  UDM_MENU_SETUP_FCN_PTR  menu_id_rtn);
#ifdef OLD_EDITOR
extern COUNT     led_1_of_n (DPM_ID menu_id);
extern COUNT     led_1_of_n_p (DPM_ID menu_id, JMP_PTR prev_jmp, VOID (*routine)(...));
extern TEXT      *led_string (TEXT *buf, COUNT buflen, DPM_S_DATA *data); 
#else
extern COUNT     led_1_of_n (...);
extern COUNT     led_1_of_n_p (...);
extern TEXT      *led_string (...); 
#endif
extern VOID      led_dpm_msg (const char *format, ...);

#else /* not_LTX_PROTOTYPES */ 
extern UDM_ID    udm_init ();
extern UDM_P_ID  udm_p_create ();
extern VOID      udm_p_delete ();
extern UDM_P_ID  udm_p_replace ();
extern TEXT     *udm_p_popup ();
extern VOID      udm_p_set_title ();
extern UDM_P_ID  udm_p_find ();
extern WORD      udm_p_get_type ();
extern VOID      udm_p_add ();
extern VOID      udm_me_create ();
extern VOID      udm_me_delete ();
extern TEXT     *idm_popup ();
extern UDM_ME   *udm_me_find ();
extern VOID      udm_list_me ();
extern VOID      udm_list_p ();
extern TEXT     *udm_type_text ();
#ifdef OLD_EDITOR
extern VOID      udm_popdown ();
extern VOID      udm_set_popdown_rtn ();
#endif
extern VOID      udm_set_menu_id_rtn ();

#endif  

#ifdef  _LTX_CXX
    }
#endif          

#endif






