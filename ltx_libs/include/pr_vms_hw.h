/*  pr_vms_hw.h
 *
 *  For the print vms8 and vms20 hardware routines.
 *
 *  ../editor/pr_vms_hw.c
 *  
 *  Copyright 1992, LTX Corporation, Westwood, MA
 *
 *  Revision:   
 *  
 *      03/02/92    WENDY	Added VMS20 prototypes
 *      02/12/92    WENDY	original
 *      
 */
#ifndef PR_VMS_HW_H
#define PR_VMS_HW_H
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern COUNT       pr_dp_vms8_source (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_vms8_measure (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_vms8_control (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_vms20_source (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_vms20_measure (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_vms20_control (COUNT cur_row, COUNT col, P_LIST_LL *plst);

#else /* not_LTX_PROTOTYPES */ 
extern COUNT       pr_dp_vms8_source ();
extern COUNT       pr_dp_vms8_measure ();
extern COUNT       pr_dp_vms8_control ();
extern COUNT       pr_dp_vms20_source ();
extern COUNT       pr_dp_vms20_measure ();
extern COUNT       pr_dp_vms20_control ();

#endif  

#ifdef  _LTX_CXX
    }
#endif          

#endif

