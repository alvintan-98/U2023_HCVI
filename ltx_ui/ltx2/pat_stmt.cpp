/* 
 *  pat_stmt.cxx  --  pattern statement class. 
 * 
 *                    The following globals must exist in order for this class 
 *                    to function correctly: 
 * 
 *                          pat_buff        - pattern buffer that contains the stmt
 *                          pc_info         - information about this pattern 
 *                          mod_info        - information about this module
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  00-01-31    wbm     LTXun08319: Correct Pattern stament free for Pattern vectors
 *  98-06-11    jhj     SPR 9548:
 *                        parse (VOID*&, STS&):
 *                          Changed K_PATTERN case to reject the pattern module
 *                          statement if its not in a module buffer.
 *  96-07-11    bobg    SPR 8903 - In PAT_STMT::parse(), added is_module() checks.
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732 
 *  23-Sep-94   alb     added extended_text()
 *  08-23-94    Leo     Added a call in PAT_STMT::compile() to reset_new
 *                      function which resets the is_not_new flag in PSYM_DSP
 *                      for PAT_VMS8_FCT and PAT_VMS20_FCT statements. See
 *                      pat_dsp.cxx for more details.
 *  28-Jul-94  jfs   Recoded PUT_VAL macro to handle misaligned output for any type
 *                      whose size is 8, 4, or 2 bytes.
 *  16-May-94	bsa	Changed relevant label() to label_idx() to make
 *			the gnu compiler happy
 *  03-15-94    alb     Added support for parsing private token
 *  03-02-94    Leo     Added an option in PAT_STMT::dump that combines use set and
 *                      use_list for printing if cmf_test is set.
 *  02-17-94    Leo     Removed the PC_OBSOLETE err_msg_b and related methods.
 *  02-10-94    alski   un-inlined the compare (VOID*, WORD) out of DECL_ENTRY
 *                      since it gives the Apollo 6.9 compiler problems.
 *  11-27-93    alb     defined PAT_STMT::parse_format_chars
 *  11-23-93    alb     PAT_STMT::parse - check for NULL scope->pdata
 *  10-12-93    alb     change_decl: changed inner loop counter from i to j
 *  08-23-93    alb     defined global dummy_stmt
 *  07-31-93    alb     Added code to uncompile and compile to maintain 
 *                      errorcount
 *  07-29-93    jhp     Changed uncompile() to only call unuse() when there
 *                      is not a parse error on the stmt.  Changed uncompile()
 *                      of headers to leave the header information in the
 *                      pat_info but set a flag to force recompiles of vectors
 *                      to produce an error (see revision history in pat_buff.cxx
 *                      for a more complete explanation).  Also allocated a new
 *                      varying data heap when the header changes.
 *  07-21-93    jhp     Added support for continuation lines
 *  06-26-93    alb     PAT_STMT::parse -- added catchall for bad tokens at
 *                      bottom.
 *  06-08-93    JHP     Removed unused error_message and error_position elements
 *                      from PAT_STMT.  Added PAT_STMT::write_obj_stmt
 *  05-13-92    JHP     Added some debug statements
 *  12-11-92    alb     Oboleted changes of 10-26-92 and 10-23-92
 *  10-26-92    alb     Added clear_err_msg method and call in uncompile()
 *  10-23-92    alb     Added err_msg_b methods and related changes to
 *                      constructor and destructor, called in compile
 *  03-08-92    JHP     Added call to inc_load.recompile() in recompile() to 
 *                      track the incremental loading effects of recompiles
 *  01-24-92    Ken     Added "define spgr/s block" statements
 *  10-29-91    JHP     Correctly return the position of parse errors.
 *  09-23-91    JHP     changed PAT_STMT::change_decl to handle changes to 
 *                      using cadence modules
 *  08-30-91    JHP     added err_msg, changed name of module buffer from 
 *                      MOD_BUFF to PMOD_BUFF
 *  08-16-91    Ken     Fixed dpm variable data size calculation
 *  08-15-91    Ken     Fixed DPM_VECTOR constructor call
 *  07-16-91    JHP     Added change_decl() routine to handle both making and 
 *                      removing declarations.
 *  06-30-91    JHP     Provided support for modules
 *  06-28-91    Ken     Fixed optional <expr> in define dp vms... instructions
 *  06-27-91    Ken     Added VMS8 block & function parsing
 *                      Made the expr after vmsxx optional.
 *  06-13-91    Ken     Updated parse to it allways returns a pat_data
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-04-91    EYM     Added parsing for "define vms20 x block
 *  04-Jun-91   JHP     Added methods to access and set udlist
 *                      Changed parse() to no longer return list of used symbols.
 *                       This is not done with pc_use_decl and pc_make_decl globals                
 *                      Changed parse implementation to improve error handling 
 *                      Added compile(), uncompile() and recompile() methods 
 *                      Added dump() method
 *  01-May-91   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/patrn_defs.h"
#include "include/pat_stmt.hxx"
#include "include/pat_buff.hxx"
#include "include/dpm_vector.hxx"
#include "include/cpm_vector.hxx"
#include "include/pat_chan.hxx"
#include "include/indent_strm.hxx"
#include "include/pat_expr.hxx"
#include "include/pat_util.hxx"
#include "include/ltx2_error.h"
#include "include/pat_debug.hxx"
#include "include/pmod_buff.hxx"
#include "include/subs.h"
#include "include/panic.h"

static char ILLEGAL_LOCATION_ERRMSG[] = "Illegal location for this statement";


/* This macro has been altered to handle misaligned values of sizes 8, 4, and 2
 * byte types.  Jul-28-1994 jfs.
 */
INT putVal(VOID *p, INT size, WORD *vp)
{
  WORD *wp = (WORD *)(p);
    switch(size)
       {
       case 8:
         *wp++ = *vp++;
         *wp++ = *vp++;
       case 4:
         *wp++ = *vp++;
       case 2:
         *wp++ = *vp;
         break;
       default:
         panic("Type of size != (8,4,2) in putVal!");
       }
   return size;
   }

#define PUT_VAL(p, typ, val)\
{\
 typ  v = (typ)(val);\
   (p) += putVal((p), sizeof (typ), (WORD *)&v);\
}

IMPORT (main) BOOL  cmf_test;
// 
//  structures used to access the declarations made and used list (udlist) 
//
//      The high order bit of the first word is used to distinguish between 
//      the two possible representations.  If set, compact representation is 
//      used, otherwise full representation is used.  In the array that follows 
//      the length information, the declarations made are stored first followed 
//      immediately by the declarations used.
//
struct COMPACT_UD { 
    WORD    hdr;        // decl and use length info, See bit masks below
    DECL    *arr[1];    // list of declared and used declarations
    }; 
 
