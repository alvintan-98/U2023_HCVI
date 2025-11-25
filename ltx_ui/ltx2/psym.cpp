/* 
 *  psym.cxx  --  pattern symbol routines 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  98-06-30    jhj     SPR 10800:
 *                        Added PSYM::used_as_non_label() to determine if a
 *                        symbol is used by a statement as a non-label type
 *                        that would cause a recursion on its usage.
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  95-11-28    jfs     Changed calls to PSYM_CONST::[int|real|set|list]_val() 
 *                          to pass sts and handle error returns for SPR 6766.
 *                      Apollo compiler couldn't handle expanded inline member
 *                          real_int_val so it was moved here.
 *  11-May-94	bsa	Changed SET to T_SET to make the gnu compiler happy.
 *  03-24-94    Leo     PSYM_SSD_BLK::decl_txt - blank out the block number if
 *                      called from pced.
 *  03-16-94    alb     PSYM_CONST::decl_txt - report if constant is private;
 *                      PSYM_CONST::operator== - return NO if one operand is
 *                      private and the other is not.
 *  03-01-94    alski   Changed new_lcalloc to calloc.
 *  02-04-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  01/27/94    judd    Added {...} around case statements with initializers
 *                      in them (for HP compiler).
 *  11/5/93     alb     PSYM_CONST::const_txt(), changed format for printing
 *                      reals from "%f" to "%g" 
 *  07-20-93    Ken     Added ssd capability
 *  06-25-93    alb     Fixed PSYM::ascii() to work with symbols examined
 *                      in patterns, not modules
 *  01-12-93    alb     Added PSYM::ascii()
 *  03-08-92    JHP     Added psym_type_txt()
 *  01-24-92    Ken     Added PSYM_SPG_BLK type symbols
 *  12-16-91    JHP     Changed f_strm to strm
 *  10-29-91    JHP     Changed label dump to use pattern table from prog_info. 
 *                      Added support for pattern name symbols
 *  09-23-91    JHP     Added make_cadence_sym() to create a cadence symbol 
 *                      from a pattern symbol
 *  09-08-91    EYM     Added PSYM_LABEL::object_file_entry()
 *  08-30-91    JHP     changed MOD_BUFF to PMOD_BUFF
 *  07-16-91    JHP     changed find_decl() to only look in the normal 
 *                       symbol table for the decl, not in the import table 
 *                      Added find_import_decl() to look for imported symbols 
 *                      Added const_txt() method, changed print() to call it
 *  07-01-91    EYM     Added operator==(PSYM_CONST &pconst)
 *  06-30-91    JHP     Made changes to support new class member pinfo (pinfo 
 *                       points to the pat_info that contains the decl. 
 *                      Added support for modules
 *  06-18-91    EYM     Added PSYM_CONST::operator=(const PSYM_CONST & val)
 *  06-16-91    EYM     Added print() method for PSYM_CONST.
 *  06-11-91    Ken     Added PSYM::print
 *  31-May-91   JHP     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 

#include "include/psym.hxx"
#include "include/psym_dsp.hxx"
#include "include/pat_info.hxx"
#include "include/pat_buff.hxx"
#include "include/pmod_buff.hxx"
#include "include/heap.h"

IMPORT (main) BOOL  cmf_test;

/*-h-   CONSTRUCTOR PSYM_CONST::PSYM_CONST (pconst, decl) 
 * 
 *      const PSYM_CONST    &pconst     - constant to use as initializer 
 *      DECL                *decl       - declaration that includes this 
 *                                        constant (NULL if not included in 
 *                                        declaration)
 * 
 *      copies the contents of pconst to this 
 */ 
 
CONSTRUCTOR PSYM_CONST::PSYM_CONST (const PSYM_CONST &pconst, DECL *decl) 
    : PSYM_DATA (decl) 
{ 
    con_type = pconst.con_type; 

    switch (con_type) 
        { 
        case INT_TYPE: 
            int_data = pconst.int_data; 
            break; 
 
        case REAL_TYPE: 
            real_data = pconst.real_data; 
            break; 
 
        case SET_TYPE: 
            set_data = pconst.set_data; 
            break; 
 
        case LIST_TYPE: 
            list_data = pconst.list_data; 
            break; 
 
        case NO_TYPE: 
        default: 
            break; 
        } 
 
}            

