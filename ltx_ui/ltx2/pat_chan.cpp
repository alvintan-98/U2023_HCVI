
/* PAT_CHAN.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  95-11-28    jfs     Changed calls to PSYM_CONST::int_val() to pass sts and handle
 *                         error returns for SPR 6766.
 *  02-18-94    Leo     Changed include of subs.hxx to include of pat_subs.hxx.
 *  11-23-93    Ken     In PAT_CHAN::print wrong check was made for ssd record
 *  07-20-93    Ken     Added ssd capability
 *  06-09-93    alb     PAT_CHAN::use, add to 06-04-93 changes, handling of
 *                      pattern versus pattern module
 *  06-07-93    alb     PAT_CHAN::operator==, return NO if no. of label or
 *                      number of sets differ before attempting name comparisons
 *                      otherwise get bogus addresses.
 *  06-04-93    alb     PAT_CHAN::use, export to cadence
 *  05-12-93    Ken     Changed Bools in pat_chan class to flag word 
 *  08-Mar-92   JHP     Changed pat_chan::use() to allocate new copies of the 
 *                      PPF_CODE rather than leaving pointers from the table 
 *                      into the statements 
 *  17-Oct-91   JHP     Added support for use errors
 *  16-Jul-91   JHP     Fixed parse error when the set declared by  
 *                       define dp chan is not already defined (missing {} in 
 *                       nested if/else)
 *                      Tried to fix other problems relating to the 'in <set>' 
 *                       construct -- not really fixed
 *  01-Jul-91   EYM     Added operator==(const PAT_DATA &pdata)
 *  06-30-91    JHP     Changed calls to lookup() and declare() to pass in 
 *                       sts parameters
 *  06-09-91    JHP     Changed parse() to not check for multiply defined
 *                       pins.
 *                      Changed parse() to use lookup_fmt rather than using
 *                       the format table directly
 *                      Changed use() to only declare the channels if all of
 *                       the channels can be declared
 *  06-04-91    Ken     Reformatted & Removed include files not needed
 *  06-04-91    JHP     Add check for correct scoping
 *                      Changed use() to use declare_pin rather than lookup_pin
 *                      Changed name of pin->flags to pin->cflags
 *  05-08-91    Ken     Created file from pat_data.cxx reorganization
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2_error.h"
#include "include/patrn_defs.h"

#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_chan.hxx"
#include "include/sts.hxx"
#include "include/list.hxx"
#include "include/pat_expr.hxx"
#include "include/pat_subs.hxx"
#include "include/pat_util.hxx"
#include "include/string.hxx"
#include "include/pmod_buff.hxx"

/*-h- CONSTRUCTOR PAT_CHAN::PAT_CHAN()
 *
 *   Constructor for PAT_CHAN class
 *   
 */  
CONSTRUCTOR PAT_CHAN::PAT_CHAN()
    {
    cflags = 0;
    ppf_a = ppf_b = NULL;
    fch_1 = fch_2 = '\0';
    db_ans = 1;
    ssd_fmt = SSD_NO_FMT;
    }

/*-h- DESTRUCTOR PAT_CHAN::~PAT_CHAN()
 *
 *   Destructor for PAT_CHAN class
 *   
 */
DESTRUCTOR PAT_CHAN::~PAT_CHAN()
    {
    delete(ppf_a);
    delete(ppf_b);
    ppf_a = ppf_b = NULL;
    TEXT *p = NULL;
    for (int j = 0; j < sets.len(); j++)
      if ((p = sets[j]))
	delete [] p;
    TEXT *q = NULL;
    for (int k = 0; k < labels.len(); k++)
      if ((q = labels[k]))
	delete [] q;
    }

/*-h- CONSTRUCTOR PPF_CODE::PPF_CODE(BOOL side)
 *
 *   BOOL side - side of a channel: YES if side 'A', NO if side 'B'
 *   
 *   Constructor for PPF_CODE class
 */
CONSTRUCTOR PPF_CODE::PPF_CODE(BOOL side)
    {
    drv_cmp = side;
    defined = 0;
    args.arg = 0;
    args.drv.tristate = 0;
    args.drv.load = 0;
    args.drv.static_fmt = 0;
    args.cmp.no_fail = 0;
    args.cmp.mode = 0;
    }

/*-h- DESTRUCTOR PPF_CODE::~PPF_CODE()
 *
 *   Destructor for PPF_CODE class *
 */                         
DESTRUCTOR PPF_CODE::~PPF_CODE()
    {
    }

