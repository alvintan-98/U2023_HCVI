/* 
**  Util.h contains generally useful macros and type definitions 
**  necessary to use any of the util routines. 
**
**          Copyright 1984 - 1994, LTX Corporation
**
** Revision History:
**
**  02-05-16    phu     Disabled ALIGN_WORD/ALIGN_BYTE macros in struct defs.
**  97-03-18    lembo   SPR 9512 - Added host_nic_versions_match() function.
**  97-03-18    lembo   SPR 9512 - Added get_nic_build_version() function.
**  96-10-10    sherryl SPR 4422 - Added get_build_version() function.
**  95-07-26    rjn     Removed ifdef apollo_target because it was blowing up build
**                          of SUN editor??
**  95-07-25    rjn     Added #ifdef APOLLO_TARGET for sparc_nic project
**  95-07-10    nonny   removed "typedef" from flist struct - SUN gcc compiler
**                      warned that the keyword is not being used
**  14-03-95    sherryl Added default_sim_name()
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  09-19-94    Swt     Temporarily undo previous changs.
**  09-14-94    Swt     Remove sr_text and copyright_text.
**  09-02-94    Ken     Fixed Sun Alignment problems
**  06-08-94    JEC     Put ifndef around definition of ASTAT to allow co-existance
**                      with include/base.h.  This is necessary in 5.0 because the
**                      TCIF enet driver (runs only on apollo nic) requires it.
**  01-27-94    judd    Adding 'btow' macro back in.
**  01-15-94    judd    Ifdef'd around invoke_program for APOLLO_TEMP target.
**  01-14-94    judd    Merging 4.6 and 5.0 versions into one file with
**                         #ifdef's.
**  12-29-93    alski   Changed the prototype of invoke_program. Be sure
**                      to check up on invoke_program since it no longer does
**                      does the Apollo version!
**  12-27-93    alski   Removed the btow() macro since it is in <sys/types.h>.
**                      If you need it, define NEED_BTOW_MACRO.
**  08-27-93    judd    Wrapping use of HP_ALIGN pragma to prevent warnings.
**  01-28-93    jfs     Ported to HPUX: removed non-ANSI code. Added PAD_DESC type
**                          to eliminate dependency on APOLLO.
**  12-10-91    FLB     Moved macro walign to ltx_std.h from here because it is now being
**                          used in dlogfct.c but util.h is not TC compatible.
**                      Added TCOS conditional to cause syntax error when included
**                          in TC code.
**  11/12/91    tga     Added #ifndef BIT31; BIT31 defined in tm_util.h also.
**  10-31-91    JFS     Changed wait to ltx_wait.
**              FLB     Added ... to pgm_invoke's prototype argument list.
**              sherryl Added ... to invoke_back_gnd, pgm_back_gnd, make_ec_ptr and
**                      make_ec_val  prototype argument list.
**  10-10-91    FLB     Changed exit_pgm to accept an LWORD rather than an ASTAT because
**                          it is easier to cast this way.
**  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
**                          properly import functinos otherwise.
**                      Added includes of apollo files needed to resolve definitions.
**  04-24-90    ajb     - added #ifdef util_h
**  05-30-90    JHP     - added ifndef around the bit definitions
**  07-27-88    Dick    - changed JMP_PTR define to a typedef
**  06-17-88    Dick    - added JMP_PTR define
**  04-30-88    Dick    - added ?*_RTN_PTR typedefs
**  02-13-88    Dick    - put apollo defines at bottom and added
**                            IFNDEFs to work with autil headers
*/
 
#ifndef UTIL_H
#define UTIL_H

#include "include/ltx_std.h"
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#ifdef TCOS
    FILE util.h CANNOT BE INCLUDED IN THE TC SOURCE.
#endif /* TCOS */

#ifdef _LTX_CXX
extern "C" {
#endif /* _LTX_CXX */

#include <stddef.h>
   
#ifdef HP_TARGET
#ifdef _HP_ALIGN
#pragma HP_ALIGN DOMAIN_WORD PUSH
#endif /* _HP_ALIGN */
#endif /* HP_TARGET */

/* Filename list structure 
 */ 
typedef struct flist FLIST;
struct flist { 
    FLIST   *next /*ALIGN_WORD*/;    
    TEXT    *fname /*ALIGN_WORD*/; 
    };

/* Pointer to jmp_buf array */

typedef INT *JMP_PTR;
 
/* Typedefs of pointers to routines which return various types */

typedef VOID    (*VOID_RTN_PTR) (void);     /* Ptr to function returning VOID */
typedef WORD    (*WORD_RTN_PTR) (void);     /* Ptr to function returning WORD */
typedef LWORD   (*LWORD_RTN_PTR) (void);    /*              .                 */
typedef COUNT   (*COUNT_RTN_PTR) (void);    /*              .                 */
typedef LCOUNT  (*LCOUNT_RTN_PTR) (void);   /*              .                 */
typedef FLOAT   (*FLOAT_RTN_PTR) (void);
typedef DOUBLE  (*DOUBLE_RTN_PTR) (void);
typedef BOOL    (*BOOL_RTN_PTR) (void);
typedef BYTE    (*BYTE_RTN_PTR) (void);
typedef TEXT   *(*STR_RTN_PTR) (void);      /* Ptr to fcn returning ptr to TEXT */
typedef BYTE   *(*PTR_RTN_PTR) (void);      
 
/*-h-   VOID add_list (first, last, addition) 
 * 
 *      ANY_LIST    *first      - pointer to the first element in 
 *                                the list 
 *      ANY_LIST    *last       - pointer to the last element in 
 *                                the list 
 *      ANY_LIST    *addition   - element to add to the list 
 * 
 *      Adds the specified element to the end of a list.  First 
 *      and last must be NULL if the list is empty.  The list 
 *      must be singly linked (forward) and the pointer to the 
 *      next element must be named 'next'.  Except for those 
 *      restrictions, this macro will append to ANY type of 
 *      list  
 */
#define add_list(first,last,addition) { \
                                      if (last)  \
                                          last->next = addition;  \
                                      else  \
                                          first = addition;  \
                                      last = addition;  \
                                      }
  


