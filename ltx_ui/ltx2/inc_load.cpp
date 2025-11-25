/* 
 *  inc_load.cxx  --  incremental load routines 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  03-15-94    alb     Added support for private and end_private statements 
 *  02-10-94    alski   Added compare (VOID *, WORD), used to be inlined.
 *  07-20-93    Ken     Added ssd capability
 *  09-Mar-92   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
 
#include "include/inc_load.hxx" 
#include "include/pat_stmt.hxx" 

/*-h-   INT INC_LOAD_INFO::compare (VOID *, WORD) 
 * 
 *     Always returns -1.
 */ 
 
INT INC_LOAD_INFO::compare (VOID *, WORD) 
{
	return (-1);
}
 
 
/*-h-   INT INC_LOAD_INFO::compare (const LL_ENTRY *entry) 
 * 
 *      const LL_ENTRY      *entry      - entry to compare against.  Must  
 *                                        actually be a pointer to INC_LOAD_INFO
 * 
 *      Compares this to entry.  Returns 0 if they are the same, 1 if they are 
 *      different.  Two entries are the same if they refer to the same pattern 
 *      stmt
 */ 
 
INT INC_LOAD_INFO::compare (const LL_ENTRY *entry) 
{ 
    INC_LOAD_INFO   *e = (INC_LOAD_INFO *)entry; 
 
    if (e->stmt == stmt) 
        return (0); 
    else 
        return (1); 
} 
 
/*-h-   VOID INC_LOAD::recompile (PAT_STMT *s) 
 * 
 *      PAT_STMT        *s      - statement that is being changed 
 * 
 *      recompile() should be called when the corresponding statement is 
 *      going to be recompiled.  This can occur because of side effects or 
 *      because of changes to the text of the statement.  It should be called 
 *      before the existing statement is changed. 
 */ 
 
BOOL INC_LOAD::recompile (PAT_STMT *s) 
{ 
  //note that the pattern has been modified
    pat_mod = YES;
  
  //if the rules of incremental load have already been violated, do nothing 
    if (!inc_load_ok) 
        return (NO);
 
  //turn off incremental loading if this type of stmt can't be recompiled 
    if (!recompile_ok (s->stype())) 
        { 
        inc_load_off ();
        return (NO); 
        }
    
  //keep track of how many vectors have been modified 
    if (!s->mod())
        {
        if (s->stype() == CPM_VECTOR_STMT) 
            { 
            s->flags |= STMT_MOD; 
            cpm_mod_vects++; 
            } 
        else if (s->stype() == DPM_VECTOR_STMT) 
            { 
            s->flags |= STMT_MOD; 
            dpm_mod_vects++; 
            } 
        }        
    return(YES);
} 
 
/*-h-   VOID INC_LOAD::add_stmt (PAT_STMT *s) 
 * 
 *      PAT_STMT        *s      - new statement (after compilation) 
 * 
 *      add_stmt() should be called when a statement is added to a pattern 
 */ 
 
VOID INC_LOAD::add_stmt (PAT_STMT *s) 
{ 
  //note that the pattern has been modified
    pat_mod = YES;
  
    if (!add_ok (s->stype())) 
        inc_load_off(); 
}        
 
/*-h-   VOID INC_LOAD::del_stmt (PAT_STMT *s) 
 * 
 *      PAT_STMT        *s      - deleted statement (before deletion)
 * 
 *      del_stmt() should be called when a statement is deleted from a pattern 
 */ 
 
VOID INC_LOAD::del_stmt (PAT_STMT *s) 
{ 
  //note that the pattern has been modified
    pat_mod = YES;
  
    if (!del_ok (s->stype())) 
        inc_load_off(); 
}        
 
/*-h-   VOID INC_LOAD::mod_stmt (PAT_STYPE orig_type, PAT_STMT *s) 
 * 
 *      PAT_STYPE       orig_type       - original stmt type (before mod) 
 *      PAT_STMT        *s              - modified stmt (after compile) 
 * 
 *      mod_stmt() should be called when a statement is modified.   
 */ 
 
VOID INC_LOAD::mod_stmt (PAT_STYPE orig_type, PAT_STMT *s) 
{ 
  //note that the pattern has been modified
    pat_mod = YES;
  
    if (orig_type == s->stype()) 
        recompile (s); 
    else /* stmt type changed */ 
        {        
        if (!del_ok (orig_type) || !add_ok (s->stype()))
            inc_load_off();
        } 
 
} 

/*-h-   VOID INC_LOAD::inc_load_off () 
 * 
 *      turns off incremental loading.  The STMT_MOD flag in each modified 
 *      vector must be turned off elsewhere (normally when the pattern is 
 *      next loaded)
 */ 
 
VOID INC_LOAD::inc_load_off() 
{ 
    inc_load_ok = NO;
    cpm_mod_vects = dpm_mod_vects = 0;
}  

/*-h-   BOOL INC_LOAD::recompile_ok (PAT_STYPE stype) 
 * 
 *      PAT_STYPE       stype       - statement type to determine if  
 *                                    recompilation violates the incremental 
 *                                    load rules 
 * 
 *      recompile_ok() returns YES if recompilation of this type of line  
 *      allows incremental loading, NO if it does not 
 */ 
 