const WORD  UD_COMPACT      = 0x8000;     // compact representation
const WORD  UD_DECLARED     = 0x4000;     // one declaration made 
const WORD  UD_USED         = 0x03FF;     // number of declarations used

struct FULL_UD { 
    WORD    decl_len;   // number of declarations made
    WORD    use_len;    // number of declarations used
    DECL    *arr[1];    // list of declarations made and used 
    };

// 
//  Structure that keeps track of a declaration and its old definition.  This 
//  is used when recompiling a statement to determine if a declaration made 
//  by the statement has been modified when the statement was recompiled 
// 
 
struct DECL_DEF { 
    DECL    *decl;      // declaration 
    VOID    *def;       // declaration definition 

    CONSTRUCTOR DECL_DEF (DECL *declp = NULL, VOID *defp = NULL) 
        { decl = declp; def = defp; }
    }; 

 
DEFINE_LIST (DECL_DEF, DECL_DEF_LIST, NULL);

BOOL debug_recompile = NO;
PAT_STMT dummy_stmt_obj;
PAT_STMT *dummy_stmt = &dummy_stmt_obj;

//
//  List of lines (including continuation lines to parse).  This
//  is imported here so that it can be left out of lex.h which is
//  included everywhere (including places where it is difficult
//  to include list.hxx
//
IMPORT (lex) TEXTP_LIST lex_lines;

/*-h-   CONSTRUCTOR PAT_STMT::PAT_STMT (stmt, scope_stmt, pat_data) 
 * 
 *      TEXT        *stmt       - text of statement 
 *      PAT_STMT    *scope_stmt - initial scope for this statement.   
 *      PAT_DATA    *pat_data   - initial statement data 
 * 
 *      Creates a pattern statement with stmt and pat_data.  If stmt is not 
 *      NULL, space for the text is allocated and the text is copied into it. 
 *      The supplied buffer can thus be safely freed or reused. 
 */ 
 
CONSTRUCTOR PAT_STMT::PAT_STMT (const TEXT *stmt, PAT_STMT *scope_stmt,
                                PAT_DATA *pat_data) 
{ 
    if (stmt) 
        { 
        txt = (TEXT *) pc_info->heap().malloc (strlen (stmt) + 1); 
        strcpy (txt, stmt); 
        } 
    else 
        txt = NULL; 
 
    scope = scope_stmt; 
    flags = 0; 
    pdata = pat_data; 
    udlist = NULL;
}

/*-h-   DESTRUCTOR PAT_STMT::~PAT_STMT() 
 * 
 *      returns to the appropriate heap all of the space used by PAT_STMT 
 */ 
 
DESTRUCTOR PAT_STMT::~PAT_STMT() 
{ 
    STS         sts;
    PAT_STYPE   stype;

    pc_info->heap().free (txt, sts); 
    txt = NULL;

    if (pdata)
        {
        stype = pdata->stype();

        if (stype == CPM_VECTOR_STMT)
            {
            CPM_VECTOR   *cpm_vect = (CPM_VECTOR *) pdata;
            delete cpm_vect;
            }
        else
            {
            if (stype == DPM_VECTOR_STMT)
                {
                DPM_VECTOR   *dpm_vect = (DPM_VECTOR *) pdata;
                delete dpm_vect;
                }
            }

        pc_info->heap().free (pdata, sts); 

        }

    pdata = NULL;
}

/*-h-   PAT_BUFF *PAT_STMT::find_pat_buff() 
 * 
 *      Returns the pattern buffer that includes this statement.  This is done 
 *      by following the scope pointers up to the outermost scope 
 */ 
 
PAT_BUFF *PAT_STMT::find_pat_buff() 
{ 
    PAT_STMT    *s;

  /*look for outermost scope*/
    for (s = this; s->scope; s = s->scope) 
        ;
 
  /*pattern buffer is stored in its pat_data*/ 
    if (s->pdata->stype() == PAT_SCOPE_STMT)
        return (((PAT_SCOPE *)s->pdata)->pat_buff()); 
    else 
        return (NULL);
} 
 
/*-h-   PAT_STMT *PAT_STMT::following_scope() 
 * 
 *      returns the scope of a statement that directly follows this one. 
 *      The scope of this statement must be correctly set 
 */ 
 
PAT_STMT *PAT_STMT::following_scope() 
{ 
    switch (pdata->scope_typ()) 
        { 
        case BEGIN_SCOPE:
            return (this); 
 
        case END_SCOPE:
            if (flags & SCOPE_CLOSED) 
                return (scope->scope); 
            else // the end isn't matched up with a begin 
                return (scope); 
 
        default: 
            return (scope); 
        } 
} 
 
/*-h-   PAT_DATA *PAT_STMT::parse (use_info, sts)
 * 
 *      VOID            *&use_info      - information provided by parse() that 
 *                                        is necessary for use()
 *      STS             &sts            - returned status 
 * 
 *      parses the current statement and returns its PAT_DATA.  The text and 
 *      scope of the statement must be correctly set up 
 * 
 *      NOTE: 
 *          Error handling is not done well yet
 */ 

