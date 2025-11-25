/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1989, LTX Corporation
 *
 *  DP_CLK_REGISTERS.H -- defines for the Master Clock registers 
 *
 *  Revision:    
 *
 *      97-05-07    RTP     HSDP added MC_1_GE_200MHz MC_2_GE_200MHz
 *      97-04-09    RTP     HSDP typo
 *      97-01-20    RTP     HSDP add AWS register defines
 *      93-Apr-29   RTP     Add VMS320 scaler defines
 *      SKIP    11/14/91    ANSI TASK FORCE
 *      10/27/89    DST     Changed PTS?_DIVIDERS to IPG?_DIVIDERS
 *      10/24/89    DST     Added CROSS_CONNECT define
 *      09/29/89    DST     Added Track Enable & Muxing constants
 *      07/05/89    DST     Created.
 *      
 */
#ifndef DP_CLK_REGISTERS_H 
#define DP_CLK_REGISTERS_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/**********************/
/*  Misc registers    */
/**********************/
#define CLK_RESET_TTL_REGISTERS     0x01    /* Write any data           */
#define CLK_RESET_PLL_LOCK_STS      0x02    /*     to cause the         */
#define CLK_RESET_TZERO_DIVIDER     0x03    /*         reset action     */

#define CLK_TZERO_DIVIDER           0x04    /* n/a for now              */

#define CLK_VCXO_CTRL               0x05

#define CLK_RESET_COINCIDENCE_FF    0x06    /* Write any data to reset  */

#define CLK_RD_PLL_LOCK_STS         0x07    /* Before each read, must   */
                                            /*  reset by writing 0x02   */

/**********************/
/*  Programming PTS 1 */
/**********************/
#define CLK_WR_PTS1_0_7             0x08
#define CLK_RD_PTS1_0_7             0x09

#define CLK_WR_PTS1_8_23            0x09
#define CLK_RD_PTS1_8_23            0x0A

#define CLK_WR_PTS1_24_35           0x0A
#define CLK_RD_PTS1_24_35           0x0B


/**********************/
/*  Programming PTS 2 */
/**********************/
#define CLK_WR_PTS2_0_7             0x0B
#define CLK_RD_PTS2_0_7             0x0C

#define CLK_WR_PTS2_8_23            0x0C
#define CLK_RD_PTS2_8_23            0x0D

#define CLK_WR_PTS2_24_35           0x0D
#define CLK_RD_PTS2_24_35           0x0E


/***************************************/
/*  Programming PTS 2 Frequency Adjust */
/***************************************/
#define CLK_WR_PTS2_FREQ_ADJ_0_15   0x0E
#define CLK_RD_PTS2_FREQ_ADJ_0_15   0x0F

#define CLK_WR_PTS2_FREQ_ADJ_16_19  0x0F
#define CLK_RD_PTS2_FREQ_ADJ_16_19  0x10


/********************************/
/*  Master Clock Relays Setup   */
/********************************/
#define CLK_WR_RELAYS               0x10
#define CLK_RD_RELAYS               0x11

#define RELAY_PTS_NO_INTERCONNECT   0
#define RELAY_PTS1_TO_BOTH_IPG      1
#define RELAY_PTS2_TO_BOTH_IPG      2
#define RELAY_PTS_CROSS_CONNECT     3


/***************************************/
/*  Master Clock VMS320 Relays Setup   */
/***************************************/
#define VMS320_SCALER_XFER_REG      0x10
#define VMS320_SCALER_LD_REG        3

#define VMS320_SCALER_1             0x50
#define VMS320_SCALER_2             0x80
#define VMS320_SCALER_4             0xa00
#define VMS320_TH_1                 0x1000
#define VMS320_TH_2                 0

/*************************************/
/*  Master Clock Reference Selection */
/*************************************/
#define CLK_WR_REF_SELECTION        0x11

#define SEL_INT_REF                 0
#define SEL_PM_CLK_GEN_REF          1


/****************************/
/*  Master Clock Source Mux */
/****************************/
#define CLK_WR_SOURCE_MUX           0x12

#define SRC_MUX_PTS1_TO_BOTH_IPG    0
#define SRC_MUX_CROSS_CONNECT       1
#define SRC_MUX_NO_INTERCONNECT     2
#define SRC_MUX_PTS2_TO_BOTH_IPG    3


