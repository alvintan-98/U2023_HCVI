/*  Parse Expressions for Patterns
 *
 *          Copyright 1991, LTX Corporation
 */
/*   
 *   REVISION HISTORY : most recent first
 * 
 *    96-02-29  Ken     Fixed a problem subtracting CONSTANTS subtrahend
 *                         man minuend were reversed!  :)
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732 
 *    95-11-28  jfs     Changed calls to PSYM_CONST::int_val() to pass sts and handle
 *                         error returns for SPR 6766. Also removed three references
 *                         to "crash" in favor of sts.error() calls and NULL returns.
 *    95-11-01  sherryl SPR 7534 - in valid_binary_operator() now check for sets
 *                          and lists on both sides of operator, improved error msg
 *    11/4/93   alb     pat_ufactor: handle casting operators
 *    10/29/93  alb     pat_ufactor: handle '%' when parsing in header
 *                      channel list
 *    07/26/93  alb     implemented "len" function for lists, also added code
 *                      to catch zero-divide in pat_term()
 *    07/20/93  alb     implemented list and set expressions
 *    07/15/93  alb     pat_term: do not coerce to float when dividing constants
 *    07/15/93  alb     pat_set:  support [m..n] where m > n
 *    07/10/93  alb     pat_list: support <:m..n:> where m > n
 *    06/30/91  JHP     Changed call to lookup_sym() to pass sts parameter
 *    06/02/91  JHP     Changed p_ufactor so that it creates a new copy of 
 *                      any constant found when parsing.  Otherwise, deletes 
 *                      later in the program cause the constant in the symbol 
 *                      table to be deleted
 *    03/22/91  EYM   : Created from expr.cxx
 *
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
                        
#include "include/symbol.h"
#include "include/lex.h"       
#include "include/ltx2.h"
#include "include/ltx2_error.h"
#include "include/subs.h"
#include "include/streq.h"                           

#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_expr.hxx"
#include "include/sts.hxx"
#include "include/pat_util.hxx"

/******************************************************************************/

PRIVATE  PSYM_CONST           *pat_variable(SYMBOL *sym, TEXT *name, COUNT pos);
PRIVATE  PSYM_CONST           *pat_factor();
PRIVATE  PSYM_CONST           *pat_term();
PRIVATE  PSYM_CONST           *pat_ufactor();
/******************************************************************************/

/******************************************************************************/
/*
 *  EXPRESSIONS:
 *
 *  Expression      ::= Term {AddOp Term}
 *
 *  Term            ::= Factor {MulOp Factor}
 *
 *  Factor          ::= ['+'|'-'|'~']Ufactor
 *
 *  Ufactor         ::= VarId 
 *                  |   Constant 
 *                  |   '('Expression')'
 *                  |   [set]
 *                  |   <:list:>
 *                  |  len VarId
 *                  |  len <:list:>
 *                            
 *  AddOp           ::= '+' | '-' | '|'
 *
 *  MulOp           ::= '*' | '/' | '&'
 *
 *  Arithmetic expressions in patterns consist of Ufactors (see above).
 *  If a member is an identifier Ufactor function gets its value, so
 *  before the identifier could appear in an expression it should be
 *  declared in 'const' statement.
 *  Function pat_get_expr() returns a pointer to the resulting PSYM_CONST
 *  object. If there were no Ufactor pat_get_expr() returns an error.
 */
 

PRIVATE BOOL valid_binary_operator
    (LEX_VAL oper, PSYM_CONST *left, PSYM_CONST *right, STS &sts); 


/*  set of MulOps  */
PRIVATE LEX_VAL pat_mul_set[] = {MULTIPLY_OP, DIVIDE_OP, BIT_AND_OP, 0};

/*  set of AddOps  */
PRIVATE LEX_VAL pat_add_set[] = {ADD_OP, SUBTRACT_OP, BIT_OR_OP, 0}; 

#define NUMERIC_TYPE(t) (((t) == INT_TYPE) || ((t) == REAL_TYPE)) 

// following constants are used in set_not() below
const int  DEF_SET_SIZE      = 16;     // bit size increment for representing sets
const int  LN_2_DEF_SET_SIZE =  4;     // log-base-2 of DEF_SET_SIZE

// set and list operations