/*-h- BOOL PAT_CHAN::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_CHAN struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_CHAN_STMT type, then that 
 *  pdata and current pat_chan have the same value.  They 
 *  are defined to have the same value if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_CHAN::operator==(PAT_DATA &pdata) 
    {
    LCOUNT len, index;
    PAT_CHAN  *pd = (PAT_CHAN *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != DEF_CHAN_STMT)
        return(NO);
        
    if( (cflags != pd->cflags) || (fch_1 != pd->fch_1) || (fch_2 != pd->fch_2) || (db_ans != pd->db_ans) )
        return(NO);
    
    //check the PAT_CHAN lists
    if(!(chans == pd->chans))
        return(NO); 

    if (labels.len() != pd->labels.len())
        return NO;

    if (sets.len() != pd->sets.len())
        return NO;

    len = labels.len();                     // get the number of labels declared 
    for (index = 0; index < len; index++)   // compare names
        if(strcmp(labels[index], pd->labels[index]) != 0)
            return(NO);

    len = sets.len();                       // get the number of sets declared 
    for (index = 0; index < len; index++)   // compare names
        if(strcmp(sets[index], pd->sets[index]) != 0)
            return(NO);
            
    //compare ppf's if we're not an ssd pin
    if (!ssd_pin())
        {
        if (pd->ssd_pin())
            return (NO);
        if( (!(*ppf_a == *(pd->ppf_a))) || (!(*ppf_b == *(pd->ppf_b))) )
            return(NO);
        }
    // compare the ssd format
    else if (ssd_fmt != pd->ssd_fmt)
        return(NO);

    return(YES);
    }
                   
/*-h- BOOL PPF_CODE::operator==(const PPF_CODE &ppf_code)
 *
 *   PPF_CODE &pconst  - PPF_CODE to compare with
 *
 *   Returns YES if this  is equal to ppf_code.
 *   Returns NO otherwise.
 */
BOOL PPF_CODE::operator==(const PPF_CODE &ppf_code)
    {
    if( (drv_cmp != ppf_code.drv_cmp) ||
        (defined != ppf_code.defined) ||
        (args.arg != ppf_code.args.arg) ||
        (args.drv.tristate != ppf_code.args.drv.tristate) ||
        (args.drv.load != ppf_code.args.drv.load) ||
        (args.drv.static_fmt != ppf_code.args.drv.static_fmt) ||
        (args.cmp.no_fail != ppf_code.args.cmp.no_fail) ||
        (args.cmp.mode != ppf_code.args.cmp.mode) )
        return(NO);
        
    return(YES);
    }

/*-h- VOID PPF_CODE::pat_set_no_drive_fct ()
 *
 *      pat_set_no_drive_fct nulls out the function definition of the pin 
 */ 
VOID PPF_CODE::pat_set_no_drive_fct()
 
    { 
    drv_cmp = NO;
    args.cmp.no_fail = CMP_UNDEFINED;
    }

