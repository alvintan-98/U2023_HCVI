#ifndef HSIO_REG_BIT_VALUES_H
#define HSIO_REG_BIT_VALUES_H

//-------------------------------------------------------------------------
//    HSIO register bit field defines
//
//    Copyright (C) LTX-Credence 2010.  All rights reserved.
//
//    Filename: hsio_reg_bit_values.h
//
//    Created:  Niraj Rangwala,  April 2011
//
//    Purpose:  To define useful HSIO hardware register symbolic constants.
//
//    History:
//
//
//-------------------------------------------------------------------------

// CHIP_SET
#define EVr_LAPIS_LAPIS0      0x01
#define EVr_LAPIS_LAPIS1      0x02
#define EVr_LAPIS_LAPIS2      0x04
#define EVr_LAPIS_LAPIS3      0x08
#define EVr_LAPIS_LAPIS_ALL   0x0F

// LANE_SET
#define EVr_LAPIS_CH0		0x0001
#define EVr_LAPIS_CH1		0x0002
#define EVr_LAPIS_CH2		0x0004
#define EVr_LAPIS_CH3		0x0008
#define EVr_LAPIS_CH4		0x0010
#define EVr_LAPIS_CH5		0x0020
#define EVr_LAPIS_CH6		0x0040
#define EVr_LAPIS_CH7		0x0080
#define EVr_LAPIS_CH8		0x0100
#define EVr_LAPIS_CH_ALL_RX	0x00F0
#define EVr_LAPIS_CH_ALL_TX	0x000F
#define EVr_LAPIS_CH_ALL	0x01FF

// TRAIN modes
#define EVr_LAPIS_MSELF_SSELF       0x01
#define EVr_LAPIS_MSELF_SBOTH       0x02
#define EVr_LAPIS_MSELF_SMASTER     0x03
#define EVr_LAPIS_MSELF_SFREEZE     0x04
#define EVr_LAPIS_MSELF_SOFFSET     0x05
#define EVr_LAPIS_MFREEZE_SSELF     0x06
#define EVr_LAPIS_MFREEZE_SBOTH     0x07
#define EVr_LAPIS_MFREEZE_SMASTER   0x08
#define EVr_LAPIS_MFREEZE_SFREEZE   0x09
#define EVr_LAPIS_MFREEZE_SOFFSET   0x0A

// REP_MODES
#define EVr_LAPIS_REP_FACTOR_1    0x00
#define EVr_LAPIS_REP_FACTOR_2    0x01
#define EVr_LAPIS_REP_FACTOR_4    0x02
#define EVr_LAPIS_REP_FACTOR_8    0x03
#define EVr_LAPIS_REP_FACTOR_16   0x04
#define EVr_LAPIS_REP_FACTOR_32   0x05

// DATASRC programming
#define EVr_LAPIS_SRC_COUNT16   0x00
#define EVr_LAPIS_SRC_COUNT20   0x01
#define EVr_LAPIS_SRC_RANDOM    0x02
#define EVr_LAPIS_SRC_RAM       0x03
#define EVr_LAPIS_SRC_SLOOP     0x04
#define EVr_LAPIS_SRC_PI_CAL    0x05
#define EVr_LAPIS_SRC_TOGGLE    0x06
#define EVr_LAPIS_SRC_ZERO      0x07
#define EVr_LAPIS_SRC_BIST      0x08
#define EVr_LAPIS_SRC_ONE       0x09

// EDGE_LIST programming
#define EVr_LAPIS_EDGE_LIST_MAX   0x00FF
#define EVr_LAPIS_EDGE_LIST_END   0x7FFFFFFF

// DIAG_LO register
#define EVr_LAPIS_CLK320            0x8000
#define EVr_LAPIS_TX_CLK400         0x8100
#define EVr_LAPIS_TXFIFO_EMPTY0     0x8200
#define EVr_LAPIS_TXFIFO_EMPTY1     0x8300
#define EVr_LAPIS_TXFIFO_EMPTY2     0x8400
#define EVr_LAPIS_TXFIFO_EMPTY3     0x8500
#define EVr_LAPIS_TXFIFO_EMPTY4     0x8600
#define EVr_LAPIS_TXFIFO_EMPTY5     0x8700
#define EVr_LAPIS_TXFIFO_EMPTY6     0x8800
#define EVr_LAPIS_TXFIFO_EMPTY7     0x8900
#define EVr_LAPIS_TXFIFO_EMPTY8     0x8A00
#define EVr_LAPIS_TXFIFO_FULL0      0x8B00
#define EVr_LAPIS_TXFIFO_FULL1      0x8C00
#define EVr_LAPIS_TXFIFO_FULL2      0x8D00
#define EVr_LAPIS_TXFIFO_FULL3      0x8E00
#define EVr_LAPIS_TXFIFO_FULL4      0x8F00
#define EVr_LAPIS_TXFIFO_FULL5      0x9000
#define EVr_LAPIS_TXFIFO_FULL6      0x9100
#define EVr_LAPIS_TXFIFO_FULL7      0x9200
#define EVr_LAPIS_TXFIFO_FULL8      0x9300
#define EVr_LAPIS_RXFIFO_EMPTY0     0x9400
#define EVr_LAPIS_RXFIFO_EMPTY1     0x9500
#define EVr_LAPIS_RXFIFO_EMPTY2     0x9600
#define EVr_LAPIS_RXFIFO_EMPTY3     0x9700
#define EVr_LAPIS_RXFIFO_EMPTY4     0x9800
#define EVr_LAPIS_RXFIFO_EMPTY5     0x9900
#define EVr_LAPIS_RXFIFO_EMPTY6     0x9A00
#define EVr_LAPIS_RXFIFO_EMPTY7     0x9B00
#define EVr_LAPIS_RXFIFO_EMPTY8     0x9C00
#define EVr_LAPIS_RXFIFO_FULL0      0x9D00
#define EVr_LAPIS_RXFIFO_FULL1      0x9E00
#define EVr_LAPIS_RXFIFO_FULL2      0x9F00
#define EVr_LAPIS_RXFIFO_FULL3      0xA000
#define EVr_LAPIS_RXFIFO_FULL4      0xA100
#define EVr_LAPIS_RXFIFO_FULL5      0xA200
#define EVr_LAPIS_RXFIFO_FULL6      0xA300
#define EVr_LAPIS_RXFIFO_FULL7      0xA400
#define EVr_LAPIS_RXFIFO_FULL8      0xA500
#define EVr_LAPIS_RX_START320       0xA600
#define EVr_LAPIS_RX_START400_0     0xA700
#define EVr_LAPIS_RX_START400_1     0xA800
#define EVr_LAPIS_RX_START400_2     0xA900
#define EVr_LAPIS_RX_START400_3     0xAA00
#define EVr_LAPIS_RX_START400_4     0xAB00
#define EVr_LAPIS_RX_START400_5     0xAC00
#define EVr_LAPIS_RX_START400_6     0xAD00
#define EVr_LAPIS_RX_START400_7     0xAE00
#define EVr_LAPIS_RX_START400_8     0xAF00
#define EVr_LAPIS_TX_START400       0xB000
#define EVr_LAPIS_RX_MOON_TC400_0   0xB100
#define EVr_LAPIS_RX_MOON_TC400_1   0xB200
#define EVr_LAPIS_RX_MOON_TC400_2   0xB300
#define EVr_LAPIS_RX_MOON_TC400_3   0xB400
#define EVr_LAPIS_RX_MOON_TC400_4   0xB500
#define EVr_LAPIS_RX_MOON_TC400_5   0xB600
#define EVr_LAPIS_RX_MOON_TC400_6   0xB700
#define EVr_LAPIS_RX_MOON_TC400_7   0xB800
#define EVr_LAPIS_RX_MOON_TC400_8   0xB900
#define EVr_LAPIS_RX_MOON_TC320     0xBA00
#define EVr_LAPIS_TX_MOON_TC400     0xBB00

