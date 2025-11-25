/* 
 *  pat_buff.cxx  --  provides incrementality for a buffer of pattern statements 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *  97-06-02    bobg    SPR 10363: Added error-checking to write_ascii_to_file().
 *  97-04-22    bobg    SPR 10203: Rewrote cur_err().  Added stmt_err(), 
 *                        stmt_attr(), and line_attributes().  
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732
 *  96-01-26    dano    Added cast to (PAT_STMT *) in call to following_scope()
                        in function insert().
 *  95-06-20    alb     Added find_string
 *  01/16/95    Ken     The STS returned needs to be statis, and cleared!
 *  12-06-94    Leo     Changed PAT_BUFF::add to return the STS of the add. This is
 *                      used to determine whether the statement compiled successfully
 *                      from read_po_pattern in read_object.cxx. [spr 6090]
 *  23-Sep-94   alb      rewrote inquire_format to include continuation lines
 *  19-May-94   alb      Fixed another gnu warning in class LAB_DEL
 *  16-May-94	bsa	Changed label() to label_idx() to make the gnu
 *			compiler happy.
 *  03-31-94    Leo     Added PAT_BUFF::write_ascii_to_file to be called from
 *                      ../editor/cmanag.cxx/write_buff in order to facilitate
 *                      printing of pattern buffers. 
 *  03-25-94    Leo     PAT_BUFF::insert: Add the same checks as are used in ::add
 *                      in order to track continuation lines correctly.
 *  03-11-94    Leo     PAT_BUFF::add: Extend the 8-12-93 fix to include a case
 *                      where a new line is not a continuation line but the next
 *                      one is. [SPR 5141]
 *  01-14-94    Leo     PAT_BUFF::del: check for null next statement before calling
 *                      continuation_check.
 *   01/27/94    judd    Added {...} around case statement containing an
#include <util/ltx_trans_path.h>
 *                       initializer.  Removed unnecessary #includes.
 *  12/2/93     alb     added case for '-' in inquire_ssd_format
 *  11/26/93    alb     defined inquire_ssd_format
 *  11/24/93    alb     defined  parse_format_chars
 *  11/11/93    alb     constructor: return if pat_no is -2 so no pattern no.
 *                      is allocated. Changed second param from WORD to COUNT
 *  11/08/93    alb     PAT_BUFF::err_msg: set pc_curs before calling cs->err_msg
 *  11/03/93    alb     spr 4625: find_cpm_vect, find_dpm_vect: change
 *                      loop terminator to PAT_END_STMT so gtv will find
 *                      vectors when more than one control or data pattern
 *                      in a pattern
 *  10-28-93    alb     Do not return from statement loop in scope_check
 *                      when a closing statement has a parse error.  This appears to
 *                      address the note at the bottom of the history section.
 *  09-22-93    alb     find_error: advance to next statement so fel will work
 *                      when cursor is on line with error, otherwise won't
 *                      advance to next line with error
 *  09-10-93    Ken     Fixed a problem where a continuation line was the 
 *                          last vector in a pattern.
 *  08-12-93    alb     added additional call to continuation_check in add()
 *                      to handle case where not only current statement but 
 *                      previous one must be recompiled.  This occurs when
 *                      new line is not a continuation line but previous one
 *                      is.
 *  08-01-93    alb     find_error: call mark(NEW_DISP_LINE), include editor.h
 *  07-31-93    alb     Initialized errorcount in PAT_BUFF constructor.
 *  07-27-93    alb     Changed inquire_format so it returns original
 *                      define dp format statement text.
 *  07-26-93    JHP     Added a pattern number parameter to the PAT_BUFF
 *                      constructor.  Used when recreating the pattern buffer
 *                      from an object file
 *  07-21-93    JHP     Added support for continuation lines
 *  07-20-93    Ken     Added set_ripple to "header_change"
 *  07-06-93    alb     fixed  inquire_format so it works when format char
 *                      defined at module level
 *  06-29-93    alb     added statement_to_offset(), added reset_cs arg to
 *                      find_c/dpm_vect
 *  06-14-93    alb     PAT_BUFF::find - return NULL rather than call crash
 *                      if mark id is among possible values but mark_arr for
 *                      that index is NULL.
 *  06-08-93    JHP     Added debug_write_timing to print out timing information
 *  06-07-93    alb     modify(): clear sts after uncompile
 *  06-04-93    alb     dump_errors(): fixed the way pattern name is obtained
 *                      when reporting module-level errors and corrected 
 *                      failure to report error on last statement in buffer
 *  04-09-93    jhp     Changed incr_load_vect() to insure that the label table 
 *                      gets reloaded during incremental loads if any of the 
 *                      labels have changed value
 *  02-05-93    alb     Initialized pc_info and pat_buff in dump_errors
 *  01-27-93    alb     Added  unload() and calls in destructor
 *  01-05-93    Ken     Removed [commented out] clear_mod()
 *  12-17-92    alb     added inquire_format
 *  12-11-92    alb     dump_errors: changed call err_msg_b to call err_msg
 *                      reversal of 10-23-92
 *  10-23-92    alb     Added dump_errors()
 *  03-08-92    JHP     Added calls to inc_load to keep track of incremental 
 *                      changes that have occurred. 
 *                      Added incr_load_vects() and clear_mod()
 *  03-02-92    Ken     Added delete chan method to PAT_BUFF
 *  29-Oct-91   JHP     Moved pattern table into prog_info. Added initialization 
 *                      of the new flags field to the constructor.  Changed the 
 *                      setting of SCOPE_CLOSED to or it in in scope_check() so 
 *                      that it doesn't turn off other flags.  Changed the name 
 *                      method so that it uses the name symbol kept in the class 
 *                      rather than searching for the name.
 *  17-Oct-91   JHP     changed modify to delete pdata when it was finished 
 *                      with it
 *  23-Sep-91   JHP     Changed modify() so that it doesn't recompile statements 
 *                      that haven't really changed 
 *  30-Aug-91   JHP     Added routines to support editor functionality (line 
 *                      marking, writing out patterns, determining line numbers 
 *                      etc) 
 *  16-Aug-91   Ken     Fixed dpm variable data size calculation
 *  29-Jul-91   JHP     Changed outer_scope to be allocated rather than be part 
 *                      of PAT_BUFF.  This allows the global pc_info to be 
 *                      correctly set when allocating PAT_SCOPE (it is necessary 
 *                      to allocate pat_scope so that the PAT_STMT destructor 
 *                      doesn't try to free something in the middle of PAT_BUFF)
 *  17-Jul-91   JHP     Fixed destructor to set the global pc_info and pat_buff 
 *                       variables
 *  30-Jun-91   JHP     Added support for modules
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  09-Jun-91   JHP     Changed include style to only include files if they 
 *                       haven't yet been included 
 *                      Changed constructor to turn on debugging in PAT_INFO 
 *                      Fixed resize_vect_use_set() to calculate the size of 
 *                       the varying data w/out the use set and pass that 
 *                       size to CPM_VECTOR::resize_use() 
 *                      Added update_bit_decls()
 *  04-Jun-91   JHP     Created
 * 
 *  Notes: 
 *  ~~~~~~ 
 * 
 *  29-Oct-91   JHP     There is a possible bug in scope_check() when it 
 *                      matches an END_SCOPE to a BEGIN_SCOPE.  If the end_scope 
 *                      is already matched, that statement should be unmatched 
 *                      (SCOPE_CLOSED should be turned off).
 */ 
 
#include <math.h>

#include "include/ltx_std.h"
#include "include/math.hxx"

#ifndef util_h
#   include "include/util.h"
#endif
#ifndef SYMBOL_H
#   include "include/symbol.h"
#endif 
#ifndef LEX_H
#   include "include/lex.h"
#endif 
#ifndef LTX2_H
#   include "include/ltx2.h"
#endif 
#ifndef DP_PATTERN_H
#   include "include/dp_pattern.h"
#endif
#ifndef STRLIB_H 
#   include "include/strlib.h"
#endif 
#ifndef PAT_INFO_HXX
#   include "include/pat_info.hxx"
#endif 
#ifndef PAT_BUFF_HXX
#   include "include/pat_buff.hxx" 
#endif 
#ifndef CPM_VECT_HXX
#   include "include/cpm_vector.hxx"
#endif 
#ifndef TEST_HXX
#   include "include/test.hxx"
#endif
#ifndef PAT_DEBUG_HXX 
#   include "include/pat_debug.hxx" 
#endif
#include "include/dpm_vector.hxx"

#include "include/ltx2_error.h"
#include "include/prog_info.hxx" 
#include "include/pmod_buff.hxx"
//#include "include/cal.h"
#include "include/cedsubs.h"
#include "include/max_line_size.h" 
#include "include/editor.h"
#include "include/edsubs.h"  
#include "include/string.hxx"
 
BOOL debug_pat_buff = NO;
BOOL debug_write_timing = NO;  

// 
// Global that describes the current pattern buffer -- used throughout the 
// compiler 
// 

PAT_BUFF *pat_buff;

/*-h-   CONSTRUCTOR PAT_BUFF::PAT_BUFF (mod_buff, pat_no) 
 * 
 *      PMOD_BUFF       *mod_buff       - module that contains this pattern 
 *      WORD            pat_no          - pattern number to use (-1 indicates that
 *                                        the constructor should allocate one 
 *                                        (the default))
 *
 *      Creates an empty pattern buffer, ready for statements to be added 
 *      Debugging is always turned on according to the debug_pat_buff global.
 */ 
 