/*-h-  VOID PAT_CHAN::parse (PAT_STYPE , VOID *&, STS &sts)
 *
 *      PAT_STYPE                 - type of pattern statement;
 *                                  DEF_CHAN_STMT in this case.
 *      STS        &sts           - returned status 
 *
 *      Parses 'define dp chan' statement.
 *      Creates lists:
 *          - of channals declared in the statement;
 *          - of names assigned to those channals;
 *          - of sets to put those chans in.       
 *      Collects the hardware information about the channals. 
 *
 *      The syntax of the statement:
 *
 *      define dp chan <val> [<id_phrase>] [muxed] [xtal] [dual] [<fct_phrase>] [<fmt>]
 *               or
 *      define dp chan <val> ssd confi[uration] as <ssd_fmt> [<id_phrase>]         
 *                              
 *      <val>        => any literal constant, set or list
 *      <id_phrase>  => [as <label_lst>] [in <set_lst>]
 *      <label_lst>  => <label_id> [,<label_lst>]
 *      <set_lst>    => set <set_id> [,<set_lst>]
 *      <fmt>        => format <chr> | format <chr>/<chr>
 *      <chr>        => any legal format character
 *      <fct_phrase> => <fct_args> [{ and <fct_args>}]
 *                                 [{  ,  <fct_args>}]
 *
 *      <fct_args>   => [ drv_a [tristate <args>][load <args>] |
 *                        drv_b [tristate <args>][load <args>] |
 *                        {cmp_a } [edge]   [no_fail]         |
 *                        {cmp_b } [window]                   |
 *                                 [doublet]                  |
 *                      ]           
 *      <ssd_fmt>    => |format <dfmt> |                
 *                      |compare <cfmt>|
 *                      |record data   |
*/
VOID PAT_CHAN::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    LEX_VAL     tk;       
    PSYM_CONST *term;   
    TEXT        ch[2];
    LCOUNT      i_val;
    WORD        val,i;
    LCOUNT      len;       // length of list or set
    LCOUNT      lab_no;    // number of pin labels
    LCOUNT      index;     
    PSYM       *sym;
    TEXT       *str;
    BOOL        ssd = NO;
    // define the format 
    BOOL side_a = NO; BOOL side_b = NO; BOOL an_and = NO;

    if ((clev != PAT_START_STMT) && (clev != PAT_MOD_STMT))
        { 
        sts.error (BAD_STMT_POSITION, "define channel not legal in this scope"); 
        return; 
        }
    // get the value of channels
    term = pat_get_expr(sts); 
    if (!sts.ok())
        return;         

    // fill out the list of channels depending upon the type of expression
    switch (term->type())
        {
        case INT_TYPE:
            // get the value of pin
            i_val = term->int_val(sts);
            if (!sts.ok()) return;
            if(!check_int(i_val,NO_DIG_PINS,0, sts))
                return;
            val = (WORD) i_val;

            // put the value on the list of pins
            chans.append(val);
            break;
        case SET_TYPE:
            // get pins numbers, checking for errors first
            index = term->set_val(sts).next_one ((WORD)0);
            if (!sts.ok()) return;
            for (index = 0; (index = term->set_val(sts).next_one ((WORD)index));)
                {       
                i_val = index;
                if(!check_int(i_val,NO_DIG_PINS,0, sts))
                    return;
                val = (WORD) i_val;

                // put the value on the list of pins
                chans.append(val);
                }
            break;
        case LIST_TYPE:
            // assign the expression list to channel's list
            chans = term->list_val(sts);
            if (!sts.ok()) return;
           // get the length of the list
            len = chans.len();

            // check pins numbers in the list
            for (index = 0; index < len; index++)
                {
                val = chans[index];    
                if(!check_int(val,NO_DIG_PINS,0, sts))
                    return;
                for(i = 0; i < index; i++)
                    if(val == chans[i])
                        sts.error(MULTIPLY_DEF,"channel %d is already defined in this statement", chans[i]);
                }
            break;
        default:            
            sts.error(BAD_CHAN_VAL, "integer, set or list expected");
            return;
        }   // end switch 

    if(found_id("ssd"))
        {
        ssd = YES;                      // Set it so later we know what's going on
        if (!found_id ("config") && !found_id ("configuration"))
            {
            sts.error (MISSING_TOK, "'config' or 'configuration' expected");
            return;    
            }
        if (!found_id ("as"))   
            {
            sts.error (MISSING_TOK, "'as' expected");
            return;    
            }
        if (found_id ("format"))
            {
            cflags = (cflags & SSD_CLR_FLAGS) | SSD_DRV;
            get_ssd_drv_fmt(sts);
            if (!sts.ok())
                return;         
            }
        else if (found_id ("compare"))
            {
            cflags = (cflags & SSD_CLR_FLAGS) | SSD_CMP;
            if (found_id ("data"))
                ssd_fmt = SSD_C_DATA;
            else if (found_id ("logic"))
                ssd_fmt = SSD_C_LOGIC;
            else
                {
                sts.error (MISSING_TOK, "'data' or 'logic' expected");
                return;    
                }
            }  
        else if (found_id ("record"))
            {
            cflags = (cflags & SSD_CLR_FLAGS) | SSD_REC;
            if (!found_id ("data"))   
                {
                sts.error (MISSING_TOK, "'data' expected");
                return;    
                }
            }
        else
            {
            sts.error (MISSING_TOK, "'format', 'compare', or 'record' expected");
            return;    
            }
        }

    // get the labels if any
    if(found_id("as"))
        {
        do 
            {       
            // create the copy of the label's id
            str = str_make(get_new_id(sts));
            if(!sts.ok())
                return;
            pc_info->temp_sym(str); // create temporary symbol
            labels.append(str);     // add to the list                                
            } while(found(O_COMMA));
        
        // check if there is the only pin on the pin list;
        // if there is not one pin, check that number of pins equals the number of labels listed

        len = chans.len();      // number of channals declared in this stmt                                    
        lab_no = labels.len();  // number of labels declared in this stmt
        if(len > 1)
            {
            if (lab_no != len)
                {
                sts.error(BAD_DP_CHAN, "Number of channels and labels do not match");             
                return;    
                }
            }
        }  // end of processing pin labels

    // get  sets if any
    if(found(K_IN))
        {
        if(!pat_need(K_SET,sts))
            return;
        do  
            {       
            str = str_make(get_new_id(sts));  // get set id
            if(!sts.ok())
                return;

          //determine if the symbol has already been declared
            sym = pc_info->find_sym (str); 
 
          //if symbol already declared 
            if (sym && (sym->flags & DECL_DEFINED)) 
                { 
              //use lookup to maintain incremental linkages (find_sym does not) 
                sym = pc_info->lookup_sym (str, sts);
                if (!sts.ok()) 
                    return; 

              //symbol must be a set
                if( (sym->val->psym_type() != CONST_PTYPE ) || ( ((PSYM_CONST *)sym->val)->type() != SET_TYPE) )
                    {
                    sts.error(BAD_SET_CONST, "%s should be of set type", sym->name());
                    return;    
                    }
                }
            else  // symbol not already declared -- we'll declare it in use() 
                pc_info->temp_sym(str);   //create temp symbol

          //add to the list of sets
            sets.append(str);
            } while(found(O_COMMA));
        } // end "in"

// If this is an SSD pin,, then we're done here
    if (ssd) 
        {
        tk = get_tok();
        if (tk != L_EOL)
            sts.error (BAD_DP_CHAN, "invalid token '%s'", 
                       cur_lex_txt (tk));
        back_tok (tk);
        return;
        }