// CMNCTL0  Lapis Common Ctrl0
#define EVr_LAPIS_SYSCLK_DIV1       0x2000
#define EVr_LAPIS_SYSCLK_DIV2       0x2400
#define EVr_LAPIS_SYSCLK_DIV3       0x2800
#define EVr_LAPIS_SYSCLK_DIV4       0x2C00
#define EVr_LAPIS_SYSCLK_DIV5       0x3000
#define EVr_LAPIS_SYSCLK_DIV6       0x3400
#define EVr_LAPIS_SYSCLK_DIV7       0x3800
#define EVr_LAPIS_SYSCLK_DIV8       0x3C00
#define EVr_LAPIS_REFCLK_RST_ON     0x0002
#define EVr_LAPIS_REFCLK_RST_OFF    0x0003
#define EVr_LAPIS_QCLK_RST_ON       0x0008
#define EVr_LAPIS_QCLK_RST_OFF      0x000C
#define EVr_LAPIS_DIRECTION_TX      0x0280
#define EVr_LAPIS_DIRECTION_RX      0x03C0
#define EVr_LAPIS_DIRECTION_TX3_0   0x0080
#define EVr_LAPIS_DIRECTION_RX7_4   0x0300
#define EVr_LAPIS_SOFTRST_ON        0x0020
#define EVr_LAPIS_SOFTRST_OFF       0x0030

// CMNCTL1  Lapis Common Ctrl1
#define EVr_LAPIS_FIFO_RCNT_WE       0x0010
#define EVr_LAPIS_FIFO_RCNT_INIT     0x0003
#define EVr_LAPIS_FIFO_WCNT_WE       0x0200
#define EVr_LAPIS_FIFO_WCNT_INIT     0x0200
#define EVr_LAPIS_RX_FIFO_OVER_RB    0x4000	// bit14 mask
#define EVr_LAPIS_RX_FIFO_UNDER_RB   0x2000	// bit13 mask
#define EVr_LAPIS_TX_FIFO_OVER_RB    0x1000	// bit12 mask
#define EVr_LAPIS_TX_FIFO_UNDER_RB   0x0800	// bit11 mask
#define EVr_LAPIS_FIFO_ERR_RB        0x0400	// bit10 mask

// CMNCTL2  Lapis Common Ctrl2
#define EVr_LAPIS_TRAIN_TIMER_MASK		0x0FFF
#define EVr_LAPIS_TRAIN_TIMER_WINDOW	0x0037	// decimal 55

// PWR_MGMT register
#define EVr_LAPIS_PLL_EN          0x01
#define EVr_LAPIS_BIAS_EN         0x02
#define EVr_LAPIS_VCAL_EN         0x04
#define EVr_LAPIS_RCAL_EN         0x08
#define EVr_LAPIS_RCAL_EN_LVDS2   0x10
#define EVr_LAPIS_RCAL_EN_LVDS1   0x20
#define EVr_LAPIS_LVDS_CLK1_EN    0x40
#define EVr_LAPIS_LVDS_CLK2_EN    0x80

// SERDES_VCAL register
#define EVr_SERDES_VCAL_RST_ON		0x0040
#define EVr_SERDES_VCAL_RST_OFF      	0x0060
#define EVr_SERDES_VCAL_TEST_EN   	0x0100
#define EVr_SERDES_VCAL_TEST_DIS    	0x0180
#define EVr_SERDES_VCAL_TEST_WE      	0x0010
#define EVr_SERDES_VCAL_TEST_MASK    	0x000F
#define EVr_SERDES_VCAL_DONE_RB      	0x0800	// bit11 mask

// SERDES_RCAL register
#define EVr_SERDES_RCAL_RST_ON		0x0010
#define EVr_SERDES_RCAL_RST_OFF   	0x0018
#define EVr_SERDES_RCAL_TEST_EN    	0x0040
#define EVr_SERDES_RCAL_TEST_DIS   	0x0060
#define EVr_SERDES_RCAL_DONE_RB    	0x2000	// bit13 mask

