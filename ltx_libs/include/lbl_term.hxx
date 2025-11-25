#ifdef CLASS_DOC 
 
NAME
    LBL_TERM     - Pattern compiler equivalent of E_TERM
 
BASE CLASS 

    none

SYNOPSIS 
 
     LBL_TERM ()
     ~LBL_TERM();
    PSYM        *symbol()
    VOID         symbol(PSYM *sym_ptr)
    COUNT        position()
    VOID         position(COUNT pos_val)
    LEX_VAL      type()
    VOID         type(LEX_VAL typ_val)
    LBL_TERM    *right()
    VOID         right(LBL_TERM *right_ptr)
    LBL_TERM    *left()
    VOID         left(LBL_TERM *left_ptr)
    INT          vms_int_val (STS &sts)


DATA_TYPES 

    PSYM        *sym    - Value object of the term.  It will have either a PSYM_CONST type
                            of value for constants AND literals, or it will have a 
                            PSYM_LABEL type of value for labels.
    
    COUNT        pos;   - Position of current token.  Used in error msgs.

    LEX_VAL      typ;   - Type of expression term.

    LBL_TERM    *l;     - Left branch of expression tree.

    LBL_TERM    *r;     - Right branch of expression tree.


DESCRIPTION

        There are two basic types of expressions allowed in a pattern. Constant 
    expressions whose components are all known at compile time (handled by pat_get_expr).
    and expressions involving labels.  The constant expressions can be reduced "on the fly"
    and therefore need no tree structure.  The label expressions are a full tree oriented
    structure since labels have no value until the pattern is loaded.

        The LBL_TERM can have one of three basic types of information:

            LABEL: In this case, the typ is L_IDENT, and the sym->val is a PSYM_LABEL
                    type of object.

            CONSTANT or LITERAL:  The typ for these types of LBL_TERMs is L_ICON, and
                    the sym->val is a PSYM_CONST.  

            OPERATOR:   The typ for these LBL_TERMs is the operators LEX_VAL as gotten
                    from get_tok, and the sym entry is set to NULL.

METHODS 

    LBL_TERM ()
        Sets all entries to zero.


     ~LBL_TERM();


    PSYM    *symbol()
        Returns the address of the sym entry.


    VOID     symbol(PSYM *sym_ptr)
        Sets the address of the sym entry.


    COUNT   position()
        Returns the value of the pos entry.


    VOID    position(COUNT pos_val)
        Sets the value of the pos entry.


    LEX_VAL type()
        Returns the value of the typ entry.


    VOID    type(LEX_VAL typ_val)
        Sets the value of the typ entry.


    LBL_TERM    *right()
        Returns the address of the right term of the tree.


    VOID     right(LBL_TERM *right_ptr)
        Sets the address of the right term of the tree.


    LBL_TERM    *left()
        Returns the address of the left term of the tree.


    VOID     left(LBL_TERM *left_ptr)
        Sets the address of the left term of the tree.

    VOID     print();
        Prints the type and value of the LBL_TERM to stdout


    VOID     print_tree(COUNT indent);
        Prints the entire tree structure branching down from any LBL_TERM point.
    
    INT     vms_int_val(STS &sts)
        Computes value of expression tree while imposing restrictions
        peculiar to vms ucode fields.  (See for lbl_term.cxx for code and
        restrictions.)


SEE ALSO 
    
KEYWORDS 
 
NOTES 

REVISION HISTORY 

    11-Feb-94   alski   Removed quote chars that cause a problem on the Sun.
    06-Jun-93   alb     Added vms_int_val()
    06-Apr-93   Ken     Modified lbl_term destructor
    01-May-91   Ken     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef LBL_TBLHXX 
#define LBL_TBLHXX
 
#include <util/ltx_trans_path.h>
#include "include/symbol.h"
#include "include/psym.hxx"
#include "include/tbl.hxx" 
#include "include/sts.hxx"
 
/*-h- class LBL_TERM -----------------------------------------------------*/

class LBL_TERM 
    { 
    PSYM       *sym;        // Symbol object defined in psym.hxx
    COUNT       pos;        // Position of current token.  Used in error msgs.
    LEX_VAL     typ;        // Type of expression term.
    LBL_TERM   *l;          // Left branch of expression tree.
    LBL_TERM   *r;          // Right branch of expression tree.

public:
 
    LBL_TERM ()
        {
        sym = 0;
        typ = 0;
        l = 0;
        r = 0;
        }
     ~LBL_TERM()    // Allow deleting the root of the tree to remove the tree
        {
        delete l;
        delete r;
        }

    PSYM    *symbol()
        { return (sym); }

    VOID     symbol(PSYM *sym_ptr)
        { sym = sym_ptr; }

    COUNT   position()
        { return (pos); }

    VOID    position(COUNT pos_val)
        { pos = pos_val; }

    LEX_VAL type()
        { return (typ); }

    VOID    type(LEX_VAL typ_val)
        { typ = typ_val; }

    LBL_TERM    *right()
        { return (r); }

    VOID     right(LBL_TERM *right_ptr)
        { r = right_ptr; }

    LBL_TERM    *left()
        { return (l); }

    VOID     left(LBL_TERM *left_ptr)
        { l = left_ptr; }

    VOID     print();

    VOID     print_tree(COUNT indent); 

    WORD      vms_int_val(STS &sts);

    }; 
 
#endif 