/*-h- btow (byt) 
 * 
 *      LWORD       byt     - number of bytes to change to words 
 * 
 *      Btow changes a byte count into a word count rounding up if 
 *      the count is odd. 
 */ 
#define btow(byt)     (((byt) + 1) >> 1)  
      

/*-h-   bit_to_word (bits) 
 * 
 *      LWORD       bits        - number of bits to change to words 
 * 
 *      Bit_to_word changes a bit count into a word count. 
 */ 
#define bit_to_word(bits) (((bits) + 15) / 16)    

 
/*
 *  NOTE: ALL of the following CONSTANTS are for use with Apollo System Calls.
 *        Each of these constants are NOW defined in their autil subsystem
 *        header.  The ifndefs are used so that util.h can be included after
 *        the autil includes, yet still be back compatible with any code
 *        which is not yes using autil.
 */

/* Pascal boolean values */

#ifndef TRUE
#define TRUE    ((BYTE) 0xFF)
#endif

#ifndef FALSE
#define FALSE   ((BYTE) 0)
#endif

/* pascal set type */

#ifndef PASCAL_SET
typedef unsigned int PASCAL_SET;
#endif                  

#ifndef ASTAT
typedef union 
    {
    struct
        {
	BITFIELD4(
        WORD fail   :1,  /* I'm reluctant to add ALIGN_WORD to bit-fields  */
        WORD subsys :7,  /* since it may screw things up...                */
        WORD modc   :8,  /*                                 -bkd           */
	short code /*ALIGN_WORD*/
        )
        } s /*ALIGN_WORD*/;
    signed int all /*ALIGN_WORD*/;
    } ASTAT;
#endif
#define STATUS_T    ASTAT
    
#define status_ok  0L;  

#ifdef TEMP
typedef struct pad_desc_t
    {
    size_t top /*ALIGN_WORD*/;
    size_t left /*ALIGN_WORD*/;
    size_t width /*ALIGN_WORD*/;
    size_t height /*ALIGN_WORD*/;
    } PAD_DESC;       
#endif /* TEMP */
    

/* It seems that this structure is not used in the system */    
typedef struct
    {
    COUNT   len /*ALIGN_WORD*/;
    TEXT    val[80] /*ALIGN_BYTE*/;
    } ARG_T; 

/* constants associated with invoke_program - use PGM_ constants from autil */
    
#define DEFAULT_STREAMS 0
#define NO_STREAMS      -1  
#define MAX_ARGS        32
#define MAX_STREAMS     8       /* apollo restriction at present */

/* Size Constants */ 
#define UTIL_LINE       1024 
#define UTIL_ERR_MSG    1024

extern BOOL check_output_to_stderr;
extern VOID dbg_panic(BOOL, const char *, const char *, ...);
extern VOID add_pset (WORD *set, COUNT size, BYTE val);
extern TEXT *astat_text (ASTAT status );
extern DOUBLE long_cpu_time (void );
extern VOID exit_pgm (LWORD status);
extern ASTAT invoke_back_gnd(TEXT *name, TEXT *args, ...);
extern VOID move_lwords (LWORD *dest, LWORD *source, LCOUNT num);
extern ASTAT pgm_invoke (TEXT *name, LCOUNT argc, TEXT *argv[], LCOUNT sflag, ...);
extern ASTAT pgm_back_gnd (TEXT *name, LCOUNT argc, TEXT *argv[], LCOUNT sflag, ...);
extern VOID ltx_wait (LCOUNT mils);
extern TEXT *astat_code_text(ASTAT status);
extern VOID save_tb (void );
extern VOID alarm_user (TEXT *string);
extern BOOL at_ltx (void );
extern TEXT *default_sim_name(void);
extern TEXT *get_username(void);
extern TEXT *get_user_directory (void);
extern const char *get_build_version(const char *switches);
extern int scan_dir(char *dir_name,
                             char ***list,
                             int (*select)(const char *dir_name,
                                           const char *entry),
                             int (*compare)(const void *, const void *));

extern int testerList(BOOL exclude_sims,
                               char*** list, char** error_message);
extern void freeTesterList(char** list);

extern TEXT *date_time_str(TEXT* buf);
extern TEXT *time_str(TEXT* buf);
extern TEXT *short_build_info(void);
extern char *get_tester_path (char *tester_name, BOOL is_simulator);


extern void evxSetFilesearchPath(char * ltxhome);
extern void set_util_tcid(int tcid);
#ifdef _LTX_CXX
}
#endif /* _LTX_CXX */

#ifdef HP_TARGET
#ifdef _HP_ALIGN
#pragma HP_ALIGN POP
#endif /* _HP_ALIGN */
#endif /* HP_TARGET */

#endif /* UTIL_H */