// LVDS1RCAL & LVDS2RCAL Lapis LVDS RCAL
#define EVr_LAPIS_LVDS_RCAL_RST_ON     0x0040
#define EVr_LAPIS_LVDS_RCAL_RST_OFF    0x0060
#define EVr_LAPIS_LVDS_RCAL_TEST_EN    0x0100
#define EVr_LAPIS_LVDS_RCAL_TEST_DIS   0x0180
#define EVr_LAPIS_LVDS_RCAL_DONE_RB    0x0800	// bit11 mask

// SYNTH_CTRL register
#define EVr_LAPIS_REP_MODE_1       0x0080
#define EVr_LAPIS_REP_MODE_2       0x0090
#define EVr_LAPIS_REP_MODE_4       0x00A0
#define EVr_LAPIS_REP_MODE_8       0x00B0
#define EVr_LAPIS_REP_MODE_16      0x00C0
#define EVr_LAPIS_REP_MODE_32      0x00D0
#define EVr_LAPIS_PLL_BYPASS_ON    0x0003
#define EVr_LAPIS_PLL_BYPASS_OFF   0x0002
#define EVr_LAPIS_HS_CLK_EN        0x000C
#define EVr_LAPIS_HS_CLK_DIS       0x0008
#define EVr_LAPIS_HS_CLK_RB        0x4000	// bit14 mask
#define EVr_LAPIS_PLL_LOCK_RB      0x8000	// bit15 mask

// SYNTHFREQ Lapis Synthesizer Freq
#define EVr_LAPIS_PI_RANGE_LO      0x4000
#define EVr_LAPIS_PI_RANGE_HI      0x6000
#define EVr_LAPIS_VCO_RANGE_LO     0x0080
#define EVr_LAPIS_VCO_RANGE_HI     0x00C0
#define EVr_LAPIS_PLL_INDIV_WE     0x1000
#define EVr_LAPIS_PLL_INDIV_MASK   0x0F00
#define EVr_LAPIS_PLL_FBDIV_WE     0x0020
#define EVr_LAPIS_PLL_FBDIV_MASK   0x001F
#define EVr_LAPIS_PLL_INDIV_SHIFT  8

// SYNTHOS Lapis Synthesizer Offset
#define EVr_LAPIS_SYNTH_OFF_SETTING   0x03

// SYNTHMNHI Lapis Synth Moon Per Hi
#define EVr_LAPIS_SYNTH_MOON_HI_COUNT_MASK   0x00FF

// SYNTHMNLO Lapis Synth Moon Per Lo
#define EVr_LAPIS_SYNTH_MOON_LO_COUNT_MASK   0xFFFF

// MNSNCPERHI  Lapis Moon Sync Period Hi
#define EVr_LAPIS_MOON_SYNC_PER_HI_MASK   0x01FF
// MNSNCPERLO  Lapis Moon Sync Period Lo
#define EVr_LAPIS_MOON_SYNC_PER_LO_MASK   0xFFFF

// MNSNCOSHI   Lapis Moon Sync Offset Hi
#define EVr_LAPIS_MOON_SYNC_OFF_HI_MASK   0x01FF
// MNSNCOSLO   Lapis Moon Sync Offset Lo
#define EVr_LAPIS_MOON_SYNC_OFF_LO_MASK   0xFFFF

// MNSNCONPHH  Lapis Moon Sync On Phase Hi
#define EVr_LAPIS_MOON_SYNC_ON_PH_HI_MASK	0x01FF
#define EVr_LAPIS_MOON_SYNC_ON_PH_HI_SETTING   	0x00

// MNSNCONPHL  Lapis Moon Sync On Phase Lo
#define EVr_LAPIS_MOON_SYNC_ON_PH_LO_MASK	0xFFFF
#define EVr_LAPIS_MOON_SYNC_ON_PH_LO_SETTING   	0x01

// MNSNCPHOHI  Lapis Moon Sync Phase Offset Hi
#define EVr_LAPIS_MOON_SYNC_PH_OFF_HI_MASK	0x01FF
#define EVr_LAPIS_MOON_SYNC_PH_OFF_HI_SETTING  	0x00

// MNSNCPHOLO  Lapis Moon Sync Phase Offset Lo
#define EVr_LAPIS_MOON_SYNC_PH_OFF_LO_MASK     	0xFFFF
#define EVr_LAPIS_MOON_SYNC_PH_OFF_LO_SETTING  	0x00

// TXMNOSHI   Lapis TX Moon Off Hi
#define EVr_LAPIS_TXMOON_OFF_HI_MASK   0x01FF

// TXMNOSLO   Lapis TX Moon Off Lo
#define EVr_LAPIS_TXMOON_OFF_LO_MASK   0xFFFF

// TXMNPERHI  Lapis TX Moon Per Hi
#define EVr_LAPIS_TXMOON_PER_HI_MASK   0x01FF

// TXMNPERLO  Lapis TX Moon Per Lo
#define EVr_LAPIS_TXMOON_PER_LO_MASK   0xFFFF

// TXMNPHHI   Lapis TX Moon Phase Hi
#define EVr_LAPIS_TXMOON_PH_HI_MASK   0x01FF

// TXMNPHLO   Lapis TX Moon Phase Lo
#define EVr_LAPIS_TXMOON_PH_LO_MASK   0xFFFF

// RXMN0OSHI   Lapis RX Moon0 Off Hi
#define EVr_LAPIS_RXMOON0_OFF_HI_MASK   0x01FF

// RXMN0OSLO   Lapis RX Moon0 Off Lo
#define EVr_LAPIS_RXMOON0_OFF_LO_MASK   0xFFFF

// RXMN0PERHI  Lapis RX Moon0 Per Hi
#define EVr_LAPIS_RXMOON0_PER_HI_MASK   0x01FF

// RXMN0PERLO  Lapis RX Moon0 Per Lo
#define EVr_LAPIS_RXMOON0_PER_LO_MASK   0xFFFF

// RXMN0PHHI   Lapis RX Moon0 Phase Hi
#define EVr_LAPIS_RXMOON0_PH_HI_MASK   0x01FF