/*-h-   TEXT *PSYM::decl_txt() 
 * 
 *      Returns a short (one line) textual descripton of the declaration 
 */

TEXT *PSYM::decl_txt() 
{ 
    static TEXT dtxt[100];

    if (flags & DECL_DEFINED) 
        return (val->decl_txt ()); 
    else /* not defined */ 
        { 
        sprintf (dtxt, "symbol %s", DECL::decl_txt());
        return (dtxt); 
        } 
 
} 

/*-h-   TEXT *PSYM::ascii()
 *
 *  Returns a description of the declaration suitable for a response to a 
 *  mouse click on a symbol in a pattern.
 */

TEXT *PSYM::ascii()
    { 
    PSYM *psym = NULL;
    PAT_INFO *mbuf;
    PRIVATE TEXT txt[2048]; 
    STS sts;

    *txt = '\0';
 
    if (flags & DECL_DEFINED && val)
        strcpy (txt, val->decl_txt());
    else 
        { 
        mbuf = pat_info();
        if (!mbuf)
            return txt;

        psym = mbuf->lookup_sym (name(), sts);
        if (!sts.ok())
            return txt;

        if (psym->defined() && psym->val)
            strcpy (txt, psym->val->decl_txt());

        } // else
        return txt;
    } 


/*-h-   DECL *PSYM::find_decl (PAT_INFO *pc_info) 
 * 
 *      PAT_INFO        *pc_info        - pattern (or module) in which to look 
 *                                        for decl 
 * 
 *      find_decl looks for a symbol with the same name as this one in the 
 *      specified pattern (or module).  It returns the symbol if it finds it,  
 *      or NULL if it can't  
 */ 
 
DECL *PSYM::find_decl (PAT_INFO *pc_info_arg) 
{ 
    return (pc_info_arg->find_sym (name())); 
}

/*-h-   DECL *PSYM::find_import_decl (PMOD_BUFF *mbuff)
 * 
 *      PMOD_BUFF        *mbuff          - module in which to look for decl 
 * 
 *      find_decl looks for a symbol with the same name as this one in the 
 *      specified modules' import table. It returns a pointer to the symbol 
 *      or NULL if it can't find it.
 */ 
 
DECL *PSYM::find_import_decl (PMOD_BUFF *mbuff)
{ 
    return (mbuff->lookup_import_sym (name()));
}

/*-h-   TEXT *PSYM_CONST::decl_txt()
 * 
 *      Returns a short (one line) textual description of the pattern symbol 
 *      constant 
 */

TEXT *PSYM_CONST::decl_txt () 
{ 
    static TEXT dtxt[1124]; 
 
    if (decl)
        {
        if (psym_private())
            sprintf (dtxt, "private constant %s = %s %s", decl->name(), 
                            const_txt(), decl->flag_txt());
        else
            sprintf (dtxt, "constant %s = %s %s", decl->name(), 
                            const_txt(), decl->flag_txt());
        }

    else
        {
        if (psym_private())
            sprintf (dtxt, "private constant = %s", const_txt());
        else
            sprintf (dtxt, "constant = %s", const_txt());
        }
    return (dtxt); 
}
 
/*-h-   TEXT *PSYM_LABEL::decl_txt ()
 *
 *      returns a short (one line) textual description of the label 
 */ 
 
