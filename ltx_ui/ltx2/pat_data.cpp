/* PAT_DATA.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *                                      
 *  03-16-94    alb     PAT_CONST::operator== : compare private status of
 *                      const_data objects.  PAT_CONST::use : call 
 *                      PAT_INFO::declare_sym for private constants
 *  03-15-94    alb     Added parse and use support for private constants
 *  02-18-94    Leo     Changed include of subs.hxx to include of pat_subs.hxx.
 *  02-02-94    alski   Moved write_hdr for STMT_OBJ_ENTRY here since it can't
 *                      always be inlined.
 *  08-24-93    alb     Added PAT_SCOPE_STMT as allowed scope for constant
 *                      declarations.
 *  10-29-91    JHP     Added PAT_CONST::use_err() routine
 *  09-23-91    JHP     Changed PAT_CONST::use() to export constants to using 
 *                      cadence modules
 *  07-16-91    JHP     Changed PAT_CONST::use() to set the declaration that 
 *                       corresponds to a constant 
 *  07-01-91    EYM     Implemented PAT_CONST::operator==()
 *  06-30-91    JHP     Changed calls to declare and lookup to pass a sts 
 *                       parameter
 *  06-04-91    EYM     Reformatted 
 *  06-04-91    JHP     Checked status after call to pat_get_expr in PAT_CONST::parse()
 *                      changed creation of constant symbol to create a new
 *                       copy of the symbol rather than pointing to the one in
 *                       the declaring statement
 *  05-08-91    Ken     Removed all PAT_DATA classes except PAT_USE and PAT_CONST
 *                          created pat_fmt.cxx, pat_hdr.cxx, pat_chan.cxx,
 *                          pat_dsp.cxx, pat_scope.cxx, and vectors.cxx
 *  05-03-91    EYM     Implemented PAT_USE_DSP::parse() method
 *  04-26-91    JHP     Removed C++ Warnings
 *  03-15-91    Ken     Created file to hold methods for pattern compiler objects
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2_error.h"

#include "include/pat_subs.hxx"
#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/sts.hxx"
#include "include/list.hxx"
#include "include/pat_expr.hxx"
#include "include/pat_util.hxx"

/*-h- VOID STMT_OBJ_ENTRY::write_hdr (STRM &strm, STS &sts)
 *
 *    STRM &strm    - the stream to write the header out onto.
 *    STS  &sts     - the resultant status.
 *
 *    Writes the header information onto a stream.
 */

VOID STMT_OBJ_ENTRY::write_hdr (STRM &strm, STS &sts)
	{ 
	strm.write (&stmt_type, sizeof (PAT_STYPE), sts); 
	if (!sts.ok()) return;
	strm.write (flags, sts); 
	if (!sts.ok()) return; 
	strm.write (src_len, sts); 
	}        

/*-h- VOID PAT_CONST::parse (PAT_STYPE , VOID *&, STS &sts)
 *
 *      PAT_STYPE                 - type of pattern statement;
 *                                  CONST_STMT in this case.
 *
 *      STS        &sts           - returned status 
 *                   
 *      Parse method of PAT_CONST class
 *      Parses 'const' statement.      
 *      Creates const_ll list of CONST_DATA type objects for every
 *      constant identifier declared in this statement;
 *      by call to pat_get_expr() gets a value for each constant;
 *      values can be of INT, REAL, SET or LIST type.
 *      The beginning of the statement 
 *      'const' is assummed to have been already read. 
 *      
 *      The syntax of the stetement:
 *
 *      const <name> = <val> [,<name> = <val>] ...
 *
 *      <name>      => any symbol name 
 *      <val>       => constant expression
*/
VOID PAT_CONST::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    CONST_DATA     *const_data;
    PSYM_CONST     *term;           
    PSYM           *tmp;  
    BOOL           private_const = NO;

    // check the scope  -- PAT_SCOPE_STMT is necessary since cnstant definitions can appear in a
    // module which does not have a pattern module statement: constant definition modules are
    // shareable with Cadence

    if ((clev != NEW_MODULE_SCOPE) && (clev != PAT_START_STMT) && (clev != PAT_MOD_STMT) && 
        (clev != BEGIN_CONST_STMT) && (clev != PAT_SCOPE_STMT) && (clev != BEGIN_PRIVATE_STMT))
        
        { 
        sts.error (BAD_STMT_POSITION, "constant definition not legal in this scope"); 
        return; 
        }  

     if (clev == BEGIN_PRIVATE_STMT || is_private())
        private_const= YES;

    // in a loop until end of line take constants separated by 
    // commas and put them on the list CONST_DATA_LL const_ll.

    do  {               
        get_new_id(sts);
        if(!sts.ok())
            return;

        const_data = new CONST_DATA; // create new object to keep
                                     // value and name of the constant 
        const_data->const_private = private_const;
        strcpy(const_data->name, curval.vals.id); // copy the name

        if(!pat_need(O_GETS,sts))
            return;

        // get the value of the const 
        term = pat_get_expr(sts); 
        if (!sts.ok())
            return;

        const_data->val = *term;

        // connect the constant to the list of constants declared in this statement
        const_ll.append(const_data);

        //create temp symbol
        tmp = pc_info->temp_sym(const_data->name);
        tmp->val = term;

        } while (found(O_COMMA));
        
    return;
    }



