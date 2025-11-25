#ifdef CLASS_DOC 
 
NAME
    E_REF - Expression references, list of e_refs, and table of list of e_refs
 
BASE CLASS 
    LIST

SYNOPSIS 
    EREF        EXPR_TBL() 
                PIN_DECL    *operator[] (WORD pin_no)
                PIN_DECL    *decl (WORD pin_no) 
                LCOUNT      object_file_entry (STRM & obj, STS &sts)
                BOOL        spg_lab()
                VOID        read (STRM &strm, STS &sts) 
                VOID        write (STRM &strm, STS &sts) 
                VOID        dump (STRM &strm) 
DATA TYPES 

    E_REF       - E_REFs are structures passed to the TC to allow it to process
                    label expressions in a stack manner.
    E_REF_ELEM  - Dummy E_REFs needed for use with the list class

    E_REF_LIST  - List of E_REFs using list.hxx, not ll.hxx

    E_REF_LIST_TBL - Table (using tbl.hxx) of lists of E_REFS.


DESCRIPTION

        The expressions found in the CPM ucode section of a pattern are sent to the
    TC in a stack oriented structure.  The individual actions, get a label value,
    or add the two top values on the stack are designated by the E_REF class.
        The entire expression is represented by a sequence of these E_REFs and
    is represented by the E_REF_LIST class, which inherits most of its methods from
    the LIST class in classlib.
        All of the expressions in a pattern are held in a table of E_REF_LISTs which
    is the E_REF_LIST_TBL class which has the TBL class from classlib as its base.   

METHODS 

        VOID    E_REF_ELEM::print(VOID *elem, STRM &strm);
            The element specific print routine for the E_REF class.


        WORD    E_REF_ELEM::rtn_flags() 
            Method required by LIST to indicate which methods have element specific
                versions.


        VOID    E_REF::print();
            E_REF specific print routine independent of the LIST mechanism because I 
                couldnt get the element specific routine to work.

        LCOUNT object_file_entry (STRM & obj, STS &sts)

            Writes expression element into stream file 'obj'.

        BOOL E_REF::spg_lab() 

            Returns YES if the label is an spg label, NO otherwise

    VOID read (STRM &strm, STS &sts) 
         
        Reads EXPR_OBJ_ENTRY from the specified strm 
 
    VOID write (STRM &strm, STS &sts) 

        Writes EXPR_OBJ_ENTRY to the specified strm 
 
    VOID dump (STRM &strm) 
 
        Dumps the contents of E_REF to the specified strm. 

SEE ALSO 

    LIST    TBL

KEYWORDS 

NOTES 

    1 - The class E_REF_ELEM is created as an example for the LIST class to use
            as a source of virtual functions.

    2 - The E_REF equivalent structure in the current compiler has bit wide fields. This
            implementation currently uses WORD sizes.  I was concerned when debugging
            that the bit fields might cause problems.  Nothing is depending on the
            sizes in this class so they can be moved back to bits.
            


REVISION HISTORY

    96-03-14    Ken     SPR 5584 - Checked rpt counts - added ER_RPT_SUB
    09-02-94    Ken     Fixed Sun Alignment problems
    02-11-94    alski   Removed quote chars that cause problems on Sun.
    06-15-93    alb     Uncommented ER_BXOR in EREF_OPCODES enum
    04-09-93    JHP     Filled in constructor for E_REF
    12-11-92    Ken     Added is_ext_ref()
    03-08-92    JHP     Added spg_labl(), read(), write() and dump().
    12-16-91    JHP     Removed second definition of eref_opcodes
    12-16-91    Ken     Moved enum definition outside of ifdef _LTX_CXX, modified 
                        EXPR_OBJ_ENTRY to use enum LAB_TYPE for cpm_or_dpm
    12-16-91    JHP     Changed F_STRM to STRM
    11-08-91    EYM     Added s
    09-08-91    EYM     Made it possible this file to be included
                        into C and C++ code.
                        Created EXPR_OBJ_ENTRY structure and included it into E_REF.
                        Added E_REF::object_file_entry()
    06-28-91    JHP     changed type of E_REF.value to LWORD from unsigned to 
                        eliminate warnings in use (should be lword since it 
                        contains 24 bit values)
    06-04-91    JHP     Changed E_REF to no longer inherit from E_REF_ELEM
    05-18-91    Ken     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef E_REFHXX 
#define E_REFHXX

#include <util/ltx_trans_path.h>
#include "include/psym.hxx"