TEXT *PSYM_LABEL::decl_txt () 
{ 
    static TEXT dtxt[100]; 
    TEXT        lab_typ[20]; 
 
    switch (lab_type) 
        { 
        case NO_LTYPE: 
            sprintf (lab_typ, "no label type"); 
            break; 
 
        case CPM_LTYPE: 
            sprintf (lab_typ, "cpm label"); 
            break; 
 
        case DPM_LTYPE: 
            sprintf (lab_typ, "dpm label"); 
            break; 
 
        case CYCLE_LTYPE: 
            sprintf (lab_typ, "dpm cycle label"); 
            break; 
 
        case SPGS_LTYPE: 
            sprintf (lab_typ, "spgs label"); 
            break; 
 
        case SPGR_LTYPE: 
            sprintf (lab_typ, "spgr label"); 
            break; 
 
        case SSD_LTYPE: 
            sprintf (lab_typ, "ssd label"); 
            break; 
 
        default: 
            sprintf (lab_typ, "invalid label type"); 
            break; 
        } 
 
    if (decl)
        sprintf (dtxt, "%s %s (index %d in pat %s) %s", lab_typ, decl->name(),  
                 label_index, prog_info->ptbl()[pat_num]->name(), decl->flag_txt()); 
    else 
        sprintf (dtxt, "%s,  index %d in pat %s", lab_typ, label_index, 
                 prog_info->ptbl()[pat_num]->name());
    return (dtxt); 
} 
 
/*-h-   VOID PSYM::undecl() 
 * 
 *      removes any data and side effects associated with the declaration. 
 *      This is accomplished by deleting the PSYM_DATA member
 */ 
 
VOID PSYM::undecl() 
{ 
    delete (val); 
    val = NULL; 
} 
 
/*-h-   DESTRUCTOR PSYM_LABEL::~PSYM_LABEL() 
 * 
 *      Destructor for labels.  Frees up the label index for future use.  Only 
 *      needs to free the label if this is actually contained in a pattern 
 *      declaration (ie, no need to free if in a module (only exports are in 
 *      modules) or if it is not in a symbol table at all).
 */ 
 
DESTRUCTOR PSYM_LABEL::~PSYM_LABEL() 
{ 
    if (decl && !decl->pat_info()->is_module())
        decl->pat_info()->free_label (label_index); 
} 
 
/*-h-   VOID PSYM::print (STRM &strm, STS &sts)
 *
 *      Prints a description of the symbol
 */ 
 
VOID PSYM::print (STRM &strm, STS &sts)
    { 
    PSYM_DSP    *dsp;

    strm.printf("Symbol %s ", sym_name);
    switch (val->psym_type()) 
        { 
        case DSP_PTYPE: 
            strm.printf ("is a DSP Macro.\n");
            dsp = (PSYM_DSP *)val;
            dsp->print(strm, sts);
            break; 
 
        case CONST_PTYPE: 
            strm.printf ("is a constant of value %s.\n", val->decl_txt());
            break; 
 
        case LABEL_PTYPE: 
        case PAT_PTYPE:
#ifdef SPG_IMPLEMENTED
        case SPG_PTYPE:
#endif
        case SSD_PTYPE:
            strm.printf ("is a %s.\n", val->decl_txt());
            break; 
 
        default: 
            strm.printf ("is an invalid symbol type\n");
            break; 
        } 
 
    } 
/*-h- VOID PSYM_CONST::print(STRM &strm)
 *
 *     STRM    & strm  -  stream file for printing
 *
 *     Print method of PSYM_CONST class;
 *     prints out constants' value.
*/                                                           
VOID PSYM_CONST::print(STRM &strm)
    {
    strm.printf ("%s", const_txt());
    }

/*-h-   TEXT *PSYM_CONST::const_txt ()
 *
 *      Returns a textual description of the constant
 */                                                           