CONSTRUCTOR PAT_BUFF::PAT_BUFF (PMOD_BUFF *mod_buff, COUNT pat_no)  
                                 : PAT_INFO (mod_buff, debug_pat_buff)
{ 
    PAT_STATE   pstate; 

    if (pat_no == -2)  // passed by special PMOD_BUFF constructor no. 3  
        {                    
        pat_num = -2;
        outer_scope = NULL;
        return;            
        }
 
    new_pat_state (pstate);

  //Initially a buffer is new because it hasn't been loaded in the TC
    flags = PB_NEW;

    cs = NULL; 
    debug = debug_pat_buff;
    ch_ripple = NO; 

  //create the statement used for the outer scope of the pattern 
    outer_scope = new PAT_STMT (NULL, NULL, new PAT_SCOPE (this));    

  //allocate a slot in the pattern table
    if (pat_no == -1)
        pat_num = prog_info->alloc_pat_num (this);
    else /* use specified number */
        pat_num = prog_info->alloc_pat_num (pat_no, this);
    pat_name = NULL;

  //initially there are no marks 
    for (INT i = 0; i < MAX_STMT_MARK; i++) 
        mark_arr[i].stmt = NULL;

    errorcount = 0;

    restore_pat_state (pstate);
}            

/*-h-   DESTRUCTOR PAT_BUFF::~PAT_BUFF() 
 * 
 *      Deletes a pattern buffer and all of its contents 
 */ 
 
DESTRUCTOR PAT_BUFF::~PAT_BUFF() 
{ 
    PAT_STMT    *s; 
    DECLP_LIST  list;
    INT         i;
    PAT_STATE   pstate;  

    if (pat_num == -2)
        return;
 
    new_pat_state (pstate);

  //delete each of the statements in the pattern 
    while (!slist.empty()) 
        { 
        s = slist.del_head(); 
        if (s->stype() == DP_EXPORT_STMT) 
            {
          //undeclare any labels exported by this statement 
            for (i = 0, s->decl_list (list); i < list.len(); i++) 
                {
                if (list[i]->undefine (s)) 
                    { 
                    list[i]->changed_decl(); 
                    list[i]->redefine ();
                    }
                }
            }
        delete (s); 
        } 
 
  //delete the statement used for the outer scope 
    delete (outer_scope);

  //ask the TC to unload the pattern if it is loaded
    if (inc_load.loaded())
        unload();

  //delete pattern from pattern table
    prog_info->dealloc_pat_num (pat_num); 

 
    restore_pat_state (pstate);

} 

/*-h-   TEXT *PAT_BUFF::next() 
 * 
 *      Moves the current statement to the next statement and returns its text. 
 *      Does nothing and returns NULL if already at end of buffer 
 */ 
 
TEXT *PAT_BUFF::next() 
{ 
    if (!cs) 
        return (NULL);

    if (cs->next()) 
        {
        cs = cs->next(); 
        return (cs->txt); 
        } 
    else 
        return (NULL); 
} 
 
/*-h-   TEXT *PAT_BUFF::prev() 
 * 
 *      Moves the current statement to the previous statement and returns its 
 *      text.  Does nothing and returns NULL if already at beginning of buffer 
 */ 
 
TEXT *PAT_BUFF::prev() 
{ 
    if (!cs) 
        return (NULL);

    if (cs->prev()) 
        { 
        cs = cs->prev(); 
        return (cs->txt); 
        } 
    else 
        return (NULL); 
} 
 
/*-h-   TEXT *PAT_BUFF::top() 
 * 
 *      move the current statement to the top of the buffer.  Returns the text 
 *      of that statement.  If the buffer is empty, returns NULL 
 */ 
 
TEXT *PAT_BUFF::top() 
{ 
    cs = slist.head(); 
    if (cs) 
        return (cs->txt); 
    else 
        return (NULL); 
} 
 
/*-h-   TEXT *PAT_BUFF::bottom() 
 * 
 *      Moves the current statement ot the bottom of the buffer.  Returns the 
 *      text of that statement.  If the buffer is empty, returns NULL 
 */ 
 
TEXT *PAT_BUFF::bottom() 
{ 
    cs = slist.tail(); 
    if (cs) 
        return (cs->txt); 
    else 
        return (NULL); 
}

/*-h-   STS &PAT_BUFF::add (stmt) 
 * 
 *      const TEXT        *stmt       - text of statement to add 
 * 
 *      add() adds the specified statement to the pattern following the current 
 *      statement.  The current statement becomes the new statement.
 *
 *      Leo changed return value from VOID to STS &.
 */ 
 
STS &PAT_BUFF::add (const TEXT *stmt) 
{
    PAT_STMT          *s; 
    static STS         sts;              /* we want to return this! */
    BOOL               cont_check = NO; 

    sts.clear();

// cont_check gets set to YES if the new statement is inserted before or after a
// continuation line, in which case continuation_check will need to be called
// later on. [Leo]
 
  //assume no ripple 
    ch_ripple = NO;

  //create the new statement
    s = new PAT_STMT (stmt);

  //determine the scope of the new statement
    s->scope = following_scope (cs); 

 
  //add the new statement into statement list
    if (cs) 
        { 
        slist.insert_after (cs, s);
        if (*stmt != '+' && 
            ((cs->txt[0] == '+') || ((s->nxt) && (s->next()->txt[0] == '+' ))))
            cont_check = YES;
        cs = cs->next(); 
        } 
    else /* empty buffer */ 
        { 
        slist.append (s); 
        cs = slist.head(); 
        } 
 
  //compile the new statement 
    if (debug) 
        {
        dbg_strm->printf ("PAT_BUFF::add() - parse %s\n", cs->txt); 
        dbg_strm->push_indent(); 
        }
    cs->compile (sts); 

  //change the scope of following statements (if necessary) 
    if (cs->scope_typ() != NO_SCOPE) 
        scope_check (cs);        

  //track any effects on incremental loading of adding this stmt 
    inc_load.add_stmt (cs);

  //if this is a continuation line, the statement that includes it is modified
    continuation_check(NO, NO); 

    // If the new stmt was added immediately following or preceding a continuation 
    //    line [cont_check] AND we are not reading in a po file 
    //    [prog_info->recompile()] recompile the previous line.
    if (cont_check && prog_info->recompile())
        continuation_check (YES, YES);

    if (debug) 
        { 
        dbg_strm->pop_indent(); 
        if (!sts.ok()) 
            dbg_strm->printf ("                  Error %s\n", sts.msg()); 
        }
    
    return sts;

} 

/*-h-   VOID PAT_BUFF::insert (stmt) 
 * 
 *      const TEXT        *stmt       - text of statement to add 
 * 
 *      inserts the specified statement to the pattern before the current 
 *      statement.  The current statement becomes the new statement.  
 */ 
 
VOID PAT_BUFF::insert (const TEXT *stmt) 
{ 
    PAT_STMT    *s; 
    STS         sts;
    BOOL        cont_check = NO; 

// cont_check gets set to YES if the new statement is inserted before or after a
// continuation line, in which case continuation_check will need to be called
// later on. [Leo]
 
  //assume no ripple 
    ch_ripple = NO;

  //create the new statement
    s = new PAT_STMT (stmt);

  //determine the scope of the new statement
    s->scope = following_scope (cs ? cs->prev() : (PAT_STMT *)NULL); 
 
  //add the new statement into statement list
    if (cs) 
        { 
        slist.insert_before (cs, s); 
        if (*stmt != '+' && 
            ((cs->txt[0] == '+') || ((s->prv) && (s->prev()->txt[0] == '+' ))))
            cont_check = YES;
        cs = cs->prev(); 
        } 
    else /* empty buffer */ 
        { 
        slist.append (s); 
        cs = slist.head(); 
        } 
 
  //compile the new statement 
    if (debug) 
        {
        dbg_strm->printf ("PAT_BUFF::insert() - parse %s\n", cs->txt);
        dbg_strm->push_indent(); 
        }
    cs->compile (sts);
               

  //change the scope of following statements (if necessary) 
    if (cs->scope_typ() != NO_SCOPE) 
        scope_check (cs);        
 
  //track any effects on incremental loading of inserting this stmt 
    inc_load.add_stmt (cs);

  //handle continuation lines
    continuation_check (NO, NO);

    // If the new stmt was added immediately following or preceding a continuation 
    //    line [cont_check], recompile the previous line.
    if (cont_check)
        continuation_check (YES, YES);

    if (debug) 
        { 
        dbg_strm->pop_indent();
        if (!sts.ok()) 
            dbg_strm->printf ("                     Error %s\n", sts.msg());
        } 

} 
 
/*-h-   VOID PAT_BUFF::del() 
 * 
 *      deletes the current line from the buffer.  the current line becomes 
 *      the next line in the buffer (unless deleting last line in buffer in 
 *      which case it becomes the previous line) 
 * 
 *      The order of operations here is important.  The statement must be 
 *      uncompiled before it is removed from the buffer.  This is because  
 *      certain statements unuse() functions expect to find them in the buffer.
 */ 
 