PRIVATE PSYM_CONST *set_oper (LEX_VAL oper, PSYM_CONST *left, PSYM_CONST *right, STS &sts);
PRIVATE PSYM_CONST *pat_set_not (PSYM_CONST *aset_const, STS &sts);
PRIVATE PSYM_CONST *list_oper (LEX_VAL oper, PSYM_CONST *left, PSYM_CONST *right, STS &sts);
PRIVATE PSYM_CONST *list_len_func (STS &sts);

/*-h-   PSYM_CONST *p_ufactor (STS &sts)
 *
 *      STS   &sts  - returned status 
 *
 *      Parses an unsigned factor.  Returns a pointer to
 *      the unsigned factor value of PSYM_CONST type.
 * NOTE:               
 */

PRIVATE PSYM_CONST *pat_ufactor(STS &sts)
    {

    FAST LEX_VAL    t;
    TEXT            name[MAX_TC_NAME_LEN+1];
    PSYM            *sym;
    PSYM_CONST      *pat_val= NULL;
    PSYM_CONST      *new_pat_val;
    KSET            *set_ref;                
    WORD_LIST       *list_ref; 
    extern BOOL     parsing_header; // declared in pat_hdr.cxx
                                    // set in PAT_HDR::parse 


    if (parsing_header)
        {
        while (found (O_PERCENT))
            if (found (O_COMMA));
        }

    switch (t = get_tok()) 
        {
        case L_IDENT:          
            strcpy (name, curval.vals.id); 

            if (streq_nc (name, "len"))
                {
                pat_val = list_len_func (sts);
                if (!sts.ok())
                    return NULL;
                break;
                }

            // lookup in symbol table 

            sym = pc_info->lookup_sym(name, sts);   
            if (!sts.ok())
                return (NULL);

            // check the type of the symbol; only constants are valid

            if( (sym->val->psym_type()) != CONST_PTYPE)
                {
                sts.error (BAD_TYPE,"%s should be of constant type", name);            
                return(NULL);
                }

          //create a constant to return 
            pat_val = new PSYM_CONST (*(PSYM_CONST *)sym->val);
            break;

        case L_ICON:
            pat_val = new PSYM_CONST(curval.vals.val);
            break;
                    
        case L_DCON:
        case L_FCON:
            pat_val = new PSYM_CONST(curval.vals.dn);
            break;

        case O_LBRACK:    
            {
            set_ref = pat_set(sts);
            if(!sts.ok())
                return(NULL);
            pat_val = new PSYM_CONST(*set_ref); 
            break;
            }

        case LLIST_OP: 
            {                  
            list_ref = pat_list(sts);
            if (!sts.ok())
                return(NULL);
            pat_val = new PSYM_CONST(*list_ref); 
            break;
            }


        case O_LPAREN:
            pat_val = pat_get_expr(sts);
            if(!sts.ok())
                return(NULL);
                                
            if(!pat_need(O_RPAREN,sts))
                return(NULL);

            break; 

        case K_INTEGER:  
            pat_val = pat_get_expr (sts);
            if (!sts.ok())
                return NULL;
            if (pat_val->type() == INT_TYPE)
                new_pat_val = new PSYM_CONST ((LCOUNT)pat_val->int_val(sts)); 
            else if (pat_val->type() == REAL_TYPE)
                new_pat_val = new PSYM_CONST ((LCOUNT)pat_val->real_val(sts));
            else
                {
                sts.error (BAD_EXPRESSION, "Illegal use of 'integer'");
                return NULL;
                }
            delete pat_val;
            if (!sts.ok())
                {
                delete new_pat_val;
                return NULL;
                }
            return new_pat_val;

        case K_WORD:
            pat_val = pat_get_expr (sts);
            if (!sts.ok())
                return NULL;
            if (pat_val->type() == INT_TYPE)
                new_pat_val = new PSYM_CONST ((WORD)pat_val->int_val(sts)); 
            else if (pat_val->type() == REAL_TYPE)
                new_pat_val = new PSYM_CONST ((WORD)pat_val->real_val(sts));
            else
                {
                sts.error (BAD_EXPRESSION, "Illegal use of 'word'");
                return NULL;
                }
            delete pat_val;
            if (!sts.ok())
                {
                delete new_pat_val;
                return NULL;
                }
            return new_pat_val;

        case K_UNSIGNED:
            pat_val = pat_get_expr (sts);
            if (!sts.ok())
                return NULL;
            if (pat_val->type() == INT_TYPE)
                new_pat_val = new PSYM_CONST ((LWORD)pat_val->int_val(sts)); 
            else if (pat_val->type() == REAL_TYPE)
                new_pat_val = new PSYM_CONST ((LWORD)pat_val->real_val(sts));
            else
                {
                sts.error (BAD_EXPRESSION, "Illegal use of 'lword'");
                return NULL;
                }
            delete pat_val;
            if (!sts.ok())
                {
                delete new_pat_val;
                return NULL;
                }
            return new_pat_val; 

        case K_SHORT:
            pat_val = pat_get_expr (sts);
            if (!sts.ok())
                return NULL;
            if (pat_val->type() == INT_TYPE)
                new_pat_val = new PSYM_CONST ((COUNT)pat_val->int_val(sts)); 
            else if (pat_val->type() == REAL_TYPE)
                new_pat_val = new PSYM_CONST ((COUNT)pat_val->real_val(sts));
            else
                {
                sts.error (BAD_EXPRESSION, "Illegal use of 'short'");
                return NULL;
                }
            delete pat_val;
            if (!sts.ok())
                {
                delete new_pat_val;
                return NULL;
                }
            return new_pat_val; 

        case K_FLOAT:
            pat_val = pat_get_expr (sts);
            if (!sts.ok())
                return NULL;
            if (pat_val->type() == INT_TYPE)
                new_pat_val = new PSYM_CONST ((FLOAT)pat_val->int_val(sts)); 
            else if (pat_val->type() == REAL_TYPE)
                new_pat_val = new PSYM_CONST ((FLOAT)pat_val->real_val(sts));
            else
                {
                sts.error (BAD_EXPRESSION, "Illegal use of 'float'");
                return NULL;
                }
            delete pat_val;
            if (!sts.ok())
                {
                delete new_pat_val;
                return NULL;
                }
            return new_pat_val; 

        case K_DOUBLE:
            pat_val = pat_get_expr (sts);
            if (!sts.ok())
                return NULL;
            if (pat_val->type() == INT_TYPE)
                new_pat_val = new PSYM_CONST ((DOUBLE)pat_val->int_val(sts)); 
            else if (pat_val->type() == REAL_TYPE)
                new_pat_val = new PSYM_CONST ((DOUBLE)pat_val->real_val(sts));
            else
                {
                sts.error (BAD_EXPRESSION, "Illegal use of 'double'");
                return NULL;
                }
            delete pat_val;
            if (!sts.ok())
                {
                delete new_pat_val;
                return NULL;
                }
            return new_pat_val; 
            
                                    
        default:
            back_tok(t);
            sts.error(BAD_EXPRESSION, "Expression is expected");
            return(pat_val);
        }

    return (pat_val);
    }
 