// RXMN0PHLO   Lapis RX Moon0 Phase Lo
#define EVr_LAPIS_RXMOON0_PH_LO_MASK   0xFFFF

// RXMN1OSHI   Lapis RX Moon1 Off Hi
#define EVr_LAPIS_RXMOON1_OFF_HI_MASK   0x01FF

// RXMN1OSLO   Lapis RX Moon1 Off Lo
#define EVr_LAPIS_RXMOON1_OFF_LO_MASK   0xFFFF

// RXMN1PERHI  Lapis RX Moon1 Per Hi
#define EVr_LAPIS_RXMOON1_PER_HI_MASK   0x01FF

// RXMN1PERLO  Lapis RX Moon1 Per Lo
#define EVr_LAPIS_RXMOON1_PER_LO_MASK   0xFFFF

// RXMN1PHHI   Lapis RX Moon1 Phase Hi
#define EVr_LAPIS_RXMOON1_PH_HI_MASK   0x01FF

// RXMN1PHLO   Lapis RX Moon1 Phase Lo
#define EVr_LAPIS_RXMOON1_PH_LO_MASK   0xFFFF

// LANE_CTRL0 register
#define EVr_LAPIS_TX_POL_NORMAL      0x02
#define EVr_LAPIS_TX_POL_INVERT      0x03
#define EVr_LAPIS_RX_POL_NORMAL      0x08
#define EVr_LAPIS_RX_POL_INVERT      0x0C
#define EVr_LAPIS_BIG_ENDIAN         0x30
#define EVr_LAPIS_LITTLE_ENDIAN      0x20
#define EVr_LAPIS_LANE_FIFOERR_RB    0x1000	// bit12 mask

// LANE_CTRL1 register
#define EVr_LAPIS_RXMOON0_ARM_ON	0x0003
#define EVr_LAPIS_RXMOON0_ARM_OFF  	0x0002
#define EVr_LAPIS_LN_FIFO_ERR_RB   	0x0004	// bit2 mask
#define EVr_LAPIS_LN_TX_FIFO_UNDER_RB   0x0008	// bit3 mask
#define EVr_LAPIS_LN_TX_FIFO_OVER_RB    0x0010	// bit4 mask
#define EVr_LAPIS_LN_RX_FIFO_UNDER_RB   0x0020	// bit5 mask
#define EVr_LAPIS_LN_RX_FIFO_OVER_RB    0x0040	// bit6 mask

// LANE_PWR_MGMT
#define EVr_LAPIS_DDR_LVDS_EN        0x0001
#define EVr_LAPIS_SERDES_DRV_EN      0x0002
#define EVr_LAPIS_SERDES_SER_EN      0x0004
#define EVr_LAPIS_SERDES_RCV_EN      0x0008
#define EVr_LAPIS_SERDES_PI_EN       0x0010
#define EVr_LAPIS_SERDES_TX_EN_ALL   0x0017
#define EVr_LAPIS_SERDES_RX_EN_ALL   0x0019

// LANE_LOOP
#define EVr_LAPIS_LPBSEREN           0x0004
#define EVr_LAPIS_LPBLINEN           0x0002
#define EVr_LAPIS_LPBPAREN           0x0001

// LANE_SERDES_BIST
#define EVr_LAPIS_BISTERRSTAT_RB	0x0200	// bit9 mask
#define EVr_LAPIS_BISTERRFRC            0x0020
#define EVr_LAPIS_BISTERRST_N           0x0010
#define EVr_LAPIS_BISTRST_N             0x0008
#define EVr_LAPIS_BISTMODE_NONE         0x0000
#define EVr_LAPIS_BISTMODE_FASTCLK      0x0001
#define EVr_LAPIS_BISTMODE_SLOWCLK      0x0002
#define EVr_LAPIS_BISTMODE_MIXCLK       0x0003
#define EVr_LAPIS_BISTMODE_PRAND        0x0004
#define EVr_LAPIS_BISTMODE_PRAND_CID    0x0005
#define EVr_LAPIS_BISTMODE_ONES         0x0006
#define EVr_LAPIS_BISTMODE_ZEROS        0x0007

// LANE_CDM_BIST
#define EVr_LAPIS_CDM_BISTGEN		0x4800
#define EVr_LAPIS_CDM_BISTCHK        	0x5000
#define EVr_LAPIS_CDM_BISTSTART      	0x6000
#define EVr_LAPIS_CDM_BISTOFF        	0x4000
#define EVr_LAPIS_LN_CDM_BISTERR_RB   	0x8000	// bit15 mask

// LNPICTL0   Lapis Lane PI Ctrl0
#define EVr_LAPIS_PIOFFSET_WE        0x0800
#define EVr_LAPIS_PI_POS             0x0800
#define EVr_LAPIS_PI_NEG             0x0C00

// LNPICTL1   Lapis Lane PI Ctrl1
#define EVr_LAPIS_PI_BYPASS_ON       0x00C0
#define EVr_LAPIS_PI_BYPASS_OFF      0x0080
#define EVr_LAPIS_MODE_SELF          0x000A
#define EVr_LAPIS_MODE_SELF_MSTR     0x000C
#define EVr_LAPIS_MODE_MSTR          0x000B
#define EVr_LAPIS_MODE_FREEZE        0x0008
#define EVr_LAPIS_MODE_OFFSET        0x0009

// LANE_TXCTRL0
#define EVr_LAPIS_EMP_POST_CURSOR    0x3000
#define EVr_LAPIS_EMP_PRE_CURSOR     0x2000
#define EVr_LAPIS_EMP_ADD            0x0C00
#define EVr_LAPIS_EMP_NORMAL         0x0800

// LNRXCTL0 Lapis Lane RX Ctrl0
#define EVr_LAPIS_RCVSIGDET_RB       0x8000	// bit15 mask
#define EVr_LAPIS_RCVACTDET_RB       0x4000	// bit14 mask
#define EVr_LAPIS_FREQACK_RB         0x2000	// bit13 mask
#define EVr_LAPIS_AUTO_TUNE_EN       0x0018
#define EVr_LAPIS_AUTO_TUNE_DIS      0x0010
#define EVr_LAPIS_EQ_NONE            0x0004
#define EVr_LAPIS_EQ_LOW             0x0005
#define EVr_LAPIS_EQ_HIGH            0x0006
#define EVr_LAPIS_EQ_MAX             0x0007