typedef struct expr_obj_entry
    {
    WORD label_ref ALIGN_WORD;       /* Label reference */
    enum LAB_TYPE cpm_or_dpm ALIGN_WORD;      /* label type enum from psym.hxx */
    WORD push_flag ALIGN_WORD;       /* 1 = push value, 0 = perform op without a push */
    WORD opcode ALIGN_WORD;
    LWORD value ALIGN_WORD;          /* 32 bit value or 16 bit pattern # and 16 bit label # */
    } EXPR_OBJ_ENTRY;



/*-f- typedef enum eref_opcodes ------------------------------------------*/

typedef enum eref_opcodes {
    ER_PUSH = 0,         /* Push the resultant onto the expression stack */
    ER_STORE,            /* Store the result in the offset into the pattern specified */
    ER_STORE_HOW,        /* Store the HOW of the resultant at the offset into the pattern */
    ER_ADD,              /* Push the given operand and ADD */
    ER_SUB,              /* Push the given operand and SUBTRACT */
    ER_MUL,              /* Push the given operand and MULTIPLY */
    ER_DIV,              /* Push the given operand and DIVIDE */
/*    ER_BAND,              Bitwise AND */
/*    ER_BOR,               Bitwise OR */
    ER_BXOR,              /* Bitwise XOR */
/*    ER_BNOT,              Bitwise Negation */
/*    ER_LS,                Left shift */
/*    ER_RS,                Right shift */
/*    ER_LR,                Left Rotate */
/*    ER_RR,                Right Rotate */
    ER_NEG,              /* Negation */
    ER_MOD,              /* Modulo */      
    ER_DOT,              /* Dot operator */         
    ER_RPT_SUB           /* Check for a minuend of 0 or 1 before sub -2 */
    }EREF_OPCODES;                                  

#if defined (_LTX_CXX) && !defined (_TC_PMGR)

#include "include/list.hxx"
#include "include/tbl.hxx"

/*-h- class E_REF_ELEM :public LIST_ELEM ---------------------------------*/

class E_REF_ELEM :public LIST_ELEM 
    {
public:
    VOID    print(VOID *elem, STRM &strm);
    WORD    rtn_flags() 
                { return (LIST_ELEM_PRINT); } 
    };

/*-f- class E_REF :public E_REF_ELEM -------------------------------------*/

class E_REF : public EXPR_OBJ_ENTRY
    {
public:
    E_REF()
                    { 
                    label_ref = 0; 
                    cpm_or_dpm = NO_LTYPE;
                    push_flag = 0; 
                    opcode = 0; 
                    value = 0;
                    }
    E_REF(EXPR_OBJ_ENTRY *expr_obj_entry)
                    {
                    *(EXPR_OBJ_ENTRY *)this = *expr_obj_entry;
                    }
    VOID    print();
    LCOUNT object_file_entry (STRM &obj, STS &sts);
    VOID    read (STRM &strm, STS &sts) 
                { strm.read ((EXPR_OBJ_ENTRY *)this, sizeof (EXPR_OBJ_ENTRY), sts, YES); } 
    VOID    write (STRM &strm, STS &sts) 
                { strm.write ((EXPR_OBJ_ENTRY *)this, sizeof (EXPR_OBJ_ENTRY), sts); }
    VOID    dump (STRM &strm) 
                { 
                strm.printf ("label reference           = %d\n", label_ref); 
                strm.printf ("Label type                = %d\n", cpm_or_dpm); 
                strm.printf ("push_flag                 = %d\n", push_flag); 
                strm.printf ("opcode                    = %d\n", opcode); 
                strm.printf ("value                     = %d\n", value); 
                }
    BOOL    spg_lab() 
                { return ((cpm_or_dpm == SPGS_LTYPE) || (cpm_or_dpm == SPGR_LTYPE)); }
    BOOL    is_ext_ref(WORD pn)
        {
        if (label_ref && (pn == (value >> 16)))
            return (YES);
        else   
            return (NO);
        }   
    };
    

extern E_REF_ELEM e_ref_elem;



/*-f- DEFINE_LIST (E_REF *, E_REF_LIST, &e_ref_elem) ---------------------*/

DEFINE_LIST (E_REF *, E_REF_LIST, &e_ref_elem);



/*-f- DEFINE_TBL  (E_REF_LIST) -------------------------------------------*/

DEFINE_TBL (E_REF_LIST);
                  
#endif /* _LTX_CXX */
#endif /* E_REFHXX */