TEXT *PSYM_CONST::const_txt ()
{
    PRIVATE TEXT    buff[1024];
    LCOUNT          index;
    WORD            first;
    TEXT            sbuff[100];
    LCOUNT          ival;
    DOUBLE          dval;
    STS             sts;    
    switch(type())
        {
        case INT_TYPE:
            ival = int_val(sts);
            if (!sts.ok())
                strcpy (buff, sts.msg ());
            else
                sprintf (buff, "%ld", ival); 
            break;

        case REAL_TYPE:            
            dval = real_val(sts);
            if (!sts.ok())
                strcpy (buff, sts.msg ());
            else
                sprintf (buff, "%g", dval);
            break;

        case SET_TYPE:
            {
            KSET &kset = set_val(sts);
            if (!sts.ok())
                strcpy (buff, sts.msg());
            else
                {
                
                strcpy (buff, "[");
                for (index = 0, first = 0; (index = kset.next_one( (WORD) index) );
                     first = 1 )
                    {       
                    if(first != 0)
                    strcat (buff, ",");
                    sprintf (sbuff, "%d", (int)index); 
                    if (strlen (buff) > 1000) 
                        { 
                        strcat (buff, "..."); 
                        break; 
                        } 
                    strcat (buff, sbuff); 
                    } 
                strcat (buff, "]");
                }
            }
            
            break;

        case LIST_TYPE:
            {
            WORD_LIST &wlist = list_val(sts);
            if (!sts.ok())
                strcpy (buff, sts.msg());
            else
                {
                strcpy (buff, "<:");                
                for (index = 0; index < wlist.len(); index++)
                    {                                 
                    if(index != 0)
                    strcat (buff, ",");
                    sprintf (sbuff, "%d", wlist[index]);
                    if (strlen (buff) > 1000) 
                        { 
                        strcat (buff, "..."); 
                        break; 
                        } 
                    strcat (buff, sbuff); 
                    }
                strcat (buff, ":>");
                }          
            }
            break;
            
        case NO_TYPE:
            sprintf (buff, "NO_TYPE");            
            break;

        default:
            sprintf (buff, "Unknown type %d", type());
            break;
        } //end of switch
 
    return (buff);

}

/*-h- VOID PSYM_CONST::operator=(const PSYM_CONST & val)
 *
 *  PSYM_CONST & val  - operand to be assigned
 *  
 */
VOID PSYM_CONST::operator=(const PSYM_CONST & val)
    {
    con_type = val.con_type;
    switch(con_type)
        {
        case INT_TYPE:
            int_data = val.int_data;
            break;
        case REAL_TYPE:
            real_data = val.real_data;
            break;
        case SET_TYPE:
            set_data.operator=(val.set_data);
            break;
        case LIST_TYPE:
            list_data.operator=(val.list_data);
            break;
        case NO_TYPE:
            con_type = NO_TYPE;
            break;
        }
    }

/*-h- BOOL PSYM_CONST::operator==(const PSYM_CONST &pconst)
 *
 *   PSYM_CONST &pconst  - PSYM_CONST to compare with
 *
 *   Returns YES if this constant is equal to pconst.
 *   Returns NO otherwise.
 */
BOOL PSYM_CONST::operator==(const PSYM_CONST &pconst)
    {
    // check types
    if(con_type != pconst.con_type)
        return(NO);  

    // the cast in the next statement is because otherwise the 6.9 compiler warns:                   
    // "non-const member function PSYM_DATA::psym_private() called for const object (anachronism)"
    // let's hope this works with other compilers
    if (psym_private() != ((PSYM_CONST &)pconst).psym_private())
        return NO;
    
    // check data
    switch(con_type)
        {
        case INT_TYPE:
            if(int_data != pconst.int_data)
                return(NO);
            break;
        case REAL_TYPE:
            if(real_data != pconst.real_data)
                return(NO);
            break;
        case SET_TYPE:
            if( !(set_data == pconst.set_data))
                return(NO);
            break;
        case LIST_TYPE:
            if(!(list_data == pconst.list_data))
            return(NO);
            break;
        case NO_TYPE:        
            return(NO);
        }              
    return(YES);
    }

/*-h- BOOL PSYM_LABEL::operator==(const PSYM_LABEL &plabel)
 *
 *   PSYM_LABEL &pconst  - PSYM_LABEL to compare with
 *
 *   Returns YES if this label is equal to plabel.
 *   Returns NO otherwise.
 *   
 *   NOT IMPLEMENTED
 */
BOOL PSYM_LABEL::operator==(const PSYM_LABEL & /*plabel*/)
    {
    return(NO);
    } 
 
/*-h-   VOID PSYM::make_cadence_sym (SYMBOL *csym) 
 * 
 *      SYMBOL      *csym       - cadence symbol to fill up 
 * 
 *      fills in csym according to the current symbol. 
 */ 
 