/*-h-   PSYM_CONST *pat_factor(STS &sts)
 *
 *      STS   &sts  - returned status 
 *
 *  Parses a factor, returns a pointer to the resulting PSYM_CONST
 */

PRIVATE PSYM_CONST *pat_factor(STS &sts)
    {
    PSYM_CONST  *p, *p1;

    if (found(O_PLUS)) 
        {
        p = pat_ufactor(sts);
        if(!sts.ok())
            return(NULL);
        } 

    else if (found (BIT_NOT_OP))
        {
        p1 = pat_ufactor (sts);
        if (!sts.ok())
            return NULL;
         
        if (p1->type() != SET_TYPE)
            {
            sts.error (BAD_EXPRESSION, "Illegal operator: '~'");
            delete p1;
            return NULL;
            }

        p = pat_set_not (p1, sts);
        delete p1;
        }

    else if (found(SUBTRACT_OP))
             {
             p = pat_ufactor(sts);                
             if(!sts.ok())
                 return(NULL);

             if( !NUMERIC_TYPE(p->type()))
                 {
                 sts.error(BAD_EXPRESSION, "Illegal negation operator");
                 return(NULL);
                 }
             else
                 {
                 LCOUNT ival;
                 DOUBLE rval;
                 // create new PSYM_CONST with negative value
                 if(p->type() == INT_TYPE)
                     {
                     ival = p->int_val(sts);
                     if (!sts.ok())
                         {
                         delete p;
                         return(NULL);
                         }
                     p->int_val(sts) = - ival;
                     }
                 else 
                     {
                     rval = p->real_val(sts);
                     if (!sts.ok())
                         {
                         delete p;
                         return(NULL);
                         }
                     p->real_val(sts) = - rval;
                     }
                 return(p);
                 }
             }
         else     // no unary + or -
             {
             p = pat_ufactor(sts);  
             if(!sts.ok())
                 return(NULL);
             }
    return (p);
    }


