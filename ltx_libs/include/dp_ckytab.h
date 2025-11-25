/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1988, LTX Corporation
 *
 *
 *  DP_CKYTAB.H --  Cookies for the DP, to be processed into a
 *                  dispatch routine by make_cky_switch:
 *
 *   make_cky_switch DP_ nop_opcode WORD dp_cky_dispatch \
 *       include/ltx_std.h include/cmds.h include/tc_cmds.h \
 *       include/dp_ckytab.h <include/dp_ckytab.h >dp_cky_dispatch.blt.c
 *
 *  Revision:   (MOST RECENT FIRST )
 *             94-03-02     rtp     Added commands  DP_SSD_REC_ALLOC & DP_SSD_REC_FREE
 *             93-Jun-07    Dan     Added commands DP_SSD_DRV_LOAD, DP_SSD_CMP_LOAD, &
 *                                  DP_SSD_REC_LOAD to load SSD patterns.
 *             93-May-26    JHP     Added DP_INCR_LD
 *             93-Mar-19    JHP     Added DP_ALLOC_WCM and DP_FREE_WCM    
 *             92-Feb-11    RTP     Changed TC_VMS_LOAD_CALS to TC_DP_VMS_CAL_LOAD
 *             92-Jan-26    RTP     Added DP_VMS_LOAD_CALS
 *      SKIP    11/14/91    ANSI TASK FORCE
 *             07-FEB-90    Ken     Added DP_SPGS_UCODE_LD & DP_SPGR_UCODE_LD
 *             13-DEC-89    Ken     Added DP_IMG_HDR to flag image loads
 *             02-OCT-89    SMH     Adder the VMS8 cookies.
 *             10-May-89    JTM     Added DP_DSP56000_LD, and rearranged load sequencing
 *              8-MAR-89    SMH     Fixed error of taking out DP_DPM_UCODE_LD
 *              8-MAR-89    SMH     added the multiple DSP cookies
 *             17-Nov-88    DB      define in terms of TC_ symbols
 *             02-Nov-88    JEZ     create file
 *
 *  Assumes include/cmds.h and include/tc_cmds.h
 */
#ifndef DP_CKYTAB_H 
#define DP_CKYTAB_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#define DP_IMG_HDR          (TC_DP_IMG_HDR & 0x03ff)          /* dp_img_hdr       */
#define DP_PAT_HDR          (TC_DP_PAT_HDR & 0x03ff)          /* dp_pat_hdr       */
#define DP_WCM_A_LD         (TC_DP_WCM_A_LD & 0x03ff)         /* dp_wcm_a_ld      */
#define DP_WCM_B_LD         (TC_DP_WCM_B_LD & 0x03ff)         /* dp_wcm_b_ld      */
#define DP_TEACH_LD         (TC_DP_TEACH_LD & 0x03ff)         /* dp_teach_ld      */
#define DP_CPM_UCODE_LD     (TC_DP_CPM_UCODE_LD & 0x03ff)     /* dp_cpm_ucode_ld  */
#define DP_CPM_A_LD         (TC_DP_CPM_A_LD & 0x03ff)         /* dp_cpm_a_ld      */
#define DP_CPM_B_LD         (TC_DP_CPM_B_LD & 0x03ff)         /* dp_cpm_b_ld      */
#define DP_DPM_UCODE_LD     (TC_DP_DPM_UCODE_LD & 0x03ff)     /* dp_dpm_ucode_ld  */

#define DP_SPGS_UCODE_LD    (TC_DP_SPGS_UCODE_LD & 0x03ff)     /* spgs_ucode_ld   */
#define DP_SPGR_UCODE_LD    (TC_DP_SPGR_UCODE_LD & 0x03ff)     /* spgr_ucode_ld   */
#define DP_SPGS_OBLK_LD     (TC_DP_SPGS_OBLK_LD & 0x03ff)      /* spgs_oblk_ld   */
#define DP_SPGR_OBLK_LD     (TC_DP_SPGR_OBLK_LD & 0x03ff)      /* spgr_oblk_ld   */