PAT_DATA *PAT_STMT::parse (VOID *&use_info, STS &sts)
    {

    LEX_VAL     t;
    PAT_DATA    *data = 0;
    PSYM_CONST  *term  = NULL;   
    UCODE_DATA  *u_data;                 //pointer to vms20 <pin_no> structure

  //delete any temporary symbols left over from the last parse.  Should really 
  //be done at the end of the previous parse, not at the beginning of this one
    pc_info->del_temp_syms();

  //if this is a continuation line, it acts like it was empty
    if (txt[0] == '+')
        {
        data = new PAT_NULL;
        return (data);
        }
    else /* not a continuation line */
        {
        PAT_STMT    *s;

      //build the list of lines to parse.  Any following lines that begin
      //with '+' are included
        lex_lines.clear();
        lex_lines.append (txt);
        s = next();
        while (s && (s->txt[0] == '+'))
            {
            lex_lines.append (s->txt);
            s = s->next();
            }
        use_lex_lines();
        }

    switch (t = get_tok())          // Get the first token
        {
        case K_DEFINE:
            if (!(found_id ("dp")))
                {
                sts.error(STS_ERROR, "Illegal DEFINE ... instruction found");
                break;
                }
            else
                {
                if (found_id ("chan"))
                    data = new PAT_CHAN;
                else if (found_id ("format"))   
                    data = new PAT_FMT;
//---------------------------------------------------------------------------------------
//------------ Temporarily Removed until they decide they want spg blocks again ---------
//---------------------------------------------------------------------------------------
//                else if (found_id ("spgr"))
//                    {
//                    u_data =  new UCODE_DATA(SPGR_UCODE_TYP, NULL );
//                    data = new PAT_SPGR_BLK(u_data);
//                    }
//                else if (found_id ("spgs"))
//                    {
//                    u_data =  new UCODE_DATA(SPGS_UCODE_TYP, NULL );
//                    data = new PAT_SPGS_BLK(u_data);
//                    }
//---------------------------------------------------------------------------------------
                else if (found_id ("header")) 
                    {
                    if (pc_info->is_module())
                        {
                        sts.error(STS_ERROR, ILLEGAL_LOCATION_ERRMSG);
                        break;
                        }
                    data = new PAT_HDR;
                    }
                else if (found_id ("vms20"))   
                    {
                    // create ucode
                    u_data = new UCODE_DATA(VMS20_UCODE_TYP, 0);                        

                    if(found(K_FUNCTION))
                        data = new PAT_VMS20_FCT(u_data);
                    else if(found_id("block"))
                        data = new PAT_VMS20_BLK(u_data);                                

                    else 
                        {
                        // The expression is optional, but if function & block 
                        //  are not there, the expression MUST be!
                        term = pat_get_expr(sts);
                        if (!sts.ok())
                            break;
                        if(found(K_FUNCTION))
                            data = new PAT_VMS20_FCT(u_data);
                        else if(found_id("block"))
                            data = new PAT_VMS20_BLK(u_data);                                
                        else
                            {
                            sts.error (STS_ERROR, "ILLEGAL DEFINE DP VMS20... statement found");
                            break;
                            }
                        }
                    }
                else if (found_id ("vms8"))   
                    {
                    // create ucode
                    u_data = new UCODE_DATA(VMS8_UCODE_TYP, 0);                        

                    if(found(K_FUNCTION))
                        data = new PAT_VMS8_FCT(u_data);
                    else if(found_id("block"))
                        data = new PAT_VMS8_BLK(u_data);                                

                    else 
                        {
                        // The expression is optional, but if function & block 
                        //  are not there, the expression MUST be!
                        term = pat_get_expr(sts);
                        if (!sts.ok())
                            break;
                        if(found(K_FUNCTION))
                            data = new PAT_VMS8_FCT(u_data);
                        else if(found_id("block"))
                            data = new PAT_VMS8_BLK(u_data);                                
                        else
                            {
                            sts.error (STS_ERROR, "ILLEGAL DEFINE DP VMS8... statement found");
                            break;
                            }
                        }
                    }
                else if (found_id ("ssd"))   
                    {
                    if(found_id("data"))
                        data = new PAT_SSD_RATE;                                
                    else if(found_id("record"))
                        data = new PAT_SSD_BLK;                                
                    else 
                        {
                        sts.error (STS_ERROR, "ILLEGAL DEFINE DP SSD... statement found");
                        break;
                        }
                    }
                else
                    sts.error(STS_ERROR, "Illegal DEFINE DP ... instruction found");
                }
            break;               
        case K_CONST:
            if ((t = get_tok()) == L_EOL)
                {       
                back_tok(t);
                data = new CONST_BEGIN;             // That's all for begin
                break;
                }       
            back_tok(t);                            // Standalone const stsement
            data = new PAT_CONST;
            break; 

        case K_PRIVATE:
            if ((t = get_tok()) == L_EOL)
                {
                back_tok(t);
                data = new PRIVATE_BEGIN;
                break;
                } 
            if (t != K_CONST)
                {
                if (t == L_IDENT)
                    back_tok (t);
                else
                    {
                    sts.error (STS_ERROR, "const or identifier expected");
                    break;
                    }
                }
            data = new PAT_CONST;
            data->set_private();
            break;  

        case K_END_PRIVATE:
            data = new PRIVATE_END;
            break;
 
/* 
The following is a complete list of things that can occur as the first element in a type
as in parse_typ.  This list must match the list in parse_typ in order for all declarations
to be legal within a storage_class -- end_storage class boundary. 
*/

/* If an enclosing block exists, parse as any other type */

        case K_SET:
        case K_LIST:
        case K_INTEGER:
        case K_WORD:
        case K_UNSIGNED:
        case K_FLOAT:
        case K_DOUBLE:
        case K_SHORT: 
            if (scope->stype() != BEGIN_CONST )
                sts.error(STS_ERROR, "Illegal instruction found... Only constants allowed");
            else
                data = new PAT_CONST;
            break;
        case O_TIMES:
            if (scope->stype() == CPM_START_STMT)
                data = new CPM_VECTOR (pc_info->cpm_data_size());
            else if (scope->stype() == DPM_START_STMT)
                data = new DPM_VECTOR (pc_info->dpm_data_size());
            else
                sts.error(STS_ERROR, "Illegal location for a vector");
            break;
        case K_PATTERN:
            if (found (K_MODULE))
                {
                if (pc_info->is_module())
                    data = new PAT_MOD;
                else
                    sts.error(STS_ERROR, ILLEGAL_LOCATION_ERRMSG);
                }
            else   
                sts.error(STS_ERROR, "Illegal PATTERN ... instruction found");
            break;
        case K_END_CONST:
            data = new CONST_END;          // That's all for end too
            break;

        case L_EOL:
            back_tok (t); 
            data = new PAT_NULL;
            break;
    
        case K_USE: 
            if (found_id ("dp"))
                data = new PAT_USE_DP;
            else if (found_id ("dsp_function"))
                data = new PAT_USE_DSP;
            else 
                data = new PAT_USE;
            break; 

        default:        
            if (t == L_IDENT)
                {
                if (scope->stype() == BEGIN_CONST_STMT || 
                    scope->stype() == BEGIN_PRIVATE_STMT)
 
                    {
                    back_tok(t);                      
                    data = new PAT_CONST;
                    }
                else
                    sts.error(STS_ERROR, "Illegal identifier found");
                }
            else
                sts.error(STS_ERROR, "Unrecognized statement found");
        }
    if (data)
        {
        if (!(scope->pdata)) 
            {
            sts.error (BAD_STMT_POSITION, 
            "This statement cannot be compiled in the current scope");
            return data;
            }
        data->parse (scope->pdata->stype(), use_info, sts);
        }
    else   
        data = new PAT_NULL; 

    // trap bad tokens that parsing routines let go by
    if (sts.ok())
        pat_need (L_EOL, sts);

    return (data);
    }

 
/*-h-   VOID PAT_STMT::change_scope (new_scope) 
 * 
 *      PAT_STMT        *new_scope      - new scope for statement 
 * 
 *      change_scope handles any changes that are necessary because the scope 
 *      for the statement has changed.   
 */ 
 
VOID PAT_STMT::change_scope (PAT_STMT *new_scope) 
{ 
  /*don't do anything if scope is still the same*/
    if (scope->stype() == new_scope->stype()) 
        { 
        scope = new_scope;      /* same type != same statement */
        return; 
        } 
    scope = new_scope;

  /*recompile the statement in the new scope*/
    recompile(); 
}
 