/*-h-   PSYM_CONST *pat_term(STS &sts)
 *
 *      STS   &sts  - returned status 
 *
 *      Parse a term.  Returns a pointer to the resulting PSYM_CONST
 *
 */

PRIVATE PSYM_CONST *pat_term(STS &sts)
    {
    FAST PSYM_CONST *left_p, *right_p, *p ;
    FAST LEX_VAL t;  
        
    p =  pat_factor(sts);
    if(!sts.ok())
        return(NULL);

    while (inset(t = get_tok(), pat_mul_set))
        {                                    
        left_p = p;

        // get the second operand

        right_p = pat_factor(sts);
        if(!sts.ok())
            return(NULL); 

        if (!valid_binary_operator (t, left_p, right_p, sts))
            return NULL;

        // create new PSYM_CONST value 

        if (p->type() == SET_TYPE)
            {
            p = set_oper (t, left_p, right_p, sts);
            if (!sts.ok()) return NULL;
            }

        else if (p->type() == LIST_TYPE)  // can't really happen - no such operators
            {
            p = list_oper (t, left_p, right_p, sts);
            if (!sts.ok()) return NULL;
            }

        else  // numeric type
            {

            if(t == MULTIPLY_OP)
                {
                if((right_p->type() != REAL_TYPE)  && (left_p->type() != REAL_TYPE) )
                    {
                    LCOUNT lival, rival;

                    lival = left_p->int_val(sts);
                    rival = right_p->int_val(sts);
                    p = new PSYM_CONST(rival * lival);
                    }
                
                else 
                    {
                    DOUBLE ldval, rdval;
                    
                    ldval = left_p->real_int_val(sts);
                    rdval = right_p->real_int_val(sts);
                    p = new PSYM_CONST(rdval * ldval);
                    }
                
                }   // end if t == MULTIPLY_OP

            else    // t == DIVIDE_OP
                {
                if((right_p->type() != REAL_TYPE)  && (left_p->type() != REAL_TYPE) )
                    {
                    LCOUNT lival;
                    LCOUNT rival = right_p->int_val(sts);

                    if (!sts.ok()) return NULL;
                    if (rival == 0)
                        {
                        sts.error (STS_ERROR, "Divide by zero");
                        return NULL;
                        }
                    lival = left_p->int_val(sts);
                    if (!sts.ok()) return NULL;
                    p = new PSYM_CONST(lival / rival);
                    }
                else 
                    {
                    DOUBLE ldval;
                    DOUBLE rdval = right_p->real_int_val(sts);
                    if (!sts.ok()) return NULL;
                    if (rdval == 0.0)
                        {
                        sts.error (STS_ERROR, "Divide by zero");
                        return NULL;
                        }
                    ldval = left_p->real_int_val(sts);
                    if (!sts.ok()) return NULL;
                    p = new PSYM_CONST(ldval / rdval);
                    }
                }   // end if t == DIVIDE_OP 

            }  // else numeric type

        // delete operands
        delete left_p;
        delete right_p;

        }    // while

    back_tok(t);
    return (p); 
    }

/*-h-   PSYM_CONST *pat_get_expr (STS &sts)
 *                                   
 *      STS   &sts  - returned status 
 *
 *      Parse a pattern expression.  Returns a pointer to the
 *      resulting PSYM_CONST object.
 */

