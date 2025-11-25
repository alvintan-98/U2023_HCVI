/* 
 *  decl.cxx  --  declarations class 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  16-May-94	bsa	Changed mod_buff() to module_buff().
 *  8-21-93     alb     unexport: added test for dummy_stmt (see pat_use.cxx\
 *                      PAT_USE::use for explanation
 *  30-Apr-93   alb     added dump, dump_decl_list()
 *  26-Apr-93   alb     added unuse_vectors()
 *  30-Aug-91   JHP     changed MOD_BUFF to PMOD_BUFF
 *  16-Jul-91   JHP     Added unexport(), fixed problems in change_decl_list() 
 *                      decl_mod_txt() and changed_decl() for modules
 *  30-Jun-91   JHP     Added support for modules 
 *                      Added change_decl_list() to handle changing all of the 
 *                       declarations made by a statement together
 *  07-May-91   JHP     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/decl.hxx"
#include "include/pat_stmt.hxx"
#include "include/pat_buff.hxx"
#include "include/test.hxx"
#include "include/pmod_buff.hxx" 
#include "include/pat_stmtp_list.hxx"

/*-h-   BOOL DECL::define (PAT_STMT *s) 
 * 
 *      PAT_STMT        *s      - statement making declaration 
 *
 *       attempts to define a declaration.  If the symbol is already defined, it 
 *       adds s to the declared list and returns NO. If the symbol is not 
 *       currently declared, it sets active_decl to s and returns YES 
 */ 
 
BOOL DECL::define (PAT_STMT *s) 
{ 
  //add this declaration to the list of declarations made by the current stmt
    if (!imported())
        pc_make_decl.append (this);

    if (flags & DECL_DEFINED)     
        {
        if (s) 
            declared.append (s); 
        return (NO); 
        } 
    else /* not currently defined */ 
        {
        active_decl = s; 
        return (YES); 
        } 
 
} 
 
/*-h-   BOOL DECL::undefine (PAT_STMT *s) 
 * 
 *      PAT_STMT        *s      - statement making declaration 
 * 
 *      removes the definition (if any) from s for this declaration. It returns 
 *      YES if s is the active declaration, NO otherwise.  Also is s is the 
 *      active declaration, it turns off the DECL_DEFINED flag and calls the 
 *      declaration specific method undecl()
 */ 
 
BOOL DECL::undefine (PAT_STMT *s) 
{ 
    if (s == active_decl) 
        { 
        active_decl = NULL; 
        flags &= ~DECL_DEFINED;
        undecl();
        return (YES); 
        } 
    else /* must be other declaration */ 
        { 
        declared.del_elem (s); 
        return (NO); 
        }         
} 
 
/*-h-   BOOL DECL::unexport (PAT_STMT *s) 
 * 
 *      PAT_STMT        *s      - statement exporting declaration 
 * 
 *      unexports this declaration from s.  If s was the active declaration, 
 *      looks for another declaration and uses it if it exists.  Returns YES 
 *      if users of the declaration need to be recompiled (the declaration has 
 *      changed), NO otherwise. 
 * 
 *      The only condition where the declaration doesn't change is if there are 
 *      three or more current definitions of this declaration.  In this case 
 *      removing one definition still leaves more than one, so the declaration  
 *      is still in error.   
 * 
 *      Note that unlike redefine() (below), the other declarers never need be  
 *      recompiled,  that is because a module declaration is not in error if  
 *      it collides with a declaration from another module. In this case, the  
 *      users of the declaration (if any) are in error.  This insures that 
 *      modules can always be used together even if they make the same  
 *      declarations.  The restriction only occurs if the using module wants 
 *      to use some of the declarations that are multiply defined. 
 */ 
 
BOOL DECL::unexport (PAT_STMT *s) 
{   

  //remove references to s
    if (s == active_decl || active_decl == dummy_stmt)  
        {
        if (declared.len() > 0) 
            {
          //get the new active decl
            active_decl = declared.del (0);
 
          //find the definition of the decl associated with active_decl
            DECLP_LIST list; 
            active_decl->decl_list (list); 
            mod_decl = find_decl ((PMOD_BUFF *)(list[0]->pat_info())); 
            }
        else 
            {
            active_decl = NULL;
            defined (NO); 
            }
        }
    else  
        declared.del_elem (s);

    if (declared.len()) 
        return (NO); 
    else 
        return (YES); 
} 

