/* cb.h - defines for command buffers.
 *
 * 
 *          Copyright 1988, LTX Corporation
 *
 *  Revision:  
 *              11/04/91    Ruth    - added EXCLUDE_PROTOTYPES
 *              01/28/91    RAH     - modified for C++ ansi
 *              11/20/88    JRH     - create file.
 */

/* requires include/udm.h   */
#ifndef CB_H
#define CB_H   
#ifdef  _LTX_CXX
    extern "C" {
#endif

typedef struct cb_data CB_DATA;
typedef CB_DATA *CB_ID;

#ifndef EXCLUDE_PROTOTYPES
#ifdef _LTX_PROTOTYPES
/* Exported Routines */
extern VOID    cb_clear (CB_ID);
extern VOID    cb_set (CB_ID,TEXT*);
extern VOID    cb_add (CB_ID, TEXT*);
extern VOID    cb_display (CB_ID);                          
#ifndef X_EDITOR
extern BOOL    cb_execute (CB_ID);
#endif
extern BOOL    cb_popup (CB_ID, TEXT*);
extern VOID    cb_menu (CB_ID, WORD);
extern CB_ID   cb_alloc (void);
#ifdef FINISHED
extern VOID    cb_set_udm_id (CB_ID, UDM_ID);
extern UDM_ID  cb_get_udm_id (CB_ID);
extern VOID    cb_set_popdown_rtn (CB_ID, VOID_RTN_PTR);
#endif
#else /* no prototypes */
extern VOID    cb_clear ();
extern VOID    cb_set ();
extern VOID    cb_add ();
extern VOID    cb_display ();
//extern BOOL    cb_execute():
extern BOOL    cb_popup ();
extern VOID    cb_menu ();
extern CB_ID   cb_alloc ();
#ifdef FINISHED
extern VOID    cb_set_udm_id ();
extern UDM_ID  cb_get_udm_id ();
extern VOID    cb_set_popdown_rtn ();
#endif
#endif /* prototypes */
#endif /* EXCLUDE_PROTOTYPES */

/* commands allowed on a command buffer */
#define     CB_CLEAR    1
#define     CB_ADD      2

#ifndef CBITS_OPS_H
#define     CB_SET      3
#endif

#define     CB_DISPLAY  4

/* parameters allowed on a command buffer */
#define     CB_EXECUTE  1
#define     CB_ECHO     2
#define     CB_NO_ECHO  3
#define     CB_POPUP    4
#define     CB_MENU     5       

/* delimeter value of semicolon */
#define     CB_SEMI     1
      
#ifdef  _LTX_CXX
    }
#endif


#endif  /* CB_H */