/*-h- VOID PAT_CONST::use ( VOID *&use_info, STS &sts)
 *                                         
 *      VOID      *&use_info      - not used
 *      STS        &sts           - returned status 
 *                   
 *      Use method of PAT_CONST class
 *     
 *      Creates entries in the pattern symbol table
 *      for every constant declared in the 'const' statement.
*/

VOID PAT_CONST::use (VOID *&, STS &sts)
    { 
    CONST_DATA *const_data;
    PSYM       *sym;

    //don't make any declarations unless all declarations can be safely made 
    for ( const_data = const_ll.iterate(); const_data; const_data = const_ll.next()  )
        {
        if(!pc_info->declare_sym_ok(const_data->name))
            {
            pc_info->declare_sym(const_data->name, sts); // make sure we get on list of declaring stmts
            return; 
            }
        }

    // create entries in symbol table for each constant

    for ( const_data = const_ll.iterate(); const_data; const_data = const_ll.next())
        {         
        // declare_sym is a virtual function
        // PMOD_BUFF::declare_sym exports symbols to using patterns while
        // PAT_INFO::declare_sym does not.  For global constants, pc_info
        // is a PMOD_BUFF *.  At pattern level, the two calls invoke the
        // same function:  pc_info is a PAT_INFO *.

        if (!(const_data->const_private))
            sym = pc_info->declare_sym(const_data->name,  sts); 
        else
            sym = pc_info->PAT_INFO::declare_sym (const_data->name, sts);

        // assign the value to symbol in the table

        sym->val = new PSYM_CONST (const_data->val, sym); 
        sym->val->psym_private (const_data->const_private);

      //export the constant to cadence          
      // YES argument: do not flag multiple attempts to export same constant;
      // constants are the one class of symbol that may appear in modules used
      // by both patterns and Cadence; NO is the default
        
        //if (!sym->val->psym_private())
            //pc_info->export_sym_to_cadence (sym, YES);
        }  // end of main loop

    return;

    }


/*-h-   VOID PAT_CONST::use_err (stmt, sts) 
 * 
 *      PAT_STMT    *stmt       - associated stmt, unused here
 *      STS         &sts        - returned status
 * 
 *      Returns the error message from the last use() of this statement 
 */ 
 
VOID PAT_CONST::use_err (PAT_STMT *, STS &sts) 
{ 
    CONST_DATA *const_data;

    for ( const_data = const_ll.iterate(); const_data; const_data = const_ll.next()  )
        {
        if(!pc_info->declare_sym_ok(const_data->name))
            {
            sts.error (MULTIPLY_DEF, "%s is already declared", const_data->name);
            return; 
            }
        }
} 

/*-h- VOID   PAT_CONST::print (STRM &strm , STS & sts)  
 *
 *     STRM    & strm  -  stream file for printing
 *     STS     & sts   -  returned status; not used
 *
 *     Print method of PAT_CONST class;
 *     prints out names and values of the declared constants.
*/                                                           

VOID PAT_CONST::print (STRM &strm, STS &)  
    {
    CONST_DATA  *const_data;

    strm.printf ("Constants defined:\n\t\t");

    for (const_data = const_ll.iterate(); const_data; const_data = const_ll.next())
        {                 
        strm.printf("%s = ",const_data->name);
        const_data->val.print(strm);       
        strm.printf("\n\t\t");
        } // end of for loop
    
    } // end of print()

/*-h- BOOL PAT_CONST::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_CONST struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has CONST_STMT type, then that 
 *  pdata and current pat_const have the same value.  They 
 *  are defined to have the same value if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_CONST::operator==(PAT_DATA &pdata) 
    {
    CONST_DATA *const_data, *new_const_data;
    PAT_CONST  *pd = (PAT_CONST *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != CONST_STMT)
        return(NO);  

    if (is_private() != pd->is_private())
        return NO;
        
    //check the size of CONST_DATA_LL lists for both PAT_CONST
    if(const_ll.size() != pd->const_ll.size())
        return(NO);

    for ( const_data = const_ll.iterate() , new_const_data = pd->const_ll.iterate();
          const_data;
          const_data = const_ll.next(), new_const_data = pd->const_ll.next())
        {
        if(strcmp(const_data->name, new_const_data->name))
            return(NO);
      //  if (const_data->const_private != new_const_data->const_private)
      //      return NO;
        //check PSYM_CONST vals for both
        if(!(const_data->val == new_const_data->val))
            return(NO);
        }              

    return(YES);
    }