// LNRXCTL1 Lapis Lane RX Ctrl1
#define EVr_LAPIS_CDR_BOTH           0x1000
#define EVr_LAPIS_CDR_RISE           0x1400
#define EVr_LAPIS_CDR_FALL           0x1800
#define EVr_LAPIS_CDR_BW_SUBDIV0     0x03EB
#define EVr_LAPIS_CDR_BW_SUBDIV1     0x03EB
#define EVr_LAPIS_CDR_BW_SUBDIV2     0x03EB
#define EVr_LAPIS_CDR_BW_SUBDIV3     0x03EF
#define EVr_LAPIS_CDR_BW_SUBDIV4     0x03F7
#define EVr_LAPIS_CDR_BW_SUBDIV5     0x03FF


// SCLOCKCSR  SERDES Clk Control Status Register
#define EVr_SERDES_SYSCLK_DET_RST_OFF    0x0040
#define EVr_SERDES_SYSCLK_DET_RST_ON     0x0060
#define EVr_SERDES_RXCLK_DCM_RST_OFF     0x0008
#define EVr_SERDES_RXCLK_DCM_RST_ON      0x000C
#define EVr_SERDES_SYSCLK_DCM_RST_OFF    0x0002
#define EVr_SERDES_SYSCLK_DCM_RST_ON     0x0003
#define EVr_SERDES_CPUCLK_DET_RB         0x0080
#define EVr_SERDES_SYSCLK_DET_RB         0x0010
#define EVr_SERDES_LAPIS_LOST_LOCK       0x0200


// BDDSCSR  BIBB DDS Control Status Register
#define EVr_BIBB_RC_REFCLK_EN     0x0006
#define EVr_BIBB_RC_REFCLK_DIS    0x0004

// BDDSINST  BIBB DDS Instruction Register
#define EVr_BIBB_DDS_SEL_REF		0x0800	// select the reference DDS (AD9956)
#define EVr_BIBB_DDS_SEL_MAIN		0x0A00	// select the main DDS (AD9912)
#define EVr_BIBB_DDS_INSTR_WE		0x0100	// write enable for instructions
#define EVr_BIBB_DDS_INSTR_RE		0x0100	// read enable for instructions
#define EVr_BIBB_DDS_FTW_INSTR		0x0014	// set the Frequency Tuning Word

// BCHSEL   BIBB participate group write control
#define EVr_BIBB_ENABLE_REG_PINLIST    		0x03
#define EVr_BIBB_DISABLE_REG_PINLIST   		0x02


// BCHSEL   BIBB participate group write control
#define EVr_BIBB_ALL_CHNL_SEL     		0xFFFFFFFF
#define EVr_BIBB_ALL_P_CHNL_SEL     		0x55555555
#define EVr_BIBB_ALL_N_CHNL_SEL     		0xAAAAAAAA
#define EVr_BIBB_ALL_TX_CHNL_SEL       		0x33333333
#define EVr_BIBB_ALL_P_TX_CHNL_SEL     		0x11111111
#define EVr_BIBB_ALL_N_TX_CHNL_SEL     		0x22222222
#define EVr_BIBB_ALL_RX_CHNL_SEL       		0xCCCCCCCC
#define EVr_BIBB_ALL_P_RX_CHNL_SEL     		0x44444444
#define EVr_BIBB_ALL_N_RX_CHNL_SEL     		0x88888888
#define EVr_BIBB_LAPIS1_ALL_CHNL_SEL   		0x0000FFFF
#define EVr_BIBB_LAPIS2_ALL_CHNL_SEL   		0xFFFF0000
#define EVr_BIBB_LAPIS1_ALL_P_CHNL_SEL   	0x00005555
#define EVr_BIBB_LAPIS2_ALL_P_CHNL_SEL   	0x55550000
#define EVr_BIBB_LAPIS1_ALL_TX_CHNL_SEL 	0x00001111
#define EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL 	0x00004444
#define EVr_BIBB_LAPIS2_ALL_TX_CHNL_SEL 	0x11110000
#define EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL 	0x44440000


// SCPUCSR  SERDES Cpu Control Status Register
#define EVr_SERDES_LAPIS_RSRC_BYPASS_EN    	0x0003
#define EVr_SERDES_LAPIS_RSRC_BYPASS_DIS   	0x0002
#define EVr_SERDES_LAPIS_MOON_CLOCKED_WR_EN	0x0030
#define EVr_SERDES_LAPIS_MOON_CLOCKED_WR_DIS	0x0020

// SLNCHCTL  SERDES Launch Control Register
#define EVr_SERDES_SLNCHCTL_CHNL_SELECT_OFFSET   	 4
#define EVr_SERDES_SLNCHCTL_RX_LAUNCH_TRIGGER	0x30000000
#define EVr_SERDES_SLNCHCTL_ALL_CHNL_SELECT_WE	0x0AA00AA0
#define EVr_SERDES_SLNCHCTL_RX3_LAUNCH_ENABLE	0x04000000
#define EVr_SERDES_SLNCHCTL_RX2_LAUNCH_ENABLE	0x01000000
#define EVr_SERDES_SLNCHCTL_RX1_LAUNCH_ENABLE	0x00400000
#define EVr_SERDES_SLNCHCTL_RX0_LAUNCH_ENABLE	0x00100000
#define EVr_SERDES_SLNCHCTL_RX_HALT_CPU		0x00040000
#define EVr_SERDES_SLNCHCTL_RX_HKA		0x00020000
#define EVr_SERDES_SLNCHCTL_RX_LAUNCH_CPU      	0x00010000
#define EVr_SERDES_SLNCHCTL_TX_LAUNCH_TRIGGER	0x00003000
#define EVr_SERDES_SLNCHCTL_TX3_LAUNCH_ENABLE	0x00000400
#define EVr_SERDES_SLNCHCTL_TX2_LAUNCH_ENABLE	0x00000100
#define EVr_SERDES_SLNCHCTL_TX1_LAUNCH_ENABLE	0x00000040
#define EVr_SERDES_SLNCHCTL_TX0_LAUNCH_ENABLE	0x00000010
#define EVr_SERDES_SLNCHCTL_TX_HALT_CPU		0x00000004
#define EVr_SERDES_SLNCHCTL_TX_HKA		0x00000002
#define EVr_SERDES_SLNCHCTL_TX_LAUNCH_CPU      	0x00000001