VOID PSYM::make_cadence_sym (SYMBOL *csym) 
{ 
  /*fill in the generic symbol info*/ 
    csym->flags &= ~(ST_EXTERNAL | ST_IMPORTED | ST_RESOLVED);
    csym->active_decl = NULL; 
    csym->active_id_decl = NULL; 

  /*fill in the symbol type specific information*/ 
    val->make_cadence_sym (csym); 
}

/*-h-   VOID PSYM_LABEL::make_cadence_sym (SYMBOL *csym) 
 * 
 *      SYMBOL      *csym       - symbol to fill with label definition 
 * 
 *      Sets csym to describe this label 
 */ 
 
VOID PSYM_LABEL::make_cadence_sym (SYMBOL *csym) 
{ 
    LABEL   *label; 
 
  /*create the label information*/
    label = (LABEL *) calloc (1, sizeof (LABEL)); 
    label->label_sym = csym; 
    label->cpm = (lab_type == CPM_LTYPE);
    label->pattern_number = pat_num; 
    label->label_number = label_index;

    csym->label = label; 
    csym->sym_class = SC_CONST; 
// BOBG: Comment out so code will compile
    //csym->flags |= ST_LABEL | ST_DEFINED;   
    //csym->typ.base_typ = ST_LABEL_CONST; 
    csym->typ.dim = NULL; 
    csym->con_typ = (LEX_VAL) L_ICON; 
    csym->value.vals.val = (label->pattern_number << 16) | label->label_number;    
} 
 
/*-h-   VOID PSYM_CONST::make_cadence_sym (SYMBOL *csym) 
 * 
 *      SYMBOL      *csym       - symbol to fill with constant definition 
 * 
 *      sets csym to describe this constant 
 */ 
 
VOID PSYM_CONST::make_cadence_sym (SYMBOL *csym) 
{ 
    INT     i;

    csym->sym_class = SC_CONST; 
    csym->flags |= ST_DEFINED; 
 
    switch (con_type) 
        { 
        case INT_TYPE:    
            csym->typ.base_typ = ST_INT;
            csym->typ.dim = NULL;            
            csym->con_typ = L_ICON;  
            csym->value.vals.val = int_data; 
            break;

        case REAL_TYPE: 
            csym->typ.base_typ = ST_REAL;
            csym->typ.dim = NULL;            
            csym->con_typ = L_FCON;  
            csym->value.vals.dn = real_data; 
            break;

        case SET_TYPE: 
            {
            csym->typ.base_typ = ST_SET;
            csym->typ.dim = NULL; 
            csym->con_typ = X_SETCON; 

            // 
            // copy a kset into a cadence set.  Both sets point to the last 
            // word in the set with their setpointers and number the bits 
            // from 0 to N starting at the largest address (far right) 
            // 
            // It would be better if this code didn't depend on the internal 
            // representation of KSET, but this is a lot faster than processing 
            // the set bit by bit. 
            //
            T_SET *set = &(csym->value.vals.set);
            INT wsize = (set_data.size() + 15)/16;
            set->extend = NO; 
            set->setlen = set_data.size();
            set->setptr = (WORD *) calloc (1, wsize * sizeof (WORD)); 
            for (i = 0; i < wsize; i++) 
                set->setptr[wsize - (i + 1)] = set_data.values (i); 
            break; 
            }

        case LIST_TYPE: 
            {
            csym->typ.base_typ = ST_LIST; 
            csym->typ.dim = NULL; 
            csym->con_typ = X_LISTCON;
             
          //copy word list into a cadence list
            LIST *list = &(csym->value.vals.list); 
            list->list_len = (WORD) list_data.len(); 
            list->listptr = (WORD *) calloc (1, (WORD) (list_data.len()  
                                                     * sizeof (WORD))); 
            for (i = 0; i < list_data.len(); i++) 
                list->listptr[i] = list_data[i]; 
            break; 
            }

        case NO_TYPE: 
        default: 
            crash (STS_ERROR, "Unexpected constant type %d in PSYM_CONST::make_cadence_sym\n", 
                   con_type); 
            break;
        }  
 
}


