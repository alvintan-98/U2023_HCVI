/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1989, LTX Corporation
 *
 *  DP_CLK.H -- generic defines for the Master Clock driver
 *           
 *  Assumes:
 *      "include/tm_util.h"
 *      "include/dp_clk_registers.h"
 *
 *  Revision:    
 *  
 *      96-04-09    rtp     HSDP: Added constants for new mster clock frequency limits.
 *      96-09-18    jec     HSDP: Added constants for new mster clock frequency limits.
 *      09/16/92    SKIP    Added MAX_FTICK_BKPTS constant for dp high
 *                          accuracy.
 *      11/14/91    SKIP    ANSI TASK FORCE
 *      09/22/91    SKIP    Changed all references to clk_regs to pointer instead of
 *                          structure referneces.
 *      09/08/90    Skip    fixed bug in SET_CLK_PTS2_TEN_EN macro
 *      10/27/89    DST     Changed PTS?_DIVIDER macros to IPG?_DIVIDERS
 *      10/11/89    DST     Fixed SET_TRACK_EN macros
 *      10/03/89    DST     Changed SET_TRACK_EN to EN_PRI & EN_SEC macros
 *      09/29/89    DST     Added Track Enable & Muxing macros
 *      09/19/89    DST     Fixed pts?_div to shadow proper divide value not HW
 *      09/19/89    DST     Added CLK_PERIOD_SCALE, CLK_BOTH_PTS
 *      07/07/89    DST     Created.
 *      
 */
#ifndef DP_CLK_H 
#define DP_CLK_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#define MAX_FTICK_BKPTS         25 
#define CLK_PTS1                BIT0
#define CLK_PTS2                BIT1
#define CLK_BOTH_PTS            (CLK_PTS1 | CLK_PTS2)

#define CLK_MIN_PTS_DIVIDER     2
#define CLK_MAX_PTS_DIVIDER     6
#define CLK_MAX_HS_PTS_DIVIDER  8
    
#define IPG_HS_MIN_SCALER       2
#define IPG_MIN_SCALER          3
#define IPG_MAX_SCALER          65535

#define CLK_IPG1_CONN           BIT0
#define CLK_IPG2_CONN           BIT1
#define CLK_BOTH_IPG_CONN       (CLK_IPG1_CONN | CLK_IPG2_CONN)

#define CLK_FREQ_100HZ          1.0e+2
#define CLK_FREQ_1KHZ           1.0e+3
#define CLK_FREQ_1MHZ           1.0e+6

#define CLK_F_PTS_LOWER_LIMIT   1.0e+8  /* 100 Mhz */
#define CLK_F_PTS_UPPER_LIMIT   2.0e+8  /* 200 Mhz */
#define CLK_F_300_UPPER_LIMIT   2.99999999e+8  /*  300 Mhz - 1hz */
#define CLK_F_310_UPPER_LIMIT   3.09999999e+8  /*  310 Mhz - 1hz */
#define CLK_F_320_UPPER_LIMIT   3.19999999e+8  /*  320 Mhz - 1hz */
#define CLK_F_1000_UPPER_LIMIT  9.99999999e+8  /* 1000 Mhz - 1hz */
#define CLK_F_3200_UPPER_LIMIT 31.99999999e+8  /* 3200 Mhz - 1hz */
    
#define CLK_F_20_M_LL            20000000.0    /*   20.000 Mhz       */
#define CLK_F_100_M_UL          100000000.0    /*  100.000 Mhz       */
#define CLK_F_200_M_UL          200000000.0    /*  200.000 Mhz       */
#define CLK_F_299_M_UL          299999999.0    /*  300.000 Mhz - 1hz */
#define CLK_F_309_M_UL          309999999.0    /*  310.000 Mhz - 1hz */
#define CLK_F_319_M_UL          319999999.0    /*  320.000 Mhz - 1hz */
#define CLK_F_320_MP1_UL        320000001.0    /*  320.000 Mhz + 1hz */
#define CLK_F_320_M_UL          320000000.0    /*  320.000 Mhz       */
#define CLK_F_800_M_UL          800000000.0    /*  800.000 Mhz       */
#define CLK_F_999_M_UL          999999999.0    /* 1000.000 Mhz - 1hz */
#define CLK_F_1000_M_UL        1000000000.0    /* 1000.000 Mhz       */
#define CLK_F_2000_M_UL        2000000000.0    /* 2000.000 Mhz       */
#define CLK_F_2560_M_UL        2560000000.0    /* 2560.000 Mhz       */
#define CLK_F_3199_M_UL        3199999999.0    /* 3200.000 Mhz - 1hz */
    
#define CLK_F_OUT_UPPER_LIMIT   6.0e+7  /* 60 Mhz */
#define CLK_F_OUT_LOWER_LIMIT   3.0e+7  /* 30 Mhz */