//  GET THE PIN FUNCTION HERE 
    if (found_id ("muxed"))
        cflags |= MUXED_ON;
    if (found_id ("xtal"))
        cflags |= XTAL_ON;
    if (found_id ("dual"))
        db_ans = 2;

    // create and fill out PPF_CODE objects 
    ppf_a = new PPF_CODE(YES); ppf_b = new PPF_CODE(NO);

    
    //check for the first comma or and here
    if(found(K_AND) || found(O_COMMA))
        {
        sts.error(BAD_DP_CHAN,"Wrong use of ',' or 'and'");
        return;
        }
    do
        {
        if( found_id("drv_a") || found_id("drv"))
            {
            if(side_a)
                {
                sts.error(MULTIPLY_DEF,"A side of pins already programmed");
                return;
                }
             side_a = YES;
             ppf_a->pat_get_drive_fct(sts);
             if(!sts.ok())
                return;
            }
        else if(found_id("cmp_a"))
            {
            if(side_a)
                {
                sts.error(MULTIPLY_DEF,"A side of pins already programmed");
                return;
                }
            side_a = YES;
            ppf_a->pat_get_compare_fct();
            if(!sts.ok())
                return;
            }
        else if(found_id("drv_b"))
            {
            if(side_b)
                {
                sts.error(MULTIPLY_DEF,"B side of pins already programmed");
                return;
                }
            side_b = YES;
            ppf_b->pat_get_drive_fct(sts);
            if(!sts.ok())
                return;
            }
        else if( found_id("cmp_b") || found_id("cmp"))
            {
            if(side_b)
                {
                sts.error(MULTIPLY_DEF,"B side of pins already programmed");
                return;
                }
            side_b = YES;
            ppf_b->pat_get_compare_fct();
            if(!sts.ok())
                return;
            }
        if(an_and) 
            {
            if(side_a && side_b)
                break;
            else
                {
                sts.error (MISSING_TOK, "'drv_a','drv','drv_b','cmp_a', cmp_b' or 'cmp' expected");
                return;    
                }
            }
        else
            an_and = YES;
        } 
    while ( found(K_AND) || found(O_COMMA) );

    //set undefined formats if necessary
    if(!side_a) ppf_a->pat_set_no_drive_fct();
    if(!side_b) ppf_b->pat_set_no_drive_fct();    
    
    //get format characters
    ch[0] = ch[1] = '\0';  i = 0;
    if (found_id ("format"))    
        {
        do  {
            ch[i] = get_not_hex_chr(sts);
            if(!sts.ok())
                return;
            if(i == 0)  i++;
            else 
                break;
            } while(found(O_SLASH));
        }
    fch_1 = ch[0];
    fch_2 = ch[1];

    // Check to make sure there's nothing bad left on the line
    tk = get_tok();
    if (tk != L_EOL)
        sts.error (BAD_DP_CHAN, "invalid token '%s'", 
                   cur_lex_txt (tk));
    back_tok (tk);
    return;
    }


/*-h-   VOID export_chan_sym  (sym, mod, redeclared)
 *      PSYM *sym       -- symbol to export
 *      PMOD_BUFF *mod  -- module in which symbol is declared
 *      BOOL redeclared -- whether or not symbol is first declared or not
 *
 *  Exports a dp chan symbol to Cadence while handling the special case
 *  for this statement:  symbols for pins and and sets of pins are declared
 *  over more than one statement.  Special handling is necessary to avoid
 *  multiply-defined symbol errors.  Note that 'mod' must reference a 
 *  pattern module, not a pattern, even if the symbol in question is 
 *  declared at pattern scope.
 */

PRIVATE VOID export_chan_sym (PSYM *sym, PMOD_BUFF *mod, BOOL redeclared)
    {
    DECLP_LIST list; 

    list.append (sym);
    if (redeclared)    
        {
        sym->defined(NO); // otherwise change_declaration (called from
                          // change_cad_decl) tries to reimport it
        //mod->change_cad_decl (list, NO); 
        sym->defined(YES);
        }
    //mod->export_sym_to_cadence (sym);
    //mod->change_cad_decl (list, YES);
    }


        
/*-h-  VOID PAT_CHAN::use (VOID *&, STS &sts)
 *
 *      STS        &sts           - returned status 
 *
 *      Creates entries in the pattern pin table for pins
 *      declared in the 'define dp chan' statement;
 *      for every pin in the table, includes the hardware
 *      information obtaned in parse() phase.
 *      Includes label names for each pin, if any, in the pattern symbol table.
 *      Includes pin numbers into declared sets.
 *      All error checks were done in parse().
*/