/*-h-   VOID PAT_STMT::change_decl (list, define) 
 * 
 *      DECLP_LIST  &list       - list of declarations made by the stmt
 *      BOOL        define      - YES if defining the declarations, NO 
 *                                if undefining them 
 * 
 *      Handles declarations that are made by the statement.  The 'define' 
 *      parameter controls whether the declarations are added or deleted 
 * 
 *      change_decl() assumes that the declarations are either all pattern 
 *      or all module level declarations, not a mixture of the two.
 */

VOID PAT_STMT::change_decl (DECLP_LIST &list, BOOL define) 
{ 
    INT     i,j;
    BOOL    change = NO;
    DECL    *d; 

    if (!list.len()) 
        return; 
 
  //handle changes within this module 

  //if undefining the declarations 
    if (!define) 
        {
      //undefine each declarations and check to see if any are changed
        for (i = 0; i < list.len(); i++) 
            if (list[i]->undefine (this)) 
                change = YES; 
        }
    else 
      //since a statement can only make a declaration if all declarations it 
      //wants to make are ok, the declarations are either all active or all inactive
        change = list[0]->active (this); 

  //handle changes
    if (change) 
        { 
        pat_buff->set_ripple();
        if (list.len() > 1) 
            change_decl_list (list); 
        else if (list.len()) 
            list[0]->changed_decl(); 
        } 
 
  //attempt to redefine any undefined declarations
    if (change && !define) 
        for (i = 0; i < list.len(); i++) 
            list[i]->redefine();

  //if these are pattern level declarations, we are all done 
    if (!list[0]->pat_info()->is_module()) 
        return;

    DECLP_LIST mod_list;
    PMOD_BUFF  *ubuff;
    PMOD_BUFF  *mbuff = (PMOD_BUFF *)list[0]->pat_info(); 

  //loop through each module
    for (i = 0; i < mbuff->parents().len(); i++)
        { 
        ubuff = mbuff->parents()[i];

      //empty the list of declarations in this module
        mod_list.clear();
 
      //loop through each declaration made by this statement
        for (j = 0; j < list.len(); j++) 
            { 
          //look for the declaration in this module
            d = list[j]->find_import_decl (ubuff); 
 
          //if the declaration is modified, add it to the list
            if (d)
                {
                change = NO;
                if (define) 
                    {
                  //if this definition either defines the decl or makes it 
                  //multiply resolved, the definition is changed 
                    if (d->import_decl_cnt() <= 2) 
                        change = YES;
                    } 
                else // undefining
                    {
                  //if removing this definition either undefined the decl or 
                  //made it not multiply resolved, the definition is changed 
                    if (d->unexport (this))
                        change = YES;                    
                    } 

              //only matters if the declaration is not hidden by a module declaration
                if (change) 
                    {
                  //look for a module level declaration
                    DECL *mod_d = d->find_decl (ubuff);
                    if (!mod_d) 
                        mod_list.append (d); 
                    else if (!mod_d->defined()) 
                        mod_list.append (mod_d);
                    }
                }
            } 
             
      //update any statements that use the declarations in this module
        if (mod_list.len() >= 1)  
            pat_buff->set_ripple();
        if (mod_list.len() > 1) 
            change_decl_list (mod_list); 
        else if (mod_list.len() == 1) 
            mod_list[0]->changed_decl();
 
        }            
 
  //handle any changes that result in a using cadence module 
    //mbuff->change_cad_decl (list, define);
} 

/*-h-   VOID PAT_STMT::uncompile() 
 * 
 *      Removes any incremental effect of a statement.  Does not remove the 
 *      statement from the buffer or handle any scoping effects.   
 */ 
 
VOID PAT_STMT::uncompile() 
{
    WORD            *set_arr; 
    INT             set_len;
    INT             i;
    DECLP_LIST      list;
    BOOL            undefine = NO;
    STS             sts(STS_DIE);

  //perform any statement specific uncompile activities (unnecessary if there's a parse
  //error becuase use() doesn't get called then)
    if (!(flags & PARSE_ERR))
        unuse();

  //remove this statement from declarations that it uses 
    for (i = 0, use_list (list); i < list.len(); i++) 
        list[i]->unuse (this);
    if ((set_arr = pdata->use_set (set_len))) 
        {
        KSET use_set (set_arr, set_len); 
        for (INT index = 0; (index = use_set.next_one (index)); ) 
            pc_info->unuse_decl (index); 
        }            

  //handle any declarations make by this statement
    decl_list (list);
    if (debug_recompile && list.len())
        {
        dbg_strm->printf ("uncompile: list of declarations:\n");
        dbg_strm->push_indent();
        dump_decl_list (list, *dbg_strm);
        dbg_strm->pop_indent();
        }
    change_decl (list, NO);

  //if this is the pattern header, recompile all vectors 
    if (stype() == DEF_HDR_STMT) 
        { 
        DECL *pat_hdr = pc_info->lookup_hdr(); 
        
        if (pat_hdr->active (this))
            {
            pc_info->no_header (YES);
            pat_buff->header_change();
            pc_info->no_header (NO);
            pat_hdr->undefine (this);
            pat_buff->new_vd_heaps();
            if (pat_hdr->redefine())
                pat_buff->header_change();
            }
        }

  //delete the current use and make declaration lists 
    pc_info->heap().free (udlist, sts);
    udlist = NULL;

  //get rid of pdata 
    delete (pdata);
    pdata = NULL;

    if (flags & (PARSE_ERR | USE_ERR))
        pat_buff->decr_errors();
    flags &= ~(PARSE_ERR | USE_ERR); 

}

/*-h-   VOID PAT_STMT::compile (sts) 
 * 
 *      STS         &sts        - status of compile
 * 
 *      compiles a statement.  Assumes that that statement is new to the 
 *      program 
 */ 
 