#define CLK_PERIOD_SCALE        1.0e11   /* 1 / 10 picoseconds */

/************************************************/
/* MASTER CLOCK PTS LATCH & VCO ENABLE REGISTER */
/************************************************/

#define SET_PTS1_LATCH_MODE(val)\
    {\
    clk_regs->pts_latch &= ~BIT0;\
    clk_regs->pts_latch |= (val & BIT0);\
    clk_wr_reg (CLK_WR_PTS_LATCH, clk_regs->pts_latch);\
    }

#define SET_PTS2_LATCH_MODE(val)\
    {\
    clk_regs->pts_latch &= ~BIT1;\
    clk_regs->pts_latch |= ((val << 1) & BIT1);\
    clk_wr_reg (CLK_WR_PTS_LATCH, clk_regs->pts_latch);\
    }

#define SET_VCO_EN(val)\
    {\
    clk_regs->pts_latch &= ~BIT2;\
    clk_regs->pts_latch |= ((val << 2) & BIT2);\
    clk_wr_reg (CLK_WR_PTS_LATCH, clk_regs->pts_latch);\
    }
       

/***********************************************/
/*******  MASTER CLOCK RELAYS  *****************/
/***********************************************/

#define SET_CLK_RELAY_PM_REF_EN(val)\
    {\
    clk_regs->relays &= ~BIT0;\
    clk_regs->relays |= (val & BIT0);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }

#define SET_CLK_RELAY_C20_EN(val)\
    {\
    clk_regs->relays &= ~BIT1;\
    clk_regs->relays |= ((val << 1) & BIT1);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }
       
#define SET_CLK_RELAY_INT_REF_MUX_EN(val)\
    {\
    clk_regs->relays &= ~BIT2;\
    clk_regs->relays |= ((val << 2) & BIT2);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }
       
#define SET_CLK_RELAY_INT_REF_TO_PLL(val)\
    {\
    clk_regs->relays &= ~BIT3;\
    clk_regs->relays |= ((val << 3) & BIT3);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }

#define SET_CLK_RELAY_PTS1_FREQ_TEST(val)\
    {\
    clk_regs->relays &= ~BIT4;\
    clk_regs->relays |= ((val << 4) & BIT4);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }
       
#define SET_CLK_RELAY_PTS1_DIV_EN(val)\
    {\
    clk_regs->relays &= ~BIT6;\
    clk_regs->relays |= ((val << 6) & BIT6);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }
       
#define SET_CLK_RELAY_PTS1_VMS_EN(val)\
    {\
    clk_regs->relays &= ~BIT7;\
    clk_regs->relays |= ((val << 7) & BIT7);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }
       
#define SET_CLK_RELAY_PTS2_FREQ_TEST(val)\
    {\
    clk_regs->relays &= ~BIT9;\
    clk_regs->relays |= ((val << 9) & BIT9);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }
       
#define SET_CLK_RELAY_PTS2_DIV_EN(val)\
    {\
    clk_regs->relays &= ~BIT11;\
    clk_regs->relays |= ((val << 11) & BIT11);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }
       
#define SET_CLK_RELAY_PTS2_VMS_EN(val)\
    {\
    clk_regs->relays &= ~BIT12;\
    clk_regs->relays |= ((val << 12) & BIT12);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    } 

#define SET_CLK_RELAY_PTS_ROUTE(val)\
    {\
    clk_regs->relays &= ~(BIT13 | BIT14);\
    clk_regs->relays |= ( (val << 13) & (BIT13 | BIT14) );\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }                    

#define SET_CLK_RELAY_INT_FREQ_EN(val)\
    {\
    clk_regs->relays &= ~BIT15;\
    clk_regs->relays |= ((~val << 15) & BIT15); /* ACTIVE LOW */\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    }                                         

#define SET_CLK_RELAY_BOTH_PTS_VMS_EN(val)\
    {\
    clk_regs->relays &= ~(BIT7 | BIT12);\
    clk_regs->relays |= ((val << 7) & BIT7);\
    clk_regs->relays |= ((val << 12) & BIT12);\
    clk_wr_reg (CLK_WR_RELAYS, clk_regs->relays);\
    } 



/***********************************************/
/*******  MASTER CLOCK REFERENCE SELECTION  ****/ 
/***********************************************/

#define SET_CLK_REF_SEL(val)\
    {\
    clk_regs->ref_sel &= ~BIT0;\
    clk_regs->ref_sel |= (val & BIT0);\
    clk_wr_reg (CLK_WR_REF_SELECTION, clk_regs->ref_sel);\
    } 

#define SET_CLK_REF_SEL_C20_MUX_EN(val)\
    {\
    clk_regs->ref_sel &= ~BIT1;\
    clk_regs->ref_sel |= ((val << 1) & BIT1);\
    clk_wr_reg (CLK_WR_REF_SELECTION, clk_regs->ref_sel);\
    } 