VOID PAT_CHAN::use (VOID *&, STS &sts)
    {
    LCOUNT      len, index, idx, lab_no, set_no; 
    WORD        pin_no;
    PIN_DECL   *pin;
    PSYM       *sym;
    PSYM_CONST *val;
    BOOL       redeclared; 


  //don't make any declarations unless all declarations can be safely made 
    for (idx = 0; idx < chans.len(); idx++)
        { 
        if (!pc_info->declare_pin_ok (chans[idx]))
            { 
            pc_info->declare_pin (chans[idx], sts); // make sure we get on list of declaring stmts
            return; 
            }
        }
    lab_no = labels.len();     // get the number of labels declared in this stmt
    for (index = 0; index < lab_no; index++)
        { 
        if (!pc_info->declare_sym_ok (labels[index]))
            { 
            pc_info->declare_sym (labels[index], sts); // make sure we get on list of declaring stmts
            return; 
            }
        }
    
    //  get the pin list length
    len = chans.len();

    // create entries in pin table for each pin
    for(index = 0; index < len; index++)
        {              
        pin_no = chans[index]; // get next pin number
        pin = pc_info->declare_pin (pin_no, sts);

        // assign values to the pin
        pin->cols = db_ans;
        pin->cflags = cflags;

        // fill in the format chars
        if( (fch_1 != '\0') || (fch_2 != '\0'))
            pin->cflags |= CONST_PIN;
        pin->const_fmt1 = fch_1;
        pin->const_fmt2 = fch_2;

        // fill in functions
        if (ssd_pin())
            pin->ssd_fmt = ssd_fmt;
        else
            {
            pin->ppf_a = new PPF_CODE (*ppf_a);
            pin->ppf_b = new PPF_CODE (*ppf_b);
            }
        }   // end of for loop
                                  
    // create entries in symbol table for each pin label
    for (index = 0; index < lab_no; index++)
        {
        sym = pc_info->declare_sym(labels[index], sts);

        // assign the value to symbol in the table
        if(len > 1)    
            pin_no = chans[index]; // get next pin number
        else pin_no = chans[0] ; // get the only pin number
        val = new PSYM_CONST((LCOUNT)pin_no);
        sym->val = val;
        //pc_info->export_sym_to_cadence (sym);
        }  // end of make labels

    // expend the declared sets
    set_no = sets.len();
    if(set_no)        // sets were declared in this dp chan
        {
        // include channels declared in this stmts in every set listed
        for(index = 0; index < set_no; index++)
            { 
            redeclared = YES;                  
          //determine if the set has already been declared 
            sym = pc_info->find_sym (sets[index]); 
 
          //if not already declared, declare it 
            if (!sym || !(sym->flags & DECL_DEFINED))
                {
                sym = pc_info->declare_sym (sets[index], sts);
                if (!sts.ok())  // no errors are expected here
                    return;
                sym->val = new PSYM_CONST (*(new KSET(16)), sym); 
                redeclared = NO;
                } 
             
            // get the pin numbers and include in the set
            for (idx = 0; idx < len ; idx++) 
                {
                pin_no = chans[idx] ;
          
                // set the set_size
                KSET &kset = ((PSYM_CONST *)sym->val)->set_val(sts);
                if (!sts.ok()) return;
                if ( kset.size() < pin_no )
                    kset.set_size((WORD)pin_no);
                    
                kset.set_bit((WORD)pin_no);
                }  // end of pin loop 
            if (pc_info->is_module())             
                export_chan_sym (sym, (PMOD_BUFF *)pc_info, redeclared);

            } //end of for 
        }   // end if set_no
    }  // end of PAT_CHAN::use()

/*-h-   VOID PAT_CHAN::use_err (stmt, sts) 
 * 
 *      PAT_STMT    *stmt           - associated stmt, unused here
 *      STS         &sts            - returned status 
 * 
 *      Returns the error associated with the last call to use() 
 */ 
 