VOID PAT_BUFF::del() 
{ 
    PAT_STMT        *ns; 
    PAT_STMT        *scope;
    PAT_SCOPE_TYP   scope_typ;
    BOOL            continue_stmt;
    BOOL            prev_stmt = NO;
 
  //assume no ripple 
    ch_ripple = NO;

    if (debug) 
        dbg_strm->printf ("Delete '%s'\n", cs ? cs->txt : "EMPTY BUFFER");

    if (!cs) 
        return;

    if (debug) 
        dbg_strm->push_indent();

  //track any effects on incremental loading of deleting this stmt 
    inc_load.del_stmt (cs);

  //remove any incremental linkages associated with the statement
    scope_typ = cs->scope_typ();
    cs->uncompile(); 
 
  //determine the new current statement 
    ns = cs->next(); 
    if (!ns) 
        {
        prev_stmt = YES;
        ns = cs->prev(); 
        }

  //remove the current statement from the buffer
    slist.del (cs); 
 
  //remove the current statement from the mark array 
    for (INT i = 0; i < MAX_STMT_MARK; i++) 
        if (mark_arr[i].stmt == cs) 
            mark_arr[i].stmt = NULL;

  //if the statement was involved in scoping, update the scope 

    if ((scope_typ != NO_SCOPE) && ns)
        { 
        scope = following_scope (ns->prev()); 
        if (ns->scope != scope) 
            ns->change_scope (scope);
        scope_check (ns); 
        }
    
    if (debug) 
        dbg_strm->pop_indent();

    continue_stmt = (cs->txt[0] == '+');
    delete (cs); 
    cs = ns; 

  //handle continuation lines IFF there are any other lines [cs will be 0 if no 
  //                            next or prev line]
    if (cs)
        continuation_check (continue_stmt, !prev_stmt);
}

/*-h-   VOID PAT_BUFF::modify (TEXT *stmt) 
 * 
 *      TEXT        *stmt       - new text for current statement 
 * 
 *      modify() changes the text of the current statement to stmt 
 */ 
 
VOID PAT_BUFF::modify (TEXT *stmt) 
{ 
    PAT_SCOPE_TYP   prev_scope;
    PAT_STYPE       prev_stype;
    STS             sts;
    VOID            *use_info;
    PAT_DATA        *pdata;
    BOOL            continuation_stmt;

  //assume no ripple 
    ch_ripple = NO;

    if (debug) 
        { 
        dbg_strm->printf ("Modifying stmt '%s' to '%s'\n", cs->txt, stmt); 
        dbg_strm->push_indent(); 
        }

  //remember the scope and statement type of the current statement 
    prev_scope = cs->scope_typ();
    prev_stype = cs->stype();                                      

  //remember whether or not this line was a continuation stmt
    continuation_stmt = (cs->txt[0] == '+');

  //change to the new text 
    heap().free (cs->txt, sts);
    cs->txt = (TEXT *) heap().malloc (strlen (stmt) + 1); 
    strcpy (cs->txt, stmt); 

    // Check the new text to see if it compiles to the same statement as the 
    // old text (ie, just some spaces or comments were added).  If true we 
    // don't need to do anything more with this change.  If not we go ahead 
    // and insert the new statement. 
    // 
    // We only do this if both the new and old statements don't have a parse 
    // error.  This is because we don't keep track of which parse error is 
    // on the line (we would need to insure that they were the same).  Also, 
    // there isn't much overhead from changing an erroneous statement anyway 
    // (because it seldom has side effects). 
    // 
    // We determine if the new statement is the same by parsing the new 
    // statement and comparing their PAT_DATA structures.  The == operator 
    // for PAT_DATA is implemented for each PAT_DATA type for which  
    // check_eq_mod() returns TRUE.  If the PAT_DATAs are the same, there is 
    // no need to actually modify the statement which saves a lot of time 
    // when the statement has a lot of side effects (like pattern headers and 
    // format statements 
    // 
    // Currently this is a little innefficient because it will do the parse 
    // twice on statements that don't match.  This could be eliminated by 
    // passing the pdata and use_info to compile.
    // 

  //if the statement does not have a parse error and implements the == operator
    if (!cs->parse_err() && cs->check_eq_mod()) 
        { 
      //parse with the new text
        pdata = cs->parse (use_info, sts); 
 
      //if the parse is ok and the data matches -- we're all done
        if (sts.ok() && (*cs->pdata == *pdata))
            { 
            if (debug) 
                {
                dbg_strm->pop_indent(); 
                dbg_strm->printf ("pdata match!, no modification necessary"); 
                } 
            delete (pdata);
            return;
            }
        delete (pdata);
        }
                
  //uncompile the current statement 
    cs->uncompile(); 
 
  //current flag values are meaningless
    cs->flags = 0; 
 
  //compile as the new statement 
    sts.clear();
    cs->compile (sts); 
 
  //handle any scoping changes
    if ((prev_scope != NO_SCOPE) || (cs->scope_typ() != NO_SCOPE))
        scope_check (cs);        
 
  //Note effects of this change for incremental loading 
    inc_load.mod_stmt (prev_stype, cs);

  //handle continuation lines
    if (continuation_stmt && (cs->txt[0] != '+'))
        continuation_check (YES, YES);
    else
        continuation_check (NO, NO);

    if (debug) 
        {
        dbg_strm->pop_indent(); 
        if (!sts.ok())         
            dbg_strm->printf ("Modify ERROR: %s\n", sts.msg()); 
        }
 
} 

/*-h-   VOID PAT_BUFF::continuation_check (BOOL force, BOOL goto_prev)
 *
 *      BOOL        force       - forces the current line to appear to be a
 *                                continuation statment.  Use from del() if the
 *                                deleted stmt was a continuation
 *      BOOL        goto_prev   - backup to the previous statement before performing
 *                                the check.  This is done from del() and modify() when
 *                                the current statement is one past the one of interest
 *
 *      Checks the current line of the buffer to see if it is a continuation line.  If
 *      it is, calls modifiy on the first line of the statement.  Modify will handle any
 *      changes to the statement caused by the change to the continuation line
 */

VOID PAT_BUFF::continuation_check (BOOL force, BOOL goto_prev)
{
    PAT_STMT    *s = cs;
    TEXT        buff[MAX_LINE_SIZE];
    BOOL        error;

  //if this is not a continuation line, there's nothing to do
    if (!force && (cs->txt[0] != '+'))
        {
      //if the next line is a continuation, set ripple so it gets updated
        if (at_bottom())
            return;
        next();
        if (cs->txt[0] == '+')
            ch_ripple = YES;
        cs = s;
        return;
        }

  //if asked, backup one stmt
    if (goto_prev)
        prev();

  //find the first line of this statement
    while (cs->txt[0] == '+')
        {
      //if the first line is a continuation, there's nothing to compile
        if (at_top())
            {
            cs = s;
            return;
            }
        prev();
        }

  //remember whether or not this line is in error
    error = cs->error();

  //modify the line
    strcpy (buff, cs->txt);
    modify (buff);

  //if the error state of this line changed, set ripple
    if (error != cs->error())
        ch_ripple = YES;

  //reset the current line 
    cs = s;
}

/*-h-   TEXT *PAT_BUFF::err_msg (INT &pos, INT &cur_line)
 *
 *      INT         &pos        - character position of error (returned)
 *      INT         &cur_line   - relative line number of the error (returned)
 *                                (eg, if the error in the statement occurred
 *                                on the previous line, returns -1)
 *
 *      Returns the error message (if any) associated with the current
 *      statement.  Returns NULL if the statement is ok
 */

TEXT *PAT_BUFF::err_msg (INT &pos, INT &cur_line)
{
    PAT_STMT    *s = cs;
    TEXT        *msg;
    INT         line_offset = 0; 
    PAT_STMT    *save = pc_curs;

    if (!cs)
        {
        pos = 0;
        cur_line = 0;
        return (NULL);
        }

  //find the first line of this statement
    while (cs->txt[0] == '+')
        {
      //if the first line is a continuation, thats an error
        if (at_top())
            {
            cs = s;
            pos = 0;
            cur_line = -line_offset;
            return (const_cast<char *> ("First line can't be continuation"));
            }
        prev();
        line_offset++;
        }

  //get the error message for this statement 
    pc_curs = cs;
    msg = cs->err_msg (pos);
    pc_curs = save;
    cs = s;
    cur_line = (pos >> 10) - line_offset;
    pos &= 0x3FF;
    return (msg);
}


/*-h-   BOOL PAT_BUFF::cur_err ()
 *
 *      Returns YES if the current statement is in error, NO otherwise
 */

BOOL PAT_BUFF::cur_err ()
{
    return stmt_err(cs);
}  


/*-h-   BOOL PAT_BUFF::stmt_err (PAT_STMT *s)
 *
 *      PAT_STMT  *s   - statement to check
 *      Returns YES if s is in error, NO otherwise.
 */

BOOL PAT_BUFF::stmt_err (PAT_STMT *s)
{
    if (!s)
        return NO;

    // Find the first line of this statement
    while (s->txt[0] == '+')
        {
        if (s == slist.head())  // At first stmt?  Error if it's a continuation.
            return YES;
        s = s->prev();
        }

    return (s->parse_err() || s->use_err());
}  


/*-h-   VOID PAT_BUFF::scope_check (s) 
 * 
 *      PAT_STMT        *s      - statement to start checking at
 * 
 *      checks the current scoping starting at s.  Recompiles any statements 
 *      that require it.
 */ 
 
