/*  args.h     - include file for args.c
 */
/* 
 *          Copyright 1987, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  04-27-88    Dick    - added IMPORT stmts, conditional pad.ins.c
 *  01-28-88    Dale    - move debug macros and flags to debug.h
 *  10-28-87    Dick    - added mm debug switch
 */

/*
 *  Assumes:
 *      include "include/base.h"
 *      include "include/pad.h" or "include/util.h"
 */   

/*
 *  If a program is using PAD_DESC, it will already have included 
 *  'include/pad.h'. 
 *
 *  If not, the following include will allow args.h to still complile and not
 *  burden the program with needing pad.h (back compatiblity).
 */

 
#ifndef ARGS_H 
#define ARGS_H 

/*
 * Argument defines.  Args uses a boolean per flag plus any additional 
 * values needed.
 */  
    
#define ARGS_AUTO_CLOSE     BIT0    /* -ac      auto_close window       */
#define ARGS_BUILD_INFO     BIT1    /* -b       print build info        */
#define ARGS_CMDF           BIT2    /* -cmdf    execute command file    */ 
#define ARGS_HEAD           BIT3    /* -hd      head number             */
#define ARGS_HELP           BIT4    /* -h -?    print usage             */
#define ARGS_INPUT          BIT5    /* -i       input parameter         */ 
#define ARGS_OUTPUT         BIT6    /* -o       output parameter        */
#define ARGS_PAD            BIT7    /* -p       create pad              */
#define ARGS_SHELL          BIT8    /* -s       connect to shell        */
#define ARGS_TESTER         BIT9    /* -t       tester name             */
#define ARGS_WINDOW         BIT10   /* -w       window size             */
#define ARGS_VERBOSE        BIT11   /* -vb      verbose                 */
#define ARGS_PRINTER        BIT12   /* -pr      printer                 */


#ifdef OBSOLETE_ANSI_4_4
/* Exported function calls */
                        
/* Initialization Calls */

extern VOID     args_set_mask (/* LWORD mask */);
extern LWORD    args_get_mask ();

/* Tkn, Get_args support */

extern VOID     args_add_options ();
extern BOOL     is_arg (/* LCOUNT *argc, TEXT **argv[] */);
extern VOID     args_bool_usage ();
extern VOID     args_usage ();
extern VOID     args_bool_dump ();
extern VOID     args_dump (); 

/* Non-Boolean GLobals support */

extern COUNT    args_get_head ();
extern TEXT     *args_get_cmdf ();
extern TEXT     *args_get_input ();
extern TEXT     *args_get_output ();
extern TEXT     *args_get_printer ();
extern TEXT     *args_get_tester ();
extern TEXT     *args_get_tester_dir ();
extern PAD_DESC *args_get_window ();

extern VOID     args_set_tester (/* TEXT *tester */);
extern VOID     args_set_printer (/* TEXT *printer */);
extern VOID     args_set_head (/* COUNT head */);
extern VOID     args_set_window (/* COUNT top, COUNT, left,
                                                COUNT width, COUNT height */);
#else

#ifdef _LTX_CXX
extern "C" {
#endif

extern    BOOL     args_auto_close   ;
extern    BOOL     args_build_info   ;
extern    BOOL     args_pad          ;
extern    BOOL     args_shell        ;
extern    BOOL     args_help         ;
extern    BOOL     args_verbose      ;
                 
extern    BOOL     args_got_cmdf     ;
extern    TEXT     args_cmdf[]       ;
extern    BOOL     args_got_input    ;
extern    TEXT     args_input[]      ;
extern    BOOL     args_got_output   ;
extern    TEXT     args_output[]     ;
extern    BOOL     args_got_tester   ;
extern    TEXT     args_tester[]     ;
extern    TEXT     args_tester_dir[] ;
extern    BOOL     args_got_printer  ;
extern    TEXT     args_printer[]    ;
                              
extern    BOOL     args_got_head     ;
extern    COUNT    args_head         ;
extern    BOOL     args_got_window   ;
extern    PAD_DESC args_window       ;

#ifdef _LTX_PROTOTYPES

extern    VOID args_set_mask 
    (
    LWORD   mask
    );
extern    LWORD args_get_mask ( void );
extern    BOOL is_arg 
    (
    LCOUNT  *argc,
    TEXT    ***argv
    );
extern    VOID args_bool_usage ( void );
extern    VOID args_usage ( void );
extern    VOID args_add_options ( void );
extern    VOID args_bool_dump ( void );
extern    VOID args_dump ( void );
extern    TEXT *args_get_cmdf ( void );
extern    TEXT *args_get_input ( void );
extern    TEXT *args_get_output ( void );
extern    TEXT *args_get_printer ( void );
extern    VOID args_set_printer 
    (
    TEXT    *printer
    );
extern    TEXT *args_get_tester ( void );
extern    TEXT *args_get_tester_dir ( void );
extern    VOID args_set_tester 
    (
    TEXT    *tester
    );
extern    COUNT args_get_head ( void );
extern    VOID args_set_head 
    (
    COUNT   head
    );
extern    PAD_DESC *args_get_window ( void );
extern    VOID args_set_window 
    (
    COUNT   top,
    COUNT   left,
    COUNT   width,
    COUNT   height
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    VOID args_set_mask ();
extern    LWORD args_get_mask ();
extern    BOOL is_arg ();
extern    VOID args_bool_usage ();
extern    VOID args_usage ();
extern    VOID args_add_options ();
extern    VOID args_bool_dump ();
extern    VOID args_dump ();
extern    TEXT *args_get_cmdf ();
extern    TEXT *args_get_input ();
extern    TEXT *args_get_output ();
extern    TEXT *args_get_printer ();
extern    VOID args_set_printer ();
extern    TEXT *args_get_tester();
extern    TEXT *args_get_tester_dir ();
extern    VOID args_set_tester ();
extern    COUNT args_get_head ();
extern    VOID args_set_head ();
extern    PAD_DESC *args_get_window ();
extern    VOID args_set_window ();

#endif
 
#ifdef _LTX_CXX
}
#endif

#endif /* OBSOLETE_ANSI_4_4 */

#endif /* ARGS_H */