VOID PAT_CHAN::use_err (PAT_STMT *, STS &sts) 
{
    LCOUNT      index, idx, lab_no;

    for (idx = 0; idx < chans.len(); idx++)
        { 
        if (!pc_info->declare_pin_ok (chans[idx]))
            { 
            sts.error (MULTIPLY_DEF, "Pin %d is already declared", chans[idx]);  
            return; 
            }
        }
    lab_no = labels.len();     // get the number of labels declared in this stmt
    for (index = 0; index < lab_no; index++)
        { 
        if (!pc_info->declare_sym_ok (labels[index]))
            { 
            sts.error (MULTIPLY_DEF, "%s is already declared", labels[index]);
            return; 
            }
        }

    sts.clear(); 
}

     
/*-h- VOID   PAT_CHAN::print (STRM &strm , STS & = sts)  
 *
 *     STRM    & strm  -  stream file for printing
 *     STS     & sts   -  returned status; not used
 *
 *     Print method of PAT_CHAN class;
 *     prints out pins and related information defined in 'define dp chan' statement.
*/                                                           
VOID PAT_CHAN::print (STRM &strm, STS &)  
    {
    LCOUNT       index;     

    strm.printf (" Channels defined:  ");
    for (index = 0; index < chans.len();index++)
        {                                 
        if(index != 0)
            strm.printf(",");
        strm.printf("%d",chans[index]);
        }
    strm.printf("\n");                
    if(labels.len())
        {
        strm.printf (" Labels defined  :  ");
        for(index = 0; index < labels.len(); index++)
            {
            if(index != 0)
                strm.printf(",");
            strm.printf("%s",labels[index]);
            }
        strm.printf("\n");                
        }
    if(sets.len())
        {
        strm.printf (" Sets defined    :  ");
        for(index = 0; index < sets.len(); index++)
            {
            if(index != 0)
                strm.printf(",");
            strm.printf("%s",sets[index]);
            }
        strm.printf("\n\n");                
        }                       
    strm.printf(" muxed = %s    xtal = %s    dual = %s\n\n",                
                 ((cflags & MUXED_ON) ? "YES" : "NO"),
                 ((cflags & XTAL_ON)  ? "YES" : "NO"),
                 ( (db_ans == 2)   ? "YES" : "NO") );

    if (ssd_pin())
        {
        if (cflags & SSD_DRV)
            {
            strm.printf ("SSD Pin set to drive ");
            if (ssd_fmt == SSD_D_RZ)
                strm.printf ("rz\n");
            else if (ssd_fmt == SSD_D_IRZ)
                strm.printf ("irz\n");
            else if (ssd_fmt == SSD_D_RO)
                strm.printf ("ro\n");
            else if (ssd_fmt == SSD_D_IRO)
                strm.printf ("iro\n");
            else if (ssd_fmt == SSD_D_NRZ)
                strm.printf ("nrz\n");
            else if (ssd_fmt == SSD_D_INRZ)
                strm.printf ("inrz\n");
            else if (ssd_fmt == SSD_D_CLKHI)
                strm.printf ("clkhi\n");
            else if (ssd_fmt == SSD_D_CLKLO)
                strm.printf ("clklo\n");
            else if (ssd_fmt == SSD_D_HIGH)
                strm.printf ("high\n");
            else if (ssd_fmt == SSD_D_LOW)
                strm.printf ("low\n");
            else 
                strm.printf ("undefined\n");
            }   
        if (cflags & SSD_CMP)
            {
            strm.printf ("SSD Pin set to compare ");
            if (ssd_fmt == SSD_C_DATA)
                strm.printf ("data\n");
            else if (ssd_fmt == SSD_C_LOGIC)
                strm.printf ("logic\n");
            else 
                strm.printf ("undefined\n");
            }   
        if (cflags & SSD_REC)
            {
            strm.printf ("SSD Pin set to record data.\n ");
            }   
        }   
    else // Don't try to print these on an SSD pin
        {
        strm.printf (" Function for 'A' side: \n\t\t");                                         
        ppf_a->print(strm);
        strm.printf("\n");
        strm.printf (" Function for 'B' side: \n\t\t");                                         
        ppf_b->print(strm);    
        }

    strm.printf (" Formats defined :  ");                                         
    if(fch_1)
        {
        strm.printf ("%c",fch_1);                                         
        if(fch_2)
            strm.printf ("/%c",fch_2);                                         
        }
    else
        strm.printf(" no formats");
    strm.printf("\n\n");

    } // end of print()

/*-h- VOID PPF_CODE::pat_get_drive_fct(STS &sts)
 *  
 *      STS     &sts  - returned status
 * 
 *      pat_get_drive_fct parses the tristate and load part 
 *      of the 'define dp chan...' statement.
 */ 
 
VOID PPF_CODE::pat_get_drive_fct( STS &sts)
    { 

    drv_cmp = YES;      /* True = Driver */
    defined = 0;

    if (found_id ("tristate"))
        {
        defined |= DP_TRI_DEF;

        if (found_id ("nrz4"))
            args.drv.tristate = TRI_NRZ4;
        else if (found_id ("nrz"))
            args.drv.tristate = TRI_NRZ;
        else if (found_id ("arz"))
            args.drv.tristate = TRI_ARZ;
        else if (found_id ("frz"))
            args.drv.tristate = TRI_FRZ;
        else if (found_id ("active_1"))
            args.drv.tristate = TRI_ACT1;
        else if (found_id ("active_0"))
            args.drv.tristate = TRI_ACT0;
        else
            {
            sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()),"tristate argument"));            
            return;
            }
        }
    else
        if (found_id("driver"))
            {
            defined |= DP_DRIVER_DEF;
            if (found_id ("on"))              
                args.drv.tristate = TRI_DRV_ON;
            else if (found_id("off"))
                args.drv.tristate = TRI_DRV_OFF;
            } 
        else
            if (found(K_STATIC) )
                {                
                if(!pat_need_id("format", sts))
                    return;
                defined |= DP_STATIC_DEF;
                if (found_id("high"))
                    args.drv.static_fmt = STATIC_HIGH;
                else if (found_id("low"))
                    args.drv.static_fmt = STATIC_LOW;
                else if (found_id("clkhi12"))
                    args.drv.static_fmt = STATIC_CLKHI12;
                else if (found_id("clklo12"))
                    args.drv.static_fmt = STATIC_CLKLO12;
                else if (found_id("clkhi34"))
                    args.drv.static_fmt = STATIC_CLKHI34;   
                else if (found_id("clklo34"))
                    args.drv.static_fmt = STATIC_CLKLO34;
                else if (found_id("clkhi1234"))
                    args.drv.static_fmt = STATIC_CLKHI1234;
                else if (found_id("clklo1234"))
                    args.drv.static_fmt = STATIC_CLKLO1234;
                }
    if (found (K_LOAD))   
        {
        defined |= DP_LD_DEF;

        if (found_id ("on"))
            args.drv.load = LD_ON;
        else if (found_id ("off"))
            args.drv.load = LD_OFF;
        else if (found_id ("norm"))
            args.drv.load = LD_NORM;
        else if (found_id ("inv"))
            args.drv.load = LD_INV;
        else if (found_id ("term_lo"))
            args.drv.load = LD_TERM_LO;
        else if (found_id ("term_hi"))
            args.drv.load = LD_TERM_HI;
        else if (found_id ("term_ecl"))
            args.drv.load = LD_TERM_ECL;
        else if (found_id ("term_ttl"))
            args.drv.load = LD_TERM_TTL;
        else   
            {
            sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()), "load argument"));            
            return;
            }
        }
    }