BOOL INC_LOAD::recompile_ok (PAT_STYPE stype) 
{ 
    switch (stype) 
        { 
        case DEF_HDR_STMT:             
        case DEF_SSD_RATE_STMT:             
            return (NO);

        case NO_STMT:              
        case USE_DSP_FCT:              
        case DEF_VMS20_FCT:            
        case DEF_VMS20_BLK:            
        case DEF_VMS8_FCT:             
        case DEF_VMS8_BLK:             
        case DEF_SPGR_BLK:             
        case DEF_SPGS_BLK:             
        case CONST_STMT:           
        case BEGIN_CONST_STMT:         
        case END_CONST_STMT: 
        case BEGIN_PRIVATE_STMT:
        case END_PRIVATE_STMT:           
        case USE_STMT:                 
        case DEF_FMT_STMT:             
        case DEF_CHAN_STMT:            
        case PAT_MOD_STMT:             
        case USE_DP_STMT:              
        case DP_EXPORT_STMT:           
        case PAT_START_STMT:           
        case PAT_END_STMT:             
        case CPM_START_STMT:           
        case CPM_END_STMT:             
        case DPM_START_STMT:           
        case DPM_END_STMT:             
        case CPM_VECTOR_STMT:          
        case DPM_VECTOR_STMT:          
        case NEW_MODULE_SCOPE:         
        case NULL_STMT:                
        case PAT_SCOPE_STMT:           
        case DEF_SSD_BLK_STMT:           
        default: 
            return (YES); 
        } 
 
} 
 
/*-h-   BOOL INC_LOAD::add_ok (PAT_STYPE stype) 
 * 
 *      PAT_STYPE       stype       - statement type to determine if  
 *                                    adding the stmt violates the incremental 
 *                                    load rules 
 * 
 *      add_ok() returns YES if adding a stmt of this type allows incremental  
 *      loading, NO if it does not 
 */ 
 
BOOL INC_LOAD::add_ok (PAT_STYPE stype) 
{ 
    switch (stype) 
        { 
        case CPM_START_STMT:           
        case CPM_END_STMT:             
        case DPM_START_STMT:           
        case DPM_END_STMT:             
        case CPM_VECTOR_STMT:          
        case DPM_VECTOR_STMT:          
        case DEF_HDR_STMT:             
        case DEF_SSD_RATE_STMT:             
            return (NO);

        case NO_STMT:              
        case USE_DSP_FCT:              
        case DEF_VMS20_FCT:            
        case DEF_VMS20_BLK:            
        case DEF_VMS8_FCT:             
        case DEF_VMS8_BLK:             
        case DEF_SPGR_BLK:             
        case DEF_SPGS_BLK:             
        case CONST_STMT:           
        case BEGIN_CONST_STMT:         
        case END_CONST_STMT:  
        case BEGIN_PRIVATE_STMT:
        case END_PRIVATE_STMT:          
        case USE_STMT:                 
        case DEF_FMT_STMT:             
        case DEF_CHAN_STMT:            
        case PAT_MOD_STMT:             
        case USE_DP_STMT:              
        case DP_EXPORT_STMT:           
        case PAT_START_STMT:           
        case PAT_END_STMT:             
        case NEW_MODULE_SCOPE:         
        case NULL_STMT:                
        case PAT_SCOPE_STMT:           
        case DEF_SSD_BLK_STMT:           
        default: 
            return (YES); 
        } 
 
} 
 
/*-h-   BOOL INC_LOAD::del_ok (PAT_STYPE stype) 
 * 
 *      PAT_STYPE       stype       - statement type to determine if  
 *                                    deleting the stmt violates the incremental 
 *                                    load rules 
 * 
 *      del_ok() returns YES if deleting a stmt of this type allows incremental  
 *      loading, NO if it does not 
 */ 
 
BOOL INC_LOAD::del_ok (PAT_STYPE stype) 
{ 
    switch (stype) 
        { 
        case CPM_START_STMT:           
        case CPM_END_STMT:             
        case DPM_START_STMT:           
        case DPM_END_STMT:             
        case CPM_VECTOR_STMT:          
        case DPM_VECTOR_STMT:          
        case DEF_HDR_STMT:             
        case DEF_SSD_RATE_STMT:             
            return (NO);

        case NO_STMT:              
        case USE_DSP_FCT:              
        case DEF_VMS20_FCT:            
        case DEF_VMS20_BLK:            
        case DEF_VMS8_FCT:             
        case DEF_VMS8_BLK:             
        case DEF_SPGR_BLK:             
        case DEF_SPGS_BLK:             
        case CONST_STMT:           
        case BEGIN_CONST_STMT:         
        case END_CONST_STMT: 
        case BEGIN_PRIVATE_STMT:
        case END_PRIVATE_STMT:          
        case USE_STMT:                 
        case DEF_FMT_STMT:             
        case DEF_CHAN_STMT:            
        case PAT_MOD_STMT:             
        case USE_DP_STMT:              
        case DP_EXPORT_STMT:           
        case PAT_START_STMT:           
        case PAT_END_STMT:             
        case NEW_MODULE_SCOPE:         
        case NULL_STMT:                
        case PAT_SCOPE_STMT:           
        case DEF_SSD_BLK_STMT:           
        default: 
            return (YES); 
        } 
 
}