/**********************************/
/*  Master Clock PM Control Lines */
/**********************************/
#define CLK_WR_PM_CTRL              0x13


/**********************************/
/*  Master Clock Source Dividers  */
/**********************************/
#define CLK_WR_IPG1_DIVIDER         0x14
#define CLK_WR_IPG2_DIVIDER         0x15


/**********************************/
/*  Master Clock F Tick Enables   */
/**********************************/
#define CLK_WR_FTICK_ENABLE         0x16


/**********************************/
/*  Master Clock Track Line Mux   */
/**********************************/
#define CLK_WR_TRK_LINE_MUX         0x17


/*************************************/
/*  Master Clock Track Line Dividers */
/*************************************/
#define CLK_WR_TRK1_DIVIDER         0x18
#define CLK_WR_TRK2_DIVIDER         0x19


/**************************************/
/*  Master Clock Track Mux & Dividers */
/**************************************/
#define CLK_WR_MC_TRK_MUX           0x1A

#define TRACK_MUX_VCO_DIV_4         0x8
#define TRACK_MUX_VCO_DIV_6         0x9
#define TRACK_MUX_VCO_DIV_8         0xA
#define TRACK_MUX_F_PRI             0xB
#define TRACK_MUX_F_SEC             0xC


/******************************/
/*  Master Clock Track Enable */
/******************************/
#define CLK_WR_MC_TRK_ENABLE        0x1B

#define TRACK_EN_F_PRI              BIT2
#define TRACK_EN_F_SEC              BIT3


/***************************/
/*  Master Clock PTS Latch */
/***************************/
#define CLK_WR_PTS_LATCH            0x1C

#define CLK_LATCH_MODE              0
#define CLK_TRANSPARENT_MODE        1

/***********************************/
/*  Master Clock PLL track control */
/***********************************/
#define CLK_WR_PLL_TRK              0x1D

/******************************************/
/*  Master Clock PTS divide by ten control*/
/******************************************/
#define CLK_WR_PTS_DIV10            0x1E

/******************************************/
/*  HSDP register values                  */
/******************************************/

/* N.B. THESE DEFINES ARE BYTE SWAPPED FROM THE SPEC */
/*      THE PRIMATIVE DRIVER STARTS IN THE MIDDLE OF THE WORD */
/*      IT SEEMED BETTER FOR READS AT THE TIME */

/*      These are used in dp_clk_inventory.c and dp_clk_init.c */

#define MC_CIF_MODE          0

#define VMS_IPG1_SRC_SEL   0x1
#define VMS_IPG2_SRC_SEL   0x2

#define VMS_SRC1_DIV_SEL   0x3
#define VMS_SRC2_DIV_SEL   0x4

#define VMS_SRC1_DIV_CLR   0x5
#define VMS_SRC2_DIV_CLR   0x6

#define MC_SRC1_ENABLE     0x7
#define MC_SRC2_ENABLE     0x8
      
#define ALT_PTS_EXT_SEL    0x9
#define ALT_PTS_HEAD_SEL   0xa

#define DP_DIV_REG         0xb
#define AWS_DIV_REG        0xc

#define AWS_SRC2_DIV_ENA   0xd
#define AWS_SRC2_DIV_INIT  0xe

#define AWS_REGISTER_MASK 0xfF


#define UNALLOWED  0xFFFF
#define PRESCALE_1 0x000
#define PRESCALE_2 0x100
#define PRESCALE_4 0x200

#define MUL_MUX_1  0x000
#define MUL_MUX_3  0x400
#define MUL_MUX_4  0x800
#define MUL_MUX_5  0xC00

#define DIV_MUX_1  0x000
#define DIV_MUX_8  0xc00

#define MC_CIF_MODE_ON          0x100

#define PTS2_MC_SRC2_SEL_EXT    0x100

#define PTS2_HD_SRC2_SEL_EXT    0x100
#define PTS2_HD_1_ENABLE        0x200
#define PTS2_HD_2_ENABLE        0x400

#define MC_1_GE_200MHz          0x40
#define MC_2_GE_200MHz          0x80

#ifdef _LTX_CXX
    }
#endif

#endif /* DP_CLK_REGISTERS_H  */