/*-h-   BOOL DECL::redefine () 
 * 
 *      looks for another statement that makes this declaration.  If such 
 *      a statement exists, it is recompiled to create this declaration.  It 
 *      returns YES if the declaration has been redefined, NO otherwise
 * 
 *      redefine will try all possible statements (the contents of declared) 
 *      to attempt to redefine the declaration.  A statement is tried by 
 *      calling recompile().  Note that recompile() will first call undefine() 
 *      which will remove the statement from the declared list.  If the  
 *      statement cannot make the declaration now (because of some other error), 
 *      it will no longer be on the declared list (it can only get to the 
 *      declared list if it failed in attempting to make this declaration. 
 *      Redefine will simply try the next statement in the list (if any) until  
 *      the list is empty or the declaration is made
 */ 
 
BOOL DECL::redefine() 
{ 
    LCOUNT      elem;
    PAT_STMT    *s;
    PAT_STATE   pat_state;
    PAT_BUFF    *pbuff;  

    while ((elem = declared.len())) 
        { 
        elem--; 
        s = declared[elem];
        pbuff = s->find_pat_buff();
        pbuff->new_pat_state (pat_state);
        s->recompile(); 
        pbuff->restore_pat_state (pat_state);
        if (flags & DECL_DEFINED) 
            return (YES); 
        for (INT i = 0; i < declared.len(); i++) 
            if (declared[i] == s) 
                crash (STS_ERROR, "recompile of '%s' didn't declare %s", s->txt, 
                    name());
        } 
 
    return (NO);
}

/*-h-   INT DECL::use (stmt)
 * 
 *      PAT_STMT        *stmt      - statement to use 
 * 
 *      use adds stmt to the list of statements that use this declaration. 
 *      If the declaration is using the set method to keep track of users and 
 *      the statement is a vector, the bit number in the use set of this declaration  
 *      is returned.  Otherwise zero is returned 
 * 
 *      If this call causes the use count of this declaration to pass a threshold
 *      it will be changed over to the set method.  Note that vectors that 
 *      already use this declaration are NOT changed over to the set method. 
 *      They continue to use the list method for this declaration.  The next 
 *      time they are recompiled, they will be automatically converted.
 * 
 *      A bit is allocated for this declaration when it changes to the use 
 *      set method.  If the allocated bit will not fit in the use_set included 
 *      with each vector, each vector will have to be resized to a larger 
 *      use set.  This is done autmatically by the use_set bit allocation  
 *      routine.  For this to work correctly, the statement queue (maintained 
 *      by pat_buff) must be normally setup.  Specifically, the correct pat_data 
 *      must be in each statement and no allocated pat_data structures can  
 *      exist that are not in the statement queue. 
 */ 
 
INT DECL::use (PAT_STMT *stmt) 
{ 
    use_cnt++;

    if (stmt->is_vector())
        {
        if (use_bit) 
            return (use_bit);
        else if (use_cnt > MAX_LIST_CNT)
            use_bit = pc_info->alloc_use_bit (this); 
        else 
            use_list.append (stmt); 
        return (use_bit); 
        } 
    else /* not a vector */ 
        { 
        use_list.append (stmt); 
        return (0); 
        } 
 
}                     
 
/*-h-   VOID DECL::changed_decl() 
 * 
 *      recompiles all of the statements used by this declaration. 
 */ 
 