PSYM_CONST *pat_get_expr(STS &sts)
    {
    FAST PSYM_CONST *left_p, *right_p, *p ;
    FAST LEX_VAL t;  
        
    p =  pat_term(sts);
    if(!sts.ok())
        return(NULL);

    while (inset(t = get_tok(), pat_add_set)) 
        {
        left_p = p;
        // save operation

        // get the second operand

        right_p = pat_term(sts);
        if(!sts.ok())
            return(NULL); 

        if (!valid_binary_operator (t, left_p, right_p, sts))
            return NULL;

        // create new PSYM_CONST value 

        if (p->type() == SET_TYPE)
            {
            p = set_oper (t, left_p, right_p, sts);
            if (!sts.ok()) return (NULL);
            }
        else if (p->type() == LIST_TYPE)  
            {
            p = list_oper (t, left_p, right_p, sts); 
            if (!sts.ok()) return (NULL);
            }
        else  // numeric type
            {

            if(t == ADD_OP) 
                {
                if((right_p->type() != REAL_TYPE)  && (left_p->type() != REAL_TYPE) )
                    {
                    LCOUNT lival;
                    LCOUNT rival = right_p->int_val(sts);
                    if (!sts.ok()) return NULL;
                    lival = left_p->int_val(sts);
                    if (!sts.ok()) return NULL;
                    p = new PSYM_CONST(rival + lival);
                    }
                
                else 
                    {
                    DOUBLE ldval;
                    DOUBLE rdval = right_p->real_int_val(sts);
                    if (!sts.ok()) return NULL;
                    ldval = left_p->real_int_val(sts);
                    if (!sts.ok()) return NULL;
                    
                    p = new PSYM_CONST(rdval + ldval);

                    }
                }   // end t == ADD_OP

            else    // t == SUBTRACT_OP
                {
                if((right_p->type() != REAL_TYPE)  && (left_p->type() != REAL_TYPE) )
                    {
                    LCOUNT lival;
                    LCOUNT rival = right_p->int_val(sts);
                    if (!sts.ok()) return NULL;
                    lival = left_p->int_val(sts);
                    if (!sts.ok()) return NULL;
                    p = new PSYM_CONST(lival - rival);
                    }
                
                else 
                    {
                    DOUBLE ldval;
                    DOUBLE rdval = right_p->real_int_val(sts);
                    if (!sts.ok()) return NULL;
                    ldval = left_p->real_int_val(sts);
                    if (!sts.ok()) return NULL;
                    
                    p = new PSYM_CONST(ldval - rdval);
                    }
                
                }   // end t == SUBTRACT_OP 

            }  // else numeric type

        // delete operands
        delete left_p;
        delete right_p;

        }   //while
    back_tok(t);

    return (p);
    }

/*-h-   KSET *pat_set (STS& sts) 
 *
 *      STS   &sts  - returned status  
 *
 *      Pat_set parses a set for patterns and returns a pointer 
 *      to KSET structure . Each element in the set should be a
 *      constant. An opening bracket is assummed to have been
 *      already read. If the set is empty pat_set() returns a 
 *      pointer to KSET of 16 bits size with all bits set to 0
 */ 
 
KSET *pat_set (STS& sts)

    { 
    LCOUNT         max_con = 0;                // size of set 
    LCOUNT         cur_con = 0;               // upper value of range
    LCOUNT         left_con = 0;             //stating value of range, or a single member
    LCOUNT         swap;
    KSET          *set;
    LCOUNT         index;
    LEX_VAL        t;

    // check for an empty set
    if ((t = get_tok()) == O_RBRACK) 
        {
        set = new KSET();                     
        return(set);
        }

    back_tok (t);

    //parse the set

    max_con = left_con = pat_get_int(MAX_SET_LEN, 1, sts);

    if(!sts.ok())
        return(0);

    // create set of max_con size

    set = new KSET((WORD)max_con);             

    // set max_con's bit
    
    set->set_bit((WORD)max_con);

    while (((t = get_tok()) == O_COMMA) || (t == O_DOTDOT))
        { 
        if (t == O_DOTDOT) 
            {
            cur_con = pat_get_int(MAX_SET_LEN, 1, sts);

            if(!sts.ok())
                return(0);

            if (cur_con < left_con) 
                {
                //sts.error(BAD_SET_CONST, "Upper constant of the range in set is less the lower constant");
                //return(NULL); 
                swap = cur_con;
                cur_con = left_con;
                left_con = swap;
                }
                              
            //      enlarge the set, if needed

            if( cur_con > max_con )
                {
                max_con = cur_con;                
                set->set_size((WORD)max_con);
                }

            // set bits in data

            for(index = left_con; index <= cur_con; index++)
                set->set_bit((WORD)index);

            left_con = cur_con;

            }          // end O_DOTDOT 
        


        else    // not range operator 
            {
            left_con = pat_get_int(MAX_SET_LEN, 1, sts);

            if(!sts.ok())
                return(0);

            //      enlarge the set, if needed

            if (left_con > max_con )      
                {
                max_con = left_con;
                set->set_size((WORD)max_con);
                }

            set->set_bit((WORD)left_con);

            }          // end not range operator

        }              // end while

    back_tok (t);
        
    if(!pat_need(O_RBRACK,sts))
        return(NULL);

    return (set); 
    }

