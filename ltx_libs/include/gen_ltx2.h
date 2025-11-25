/* 
 * Gen_ltx2.h - Defines types and constants that are related 
 *              to the language.  Not normally used by the compiler 
 *              but most of the internal structures are the same 
 * 
 *              The TC_ types are the internal representations of the 
 *              types in the TC.  They are generally used in to 
 *              represent these types in messages.
 */ 
/*  Revision History:
 *
 *  03-05-02    phud    Removed all ALIGN_WORD macros from struct defs.
 *  08-16-94    Ken     Fixed Sun alignment problem
 *  07-22-94    Ken     Fixed ALIGN_WORD on TEXT    val[2] to ALIGN_BYTE
 *  29-jun-94   sherryl Change ALIGN_WORD to ALIGN_BYTE for byte elements.
 *  05-31-94    alski   Made the structs debuggable on the sun.
 *  03-29-94    alski   Added WORD_ALIGN to structs.
 *  09-16-91    FLB     Added fields tc_lstr, tc_set and tc_list to LTX2_VALUE 
 *                          so that routines in fmt.c can use pointers to it 
 *                          generically without ANSI errors.
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef GEN_LTX2_H
#define GEN_LTX2_H

#include <stdio.h>

#include "include/ltx_std.h"

/* value of a set */ 
struct LTX2_SET_T 
    { 
    BOOL    extend  ;        /* YES indicates to extend 1s else 0s */
    COUNT   setlen  ;        /* length of the set (bits) */
    WORD    *setptr ;        /* pointer to actual constant set 
                                setptr is allocated in words */
    };
typedef struct LTX2_SET_T LTX2_SET;
 
struct TC_SET_T 
    { 
    WORD    len    ;          /* length of set (bits), upper bit is
                                 the extend bit */
    WORD    padding;    
    WORD    val[1] ;          /* first word of bits in the set, the  
                                 number of words present is (len + 15) / 16 */ 
    };
typedef struct TC_SET_T TC_SET;


/* value of a list */
struct LTX2_LIST_T { 
    WORD    list_len ;       /* max length of the list (elements) */
    WORD    *listptr ;       /* pointer to actual constant list */
    };
typedef struct LTX2_LIST_T LTX2_LIST;

struct TC_LIST_T { 
    WORD    len ;            /* length of the list in words */
    WORD    val[1] ;         /* first word in the list, there will 
                               be len words in the list  */
    };
typedef struct TC_LIST_T TC_LIST;

/* value of a string (lstring) */ 
struct LTX2_LSTR_T { 
    COUNT   slen ; 
    TEXT    *sptr ; 
    };
typedef struct LTX2_LSTR_T LTX2_LSTR;
 
typedef struct struct_TC_LSTR { 
    BYTE    maxlen ; /* maximum length of string */ 
    BYTE    len    ; /* current length of string */ 
    TEXT    val[2] ; /* First two bytes in the string, there 
                        be len actual characters in the string, 
                        strings are always padded so that they 
                        are word aligned */                           
    } TC_LSTR; 
 
typedef struct struct_TC_LSTR_H { 
    BYTE    maxlen ;         /* maximum length of string */ 
    BYTE    len    ;         /* current length of string */ 
    } TC_LSTR_H; 


/* value of a group */ 
typedef struct ltx2_grp LTX2_GRP;
struct ltx2_grp { 
    LTX2_GRP    *next;          /* next element in group */    
    TEXT        *name;          /* element name */ 
    LCOUNT      val;            /* element value */ 
    };


/* generic value */
union LTX2_VALUE_T { /* seems no endian issue; type is checked for each case */
    LTX2_SET    set     ;
    LTX2_LIST   list    ;
    LTX2_LSTR   lstr    ;
    TC_LSTR     tc_lstr ;
    TC_SET      tc_set  ;
    TC_LIST     tc_list ;
    LTX2_GRP   *group   ;
    LWORD       lval    ;
    WORD        wval    ;
    DOUBLE      dn      ;
    FLOAT       fn      ;
    };
typedef union LTX2_VALUE_T LTX2_VALUE;

extern    VOID print_ltx2_group 
    (
    LTX2_GRP *grp, 
    FILE *file 
    );


#endif