// SSDRCSR SD SDRAM control status register
#define EVr_SERDES_SDRAM_TX_MODE		0x0008
#define EVr_SERDES_SDRAM_CMP_MODE		0x000A
#define EVr_SERDES_SDRAM_ACQ_MODE		0x000C
#define EVr_SERDES_SDRAM_PRIME			0x0010

// STXDPCTL SD TX data path control
#define EVr_SERDES_TX_PRBS7_SELECT              0x00000004
#define EVr_SERDES_TX_PRBS15_SELECT             0x00000005
#define EVr_SERDES_TX_PRBS23_SELECT             0x00000006
#define EVr_SERDES_TX_PRBS31_SELECT             0x00000007

#define EVr_SERDES_TX_TRANSLATE_DISPARITY_ON	0x00000018     // bit 3 & 4
#define EVr_SERDES_TX_TRANSLATE_DISPARITY_OFF	0x00000010     // bit 4

#define EVr_SERDES_TX_TOGGLE_INIT_BIT_ZERO      0x00002000      // bit 13
#define EVr_SERDES_TX_TOGGLE_INIT_BIT_ONE       0x00003000      // bit 12 & 13

#define EVr_SERDES_TX_STATIC_SHIFT_WE           0x00000800      // bit 11
#define EVr_SERDES_TX_STATIC_SHIFT_MASK         0x000007E0      // bit 5:10

#define EVr_SERDES_TX_DIAG_OOB_EN               0x00004000      // bit 14
#define EVr_SERDES_TX_DIAG_OOB_EN_ON            0x0000C000      // bit 14 & 15 diag state of OOB (bit16) to Lodi
#define EVr_SERDES_TX_DIAG_OOB_EN_OFF           0x00008000      // bit 15 normal runtime path for OODB output to Lodi
#define EVr_SERDES_TX_DIAG_OOB_EN_WE            0x00008000      // bit 15 write enable

#define EVr_SERDES_TX_DIAG_OOB                  0x00010000      // bit 16
#define EVr_SERDES_TX_DIAG_OOB_ON               0x00030000      // bit 16 & 17 diag OOB active
#define EVr_SERDES_TX_DIAG_OOB_OFF              0x00020000      // bit 17 diag OOB NOT active
#define EVr_SERDES_TX_DIAG_OOB_WE               0x00020000      // bit 17 write enable

#define EVr_SERDES_TX_LODI_DIAG_ON              0x000C0000      // bit 18 & 19 diag TX output to Lodi - is used in conjunction with LODI_TX_CSR to allow diag setting of Lodi TX pins
#define EVr_SERDES_TX_LODI_DIAG_OFF             0x00080000      // bit 19

#define EVr_SERDES_TX_PRBS_INV_DIS              0x00300000      // bit 20 & 21 Disable PRBS inversion
#define EVr_SERDES_TX_PRBS_INV_EN               0x00200000      // bit 21 Enable PRBS inversion

// SRXDPCTL SD RX data path control
#define EVr_SERDES_RX_PRBS_INV_DIS              0x000C0000      // bit 18 & 19 Disable PRBS inversion
#define EVr_SERDES_RX_PRBS_INV_EN               0x00080000      // bit 19 Enable PRBS inversion
#define EVr_SERDES_RX_LODI_DIAG_ON              0x00020000
#define EVr_SERDES_RX_TRANSLATE_DISPARITY_ON    0x00018000
#define EVr_SERDES_RX_TRANSLATE_DISPARITY_OFF   0x00010000
#define EVr_SERDES_RX_TOGGLE_INIT_BIT_ONE       0x00006000
#define EVr_SERDES_RX_TOGGLE_INIT_BIT_ZERO      0x00004000
#define EVr_SERDES_RX_STATIC_SHIFT_WE           0x00001000
#define EVr_SERDES_RX_STATIC_SHIFT_MASK         0x00000FC0
#define EVr_SERDES_RX_COMPARE_MODE              0x00000020
#define EVr_SERDES_RX_BRAM_ACQ_MODE             0x00000028
#define EVr_SERDES_RX_SDRAM_ACQ_MODE            0x00000030
#define EVr_SERDES_RX_PRBS7_SELECT              0x00000004
#define EVr_SERDES_RX_PRBS15_SELECT             0x00000005
#define EVr_SERDES_RX_PRBS23_SELECT             0x00000006
#define EVr_SERDES_RX_PRBS31_SELECT             0x00000007


// SRXLNCHST  SERDES Launch Status Register
#define EVr_SERDES_RX_READY_FOR_LAUNCH	  	0x0001
#define EVr_SERDES_RX_LAUNCH_STATUS_HKA	  	0x000C
#define EVr_SERDES_RX_SEGMGR_STATE  		0x000E
#define EVr_SERDES_RX_CURRENT_SEGORD_ADDR  	0x3FF0

// STXLNCHST  SERDES Launch Status Register
#define EVr_SERDES_TX_READY_FOR_LAUNCH	  	0x0001
#define EVr_SERDES_TX_LAUNCH_STATUS_HKA	  	0x000C
#define EVr_SERDES_TX_SEGMGR_STATE  		0x000E
#define EVr_SERDES_TX_CURRENT_SEGORD_ADDR  	0x3FF0

// SDCMST  SERDES DCM Status Register
#define EVr_SERDES_DCM_STATUS_RESET	  	0x00006DB6
#define EVr_SERDES_DCM_STATUS_GOOD	  	0x00001249


