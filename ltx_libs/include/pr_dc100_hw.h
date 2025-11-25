/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * pr_dc100_hw.h  --  Function prototype and external variable declarations
 * 
 *******************************************************************************
 */

#ifndef PR_DC100_HW_H
#define PR_DC100_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif
    
#ifdef NONEXISTENT
#ifdef _LTX_PROTOTYPES
    extern COUNT pr_dc100(COUNT cur_row, COUNT col);
    
#else /* not_LTX_PROTOTYPES */
    extern COUNT pr_dc100();
    
#endif  
#endif  

    extern HTTAB dc100_tab[];

#ifdef  _LTX_CXX
    }
#endif          

/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