VOID DECL::changed_decl() 
{ 
    PAT_STMTP_LIST  use; 
    PAT_STATE       pstate;
    PAT_BUFF        *l_pat_buff = (PAT_BUFF *)pat_info(); 
 
    l_pat_buff->new_pat_state (pstate);  


  //if the declaration uses the use set method, recompile all the vectors using it
    if (use_bit) 
        l_pat_buff->recompile_bit (use_bit);

  //make a copy of the use list (so that calls to use and unuse don't affect 
  //our use of the list 
 
    use = use_list;     

 
  //recompile all the statements on the use list
    for (INT i = 0; i < use.len(); i++)
        use[i]->recompile(); 

    l_pat_buff->restore_pat_state (pstate);

  //if this is a module declaration 
    if (l_pat_buff->is_module()) 
        { 
        PMOD_BUFF *mbuff = (PMOD_BUFF *)l_pat_buff; 

        PAT_BUFF *pbuff;
        for (pbuff = mbuff->patterns.head(); pbuff; pbuff = pbuff->next_pat()) 
            { 
            pbuff->new_pat_state (pstate);
            DECL *d = find_decl (pbuff); 
            if (d && !d->defined()) 
                { 
                if (d->use_bit)
                    pbuff->recompile_bit (d->use_bit);
                use = d->use_list; 
                for (INT i = 0; i < use.len(); i++) 
                    use[i]->recompile();            
                }  
            pbuff->restore_pat_state (pstate); 
            } 
        }            

} 
 
/*-h-   VOID DECL::cross_check() 
 * 
 *      cross_check checks the declaration to insure that all of its incremental 
 *      linkages are correct.  This includes the following checks: 
 * 
 *          o each statement on the use list references the decl 
 *          o if there is a declaring statement, the decl is defined 
 *          o each declaring statement references the decl 
 *          o if the decl uses the set method, the bit used correctly refers 
 *            to this decl 
 */ 
 
VOID DECL::cross_check() 
{ 
    INT         i;
    PAT_STMT    *s;
    DECLP_LIST  list;
 
  //make sure statements on our use list really use this decl
    for (i = 0; i < use_list.len(); i++) 
        { 
        s = use_list[i]; 
        s->use_list (list); 
        if (list.find_elem (this) == -1) 
            error ("Declaration '%s', uses statement '%s'\n    %s\n", 
                    name(), s->txt, "But statement does not reference decl"); 
        }         
 
  //if there is a declaring stmt, decl should be defined 
    if ((active_decl || (declared.len() > 0)) && !(flags & DECL_DEFINED))
        error ("Declaration '%s' can be declared by stmt '%s'\n    %s\n", 
                name(), s->txt, "but is not defined"); 
 
  //active decl should reference this decl 
    if (active_decl) 
        { 
        active_decl->decl_list (list); 
        if (list.find_elem (this) == -1) 
            error ("Declaration '%s', active decl is stmt '%s'\n    %s\n", 
                    name(), active_decl->txt, "But statement does not reference decl"); 
        } 
 
  //any statement on declared list should reference this decl 
    for (i = 0; i < declared.len(); i++) 
        { 
        s = declared[i]; 
        s->decl_list (list); 
        if (list.find_elem (this) == -1) 
            error ("Declaration '%s', stmt '%s' is on declared list\n    %s\n", 
                    name(), s->txt, "But statement does not reference decl"); 
        } 
 
  //our bit should reference this decl 
    if (use_bit && pc_info->find_bit_decl (use_bit) != this) 
        error ("Declaration '%s', use bit %d, references decl %08X\n", 
                name(), use_bit, pc_info->find_bit_decl (use_bit)); 
 
}                 
 
/*-h-   TEXT *DECL::decl_txt() 
 * 
 *      Returns a textual description of the declaration.  Should be overriden 
 *      by declaration type specific methods
 */ 
 
TEXT *DECL::decl_txt() 
{ 
    static TEXT dtxt[100]; 
 
    sprintf (dtxt, "%s %s", name(), flag_txt()); 
    return (dtxt); 
} 

/*-h-   TEXT *DECL::decl_mod_txt() 
 * 
 *      Finds the declaration that truly declares the declaration and returns 
 *      a description of it.  This is necessary because the list of declarations 
 *      used by a statement contains the declarations that track the users of 
 *      the declaration rather than the actual declaration (for example, a module
 *      level declaration is tracked by undefined declarations in each of its 
 *      patterns) 
 */ 
 