/*-h-   VOID PSYM::used_as_non_label ()
 * 
 *      Determines if the symbol is used by a statement as a non-label type
 *      that would cause a recursion on its usage.
 */
BOOL PSYM::used_as_non_label ()
    {
    INT i;

    for (i=0; i < use_list.len(); i++)
        {
        switch (use_list[i]->stype())
            {
            case DEF_FMT_STMT:
            case DEF_HDR_STMT:
            case DEF_CHAN_STMT:
            case DEF_VMS20_FCT:
            case DEF_VMS20_BLK:
            case DEF_VMS8_FCT:
            case DEF_VMS8_BLK:
            case DEF_SPGR_BLK:
            case DEF_SPGS_BLK:
            case USE_DP_STMT:
            case USE_DSP_FCT:
            case DEF_SSD_RATE_STMT:
                return (YES);
            default:
                break;
            }
        }

    return (NO);
    }


/*-h- LCOUNT PSYM_LABEL::object_file_entry (STRM & obj, STS &sts)
 *
 *  STRM       & obj      - file to write into
 *  STS        & sts      - returned status
 *  
 *  Writes label entry into stream file 'obj'.
 *  Returns the number of bytes written
 */
LCOUNT PSYM_LABEL::object_file_entry (STRM & obj, STS &sts)
    {
    obj.write(&lab_type, sizeof(LBL_OBJ_ENTRY) , sts);
    if(!sts.ok())
        return(0);

    return(sizeof(LBL_OBJ_ENTRY));
    } 
 
/*-h-   TEXT *PSYM_PNAME::decl_txt()
 * 
 *      Returns a short (one line) textual description of the pattern name  
 *      symbol.
 */

TEXT *PSYM_PNAME::decl_txt () 
{ 
    static TEXT dtxt[256]; 
    TEXT        pnum_buff[20]; 
 
    if (cmf_test) 
        strcpy (pnum_buff, "**"); 
    else 
        sprintf (pnum_buff, "%d", pnum);
 
    if (decl)
        sprintf (dtxt, "pattern name %s (#%s) %s", decl->name(), pnum_buff, decl->flag_txt()); 
    else 
        sprintf (dtxt, "pattern number %s", pnum_buff); 

    return (dtxt); 
}
 
/*-h-   VOID PSYM_PNAME::make_cadence_sym (SYMBOL *csym) 
 * 
 *      SYMBOL      *csym       - symbol to fill with pattern name definition 
 * 
 *      Sets csym to describe this pattern name 
 */ 
 
VOID PSYM_PNAME::make_cadence_sym (SYMBOL *csym) 
{ 
    //csym->sym_class = SC_PATTERN; 
    csym->flags |= ST_DEFINED;   
    csym->typ.base_typ = 0; 
    csym->typ.dim = NULL; 
    csym->con_typ = (LEX_VAL) L_ICON;  
    csym->offset = 0;
    csym->value.vals.val = pnum; 
} 

#ifdef SPG_IMPLEMENTED
/*-h-   VOID PSYM_SPG_BLK::make_cadence_sym (SYMBOL *csym) 
 * 
 *      SYMBOL      *csym       - symbol to fill with pattern name definition 
 * 
 *      Sets csym to describe this pattern name 
 */ 
 
VOID PSYM_SPG_BLK::make_cadence_sym (SYMBOL *csym) 
{ 
    //csym->value.vals.psym_spg_blk = (PSYM_SPG_BLK *)this;
    csym->sym_class = SC_CONST; 
    csym->typ.base_typ = ST_SPG_BLOCK; 

    csym->typ.dim = NULL; 
    csym->flags |= ST_DEFINED; 
} 
#endif


#ifdef SPG_IMPLEMENTED
/*-h-   TEXT *PSYM_SPG_BLK::decl_txt()
 * 
 *      Returns a short (one line) textual description of the spg block
 *      symbol.
 */