VOID PAT_BUFF::scope_check (PAT_STMT *s)
{ 
    PAT_STMT    *scope; 
    BOOL        scope_error = NO;
    PAT_STMT    *cur_ps;  
                      
 
    if (!s) 
        return; 

  //assume that this change will affect others 
    ch_ripple = YES;

    scope = s->scope; 
 
    while (s) 
        { 
      //if the scope has changed, recompile

        // if the statement, prior to recompiling had a parse error,
        // do not return below even if it is now in the correct scope,
        // is closed, and its scope opening statement is closed.  Otherwise,
        // statements after it which were previously in error because of
        // illegal scope will not be recompiled.  This is important only if
        // the statement closes a scope.   For this class of statement, the
        // only possible parse error is a scope error.

        scope_error = s->parse_err() && s->scope_typ() == END_SCOPE;

        if (scope != s->scope) 
            s->change_scope (scope); 

        switch (s->scope_typ())
            { 
            case BEGIN_SCOPE: 
                if (s->flags & SCOPE_CLOSED) 
                    s = s->end_scope()->next(); 
                else /* not currently closed */ 
                    {
                    scope = s; 
                    s = s->next();
                    } 
                break; 
 
            case END_SCOPE: 
                {
              /*look for a matching begin statement*/
                for (cur_ps = scope; cur_ps; cur_ps = cur_ps->scope) 
                    if (s->begin_stype() == cur_ps->stype())
                        break; 

              /*if found matching begin stmt*/
                if (cur_ps) 
                    { 
  
                 /*if this statement already matched, no more checking is necessary*/
                    if (cur_ps->closed() && s->closed() && (cur_ps->end_scope() == s) && !scope_error)
                        return; 
                    else 
                        {
                        cur_ps->flags |= SCOPE_CLOSED; 
                        s->flags |= SCOPE_CLOSED; 
                        cur_ps->set_end_scope (s); 
                        scope = cur_ps->scope; 
                        s = s->next();
                        }
                    } 
                else /* no matching begin stmt */ 
                    s = s->next(); 
                break; 
                } 
            case NO_SCOPE: 
                s = s->next(); 
                break; 
 
            default: 
                crash (STS_ERROR, "Unknown scope type %d in PAT_STMT::scope_check()",  
                        s->scope_typ()); 
                break; 
            } 
        } 
 
}

/*-h-   PAT_STMT *PAT_BUFF::following_scope (s) 
 * 
 *      PAT_STMT        *s      - a pattern statement that is correctly scoped 
 *                                in the buffer 
 * 
 *      returns the scope for a statement that immediately follows s in the 
 *      buffer.  If s is NULL, it assummes that statement is being inserted 
 *      at the beginning of the buffer 
 */ 
 
PAT_STMT *PAT_BUFF::following_scope (PAT_STMT *s) 
{ 
  //statement of top of buffer in scoped in the buffer's scope
    if (!s) 
        return (outer_scope); 
 
    return (s->following_scope()); 
} 
 
/*-h-   VOID PAT_BUFF::dump_listing (strm) 
 * 
 *      STRM        &strm       - strm to print to 
 * 
 *      dump_listing dumps out a listing of the buffer.  Errors messages are 
 *      included in the listing 
 */ 
 
VOID PAT_BUFF::dump_listing (STRM &strm) 
{ 
    PAT_STMT    *s; 
    PSYM_LIST   syms_used; 
    VOID        *use_info; 
    STS         sts;
    PAT_STATE   pstate; 
 
    new_pat_state (pstate);
 
    for (s = slist.iterate(); s; s = slist.next()) 
        { 
        strm.printf ("%s\n", s->txt); 
        if (s->flags & PARSE_ERR) 
            { 
            s->parse (use_info, sts);
            if (sts.ok())  
                strm.printf ("Internal Error: stmt parse error, but parse ok\n");
            else 
                strm.printf ("ERROR: %s\n", sts.msg()); 
            sts.clear(); 
            } 
        else if (s->flags & USE_ERR) 
            strm.printf ("Use Error\n");
        } 
 
    restore_pat_state (pstate);
 
} 
 
/*-h-   VOID PAT_BUFF::resize_vect_use_set (increase) 
 * 
 *      INT     increase        - number of bytes by which to increase the size 
 *                                of the use set 
 * 
 *      resize_vect_use_set finds every vector in the pattern buffer and  
 *      increases the size of its use set by increase bytes.  The size of the 
 *      use set as stored in use_set.byte_size() should already have  
 *      been set to the new size 
 */ 
 
VOID PAT_BUFF::resize_vect_use_set (INT increase) 
{ 
    PAT_STMT    *s; 
    S_HEAP      *new_cpm_heap = new S_HEAP; 
    S_HEAP      *new_dpm_heap = new S_HEAP; 
    INT         old_cpm_size, old_dpm_size; 
    INT         new_cpm_size, new_dpm_size; 
    INT         cpm_dsize, dpm_dsize;
 
  //remember the current cpm and dpm sizes and setup the new one 
    old_cpm_size = cpm_data_size(); 
    old_dpm_size = dpm_data_size();
    grow_use_set (increase);
    new_cpm_size = cpm_data_size(); 
    new_dpm_size = dpm_data_size();
    cpm_dsize = new_cpm_size - (cpm_use_size() / sizeof (WORD));
    dpm_dsize = new_dpm_size - (dpm_use_size() / sizeof (WORD)); 
 
    if (debug) 
        {
        dbg_strm->printf ("Increasing size of cpm vector from %d words to %d (dsize = %d)\n",  
                           old_cpm_size, new_cpm_size, cpm_dsize);
        dbg_strm->printf ("Increasing size of dpm vector from %d words to %d (dsize = %d)\n",  
                           old_dpm_size, new_dpm_size, dpm_dsize);
        } 

    for (s = slist.iterate(); s; s = slist.next()) 
        { 
        if (s->stype() == CPM_VECTOR_STMT) 
            ((CPM_VECTOR *) (s->pdata))->resize_use (cpm_dsize, i_cpm_vd_heap, old_cpm_size, 
                                  new_cpm_heap, new_cpm_size); 
        else if (s->stype() == DPM_VECTOR_STMT) 
            {
            ((DPM_VECTOR *) (s->pdata))->resize_use (dpm_dsize, i_dpm_vd_heap, old_dpm_size, 
                                  new_dpm_heap, new_dpm_size); 
            } 
        }
 
  //reset the varying data heaps
    new_vd_heaps (new_cpm_heap, new_dpm_heap);    
 
} 
 
/*-h-   LCOUNT PAT_BUFF::calc_stmt_num (stmt) 
 * 
 *      PAT_STMT        *stmt       - statement whose number is desired 
 * 
 *      calculates the statement number of the specified statement.  Simply 
 *      starts at the beginning of the buffer and counts statements until  
 *      it finds this one 
 */ 
 
LCOUNT PAT_BUFF::calc_stmt_num (PAT_STMT *stmt) 
{ 
    PAT_STMT    *s; 
    LCOUNT      i;
 
    for (i = 1, s = slist.head(); s != stmt; s = s->next()) 
        i++; 
 
    return (i); 
} 
 
/*-h-   VOID PAT_BUFF::dump_stmts (strm) 
 * 
 *      STRM        *strm       - stream to dump to 
 * 
 *      dumps out all the available information about each statement to the 
 *      specified strm 
 */ 
 
VOID PAT_BUFF::dump_stmts (STRM &strm) 
{ 
    PAT_STATE   pat_state;

    new_pat_state (pat_state); 

    for (PAT_STMT *s = slist.iterate(); s; s = slist.next()) 
        {
        strm.printf ("\n");
        s->dump (strm);    
        }
 
    restore_pat_state (pat_state);
}

/*-h-   VOID PAT_BUFF::new_pat_state (pstate) 
 * 
 *      PAT_STATE       &pstate     - place to save current pattern state 
 * 
 *      new_pat_state sets the current PAT_BUFF to be the global pattern 
 *      state.  These globals are used throughout the compiler to find  
 *      pattern global information 
 */ 
 
VOID PAT_BUFF::new_pat_state (PAT_STATE &pstate) 
{ 
    pstate.pc_info = pc_info; 
    pstate.pat_buff = pat_buff; 
 
    pc_info = this; 
    pat_buff = this; 
 
} 
 
/*-h-   VOID PAT_BUFF::restore_pat_state (pstate) 
 * 
 *      PAT_STATE       &pstate         - pattenr state to restore 
 * 
 *      restores the globals pc_info and pat_buff to those specified in 
 *      state.  Reverses the effect of new_pat_state() 
 */ 
 
VOID PAT_BUFF::restore_pat_state (PAT_STATE &pstate) 
{ 
    pc_info = pstate.pc_info; 
    pat_buff = pstate.pat_buff; 
}

/*-h-   VOID PAT_BUFF::dump_scope (strm) 
 * 
 *      STRM        &strm       - stream to write to 
 * 
 *      dump_scope() dumps all scoping information about each line in the 
 *      buffer to the specified file 
 */ 
 