TEXT *DECL::decl_mod_txt() 
{ 
    if (!defined() && !pinfo->is_module()) 
        { 
        DECL *d = find_decl (pinfo->module_buff()); 
        if (d && d->defined()) 
            return (d->decl_txt()); 
        else // look for imported definition 
            {
            d = find_import_decl (pinfo->module_buff());
            if (d && d->defined()) 
                return (d->import_decl()->decl_txt()); 
            }
         } 
    else if (!defined()) 
        { 
        DECL *d = find_import_decl ((PMOD_BUFF *)pinfo); 
        if (d && d->defined()) 
            return (d->import_decl()->decl_txt()); 
        }
 
    return (decl_txt()); 
}

/*-h-   TEXT *DECL::flag_txt () 
 * 
 *      Returns a textual description of the flags.  Adds whether or not the 
 *      declaration is in a module as a flag
 */ 
 
TEXT *DECL::flag_txt() 
{ 
    static TEXT ftxt[100]; 
    BOOL        prev = NO;
    PAT_BUFF *pbuff;
 
    strcpy (ftxt, "["); 
     
    if (flags & DECL_DEFINED) 
        { 
        strcat (ftxt, "DEFINED"); 
        prev = YES; 
        } 
 
    if (flags & DECL_IMPORT) 
        { 
        if (prev) 
            strcat (ftxt, " "); 
        strcat (ftxt, "IMPORT"); 
        } 
 
    if (flags & DECL_EXPORT) 
        { 
        if (prev) 
            strcat (ftxt, " "); 
        strcat (ftxt, "EXPORT"); 
        } 
 
    if (pinfo->is_module()) 
        { 
        if (prev) 
            strcat (ftxt, " ");
        pbuff = (PAT_BUFF *)pinfo; 
        sprintf (&ftxt[strlen (ftxt)], "in MODULE %s", 
                                             pbuff->name());
        } 

    strcat (ftxt, "]"); 
 
    return (ftxt);
 
}             
 
/*-h-   VOID DECL::dump_otherdecl (STRM &strm) 
 * 
 *      STRM        &strm       - stream to write to 
 * 
 *      dumps out a list of all of the other statements that make the same 
 *      declaration. 
 */ 
 
VOID DECL::dump_otherdecl (STRM &strm) 
{ 
    for (INT i = 0; i < declared.len(); i++) 
        strm.printf ("%s (%s)\n", declared[i]->txt, declared[i]->pat_name());
}  
 
/*-h-   BOOL DECL::module_tbl() 
 * 
 *      Returns YES if the declaration is in a module table, NO if it is in  
 *      a pattern table.  Can't be inline because PAT_INFO can't be included 
 *      before DECL.
 */ 
 
BOOL DECL::module_tbl() 
{ 
    return (pinfo->is_module()); 
} 
 
/*-h-   VOID change_decl_list (DECLP_LIST &dlist) 
 * 
 *      DECLP_LIST          &dlist          - list of declarations that have 
 *                                            been changed 
 * 
 *      change_decl_list determines all of the other statements that use the 
 *      declarations in the list and recompiles them.  If a statement uses more 
 *      than one item in the list, it is recompiled only once.  
 * 
 *      Certain assumptions are made for efficiency: 
 * 
 *          o The declarations in the list are all either module level 
 *            declarations or pattern level declarations.  The two types cannot 
 *            be mixed in any list.  This should be a safe assumption as there 
 *            is no statement in the pattern compiler that can create declarations 
 *            in more than one table.
 * 
 *          o the use lists and use sets are handled separately.  If a statement 
 *            appears in both, it will get recompiled twice.
 */ 
 