TEXT *PSYM_SPG_BLK::decl_txt () 
{ 
    static TEXT dtxt[256]; 
    TEXT        spg_typ[20]; 
 
    if (ucode_data->ucode == SPGS_UCODE_TYP) 
        strcpy (spg_typ, " spgs"); 
    else 
        strcpy (spg_typ, "spgr"); 
 
    sprintf (dtxt, "%s output block #%d [%d]", spg_typ, b_idx, dim);


    return (dtxt); 
}

/*-h-   VOID PSYM_SPG_BLK::inc_use()
 * 
 *      Increments the use count of the spg block referenced by the symbol
 */

VOID PSYM_SPG_BLK::inc_use () 
    { 
    if (ucode_data->ucode == SPGS_UCODE_TYP)
        pc_info->inc_spgs_use(ucode_data->dev_num, b_idx);
    else   
        pc_info->inc_spgr_use(ucode_data->dev_num, b_idx);
    }

/*-h-   VOID PSYM_SPG_BLK::decc_use()
 * 
 *      Deccrements the use count of the spg block referenced by the symbol
 */

VOID PSYM_SPG_BLK::dec_use () 
    { 
    if (ucode_data->ucode == SPGS_UCODE_TYP)
        pc_info->dec_spgs_use(ucode_data->dev_num, b_idx);
    else   
        pc_info->dec_spgr_use(ucode_data->dev_num, b_idx);
    }
#endif

/*-h-   const char *psym_type_txt (PSYM_TYPE typ) 
 * 
 *      PSYM_TYPE       typ     - pattern symbol type whose text is desired 
 * 
 *      returns a textual description of the specified pattern symbol type 
 */ 
 
const char *psym_type_txt (PSYM_TYPE typ) 
{ 
    PRIVATE TEXT    buff[50]; 

    switch (typ) 
        { 
        case CONST_PTYPE:       return ("constant"); 
        case LABEL_PTYPE:       return ("label"); 
        case DSP_PTYPE:         return ("dsp function/block definition"); 
        case PAT_PTYPE:         return ("pattern name"); 
#ifdef SPG_IMPLEMENTED
        case SPG_PTYPE:         return ("spg block"); 
#endif
        case SSD_PTYPE:         return ("ssd learn block"); 
        default: 
            sprintf (buff, "unknown pattern symbol type %d", typ); 
            return (buff);
        } 
 
} 
 
/*-h-   VOID PSYM_SSD_BLK::make_cadence_sym (SYMBOL *csym) 
 * 
 *      SYMBOL      *csym       - symbol to fill with ssd learn block definition 
 * 
 *      Sets csym to describe this symbol name 
 */ 
 
VOID PSYM_SSD_BLK::make_cadence_sym (SYMBOL *csym) 
{ 
    //csym->value.vals.psym_ssd_blk = (PSYM_SSD_BLK *)this;
    csym->sym_class = SC_CONST; 
    //csym->typ.base_typ = ST_SSD_BLOCK; 
    csym->typ.dim = NULL; 
    csym->flags |= ST_DEFINED; 
} 


/*-h-   TEXT *PSYM_SSD_BLK::decl_txt()
 * 
 *      Returns a short (one line) textual description of the ssd learn block
 */

TEXT *PSYM_SSD_BLK::decl_txt () 
{ 
    static TEXT dtxt[256]; 
    
    if (cmf_test)
        sprintf (dtxt, "ssd learn block ### [%d]", dim);
    else
        sprintf (dtxt, "ssd learn block #%d [%d]", b_idx, dim);
        
    return (dtxt); 
}

/*-h- DOUBLE PSYM_CONST::real_int_val(STS &sts)
 *   
 *    Real_int_val returns either the real or the integer value of the 
 *    PSYM_CONST depending on which is requested, as a double.
 */
DOUBLE PSYM_CONST:: real_int_val (STS &sts)
    {
    if (con_type == REAL_TYPE)
        return (real_data);
    else if (con_type == INT_TYPE)
        return (int_data);
    else
        sts.error (STS_ERROR, "%s constant accessed as real or integer",
                   con_type_name());
    return (int_data);
    }