// BPEST  BIBB Busy Status Register
#define EVr_BIBB_ANY_BUSY		0x80000000
#define EVr_BIBB_CPU_FIFO_NOT_EMPTY	0x00000800
#define EVr_BIBB_DUT_SITE_ON		0x00000400
#define EVr_BIBB_PMU_BUSY		0x00000200
#define EVr_BIBB_DDS_BUSY		0x00000080
#define EVr_BIBB_SD_BUSY		0x00000020
#define EVr_BIBB_ADC_MUX_BUSY		0x00000010
#define EVr_BIBB_ADC_BUSY		0x00000008
#define EVr_BIBB_DAC_BUSY		0x00000004
#define EVr_BIBB_CAL_RLY_BUSY		0x00000002
#define EVr_BIBB_DUT_RLY_BUSY		0x00000001


//  STRACKDLY  SD Tracking delay
#define EVr_SERDES_TRACKING_SEL_SELF     0x08000000
#define EVr_SERDES_TRACKING_SEL_OTHER    0x0C000000
#define EVr_SERDES_TRACKING_LAT_WE       0x00001000
#define EVr_SERDES_TRACKING_LAT_MASK     0x00000FFF

// Some HSIO register-centric constants
#define	MOON16_TX_PHASE    0		// a simple starting point
#define HSIO_SYSCLK_DIV2   2		// default sysclk divider setting
#define HSIO_TXFIFO_WRCNT  0		// default fifo counter offset
#define HSIO_TXFIFO_RDCNT  3		// default fifo counter offset

// SERRORST - SD fail status
#define EVr_SERRORST_SD_FAIL_STATUS0		0x00000001
#define EVr_SERRORST_SD_FAIL_STATUS1		0x00000002
#define EVr_SERRORST_SD_FAIL_STATUS2		0x00000004
#define EVr_SERRORST_SD_FAIL_STATUS3		0x00000008
#define EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW0	0x00000010
#define EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW1	0x00000020
#define EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW2	0x00000040
#define EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW3	0x00000080
#define EVr_SERRORST_SD_CMP_FIFO_OVERFLOW0	0x00000100
#define EVr_SERRORST_SD_CMP_FIFO_OVERFLOW1	0x00000200
#define EVr_SERRORST_SD_CMP_FIFO_OVERFLOW2	0x00000400
#define EVr_SERRORST_SD_CMP_FIFO_OVERFLOW3	0x00000800
#define EVr_SERRORST_SD_MATCH_TIMEOUT0		0x00001000
#define EVr_SERRORST_SD_MATCH_TIMEOUT1		0x00002000
#define EVr_SERRORST_SD_MATCH_TIMEOUT2		0x00004000
#define EVr_SERRORST_SD_MATCH_TIMEOUT3		0x00008000
#define EVr_SERRORST_SD_LAPIS_CDRLOCK		0x00010000
#define EVr_SERRORST_SD_LAPIS_SIGDET		0x00020000
#define EVr_SERRORST_SD_TRACK_ERROR         0x00040000
#define EVr_SERRORST_SD_SDRAM_CPU_FAULT		0x00080000
#define EVr_SERRORST_SD_SDRAM_CPU_FAULT_WE	0x00100000
#define EVr_SERRORST_SD_SYNC_TIMEOUT0       0x00200000
#define EVr_SERRORST_SD_SYNC_TIMEOUT1       0x00400000
#define EVr_SERRORST_SD_SYNC_TIMEOUT2       0x00800000
#define EVr_SERRORST_SD_SYNC_TIMEOUT3       0x01000000

// SSYNCFND - Sync found
#define EVr_SSYNCFND_SD_SYNC_FOUND		0x00000001
#define EVr_SSYNCFND_SD_SYNC_OFFSET		0x000001E0
#define EVr_SSYNCFND_SD_SYNC_COUNT		0xFFFFFE00

// SMCHFNDCTL - match found control
#define EVr_SMCHFNDCTL_SD_MCH_FND_IND		0x0000001F
#define EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE	0x00000020
#define EVr_SMCHFNDCTL_SD_MCH_FND_MODE    	0x00000040
#define EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE	0x00000080
#define EVr_SMCHFNDCTL_SD_MCH_FND_CNT		0x00003F00
#define EVr_SMCHFNDCTL_SD_MCH_OVERFLOW		0x00004000

// SMCHFNDD1 - match found data 1
#define EVr_SMCHFNDD1_SD_MCH_FOUND          0x00000001
#define EVr_SMCHFNDD1_SD_MCH_SEGORD_ADDR    0x000007FE

// SJITTERCSR - jitter control status
#define EVr_SJITTERCSR_SD_JITTER_DEPTH_WE       0x00002000
#define EVr_SJITTERCSR_SD_JITTER_EN             0x00004000
#define EVr_SJITTERCSR_SD_JITTER_EN_WE          0x00008000
#define EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL     0x00010000
#define EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL_WE  0x00020000
#define EVr_SJITTERCSR_SD_JITTER_DN_PHASE       0x00040000
#define EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE    0x00080000
#define EVr_SJITTERCSR_SD_JITTER_BUSY           0x00100000

// SDONEST  SERDES DONE Status Register
#define EVr_SDONEST_SD_RX_DONE	  		0x00000002
#define EVr_SDONEST_SD_TX_DONE	  		0x00000001

// BFAULT  Losi Fault Status Register
#define EVr_BFAULT_ANY_FAULT	  		0x80000000
#define EVr_BFAULT_PWR_FAULT	  		0x00000300

//
#define EVr_LOTXPRPKSD_PPMU_EMPHASIS_MASK 0x1F
#define EVr_LORXEQHYS_PPMU_EQUALIZER_WR   0x8