VOID PAT_BUFF::dump_scope (STRM &strm) 
{ 
    INT         indent = 0; 
    INT         stmt_num = 1;
    TEXT        *sp;
    PAT_STMT    *s;
    PAT_STATE   pat_state;

    new_pat_state (pat_state); 

    for (s = slist.iterate(); s; s = slist.next()) 
        { 
        strm.printf ("%4d: ", stmt_num); 

      //calculate the new indentation (if any) and indent the statement
        if ((s->scope_typ() == END_SCOPE) && s->closed()) 
            indent--; 
        strm.printf ("%s", tab_text (indent));
        if (s->scope_typ() == BEGIN_SCOPE) 
            indent++;

        strm.printf ("%-14s", pat_scope_typ_txt (s->scope_typ()));
         
        strm.printf ("%s", (s->flags & PARSE_ERR) ? "P" : " ");
        strm.printf ("%s", (s->flags & USE_ERR) ? "U" : " ");
        strm.printf ("%s", s->closed() ? "C-" : "  ");
 
        if ((s->scope_typ() == BEGIN_SCOPE) && s->closed()) 
            strm.printf ("%-4d", calc_stmt_num (s->end_scope())); 
        else if ((s->scope_typ() == END_SCOPE) && s->closed()) 
            strm.printf ("%-4d", calc_stmt_num (s->scope)); 
        else 
            strm.printf ("    "); 
 
        for (sp = s->txt; *sp == ' '; sp++) 
            ;
        strm.printf ("  %s\n", sp);

        stmt_num++; 
        }         

    restore_pat_state (pat_state);
} 
 
/*-h-   const char *pat_scope_typ_txt (PAT_SCOPE_TYP scope) 
 * 
 *      PAT_SCOPE_TYP       scope       - scope type  
 * 
 *      returns a textual description of the specified scope type 
 */ 
 
const char *pat_scope_typ_txt (PAT_SCOPE_TYP scope) 
{ 
    switch (scope) 
        { 
        case BEGIN_SCOPE:   return ("BEGIN_SCOPE"); 
        case END_SCOPE:     return ("END_SCOPE"); 
        case NO_SCOPE:      return ("NO_SCOPE"); 
        default:            return ("Unknown Scope");
        } 
 
} 
 
/*-h-   VOID PAT_BUFF::header_change() 
 * 
 *      Recompiles all of the statements that depend on the pattern header. 
 *      This is all of the vectors (both cpm and dpm). 
 */ 
 
VOID PAT_BUFF::header_change() 
{ 
    PAT_STMT    *s; 
 
    set_ripple();

    for (s = slist.top(); s; s = s->next()) 
        { 
        if (s->is_vector()) 
            s->recompile(); 
        } 
 
} 
 
/*-h-   VOID recompile_bit (INT bit) 
 * 
 *      INT         bit         - bit that identifies the declaration that has 
 *                                changed in the vectors use set 
 * 
 *      recompile_bit recompiles all of the vectors that use the declaration 
 *      identified by bit 
 */ 
 
VOID PAT_BUFF::recompile_bit (INT bit) 
{ 
    PAT_STMT    *s; 
    WORD        *set_arr;
    INT         set_len;
 
    for (s = slist.top(); s; s = s->next()) 
        { 
        if (s->is_vector()) 
            { 
            if ((set_arr = s->pdata->use_set (set_len))) 
                { 
                KSET tmp_use_set (set_arr, set_len); 
                if (tmp_use_set.test_bit (bit)) 
                    s->recompile(); 
                } 
            } 
        } 
 
}                

/*-h-   VOID PAT_BUFF::recompile_set (KSET &set) 
 * 
 *      KSET        &set        - set that identifies the vectors that should 
 *                                be recompiled.  If the set has any common 
 *                                elements with the use set of a vector, the 
 *                                vector is recompiled 
 * 
 *      recompile_set recompiles all of the vectors that use the declarations 
 *      specified by set 
 */ 
 
VOID PAT_BUFF::recompile_set (KSET &set) 
{ 
    PAT_STMT    *s; 
    WORD        *set_arr;
    INT         set_len;
 
    for (s = slist.top(); s; s = s->next()) 
        { 
        if (s->is_vector()) 
            { 
            if ((set_arr = s->pdata->use_set (set_len))) 
                { 
                KSET tmp_use_set (set_arr, set_len); 
                if (tmp_use_set.test_set (set)) 
                    s->recompile(); 
                } 
            } 
        } 
 
}                


/*-h-   VOID PAT_BUFF::cross_check (verbose) 
 * 
 *      BOOL        verbose         - if YES print interesting messages about 
 *                                    what we're doing
 * 
 *      cross_check checks all of the incremental linkages in the pattern 
 *      buffer for consistency.  It calls error() if it finds any mistakes 
 * 
 *      The cross checks are: 
 * 
 *          Each statement that references a decl is referenced by the decl 
 *          Each decl that references a stmt is referenced by the stmt 
 *          parse error flag will result in parse error 
 *          use error flag will result in use error (must be checked last) 
 */ 
 
VOID PAT_BUFF::cross_check (BOOL verbose)
{ 
    PAT_STMT    *s;
    DECLP_LIST  list;
    DECL        *decl;
    INT         i;
    WORD        *set_arr; 
    INT         set_len;
    VOID        *use_info; 
    STS         sts;
    PAT_STATE   pat_state;

    new_pat_state (pat_state); 

  //check each declaration 
    for (decl = sym_table.iterate(); decl; decl = sym_table.next()) 
        { 
        if (verbose) 
            printf ("Cross-Checking symbol %s\n", decl->name());
        decl->cross_check(); 
        }
    for (BYTE ch = 0; ch < 128; ch++) 
        if (fmt_table[ch]) 
            { 
            if (verbose) 
                printf ("Cross-Checking format %c\n", ch);
            fmt_table[ch]->cross_check(); 
            }
    for (INT pin = 0; pin < PIN_TABLE_SIZE; pin++) 
        if (pin_table[pin]) 
            { 
            if (verbose) 
                printf ("Cross-checking pin %d\n", pin);
            pin_table[pin]->cross_check(); 
            }
  //jhp - check dsp table 
    
  //check each statement in the buffer
    for (s = slist.iterate(); s; s = slist.next())
        { 
        for (i = 0, s->use_list (list); i < list.len(); i++) 
            { 
            if (list[i]->use_list.find_elem (s) == -1) 
                error ("statement '%s'\n    uses list->decl '%s'\n%s\n",  
                       s->txt, decl->name(), "    but decl does not reference stmt\n");
            }
        if ((set_arr = s->pdata->use_set (set_len))) 
            { 
            KSET tmp_use_set (set_arr, set_len);
            for (INT index = 0; (index = tmp_use_set.next_one(index)); ) 
                { 
                decl = find_bit_decl (index); 
                if (!decl) 
                    error ("Statement '%s'\n    bit %d does not refer to decl\n", 
                            s->txt, index); 
                if (decl->use_bit != index) 
                    error ("Statement '%s'\n    bit %d refers to decl %s with bit %d\n",  
                            s->txt, index, decl->name(), decl->use_bit); 
                } 
            }
        for (i = 0, s->decl_list (list); i < list.len(); i++) 
            { 
            decl = list[i]; 
            if (!decl->active (s) && (decl->declared.find_elem(s) == -1))
                error ("statement '%s'\n    makes list->decl '%s'\n%s\n",  
                       s->txt, decl->name(), "    but decl does not reference stmt\n");
            }
 
      //check PARSE_ERR and USE_ERR flags
        sts.clear();
        s->parse (use_info, sts);
        if (s->flags & PARSE_ERR) 
            {
            if (sts.ok()) 
                error ("statement '%s' has PARSE_ERR set, but no parse error\n", 
                        s->txt); 
            } 
        else 
            {
            if (!sts.ok()) 
                error ("statement '%s' does not have PARSE_ERR set\n    %s %s\n", 
                        s->txt, "but parse error = ", sts.msg()); 
            } 
#ifdef USE_CHECK 
 
  // this check can't be done because use_err_msg() cannot be called unless 
  // the use_err flag is on 

        if (sts.ok()) 
            { 
            STS use_sts;
            s->use_err_msg (use_sts);
            if (s->flags & USE_ERR)  
                {
                if (use_sts.ok()) 
                    error ("statement '%s' has USE_ERR set, but no use error\n", 
                            s->txt); 
                } 
            else 
                {
                if (!use_sts.ok()) 
                    error ("statement '%s' does not have USE_ERR set\n   %s %s\n",
                           s->txt, "but use error = ", use_sts.msg()); 
                }
            }
#endif

        }

    restore_pat_state (pat_state);
}         
 
/*-h-   VOID PAT_BUFF::update_bit_decls() 
 * 
 *      Examines each vector in the buffer and checks each declaration that 
 *      is used by the vector.  If the declaration now uses the use set (bit) 
 *      method to track users, but is currently stored in a list in this vector, 
 *      it is deleted from the list and added to the set.   
 * 
 *      This is generally not necessary to do.  it is done to facilitate 
 *      comparing two buffers in the test program 
 */ 
 
VOID PAT_BUFF::update_bit_decls() 
{ 
    DECLP_LIST  list;
    DECLP_LIST  new_list;
    WORD        *set_arr; 
    INT         set_len;
    INT         bit;
    PAT_STATE   pstate;

    new_pat_state (pstate);

    for (PAT_STMT *s = slist.iterate(); s; s = slist.next()) 
        { 
        if (s->is_vector()) 
            {
            new_list.clear();
            s->use_list (list); 
            set_arr = s->pdata->use_set (set_len); 
            KSET tmp_use_set (set_arr, set_len);
            for (INT i = 0; i < list.len(); i++) 
                { 
                if (list[i]->use_bit) 
                    { 
                    list[i]->unuse (s); 
                    bit = list[i]->use (s);
                    if (!bit) 
                        crash (STS_ERROR, "no bit when updating bit decl for stmt %s\n", 
                               s->txt); 
                    tmp_use_set.set_bit (bit); 
                    }                     
                else 
                    new_list.append (list[i]); 
                } 
            s->decl_list (list);
            s->set_use_decl_list (list, new_list); 
            } 
        } 
 
    restore_pat_state (pstate);

} 
 