/***********************************************/
/*******  MASTER CLOCK PTS SOURCE MUX  *********/ 
/***********************************************/

#define SET_CLK_PTS_SRC_MUX(val)\
    {\
    clk_regs->pts_src_mux &= ~(BIT1 | BIT0);\
    clk_regs->pts_src_mux |= (val & (BIT1 | BIT0));\
    clk_wr_reg (CLK_WR_SOURCE_MUX, clk_regs->pts_src_mux);\
    } 
 

/***********************************************/
/*******  MASTER CLOCK PTS DIVIDERS  ***********/ 
/***********************************************/

#define SET_CLK_IPG1_DIVIDER(val)\
    {\
    clk_regs->ipg1_div = val;\
    clk_wr_reg (CLK_WR_IPG1_DIVIDER, clk_regs->ipg1_div+6);/* See Bit Chart */\
    } 

#define SET_CLK_IPG2_DIVIDER(val)\
    {\
    clk_regs->ipg2_div = val;\
    clk_wr_reg (CLK_WR_IPG2_DIVIDER, clk_regs->ipg2_div+6);/* See Bit Chart */\
    } 


/***********************************************/
/*******  MASTER CLOCK FTICK ENABLE  ***********/ 
/***********************************************/

#define SET_CLK_F_PRI_EN(val)\
    {\
    clk_regs->ftick_en &= ~BIT0;\
    clk_regs->ftick_en |= (val & BIT0);\
    clk_wr_reg (CLK_WR_FTICK_ENABLE, clk_regs->ftick_en);\
    } 
 
#define SET_CLK_F_SEC_EN(val)\
    {\
    clk_regs->ftick_en &= ~BIT2;\
    clk_regs->ftick_en |= ((val << 2) & BIT2);\
    clk_wr_reg (CLK_WR_FTICK_ENABLE, clk_regs->ftick_en);\
    } 
      

/***********************************************/
/*****  MASTER CLOCK TRACK MUXING & DIVIDER ****/ 
/***********************************************/
    
#define SET_CLK_TRACK_MUX(val)\
    {\
    clk_regs->mc_trk_mux = val;\
    clk_wr_reg (CLK_WR_MC_TRK_MUX, clk_regs->mc_trk_mux);\
    }

#define SET_CLK_TRACK_EN_F_PRI(val)\
    {\
    clk_regs->mc_trk_en &= ~BIT2;\
    clk_regs->mc_trk_en |= ((val << 2) & BIT2);\
    clk_wr_reg (CLK_WR_MC_TRK_ENABLE, clk_regs->mc_trk_en);\
    }
       
#define SET_CLK_TRACK_EN_F_SEC(val)\
    {\
    clk_regs->mc_trk_en &= ~BIT3;\
    clk_regs->mc_trk_en |= ((val << 3) & BIT3);\
    clk_wr_reg (CLK_WR_MC_TRK_ENABLE, clk_regs->mc_trk_en);\
    }
       


/*changes to file dp/include/dp_clk.h*/

/* macro to enable or disable master clk PTS_1_TEN signal */
#define SET_CLK_PTS1_TEN_EN(val)\
    {\
    clk_regs->pts_div10_ctrl &= ~BIT0;\
    clk_regs->pts_div10_ctrl |= (val & BIT0);\
    clk_wr_reg (CLK_WR_PTS_DIV10, clk_regs->pts_div10_ctrl);\
    }

/* macro to enable or disable master clk PTS_2_TEN signal */
#define SET_CLK_PTS2_TEN_EN(val)\
    {\
    clk_regs->pts_div10_ctrl &= ~BIT1;\
    clk_regs->pts_div10_ctrl |= ((val & BIT0) << 1);\
    clk_wr_reg (CLK_WR_PTS_DIV10, clk_regs->pts_div10_ctrl);\
    }

/* macro to select the timing source for a pm line (0-3) */
#define SET_CLK_PM_LINE_SRC(source, line)\
    {\
    clk_regs->pm_ctrl &= ~((BIT0 | BIT1) << ((line & 3) << 1));\
    clk_regs->pm_ctrl |= ((source  & (BIT0 | BIT1)) << ((line & 3) << 1));\
    clk_wr_reg (CLK_WR_PM_CTRL, clk_regs->pm_ctrl);\
    } 

/* macro to connect or disconnect  a  pm line(0-3), to it's timing source mux */
#define SET_CLK_PM_LINE_CONN(line, val)\
    {\
    clk_regs->pm_ctrl &= ~(BIT0 << ((line & 3) +8));\
    clk_regs->pm_ctrl |= ((val & BIT0) << ((line & 3) +8 )); /*active low*/\
    clk_wr_reg (CLK_WR_PM_CTRL, clk_regs->pm_ctrl);\
    }


#ifdef _LTX_CXX
    }
#endif

#endif /* DP_CLK_H  */