/*-h-   WORD_LIST *pat_list (STS & sts)
 *
 *      STS   &sts  - returned status  
 *
 *      Pat_list parses a list for patterns and returns a pointer 
 *      to WORD_LIST structure . Each element in the list should
 *      be a constant. The opening angle bracket is assummed 
 *      to have been already read. If the list is empty returns
 *      a pointer to the empty WORD_LIST structure.
 * 
 */ 
 
WORD_LIST *pat_list (STS& sts)

    { 
    LCOUNT       left_con;             //stating value of range, or a single member
    LCOUNT       cur_con;              // upper value of range
    LEX_VAL      t;
    WORD_LIST   *list;
    LCOUNT       index;

    //check for empty list

    if ((t = get_tok()) == RLIST_OP)
        {
        list = new WORD_LIST();
        return (list);
        }

    back_tok (t);

    // parse the list

    left_con = pat_get_int(MAX_WORD, 0, sts);

    if(!sts.ok())
        return(NULL);

    // create list with max_con as the first element

    list = new WORD_LIST((WORD) left_con);

    while (((t = get_tok()) == O_COMMA) || (t == O_DOTDOT))
        { 
        if (t == O_DOTDOT) 
            {                      
            cur_con = pat_get_int(MAX_WORD, 0, sts);

            if(!sts.ok())
                return(NULL);

            // append the words to the list; the left_con is in the list already
                                        
            if (cur_con < left_con) 
                for (index = left_con - 1; index >= cur_con; index--)
                    list->append ((WORD)index); 

            else if (cur_con > left_con)
                for(index = left_con + 1; index <= cur_con; index++)
                    list->append((WORD)index); 

            // else if (cur_con == left_con)
            // do not add another element to list
            // <:1..1:> is a 1-element list but
            // <:1,1:>  is a 2-element list.

            left_con = cur_con;

            }            // end of O_DOTDOT

        else    // not range operator 
            {

            left_con = pat_get_int(MAX_WORD, 0, sts);

            if(!sts.ok())
                return(NULL);
            
            // append the word to the list

            list->append((WORD)left_con);            

            }

        }                // end of while 

    back_tok (t); 
        
    if(!pat_need(RLIST_OP,sts))
        return(NULL);

    return (list); 
    }

/*-h-   LCOUNT pat_get_int (LCOUNT max, LCOUNT min, STS& sts) 
 *
 *      LCOUNT max  - maximum integer value
 *      LCOUNT min  - minimum integer value
 *
 *      STS   &sts  - returned status  
 *
 *      Pat_get_int parses and returns an integer in the max-min range.
 *      If the integer is out of range, returns an error
 */ 

LCOUNT pat_get_int(LCOUNT max, LCOUNT min, STS& sts)
    {
    PSYM_CONST  *con;           
    LCOUNT        number;

    con = pat_get_expr(sts);         

    if(!sts.ok())
        return(0);

    if( (con ->type()) != INT_TYPE)
        {
        sts.error(BAD_CONST, "Only integers are valid ");
        return(0);
        }               

    number = con->int_val(sts);
    if (!sts.ok()) return 0;
                            
    if(!check_int(number,max, min, sts))
        return(0);

    return(number);
    
    }

/*-h-  BOOL check_int (LCOUNT number,LCOUNT max, LCOUNT min, STS& sts) 
 *                     
 *      LCOUNT number - the number to check
 *      LCOUNT max    - maximum limit
 *      LCOUNT min    - minimum limit
 *
 *      STS   &sts  - returned status  
 *
 *      check_int checks if an integer in the max-min range.
 *      If the integer is out of range, returns NO 
 *      and an error text in sts
 */ 