#define DP_VMS20_UCODE_LD   (TC_DP_VMS20_UCODE_LD & 0x03ff)   /* vms20_ucode_ld   */
#define DP_VMS20_OBLK_LD    (TC_DP_VMS20_OBLK_LD & 0x03ff)    /* vms20_oblk_ld   */
#define DP_VMS20_INPUT_LD   (TC_DP_VMS20_INPUT_LD & 0x03ff)   /* ld_v20_input     */
#define DP_VMS8_UCODE_LD    (TC_DP_VMS8_UCODE_LD & 0x03ff)    /* vms8_ucode_ld    */
#define DP_VMS8_OBLK_LD     (TC_DP_VMS8_OBLK_LD & 0x03ff)     /* vms8_oblk_ld    */
#define DP_VMS8_INPUT_LD    (TC_DP_VMS8_INPUT_LD & 0x03ff)    /* vms8_ld_input_blk */
#define DP_VMS8_MEASURE_LD  (TC_DP_VMS8_MEASURE_LD & 0x03ff)  /* vms8_measure_blk */

#define DP_DPM_A_LD         (TC_DP_DPM_A_LD & 0x03ff)         /* nop_opcode       */
#define DP_DPM_B_LD         (TC_DP_DPM_B_LD & 0x03ff)         /* nop_opcode       */
#define DP_LOAD_END         (TC_DP_LOAD_END & 0x03ff)         /* dp_pat_ld_end    */
#define DP_ABORT_PAT_LOAD   (TC_ABORT_PAT_LOAD & 0x03ff)      /* dp_abort_pat_ld  */
#define DP_DSP56000_LD      (TC_DP_DSP56000_LD & 0x03ff)      /* dsp_56k_ucode    */

#define DP_FAST_SEQ_LD      (TC_DP_FAST_SEQ_LD & 0x03ff)      /* dp_fast_seq_ld   */
#define DP_SMART_SEQ_LD     (TC_DP_SMART_SEQ_LD & 0x03ff)     /* dp_smart_seq_ld  */
#define DP_SMART_TBL_LD     (TC_DP_SMART_TBL_LD & 0x03ff)     /* dp_tbl_smart_ld  */
                                                         
#define DP_VMS_CAL_LOAD     (TC_DP_VMS_CAL_LOAD & 0x03ff)     /* dp_vms_load_cals */
                                                         
#define DP_REQUEST_MEMORY   (0xb0)                            /* dp_req_reply     */

#define DP_ALLOC_WCM        (0xb2)                            /* dp_alloc_wcm     */ 
#define DP_FREE_WCM         (0xb4)                            /* dp_free_wcm      */

#define DP_VMS20_ALLOC_IBLK (0xb6)                            /* dp_vms20_alloc_iblk */
#define DP_VMS20_ALLOC_OBLK (0xb8)                            /* dp_vms20_alloc_oblk */ 
#define DP_VMS20_FREE_IBLK  (0xba)                            /* dp_vms20_free_iblk  */
#define DP_VMS20_FREE_OBLK  (0xbc)                            /* dp_vms20_free_oblk  */ 

#define DP_VMS8_ALLOC_IBLK  (0xbe)                            /* dp_vms8_alloc_iblk  */
#define DP_VMS8_ALLOC_OBLK  (0xc0)                            /* dp_vms8_alloc_oblk  */ 
#define DP_VMS8_ALLOC_MBLK  (0xc2)                            /* dp_vms8_alloc_mblk  */ 
#define DP_VMS8_FREE_MBLK   (0xc4)                            /* dp_vms8_free_mblk   */
#define DP_VMS8_FREE_IBLK   (0xc6)                            /* dp_vms8_free_iblk   */
#define DP_VMS8_FREE_OBLK   (0xc8)                            /* dp_vms8_free_oblk   */ 

#define DP_INCR_LD          (0xca)                            /* dp_incr_ld */

#define DP_SSD_DRV_LOAD     (0xcc)                            /* dp_ssd_drive_load   */
#define DP_SSD_CMP_LOAD     (0xce)                            /* dp_ssd_compare_load */
#define DP_SSD_REC_LOAD     (0xd0)                            /* dp_ssd_record_load  */

#define DP_SSD_REC_ALLOC    (0xd2)                            /* dp_ssd_record_alloc */
#define DP_SSD_REC_FREE     (0xd4)                            /* dp_ssd_record_free  */

#ifdef _LTX_CXX
    }
#endif

#endif /* DP_CKYTAB_H  */

