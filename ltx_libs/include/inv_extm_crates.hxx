//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// inv_extm_crates.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef INV_EXTM_CRATES_HXX
#define INV_EXTM_CRATES_HXX
#include "inv_pseudo_crates.hxx"

extern VOID inv_extm_crates (VOID **err_queue);
extern VOID init_extm_crates ( VOID  **err_queue );
extern VOID init_an_extm_crate (INV_PSEUDO_CRATE *extm_crate, VOID  **err_queue );
extern VOID inventory_extm_hw ( VOID **err_queue );
extern VOID extm_send_user_config( VOID **err_queue );

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