BOOL check_int(LCOUNT number, LCOUNT max, LCOUNT min, STS& sts)
    {
    if( (number < min) || ( number > max) )
        {
        sts.error(BAD_CONST, "Constant %d is out of range", number);
        return(NO);
        }

    return(YES);
    }
 
/*-h-   BOOL valid_binary_operator (oper, left, right, sts)
 *      LEX_VAL oper            -- operator being checked
 *      PSYM_CONST *left, right -- operands
 *      STS &sts                -- error object
 *
 *  Checks for invalid use of operators.  Returns NO and error in sts if
 *  invalid use detected.   Returns YES otherwise.
 */ 

PRIVATE BOOL valid_binary_operator (LEX_VAL oper, PSYM_CONST *left, 
                                    PSYM_CONST *right, STS &sts)
    {
    COUNT left_type = left->type();
    COUNT right_type = right->type(); 
    char op;

    if ((left_type == SET_TYPE && right_type != SET_TYPE) ||
        (left_type != SET_TYPE && right_type == SET_TYPE))
        {
        sts.error (BAD_EXPRESSION, 
                   "set is not compatible with other types in expression");
        return NO;
        }

    if ((left_type == LIST_TYPE && right_type != LIST_TYPE) ||
        (left_type != LIST_TYPE && right_type == LIST_TYPE))
        {
        sts.error (BAD_EXPRESSION, 
                   "list is not compatible with other types in expression");
        return NO;
        }

   switch (oper)
        {
        case ADD_OP:
            if (left_type == SET_TYPE)
                {
                sts.error (BAD_EXPRESSION,
                           "Illegal operator: '+'");
                return NO;
                }
            break;

        case SUBTRACT_OP:
            break;

        case BIT_AND_OP:
        case BIT_OR_OP:
            if (oper == BIT_AND_OP)
                op = '&';
            else
                op = '|';

            if (left_type == LIST_TYPE)
                {
                sts.error (BAD_EXPRESSION,
                           "Illegal operator: '%c'", op);
                return NO;
                }
            if (left_type == REAL_TYPE || right_type == REAL_TYPE)
                {
                sts.error (BAD_EXPRESSION,
                           "Illegal operator: '%c'", op);
                return NO; 
                }
            break; 
        
        default:
            if (!(NUMERIC_TYPE(left_type)) || !(NUMERIC_TYPE(right_type)))
                {
                sts.error (BAD_EXPRESSION,
                           "Illegal operator");
                return NO;
                }

        } // switch

    return YES;
    }


/*-h-   PSYM_CONST *set_oper (oper, left, right, sts)
 *      PSYM_CONST *left, *right  -- set operands
 *
 *  Creates a set constant obtained by applying the operator 'oper' to  
 *  the set constants passed as arguments.  Type and operator checking is 
 *  performed by caller previous to call.
 */

PRIVATE PSYM_CONST *set_oper (LEX_VAL oper, PSYM_CONST *left, PSYM_CONST *right, STS &sts)
    {
    
    KSET &lset = left->set_val(sts);  // will set sts if not a set
    KSET &rset = right->set_val(sts); // will set sts if not a set
    INT nsize = LTX_MIN (lset.size(), rset.size());
    INT msize = LTX_MAX (lset.size(), rset.size());
    INT i;

    if (!sts.ok()) return NULL;  // Error return for the set val calls.
    
    if (oper == BIT_OR_OP)            // set union
        { 
        KSET nset1 (msize);
        for (i = 1; i <= nsize; i++)
            if (lset.test_bit(i) || rset.test_bit(i))
                nset1.set_bit(i); 
        if (rset.size() > lset.size())
            {
            for (; i <= msize; i++)
                if (rset.test_bit(i))
                    nset1.set_bit(i);
            }
        else if (lset.size() > rset.size())
            {
            for (; i <= msize; i++)
                if (lset.test_bit(i))
                    nset1.set_bit(i);
            }
        return new PSYM_CONST (nset1);
        }   // BIT_OR_OP

    else if (oper == BIT_AND_OP)     // set intersection
        {
        KSET nset2 (nsize);   
        for (i = 1; i <= nsize; i++)
            if (lset.test_bit(i) && rset.test_bit(i))
                nset2.set_bit(i);
        return new PSYM_CONST (nset2); 
        }

    else if (oper == SUBTRACT_OP)    // set difference
        { 
        INT lsize = lset.size();
        KSET nset3 (lsize);
        for (i = 1; i <= lsize; i++)
            if (lset.test_bit(i) && !rset.test_bit(i))
                nset3.set_bit(i);
        return new PSYM_CONST (nset3);
        }           

    else
        {
        sts.error (STS_ERROR, "Invalid operator in set_oper: %0d\n", oper);
        return NULL;
        }

    } 