#define HSIO_PPMU_ICLAMP_ENA        0xC000
#define HSIO_PPMU_ICLAMP_DIS        0x8000
#define HSIO_PPMU_VCLAMP_ENA        0x0C00
#define HSIO_PPMU_VCLAMP_DIS        0x0800
#define HSIO_PPMU_VFORCE_MODE       0x0002
#define HSIO_PPMU_IFORCE_MODE       0x0003
#define HSIO_PPMU_IMEAS_MODE        0x000C
#define HSIO_PPMU_VMEAS_MODE        0x0008
#define HSIO_PPMU_LOOP_ENA          0x30
#define HSIO_PPMU_LOOP_DIS          0x20
#define HSIO_PPMUDRV_CONN           0x4A00
#define HSIO_PPMUDRV_DIS_CONN       0x4800
#define HSIO_PPMUCFG_SENSE_REMOTE   0x20F0
#define HSIO_PPMUCFG_SENSE_LOCAL    0x30F0
#define HSIO_CHDIAG_SENSE_REMOTE    0x1000
#define HSIO_CHDIAG_SENSE_LOCAL     0x1800
#define HSIO_IRANGE_WE              0x100
#define HSIO_IRANGE_MASK            0x0FF
#define HSIO_8UA_IRANGE             0x02
#define HSIO_32MA_IRANGE            0x80
#define HSIO_8MA_IRANGE             0x40
#define HSIO_ICLAMP_ENA_MASK        0x4000

#define HSIO_CPU_FIFO_NOT_EMPTY     0x0800
#define HSIO_DUT_RLY_BUSY           0x00000001
#define HSIO_DAC_BUSY               0x00000004
#define HSIO_ADC_BUSY               0x00000008
#define HSIO_DDS_BUSY               0x00000080
#define HSIO_ANY_BUSY               0x80000000

#define HSIO_LEVEL_DAC_DELAY    100e-6      // Wait the final number from hardware team


// LODI_TX_OOBCTRL register controls Transmitter Out OF Band and Level Shift Logic
#define LODI_OOB_DINH_EN                (BIT_0 << 0)
#define LODI_OOB_DINH_ON                (BIT_0 << 1)
#define LODI_OOB_DINH_ON_WE             (BIT_0 << 2)
#define LODI_OOB_LVL_SHIFTPOL           (BIT_0 << 3)
#define LODI_OOB_LVL_MSHIFTON           (BIT_0 << 4)
#define LODI_OOB_LVL_PSHIFTPON          (BIT_0 << 5)
#define LODI_OOB_LVL_SHIFT_WE           (BIT_0 << 6)
#define LODI_OOB_LVL_SHIFT_MASK         ( LODI_OOB_LVL_SHIFTPOL | LODI_OOB_LVL_MSHIFTON | LODI_OOB_LVL_PSHIFTPON )

// LODI_TX_CSR - Transmitter Control Status register

#define LODI_TX_CSR_DRV_SEL_MASK        0x03
#define LODI_TX_CSR_DRV_SEL_DRV1        0x00        // DHI signal from Columbus formatter
#define LODI_TX_CSR_DRV_SEL_DRV2        0x01        // FPGA SERDES data, high speed
#define LODI_TX_CSR_DRV_SEL_SAMPOUT     0x02        // debug mode, Drive signal is by SAMPOUT from TMU sel by LODI_OSC_CNFG_4 register
#define LODI_TX_CSR_DRV_SEL_DATA2       0x03        // Loopback mode. Allows DUT data rx by zero threshold comparator to be re-tx back to DUT
#define LODI_TX_CSR_DRV_SEL_WE          (BIT_0 << 2)


#define HSIO_VOLT_MEA_CFG               0x208   //sense enble , no buff sel, MV
#define HSIO_VOLT_DFT_GND               0x180   // HiZ
#define HSIO_VOLT_MEA_GND               0x1C0   // DUT Gnd
#define HSIO_VOLT_MEA_SET               0x342   // default volt measure settle time 25 uSec

#define HSIO_CURR_MEA_CFG               0x20C   // sense enable, no buf sel, MI
#define HSIO_CURR_DFT_GND               0x100   // HiZ
#define HSIO_CURR_MEA_GND               0x140   // Chip Gnd
#define HSIO_CURR_MEA_SET               0x5000  // default current measure settle time 150 uSec

// HSIO specific
#define HSIO_PPMU_IR1_RANGE             0x0002
#define HSIO_PPMU_IR6_RANGE             0x0040
#define HSIO_PPMU_IR7_RANGE             0x0080
#define HSIO_PPMU_IRANGE_MASK           0x00FF
#define HSIO_PPMU_VRANGE_MASK           0x0018
#define HSIO_PPMU_VR1_RANGE             0x0010

#define HSIO_PPMU_VR1_H                 6.5      // fix fix fix ??? wait FW update RDBU
#define HSIO_PPMU_VR1_L                 -1.5
#define HSIO_PPMU_VR1_M                 2.5
#define HSIO_MAX_MEASURE_SAMPLE         1024


#define HSIO_RELAY_MASK                 0x1
#define HSIO_DUT_RLY_DC                 0x3
#define HSIO_DUT_RLY_AC                 0x2
#define HSIO_ENA_OOB                    0x3C000
#define HSIO_DIS_OOB                    0x28000
#define HSIO_OOB_MASK                   0x14000
#define HSIO_COUPLING_MASK              0x1

#define HSIO_DIS_PPMU_FORCE             0x800
#define HSIO_DIS_PPMU_SENSE             0x3000

#define HSIO_PPMU_SENSE_TIGHT           0x30
#define HSIO_PPMU_SENSE_LOCAL           0x30F0
#define HSIO_PPMU_SENSE_REMOTE          0x20F0

#define HSIO_PPMU_SENSE_TIGHT_MASK      0x10
#define HSIO_PPMU_SENSE_LOCAL_MASK      0x40
#define HSIO_FSCOMP_DFLT                0x1454

#define HSIO_Sel_CPU_HIZ                0x800
#define HSIO_Sel_RT_HIZ                 0xC00
#define HSIO_VTERM_DFLT                 (0.750)

#define HSIO_SLV_DUT_SAFE_EN            0x3
#define HSIO_SLV_DUT_SAFE_DIS           0x2


#endif // #ifndef HSIO_REG_BIT_VALUES_H