// class used to store the list of deleted labels and their insertion point 
 
class LAB_DEL : public LL_ENTRY { 
public: 
    TEXT    *line; 
    LCOUNT  lnum; 
 
    CONSTRUCTOR LAB_DEL (TEXT *stmt, LCOUNT line_num) 
                    { 
                    line = alloc_str (stmt); 
                    lnum = line_num; 
                    }
    // gnu wants virtual 
    virtual DESTRUCTOR  ~LAB_DEL() 
                    { delete (line); } 
    LAB_DEL     *next() 
                    { return ((LAB_DEL *)nxt); }

};

DEFINE_LL (LAB_DEL);

/*-h-   VOID PAT_BUFF::update_label_nums() 
 * 
 *      Examines each vector in the buffer looking for vectors that declare 
 *      labels.  If the vector declares a label, it is deleted.  After all of 
 *      the labels have been deleted from the pattern, each is inserted again. 
 *      This guarantees that the label indices are allocated from top to bottom. 
 * 
 *      This is generally not necessary to do.  It is done to facilitate  
 *      comparing two buffers in the test program 
 */ 
 
VOID PAT_BUFF::update_label_nums() 
{ 
    PAT_STATE   pstate; 
    LCOUNT      lnum;
    DECLP_LIST  list;
    TEXT        *line;
    LAB_DEL_LL  del_ll;
    LAB_DEL     *vect;
 
    new_pat_state (pstate); 
 
  //remove all vectors with labels
    for (lnum = 0, line = top(); line; lnum++)
        { 
        if (((cs->stype() == CPM_VECTOR_STMT) && ((CPM_VECTOR *)(cs->pdata))->label_idx()) 
            || ((cs->stype() == DPM_VECTOR_STMT) && ((DPM_VECTOR *)(cs->pdata))->label_idx()))
            {
            del_ll.append (new LAB_DEL (line, lnum)); 
            del();  
            line = cs->txt;
            continue;
            }
        line = next();
        }            
                        
  //order the free labels so that they are allocated starting at 1 
    lbl_table.order_free_list();

  //add all of the vectors with labels back in 
    vect = del_ll.del_head();
    for (lnum = 0, line = top(); line && vect; line = next(), lnum++) 
        { 
        if (lnum == vect->lnum) 
            {
            insert (vect->line);
            delete (vect);
            vect = del_ll.del_head(); 
            } 
        }  
 
    restore_pat_state (pstate);
 
} 

/*-h-   VOID PAT_BUFF::mark (INT id, INT pos) 
 * 
 *      INT         id          - id to mark this stmt with 
 *      INT         pos         - current position in this statement
 * 
 *      Marks the current stmt as 'id' so that it can be found later.  Remembers 
 *      the current position (pos).
 */ 
 
VOID PAT_BUFF::mark (INT id, INT pos) 
{ 
    if (id >= MAX_STMT_MARK) 
        crash (STS_ERROR, "mark id %d too high\n", id); 
 
    mark_arr[id].stmt = cs; 
    mark_arr[id].pos = pos;
} 
 
/*-h-   TEXT *PAT_BUFF::find (INT id) 
 * 
 *      INT             id          - id to find 
 * 
 *      finds the statement previously marked with id and makes it the current 
 *      statement.  Returns the text of that statement 
 */ 
 
TEXT *PAT_BUFF::find (INT id) 
{ 
    if (id >= MAX_STMT_MARK)
        crash (STS_ERROR, "Invalid mark id: %d\n", id); 
 
    if (mark_arr[id].stmt == NULL)
        return NULL;

    cs = mark_arr[id].stmt; 
    return (cs->txt);
}

/*-h-   LCOUNT PAT_BUFF::line_no (INT id) 
 * 
 *      INT         id          - statement whose line number is desired 
 * 
 *      returns the line number of the statement identified by 'id'.  If no 
 *      such statement exists, returns 0 
 */ 
 
LCOUNT PAT_BUFF::line_no (INT id) 
{ 
    if ((id >= MAX_STMT_MARK) || (mark_arr[id].stmt == NULL)) 
        return (0); 
 
    return (slist.index (mark_arr [id].stmt)); 
} 
 
/*-h-   INT PAT_BUFF::line_pos (INT id) 
 * 
 *      INT         id          - statement whose position is desired 
 * 
 *      Return the position in the statement at the time of the mark 
 */ 
 
LCOUNT PAT_BUFF::line_pos (INT id) 
{ 
    if ((id >= MAX_STMT_MARK) || (mark_arr[id].stmt == NULL)) 
        crash (STS_ERROR, "Bad id in PAT_BUFF::line_pos: %d\n", id); 
 
    return (mark_arr[id].pos); 
} 
  
/*-h-   BOOL PAT_BUFF::find_error (BOOL buff_top) 
 * 
 *      BOOL            buff_top            - YES if should start at top of 
 *                                            buffer, NO if should start at 
 *                                            current line 
 * 
 *      Looks for an error in the buffer.  If found returns YES and moves the 
 *      current line to the error.  If not found returns NO and leaves the 
 *      current line unchanged 
 */ 
 
BOOL PAT_BUFF::find_error (BOOL buff_top) 
{ 
    PAT_STMT    *s;

    if (buff_top) 
        s = slist.head(); 
    else 
        s = cs->next(); // start search with next line in case current line
                        // has an error
    while (s) 
        { 
        if (s->error()) 
            { 
            cs = s;
            mark (NEW_DISP_LINE, 1); 
            return (YES); 
            } 
        s = s->next(); 
        } 
 
    return (NO); 
} 

/*-h-   BOOL PAT_BUFF::find_string (string, ignore_case, buff_top, fstop)
 *      TEXT *string   -- search string
 *      BOOL ignore_case -- case insensitive if YES
 *      BOOL buff_top -- start at top if YES, at next line if NO  
 *      StopFunc fstop -- a BOOL (*)() function returning YES if
 *                        some stop criterion is met (default NULL)
 *
 *  Searches buffer for a string marking its position if found.
 */   

BOOL PAT_BUFF::find_string (TEXT *string, BOOL , BOOL buff_top,
                            StopFunct fstop)
    {
    PAT_STMT *s; 
    TEXT *b, *p;
    INT line_len;  
    INT len = strlen (string);

    if (buff_top)
        s = slist.head();
    else 
        s = cs->next(); 
     

    while (s)
        { 
        if (fstop && fstop())
            return NO;  

        p = s->text(); 
        line_len = strlen (p) - len;
        
        for (b = p; line_len > 0; b++, line_len--)
            {
            if (strncmp (b, string, len) == 0)
                {
                cs = s;
                mark (NEW_DISP_LINE, (INT)(b - p));
                return YES;
                }
            } 
        s = s->next();
        }
    return NO;
    }
 
/*-h-   BOOL PAT_BUFF::find_cpm_vect (LCOUNT vect, BOOL reset_cs = YES) 
 * 
 *      LCOUNT      vect        - vector number to find 
 *      BOOL        reset_cs    - reset current statement
 * 
 *      find_cpm_vect searches for vector number 'vect' in the cpm part of 
 *      this pattern.  Returns YES and moves the current line to it if if it  
 *      finds the vector, otherwise returns NO and leaves the current line 
 *      unchanged 
 */ 
 
BOOL PAT_BUFF::find_cpm_vect (LCOUNT vect, BOOL reset_cs) 
{ 
  //find the beginning of the cpm pattern 
    PAT_STMT *s;
    for (s = slist.head() ; s; s = s->next()) 
        if (s->stype() == CPM_START_STMT) 
            break; 
    if (!s) 
        return (NO); 
 
  //find the specified vector 
    while (s && (s->stype() != PAT_END_STMT))  
        { 
        if (s->stype() == CPM_VECTOR_STMT) 
            if (--vect == 0) 
                { 
                if (reset_cs)
                    cs = s; 
                return (YES); 
                } 
        s = s->next(); 
        } 
 
    return (NO); 
}

/*-h-   BOOL PAT_BUFF::find_dpm_vect (LCOUNT vect, BOOL reset_cs = YES) 
 * 
 *      LCOUNT      vect        - vector number to find 
 *      BOOL        reset_cs    - reset current statement
 * 
 *      find_dpm_vect searches for vector number 'vect' in the dpm part of 
 *      this pattern.  Returns YES and moves the current line to it if if it  
 *      finds the vector, otherwise returns NO and leaves the current line 
 *      unchanged 
 */ 
 
BOOL PAT_BUFF::find_dpm_vect (LCOUNT vect, BOOL reset_cs) 
{ 
  //find the beginning of the dpm pattern 
    PAT_STMT *s;
    for (s = slist.head(); s; s = s->next()) 
        if (s->stype() == DPM_START_STMT) 
            break; 
    if (!s) 
        return (NO); 
 
  //find the specified vector 
    while (s && (s->stype() != PAT_END_STMT))  
        { 
        if (s->stype() == DPM_VECTOR_STMT) 
            if (--vect == 0) 
                {
                if (reset_cs) 
                    cs = s; 
                return (YES); 
                } 
        s = s->next(); 
        } 
 
    return (NO); 
}
 
/*-h-   VOID PAT_BUFF::find_label (label, offset, sts) 
 * 
 *      TEXT        *label      - label to find in this pattern 
 *      LCOUNT      offset      - offset from label to place current line 
 *      STS         &sts        - returned status 
 * 
 *      Looks for label in this pattern and attempts to position the current 
 *      line offset vectors from label.  Returns a bad status and leaves the 
 *      current line unchanged if label does not exist or if there is no 
 *      vector offset vectors from it. 
 */ 
 
