/* 
 *  decl_tbl.hxx  --  table of pointers to declarations.  In a separate  
 *                    include file so that decl.hxx does not have to 
 *                    be included 
 */ 
 
#ifndef DECL_TBL_HXX 
#define DECL_TBL_HXX 
 
#include <util/ltx_trans_path.h>
#include "include/tbl.hxx" 

class DECL; 
DEFINE_TBL (DECL); 
 
#endif
