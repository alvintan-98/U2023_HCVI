/* 
 *  ios_subs.h -- Prototype include file for ios_subs.c
 *
 *  Revision History:
 *  
 *  11-11-91    FLB     Altered ios_printf to properly accept a variable number of 
 *                          arguments.
 *  11-05-91    SKIP    Created (ANSI TASK FORCE)
 */
#ifndef IOS_SUBS_H 
#define IOS_SUBS_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#ifndef EXCLUDE_PROTOTYPES
        /* Place object prototypes here */


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */

extern    VOID ios_printf 
    (
    IOS_ID  ios_id,
    TEXT    *format, 
    ...
    );
extern    CLOCK ios_date_modified 
    (
    TEXT    *pname,
    ASTAT   *status
    );
extern    TEXT *ios_readln 
    (
    IOS_ID  id,
    TEXT    *buf,
    LCOUNT  len
    );
extern    TEXT *ios_cond_readln 
    (
    IOS_ID  id,
    TEXT    *buf,
    LCOUNT  len     
    );
extern    UID ios_file_type 
    (
    TEXT    *pname,
    ASTAT   *status
    );
extern    BOOL ios_uids_equal 
    (
    UID uid1,
    UID uid2
    );

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */

extern    VOID ios_printf ();
extern    CLOCK ios_date_modified ();
extern    TEXT *ios_readln ();
extern    TEXT *ios_cond_readln ();
extern    UID ios_file_type ();
extern    BOOL ios_uids_equal ();

#endif /* _LTX_PROTOTYPES */

#endif /* EXCLUDE_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

#endif /* IOS_SUBS_H */




