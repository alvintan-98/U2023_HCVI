#ifndef rt_addr_DEFINED
#define rt_addr_DEFINED


#ifdef __cplusplus
extern "C" {
#endif

/* 
 * dave scott decoded ABC registers as:
 * timerA -- 5110xxxx
 * timerB -- 5114xxxx
 * status -- 5118xxxx
 * syncre -- 511cxxxx
 *
 * originally maine decode the registers as:
 * timerA -- 5110xxxx
 * timerB -- 5111xxxx
 * status -- 5112xxxx
 * syncre -- 5113xxxx
 * 
 * NOTE: ABOVE ADDRESS ARE I960 BYTE ADDRESS, TO COVERT TO ADDRESS
 *       MACROS BELOW (WORD ADDRESS), NEED TO RIGHT SHIFT 2 BITS.
 */

/*
 * 7/8/98 v.39 by Steve Leonard
 * 6/29/00 Lan Hu reorders the listing.
 * For detail description of each register/memory, refer to KALOS I
 *		Bitchart.
 */


/**********************************************************************
 * Analog Bus Controller
 **********************************************************************/
	
/* addresses 0x00000:0x30000, registers */

  #define A_ABC_TIMER_A                    0x00000
  #define M_ABC_TIMER_A                    0xffffffff
  #define S_ABC_TIMER_A                    0x0001

  #define A_ABC_TIMER_B                    0x10000
  #define M_ABC_TIMER_B                    0xffffffff
  #define S_ABC_TIMER_B                    0x0001

  #define A_ABC_STATUS                     0x20000
  #define M_ABC_STATUS                     0x00ff
  #define S_ABC_STATUS                     0x0001

  #define A_ABC_SYNC_CTRL                  0x30000
  #define M_ABC_SYNC_CTRL                  0x000f
  #define S_ABC_SYNC_CTRL                  0x0001

/**********************************************************************
 * Global
 **********************************************************************/

/* addresses 0x0000:0x0008, registers */

  #define A_RESET                          0x0000
  #define M_RESET                          0x0007
  #define S_RESET                          0x0001

  #define A_CHAN_FP_RESET                  0x0001
  #define M_CHAN_FP_RESET                  0x0001
  #define S_CHAN_FP_RESET                  0x0001

  #define A_CHAN_REG                       0x0002
  #define M_CHAN_REG                       0x007f
  #define S_CHAN_REG                       0x0001

  #define A_CHAN_REG_EN                    0x0003
  #define M_CHAN_REG_EN                    0x0001
  #define S_CHAN_REG_EN                    0x0001

  #define A_INVERT_RB                      0x0004
  #define M_INVERT_RB                      0x0001
  #define S_INVERT_RB                      0x0001

  #define A_PG_START                       0x0005
  #define M_PG_START                       0x0001
  #define S_PG_START                       0x0001

  #define A_PG_STOP                        0x0006
  #define M_PG_STOP                        0x0001
  #define S_PG_STOP                        0x0001

  #define A_START_CYC_PER                  0x0007
  #define M_START_CYC_PER                  0x0001
  #define S_START_CYC_PER                  0x0001

  #define A_BIT_BUCKET                     0x0008
  #define M_BIT_BUCKET                     0x0001
  #define S_BIT_BUCKET                     0x0001

/**********************************************************************
 * ANALOG CONTROLLER
 **********************************************************************/

/* addresses 0x000a:0x001b, registers */

  #define A_ANC_STATUS                     0x000a
  #define M_ANC_STATUS                     0x0001
  #define S_ANC_STATUS                     0x0001

  #define A_ANC_SW_CTRL                    0x000b
  #define M_ANC_SW_CTRL                    0x00ff
  #define S_ANC_SW_CTRL                    0x0001

  #define A_ANC_LVL_CTRL                   0x000c
  #define M_ANC_LVL_CTRL                   0x00ff
  #define S_ANC_LVL_CTRL                   0x0001

  #define A_ANC_LVL_CLK                    0x000d
  #define M_ANC_LVL_CLK                    0x007f
  #define S_ANC_LVL_CLK                    0x0001

  #define A_ANC_LVL_DIAG                   0x000e
  #define M_ANC_LVL_DIAG                   0x01ff
  #define S_ANC_LVL_DIAG                   0x0001

  #define A_ANC_LVL_COUNT                  0x000f
  #define M_ANC_LVL_COUNT                  0x01ff
  #define S_ANC_LVL_COUNT                  0x0001

  #define A_ANC_ADC_CTRL                   0x0010
  #define M_ANC_ADC_CTRL                   0x0007
  #define S_ANC_ADC_CTRL                   0x0001

  #define A_ANC_ADC_STATUS                 0x0011
  #define M_ANC_ADC_STATUS                 0x0007
  #define S_ANC_ADC_STATUS                 0x0001

  #define A_ANC_ADC_HI                     0x0012
  #define M_ANC_ADC_HI                     0xffff
  #define S_ANC_ADC_HI                     0x0001

  #define A_ANC_ADC_LO                     0x0013
  #define M_ANC_ADC_LO                     0xffff
  #define S_ANC_ADC_LO                     0x0001

  #define A_ANC_ADC_BURST_CNT              0x0014
  #define M_ANC_ADC_BURST_CNT              0x01ff
  #define S_ANC_ADC_BURST_CNT              0x0001

  #define A_ANC_ADC_SPEED                  0x0015
  #define M_ANC_ADC_SPEED                  0xffff
  #define S_ANC_ADC_SPEED                  0x0001

  #define A_ANC_TEMP_MUX_SEL               0x0016
  #define M_ANC_TEMP_MUX_SEL               0x003f
  #define S_ANC_TEMP_MUX_SEL               0x0001

  #define A_ANC_ALRM_REG                   0x0017
  #define M_ANC_ALRM_REG                   0x000f
  #define S_ANC_ALRM_REG                   0x0001

  #define A_ANC_DPS_MEAS_MUX_SEL           0x0018
  #define M_ANC_DPS_MEAS_MUX_SEL           0x000f
  #define S_ANC_DPS_MEAS_MUX_SEL           0x0001

  #define A_ANC_BDZ_CTRL_SEL               0x0019
  #define M_ANC_BDZ_CTRL_SEL               0x0007
  #define S_ANC_BDZ_CTRL_SEL               0x0001

  #define A_ANC_ADC_TEST_REG               0x001a
  #define M_ANC_ADC_TEST_REG               0xffff
  #define S_ANC_ADC_TEST_REG               0x0001

  #define A_ANC_ADC_AVERAGE_CNT            0x001b
  #define M_ANC_ADC_AVERAGE_CNT            0x01ff
  #define S_ANC_ADC_AVERAGE_CNT            0x0001

/* address 0x001e, register */

  #define A_ANC_CAL_RLOAD_SEL              0x001e
  #define M_ANC_CAL_RLOAD_SEL              0x001f
  #define S_ANC_CAL_RLOAD_SEL              0x0001 

/* addresses 0x0020:0x0024, registers */

  #define A_ANC_VP_MAP_REG0                0x0020
  #define M_ANC_VP_MAP_REG0                0xffff
  #define S_ANC_VP_MAP_REG0                0x0001

  #define A_ANC_VP_MAP_REG1                0x0021
  #define M_ANC_VP_MAP_REG1                0xffff
  #define S_ANC_VP_MAP_REG1                0x0001

  #define A_ANC_VP_MAP_REG2                0x0022
  #define M_ANC_VP_MAP_REG2                0xffff
  #define S_ANC_VP_MAP_REG2                0x0001

  #define A_ANC_VP_MAP_REG3                0x0023
  #define M_ANC_VP_MAP_REG3                0xffff
  #define S_ANC_VP_MAP_REG3                0x0001

  #define A_ANC_PAC_BUSY                   0x0024
  #define M_ANC_PAC_BUSY                   0x0001
  #define S_ANC_PAC_BUSY                   0x0001

/* addresses 0x0030:0x003b, registers */

  #define A_ANC_SSET_PTR_REG0              0x0030
  #define M_ANC_SSET_PTR_REG0              0xffff
  #define S_ANC_SSET_PTR_REG0              0x0001

  #define A_ANC_SSET_PTR_REG1              0x0031
  #define M_ANC_SSET_PTR_REG1              0xffff
  #define S_ANC_SSET_PTR_REG1              0x0001

  #define A_ANC_SSET_PTR_REG2              0x0032
  #define M_ANC_SSET_PTR_REG2              0xffff
  #define S_ANC_SSET_PTR_REG2              0x0001

  #define A_ANC_SSET_PTR_REG3              0x0033
  #define M_ANC_SSET_PTR_REG3              0xffff
  #define S_ANC_SSET_PTR_REG3              0x0001

  #define A_ANC_SSET_PTR_REG4              0x0034
  #define M_ANC_SSET_PTR_REG4              0xffff
  #define S_ANC_SSET_PTR_REG4              0x0001

  #define A_ANC_SSET_PTR_REG5              0x0035
  #define M_ANC_SSET_PTR_REG5              0xffff
  #define S_ANC_SSET_PTR_REG5              0x0001

  #define A_ANC_SSET_PTR_REG6              0x0036
  #define M_ANC_SSET_PTR_REG6              0xffff
  #define S_ANC_SSET_PTR_REG6              0x0001

  #define A_ANC_SSET_PTR_REG7              0x0037
  #define M_ANC_SSET_PTR_REG7              0xffff
  #define S_ANC_SSET_PTR_REG7              0x0001

  #define A_ANC_SSET_PTR_REG8              0x0038
  #define M_ANC_SSET_PTR_REG8              0xffff
  #define S_ANC_SSET_PTR_REG8              0x0001

  #define A_ANC_SSET_PTR_REG9              0x0039
  #define M_ANC_SSET_PTR_REG9              0xffff
  #define S_ANC_SSET_PTR_REG9              0x0001

  #define A_ANC_SSET_PTR_REG10             0x003a
  #define M_ANC_SSET_PTR_REG10             0xffff
  #define S_ANC_SSET_PTR_REG10             0x0001

  #define A_ANC_SSET_PTR_REG11             0x003b
  #define M_ANC_SSET_PTR_REG11             0xffff
  #define S_ANC_SSET_PTR_REG11             0x0001

/* addresses 0x0040:0x004b, registers */

  #define A_ANC_LSET_PTR_REG0              0x0040
  #define M_ANC_LSET_PTR_REG0              0xffff
  #define S_ANC_LSET_PTR_REG0              0x0001

  #define A_ANC_LSET_PTR_REG1              0x0041
  #define M_ANC_LSET_PTR_REG1              0xffff
  #define S_ANC_LSET_PTR_REG1              0x0001

  #define A_ANC_LSET_PTR_REG2              0x0042
  #define M_ANC_LSET_PTR_REG2              0xffff
  #define S_ANC_LSET_PTR_REG2              0x0001

  #define A_ANC_LSET_PTR_REG3              0x0043
  #define M_ANC_LSET_PTR_REG3              0xffff
  #define S_ANC_LSET_PTR_REG3              0x0001

  #define A_ANC_LSET_PTR_REG4              0x0044
  #define M_ANC_LSET_PTR_REG4              0xffff
  #define S_ANC_LSET_PTR_REG4              0x0001

  #define A_ANC_LSET_PTR_REG5              0x0045
  #define M_ANC_LSET_PTR_REG5              0xffff
  #define S_ANC_LSET_PTR_REG5              0x0001

  #define A_ANC_LSET_PTR_REG6              0x0046
  #define M_ANC_LSET_PTR_REG6              0xffff
  #define S_ANC_LSET_PTR_REG6              0x0001

  #define A_ANC_LSET_PTR_REG7              0x0047
  #define M_ANC_LSET_PTR_REG7              0xffff
  #define S_ANC_LSET_PTR_REG7              0x0001

  #define A_ANC_LSET_PTR_REG8              0x0048
  #define M_ANC_LSET_PTR_REG8              0xffff
  #define S_ANC_LSET_PTR_REG8              0x0001

  #define A_ANC_LSET_PTR_REG9              0x0049
  #define M_ANC_LSET_PTR_REG9              0xffff
  #define S_ANC_LSET_PTR_REG9              0x0001

  #define A_ANC_LSET_PTR_REG10             0x004a
  #define M_ANC_LSET_PTR_REG10             0xffff
  #define S_ANC_LSET_PTR_REG10             0x0001

  #define A_ANC_LSET_PTR_REG11             0x004b
  #define M_ANC_LSET_PTR_REG11             0xffff
  #define S_ANC_LSET_PTR_REG11             0x0001

/* addresses 0x0050:0x0055, registers */

  #define A_DPS0_CTRL                      0x0050
  #define M_DPS0_CTRL                      0xffff
  #define S_DPS0_CTRL                      0x0001

  #define A_DPS1_CTRL                      0x0051
  #define M_DPS1_CTRL                      0xffff
  #define S_DPS1_CTRL                      0x0001

  #define A_DPS2_CTRL                      0x0052
  #define M_DPS2_CTRL                      0xffff
  #define S_DPS2_CTRL                      0x0001

  #define A_DPS3_CTRL                      0x0053
  #define M_DPS3_CTRL                      0xffff
  #define S_DPS3_CTRL                      0x0001

  #define A_CH_CLAMP_MUX_SEL               0x0054
  #define M_CH_CLAMP_MUX_SEL               0xffff
  #define S_CH_CLAMP_MUX_SEL               0x0001

  #define A_ANC_DPS_PMU_MUX_SEL            0x0055
  #define M_ANC_DPS_PMU_MUX_SEL            0xffff
  #define S_ANC_DPS_PMU_MUX_SEL            0x0001

/* addresses 0x0060:0x006f, registers */

  #define A_LB_REG0                        0x0060
  #define M_LB_REG0                        0xffff
  #define S_LB_REG0                        0x0001

  #define A_LB_REG1                        0x0061
  #define M_LB_REG1                        0xffff
  #define S_LB_REG1                        0x0001

  #define A_LB_REG2                        0x0062
  #define M_LB_REG2                        0xffff
  #define S_LB_REG2                        0x0001

  #define A_LB_REG3                        0x0063
  #define M_LB_REG3                        0xffff
  #define S_LB_REG3                        0x0001

  #define A_LB_REG4                        0x0064
  #define M_LB_REG4                        0xffff
  #define S_LB_REG4                        0x0001

  #define A_LB_REG5                        0x0065
  #define M_LB_REG5                        0xffff
  #define S_LB_REG5                        0x0001

  #define A_LB_REG6                        0x0066
  #define M_LB_REG6                        0xffff
  #define S_LB_REG6                        0x0001

  #define A_LB_REG7                        0x0067
  #define M_LB_REG7                        0xffff
  #define S_LB_REG7                        0x0001

  #define A_LB_REG8                        0x0068
  #define M_LB_REG8                        0xffff
  #define S_LB_REG8                        0x0001

  #define A_LB_REG9                        0x0069
  #define M_LB_REG9                        0xffff
  #define S_LB_REG9                        0x0001

  #define A_LB_REGA                        0x006a
  #define M_LB_REGA                        0xffff
  #define S_LB_REGA                        0x0001

  #define A_LB_REGB                        0x006b
  #define M_LB_REGB                        0xffff
  #define S_LB_REGB                        0x0001

  #define A_LB_REGC                        0x006c
  #define M_LB_REGC                        0xffff
  #define S_LB_REGC                        0x0001

  #define A_LB_REGD                        0x006d
  #define M_LB_REGD                        0xffff
  #define S_LB_REGD                        0x0001

  #define A_LB_REGE                        0x006e
  #define M_LB_REGE                        0xffff
  #define S_LB_REGE                        0x0001

  #define A_LB_REGF                        0x006f
  #define M_LB_REGF                        0xffff
  #define S_LB_REGF                        0x0001

/* addresses 0x0100:0x010d, registers, OVERLAP (two 0x010a) */

  #define A_PMU_FRC_MODE                   0x0100
  #define M_PMU_FRC_MODE                   0x0003
  #define S_PMU_FRC_MODE                   0x0001

  #define A_PMU_MEAS_MODE                  0x0101
  #define M_PMU_MEAS_MODE                  0x0007
  #define S_PMU_MEAS_MODE                  0x0001

  #define A_PMU_COMPENSATION               0x0102
  #define M_PMU_COMPENSATION               0x0007
  #define S_PMU_COMPENSATION               0x0001

  #define A_PMU_DAC_BUMP_VAL               0x0103
  #define M_PMU_DAC_BUMP_VAL               0xffff
  #define S_PMU_DAC_BUMP_VAL               0x0001

  #define A_PMU_CLAMP                      0x0104
  #define M_PMU_CLAMP                      0x0001
  #define S_PMU_CLAMP                      0x0001

  #define A_PMU_CAL_MODE_SEL               0x0105
  #define M_PMU_CAL_MODE_SEL               0x0007
  #define S_PMU_CAL_MODE_SEL               0x0001

  #define A_PMU_ADC_GAIN_SEL               0x0106
  #define M_PMU_ADC_GAIN_SEL               0x0001
  #define S_PMU_ADC_GAIN_SEL               0x0001

  #define A_PMU_CAL_KELVIN_SEL             0x0107
  #define M_PMU_CAL_KELVIN_SEL             0x0001
  #define S_PMU_CAL_KELVIN_SEL             0x0001

  #define A_PMU_DAC_BUMP_UP                0x0108
  #define M_PMU_DAC_BUMP_UP                0x0001
  #define S_PMU_DAC_BUMP_UP                0x0001

  #define A_PMU_DAC_BUMP_DW                0x0109
  #define M_PMU_DAC_BUMP_DW                0x0001
  #define S_PMU_DAC_BUMP_DW                0x0001

  #define A_PMU_DAC_VAL                    0x010a
  #define M_PMU_DAC_VAL                    0xffff
  #define S_PMU_DAC_VAL                    0x0001

  #define A_PMU_ADC_VAL                    0x010a
  #define M_PMU_ADC_VAL                    0xffff
  #define S_PMU_ADC_VAL                    0x0001

  #define A_PMU_IRANGE                     0x010b
  #define M_PMU_IRANGE                     0x0007
  #define S_PMU_IRANGE                     0x0001

  #define A_PMU_CMR_DAC0                   0x010c
  #define M_PMU_CMR_DAC0                   0x00ff
  #define S_PMU_CMR_DAC0                   0x0001

  #define A_PMU_CMR_DAC1                   0x010d
  #define M_PMU_CMR_DAC1                   0x00ff
  #define S_PMU_CMR_DAC1                   0x0001

/* addresses 0x0110:0x0117, registers */

  #define A_PMU_CAL_DAC0                   0x0110
  #define M_PMU_CAL_DAC0                   0x0fff
  #define S_PMU_CAL_DAC0                   0x0001

  #define A_PMU_CAL_DAC1                   0x0111
  #define M_PMU_CAL_DAC1                   0x0fff
  #define S_PMU_CAL_DAC1                   0x0001

  #define A_PMU_CAL_DAC2                   0x0112
  #define M_PMU_CAL_DAC2                   0x0fff
  #define S_PMU_CAL_DAC2                   0x0001

  #define A_PMU_CAL_DAC3                   0x0113
  #define M_PMU_CAL_DAC3                   0x0fff
  #define S_PMU_CAL_DAC3                   0x0001

  #define A_PMU_CAL_DAC4                   0x0114
  #define M_PMU_CAL_DAC4                   0x0fff
  #define S_PMU_CAL_DAC4                   0x0001

  #define A_PMU_CAL_DAC5                   0x0115
  #define M_PMU_CAL_DAC5                   0x0fff
  #define S_PMU_CAL_DAC5                   0x0001

  #define A_PMU_CAL_DAC6                   0x0116
  #define M_PMU_CAL_DAC6                   0x0fff
  #define S_PMU_CAL_DAC6                   0x0001

  #define A_PMU_CAL_DAC7                   0x0117
  #define M_PMU_CAL_DAC7                   0x0fff
  #define S_PMU_CAL_DAC7                   0x0001

/* address 0x0200, memory, size 256 = 0x0100 */

  #define A_ANC_ADC_VAL_RAM                0x0200
  #define M_ANC_ADC_VAL_RAM                0xffff
  #define S_ANC_ADC_VAL_RAM                256

/* addresses 0x1000:0x1070, memories, size 512 = 0x0200 */

  #define A_ANC_LSET_VIH_OFFSET            0x1000
  #define M_ANC_LSET_VIH_OFFSET            0xffff
  #define S_ANC_LSET_VIH_OFFSET            512

  #define A_ANC_LSET_VIL_OFFSET            0x1010
  #define M_ANC_LSET_VIL_OFFSET            0xffff
  #define S_ANC_LSET_VIL_OFFSET            512

  #define A_ANC_LSET_VOH_OFFSET            0x1020
  #define M_ANC_LSET_VOH_OFFSET            0xffff
  #define S_ANC_LSET_VOH_OFFSET            512

  #define A_ANC_LSET_VOL_OFFSET            0x1030
  #define M_ANC_LSET_VOL_OFFSET            0xffff
  #define S_ANC_LSET_VOL_OFFSET            512

  #define A_ANC_LSET_IOH_OFFSET            0x1040
  #define M_ANC_LSET_IOH_OFFSET            0xffff
  #define S_ANC_LSET_IOH_OFFSET            512

  #define A_ANC_LSET_IOL_OFFSET            0x1050
  #define M_ANC_LSET_IOL_OFFSET            0xffff
  #define S_ANC_LSET_IOL_OFFSET            512

  #define A_ANC_LSET_VTH_OFFSET            0x1060
  #define M_ANC_LSET_VTH_OFFSET            0xffff
  #define S_ANC_LSET_VTH_OFFSET            512

  #define A_ANC_LSET_VIHH_OFFSET           0x1070
  #define M_ANC_LSET_VIHH_OFFSET           0xffff
  #define S_ANC_LSET_VIHH_OFFSET           512

/* address 0x2000:0x2070, memories, size 512 = 0x0200 */

  #define A_ANC_LSET_VIH_GAIN              0x2000
  #define M_ANC_LSET_VIH_GAIN              0xffff
  #define S_ANC_LSET_VIH_GAIN              512

  #define A_ANC_LSET_VIL_GAIN              0x2010
  #define M_ANC_LSET_VIL_GAIN              0xffff
  #define S_ANC_LSET_VIL_GAIN              512

  #define A_ANC_LSET_VOH_GAIN              0x2020
  #define M_ANC_LSET_VOH_GAIN              0xffff
  #define S_ANC_LSET_VOH_GAIN              512

  #define A_ANC_LSET_VOL_GAIN              0x2030
  #define M_ANC_LSET_VOL_GAIN              0xffff
  #define S_ANC_LSET_VOL_GAIN              512

  #define A_ANC_LSET_IOH_GAIN              0x2040
  #define M_ANC_LSET_IOH_GAIN              0xffff
  #define S_ANC_LSET_IOH_GAIN              512

  #define A_ANC_LSET_IOL_GAIN              0x2050
  #define M_ANC_LSET_IOL_GAIN              0xffff
  #define S_ANC_LSET_IOL_GAIN              512

  #define A_ANC_LSET_VTH_GAIN              0x2060
  #define M_ANC_LSET_VTH_GAIN              0xffff
  #define S_ANC_LSET_VTH_GAIN              512

  #define A_ANC_LSET_VIHH_GAIN             0x2070
  #define M_ANC_LSET_VIHH_GAIN             0xffff
  #define S_ANC_LSET_VIHH_GAIN             512

/* addresses 0x3000:0x3070, memories, size 512 = 0x0200 */

  #define A_ANC_LSET_VIH_VAL               0x3000
  #define M_ANC_LSET_VIH_VAL               0xffff
  #define S_ANC_LSET_VIH_VAL               512

  #define A_ANC_LSET_VIL_VAL               0x3010
  #define M_ANC_LSET_VIL_VAL               0xffff
  #define S_ANC_LSET_VIL_VAL               512

  #define A_ANC_LSET_VOH_VAL               0x3020
  #define M_ANC_LSET_VOH_VAL               0xffff
  #define S_ANC_LSET_VOH_VAL               512

  #define A_ANC_LSET_VOL_VAL               0x3030
  #define M_ANC_LSET_VOL_VAL               0xffff
  #define S_ANC_LSET_VOL_VAL               512

  #define A_ANC_LSET_IOH_VAL               0x3040
  #define M_ANC_LSET_IOH_VAL               0xffff
  #define S_ANC_LSET_IOH_VAL               512

  #define A_ANC_LSET_IOL_VAL               0x3050
  #define M_ANC_LSET_IOL_VAL               0xffff
  #define S_ANC_LSET_IOL_VAL               512

  #define A_ANC_LSET_VTH_VAL               0x3060
  #define M_ANC_LSET_VTH_VAL               0xffff
  #define S_ANC_LSET_VTH_VAL               512

  #define A_ANC_LSET_VIHH_VAL              0x3070
  #define M_ANC_LSET_VIHH_VAL              0xffff
  #define S_ANC_LSET_VIHH_VAL              512

/* addresses 0x4000:0x4090, memories, size 512 = 0x0200 */

  #define A_ANC_SSET_SW_MODE0              0x4000
  #define M_ANC_SSET_SW_MODE0              0xffff
  #define S_ANC_SSET_SW_MODE0              512

  #define A_ANC_SSET_SW_MODE1              0x4010
  #define M_ANC_SSET_SW_MODE1              0xffff
  #define S_ANC_SSET_SW_MODE1              512

  #define A_ANC_SSET_SW_MODE2              0x4020
  #define M_ANC_SSET_SW_MODE2              0xffff
  #define S_ANC_SSET_SW_MODE2              512

  #define A_ANC_SSET_SW_MODE3              0x4030
  #define M_ANC_SSET_SW_MODE3              0xffff
  #define S_ANC_SSET_SW_MODE3              512

  #define A_ANC_SSET_SW_R2_VAL0            0x4040
  #define M_ANC_SSET_SW_R2_VAL0            0xffff
  #define S_ANC_SSET_SW_R2_VAL0            512

  #define A_ANC_SSET_SW_R2_VAL1            0x4050
  #define M_ANC_SSET_SW_R2_VAL1            0xffff
  #define S_ANC_SSET_SW_R2_VAL1            512

  #define A_ANC_SSET_SW_R2_VAL2            0x4060
  #define M_ANC_SSET_SW_R2_VAL2            0xffff
  #define S_ANC_SSET_SW_R2_VAL2            512

  #define A_ANC_SSET_SW_R2_VAL3            0x4070
  #define M_ANC_SSET_SW_R2_VAL3            0xffff
  #define S_ANC_SSET_SW_R2_VAL3            512

  #define A_ANC_SSET_SW_CTRL               0x4080
  #define M_ANC_SSET_SW_CTRL               0xffff
  #define S_ANC_SSET_SW_CTRL               512

  #define A_ANC_SSET_SW_R3_VAL             0x4090
  #define M_ANC_SSET_SW_R3_VAL             0xffff
  #define S_ANC_SSET_SW_R3_VAL             512

/* addresses 0x8000:0xe000, memories */

  #define A_ANC_LSET_PTR_RAM               0x8000
  #define M_ANC_LSET_PTR_RAM               0xffff
  #define S_ANC_LSET_PTR_RAM               0x1000

  #define A_LEVEL_DPRAM_DIRECT             0x8000
  #define M_LEVEL_DPRAM_DIRECT             0xffff
  #define S_LEVEL_DPRAM_DIRECT             0x4000

  #define A_ANC_LSET_OFFSET_RAM            0x9000
  #define M_ANC_LSET_OFFSET_RAM            0xffff
  #define S_ANC_LSET_OFFSET_RAM            0x1000

  #define A_ANC_LSET_GAIN_RAM              0xa000
  #define M_ANC_LSET_GAIN_RAM              0xffff
  #define S_ANC_LSET_GAIN_RAM              0x1000

  #define A_ANC_LSET_VAL_RAM               0xb000
  #define M_ANC_LSET_VAL_RAM               0xffff
  #define S_ANC_LSET_VAL_RAM               0x1000

  #define A_SWITCH_DPRAM_DIRECT            0xc000
  #define M_SWITCH_DPRAM_DIRECT            0xffff
  #define S_SWITCH_DPRAM_DIRECT            0x4000

  #define A_ANC_VP_MAP_RAM                 0xc000
  #define M_ANC_VP_MAP_RAM                 0xffff
  #define S_ANC_VP_MAP_RAM                 0x200

  #define A_ANC_SSET_PTR_RAM               0xd000
  #define M_ANC_SSET_PTR_RAM               0xffff
  #define S_ANC_SSET_PTR_RAM               0x1000

  #define A_ANC_SSET_RAM                   0xe000
  #define M_ANC_SSET_RAM                   0xffff
  #define S_ANC_SSET_RAM                   0x2000

/**********************************************************************
 * Timing Generator ASIC
 **********************************************************************/

/* addresses 0x2000:0x2017, channel registers */

  #define A_T1_EXP_CYC_DLY                 0x2000
  #define M_T1_EXP_CYC_DLY                 0x001f
  #define S_T1_EXP_CYC_DLY                 0x0001

  #define A_T1_CVRN_DLY_CAL_DE             0x2001
  #define M_T1_CVRN_DLY_CAL_DE             0x00ff
  #define S_T1_CVRN_DLY_CAL_DE             0x0001

  #define A_T1_CVRN_DLY_CAL_DO             0x2002
  #define M_T1_CVRN_DLY_CAL_DO             0x00ff
  #define S_T1_CVRN_DLY_CAL_DO             0x0001

  #define A_T1_CVRN_DLY_CAL_EE             0x2003
  #define M_T1_CVRN_DLY_CAL_EE             0x00ff
  #define S_T1_CVRN_DLY_CAL_EE             0x0001

  #define A_T1_CVRN_DLY_CAL_EO             0x2004
  #define M_T1_CVRN_DLY_CAL_EO             0x00ff
  #define S_T1_CVRN_DLY_CAL_EO             0x0001

  #define A_T1_EXTRA_TRIG_DE               0x2005
  #define M_T1_EXTRA_TRIG_DE               0x0007
  #define S_T1_EXTRA_TRIG_DE               0x0001

  #define A_T1_EXTRA_TRIG_DO               0x2006
  #define M_T1_EXTRA_TRIG_DO               0x0007
  #define S_T1_EXTRA_TRIG_DO               0x0001

  #define A_T1_EXTRA_TRIG_EE               0x2007
  #define M_T1_EXTRA_TRIG_EE               0x0007
  #define S_T1_EXTRA_TRIG_EE               0x0001

  #define A_T1_EXTRA_TRIG_EO               0x2008
  #define M_T1_EXTRA_TRIG_EO               0x0007
  #define S_T1_EXTRA_TRIG_EO               0x0001

  #define A_T2_EXP_CYC_DLY                 0x2009
  #define M_T2_EXP_CYC_DLY                 0x001f
  #define S_T2_EXP_CYC_DLY                 0x0001

  #define A_T2_CVRN_DLY_CAL_DE             0x200a
  #define M_T2_CVRN_DLY_CAL_DE             0x00ff
  #define S_T2_CVRN_DLY_CAL_DE             0x0001

  #define A_T2_CVRN_DLY_CAL_DO             0x200b
  #define M_T2_CVRN_DLY_CAL_DO             0x00ff
  #define S_T2_CVRN_DLY_CAL_DO             0x0001

  #define A_T2_CVRN_DLY_CAL_EE             0x200c
  #define M_T2_CVRN_DLY_CAL_EE             0x00ff
  #define S_T2_CVRN_DLY_CAL_EE             0x0001

  #define A_T2_CVRN_DLY_CAL_EO             0x200d
  #define M_T2_CVRN_DLY_CAL_EO             0x00ff
  #define S_T2_CVRN_DLY_CAL_EO             0x0001

  #define A_T2_EXTRA_TRIG_DE               0x200e
  #define M_T2_EXTRA_TRIG_DE               0x0007
  #define S_T2_EXTRA_TRIG_DE               0x0001

  #define A_T2_EXTRA_TRIG_DO               0x200f
  #define M_T2_EXTRA_TRIG_DO               0x0007
  #define S_T2_EXTRA_TRIG_DO               0x0001

  #define A_T2_EXTRA_TRIG_EE               0x2010
  #define M_T2_EXTRA_TRIG_EE               0x0007
  #define S_T2_EXTRA_TRIG_EE               0x0001

  #define A_T2_EXTRA_TRIG_EO               0x2011
  #define M_T2_EXTRA_TRIG_EO               0x0007
  #define S_T2_EXTRA_TRIG_EO               0x0001

  #define A_FAIL_PRO_MODE                  0x2012
  #define M_FAIL_PRO_MODE                  0x0001
  #define S_FAIL_PRO_MODE                  0x0001

  #define A_IGN_FAIL_CNTL                  0x2013
  #define M_IGN_FAIL_CNTL                  0x000f
  #define S_IGN_FAIL_CNTL                  0x0001

  #define A_CHAN_CR                        0x2014
  #define M_CHAN_CR                        0x0001
  #define S_CHAN_CR                        0x0001

  #define A_CHAN_FAIL_CNTR                 0x2015
  #define M_CHAN_FAIL_CNTR                 0x01ff
  #define S_CHAN_FAIL_CNTR                 0x0001

  #define A_CVRN_MAIN_ALT_EN               0x2016
  #define M_CVRN_MAIN_ALT_EN               0x0003
  #define S_CVRN_MAIN_ALT_EN               0x0001

  #define A_FRC_PE_DATA                    0x2017
  #define M_FRC_PE_DATA                    0x0fff
  #define S_FRC_PE_DATA                    0x0001

/* addresses 0x2040:0x2058, memories */

  #define A_T1_CVRN_FIFO_DE                0x2040
  #define M_T1_CVRN_FIFO_DE                0x00ff
  #define S_T1_CVRN_FIFO_DE                0x0008

  #define A_T1_CVRN_FIFO_DO                0x2048
  #define M_T1_CVRN_FIFO_DO                0x00ff
  #define S_T1_CVRN_FIFO_DO                0x0008

  #define A_T2_CVRN_FIFO_DE                0x2050
  #define M_T2_CVRN_FIFO_DE                0x00ff
  #define S_T2_CVRN_FIFO_DE                0x0008

  #define A_T2_CVRN_FIFO_DO                0x2058
  #define M_T2_CVRN_FIFO_DO                0x00ff
  #define S_T2_CVRN_FIFO_DO                0x0008

/* address 0x2060, register */
/* As of 9/5/00 A_FAIL_LATCH = 0x3060 in Bitcharts of Kalos I, 
 * which is wrong. */

  #define A_FAIL_LATCH                     0x2060
  #define M_FAIL_LATCH                     0x01ff
  #define S_FAIL_LATCH                     0x0001

/* addresses 0x2100:0x2340, memories */

  #define A_T1_CVRN_FIFO_EE                0x2100
  #define M_T1_CVRN_FIFO_EE                0x00ff
  #define S_T1_CVRN_FIFO_EE                0x0008

  #define A_T1_CVRN_FIFO_EO                0x2110
  #define M_T1_CVRN_FIFO_EO                0x00ff
  #define S_T1_CVRN_FIFO_EO                0x0008

  #define A_T2_CVRN_FIFO_EE                0x2120
  #define M_T2_CVRN_FIFO_EE                0x00ff
  #define S_T2_CVRN_FIFO_EE                0x0008

  #define A_T2_CVRN_FIFO_EO                0x2130
  #define M_T2_CVRN_FIFO_EO                0x00ff
  #define S_T2_CVRN_FIFO_EO                0x0008

  #define A_T1_FSET_RAM                    0x2140
  #define M_T1_FSET_RAM                    0x000f
  #define S_T1_FSET_RAM                    0x0010

  #define A_T1_FMT_LOGIC_RAM               0x2150
  #define M_T1_FMT_LOGIC_RAM               0x3ffff
  #define S_T1_FMT_LOGIC_RAM               0x0010

  #define A_T1_DD_FIFO                     0x2160
  #define M_T1_DD_FIFO                     0x0007
  #define S_T1_DD_FIFO                     0x0010

  #define A_T2_FSET_RAM                    0x2170
  #define M_T2_FSET_RAM                    0x000f
  #define S_T2_FSET_RAM                    0x0010

  #define A_T2_FMT_LOGIC_RAM               0x2180
  #define M_T2_FMT_LOGIC_RAM               0x3ffff
  #define S_T2_FMT_LOGIC_RAM               0x0010

  #define A_T2_DD_FIFO                     0x2190
  #define M_T2_DD_FIFO                     0x0007
  #define S_T2_DD_FIFO                     0x0010

  #define A_T1_ED_FIFO                     0x2200
  #define M_T1_ED_FIFO                     0x001f
  #define S_T1_ED_FIFO                     0x0018

  #define A_T2_ED_FIFO                     0x2220
  #define M_T2_ED_FIFO                     0x001f
  #define S_T2_ED_FIFO                     0x0018

  #define A_T1_SD_FIFO                     0x2240
  #define M_T1_SD_FIFO                     0x001f
  #define S_T1_SD_FIFO                     0x0018

  #define A_T2_SD_FIFO                     0x2260
  #define M_T2_SD_FIFO                     0x001f
  #define S_T2_SD_FIFO                     0x0018

  #define A_T1_CAL_RAM                     0x2280
  #define M_T1_CAL_RAM                     0x03ff
  #define S_T1_CAL_RAM                     0x0020

  #define A_T1_TSET_RAM                    0x22a0
  #define M_T1_TSET_RAM                    0x7ffff
  #define S_T1_TSET_RAM                    0x0020

  #define A_T2_CAL_RAM                     0x22c0
  #define M_T2_CAL_RAM                     0x03ff
  #define S_T2_CAL_RAM                     0x0020

  #define A_T2_TSET_RAM                    0x22e0
  #define M_T2_TSET_RAM                    0x7ffff
  #define S_T2_TSET_RAM                    0x0020

  #define A_FSET_PTR_RAM                   0x2300
  #define M_FSET_PTR_RAM                   0x000f
  #define S_FSET_PTR_RAM                   0x0040

  #define A_TSET_PTR_RAM                   0x2340
  #define M_TSET_PTR_RAM                   0x001f
  #define S_TSET_PTR_RAM                   0x0040

/* addresses 0x2400:0x2780, memories */

  #define A_T1_CVRN_RAM_DE                 0x2400
  #define M_T1_CVRN_RAM_DE                 0x01ff
  #define S_T1_CVRN_RAM_DE                 0x0080

  #define A_T1_CVRN_RAM_DO                 0x2480
  #define M_T1_CVRN_RAM_DO                 0x01ff
  #define S_T1_CVRN_RAM_DO                 0x0080

  #define A_T1_CVRN_RAM_EE                 0x2500
  #define M_T1_CVRN_RAM_EE                 0x01ff
  #define S_T1_CVRN_RAM_EE                 0x0080

  #define A_T1_CVRN_RAM_EO                 0x2580
  #define M_T1_CVRN_RAM_EO                 0x01ff
  #define S_T1_CVRN_RAM_EO                 0x0080

  #define A_T2_CVRN_RAM_DE                 0x2600
  #define M_T2_CVRN_RAM_DE                 0x01ff
  #define S_T2_CVRN_RAM_DE                 0x0080

  #define A_T2_CVRN_RAM_DO                 0x2680
  #define M_T2_CVRN_RAM_DO                 0x01ff
  #define S_T2_CVRN_RAM_DO                 0x0080

  #define A_T2_CVRN_RAM_EE                 0x2700
  #define M_T2_CVRN_RAM_EE                 0x01ff
  #define S_T2_CVRN_RAM_EE                 0x0080

  #define A_T2_CVRN_RAM_EO                 0x2780
  #define M_T2_CVRN_RAM_EO                 0x01ff
  #define S_T2_CVRN_RAM_EO                 0x0080

/* addresses 0x4000:0x400e, central registers */

  #define A_MAIN_PER_FIFO_IAO              0x4000
  #define M_MAIN_PER_FIFO_IAO              0x0007
  #define S_MAIN_PER_FIFO_IAO              0x0001

  #define A_MAIN_DFLT_PER_VAL              0x4001
  #define M_MAIN_DFLT_PER_VAL              0x7ffff
  #define S_MAIN_DFLT_PER_VAL              0x0001

  #define A_MAIN_PER_SCF_CMP_VAL           0x4002
  #define M_MAIN_PER_SCF_CMP_VAL           0x0fff
  #define S_MAIN_PER_SCF_CMP_VAL           0x0001

  #define A_SINGLE_STEP_PULSE              0x4003
  #define M_SINGLE_STEP_PULSE              0x0001
  #define S_SINGLE_STEP_PULSE              0x0001

  #define A_MAIN_SINGLE_STEP_EN            0x4004
  #define M_MAIN_SINGLE_STEP_EN            0x0001
  #define S_MAIN_SINGLE_STEP_EN            0x0001

  #define A_MAIN_FRC_DFLT_PER              0x4005
  #define M_MAIN_FRC_DFLT_PER              0x0001
  #define S_MAIN_FRC_DFLT_PER              0x0001

  #define A_ALT_PER_FIFO_IAO               0x4006
  #define M_ALT_PER_FIFO_IAO               0x0007
  #define S_ALT_PER_FIFO_IAO               0x0001

  #define A_ALT_DFLT_PER_VAL               0x4007
  #define M_ALT_DFLT_PER_VAL               0x7ffff
  #define S_ALT_DFLT_PER_VAL               0x0001

  #define A_ALT_PER_SCF_CMP_VAL            0x4008
  #define M_ALT_PER_SCF_CMP_VAL            0x0fff
  #define S_ALT_PER_SCF_CMP_VAL            0x0001

  #define A_TSET_CVRN_MODE                 0x4009
  #define M_TSET_CVRN_MODE                 0x0fff
  #define S_TSET_CVRN_MODE                 0x0001

  #define A_ALT_SINGLE_STEP_EN             0x400a
  #define M_ALT_SINGLE_STEP_EN             0x0001
  #define S_ALT_SINGLE_STEP_EN             0x0001

  #define A_ALT_FRC_DFLT_PER               0x400b
  #define M_ALT_FRC_DFLT_PER               0x0001
  #define S_ALT_FRC_DFLT_PER               0x0001

  #define A_SF_CR_SEL0                     0x400c
  #define M_SF_CR_SEL0                     0x3ffff
  #define S_SF_CR_SEL0                     0x0001

  #define A_SF_CR_SEL1                     0x400d
  #define M_SF_CR_SEL1                     0x3ffff
  #define S_SF_CR_SEL1                     0x0001

  #define A_SF_CR_SEL2                     0x400e
  #define M_SF_CR_SEL2                     0x3ffff
  #define S_SF_CR_SEL2                     0x0001

/* addresses 0x4010:0x4013, registers */

  #define A_PIPE_MODE                      0x4010
  #define M_PIPE_MODE                      0x0fff
  #define S_PIPE_MODE                      0x0001

  #define A_I960_BUS_EN                    0x4011
  #define M_I960_BUS_EN                    0x0001
  #define S_I960_BUS_EN                    0x0001

  #define A_EN_SF_EXP_MODE                 0x4012
  #define M_EN_SF_EXP_MODE                 0x0001
  #define S_EN_SF_EXP_MODE                 0x0001

  #define A_TEMP_CVRN                      0x4013
  #define M_TEMP_CVRN                      0x00ff
  #define S_TEMP_CVRN                      0x0001

/* addresses 0x4020:0x4028, memories */

  #define A_MAIN_PER_FIFO                  0x4020
  #define M_MAIN_PER_FIFO                  0x1fff
  #define S_MAIN_PER_FIFO                  0x0008

  #define A_ALT_PER_FIFO                   0x4028
  #define M_ALT_PER_FIFO                   0x1fff
  #define S_ALT_PER_FIFO                   0x0008

/* addresses 0x4100:0x4c00, memories */

  #define A_MAIN_PER_VAL                   0x4100
  #define M_MAIN_PER_VAL                   0x7ffff
  #define S_MAIN_PER_VAL                   0x0020

  #define A_ALT_PER_VAL                    0x4120
  #define M_ALT_PER_VAL                    0x7ffff
  #define S_ALT_PER_VAL                    0x0020

  #define A_MAIN_TSETP_PER_RAM             0x4200
  #define M_MAIN_TSETP_PER_RAM             0x001f
  #define S_MAIN_TSETP_PER_RAM             0x0040

  #define A_ALT_TSETP_PER_RAM              0x4240
  #define M_ALT_TSETP_PER_RAM              0x001f
  #define S_ALT_TSETP_PER_RAM              0x0040

  #define A_RANK_EN_START_RAM              0x4280
  #define M_RANK_EN_START_RAM              0x0fff
  #define S_RANK_EN_START_RAM              0x0040

  #define A_RANK_EN_STOP_RAM               0x42c0
  #define M_RANK_EN_STOP_RAM               0x0fff
  #define S_RANK_EN_STOP_RAM               0x0040

  #define A_SCF_START_RAM                  0x4300
  #define M_SCF_START_RAM                  0x00ff
  #define S_SCF_START_RAM                  0x0018

  #define A_SCF_STOP_RAM                   0x4340
  #define M_SCF_STOP_RAM                   0x00ff
  #define S_SCF_STOP_RAM                   0x0018

  #define A_VP_MAP_RAM                     0x4400
  #define M_VP_MAP_RAM                     0x003f
  #define S_VP_MAP_RAM                     0x0080

  #define A_FSET_TSET_IGN_URAM             0x4800
  #define M_FSET_TSET_IGN_URAM             0x1fff
  #define S_FSET_TSET_IGN_URAM             0x0400

  #define A_CHANNEL_URAM                   0x4c00
  #define M_CHANNEL_URAM                   0x03ff
  #define S_CHANNEL_URAM                   0x0400

/**********************************************************************
 * Pattern Generator ASIC
 **********************************************************************/

/* addresses 0x4000:0x4007, registers */

  #define A_SSET_MUX_SEL_P2                0x4000
  #define M_SSET_MUX_SEL_P2                0xf
  #define S_SSET_MUX_SEL_P2                1

  #define A_SSET_MUX_SEL_P1                0x4001
  #define M_SSET_MUX_SEL_P1                0xf
  #define S_SSET_MUX_SEL_P1                1

  #define A_P2_MX_SEL                      0x4002
  #define M_P2_MX_SEL                      0x3f
  #define S_P2_MX_SEL                      1

  #define A_NVM_D_CH_MUX                   0x4003
  #define M_NVM_D_CH_MUX                   0xfff
  #define S_NVM_D_CH_MUX                   1

  #define A_TOPO_MX_SEL_REGB               0x4004
  #define M_TOPO_MX_SEL_REGB               0x1f
  #define S_TOPO_MX_SEL_REGB               1

  #define A_TOPO_MX_SEL_REGA               0x4005
  #define M_TOPO_MX_SEL_REGA               0x1f
  #define S_TOPO_MX_SEL_REGA               1

  #define A_SCRAM_MX_SELB                  0x4006
  #define M_SCRAM_MX_SELB                  0x7f
  #define S_SCRAM_MX_SELB                  1

  #define A_SCRAM_MX_SELA                  0x4007
  #define M_SCRAM_MX_SELA                  0x7f
  #define S_SCRAM_MX_SELA                  1

/* addresses 0x4080:0x40b0, memories */

  #define A_SSET_RAM_B_P2                  0x4080
  #define M_SSET_RAM_B_P2                  0x7
  #define S_SSET_RAM_B_P2                  0x10

  #define A_SSET_RAM_A_P2                  0x4090
  #define M_SSET_RAM_A_P2                  0x7
  #define S_SSET_RAM_A_P2                  0x10

  #define A_SSET_RAM_B_P1                  0x40a0
  #define M_SSET_RAM_B_P1                  0x7
  #define S_SSET_RAM_B_P1                  0x10

  #define A_SSET_RAM_A_P1                  0x40b0
  #define M_SSET_RAM_A_P1                  0x7
  #define S_SSET_RAM_A_P1                  0x10

/* addresses 0x8000:0x8127, registers */

  #define A_RESET0                         0x8000
  #define M_RESET0                         0xfffffff
  #define S_RESET0                         1

  #define A_RESET1                         0x8001
  #define M_RESET1                         0xfffffff
  #define S_RESET1                         1

  #define A_SS_SELB                        0x8002
  #define M_SS_SELB                        0x1
  #define S_SS_SELB                        1

  #define A_FP_ST_CNT                      0x8003
  #define M_FP_ST_CNT                      0x3
  #define S_FP_ST_CNT                      1

  #define A_EN_ECR_CD                      0x8004
  #define M_EN_ECR_CD                      0x1
  #define S_EN_ECR_CD                      1

  #define A_NVM_DW                         0x8005
  #define M_NVM_DW                         0x7
  #define S_NVM_DW                         1

  #define A_NVM_CMB_D_CTL                  0x8006
  #define M_NVM_CMB_D_CTL                  0x3ffff
  #define S_NVM_CMB_D_CTL                  1

  #define A_DCM                            0x8007
  #define M_DCM                            0x7f
  #define S_DCM                            1

  #define A_CPU_D_SEL                      0x8008
  #define M_CPU_D_SEL                      0x1
  #define S_CPU_D_SEL                      1

  #define A_FE15                           0x8009
  #define M_FE15                           0xff
  #define S_FE15                           1

  #define A_INT_EN_REG                     0x800a
  #define M_INT_EN_REG                     0x3ff
  #define S_INT_EN_REG                     1

  #define A_NCL_ST_C                       0x800b
  #define M_NCL_ST_C                       0x1ff
  #define S_NCL_ST_C                       1

  #define A_PVM_DEL                        0x800c
  #define M_PVM_DEL                        0x7fff
  #define S_PVM_DEL                        1

  #define A_FP_PCP_SEL                     0x800d
  #define M_FP_PCP_SEL                     0x3
  #define S_FP_PCP_SEL                     1

  #define A_FP_ENA_P_SEL                   0x800e
  #define M_FP_ENA_P_SEL                   0x7
  #define S_FP_ENA_P_SEL                   1

  #define A_DBM_A_P_SEL                    0x800f
  #define M_DBM_A_P_SEL                    0x7
  #define S_DBM_A_P_SEL                    1

  #define A_PSH_SEL                        0x8010
  #define M_PSH_SEL                        0x7
  #define S_PSH_SEL                        1

  #define A_FP_RED_P_SEL                   0x8011
  #define M_FP_RED_P_SEL                   0x7
  #define S_FP_RED_P_SEL                   1

  #define A_P3_LVM_P_SEL                   0x8012
  #define M_P3_LVM_P_SEL                   0x7
  #define S_P3_LVM_P_SEL                   1

  #define A_TS_FS_S_SEL                    0x8013
  #define M_TS_FS_S_SEL                    0x7
  #define S_TS_FS_S_SEL                    1

  #define A_INT_ECE_USE                    0x8014
  #define M_INT_ECE_USE                    0x7
  #define S_INT_ECE_USE                    1

  #define A_ACT_PVM_P_SEL                  0x8015
  #define M_ACT_PVM_P_SEL                  0x7
  #define S_ACT_PVM_P_SEL                  1

  #define A_SSET_PIPE_SEL_P2               0x8016
  #define M_SSET_PIPE_SEL_P2               0x7
  #define S_SSET_PIPE_SEL_P2               1

  #define A_SSET_PIPE_SEL_P1               0x8017
  #define M_SSET_PIPE_SEL_P1               0x7
  #define S_SSET_PIPE_SEL_P1               1

  #define A_NVM_CTL_P_SEL                  0x8018
  #define M_NVM_CTL_P_SEL                  0x3
  #define S_NVM_CTL_P_SEL                  1

  #define A_DG_DO_P_SEL_DG1                0x8019
  #define M_DG_DO_P_SEL_DG1                0x7
  #define S_DG_DO_P_SEL_DG1                1

  #define A_DG_DO_P_SEL_DG0                0x801a
  #define M_DG_DO_P_SEL_DG0                0x7
  #define S_DG_DO_P_SEL_DG0                1

  #define A_SCRAM_RNK_SEL                  0x801b
  #define M_SCRAM_RNK_SEL                  0x7
  #define S_SCRAM_RNK_SEL                  1

  #define A_FP_PSH_P_SEL                   0x801c
  #define M_FP_PSH_P_SEL                   0x7
  #define S_FP_PSH_P_SEL                   1

  #define A_FP_CNT_BOC                     0x801d
  #define M_FP_CNT_BOC                     0x7
  #define S_FP_CNT_BOC                     1

  #define A_P6_P_SEL                       0x801e
  #define M_P6_P_SEL                       0xf
  #define S_P6_P_SEL                       1

  #define A_P3_LVM_SEL                     0x801f
  #define M_P3_LVM_SEL                     0xf
  #define S_P3_LVM_SEL                     1

  #define A_P3_D_P_SEL1                    0x8020
  #define M_P3_D_P_SEL1                    0x1
  #define S_P3_D_P_SEL1                    1

  #define A_P3_D_P_SEL0                    0x8021
  #define M_P3_D_P_SEL0                    0xf
  #define S_P3_D_P_SEL0                    1

  #define A_P1_SRC                         0x8022
  #define M_P1_SRC                         0xf
  #define S_P1_SRC                         1

  #define A_P1_ADR_D                       0x8023
  #define M_P1_ADR_D                       0xf
  #define S_P1_ADR_D                       1

  #define A_P1_ADR                         0x8024
  #define M_P1_ADR                         0xf
  #define S_P1_ADR                         1

  #define A_W_ERD_PIPE_SEL                 0x8025
  #define M_W_ERD_PIPE_SEL                 0x7
  #define S_W_ERD_PIPE_SEL                 1

  #define A_ERLSM_PIPE_SEL                 0x8026
  #define M_ERLSM_PIPE_SEL                 0x7
  #define S_ERLSM_PIPE_SEL                 1

  #define A_P2_P_SEL1                      0x8027
  #define M_P2_P_SEL1                      0x7
  #define S_P2_P_SEL1                      1

  #define A_P2_P_SEL0                      0x8028
  #define M_P2_P_SEL0                      0x7
  #define S_P2_P_SEL0                      1

  #define A_P9_P8_P_SEL                    0x8029
  #define M_P9_P8_P_SEL                    0x7
  #define S_P9_P8_P_SEL                    1

  #define A_RANK_EN                        0x802a
  #define M_RANK_EN                        0x7
  #define S_RANK_EN                        1

  #define A_EXT_ECE_BOC_P_SEL              0x802b
  #define M_EXT_ECE_BOC_P_SEL              0x7
  #define S_EXT_ECE_BOC_P_SEL              1

  #define A_SSET_RAM_BOC_P2                0x802c
  #define M_SSET_RAM_BOC_P2                0x7
  #define S_SSET_RAM_BOC_P2                1

  #define A_SSET_RAM_BOC_P1                0x802d
  #define M_SSET_RAM_BOC_P1                0x7
  #define S_SSET_RAM_BOC_P1                1

  #define A_EXT_D_MUX_P_SEL                0x802e
  #define M_EXT_D_MUX_P_SEL                0x7
  #define S_EXT_D_MUX_P_SEL                1

  #define A_SYNC_SEL                       0x802f
  #define M_SYNC_SEL                       0xf
  #define S_SYNC_SEL                       1

  #define A_SF_FIFO_C                      0x8030
  #define M_SF_FIFO_C                      0xf
  #define S_SF_FIFO_C                      1

  #define A_SCF_SEL                        0x8031
  #define M_SCF_SEL                        0x1ff
  #define S_SCF_SEL                        1

  #define A_STACK_C                        0x8032
  #define M_STACK_C                        0xf
  #define S_STACK_C                        1

  #define A_SF_RDC1                        0x8033
  #define M_SF_RDC1                        0x3f
  #define S_SF_RDC1                        1

  #define A_SF_RDC0                        0x8034
  #define M_SF_RDC0                        0x3f
  #define S_SF_RDC0                        1

  #define A_SF_WRC1                        0x8035
  #define M_SF_WRC1                        0x3f
  #define S_SF_WRC1                        1

  #define A_SF_WRC0                        0x8036
  #define M_SF_WRC0                        0x3f
  #define S_SF_WRC0                        1

  #define A_RC_CMP_D17                     0x8037
  #define M_RC_CMP_D17                     0xffff
  #define S_RC_CMP_D17                     1

  #define A_RC_CMP_D16                     0x8038
  #define M_RC_CMP_D16                     0xffff
  #define S_RC_CMP_D16                     1

  #define A_RC_CMP_D15                     0x8039
  #define M_RC_CMP_D15                     0xffff
  #define S_RC_CMP_D15                     1

  #define A_RC_CMP_D14                     0x803a
  #define M_RC_CMP_D14                     0xffff
  #define S_RC_CMP_D14                     1

  #define A_RC_CMP_D13                     0x803b
  #define M_RC_CMP_D13                     0xffff
  #define S_RC_CMP_D13                     1

  #define A_RC_CMP_D12                     0x803c
  #define M_RC_CMP_D12                     0xffff
  #define S_RC_CMP_D12                     1

  #define A_RC_CMP_D11                     0x803d
  #define M_RC_CMP_D11                     0xffff
  #define S_RC_CMP_D11                     1

  #define A_RC_CMP_D10                     0x803e
  #define M_RC_CMP_D10                     0xffff
  #define S_RC_CMP_D10                     1

  #define A_RC_CMP_D9                      0x803f
  #define M_RC_CMP_D9                      0xffff
  #define S_RC_CMP_D9                      1

  #define A_RC_CMP_D8                      0x8040
  #define M_RC_CMP_D8                      0xffff
  #define S_RC_CMP_D8                      1

  #define A_RC_CMP_D7                      0x8041
  #define M_RC_CMP_D7                      0xffff
  #define S_RC_CMP_D7                      1

  #define A_RC_CMP_D6                      0x8042
  #define M_RC_CMP_D6                      0xffff
  #define S_RC_CMP_D6                      1

  #define A_RC_CMP_D5                      0x8043
  #define M_RC_CMP_D5                      0xffff
  #define S_RC_CMP_D5                      1

  #define A_RC_CMP_D4                      0x8044
  #define M_RC_CMP_D4                      0xffff
  #define S_RC_CMP_D4                      1

  #define A_RC_CMP_D3                      0x8045
  #define M_RC_CMP_D3                      0xffff
  #define S_RC_CMP_D3                      1

  #define A_RC_CMP_D2                      0x8046
  #define M_RC_CMP_D2                      0xffff
  #define S_RC_CMP_D2                      1

  #define A_RC_CMP_D1                      0x8047
  #define M_RC_CMP_D1                      0xffff
  #define S_RC_CMP_D1                      1

  #define A_RC_CMP_D0                      0x8048
  #define M_RC_CMP_D0                      0xffff
  #define S_RC_CMP_D0                      1

  #define A_FC_CMP_D17                     0x8049
  #define M_FC_CMP_D17                     0xffff
  #define S_FC_CMP_D17                     1

  #define A_FC_CMP_D16                     0x804a
  #define M_FC_CMP_D16                     0xffff
  #define S_FC_CMP_D16                     1

  #define A_FC_CMP_D15                     0x804b
  #define M_FC_CMP_D15                     0xffff
  #define S_FC_CMP_D15                     1

  #define A_FC_CMP_D14                     0x804c
  #define M_FC_CMP_D14                     0xffff
  #define S_FC_CMP_D14                     1

  #define A_FC_CMP_D13                     0x804d
  #define M_FC_CMP_D13                     0xffff
  #define S_FC_CMP_D13                     1

  #define A_FC_CMP_D12                     0x804e
  #define M_FC_CMP_D12                     0xffff
  #define S_FC_CMP_D12                     1

  #define A_FC_CMP_D11                     0x804f
  #define M_FC_CMP_D11                     0xffff
  #define S_FC_CMP_D11                     1

  #define A_FC_CMP_D10                     0x8050
  #define M_FC_CMP_D10                     0xffff
  #define S_FC_CMP_D10                     1

  #define A_FC_CMP_D9                      0x8051
  #define M_FC_CMP_D9                      0xffff
  #define S_FC_CMP_D9                      1

  #define A_FC_CMP_D8                      0x8052
  #define M_FC_CMP_D8                      0xffff
  #define S_FC_CMP_D8                      1

  #define A_FC_CMP_D7                      0x8053
  #define M_FC_CMP_D7                      0xffff
  #define S_FC_CMP_D7                      1

  #define A_FC_CMP_D6                      0x8054
  #define M_FC_CMP_D6                      0xffff
  #define S_FC_CMP_D6                      1

  #define A_FC_CMP_D5                      0x8055
  #define M_FC_CMP_D5                      0xffff
  #define S_FC_CMP_D5                      1

  #define A_FC_CMP_D4                      0x8056
  #define M_FC_CMP_D4                      0xffff
  #define S_FC_CMP_D4                      1

  #define A_FC_CMP_D3                      0x8057
  #define M_FC_CMP_D3                      0xffff
  #define S_FC_CMP_D3                      1

  #define A_FC_CMP_D2                      0x8058
  #define M_FC_CMP_D2                      0xffff
  #define S_FC_CMP_D2                      1

  #define A_FC_CMP_D1                      0x8059
  #define M_FC_CMP_D1                      0xffff
  #define S_FC_CMP_D1                      1

  #define A_FC_CMP_D0                      0x805a
  #define M_FC_CMP_D0                      0xffff
  #define S_FC_CMP_D0                      1

  #define A_STREG1                         0x805b
  #define M_STREG1                         0xffff
  #define S_STREG1                         1

  #define A_STREG0                         0x805c
  #define M_STREG0                         0xffffffff
  #define S_STREG0                         1

  #define A_INT_REG                        0x805d
  #define M_INT_REG                        0xff
  #define S_INT_REG                        1

  #define A_MSK_Z_CGC                      0x805e
  #define M_MSK_Z_CGC                      0xff
  #define S_MSK_Z_CGC                      1

  #define A_MSK_Y_CGC                      0x805f
  #define M_MSK_Y_CGC                      0xffff
  #define S_MSK_Y_CGC                      1

  #define A_MSK_X_CGC                      0x8060
  #define M_MSK_X_CGC                      0xffff
  #define S_MSK_X_CGC                      1

  #define A_MSK_Z_CGB                      0x8061
  #define M_MSK_Z_CGB                      0xff
  #define S_MSK_Z_CGB                      1

  #define A_MSK_Y_CGB                      0x8062
  #define M_MSK_Y_CGB                      0xffff
  #define S_MSK_Y_CGB                      1

  #define A_MSK_X_CGB                      0x8063
  #define M_MSK_X_CGB                      0xffff
  #define S_MSK_X_CGB                      1

  #define A_MSK_Z_CGA                      0x8064
  #define M_MSK_Z_CGA                      0xff
  #define S_MSK_Z_CGA                      1

  #define A_MSK_Y_CGA                      0x8065
  #define M_MSK_Y_CGA                      0xffff
  #define S_MSK_Y_CGA                      1

  #define A_MSK_X_CGA                      0x8066
  #define M_MSK_X_CGA                      0xffff
  #define S_MSK_X_CGA                      1

  #define A_INT_A_REG                      0x8067
  #define M_INT_A_REG                      0x3ff
  #define S_INT_A_REG                      1

  #define A_PC                             0x8068
  #define M_PC                             0x3ff
  #define S_PC                             1

  #define A_REF_PRES_REG                   0x8069
  #define M_REF_PRES_REG                   0xffffffff
  #define S_REF_PRES_REG                   1

  #define A_C_CMP_REG                      0x806a
  #define M_C_CMP_REG                      0xffffffff
  #define S_C_CMP_REG                      1

  #define A_RPT_C                          0x806b
  #define M_RPT_C                          0xffffffff
  #define S_RPT_C                          1

  #define A_RPT_REG                        0x806c
  #define M_RPT_REG                        0xffffffff
  #define S_RPT_REG                        1

  /* Loop Counter */
  #define A_L_C3                           0x806d
  #define M_L_C3                           0xffffffff
  #define S_L_C3                           1

  #define A_L_C2                           0x806e
  #define M_L_C2                           0xffffffff
  #define S_L_C2                           1

  #define A_L_C1                           0x806f
  #define M_L_C1                           0xffffffff
  #define S_L_C1                           1

  #define A_L_C0                           0x8070
  #define M_L_C0                           0xffffffff
  #define S_L_C0                           1

  #define A_CZ_CGC                         0x8071
  #define M_CZ_CGC                         0x1ff
  #define S_CZ_CGC                         1

  #define A_CY_CGC                         0x8072
  #define M_CY_CGC                         0x1ffff
  #define S_CY_CGC                         1

  #define A_CX_CGC                         0x8073
  #define M_CX_CGC                         0x1ffff
  #define S_CX_CGC                         1

  #define A_CZ_CGB                         0x8074
  #define M_CZ_CGB                         0x1ff
  #define S_CZ_CGB                         1

  #define A_CY_CGB                         0x8075
  #define M_CY_CGB                         0x1ffff
  #define S_CY_CGB                         1

  #define A_CX_CGB                         0x8076
  #define M_CX_CGB                         0x1ffff
  #define S_CX_CGB                         1

  #define A_CZ_CGA                         0x8077
  #define M_CZ_CGA                         0x1ff
  #define S_CZ_CGA                         1

  #define A_CY_CGA                         0x8078
  #define M_CY_CGA                         0x1ffff
  #define S_CY_CGA                         1

  #define A_CX_CGA                         0x8079
  #define M_CX_CGA                         0x1ffff
  #define S_CX_CGA                         1

  #define A_PRES_Z_CGC                     0x807a
  #define M_PRES_Z_CGC                     0xff
  #define S_PRES_Z_CGC                     1

  #define A_PRES_Y_CGC                     0x807b
  #define M_PRES_Y_CGC                     0xffff
  #define S_PRES_Y_CGC                     1

  #define A_PRES_X_CGC                     0x807c
  #define M_PRES_X_CGC                     0xffff
  #define S_PRES_X_CGC                     1

  #define A_PRES_Z_CGB                     0x807d
  #define M_PRES_Z_CGB                     0xff
  #define S_PRES_Z_CGB                     1

  #define A_PRES_Y_CGB                     0x807e
  #define M_PRES_Y_CGB                     0xffff
  #define S_PRES_Y_CGB                     1

  #define A_PRES_X_CGB                     0x807f
  #define M_PRES_X_CGB                     0xffff
  #define S_PRES_X_CGB                     1

  #define A_PRES_Z_CGA                     0x8080
  #define M_PRES_Z_CGA                     0xff
  #define S_PRES_Z_CGA                     1

  #define A_PRES_Y_CGA                     0x8081
  #define M_PRES_Y_CGA                     0xffff
  #define S_PRES_Y_CGA                     1

  #define A_PRES_X_CGA                     0x8082
  #define M_PRES_X_CGA                     0xffff
  #define S_PRES_X_CGA                     1

  #define A_CMP_REG_Z_CGC                  0x8083
  #define M_CMP_REG_Z_CGC                  0xff
  #define S_CMP_REG_Z_CGC                  1

  #define A_CMP_REG_Y_CGC                  0x8084
  #define M_CMP_REG_Y_CGC                  0xffff
  #define S_CMP_REG_Y_CGC                  1

  #define A_CMP_REG_X_CGC                  0x8085
  #define M_CMP_REG_X_CGC                  0xffff
  #define S_CMP_REG_X_CGC                  1

  #define A_CMP_REG_Z_CGB                  0x8086
  #define M_CMP_REG_Z_CGB                  0xff
  #define S_CMP_REG_Z_CGB                  1

  #define A_CMP_REG_Y_CGB                  0x8087
  #define M_CMP_REG_Y_CGB                  0xffff
  #define S_CMP_REG_Y_CGB                  1

  #define A_CMP_REG_X_CGB                  0x8088
  #define M_CMP_REG_X_CGB                  0xffff
  #define S_CMP_REG_X_CGB                  1

  #define A_CMP_REG_Z_CGA                  0x8089
  #define M_CMP_REG_Z_CGA                  0xff
  #define S_CMP_REG_Z_CGA                  1

  #define A_CMP_REG_Y_CGA                  0x808a
  #define M_CMP_REG_Y_CGA                  0xffff
  #define S_CMP_REG_Y_CGA                  1

  #define A_CMP_REG_X_CGA                  0x808b
  #define M_CMP_REG_X_CGA                  0xffff
  #define S_CMP_REG_X_CGA                  1

  #define A_MSK_REG_Z_CGC                  0x808c
  #define M_MSK_REG_Z_CGC                  0xff
  #define S_MSK_REG_Z_CGC                  1

  #define A_MSK_REG_Y_CGC                  0x808d
  #define M_MSK_REG_Y_CGC                  0xffff
  #define S_MSK_REG_Y_CGC                  1

  #define A_MSK_REG_X_CGC                  0x808e
  #define M_MSK_REG_X_CGC                  0xffff
  #define S_MSK_REG_X_CGC                  1

  #define A_MSK_REG_Z_CGB                  0x808f
  #define M_MSK_REG_Z_CGB                  0xff
  #define S_MSK_REG_Z_CGB                  1

  #define A_MSK_REG_Y_CGB                  0x8090
  #define M_MSK_REG_Y_CGB                  0xffff
  #define S_MSK_REG_Y_CGB                  1

  #define A_MSK_REG_X_CGB                  0x8091
  #define M_MSK_REG_X_CGB                  0xffff
  #define S_MSK_REG_X_CGB                  1

  #define A_MSK_REG_Z_CGA                  0x8092
  #define M_MSK_REG_Z_CGA                  0xff
  #define S_MSK_REG_Z_CGA                  1

  #define A_MSK_REG_Y_CGA                  0x8093
  #define M_MSK_REG_Y_CGA                  0xffff
  #define S_MSK_REG_Y_CGA                  1

  #define A_MSK_REG_X_CGA                  0x8094
  #define M_MSK_REG_X_CGA                  0xffff
  #define S_MSK_REG_X_CGA                  1

  #define A_R_CNT17                        0x8095
  #define M_R_CNT17                        0xffff
  #define S_R_CNT17                        1

  #define A_R_CNT16                        0x8096
  #define M_R_CNT16                        0xffff
  #define S_R_CNT16                        1

  #define A_R_CNT15                        0x8097
  #define M_R_CNT15                        0xffff
  #define S_R_CNT15                        1

  #define A_R_CNT14                        0x8098
  #define M_R_CNT14                        0xffff
  #define S_R_CNT14                        1

  #define A_R_CNT13                        0x8099
  #define M_R_CNT13                        0xffff
  #define S_R_CNT13                        1

  #define A_R_CNT12                        0x809a
  #define M_R_CNT12                        0xffff
  #define S_R_CNT12                        1

  #define A_R_CNT11                        0x809b
  #define M_R_CNT11                        0xffff
  #define S_R_CNT11                        1

  #define A_R_CNT10                        0x809c
  #define M_R_CNT10                        0xffff
  #define S_R_CNT10                        1

  #define A_R_CNT9                         0x809d
  #define M_R_CNT9                         0xffff
  #define S_R_CNT9                         1

  #define A_R_CNT8                         0x809e
  #define M_R_CNT8                         0xffff
  #define S_R_CNT8                         1

  #define A_R_CNT7                         0x809f
  #define M_R_CNT7                         0xffff
  #define S_R_CNT7                         1

  #define A_R_CNT6                         0x80a0
  #define M_R_CNT6                         0xffff
  #define S_R_CNT6                         1

  #define A_R_CNT5                         0x80a1
  #define M_R_CNT5                         0xffff
  #define S_R_CNT5                         1

  #define A_R_CNT4                         0x80a2
  #define M_R_CNT4                         0xffff
  #define S_R_CNT4                         1

  #define A_R_CNT3                         0x80a3
  #define M_R_CNT3                         0xffff
  #define S_R_CNT3                         1

  #define A_R_CNT2                         0x80a4
  #define M_R_CNT2                         0xffff
  #define S_R_CNT2                         1

  #define A_R_CNT1                         0x80a5
  #define M_R_CNT1                         0xffff
  #define S_R_CNT1                         1

  #define A_R_CNT0                         0x80a6
  #define M_R_CNT0                         0xffff
  #define S_R_CNT0                         1

  #define A_FAIL_CNT17                     0x80a7
  #define M_FAIL_CNT17                     0xffff
  #define S_FAIL_CNT17                     1

  #define A_FAIL_CNT16                     0x80a8
  #define M_FAIL_CNT16                     0xffff
  #define S_FAIL_CNT16                     1

  #define A_FAIL_CNT15                     0x80a9
  #define M_FAIL_CNT15                     0xffff
  #define S_FAIL_CNT15                     1

  #define A_FAIL_CNT14                     0x80aa
  #define M_FAIL_CNT14                     0xffff
  #define S_FAIL_CNT14                     1

  #define A_FAIL_CNT13                     0x80ab
  #define M_FAIL_CNT13                     0xffff
  #define S_FAIL_CNT13                     1

  #define A_FAIL_CNT12                     0x80ac
  #define M_FAIL_CNT12                     0xffff
  #define S_FAIL_CNT12                     1

  #define A_FAIL_CNT11                     0x80ad
  #define M_FAIL_CNT11                     0xffff
  #define S_FAIL_CNT11                     1

  #define A_FAIL_CNT10                     0x80ae
  #define M_FAIL_CNT10                     0xffff
  #define S_FAIL_CNT10                     1

  #define A_FAIL_CNT9                      0x80af
  #define M_FAIL_CNT9                      0xffff
  #define S_FAIL_CNT9                      1

  #define A_FAIL_CNT8                      0x80b0
  #define M_FAIL_CNT8                      0xffff
  #define S_FAIL_CNT8                      1

  #define A_FAIL_CNT7                      0x80b1
  #define M_FAIL_CNT7                      0xffff
  #define S_FAIL_CNT7                      1

  #define A_FAIL_CNT6                      0x80b2
  #define M_FAIL_CNT6                      0xffff
  #define S_FAIL_CNT6                      1

  #define A_FAIL_CNT5                      0x80b3
  #define M_FAIL_CNT5                      0xffff
  #define S_FAIL_CNT5                      1

  #define A_FAIL_CNT4                      0x80b4
  #define M_FAIL_CNT4                      0xffff
  #define S_FAIL_CNT4                      1

  #define A_FAIL_CNT3                      0x80b5
  #define M_FAIL_CNT3                      0xffff
  #define S_FAIL_CNT3                      1

  #define A_FAIL_CNT2                      0x80b6
  #define M_FAIL_CNT2                      0xffff
  #define S_FAIL_CNT2                      1

  #define A_FAIL_CNT1                      0x80b7
  #define M_FAIL_CNT1                      0xffff
  #define S_FAIL_CNT1                      1

  #define A_FAIL_CNT0                      0x80b8
  #define M_FAIL_CNT0                      0xffff
  #define S_FAIL_CNT0                      1

  #define A_DGB1                           0x80b9
  #define M_DGB1                           0x3ffff
  #define S_DGB1                           1

  #define A_DGB0                           0x80ba
  #define M_DGB0                           0x3ffff
  #define S_DGB0                           1

  #define A_DGA1                           0x80bb
  #define M_DGA1                           0x3ffff
  #define S_DGA1                           1

  #define A_DGA0                           0x80bc
  #define M_DGA0                           0x3ffff
  #define S_DGA0                           1

  #define A_FP_BSEL17                      0x80bd
  #define M_FP_BSEL17                      0x1f
  #define S_FP_BSEL17                      1

  #define A_FP_BSEL16                      0x80be
  #define M_FP_BSEL16                      0x1f
  #define S_FP_BSEL16                      1

  #define A_FP_BSEL15                      0x80bf
  #define M_FP_BSEL15                      0x1f
  #define S_FP_BSEL15                      1

  #define A_FP_BSEL14                      0x80c0
  #define M_FP_BSEL14                      0x1f
  #define S_FP_BSEL14                      1

  #define A_FP_BSEL13                      0x80c1
  #define M_FP_BSEL13                      0x1f
  #define S_FP_BSEL13                      1

  #define A_FP_BSEL12                      0x80c2
  #define M_FP_BSEL12                      0x1f
  #define S_FP_BSEL12                      1

  #define A_FP_BSEL11                      0x80c3
  #define M_FP_BSEL11                      0x1f
  #define S_FP_BSEL11                      1

  #define A_FP_BSEL10                      0x80c4
  #define M_FP_BSEL10                      0x1f
  #define S_FP_BSEL10                      1

  #define A_FP_BSEL9                       0x80c5
  #define M_FP_BSEL9                       0x1f
  #define S_FP_BSEL9                       1

  #define A_FP_BSEL8                       0x80c6
  #define M_FP_BSEL8                       0x1f
  #define S_FP_BSEL8                       1

  #define A_FP_BSEL7                       0x80c7
  #define M_FP_BSEL7                       0x1f
  #define S_FP_BSEL7                       1

  #define A_FP_BSEL6                       0x80c8
  #define M_FP_BSEL6                       0x1f
  #define S_FP_BSEL6                       1

  #define A_FP_BSEL5                       0x80c9
  #define M_FP_BSEL5                       0x1f
  #define S_FP_BSEL5                       1

  #define A_FP_BSEL4                       0x80ca
  #define M_FP_BSEL4                       0x1f
  #define S_FP_BSEL4                       1

  #define A_FP_BSEL3                       0x80cb
  #define M_FP_BSEL3                       0x1f
  #define S_FP_BSEL3                       1

  #define A_FP_BSEL2                       0x80cc
  #define M_FP_BSEL2                       0x1f
  #define S_FP_BSEL2                       1

  #define A_FP_BSEL1                       0x80cd
  #define M_FP_BSEL1                       0x1f
  #define S_FP_BSEL1                       1

  #define A_FP_BSEL0                       0x80ce
  #define M_FP_BSEL0                       0x1f
  #define S_FP_BSEL0                       1

  #define A_DG_SRC_MUX17_DG1               0x80cf
  #define M_DG_SRC_MUX17_DG1               0xfff
  #define S_DG_SRC_MUX17_DG1               1

  #define A_DG_SRC_MUX16_DG1               0x80d0
  #define M_DG_SRC_MUX16_DG1               0xfff
  #define S_DG_SRC_MUX16_DG1               1

  #define A_DG_SRC_MUX15_DG1               0x80d1
  #define M_DG_SRC_MUX15_DG1               0xffffff
  #define S_DG_SRC_MUX15_DG1               1

  #define A_DG_SRC_MUX14_DG1               0x80d2
  #define M_DG_SRC_MUX14_DG1               0xffffff
  #define S_DG_SRC_MUX14_DG1               1

  #define A_DG_SRC_MUX13_DG1               0x80d3
  #define M_DG_SRC_MUX13_DG1               0xffffff
  #define S_DG_SRC_MUX13_DG1               1

  #define A_DG_SRC_MUX12_DG1               0x80d4
  #define M_DG_SRC_MUX12_DG1               0xffffff
  #define S_DG_SRC_MUX12_DG1               1

  #define A_DG_SRC_MUX11_DG1               0x80d5
  #define M_DG_SRC_MUX11_DG1               0xffffff
  #define S_DG_SRC_MUX11_DG1               1

  #define A_DG_SRC_MUX10_DG1               0x80d6
  #define M_DG_SRC_MUX10_DG1               0xffffff
  #define S_DG_SRC_MUX10_DG1               1

  #define A_DG_SRC_MUX9_DG1                0x80d7
  #define M_DG_SRC_MUX9_DG1                0xffffff
  #define S_DG_SRC_MUX9_DG1                1

  #define A_DG_SRC_MUX8_DG1                0x80d8
  #define M_DG_SRC_MUX8_DG1                0xffffff
  #define S_DG_SRC_MUX8_DG1                1

  #define A_DG_SRC_MUX7_DG1                0x80d9
  #define M_DG_SRC_MUX7_DG1                0xffffff
  #define S_DG_SRC_MUX7_DG1                1

  #define A_DG_SRC_MUX6_DG1                0x80da
  #define M_DG_SRC_MUX6_DG1                0xffffff
  #define S_DG_SRC_MUX6_DG1                1

  #define A_DG_SRC_MUX5_DG1                0x80db
  #define M_DG_SRC_MUX5_DG1                0xffffff
  #define S_DG_SRC_MUX5_DG1                1

  #define A_DG_SRC_MUX4_DG1                0x80dc
  #define M_DG_SRC_MUX4_DG1                0xffffff
  #define S_DG_SRC_MUX4_DG1                1

  #define A_DG_SRC_MUX3_DG1                0x80dd
  #define M_DG_SRC_MUX3_DG1                0xffffff
  #define S_DG_SRC_MUX3_DG1                1

  #define A_DG_SRC_MUX2_DG1                0x80de
  #define M_DG_SRC_MUX2_DG1                0xffffff
  #define S_DG_SRC_MUX2_DG1                1

  #define A_DG_SRC_MUX1_DG1                0x80df
  #define M_DG_SRC_MUX1_DG1                0xffffff
  #define S_DG_SRC_MUX1_DG1                1

  #define A_DG_SRC_MUX0_DG1                0x80e0
  #define M_DG_SRC_MUX0_DG1                0xffffff
  #define S_DG_SRC_MUX0_DG1                1

  #define A_DG_SRC_MUX17_DG0               0x80e1
  #define M_DG_SRC_MUX17_DG0               0xfff
  #define S_DG_SRC_MUX17_DG0               1

  #define A_DG_SRC_MUX16_DG0               0x80e2
  #define M_DG_SRC_MUX16_DG0               0xfff
  #define S_DG_SRC_MUX16_DG0               1

  #define A_DG_SRC_MUX15_DG0               0x80e3
  #define M_DG_SRC_MUX15_DG0               0xffffff
  #define S_DG_SRC_MUX15_DG0               1

  #define A_DG_SRC_MUX14_DG0               0x80e4
  #define M_DG_SRC_MUX14_DG0               0xffffff
  #define S_DG_SRC_MUX14_DG0               1

  #define A_DG_SRC_MUX13_DG0               0x80e5
  #define M_DG_SRC_MUX13_DG0               0xffffff
  #define S_DG_SRC_MUX13_DG0               1

  #define A_DG_SRC_MUX12_DG0               0x80e6
  #define M_DG_SRC_MUX12_DG0               0xffffff
  #define S_DG_SRC_MUX12_DG0               1

  #define A_DG_SRC_MUX11_DG0               0x80e7
  #define M_DG_SRC_MUX11_DG0               0xffffff
  #define S_DG_SRC_MUX11_DG0               1

  #define A_DG_SRC_MUX10_DG0               0x80e8
  #define M_DG_SRC_MUX10_DG0               0xffffff
  #define S_DG_SRC_MUX10_DG0               1

  #define A_DG_SRC_MUX9_DG0                0x80e9
  #define M_DG_SRC_MUX9_DG0                0xffffff
  #define S_DG_SRC_MUX9_DG0                1

  #define A_DG_SRC_MUX8_DG0                0x80ea
  #define M_DG_SRC_MUX8_DG0                0xffffff
  #define S_DG_SRC_MUX8_DG0                1

  #define A_DG_SRC_MUX7_DG0                0x80eb
  #define M_DG_SRC_MUX7_DG0                0xffffff
  #define S_DG_SRC_MUX7_DG0                1

  #define A_DG_SRC_MUX6_DG0                0x80ec
  #define M_DG_SRC_MUX6_DG0                0xffffff
  #define S_DG_SRC_MUX6_DG0                1

  #define A_DG_SRC_MUX5_DG0                0x80ed
  #define M_DG_SRC_MUX5_DG0                0xffffff
  #define S_DG_SRC_MUX5_DG0                1

  #define A_DG_SRC_MUX4_DG0                0x80ee
  #define M_DG_SRC_MUX4_DG0                0xffffff
  #define S_DG_SRC_MUX4_DG0                1

  #define A_DG_SRC_MUX3_DG0                0x80ef
  #define M_DG_SRC_MUX3_DG0                0xffffff
  #define S_DG_SRC_MUX3_DG0                1

  #define A_DG_SRC_MUX2_DG0                0x80f0
  #define M_DG_SRC_MUX2_DG0                0xffffff
  #define S_DG_SRC_MUX2_DG0                1

  #define A_DG_SRC_MUX1_DG0                0x80f1
  #define M_DG_SRC_MUX1_DG0                0xffffff
  #define S_DG_SRC_MUX1_DG0                1

  #define A_DG_SRC_MUX0_DG0                0x80f2
  #define M_DG_SRC_MUX0_DG0                0xffffff
  #define S_DG_SRC_MUX0_DG0                1

  #define A_SCRAM_MX9                      0x80f3
  #define M_SCRAM_MX9                      0x3f
  #define S_SCRAM_MX9                      1

  #define A_SCRAM_MX8                      0x80f4
  #define M_SCRAM_MX8                      0x3f
  #define S_SCRAM_MX8                      1

  #define A_SCRAM_MX7                      0x80f5
  #define M_SCRAM_MX7                      0x3fffffff
  #define S_SCRAM_MX7                      1

  #define A_SCRAM_MX6                      0x80f6
  #define M_SCRAM_MX6                      0x3fffffff
  #define S_SCRAM_MX6                      1

  #define A_SCRAM_MX5                      0x80f7
  #define M_SCRAM_MX5                      0x3fffffff
  #define S_SCRAM_MX5                      1

  #define A_SCRAM_MX4                      0x80f8
  #define M_SCRAM_MX4                      0x3fffffff
  #define S_SCRAM_MX4                      1

  #define A_SCRAM_MX3                      0x80f9
  #define M_SCRAM_MX3                      0x3fffffff
  #define S_SCRAM_MX3                      1

  #define A_SCRAM_MX2                      0x80fa
  #define M_SCRAM_MX2                      0x3fffffff
  #define S_SCRAM_MX2                      1

  #define A_SCRAM_MX1                      0x80fb
  #define M_SCRAM_MX1                      0x3fffffff
  #define S_SCRAM_MX1                      1

  #define A_SCRAM_MX0                      0x80fc
  #define M_SCRAM_MX0                      0x3fffffff
  #define S_SCRAM_MX0                      1

  #define A_RT_LV_F_1                      0x80fd
  #define M_RT_LV_F_1                      0xffff
  #define S_RT_LV_F_1                      1

  #define A_RT_LV_F_0                      0x80fe
  #define M_RT_LV_F_0                      0xffffffff
  #define S_RT_LV_F_0                      1

  #define A_FP_FIFO_RDP17                  0x80ff
  #define M_FP_FIFO_RDP17                  0xf
  #define S_FP_FIFO_RDP17                  1

  #define A_FP_FIFO_RDP16                  0x8100
  #define M_FP_FIFO_RDP16                  0xf
  #define S_FP_FIFO_RDP16                  1

  #define A_FP_FIFO_RDP15                  0x8101
  #define M_FP_FIFO_RDP15                  0xf
  #define S_FP_FIFO_RDP15                  1

  #define A_FP_FIFO_RDP14                  0x8102
  #define M_FP_FIFO_RDP14                  0xf
  #define S_FP_FIFO_RDP14                  1

  #define A_FP_FIFO_RDP13                  0x8103
  #define M_FP_FIFO_RDP13                  0xf
  #define S_FP_FIFO_RDP13                  1

  #define A_FP_FIFO_RDP12                  0x8104
  #define M_FP_FIFO_RDP12                  0xf
  #define S_FP_FIFO_RDP12                  1

  #define A_FP_FIFO_RDP11                  0x8105
  #define M_FP_FIFO_RDP11                  0xf
  #define S_FP_FIFO_RDP11                  1

  #define A_FP_FIFO_RDP10                  0x8106
  #define M_FP_FIFO_RDP10                  0xf
  #define S_FP_FIFO_RDP10                  1

  #define A_FP_FIFO_RDP9                   0x8107
  #define M_FP_FIFO_RDP9                   0xf
  #define S_FP_FIFO_RDP9                   1

  #define A_FP_FIFO_RDP8                   0x8108
  #define M_FP_FIFO_RDP8                   0xf
  #define S_FP_FIFO_RDP8                   1

  #define A_FP_FIFO_RDP7                   0x8109
  #define M_FP_FIFO_RDP7                   0xf
  #define S_FP_FIFO_RDP7                   1

  #define A_FP_FIFO_RDP6                   0x810a
  #define M_FP_FIFO_RDP6                   0xf
  #define S_FP_FIFO_RDP6                   1

  #define A_FP_FIFO_RDP5                   0x810b
  #define M_FP_FIFO_RDP5                   0xf
  #define S_FP_FIFO_RDP5                   1

  #define A_FP_FIFO_RDP4                   0x810c
  #define M_FP_FIFO_RDP4                   0xf
  #define S_FP_FIFO_RDP4                   1

  #define A_FP_FIFO_RDP3                   0x810d
  #define M_FP_FIFO_RDP3                   0xf
  #define S_FP_FIFO_RDP3                   1

  #define A_FP_FIFO_RDP2                   0x810e
  #define M_FP_FIFO_RDP2                   0xf
  #define S_FP_FIFO_RDP2                   1

  #define A_FP_FIFO_RDP1                   0x810f
  #define M_FP_FIFO_RDP1                   0xf
  #define S_FP_FIFO_RDP1                   1

  #define A_FP_FIFO_RDP0                   0x8110
  #define M_FP_FIFO_RDP0                   0xf
  #define S_FP_FIFO_RDP0                   1

  #define A_FP_FIFO_WRP17                  0x8111
  #define M_FP_FIFO_WRP17                  0xf
  #define S_FP_FIFO_WRP17                  1

  #define A_FP_FIFO_WRP16                  0x8112
  #define M_FP_FIFO_WRP16                  0xf
  #define S_FP_FIFO_WRP16                  1

  #define A_FP_FIFO_WRP15                  0x8113
  #define M_FP_FIFO_WRP15                  0xf
  #define S_FP_FIFO_WRP15                  1

  #define A_FP_FIFO_WRP14                  0x8114
  #define M_FP_FIFO_WRP14                  0xf
  #define S_FP_FIFO_WRP14                  1

  #define A_FP_FIFO_WRP13                  0x8115
  #define M_FP_FIFO_WRP13                  0xf
  #define S_FP_FIFO_WRP13                  1

  #define A_FP_FIFO_WRP12                  0x8116
  #define M_FP_FIFO_WRP12                  0xf
  #define S_FP_FIFO_WRP12                  1

  #define A_FP_FIFO_WRP11                  0x8117
  #define M_FP_FIFO_WRP11                  0xf
  #define S_FP_FIFO_WRP11                  1

  #define A_FP_FIFO_WRP10                  0x8118
  #define M_FP_FIFO_WRP10                  0xf
  #define S_FP_FIFO_WRP10                  1

  #define A_FP_FIFO_WRP9                   0x8119
  #define M_FP_FIFO_WRP9                   0xf
  #define S_FP_FIFO_WRP9                   1

  #define A_FP_FIFO_WRP8                   0x811a
  #define M_FP_FIFO_WRP8                   0xf
  #define S_FP_FIFO_WRP8                   1

  #define A_FP_FIFO_WRP7                   0x811b
  #define M_FP_FIFO_WRP7                   0xf
  #define S_FP_FIFO_WRP7                   1

  #define A_FP_FIFO_WRP6                   0x811c
  #define M_FP_FIFO_WRP6                   0xf
  #define S_FP_FIFO_WRP6                   1

  #define A_FP_FIFO_WRP5                   0x811d
  #define M_FP_FIFO_WRP5                   0xf
  #define S_FP_FIFO_WRP5                   1

  #define A_FP_FIFO_WRP4                   0x811e
  #define M_FP_FIFO_WRP4                   0xf
  #define S_FP_FIFO_WRP4                   1

  #define A_FP_FIFO_WRP3                   0x811f
  #define M_FP_FIFO_WRP3                   0xf
  #define S_FP_FIFO_WRP3                   1

  #define A_FP_FIFO_WRP2                   0x8120
  #define M_FP_FIFO_WRP2                   0xf
  #define S_FP_FIFO_WRP2                   1

  #define A_FP_FIFO_WRP1                   0x8121
  #define M_FP_FIFO_WRP1                   0xf
  #define S_FP_FIFO_WRP1                   1

  #define A_FP_FIFO_WRP0                   0x8122
  #define M_FP_FIFO_WRP0                   0xf
  #define S_FP_FIFO_WRP0                   1

  #define A_RDEN_C_CNT                     0x8123
  #define M_RDEN_C_CNT                     0xffffffff
  #define S_RDEN_C_CNT                     1

  #define A_REF_CNT                        0x8124
  #define M_REF_CNT                        0xffffffff
  #define S_REF_CNT                        1

  #define A_DCTL0                          0x8125
  #define M_DCTL0                          0xf
  #define S_DCTL0                          1

  #define A_DCTL1                          0x8126
  #define M_DCTL1                          0xf
  #define S_DCTL1                          1

  #define A_LVM_CNT_V                      0x8127
  #define M_LVM_CNT_V                      0x3ff
  #define S_LVM_CNT_V                      1

/* addresses 0x8200:0x8320, memories */

  #define A_STACK                          0x8200
  #define M_STACK                          0x3ff
  #define S_STACK                          0x10

  #define A_FP_FIFO17                      0x8210
  #define M_FP_FIFO17                      0xffff
  #define S_FP_FIFO17                      0x10

  #define A_FP_FIFO16                      0x8220
  #define M_FP_FIFO16                      0xffff
  #define S_FP_FIFO16                      0x10

  #define A_FP_FIFO15                      0x8230
  #define M_FP_FIFO15                      0xffff
  #define S_FP_FIFO15                      0x10

  #define A_FP_FIFO14                      0x8240
  #define M_FP_FIFO14                      0xffff
  #define S_FP_FIFO14                      0x10

  #define A_FP_FIFO13                      0x8250
  #define M_FP_FIFO13                      0xffff
  #define S_FP_FIFO13                      0x10

  #define A_FP_FIFO12                      0x8260
  #define M_FP_FIFO12                      0xffff
  #define S_FP_FIFO12                      0x10

  #define A_FP_FIFO11                      0x8270
  #define M_FP_FIFO11                      0xffff
  #define S_FP_FIFO11                      0x10

  #define A_FP_FIFO10                      0x8280
  #define M_FP_FIFO10                      0xffff
  #define S_FP_FIFO10                      0x10

  #define A_FP_FIFO9                       0x8290
  #define M_FP_FIFO9                       0xffff
  #define S_FP_FIFO9                       0x10

  #define A_FP_FIFO8                       0x82a0
  #define M_FP_FIFO8                       0xffff
  #define S_FP_FIFO8                       0x10

  #define A_FP_FIFO7                       0x82b0
  #define M_FP_FIFO7                       0xffff
  #define S_FP_FIFO7                       0x10

  #define A_FP_FIFO6                       0x82c0
  #define M_FP_FIFO6                       0xffff
  #define S_FP_FIFO6                       0x10

  #define A_FP_FIFO5                       0x82d0
  #define M_FP_FIFO5                       0xffff
  #define S_FP_FIFO5                       0x10

  #define A_FP_FIFO4                       0x82e0
  #define M_FP_FIFO4                       0xffff
  #define S_FP_FIFO4                       0x10

  #define A_FP_FIFO3                       0x82f0
  #define M_FP_FIFO3                       0xffff
  #define S_FP_FIFO3                       0x10

  #define A_FP_FIFO2                       0x8300
  #define M_FP_FIFO2                       0xffff
  #define S_FP_FIFO2                       0x10

  #define A_FP_FIFO1                       0x8310
  #define M_FP_FIFO1                       0xffff
  #define S_FP_FIFO1                       0x10

  #define A_FP_FIFO0                       0x8320
  #define M_FP_FIFO0                       0xffff
  #define S_FP_FIFO0                       0x10

/* addresses 0x8400:0x8740, memories */

  #define A_DG_RAM4_DG0                    0x8400
  #define M_DG_RAM4_DG0                    0x3ffff
  #define S_DG_RAM4_DG0                    0x40

  #define A_DG_RAM3_DG0                    0x8440
  #define M_DG_RAM3_DG0                    0x3ffff
  #define S_DG_RAM3_DG0                    0x40

  #define A_DG_RAM2_DG0                    0x8480
  #define M_DG_RAM2_DG0                    0x3ffff
  #define S_DG_RAM2_DG0                    0x40

  #define A_DG_RAM1_DG0                    0x84c0
  #define M_DG_RAM1_DG0                    0x3ffff
  #define S_DG_RAM1_DG0                    0x40

  #define A_DG_RAM0_DG0                    0x8500
  #define M_DG_RAM0_DG0                    0x3ffff
  #define S_DG_RAM0_DG0                    0x40

  #define A_SSET_MAP_RAM_P2                0x8540
  #define M_SSET_MAP_RAM_P2                0xf
  #define S_SSET_MAP_RAM_P2                0x40

  #define A_SSET_MAP_RAM_P1                0x8580
  #define M_SSET_MAP_RAM_P1                0xf
  #define S_SSET_MAP_RAM_P1                0x40

  #define A_S_FIFO1                        0x85c0
  #define M_S_FIFO1                        0xffff
  #define S_S_FIFO1                        0x40

  #define A_S_FIFO0                        0x8600
  #define M_S_FIFO0                        0xffffffff
  #define S_S_FIFO0                        0x40

  #define A_DG_RAM4_DG1                    0x8640
  #define M_DG_RAM4_DG1                    0x3ffff
  #define S_DG_RAM4_DG1                    0x40

  #define A_DG_RAM3_DG1                    0x8680
  #define M_DG_RAM3_DG1                    0x3ffff
  #define S_DG_RAM3_DG1                    0x40

  #define A_DG_RAM2_DG1                    0x86c0
  #define M_DG_RAM2_DG1                    0x3ffff
  #define S_DG_RAM2_DG1                    0x40

  #define A_DG_RAM1_DG1                    0x8700
  #define M_DG_RAM1_DG1                    0x3ffff
  #define S_DG_RAM1_DG1                    0x40

  #define A_DG_RAM0_DG1                    0x8740
  #define M_DG_RAM0_DG1                    0x3ffff
  #define S_DG_RAM0_DG1                    0x40

/* addresses 0x8800:0x8880, memories */

  #define A_V_P_RAM0                       0x8800
  #define M_V_P_RAM0                       0xffffffff
  #define S_V_P_RAM0                       0x80

  #define A_V_P_RAM1                       0x8880
  #define M_V_P_RAM1                       0xffff
  #define S_V_P_RAM1                       0x80

/* addresses 0x8c00:0x8f00, memories */

  #define A_TOPO1                          0x8c00
  #define M_TOPO1                          0x3ffff
  #define S_TOPO1                          0x100

  #define A_TOPO0                          0x8d00
  #define M_TOPO0                          0x3ffff
  #define S_TOPO0                          0x100

  #define A_SCRAM_A                        0x8e00
  #define M_SCRAM_A                        0xff
  #define S_SCRAM_A                        0x100

  #define A_SCRAM_B                        0x8f00
  #define M_SCRAM_B                        0xff
  #define S_SCRAM_B                        0x100

/* addresses 0xa000:0xb800, memories */

  #define A_SCRAM_C                        0xa000
  #define M_SCRAM_C                        0x3ff
  #define S_SCRAM_C                        0x400

  #define A_URAM5                          0xa400
  #define M_URAM5                          0xffff
  #define S_URAM5                          0x400

  #define A_URAM4                          0xa800
  #define M_URAM4                          0xffffffff
  #define S_URAM4                          0x400

  #define A_URAM3                          0xac00
  #define M_URAM3                          0xffffffff
  #define S_URAM3                          0x400

  #define A_URAM2                          0xb000
  #define M_URAM2                          0xffffffff
  #define S_URAM2                          0x400

  #define A_URAM1                          0xb400
  #define M_URAM1                          0xffffffff
  #define S_URAM1                          0x400

  #define A_URAM0                          0xb800
  #define M_URAM0                          0xffffffff
  #define S_URAM0                          0x400

#ifdef __cplusplus
}
#endif

#endif