VOID PAT_STMT::compile (STS &sts) 
{ 
    VOID            *use_info;
    WORD            *set_arr; 
    INT             set_len;
    INT             i;
    DECLP_LIST      use_list;
    INT             bit;

  //setup globals used by parse and use
    pc_use_decl.clear();
    pc_make_decl.clear();
    pc_curs = this;

  //compile the statement
    delete (pdata);
    pdata = NULL; 
    if (flags & (PARSE_ERR | USE_ERR))
        pat_buff->decr_errors();
    flags &= ~ (PARSE_ERR | USE_ERR);
    pdata = parse (use_info, sts); 
 


    if (!pdata) 
        pdata = new PAT_NULL; 
    if (sts.ok()) 
        {
        pdata->use (use_info, sts); 
        if (!sts.ok()) 
            {
            flags |= USE_ERR;
            pat_buff->incr_errors();
            }
        }
    else 
        {                    
        flags |= PARSE_ERR; 
        pat_buff->incr_errors();
        }

  //add this statement to declarations that it uses 
    set_arr = pdata->use_set (set_len); 
    KSET use_set (set_arr, set_len);
    for (i = 0; i < pc_use_decl.len(); i++) 
        { 
        bit = pc_use_decl[i]->use (this); 
        if (bit) 
            { 
          //if use set grew, get the new set
            if (bit > set_len) 
                {
                set_arr = pdata->use_set (set_len); 
                use_set.new_set (set_arr, set_len); 
                }
            use_set.set_bit (bit); 
            }
        else 
            use_list.append (pc_use_decl[i]); 
        } 
 
  //store the lists of declarations made and used into this statement 
    set_use_decl_list (pc_make_decl, use_list);

  //handle any declarations 
    DECLP_LIST decl_list (pc_make_decl);  // make a copy so that recompiles don't change our copy
    change_decl (decl_list, YES);

// call reset_new which will reset the new flag in PAT_VMS*_FCT statements.
    pdata->reset_new();
    
  //if this is the active pattern header, recompile all vectors 
    if (stype() == DEF_HDR_STMT) 
        { 
        if (pc_info->lookup_hdr()->active (this))        
            {
            pat_buff->new_vd_heaps();
            pat_buff->header_change();
            }
        }

}

/*-h-   VOID PAT_STMT::recompile() 
 * 
 *      recompiles a statement because of an external change (scope or 
 *      declaration).  Handles all effects of the recompilation including 
 *      recompiling other statements if necessary 
 * 
 *      Notes: 
 * 
 *          Needs to be optimized when the line still declares the same  
 *          declaration in the same way.  In this case users of the declaration 
 *          don't need to be recompiled.  The problem is with with the possibility 
 *          of circular declarations (like const a = b, b = a).  In these cases 
 *          statements that use a declaration must be recompiled both when 
 *          the declaration is undefined (by removing the statement to be 
 *          recompiled from the pattern) AND when it is defined again.  There 
 *          are ways to still obtain the optimization, but it will need to 
 *          distinguish between statement types (vectors and declarations) and 
 *          declaration types that can cause circular declarations (eg,  
 *          constants can have circular definitions, but format definitions 
 *          cannot
 */ 
 
VOID PAT_STMT::recompile() 
{ 
    STS         sts; 
    PAT_STMT    *close_scope;

    if (debug_recompile) 
        {
        dbg_strm->printf ("Recompile: %s\n", txt);
        dbg_strm->push_indent(); 
        } 
 
  //if this statement opens a scope, remember its ending statement 
    if (scope_typ() == BEGIN_SCOPE) 
        close_scope = end_scope();        

    uncompile(); 
    compile (sts); 

  //if the statement opens a scope, restore its ending statement 
    if (scope_typ() == BEGIN_SCOPE) 
        set_end_scope (close_scope);

  //track the effects of this recompile on loading/incremental loading 
    pat_buff->inc_load.recompile (this);

    if (debug_recompile) 
        { 
        dbg_strm->pop_indent();
        if (!sts.ok()) 
            dbg_strm->printf ("Recompile Error : %s\n", sts.msg());
        }
}