VOID PAT_BUFF::find_label (TEXT *label, LCOUNT offset, STS &sts) 
{ 
    PSYM        *lab_sym;
    PAT_STMT    *s;
    PAT_STYPE   stype; 
    LCOUNT      cnt;
 
  //look for the label
    lab_sym = find_sym (label);
    if (!lab_sym || !lab_sym->defined() || (lab_sym->val->psym_type() != LABEL_PTYPE))
        {
        sts.error (STS_ERROR, "%s is not a label", label); 
        return; 
        } 
    s = lab_sym->active();  

  //if offset is 0 we are all finished 
    if (!offset) 
        { 
        cs = s; 
        return; 
        }
            
  //look for the offset -- don't cross any pattern boundaries
    cnt = abs ((INT) offset); 
    while (s) 
        { 
        s = (offset < 0) ? s->prev() : s->next();
        stype = s->stype(); 
        if ((stype == CPM_VECTOR_STMT) || (stype == DPM_VECTOR_STMT))
            { 
            if (--cnt == 0)
                { 
                cs = s; 
                return; 
                } 
            } 
        else if (stype != NULL_STMT)
            break; 
        } 
 
    sts.error (STS_ERROR, "No vector is %d vectors from label %s", offset, label); 
} 
 
/*-h-   VOID PAT_BUFF::write_ascii (STRM &strm, STS &sts = sts_die)  
 * 
 *      STRM        &strm       - stream to write to 
 *      STS         &sts        - returned status 
 * 
 *      writes the buffer in ascii format to the specified file 
 */ 
 
VOID PAT_BUFF::write_ascii (STRM &strm, STS &) 
{ 
    PAT_STMT    *s; 

    if (debug_write_timing)
        print_time ("write_ascii (%s) : start\n", name());

    for (s = slist.head(); s; s = s->next()) 
        strm.printf ("%s\n", s->txt);
 
    if (debug_write_timing)
        print_time ("write_ascii: complete\n");
} 
 
/*-h-   BOOL PAT_BUFF::write_ascii_to_file (FILE *fp)  
 * 
 *      FILE        *fp         - file to write to 
 * 
 *      Writes the buffer in ascii format to the specified file.
 *      Used to save pattern modules (see write_buff() in "cmanag.cxx").
 * 
 *      Returns: Number of characters written if no errors.
 *               -1 if error returned from fputs() or fputc().
 *
 *      NOTE: On success, returns number of characters that fputs() and 
 *            fputc() claim to have written.  However, these functions 
 *            write to C runtime buffers that are later written to disk. 
 *            This means that write_ascii_to_file() can report 100 characters
 *            written, but if the disk is full when the C runtime library 
 *            attempts to write these characters to disk, the disk write will
 *            fail.  So the user of write_ascii_to_file() must check the file
 *            size after the file is closed to guarantee that all characters 
 *            are actually written to the disk.  (See save_mod_buff_to_file()
 *            in "cmanag.cxx" for this check.)
 */ 
 
LCOUNT PAT_BUFF::write_ascii_to_file (FILE *fp)
{ 
    LCOUNT nchars = 0;
    for (PAT_STMT *s = slist.head(); s; s = s->next()) 
        {
        INT len = strlen(s->txt);
        if (fputs(s->txt, fp) != len)
            return -1;
        if (fputc('\n', fp) != '\n')
            return -1;
        nchars += (len + 1);
        }
    return nchars;
} 

/*-h-   INT PAT_BUFF::err_cnt() 
 * 
 *      Returns the number of lines with errors 
 */ 
 
INT PAT_BUFF::err_cnt() 
{ 
    INT cnt = 0;

    for (PAT_STMT *s = slist.head(); s; s = s->next()) 
        if (s->error()) 
            cnt++; 
 
    return (cnt); 
} 
 
/*-h-   VOID PAT_BUFF::incr_load_vects (VECT_INFO_LL &cpm, VECT_INFO_LL &dpm)
 * 
 *      VECT_INFO_LL        &cpm        - list of cpm vectors to incrementally 
 *                                        load 
 *      VECT_INFO_LL        &dpm        - list of dpm vectors to incrementally 
 *                                        load 
 * 
 *      builds the lists of modified cpm and dpm vectors used for incremental 
 *      loading 
 */ 
 
VOID PAT_BUFF::incr_load_vects (VECT_INFO_LL &cpm, VECT_INFO_LL &dpm) 
{ 
    LWORD       cpm_offset = 0; 
    LWORD       dpm_offset = 0;
    LWORD       dpm_count = 0;
    CPM_VECTOR  *cpm_vect; 
    DPM_VECTOR  *dpm_vect;
    BOOL        force_ltab_load = NO;

    for (PAT_STMT *s = slist.head(); s; s = s->next()) 
        { 
        if (s->stype() == CPM_VECTOR_STMT) 
            { 
            if (s->mod()) 
                {
              //add this vector into the list of modified vectors
                cpm_vect = s->cpm_vect();
                cpm.append (new VECT_INFO (cpm_offset, cpm_vect)); 
                s->clear_mod(); 
 
              //if the vector declares a label, fill in the address in the label table
                if (cpm_vect->label_idx()) 
                    lbl_table[cpm_vect->label_idx()]->addr (cpm_offset);
 
              //if the vector contains an expression, fill in the store address
                if (cpm_vect->cpm_ucode()->is_expr()) 
                    { 
                    WORD        expr_idx; 
                    E_REF_LIST  *el;
                    E_REF       *pe; 
 
                    expr_idx = cpm_vect->cpm_ucode()->get_igdat(); 
                    el = (E_REF_LIST *)pc_info->e_ref (expr_idx);
                    pe = (*el)[el->len() - 1]; 
                    pe->value = cpm_offset; 
                    }
                }
            cpm_offset++; 
            } 
        else if (s->stype() == DPM_VECTOR_STMT) 
            { 
            dpm_vect = s->dpm_vect();
            if (s->mod()) 
                {
              //add this vector into the list of modified vectors
                dpm.append (new VECT_INFO (dpm_offset, dpm_vect)); 
                s->clear_mod(); 
                } 
         
            // 
            //  The following code must be executed even for unmodified  
            //  vectors because changing a repeat count will change the 
            //  address of count labels.  Hopefully the check is quick
            // 

          //if the vector declares a label, fill in the labels address 
            WORD label = dpm_vect->label_idx(); 
            if (label) 
                { 
                PSYM_LABEL *label_sym = lbl_table[label]; 
                if ((int)label_sym->label_type() == DPM_LTYPE)  
                    { 
                    if ((label_sym->addr() != (int)dpm_offset)) 
                        {
                        label_sym->addr (dpm_offset); 
                        force_ltab_load = YES; 
                        }                            
                    }
                else  // must be count label
                    {
                    if (label_sym->addr() != (int)dpm_count) 
                        {
                        label_sym->addr (dpm_count); 
                        force_ltab_load = YES; 
                        } 
                    }
                } 

          //keep track of the current dpm address and cycle count
            dpm_offset++; 
//j is this calculation correct (burst is one for a rpt 2?)
            dpm_count += 1 + dpm_vect->burst();
            } 
        } 
 
  //if any of the dpm labels have changed values since the last load, make 
  //sure the label table gets loaded
    if (force_ltab_load) 
        lbl_table.modify();
}


/*-h-   VOID PAT_BUFF::delete_chan(WORD chan) 
 * 
 *      Delete's channel 'chan' from the header, and the 
 *      cols associated with that chan from every vector in the pattern
 */ 
 
VOID PAT_BUFF::delete_chan(WORD chan) 
{ 
    PAT_STMT    *s; 
    PAT_STMT    *s_hdr; 
    CPM_VECTOR  *cv;
    PAT_HDR     *phead;

    COUNT        pos = 0;
    WORD         cols = 0;

    // First find the header if there is one

    
    for (s = slist.top(); s && !cols; s = s->next()) 
        { 
        if (s->is_header()) 
            {
            s_hdr = s;                              // Save for later recompile
            phead = (PAT_HDR *)s->pdata;
            if(!(phead->delete_chan (s->txt, chan, &pos, &cols))) 
                return;
            }
        } 

    for (s = slist.top(); s; s = s->next()) 
        { 
        if (s->is_vector()) 
            {
            cv = (CPM_VECTOR *)s->pdata;
            cv->del_chrs (s->txt, (WORD)pos, cols); 
            }
        } 
    s_hdr->recompile();

} 
 
/*-h-   VOID PAT_BUFF::clear_mod() 
 * 
 *      Clears out all of the lists of modified data for incremental load. 
 *      After this call, everything will appear to be up to date with the 
 *      tester.
 */ 
 
//VOID PAT_BUFF::clear_mod() 
//{ 
//    flags &= ~(PB_MOD); 
//    wcm_table.clear_mod(); 
//}


/*-h-   INT dump_errors (strm)
 *      STRM &strm      -- stream to write to (default: strm_stdout)
 *
 *  Writes out descriptions of errors in statements in the format used
 *  with -batch compiles.  Returns the number of errors found.
 *
 */