VOID change_decl_list (DECLP_LIST &dlist) 
{ 
    PAT_STMTP_LIST  slist; 
    INT             i; 
    INT             j;
    INT             set_elems;
    INT             set_bit;
    PAT_BUFF        *pbuff;
    PAT_STATE       pstate;
 
  //if list is empty, there is nothing to do 
    if (dlist.len() == 0) 
        return; 
 
  //determine the pattern buffer that contains these declarations 
    pbuff = (PAT_BUFF *) dlist[0]->pinfo;

  //build a list of all of the statements on the statement lists
    for (i = 0; i < dlist.len(); i++) 
        { 
        PAT_STMTP_LIST &use = dlist[i]->use_list;
        for (j = 0; j < use.len(); j++)        
            slist.append_uniq (use[j]); 
        } 
 
  //recompile each item on the use list
    for (i = 0; i < slist.len(); i++) 
        slist[i]->recompile(); 
 
  //create a set that contains each of the use bits 
    KSET set (pbuff->cpm_use_size() * 8); 
    set_elems = 0;
    for (i = 0; i < dlist.len(); i++) 
        if (dlist[i]->use_bit)
            {
            set.set_bit (dlist[i]->use_bit); 
            set_elems++; 
            set_bit = dlist[i]->use_bit; 
            } 
 
  //recompile all of the statements indicated by the use bits 
    if (set_elems) 
        {
        if (set_elems == 1) 
            pbuff->recompile_bit (set_bit); 
        else /* more than one bit set */ 
            pbuff->recompile_set (set); 
        } 
 
  //if these are module level declarations 
    if (pbuff->is_module()) 
        { 
        PMOD_BUFF *mbuff = (PMOD_BUFF *)pbuff; 
        for (pbuff = mbuff->patterns.head(); pbuff; pbuff = pbuff->next_pat()) 
            { 
            pbuff->new_pat_state (pstate); 
             
          //create the list and set for the combined declarations
            KSET l_set (pbuff->cpm_use_size() * 8); 
            slist.clear();
 
          //loop through each declaration
            for (i = 0; i < dlist.len(); i++) 
                { 
              //find the declaration in this pattern
                DECL *d = dlist[i]->find_decl (pbuff); 
 
              //if this declaration is used in this pattern
                if (d && !d->defined()) 
                    {
                  //add the statements in the use list
                    PAT_STMTP_LIST &use = d->use_list; 
                    for (j = 0; j < use.len(); j++)        
                        slist.append_uniq (use[j]); 
 
                  //add the bit to the set
                    if (d->use_bit) 
                        { 
                        l_set.set_bit (set_bit = d->use_bit); 
                        set_elems++; 
                        }                        
                    } 
                } 
 
          //recompile all of the statements on the use list 
            for (i = 0; i < slist.len(); i++) 
                slist[i]->recompile(); 

          //recompile all of the statements in the use set
            if (set_elems) 
                {
                if (set_elems == 1) 
                    pbuff->recompile_bit (set_bit); 
                else /* more than one bit set */ 
                    pbuff->recompile_set (l_set); 
                } 
 
            pbuff->restore_pat_state (pstate);
            } 
        } 
 
} 


/*-h-   VOID unuse_vectors()
 *
 *  Removes from the use_list, those statements which are vectors.
 *  Used during reading pattern object files.  Non-vector statements must
 *  be recompiled when a label is declared if those statements use the label,
 *  but vectors using the label in ucode fields must not be recompiled --
 *  this corrupts the wcm table and perhaps other structures.  Returns the
 *  length of the use_list after the operation is complete.
 */

LCOUNT DECL::unuse_vectors ()
    { 
    PAT_STMT *s;
    LCOUNT len = use_list.len(); 
    for (LCOUNT i = 0; i < len; ) 
        { 
        s = use_list[i];
        if (s->is_vector())
            {
            use_list.del_elem (s);
            len-- ;
            }
        else
            i++;
        }
    return len;
    }


/*-h-   VOID dump (strm)
 *      STRM &strm  -- output stream (default strm_stdout) 
 *
 *  Print outs a trace of some of the decl's contents. Could be more.
 */

VOID DECL::dump(STRM &strm)
    { 
    if (psym())
        strm.printf ("symbol: %s\n", name()); 
    if (declarer())
        strm.printf ("declarer: %s\n", declarer()->text()); 
    else
        strm.printf ("active_decl is NULL\n");
    strm.printf ("use list:\n");
    for (INT i = 0; i < use_list.len(); i++)
        strm.printf ("%s\n", use_list[i]->text());
    strm.printf ("\n");
    }

/*-h-   VOID dump_decl_list(list, strm)
 *      DECLP_LIST &list  -- list of decls
 *      STRM &strm  -- output stream (default strm_stdout)
 *
 *  Calls DECL::dump on a list of (addresses of) DECLs.
 */

VOID dump_decl_list (DECLP_LIST &list, STRM &strm)
    {
    for (INT i = 0; i < list.len(); i++)
        list[i]->dump (strm);
    }