#ifdef OPTIMIZED_WAY
{
    VOID            *use_info;
    WORD            *set_arr; 
    INT             set_len;
    WORD            **decl_arr;
    DECL            **use;
    INT             len;
    INT             i;
    DECL_DEF_LIST   decl_list;
    DECLP_LIST      use_list;
    DECL            *decl;
    VOID            *decl_def;

  //remove this statement from declarations that it uses 
    for (use = use_list (len); --len > 0; use++) 
        *use->unuse (this); 
    if (set_arr = pdata->use_set (set_len)) 
        {
        KSET use_set (set_arr, set_len); 
        for (INT index = 0; index = use_set.next_one (index); ) 
            pc_info->unuse_decl (index); 
        }            

  //undeclare any declarations made by this statement 
    for (decl_arr = decl_list (len); --len > 0; decl_arr++) 
        {
        decl_def = (*decl_arr)->get_def(); 
        (*decl_arr)->undefine (this);
        (*decl_arr)->changed_decl();
//        decl_list.append (DECL_DEF (*decl_arr, decl_def)); 
        }

  //setup globals used by parse and use
    pc_use_decl.clear();
    pc_make_decl.clear();
    pc_curs = this;

  //reparse the statement
    delete (pdata);
    pdata = NULL;
    if (flags & (PARSE_ERR | USE_ERR))
        pat_buff->decr_errors();
    flags &= ~ (PARSE_ERR | USE_ERR);
    pdata = parse (use_info, status); 
    if (!pdata) 
        pdata = new PAT_NULL; 
    if (status.ok()) 
        {
        pdata->use (use_info, status); 
        if (!status.ok())
            {
            flags |= USE_ERR;
            pat_buff->incr_errors();
        }
    else 
        {
        flags |= PARSE_ERR; 
        pat_buff->incr_errors();
        }

  //add this statement to declarations that it uses 
    set_arr = pdata->use_set (set_len); 
    KSET use_set (set_arr, set_len);
    for (i = 0; i < pc_use_decl.len(); i++) 
        { 
        bit = pc_use_decl[i]->use (this); 
        if (bit) 
            use_set.set_bit (bit); 
        else 
            use_list.append (pc_use_decl[i]); 
        } 
 
  //store the lists of declarations made and used into this statement 
    set_use_decl_list (pc_use_decl, pc_make_decl);

  //loop through each declaration previously made by this statement
    for (i = 0; i < decl_list.len(); i++) 
        { 
        decl = decl_list[i].decl;

      //if this declaration is still made (delete from new declaration list)
        if (pc_make_decl.del_elem (decl)) 
            { 
          //if the declaration is not the same
            if (!decl->def_eq (decl_list[i].def)) 
                decl->changed_decl();                
            } 
        else // declaration is no longer made 
            decl->changed_decl() 
        } 
 
  //handle new declarations  
    for (i = 0; i < pc_make_decl.len(); i++) 
        pc_make_decl[i]->changed_decl();

}
#endif

/*-h-   VOID PAT_STMT::decl_list (DECLP_LIST &dlist) 
 * 
 *      DECLP_LIST      &dlist      - list of declarations made by this stmt 
 *                                    (returned)
 * 
 *      decl_list returns the list of declarations made by this statement. 
 *      Each declaration the statement attempted to make is included in the 
 *      list (whether or not the declaration was successful).  The list is 
 *      empty (len == 0) if no declarations were made by this statement
 * 
 *      To save space, declared and used declarations are stored in the  
 *      same list.  The first word or 2 words describes how the list is 
 *      stored.  If the high bit of the first word is turned on, the compact  
 *      representation is used.  In this representation, the next highest 
 *      bit indicates whether or not 1 declaration is present 
 * 
 *          --------------------
 *          |C|D|UUUUUUUUUUUUUU|        - Compact Representation
 *          --------------------
 *        
 *              C - 1 if compact representation, 0 if full representation 
 *              D - 1 if list contains exactly one declaration, 0 if list 
 *                  contains no declarations.  If present, the declaration 
 *                  pointer immediately follows this word
 *              U - Unsigned 14 bit number that represents the number of  
 *                  declarations used by this statement.  The use pointers 
 *                  immediately follow the declaration pointer (if present) 
 * 
 *      If the high bit is 0, full representation is used.  In this case, the 
 *      remaining 15 bits of the first word are the number of declarations in 
 *      the list.  The second word contains the number of used declarations in 
 *      the list 
 */ 
 
VOID PAT_STMT::decl_list (DECLP_LIST &dlist) 
{ 
    dlist.clear();

  /*check for empty list*/
    if (!udlist) 
        return;
 
  /*if compact representation*/ 
    if (*udlist & UD_COMPACT) 
        { 
        COMPACT_UD *compact = (COMPACT_UD *)udlist;
        if (compact->hdr & UD_DECLARED) 
            dlist.append (compact->arr[0]);
        } 
    else /* full representation */ 
        { 
        FULL_UD *full = (FULL_UD *)udlist; 
        dlist.from_arr (full->arr, full->decl_len);
        } 
 
} 

/*-h-   VOID PAT_STMT::use_list (ulist) 
 * 
 *      DECLP_LIST      &ulist      - list of declarations used by stmt (returned)
 * 
 *      use_list returns the list of declarations used by this statement.  The 
 *      list is empty (len == 0) if the statement uses no declarations. 
 * 
 *      See decl_list (above) for a complete explanation of how this information 
 *      is encoded in the statement 
 */ 
 
VOID PAT_STMT::use_list (DECLP_LIST &ulist) 
{ 
    ulist.clear();

  /*check for empty list*/ 
    if (!udlist) 
        return;
 
  /*if compact representation*/ 
    if (*udlist & UD_COMPACT) 
        { 
        COMPACT_UD *compact = (COMPACT_UD *)udlist;
        if (compact->hdr & UD_DECLARED) 
            ulist.from_arr (compact->arr + 1, compact->hdr & UD_USED);
        else 
            ulist.from_arr (compact->arr, compact->hdr & UD_USED);
        } 
    else /* full representation */ 
        { 
        FULL_UD *full = (FULL_UD *)udlist; 
        ulist.from_arr (full->arr + full->decl_len, full->use_len);
        } 
 
}
 
/*-h-   VOID PAT_STMT::set_use_decl_list (decl_list, use_list) 
 * 
 *      DECLP_LIST      &decl_list      - list of declarations made by this 
 *                                        statement 
 *      DECLP_LIST      &use_list       - list of declarations used by this 
 *                                        statement 
 * 
 *      set_use_decl_list stores away the specified use and decl information 
 *      in the statement 
 */ 
 
VOID PAT_STMT::set_use_decl_list (const DECLP_LIST &decl_list, const DECLP_LIST &use_list) 
{ 
    INT     size;
    STS     sts(STS_DIE);

  /*delete any existing data*/
    if (udlist) 
        {
        pc_info->heap().free (udlist, sts); 
        udlist = NULL; 
        }
 
  /*determine the size of the combined lists*/ 
    size = (INT) ((decl_list.len() + use_list.len()) * sizeof (DECL *)); 
    if (decl_list.len() > 1) 
        size += 4;  // two words of length info (full representation) 
    else // compact representation 
        size += 2; 
 
  //allocate the list 
    udlist = (WORD *) pc_info->heap().malloc (size); 
     
  //fill up the list 
    if (decl_list.len() > 1) 
        { 
        FULL_UD *full = (FULL_UD *)udlist; 
        full->decl_len = (WORD) decl_list.len(); 
        full->use_len = (WORD) use_list.len(); 
        decl_list.to_arr (full->arr); 
        use_list.to_arr (full->arr + full->decl_len); 
        } 
    else // compact representation 
        { 
        COMPACT_UD *compact = (COMPACT_UD *)udlist; 
        compact->hdr = UD_COMPACT; 
        if (decl_list.len())
            compact->hdr |= UD_DECLARED; 
        compact->hdr |= (WORD) use_list.len(); 
        decl_list.to_arr (compact->arr); 
        use_list.to_arr (compact->arr + decl_list.len()); 
        } 
 
} 
 
/*-h-   VOID PAT_STMT::write_obj_stmt (F_STRM &obj, STS &sts)
 *
 *      F_STRM      &obj             - object file to write into
 *      STS         &sts             - returned status
 *   
 *      Writes pattern statement info into the object file.  This routine must be
 *      called in the order of the statments in the pattern.
 */

VOID PAT_STMT::write_obj_stmt(F_STRM &obj, STS &sts)
    {
    DECL            *decl;
    DECL            **used;
    LCOUNT          used_num;
    WORD            label;      
    INT             i, set_len = 0;          
    WORD            *set_arr;
    STMT_OBJ_ENTRY  stmt_obj_entry;
    BOOL            vect;
    BYTE            buff[16 * 1024];
    FAST BYTE       *bp = buff;
    PRIVATE BOOL    last_stmt_vect = NO;

    stmt_obj_entry.stmt_type = stype();
    stmt_obj_entry.src_len = strlen(txt);
    stmt_obj_entry.flags = 0;                

    if( (flags & PARSE_ERR) || (flags & USE_ERR) )   //mark the stmt as an error
        stmt_obj_entry.flags |= ERR_STMT;
    if(stmt_obj_entry.stmt_type == PAT_START_STMT)
        stmt_obj_entry.flags |= START_PAT;

    if (stmt_obj_entry.stmt_type == CPM_VECTOR_STMT)
        {
        if ((label = cpm_vect()->label_idx()))
            stmt_obj_entry.flags |= DO_LABEL;
        vect = YES;
        }
    else if (stmt_obj_entry.stmt_type == DPM_VECTOR_STMT)
        {
        if ( (label = dpm_vect()->label_idx()) )
            stmt_obj_entry.flags |= DO_LABEL;
        vect = YES;
        }
    else
        vect = NO;
        
  /*if this is a continuation line*/
    if (txt[0] == '+') 
        {
      /*don't compile continuations of vectors*/
        if (last_stmt_vect)
            stmt_obj_entry.flags |= NOT_COMPILE;
        }
    else /* not a continuation line */
        last_stmt_vect = vect;

    if (vect)
        {
      //vectors data always have active list, declare list, use list and use set entries
        stmt_obj_entry.flags |= NOT_COMPILE | DO_DECLS ; 

      //write the header
        PUT_VAL (bp, PAT_STYPE, stmt_obj_entry.stmt_type);
        PUT_VAL (bp, WORD, stmt_obj_entry.flags);
        PUT_VAL (bp, WORD, stmt_obj_entry.src_len);

      //get the declaration (if any) and used declarations
        if (udlist)
            {
            COMPACT_UD *compact = (COMPACT_UD *)udlist;
            if (compact->hdr & UD_DECLARED)
                {
                decl = compact->arr[0];
                used = compact->arr + 1;
                used_num = compact->hdr & UD_USED;
                }
            else
                {
                decl = NULL;
                used = compact->arr;
                used_num = compact->hdr & UD_USED;
                }
            }
        else
            {
            decl = NULL;
            used_num = 0;
            }

      //if there is a declaration
        if (decl)
            {
          //if the declaration is active, write it as the active list
            if (decl->active (this))
                {
                PUT_VAL (bp, LWORD, 1);
                PUT_VAL (bp, LWORD, decl->decl_number());
                }
            else // write an empty active list
                {
                PUT_VAL (bp, LWORD, 0);
                }

          //write out the declaration
            PUT_VAL (bp, LWORD, 1);
            PUT_VAL (bp, LWORD, decl->decl_number());
            }
        else
            {
          //write out an empty active and declaration lists
            PUT_VAL (bp, LWORD, 0);
            PUT_VAL (bp, LWORD, 0);
            }

      //write out the used list 
        PUT_VAL (bp, LWORD, used_num);
        for (i =  0; i < used_num; i++)
            {
            PUT_VAL (bp, LWORD, used[i]->decl_number());
            }

      //write out the use set 
        set_arr = pdata->use_set(set_len);      //write delcs if set method was used
        set_len = set_len / 16;                 //use_set returns size of set in bits; make words
        PUT_VAL (bp, WORD, set_len);
        for (i = 0; i < set_len; i++)
            {
            PUT_VAL (bp, WORD, set_arr[i]);
            }

        if(stmt_obj_entry.flags & DO_LABEL)        //write label index
            {
            PUT_VAL (bp, WORD, label);
            PUT_VAL (bp, LAB_TYPE, pc_info->find_label(label)->label_type());
            } 

        obj.write ((WORD) (bp - buff), sts);
        if (!sts.ok()) return;
        obj.write (buff, bp - buff, sts);
        if (!sts.ok()) return;
        }
    else  // not a vector
        {
        obj.write ((WORD) (sizeof (PAT_STYPE) + sizeof (WORD) + sizeof (WORD)));
        stmt_obj_entry.write_hdr (obj, sts);
        if (!sts.ok()) return; 
        }
    return;
}



// class used to put decls into LL so that they can be sorted
 
class DECL_ENTRY : public LL_ENTRY
    { 
public:
    DECL    *decl; 

    CONSTRUCTOR DECL_ENTRY (DECL *decl_ptr) 
                    { decl = decl_ptr; }
    INT         compare (const LL_ENTRY *entry)
                    {  
                    TEXT name[100]; 
                    strcpy (name, ((DECL_ENTRY *)entry)->decl->name());
                    return (strcmp (name, decl->name())); 
                    }
    INT         compare (INT)
                    { return (-1); }
    INT         compare (TEXT *)
                    { return (-1); }
    INT         compare (VOID * , WORD);
    }; 

DEFINE_LL (DECL_ENTRY);

/*-h-   INT DECL_ENTRY::compare (VOID *, WORD)
 *
 *      Always returns -1.
 */

INT DECL_ENTRY::compare (VOID *, WORD)
{
	return (-1);
}

/*-h-   VOID PAT_STMT::dump (strm) 
 * 
 *      STRM        &strm       - stream to dump to 
 * 
 *      dumps out all available information (except scoping info -- see  
 *      PAT_BUFF::dump_scope()) about the statement to the specified stream 
 */ 
 
VOID PAT_STMT::dump (STRM &strm) 
{ 
    INDENT_STRM     istrm (&strm); 
    VOID            *use_info;
    STS             sts;
    DECLP_LIST      list;
    WORD            *set_arr; 
    INT             set_len;
 
  //dump statement text
    TEXT *sp;
    for (sp = txt; *sp == ' '; sp++) 
        ;
    istrm.printf ("STMT: '%s'\n", sp); 
    istrm.push_indent();

  //dump error information 
    if (parse_err())
        { 
        parse (use_info, sts); 
        istrm.printf ("PARSE_ERR: %s\n", sts.msg()); 
        } 
    else if (use_err()) 
        { 
        STS use_sts; 
        use_err_msg (use_sts);
        istrm.printf ("USE_ERR: %s\n", use_sts.msg()); 
        }
 
  //dump declaration information 
    decl_list (list); 
    if (list.len()) 
        { 
        istrm.printf ("Declarations Made by this stmt:\n"); 
        for (INT i = 0; i < list.len(); i++) 
            {
            istrm.printf ("    %s", list[i]->decl_mod_txt()); 
            if (list[i]->active (this)) 
                { 
                istrm.printf (" (active)\n");
                if (list[i]->otherdecl_cnt()) 
                    {
                    istrm.printf ("    Other Declarations:\n"); 
                    istrm.push_indent(); 
                    list[i]->dump_otherdecl (istrm); 
                    istrm.pop_indent(); 
                    } 
                } 
            else // not the active decl 
                {
                istrm.printf (" (inactive)\n");
                if (list[i]->active())
                    istrm.printf ("    active: %s (%s)\n", list[i]->active()->txt, 
                                   list[i]->active()->pat_name()); 
                else // no active declaration 
                    istrm.printf ("    no active declaration\n");
                }
            }                
        } 
    use_list (list);
    if (!cmf_test)
        {
        if (list.len()) 
            { 
            istrm.printf ("Declarations in use_list of this stmt:\n"); 
            for (INT i = 0; i < list.len(); i++) 
                istrm.printf ("    %s\n", list[i]->decl_mod_txt()); 
            } 
        if ( (set_arr = pdata->use_set (set_len)) ) 
            { 
      //build a sorted list of entries (so that compare in test is not order dependent)
            KSET use_set (set_arr, set_len);
            DECL_ENTRY_LL decl_ll;
            for (INT index = 0; (index = use_set.next_one (index)); ) 
                decl_ll.insert_sorted (new DECL_ENTRY (pc_info->find_bit_decl (index))); 

      //print out each item in the list
            istrm.printf ("Declarations in use set of this stmt:\n"); 
            for (DECL_ENTRY *d = decl_ll.iterate(); d; d = decl_ll.next())
                istrm.printf ("    %s\n", d->decl->decl_mod_txt());
 
      //delete all of the items in the list 
            while (!decl_ll.empty()) 
                delete (decl_ll.del_head());
            }
        }
    else
        {
        DECL_ENTRY_LL decl_ll;
        if (list.len())
            {
            for (INT i = 0; i < list.len(); i++)
                decl_ll.insert_sorted (new DECL_ENTRY (list[i]));
            }
        if ( (set_arr = pdata->use_set (set_len)) ) 
            { 
            KSET use_set (set_arr, set_len);
            for (INT index = 0; (index = use_set.next_one (index)); ) 
                decl_ll.insert_sorted (new DECL_ENTRY (pc_info->find_bit_decl (index))); 
            }

      //print out each item in the list
        if (!decl_ll.empty())
            {
            istrm.printf ("Declarations in use set and use_list of this stmt:\n"); 
            for (DECL_ENTRY *d = decl_ll.iterate(); d; d = decl_ll.next())
                istrm.printf ("    %s\n", d->decl->decl_mod_txt());
            }

      //delete all of the items in the list 
            while (!decl_ll.empty()) 
                delete (decl_ll.del_head());

        }
        
  //dump statement type specific information 
    if (!(flags & PARSE_ERR))
        {
        pdata->print (istrm, sts); 
        istrm.printf ("\n");
        } 
}

 
/*-h-   TEXT *PAT_STMT::pat_name() 
 * 
 *      Returns the pattern or module name that contains this statement.  Returns
 *      "none" if the pattern does not have a dp_pattern statement as its first 
 *      non-null statement 
 */ 
 
TEXT *PAT_STMT::pat_name() 
{ 
    PAT_BUFF    *pbuff; 
 
    pbuff = find_pat_buff(); 
    return (pbuff->name());
}        


/*-h-   VOID PAT_STMT::use_list_to_set (decl, bit) 
 * 
 *      DECL        *decl       - declaration that has changed to set method 
 *      INT         bit         - bit now used to identify declaration 
 * 
 *      use_list_to_set changes the method for identifying the specified 
 *      declaration from the use list method (stored in udlist) to the 
 *      set method (stored as part of the varying data) 
 */ 

#ifdef USE_LIST_TO_SET
 
VOID PAT_STMT::use_list_to_set (DECL *decl, INT bit) 
{ 
    DECL    **use; 
    INT     len; 
 
  //get the current use list
    use = use_list (len); 
 
  //look for the declaration we are to remove
    while (--len >= 0) 
        if (*use == decl) 
            break; 
 
  //if we didn't find it something is terribly wrong
    if (len < 0) 
        crash (STS_ERROR, "Can't find declaration %08X in PAT_STMT::use_list_to_set\n", 
               decl); 
 
  // 
 
#endif 
 
/*-h-   TEXT *PAT_STMT::err_msg (INT &pos) 
 * 
 *      INT         &pos            - position in line of error (if known) 
 * 
 *      err_msg returns a pointer to a message that describes the error in this 
 *      statement.  If the statement is not in error it returns NULL 
 */ 
 
TEXT *PAT_STMT::err_msg (INT &pos) 
{
    static TEXT msg[1025]; 
    STS         sts;
    VOID        *use_info;

    pos = 1;

    if (parse_err())
        { 
        PAT_DATA    *local_pdata;

        local_pdata = parse (use_info, sts); 
        delete (local_pdata);
        strcpy (msg, sts.msg()); 
        pos = curval.pos; // assume the error occurred at the last token processed
        return (msg);        
        } 
    else if (use_err()) 
        { 
        use_err_msg (sts);
        strcpy (msg, sts.msg()); 
        return (msg);
        }

  //no error 
    return (NULL); 
}    


/*-h-   PIN_DATA *parse_format_chars (char_num)
 *      COUNT char_num  -- number of format character counted from
 *                         first format char in vector including
 *                         all continuation lines up to the character
 *                         under the cursor.
 *
 *  Returns the address of a PIN_DATA object corresponding to the format
 *  character numbered 'char_num'
 */

PIN_DATA *PAT_STMT::parse_format_chars (COUNT char_num)
    { 
    COUNT count = 1;
    PAT_STMT *s;
    PIN_DATA_LL *pd_ll;
    PIN_DATA *pd;  
    UCODE_DATA_LL *cd_ll;
    UCODE_DATA    *cd;
    char c; 
    BOOL ssd_loop = NO; 
    COUNT lline; 

    if (parse_err()  || use_err() )
        return NULL;

    lex_lines.clear();
    lex_lines.append (txt); 
    s = next();
    while (s && (s->txt[0] == '+'))
        {
        lex_lines.append (s->txt);
        s = s->next();
        }
    use_lex_lines();

    get_tok();  // '*'
  
    if (scope->stype() == CPM_START_STMT)
        pd_ll = pc_info->cpm_pin_def();
    else
        pd_ll = pc_info->dpm_pin_def(); 

    cd_ll = pc_info->ucode_def();

    pd = pd_ll->iterate(); 
    cd = cd_ll->iterate();

    for (lline = 1; lline <= lex_lines.len(); lline++)
        {
        for (; pd ; pd = pd_ll->next() )
            {
            if (pd->flags & (REF_PIN | CONST_PIN))
                continue;
            if (ssd_loop && !pd->ssd_pin())
                continue; 

            if (count == char_num)
                return pd;  

            c = get_char_nsp(); 

            if (c == '*' || c == '\n')
                break;
            count ++;
            } 

        // loop may terminate before getting terminating asterisk for current
        // line
        if (ssd_loop && !pd && c != '*')
            get_char_nsp();
         
        while (cd && cd->ucode != SSD_VECTOR_TYP) 
            {
            while (get_tok() != O_SEMI); 
            cd = cd_ll->next();
            }  
        if (cd)  // ssd continuation lines present
            {
            ssd_loop = YES; 
            while (get_tok() != O_TIMES);
            pd = pd_ll->iterate();
            }
        }
        return NULL;
    }  

/*-h-   TEXT *extended_text (buffer, buffer_size)
 *      TEXT *buffer           -- buffer in which to write text
 *      COUNT buffer_size      -- size of buffer
 *
 *  Writes into buffer, text of statement and text of following continuation lines
 *  separated by newlines taking care not to exceed buffer size.
 */

TEXT *PAT_STMT::extended_text (TEXT *buffer, COUNT buffer_size)
    {   
    buffer_size --; 
    *buffer = '\0';
    if (!buffer || buffer_size < 1)
        return buffer; 

    if ((int)strlen (text()) > buffer_size)
        return buffer;

    strcpy (buffer, text());
    buffer_size -= strlen (buffer);

    for (PAT_STMT *p = next(); p && p->text() && p->text()[0] == '+'; 
         p = p->next())
        { 
        TEXT *pt = p->text();
        INT len = strlen (pt);
        if (len > buffer_size -2)
            return buffer; 

        strcat (buffer, "\n");
        strcat (buffer, pt);
  
        buffer_size -= (len + 1);
        }  
    
    return buffer;
    }
    
    