INT PAT_BUFF::dump_errors (STRM &strm)
    {
    TEXT *error_text;       // error message for a line containing an error
    TEXT *line_text;        // text of the line
    TEXT *err_pat_name;     // name of the pattern
    TEXT *mod_name = NULL;  // name of the pattern module
    INT pos;                // column at which error appears
    COUNT i;

    if (empty() || ! err_cnt())
        return 0; 

    pc_info = pat_buff = this;    
    if (! is_module ()) 
        { 
        err_pat_name = name();
        mod_name = module_buff()->full_path(); 
        }
    else
        err_pat_name = ((PMOD_BUFF *)this)->full_path();


    for (line_text = top() ; ; line_text = next ())
        { 
        if (cur_err())
            {
            INT     line;

            error_text = err_msg (pos, line); 
            if (line == 0)
                {
                if (mod_name)
                    strm.printf ("Error in %s/%s:%d - %s\n", 
                                 mod_name, err_pat_name, line_no(), error_text);
                else
                    strm.printf ("Error in %s:%d - %s\n", err_pat_name, line_no(),
                                 error_text);

                for (i = 1; i < pos; i++)
                    strm.printf ("-");
                strm.printf ("v\n");
                strm.printf ("%s\n\n", line_text);
                }
            }
        if (at_bottom())
            break;
        }

    return err_cnt();

    }

/*-h-   TEXT *inquire_format (ch, buffer, buffer_size)
 *      TEXT ch     - a format character
 *      TEXT *buffer - will store statement text
 *      COUNT buffer_size - size of available buffer
 *
 *  Returns a textual description of a format character.  Used by
 *  editor routine inform when the user clicks on a format character.
 */

TEXT *PAT_BUFF::inquire_format (TEXT ch, TEXT *buffer, COUNT buffer_size)
    { 
    STS sts;
    TEXT *p;

    FMT_DECL *decl = lookup_fmt (ch, sts);
    if (!decl || !sts.ok())
        return NULL;
    if (decl->declarer() && decl->declarer()->text()) 
        return decl->declarer()->extended_text(buffer, buffer_size);
 
    p = decl->ascii(); 
    if (!p)
        strcpy (buffer, "");
    else
        strncpy (buffer, p, buffer_size -1);
 
    return buffer;
    }

/*-h-   TEXT *inquire_ssd_format (ch, pin_data)
 *      TEXT ch              - a format character  
 *      PIN_DATA *pin_data   - description of pin (default NULL)
 *
 *  Returns a one-line textual description of an ssd format character.  Used by
 *  editor routine inform when the user clicks on an ssd format character.
 */

TEXT *PAT_BUFF::inquire_ssd_format (TEXT ch, PIN_DATA *pin_data)
    { 
    PRIVATE TEXT buff[MAX_LINE_SIZE]; 
    PIN_DECL *pin_decl;
    
    strcpy (buff, "SSD format ");

    switch (ch)
       {
        case '0': 
            strcat (buff, "drive low");
            break;
        case '1':
            strcat (buff, "drive high");
            break;
        case 'h':
        case 'H':
            strcat (buff, "compare high");
            break;
        case 'l':
        case 'L':
            strcat (buff, "compare low");
            break;
        case 'r':
        case 'R':
            strcat (buff, "record");
            break;
        case 'x':
        case 'X':
            strcat (buff, "mask");
            break;
        case 'z':
        case 'Z':
            strcat (buff, "compare tristate");
            break;
        case '.':
            strcat (buff, "don't care");
            break; 
        case '-':
            strcat (buff, "don't record");
            break;
        default:
            return NULL;
        } 
    if (pin_data)
        {
        pin_decl = pc_info->find_pin (pin_data->pin_no);
        if (pin_decl && pin_decl->declarer() && pin_decl->declarer()->text())
            {
            strcat (buff, ", ");
            strcat (buff, pin_decl->declarer()->text());
            }
        }
    return buff;
    }
        

/*-h-   VOID unload (VOID)
 *  
 *  Asks the TC to unload the pattern.  Assumes the pattern is loaded.
 */

VOID PAT_BUFF::unload (VOID)
    {
    printf ("Called stub PAT_BUFF::unload for pattern %s\n", pat_name->name());
    }
     

/*-h-   LCOUNT statement_to_offset  ( s )
 *      PAT_STMT *s  -- address of a statement (default NULL)
 *
 *  Given the address of a statement, returns the offset of the statement
 *  in the control or data pattern that contains it.  If 's' is NULL,
 *  the current statement is assumed.  Should not be called unless the
 *  statement is known to be a vector (returns -1 if not).
 */

LCOUNT PAT_BUFF::statement_to_offset (PAT_STMT *s)
    {
    PAT_STMT *st, *stmt;
    LCOUNT offset = 0;

    if (!s)
        stmt = cs;
    else
        stmt = s;

    if (!stmt || !stmt->is_vector())
        return -1; 

    if (stmt->stype() == CPM_VECTOR_STMT)
        {
        for (st = slist.head(); st; st = st->next())
            if (st->stype() == CPM_START_STMT)
                break; 
        if (!st)
            return -1;
        while (st != stmt)
            {
            if (st->stype() == CPM_VECTOR_STMT)
                offset ++;
            st = st->next();
            if (!st)
                return -1;
            }
        } // if stmt->stype() 

    else
        {
        for (st = slist.head(); st; st = st->next())
            if (st->stype() == DPM_START_STMT)
                break; 
        if (!st)
            return -1;
        while (st != stmt) 
            {
            if (st->stype() == DPM_VECTOR_STMT)
                offset ++;
            st = st->next();
            if (!st)
                return -1;
            }
        }  // else
        
    return offset;
    }

        
    

/*-h- PIN_DATA *parse_format_chars (char_num)
 *    COUNT char_num     -- number of the format character under the cursor
 *                          counted from the leftmost format character in
 *                          the line containing the cursor
 *
 *  Returns the address of a PIN_DATA object corresponding to the
 *  format character numbered 'char_num' counted from the first line
 *  in the vector.
 */
 
PIN_DATA *PAT_BUFF::parse_format_chars (COUNT char_num)
    {
    PIN_DATA *pin_data;
    PAT_STMT *save = cs; 
    pc_info = this; 
    COUNT count = char_num;  

    // 'count' becomes the total number of format characters from the
    // the leftmost one in the first (non-continuation) line up to the
    // format char under the cursor which may be in a continuation line. 
    // The format chars in intervening continuation lines are counted as
    // well.  In addition, the current statement (cs) is temporarily set
    // to the non-continuation line.  The caller has already counted
    // the format characters up to the one under the cursor in the
    // current line ('char_num' argument).

    while (cs->text()[0] == '+')
        {
        prev(); 
        // -1: count all format characters in the line
        count += cur_char_num (cs->text(), -1);
        }
    pin_data = cs->parse_format_chars (count);
    cs = save;
    return pin_data;
    }


/*-h-  const char *PAT_BUFF::stmt_attr (s, current) 
 * 
 *     PAT_STMT  *s      - statement whose attributes are desired  
 *     BOOL      current - YES if statement is current line
 * 
 *     Returns the attributes for the specified statement. 
 *     Assumes that s is in the current buffer.
 */ 
 
const char *PAT_BUFF::stmt_attr (PAT_STMT *s, BOOL current) 
    { 
    if (stmt_err(s))
        {
        if (current)
            return ("-E");
        else
            return ("E");
        }
    else if (current)  
        return ("->"); 
    else
        return ("");
    }


/*-h-  TEXT *PAT_BUFF::line_attributes (TEXT *buf, LCOUNT start_offset,
 *                                      LCOUNT num_lines, STS &sts)
 *
 *     TEXT   *buf          -- Buffer to return attributes in
 *     LCOUNT start_offset  -- Starting offset from current stmt
 *     LCOUNT num_lines     -- Number of lines needed
 *     STS    &sts          -- error object
 * 
 *     Returns in "buf" a string containing the stmt attributes starting at the
 *     stmt that is "start_offset" from the current stmt and continuing for 
 *     "num_lines" stmts.  Attributes for each line are separated by newlines.
 *
 *     NOTES: 1) Caller makes sure that "buf" is large enough to contain 
 *               the attributes.  Size needed is 3 * num_lines + 1.
 *            2) Algorithm is inefficient when scrolling a long ways away 
 *               from cs.  However, testing on large files indicates
 *               that this is not a problem.  Fixing inefficiency would
 *               require a marked stmt. 
 */ 
 
TEXT *PAT_BUFF::line_attributes(TEXT *buf, LCOUNT start_offset, 
                                LCOUNT num_lines, STS &sts)
{
    LCOUNT i;

    // Go to starting stmt
    PAT_STMT *s = cs;
    if (start_offset < 0)
        {
        for (i = 0; i > start_offset; i--)
            {
            if (!s)
                {
                sts.error(STS_ERROR, "Tried to go past first stmt in file");
                break;
                }
            s = s->prev();
            }
        }
    else if (start_offset > 0)
        {
        for (i = 0; i < start_offset; i++)
            {
            if (!s)
                {
                sts.error(STS_ERROR, "Tried to go past last stmt in file");
                break;
                }
            s = s->next();
            }
        }
    
    // Build attribute string
    TEXT *p = buf;
    LCOUNT end_offset = start_offset + num_lines;
    for (i = start_offset; i < end_offset; i++)
        {
        if (!s)                             // No more stmts
            break;

        const char * attr = stmt_attr(s, i == 0);  // On current line if "i == 0"
        while ((*p = *attr++))              // Append attr 
            p++;
        *p++ = '\n';                        // Append newline 

        s = s->next();
        }
    *p = '\0'; 

    return buf;
}