/*-h-   PSYM_CONST * pat_set_not (aset_const)
 *      PSYM_CONST *aset_const
 *
 *  Logically inverts a set constant.  Type and operator checking was performed
 *  by the caller previous to the call.  Creates a new set constant  which is 
 *  the bit complement of the set passed as argument.
 */

PRIVATE PSYM_CONST *pat_set_not (PSYM_CONST *aset_const, STS &sts)
    {
    KSET &aset = aset_const->set_val(sts);  // will set sts if not set
    INT size = aset.size();   // size in bits -- not actual no. of bits used
                              // to represent set data
    INT nsize;                // actual no. of bits in representation

    if (!sts.ok()) return NULL;
    
    nsize = ((size + DEF_SET_SIZE - 1) >> LN_2_DEF_SET_SIZE) * DEF_SET_SIZE;
    KSET nset (nsize);
    
    INT i;
    for (i = 1; i <= size; i++)
        if (!aset.test_bit(i))
            nset.set_bit(i);  

    for (; i <= nsize; i++)
        nset.set_bit(i); 

    return new PSYM_CONST (nset);

    }


/*-h-   PSYM_CONST *list_oper (oper, left, right, sts)
 *      LEX_VAL oper             -- an operator
 *      PSYM_CONST *left, *right -- list constants
 *
 *  Creates a list constant obtained by applying the operator 'oper' to  
 *  the list constants passed as arguments.  Type and operator checking is 
 *  performed by caller previous to call.  The seemingly inconsistent 
 *  behavior between list addition and subtraction is modeled after the
 *  same operations in Cadence:
 *       <:1,2:> + <:2,3:>     = <:1,2,2,3:>, but
 *       <:1,2,2,3:> - <:2,3:> = <:1:>
 */ 

PRIVATE PSYM_CONST *list_oper (LEX_VAL oper, PSYM_CONST *left, PSYM_CONST *right, STS &sts)
    {
    PSYM_CONST *p;
    WORD_LIST &llist = left->list_val(sts);   // will set sts if not a list
    WORD_LIST &rlist = right->list_val(sts);  // will set sts if not a list
    LCOUNT rsize = rlist.len();
    LCOUNT i;
    WORD_LIST nlist (llist);
    LCOUNT index;

    if (!sts.ok()) return NULL;
    
    if (oper == ADD_OP)    // concatenate two lists including all duplicates
        {
        for (i = 0; i < rsize; i++)
            nlist.append ((WORD)rlist[i]);
        }

    else if (oper == SUBTRACT_OP)  // list "difference", remove all duplicates
        {
        for (i = 0; i < rsize; i++)
            while ((index = nlist.find_elem ((WORD)rlist[i])) != -1)
                nlist.del (index);
        }

    else
        {
        sts.error (STS_ERROR, "Invalid operator in set_oper: %0d\n", oper);
        return NULL;
        }

    p = new PSYM_CONST (nlist);

    return p;
    } 

        
/*-h- PSYM_CONSTS *list_len_func (sts)
 *    STS &sts -- error object
 *
 *  Implements the built-in "len" function for list constants.  Returns a
 *  constant symbol whose value is the length of a list.
 */

PRIVATE PSYM_CONST *list_len_func (STS &sts)
    {
    // "symbol = len" already parsed 
    PSYM_CONST *expr;

    if (!pat_need (O_LPAREN, sts))
        return NULL;

    expr =  pat_get_expr (sts);
    if (!sts.ok())
        return NULL;

    if (expr->psym_type() != CONST_PTYPE || expr->type() != LIST_TYPE)
        {
        sts.error (BAD_TYPE, "List constant expected");
        return NULL;
        }

    if (!pat_need (O_RPAREN, sts))
        return NULL;

        {
        WORD_LIST &lref = expr->list_val(sts);
        if (!sts.ok()) return NULL;
        return new PSYM_CONST (lref.len());
        }
    
    }


        
        

    

 


    

