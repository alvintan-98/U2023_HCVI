/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1996, LTX Corporation
 *
 *  dp_clk_inv_structs.h -- Structures and associated macros used for dp master clock
 *                         inventory.
 *
 *  Revision:    
 *
 *      97-06-04    rtp     HSDP Added defines for mc_cif to be a variation of 1627 or of a 2523
 *      96-08-14    jec     Added declaration of DP_CLK1_INV_DATA, DP_CLK2_INV_DATA,
 *                          DP_IPG1_INV_DATA, DP_IPG2_INV_DATA.
 *      96-08-08    jec     Added declaration of DP_CLOCK_INVENTORY and related macros.
 *      96-08-08    jec     Created.
 *      
 */
#ifndef DP_CLK_INV_STRUCT_H 
#define DP_CLK_INV_STRUCT_H

#ifdef _LTX_CXX
extern "C" 
    {
#endif
    


typedef struct
    {
    WORD pts1_hdw ALIGN_WORD; 
    WORD pts2_hdw ALIGN_WORD;  
    WORD mc_ctl_hdw ALIGN_WORD;  
    WORD mc_cif_hdw ALIGN_WORD;  
    WORD ipg1_hdw ALIGN_WORD;  
    WORD ipg2_hdw ALIGN_WORD;  
/* add words here for new vms's */
    } DP_CLOCK_INVENTORY;



/* This is the struct the tcif uses when creating the action packet. */
    


typedef struct
    {
    WORD opcode ALIGN_WORD;
    DP_CLOCK_INVENTORY  dp_config_clk ALIGN_WORD;
    WORD eoap ALIGN_WORD;
    } DP_CLK_INVENTORY_AP;


 
    
/* The following macros will be used to get information in and out of dp_clk_inventory */
/* The first group is for members pts1_hdw and pts2_hdw. */
#define  PTS300   BIT0 
#define  PTS310   BIT1 
#define  PTS320   BIT2
#define  PTS1000  BIT3
#define  PTS3200  BIT4
/* The second group is for members mc_ctl_hdw and mc_cif_hdw. */
#define MC_320MHZ        BIT0
#define MC_DIVIDE_7_8    BIT1
#define MC_AWS_MULT_ORG  BIT2
#define MC_AWS_MULT_EXT  BIT3
#define MC_CIF_HS        BIT4

#define MC_CNTL_HS_VAR     03
#define MC_CNTL_AWS_VAR    02
    
    /* New 2523 CIF variations */
#define MC_CIF_PLUS_VAR    00
#define MC_CIF_HS_VAR      01
    
    /* 1627 CIF variations */
#define MC_CIF_ORIG_AWS_VAR 02
#define MC_CIF_PLUS_AWS_VAR 03
#define MC_CIF_NEW_PLUS_VAR 04
#define MC_CIF_NEW_HS_VAR   05

/* The third group is for members ipg1_hdw and ipg2_hdw. */

#define IPG_DIV_BY_2     BIT0
#define IPG_HSDP_VAR       03

#define ORIGINAL_TM      BIT0
#define VMS320_TM        BIT1
#define AWS_TM           BIT2
      


typedef struct
    {
    DOUBLE mc_freq_max ALIGN_WORD; 
    DOUBLE mc_freq_min ALIGN_WORD;
    LWORD mc_freq_fault ALIGN_WORD;    /* 200Mhz, 300Mhz, 310Mhz, 320Mhz */
    WORD mc_hdw ALIGN_WORD;            /* for status page */

    WORD mc_divider_max ALIGN_WORD;
    WORD mc_divider_min ALIGN_WORD;
    LWORD mc_divider_fault ALIGN_WORD;  /* 2 choices: 2 - 6, 2 - 8 */
    } DP_CLK1_INV_DATA;





typedef struct
    {
    DOUBLE mc_freq_max ALIGN_WORD; 
    DOUBLE mc_freq_min ALIGN_WORD;
    LWORD mc_freq_fault ALIGN_WORD;    /* 200Mhz, 300Mhz, 310Mhz, 320Mhz */
    WORD mc_hdw ALIGN_WORD;            /* for status page */

    WORD mc_divider_max ALIGN_WORD;
    WORD mc_divider_min ALIGN_WORD;
    LWORD mc_divider_fault ALIGN_WORD;  /* 2 choices: 2 - 6, 2 - 8 */

    WORD *dp_divider_list ALIGN_WORD;
    LWORD dp_divider_fault ALIGN_WORD; /* 3 choices: 1, old list, new list */
    DOUBLE pts_freq_max ALIGN_WORD; 
    DOUBLE pts_freq_min ALIGN_WORD;
    LWORD pts_freq_fault ALIGN_WORD;    /* 300, 310, 320, 1000, 3200 */

    WORD *aws_div_list ALIGN_WORD;
    LWORD aws_div_fault ALIGN_WORD;  /* 2 choices: 1, new list */
    DOUBLE aws_freq_max ALIGN_WORD;
    DOUBLE aws_freq_min ALIGN_WORD;
    LWORD aws_freq_fault ALIGN_WORD;

    BOOL head_connection ALIGN_WORD;

    WORD *vms_div_list ALIGN_WORD;
    LWORD vms_div_fault ALIGN_WORD;  /* 2 choices: 1, new list */
    DOUBLE vms_freq_max ALIGN_WORD;
    DOUBLE vms_freq_min ALIGN_WORD;
    LWORD vms_freq_fault ALIGN_WORD;    /* 100 - 200Mhz for now */

    WORD tm_type ALIGN_WORD;
    } DP_CLK2_INV_DATA;





typedef struct
    {
    WORD ipg_scaler_max ALIGN_WORD;
    WORD ipg_scaler_min ALIGN_WORD;
    LWORD ipg_scaler_fault ALIGN_WORD; /* 2 choices: 3 - 65535, 2 - 65535 */
    } DP_IPG1_INV_DATA;





typedef struct
    {
    WORD ipg_scaler_max ALIGN_WORD;
    WORD ipg_scaler_min ALIGN_WORD;
    LWORD ipg_scaler_fault ALIGN_WORD;
    } DP_IPG2_INV_DATA;


  
#ifdef _LTX_CXX
    }
#endif

#endif /* DP_CLK_INV_STRUCT_H */