/*-h- VOID PPF_CODE::pat_get_compare_fct()
 * 
 *      pat_get_compare_fct parses the cmp part 
 *      of the 'define dp chan... ' statement.
 */ 
 
VOID PPF_CODE::pat_get_compare_fct()
 
    { 
    drv_cmp = NO;      /* False = Compare */
    defined = 0;


    if (found_id ("edge"))
        {
        args.cmp.mode = CMP_EDGE;
        defined |= DP_CMP_DEF;
        }

    else if (found_id ("window"))
        {
        args.cmp.mode = CMP_WINDOW;
        defined |= DP_CMP_DEF;
        }

    else if (found_id ("doublet"))
        {
        args.cmp.mode = CMP_INTERVAL;
        defined |= DP_CMP_DEF;
        }

    else   
        args.cmp.mode = CMP_EDGE;


    if (found_id ("no_fail"))   
        {
        args.cmp.no_fail = CMP_NO_FAIL;
        defined |= DP_NOF_DEF;
        }

    else   
        args.cmp.no_fail = CMP_ENB_FAIL;
   
    }

/*-h- VOID PPF_CODE::print (STRM & strm)
 *
 *     STRM    & strm  -  stream file for printing
 *
 *     Print method of PPF_CODE class;
 *     prints out the information collected while parsing
 *       define dp chan functions
 */
VOID PPF_CODE::print (STRM & strm)
    {                                   
    if( (!drv_cmp) && (args.cmp.no_fail == CMP_UNDEFINED))
        {
        strm.printf("Undefined\n");
        return;
        }
    if(defined == 0)
        {
        if(drv_cmp)    // driver 
            {
            strm.printf("Driver data:\n\t\t");
            strm.printf("\tDefault\n\t\t");
            }
        else           // comparator
            {
            strm.printf("Comparator data:\n\t\t");
            if(args.cmp.mode == CMP_EDGE)
                strm.printf("\tMode = EDGE\n\t\t");
            else if(args.cmp.no_fail == CMP_ENB_FAIL)
                strm.printf("\tFail enabled\n\t\t");
            else strm.printf("\tFail disabled\n\t\t");
            }          // end comparator
        }  // end defined == 0
    else   
        {
        if(drv_cmp == YES)
            {    
            strm.printf("Driver data:\n\t\t");
            if(defined & DP_TRI_DEF)
                {
                switch(args.drv.tristate)
                    {
                    case TRI_NRZ4:
                    strm.printf("\ttristate = NRZ4\n\t\t");
                    break;
                    case TRI_NRZ:
                    strm.printf("\ttristate = NRZ\n\t\t");
                    break;
                    case TRI_ARZ:           
                    strm.printf("\ttristate = ARZ\n\t\t");
                    break;
                    case TRI_FRZ:
                    strm.printf("\ttristate = FRZ\n\t\t");
                    break;
                    case TRI_ACT1:
                    strm.printf("\ttristate = ACT1\n\t\t");
                    break;
                    case TRI_ACT0:
                    strm.printf("\ttristate = ACT0\n\t\t");
                    break;
                    default:
                    strm.printf("\ttristate = No tristate\n\t\t");
                    break;
                    }
                }

            if(defined & DP_DRIVER_DEF)
                {
                if (args.drv.tristate == TRI_DRV_ON)
                    strm.printf("\tTristate driver ON\n\t\t");            
                else if (args.drv.tristate ==TRI_DRV_OFF)
                    strm.printf("\tTristate driver OFF\n\t\t");            
                     else
                         strm.printf("\ttristate = No tristate driver\n\t\t");                 
                } 
    
            if(defined & DP_STATIC_DEF)
                {
                strm.printf("\tStatic format =");                        
                switch(args.drv.static_fmt)
                    {
                    case STATIC_HIGH:
                        strm.printf("HIGH\n\t\t");                        
                    break;
                    case STATIC_LOW:
                        strm.printf("LOW\n\t\t");
                    break;                
                    case STATIC_CLKHI12:
                        strm.printf("CLKHI12\n\t\t");
                    break;                
                    case STATIC_CLKLO12:
                        strm.printf("CLKL012\n\t\t");
                    break;                
                    case STATIC_CLKHI34:   
                        strm.printf("CLKHI34\n\t\t");
                    break;                
                    case STATIC_CLKLO34:
                        strm.printf("CLKL034\n\t\t");
                    break;                
                    case STATIC_CLKHI1234:
                        strm.printf("CLKHI1234\n\t\t");
                    break;                
                    case STATIC_CLKLO1234:
                        strm.printf("CLKL01234\n\t\t");
                    break;                
                    default:
                        strm.printf("No static format\n\t\t");
                    break;                
                    }
                }

            if(defined & DP_LD_DEF)
                {
                strm.printf("\tload format = ");                                    
                switch(args.drv.load)
                    {
                    case LD_ON:
                        strm.printf("ON\n\t\t");                
                    break;
                    case LD_OFF:
                        strm.printf("OFF\n\t\t");                                
                    break;
                    case LD_NORM:
                        strm.printf("NORM\n\t\t");                                
                    break;
                    case LD_INV:
                        strm.printf("INV\n\t\t");                                
                    break;
                    case LD_TERM_LO:
                        strm.printf("TERM_LO\n\t\t");                                
                    break;
                    case LD_TERM_HI:
                        strm.printf("TERM_HI\n\t\t");                                
                    break;
                    case LD_TERM_ECL:
                        strm.printf("TERM_ECL\n\t\t");                                
                    break;
                    case LD_TERM_TTL:
                        strm.printf("TERM_TTL\n\t\t");                                
                    break;
                    default:
                        strm.printf("No load format\n\t\t");                                
                    break;
                    }
                }  //DP_LD_DEF
            } // end drv_cmp = YES

        else                 // comparator
            {                                     
            strm.printf("\t\tComparator data:\n\t\t");
            if(defined & DP_CMP_DEF)
                {
                switch(args.cmp.mode)
                    {
                case CMP_EDGE:
                    strm.printf("\tmode = EDGE\n\t\t");                                            
                break;
                case CMP_WINDOW:
                    strm.printf("\tmode = WINDOW\n\t\t");                                                        
                break;
                case CMP_INTERVAL:
                    strm.printf("\tmode = INTERVAL\n\t\t");                                                        
                break;
                default:
                    strm.printf("\tmode = EDGE\n\t\t");                                                        
                break;
                    }
                }

        if(args.cmp.no_fail == CMP_NO_FAIL)
            strm.printf("\tfail desabled\n\t\t");                                                            
        else strm.printf("\tfail enabled\n\t\t");
            } // drv_cmp == NO

        } // end defined not 0
    }


/*-h- TEXT get_not_hex_chr(STS &sts)
 *
 *  STS &sts  - returned status
 *  
 *  get_not_hex_chr() takes the next format character
 *  from the input and checks was it declared in
 *  'define dp format' stmt. The character could not
 *  be a 'hex' format.
 *  Returns the format character or an error in sts.
 */  
TEXT get_not_hex_chr (STS &sts)
{
    if (get_fmt_tok(NO)  != L_IDENT)
        {
        sts.error (UNKNOWN_FORMAT, "%s found, format character expected",curval.vals.id );
        return(curval.vals.id[0]);    
        }

    // check this format was defined in dp format
    FMT_DECL *fmt = pc_info->lookup_fmt (curval.vals.id[0], sts); 
    if (!sts.ok()) 
        return(curval.vals.id[0]);    
 
     // check this is not a hex format
    if (fmt->ch_data.hex_data)
        {
        sts.error(BAD_FMT_CHAR, "Constant format '%c' may not be a hex format",curval.vals.id[0]);
        return(curval.vals.id[0]);    
        }

    return(curval.vals.id[0]);
}
/*-h- VOID SSD_FMT_TYPE get_ssd_drv_fmt(STS &sts)
 *  
 *      STS     &sts  - returned status
 * 
 *      get_ssd_drv_fmt parses the specific format type for an ssd drv chan
 *      in the 'define dp chan...' statement.
 */ 
 
VOID PAT_CHAN::get_ssd_drv_fmt(STS &sts)
    { 
    if (found_id ("rz"))
        ssd_fmt = SSD_D_RZ;
    else if (found_id ("irz"))
        ssd_fmt = SSD_D_IRZ;
    else if (found_id ("ro"))
        ssd_fmt = SSD_D_RO;
    else if (found_id ("iro"))
        ssd_fmt = SSD_D_IRO;
    else if (found_id ("nrz"))
        ssd_fmt = SSD_D_NRZ;
    else if (found_id ("inrz"))
        ssd_fmt = SSD_D_INRZ;
    else if (found_id ("clkhi"))
        ssd_fmt = SSD_D_CLKHI;
    else if (found_id ("clklo"))
        ssd_fmt = SSD_D_CLKLO;
    else if (found_id ("hi") || found_id("high"))
        ssd_fmt = SSD_D_HIGH;
    else if (found_id ("lo") || found_id("low"))
        ssd_fmt = SSD_D_LOW;
    else
        sts.error (MISSING_TOK, "ssd drive format expected");
    return;    
    }

