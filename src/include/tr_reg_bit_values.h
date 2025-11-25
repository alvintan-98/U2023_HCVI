#if !defined(TR_REG_BIT_VALUES_H)
#define TR_REG_BIT_VALUES_H

/**********************************************************************************

    Copyright (C) Trillium, A Division of LTX 1989.  All rights reserved.      

    Filename: tr_reg_bit_values.h    (See also tr_reg_bit_values.c)
 
    Created:  Rod Jackson,  March 15, 1989   RTTS structure definitions

    Purpose:  To define the Trillium hardware register values that are uniquely
              defined by the hardware engineers to correspond to certain voltage,
              current, or other ranges.
    Example:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
      4-5-90  .MED.	Restructured lookup tables for Micromaster code.
      10-29-92   vas    Added bit definitions for FTLCS2 register
      11-17-92   vas    Added bit definitions for EFM/MCM mode control registers  
      03-22-93   TJL    Added bit definitions for ADCU (Delta Series),
                        removed NGM code.
      04-16-93   WRC    Added bit definitions for DSPC, misc relays, and some FARM functions
      04-19-93   ERD    Added bit definitions for DS measure current pmu rtt
      04-20-93   TJL    Added bit definitions for CPMU.
      04-27-93   TJL    Added more bit defs for CPMU.
      06-02-93   WRD    Modified DS CALXX to CAL1 relay
      06-03-93   ERD    Added bit definitions for DPS
      06-10-93   WRC    Added bit definitions for PPMU
      06-23-93   JNN    Added D100 set pin support.
      06-28-93   WRC    Added more bit definitions for PPMU
      11-10-93   WRC    Added bit definitions for FARM50 Low Speed Stuff
      02-15-94   BS     Changed EVr_PS_RELAY_DELAY from 10 mS to 15 mS as per Victor P's request
      06-05-95   vas    Revised EVr_LS_LO_BIT and EVr_LS_HI_BIT for D50
                        Added EVr_PS_VOLTAGE_ON_DELAY definition
      06-14-95   vas    Added EVr_PS_COMP_LEVELx definitions
      09-04-96   vas    Added EVr_PMU_POWER_STATE_DELAY and EVr_PMU_CONN_DELAY definitions
      12-17-96   vas    Revised for Delta NT (SPR LTXtr08407).
      07-01-97   vas    Revised low speed control bits for Delta NT (SPR LTXtr12059).
      08-12-97   vas    Revised for Delta NT (SPR LTXtr12059).
      03-03-98   vas    Correct coding error in EVr_LS_LO_BITS for Delta NT (SPR LTXtr12096).
      05-15-98   vas    Correct coding error in EVr_LS_xx_BITS for Delta NT (SPR LTXsj21050).
      06-11-99   vas    Revised TSPERIOD min/max values for Fusion HF (SPR LTXun04682).
      05-22-00   htc    Change LSB value for VX500 (SPR LTXun10324).
      02-01-01   jw     Added EVr_PEVX_xxxx definitions and EVr_EXEC_xx for VX4 (SPR LTXun14290)
      04-10-01   jw     Added VX4 PPMU current range bits definitions (SPR LTXun16348)
      04-24-01   jw     Added bit definitions for VX4 register PERLY, PPRNG and PECAL (SPR LTXun16384)
      02-05-07   jt     Move evC_PinResourceType to UTLResource.hxx
      
***********************************************************************************/

#include "tr_typedefs.h"
#include "dev/UTLResourceManager.h"

/* ***************************************************************************** */
/* Common Vx250, Vx500, & Vx4 bit definitions                                    */
/* ***************************************************************************** */

#define EVr_ADC_2V_RANGE		0x2
#define EVr_ADC_8V_RANGE		0x1
#define EVr_ADC_32V_RANGE		0x0
#define EVr_AM_BUS_OFF			0x8		/* input mux selection */
#define EVr_AM_TRILL_VM_BUS		0xC
#define EVr_AM_LTX_IM_BUS		0xA
#define EVr_AM_LTX_VM_BUS		0x9
#define EVr_AM_VI_ON			0x3		/* AMSQ selections */
#define EVr_AM_VI_OFF			0x2
#define EVr_AM_DPS_ON			0x30
#define EVr_AM_DPS_OFF			0x20
#define EVr_AM_RELAY_ON			0x1		/* AMDIF control */
#define EVr_AM_RELAY_OFF		0x0

							/* DDPS bit definitions */
#define EVr_PS_RELAY_HD1		0x1
#define EVr_PS_RELAY_HD2		0x2
#define EVr_PS_RELAY_DELAY		15e-3		/* relay contact delay */
#define EVr_PS_VOLTAGE_DELAY      	20E-6           /* voltage_ps delay */
#define EVr_PS_VOLTAGE_ON_DELAY      	5e-3            /* voltage_ps DUTP on delay */

							/* PMU definitions */
#define EVr_PMU_CURRENT_DELAY      	20E-6           /* current_pmu delay */
#define EVr_PMU_VOLTAGE_DELAY	        20E-6           /* voltage_pmu delay */

							/* Pin Reference definitions */
#define EVr_LEVEL_DELAY			5e-3		/* 5mS settling time */
#define EVr_LOAD_RANGE_BIT		0x8000		/* position of load range bit */

							/* VI bit definitions */
#define EVr_VI_VR_BITS 			0xC0		/* VIRNG bit fields */
#define EVr_VI_FRC_BIT			0x8000
#define EVr_VI_IR_BITS			0x7000
#define EVr_VI_FM_BITS			0x30		/* force multiplier */
#define EVr_VI_POWER_UP			0xC000
#define EVr_VI_POWER_DOWN		0x0
#define EVr_VI_POWER_MASK		0xC070
#define EVr_VI_VM_MODE			0x2080		/* measure mode selections */
#define EVr_VI_IM_MODE			0x2000
#define EVr_VI_MMODE_MASK		0x2080	
#define EVr_VI_MEAS_MODE_BIT		0x2000
#define EVr_VI_MEASV_BIT		0x80

#define EVr_ADCU_CONNECTED              0x7             /* ADCU connected bits */

							/* VICCL bit fields */
#define EVr_VI_IL_BITS			0xFF00
#define EVr_VI_VLR_BITS			0x30

							/* Low Speed Control definitions */
#define EVr_FT_INPUT_MASK		0x31
#define EVr_FT_INPUT_MUX		0x0
#define EVr_FT_OFF			0x0
#define EVr_FT_PAT_TRIG1		0x0
#define EVr_FT_PAT_TRIG2		0x0
#define EVr_FT_SCLK			0x0

#define EVr_RE_OUTPUT_MASK		0xD
#define EVr_RE_OUTPUT_MUX		0x0
#define EVr_RE_OFF			0x0
#define EVr_RE_DUT_TRIG			0x0

#define EVr_PATT_TRIG1_BIT		0x80
#define EVr_PATT_TRIG2_BIT		0x200
#define EVr_DUT_TRIG_BIT		0x40
#define EVr_MUX_MODE_ON			0x10000		/* used to identify a mux pin to RTLS */

#define EVr_FT_MUX_WP			0x2
#define EVr_FT_MODE_WP			0x40
#define EVr_FT_MODE_SHIFT		4
#define EVr_FT_DUAL_WP			0x8000
#define EVr_FT_DUAL_SHIFT		14
#define EVr_FT_PRIM_SC			0x100C
#define EVr_FT_ALT_SC			0x1808
#define EVr_FT_DUAL_SC			(EVr_FT_PRIM_SC | EVr_FT_ALT_SC)
#define EVr_FT_NO_SC			0x1008
#define EVr_FT_DROFF			0x0040
#define EVr_FT_ARZ			 	0x0050
#define EVr_FT_FRZ				0x0060
#define EVr_FT_ANRZ				0x0070
#define EVr_FT_DRIVER_MASK		0x0030               /* bits used for driver mode without wp bits */
#define EVr_FT_DRIVER_WP		0x0040               /* write protect bits for driver mode */ 
#define EVr_FT_EFM_RZ                   0x0004
#define EVr_FT_EFM_RO                   0x0005
#define EVr_FT_EFM_NRZ                  0x0006
#define EVr_FT_EFM_RTC                  0x0007
#define EVr_FT_DRIVE_EFM_MASK		0x0003           /* bits used for drive format, without enable write bit */
#define EVr_FT_DRIVE_EFM_WP		0x0004           /* write enable bit for drive format */ 

#define EVr_LS_HI_BIT			0x2
#define EVr_LS_LO_BIT			0x1
#define EVr_LS_ON_BIT			0x4
#define EVr_LS_OFF_BIT			0x8
#define EVr_LS_HL_BITS			(EVr_LS_HI_BIT | EVr_LS_LO_BIT)
#define EVr_LS_OO_BITS			(EVr_LS_ON_BIT | EVr_LS_OFF_BIT)
#define EVr_LS_MUX_BIT			0x1
#define EVr_LS_MUX_WP			0x2
#define EVr_LS_PRIM_BIT			0x4
#define EVr_LS_PRIM_WP			0x8
#define EVr_LS_ALT_BIT			0x800
#define EVr_LS_ALT_WP			0x1000
#define EVr_LS_EXTEND_BIT		0x4000
#define EVr_LS_EXTEND_WP		0x8000
#define EVr_LS_DUAL_BIT			0x100
#define EVr_LS_DUAL_WP			0x200

#define EVr_FT_INPUT_PIN		0x0
#define EVr_RE_OUTPUT_PIN		0x0
#define EVr_LS_HI_BITS                  0x300
#define EVr_LS_LO_BITS                  0x200
#define EVr_LS_ON_BITS                  0xC00
#define EVr_LS_OFF_BITS                 0x800

#define EVr_LS_PROTECT                  0x00200000
#define EVr_SCLK_INH_BIT		0x1
#define EVr_SCLK_FRUN_BIT		0x2
#define EVr_SCLK_GATE_BIT		0x4
#define EVr_SCLK_WP_BIT			0x8
#define EVr_EXT_SYNC			0x40
#define EVr_TRIGGER1_MASK		0x300
#define EVr_TRIGGER2_MASK		0x3000
#define EVr_TRIGGER1_TRACK		0x100
#define EVr_TRIGGER1_SSYNC		0x300
#define EVr_TRIGGER2_TRACK		0x1000
#define EVr_TRIGGER2_SSYNC		0x3000
#define TR_READ_BUSY_TIMEOUT_LOOP       100
#define EVr_EV_PT_LOAD_ATTR_CMPDIFF_MASK 0x10

#define EVh_LODI_TERM_DIS_MASK           0x4
#define EVh_LODI_TERM_DIS_BIT            0x4
#define EVh_LODI_TERM_DIS_WE             0x8
#define EVh_SD_TXDSRCDA_MASK             0x7f
#define EVh_SD_TXDSRCDA_BK_RAM           0x0
#define EVh_SD_TXDSRCDA_SDRAM            0x6
#define EVh_SD_TXDSRCDA_HIGH             0x3
#define EVh_SD_TXDSRCDA_LOW              0x4
#define EVh_SD_CMPCHMSK_MASK             0x55
#define EVh_SD_CMPCHMSK_ALL              0x55
#define EVh_SD_CMPCHMSK_WE               0xAA

#define EVr_HSIO_ICLAMP_ENA_MASK    0x4000
#define EVr_HSIO_PPMU_ICLAMP_ENA    0xC000
#define EVr_HSIO_PPMU_ICLAMP_DIS    0x8000
#define EVr_HSIO_PPMU_VCLAMP_ENA    0x0C00
#define EVr_HSIO_PPMU_VCLAMP_DIS    0x0800
#define EVr_HSIO_PPMU_VFORCE_MODE   0x0002
#define EVr_HSIO_PPMU_IFORCE_MODE   0x0003
#define EVr_HSIO_PPMU_IMEAS_MODE    0x000C
#define EVr_HSIO_PPMU_VMEAS_MODE    0x0008
#define EVr_HSIO_PPMU_LOOP_ENA      0x30
#define EVr_HSIO_PPMU_LOOP_DIS      0x20
#define EVr_HSIO_IRANGE_WE          0x100
#define EVr_HSIO_IRANGE_MASK        0x0FF
#define EVr_HSIO_32MA_IRANGE        0x80
#define EVr_HSIO_8MA_IRANGE         0x40
#define EVr_HSIO_PPMUDRV_CONN          0x4A00
#define EVr_HSIO_PPMUDRV_DIS_CONN      0x4800
#define EVr_HSIO_PPMUCFG_SENSE_REMOTE  0x20F0
#define EVr_HSIO_PPMUCFG_SENSE_LOCAL   0x30F0
#define EVr_HSIO_CHDIAG_SENSE_REMOTE   0x1000
#define EVr_HSIO_CHDIAG_SENSE_LOCAL    0x1800

#define EVr_HSIO_CPU_FIFO_NOT_EMPTY    0x0800
#define EVr_HSIO_DUT_RLY_BUSY          0x00000001
#define EVr_HSIO_DAC_BUSY              0x00000004
#define EVr_HSIO_ADC_BUSY              0x00000008
#define EVr_HSIO_DDS_BUSY              0x00000080
#define EVr_HSIO_ANY_BUSY              0x80000000

#define EVr_HSIO_LEVEL_DAC_DELAY    100e-6      // Wait the final number from hardware team
     
#define EVr_LEVEL_DAC_DELAY	250e-6		/* Edge6420 Dac Swing Time */

// #define EVr_LEVEL_DAC_DELAY_HD	        400.0e-6  /* delay value required to update DACs per Joe A. */
// #define EVr_LEVEL_DAC_DELAY_HV	        250e-6    /* needs update for PECHV */

							/* Pattern execution definitions */

#define EVr_AC_PAUSE_OFF		0x0000
#define EVr_AC_PAUSE_ON			0x0000
#define EVr_AC_SSTEP			0x0000
#define EVr_AC_RESTART_CODE		0x900004	/* JMP - SDP instuction */
#define EVr_AC_PATT_ABORT		0xA
#define EVr_AC_PATT_EXEC		0x3
#define EVr_AC_PATT_CONT		0xF
#define EVr_AC_PATT_END			0xB
#define EVr_AC_BUSY_BIT			0x1
#define EVr_AC_RESET_CONT_FLAG          0x200
#define EVr_AC_CONT_FLAG                0x100
#define EVr_AC_F_STATUS_QUAD0		0x1
#define EVr_AC_F_STATUS_QUAD1		0x2
#define EVr_AC_F_STATUS_QUAD2		0x4
#define EVr_AC_F_STATUS_QUAD3		0x8
#define EVr_AC_F_STATUS_QUAD4		0x10
#define EVr_AC_F_STATUS_QUAD5		0x20
#define EVr_AC_F_STATUS_QUAD6		0x40
#define EVr_AC_F_STATUS_QUAD7		0x80
#define EVr_AC_PATT_IFAIL_QUAD0		0x100
#define EVr_AC_PATT_IFAIL_QUAD1		0x400
#define EVr_AC_PATT_IFAIL_QUAD2		0x1000
#define EVr_AC_PATT_IFAIL_QUAD3		0x4000
#define EVr_AC_PATT_IFAIL_QUAD4		0x10000
#define EVr_AC_PATT_IFAIL_QUAD5		0x40000
#define EVr_AC_PATT_IFAIL_QUAD6		0x100000
#define EVr_AC_PATT_IFAIL_QUAD7		0x400000

#define EVr_AC_GLOBAL_F_BIT		0x10000         /* used to read func fail bits in TSFS */
#define EVr_AC_PATT_IFAIL_OFF		0xAAAA00

#define EVr_AC_RESET_FLAG1		0x2
#define EVr_AC_SET_FLAG1		0x3
#define EVr_AC_RESET_FLAG2		0x8
#define EVr_AC_SET_FLAG2		0xC
#define EVr_AC_RESET_FLAG3		0x20
#define EVr_AC_SET_FLAG3		0x30
#define EVr_AC_SET_INTF			0xC0
#define EVr_AC_RESET_CONT		0x200		/* IGTSMD bit flags */

							/* TPAT status register definitions */
#define EVr_TPA_TB_INT			0x1
#define EVr_TPA_LB_INT			0x2
#define EVr_TPA_TB_BUSY			0x4
#define EVr_TPA_LB_BUSY			0x8
#define EVr_TPA_DLY_ON			0x10
#define EVr_TPA_DMA_ON			0x20
#define EVr_TPA_DMA_ERR			0x40
#define EVr_TPA_ENV_SEL			0x80
#define EVr_TPA_FBM_ON			0x100
#define EVr_TPA_SET_BANK0		0xA0
#define EVr_TPA_SET_BANK1		0xC0
#define EVr_TPA_BANK_MASK		0x60
#define EVr_TPA_BANK1			0x40 		/* anything not a bank 1 is a bank 0 */
#define EVr_TPA_SET_VERTICAL		0x15
#define EVr_TPA_SET_HORIZONTAL		0x16
#define EVr_TPA_SET_ZEROS		0x500
#define EVr_TPA_SET_ONES		0x600
#define EVr_TPA_SET_FB			0x400

#define EVr_MM_RTD_STAGES       	8.0		/* MM a */
#define EVr_MMP_RTD_STAGES      	8.5		/* MM b */
#define EVr_MMP_RTD_STAGES_R2		8.0		/* MM b with TCON4a */
#define EVr_DM_RTD_STAGES       	7.0		/* DM */
#define EVr_HT_RTD_STAGES       	6.0		/* HIPER card option */

#define EVr_PA_GAIN_RNG0 		66.6667e-9 	/* Fixed range translations */
#define EVr_PA_OFFSET_RNG0 		33.3333e-9
#define EVr_PA_GAIN_RNG1 		666.667e-9
#define EVr_PA_OFFSET_RNG1 		273.367e-6
#define EVr_PA_GAIN_RNG2 		6.66667e-6
#define EVr_PA_OFFSET_RNG2 		3.00667e-3
#define EVr_PA_GAIN_RNG3 		66.6667e-6
#define EVr_PA_OFFSET_RNG3 		30.3400e-3
#define EVr_PA_TIME_TO_CURRENT 		1e-11

#define EVr_PA_I_AR_VALUE		1e-3
#define EVr_PA_LOW_IMPEDANCE		0x3
#define EVr_PA_HIGH_IMPEDANCE		0x2

#define EVr_DM_DWDSM_MCM		0x4000	/* enable MCM mode: DPM Waveform Select */
#define EVr_DM_DWDSM_EFM		0x6000	/* enable EFM mode: DPM Waveform Select */
#define EVr_DM_DWDSM2_MCM		0x4000	/* enable MCM mode: DPM Waveform Select 2 */
#define EVr_DM_DWDSM2_EFM		0x6000	/* enable EFM mode: DPM Waveform Select 2 */
#define EVr_DM_DPASMD2_MCM		0x2	/* enable MCM mode: DPAG Status & Mode 2 */
#define EVr_DM_DPASMD2_EFM		0x3	/* enable EFM mode: DPAG Status & Mode 2 */
#define EVr_DM_DPDSM_MCM		0x4000	/* enable MCM mode: DPM Diagnostic Status & Mode 2 */
#define EVr_DM_DPDSM_EFM		0x6000	/* enable EFM mode: DPM Diagnostic Status & Mode 2 */
#define EVr_DM_CPDMD_MCM		0x280	/* enable MCM mode: CPM Diagnostic Mode register */
#define EVr_DM_CPDMD_EFM		0x0C0	/* enable EFM mode: CPM Diagnostic Mode register */
#define EVr_DM_FTSMD_MCM		0x80	/* enable MCM mode: Formatter Mode register */
#define EVr_DM_FTSMD_EFM		0xC0	/* enable EFM mode: Formatter Mode register */
#define EVr_DM_CAPTURE_PHASE_A          0x200   /* capture Phase A response data: CPM Diagnostic Mode register */
#define EVr_DM_CAPTURE_PHASE_B          0x300   /* capture Phase B response data: CPM Diagnostic Mode register */
#define EVr_DM_PERIOD_TSM_BIT8          0x200   /* global period timeset map selection bit 8 */
#define EVr_DM_PERIOD_TSM_BIT9          0x400   /* global period timeset map selection bit 9 */
#define EVr_DM_PERIOD_TSM_WP            0x800   /* global period timeset map selection write enable */
#define EVr_DM_FORMAT_TSM_BIT8          0x8     /* global format timeset map selection bit 8 */
#define EVr_DM_FORMAT_TSM_BIT9          0x10    /* global format timeset map selection bit 9 */
#define EVr_DM_FORMAT_TSM_WP            0x20    /* global format timeset map selection write enable */
#define EVr_DM_RESPONSE_TSM_BIT8        0x20    /* global response timeset map selection bit 8 */
#define EVr_DM_RESPONSE_TSM_BIT9        0x40    /* global response timeset map selection bit 9 */
#define EVr_DM_RESPONSE_TSM_WP          0x80    /* global repsonse timeset map selection write enable */


#if defined(TPA)

/* ***************************************************************************** */
/* Common Vx250, Vx500, Vx4 lookup tables                                        */
/* ***************************************************************************** */
struct evR_lookup_table_t {
  tr_float_t max;				/* absolute maximum value to compare against */
  unsigned32 bits;				/* bit setting for that range */
  unsigned32 force_index;			/* index into reg_info array for force range */
  unsigned32 measure_index;			/* index into reg_info array for measure range */
};

typedef struct evR_lookup_table_t evR_lookup_t[];	/* array of tables */

extern evR_lookup_t evR_pmu_i_ranges;
extern evR_lookup_t evR_pmu_v_ranges;
extern evR_lookup_t evR_dps800mA_ranges;
extern evR_lookup_t evR_dps4A3R_ranges;
extern evR_lookup_t evR_dps4A5R_ranges;
extern evR_lookup_t evR_ppmu_ranges;
extern evR_lookup_t evR_ppmu_i_ranges;
extern evR_lookup_t evR_ppmu_v_ranges;

#endif /* TPA */

/* Segment Enable (SEGEN) bits */
#define EVr_SEGEN_WRITE_BIT	0x00010000
#define EVr_SEGEN_DATA_MASK	0x0000FFFF
/* Cross segment flag register (XSEGF) bits */
#define EVr_XSEGF_WRITE_BIT	0x00010000
#define EVr_SEGCXT_SID		0x80000000 /* used by SEGCXT and TSEGCXT */
#define EVr_SEGCXT_SEN		0x40000000 /* used by SEGCXT and TSEGCXT */
#define EVr_SEGCXT_ID_MASK	0x0FFFFFFF /* used by SEGCXT and TSEGCXT */
#define EVr_INVALID_SEGCXT_ID		0x00000000	/* used by  SEGCXT */
#define EVr_INVALID_TEST_SEGCXT_ID	0x00000000	/* used by TSEGCXT */
#define EVr_ENABLE_ALL_SEGCXT_ID        0x08000000      /* used by TSEGCXT for enabling all boards */
#define EVe_PERIOD_ALL_PIN_WRITE 0x00000100 /* used by FASCPER */
#define EVr_TGMODE_VLSI_MODE 0x00000000 /* used by PSeq driver to set VLSI mode */
#define EVr_TGMODE_MSD_MODE  0x00000001 /* used by PatSetup driver to set MSD mode */
#define EVr_TGMODE_VLSI_MODE2 0x00000002 /* used by PatSetup driver to set VLSI mode */
#define EVr_TGMODE_HS4_VLSI_MODE2 0x00000003 /* used by PatSetup HS4 driver to set VLSI mode */
#define EVr_PSTT_ENABLE_GLOBAL_HOLD  0xC0000000 /* used by PatSetup driver to enable the Period Dash on timeset 63 */
#define EVr_PSTT_DISABLE_GLOBAL_HOLD 0x80000000 /* used by PatSetup driver to disable the Period Dash on timeset 63 */

/*********************************************************************************/
/* Common Vx250, Vx500, Vx4 definitions                                          */
/*********************************************************************************/

                                        /* ADCU bit definitions */
#define EVr_ADC_POLL_DELAY                   30e-6      /* delay after ADC conversion */

/* each of the following delays are set at 1mS to allow for relay settling on the ADCU */
#define EVr_PS_POLL_DELAY		     1e-3	/* delay for PS_pattern ADC conversion */
#define EVr_PS_CURRENT_DELAY           	     1e-3	/* DDPS test/measure current delay */
#define EVr_PMU_MEAS_DELAY                   1e-3       /* delay required for max voltage change from last meas */
#define EVr_CALB_MEAS_DELAY                  1e-3       /* delay required for closing analog switch to CALB bus */ 
/*#define EVr_PMU_POWER_STATE_DELAY            2e-3   */    /* delay required for PMU power up/down (PMLOOPC) */
#define EVr_PMU_POWER_STATE_DELAY            20e-6      /* delay required for PMU power up/down (PMLOOPC) */
#define EVr_PMU_CONN_DELAY                   1.5e-3     /* delay required for PMU output connection relays */

#define EVr_ADCU_2V_RANGE                    0x0     /* bit values for ADVRNG, voltage range */
#define EVr_ADCU_4V_RANGE                    0x1
#define EVr_ADCU_8V_RANGE                    0x2
#define EVr_ADCU_16V_RANGE                   0x3
#define EVr_ADCU_32V_RANGE                   0x4
#define EVr_ADCU_BUS_OFF                     0x0     /* bit values for ADCONN, measure connection */
#define EVr_ADCU_PMU_BUS                     0x1
#define EVr_ADCU_CALB_BUS                    0x2
#define EVr_ADCU_MEAS_BUS                    0x3
#define EVr_ADCU_FSU_BUS                     0x4
#define EVr_ADCU_TCAL_BUS                    0x5
#define EVr_ADCU_CALBUS_TO_CALIO_MASK        0x4     /* bit values for ADBUS */
#define EVr_ADCU_CALBUS_TO_CALIO_OFF         0x8
#define EVr_ADCU_CALBUS_TO_CALIO_ON          0xC
#define EVr_ADCU_HCALIO_TO_HCALB_MASK        0x100   /* CALIO sense hi to CALB sense hi */
#define EVr_ADCU_HCALIO_TO_HCALB_OFF         0x200
#define EVr_ADCU_HCALIO_TO_HCALB_ON          0x300
#define EVr_ADCU_LCALIO_TO_LCALB_MASK        0x400   /* CALIO sense lo to CALB sense lo */
#define EVr_ADCU_LCALIO_TO_HCALB_OFF         0x800
#define EVr_ADCU_LCALIO_TO_HCALB_ON          0xC00
#define EVr_ADCU_CALIO_TO_CALB_MASK          0x500
#define EVr_ADCU_CALIO_TO_CALB_OFF           0xA00
#define EVr_ADCU_CALIO_TO_CALB_ON            0xF00   /* CALIO sense lo & hi to CALB sense lo & hi */


/*---- CPMU bit definitions ----*/
#define EVr_PMU_I_RANGE_DELAY                250e-6  /* make-before-break range switch delay */
#define EVr_PMU_POWER_UP                     0x03    /* bit code for powering up PMU */
#define EVr_PMU_POWER_DOWN                   0x02    /* bit code for powering down PMU */
#define EVr_PMU_POWER_MASK                   0x01    /* readback mask for power status */
#define EVr_PMU_FORCE_I                      0x00    /* bit code for forcing current */
#define EVr_PMU_FORCE_V                      0x01    /* bit code for forcing voltage */
#define EVr_PMU_FORCE_MASK                   0x01    /* readback mask for force mode */
#define EVr_PMU_2V_RANGE                     0x00    /* CPMU voltage range bit codes */
#define EVr_PMU_4V_RANGE                     0x01
#define EVr_PMU_8V_RANGE                     0x02
#define EVr_PMU_16V_RANGE                    0x03
#define EVr_PMU_32V_RANGE                    0x04
#define EVr_PMU_250uA_RANGE                  0x001   /* CPMU current range bit codes */
#define EVr_PMU_500uA_RANGE                  0x002
#define EVr_PMU_1mA_RANGE                    0x004
#define EVr_PMU_2mA_RANGE                    0x008
#define EVr_PMU_4mA_RANGE                    0x010
#define EVr_PMU_8mA_RANGE                    0x020
#define EVr_PMU_16mA_RANGE                   0x040
#define EVr_PMU_32mA_RANGE                   0x080
#define EVr_PMU_64mA_RANGE                   0x100
#define EVr_PMU_128mA_RANGE                  0x200
#define EVr_PMU_256mA_RANGE                  0x400
#define EVr_CPMU_SECT0_MASK                  0xF     /* bit values for PMSECT register */
#define EVr_CPMU_SECT0_OFF                   0x10
#define EVr_CPMU_SECT0_ON                    0x1F
#define EVr_CPMU_SECT1_MASK                  0xF00
#define EVr_CPMU_SECT1_OFF                   0x1000
#define EVr_CPMU_SECT1_ON                    0x1F00
#define EVr_CPMU_CALBUS_MASK                 0xF     /* bit values for PMCALRLY register*/
#define EVr_CPMU_CALBUS_OFF                  0x10
#define EVr_CPMU_CALBUS_ON                   0x1F
#define EVr_CPMU_OUT_MASK                    0xF     /* bit values for PMCONN register */
#define EVr_CPMU_OUT_OFF                     0x0
#define EVr_CPMU_OUT_ON                      0xF

#define EVr_PMU_MEAS_NONE                    0x0     /* bit value for PMU in no measurement mode */
#define EVr_PMU_MEAS_I                       0x1     /* bit value for PMU connect in measure current mode */
#define EVr_PMU_MEAS_V                       0x2     /* bit value for PMU connect in voltage measure mode */
#define EVr_PMU_MEAS_TEST                    0x3     /* bit value for PMU connected for measuring a test point */
                                                        /* PECS bit definitions */

#define EVr_PIN_RELAY_DELAY		500e-6		/* Delay for DCL and MEAS relays (NOT PPMU: 2e-3)*/

#define EVr_PPMU_FV_ENABLE_MASK		0x4000		/* PPMU Force Voltage Enable */
#define EVr_PPMU_FV_ENABLE_ON		0xC000
#define EVr_PPMU_FV_ENABLE_OFF		0x8000

#define EVr_PPMU_300NA_RANGE            0x0200
#define EVr_PPMU_1_2UA_RANGE            0x0240
#define EVr_PPMU_5UA_RANGE              0x0280
#define EVr_PPMU_78UA_RANGE             0x0300
#define EVr_PPMU_312UA_RANGE            0x0340
#define EVr_PPMU_1_25MA_RANGE           0x0380
#define EVr_PPMU_5MA_RANGE              0x03c0

#define EVr_PPMU_5V_RANGE               0x800        /*  5V Range (-1.25V to 3.75V) */
#define EVr_PPMU_20V_RANGE              0xc00        /* 20V Range (-5V to 15V) */
#define EVr_PPMU_MEASURE_CMD            0x3
#define EVr_TH_BUSY_MASK                0xF0
#define EVr_TH_INT_MASK                 0xAA00

#define EVr_TH1_LINK_UP                 0x1
#define EVr_TH2_LINK_UP                 0x2000

#define EVr_PE_NORMAL			0x8
#define EVr_PE_LOAD_OFF			0xA
#define EVr_PE_LOAD_ON			0xB
#define EVr_PE_DRIVE_LO			0xC
#define EVr_PE_PULL_DOWN		0xD
#define EVr_PE_DRIVE_HI			0xE
#define EVr_PE_PULL_UP			0xF
#define EVr_PE_LOAD_MODE_MASK           0x7             /* bits used for load mode without wp bits */
#define EVr_PE_LOAD_MODE_WP		0x8             /* write protect bits for load mode */
#define EVr_PE_MASK			0x7             /* note that this is redundant. use EVr_PE_LOAD_MODE_MASK*/

#define EVr_PEMODE_LV_WP                0x00080000
#define EVr_PEMODE_LV_BIT               0x00040000
#define EVr_PEMODE_DRIVE_WP             0x00000040
#define EVr_PEMODE_DRIVER_ON            0x00000010

#define EVr_PE2_NORMAL                  0x330448
#define EVr_PE2_LOAD_OFF                0x330648
#define EVr_PM_LOAD_OFF                 0x330600
#define EVr_PE2_LOAD_ON                 0x330548
#define EVr_PM_LOAD_ON                  0x330500
#define EVr_PE2_PULL_DOWN               0x32044E
#define EVr_PE2_PULL_UP                 0x32044F
#define EVr_PE2_DRIVE_LO                0x33045A
#define EVr_PM_DRIVE_LO                 0x33005A
#define EVr_PE2_DRIVE_HI                0x33045B
#define EVr_PM_DRIVE_HI                 0x33005B
#define EVr_PE2_DRIVE_OFF               0x330468
#define EVr_PE2_PULL_DOWN_NL            0x32064E
#define EVr_PE2_PULL_UP_NL              0x32064F
#define EVr_LOAD_VTT_ENABLE             0x320648 /* YES! inverted is ON */
#define EVr_LOAD_VTT_DISABLE            0x330648
#define EVr_LOAD_HVTT_ENABLE            0x230648 /* YES! inverted is ON */
#define EVr_LOAD_HVTT_DISABLE           0x330648

#define EVr_PE2_DRIVE_LO_NL             0x3065A
#define EVr_PE2_DRIVE_HI_NL             0x3065B
#define EVr_PE2_DRIVE_ON_NL             0x30658
#define EVr_PE2_LOAD_MODE_MASK          0x337           /* bits used for load mode without wp bits */
#define EVr_PE2_LOAD_MODE_WP            0x448           /* write protect bits for load mode */


#define EVr_PE_BOARD_WP                 0xaa2a          /* all WP bits in PEBOARD register*/
#define EVr_FAFMTMD_PSEQ_CACHE_UPDATE   0x80000000	/* bit 31 of FAFMTMD */


/*----- PPMU bit definitions ----*/
#define EVr_PPMU_MEAS_DELAY             10e-6
#define EVr_FSU1_LSB                    0xF00           /* LSB of FSU1 / LSB of FSU2 */
#define EVr_PPMU_8UA_RANGE              0x1
#define EVr_PPMU_32UA_RANGE             0x2
#define EVr_PPMU_128UA_RANGE            0x3
#define EVr_PPMU_512UA_RANGE            0x4
#define EVr_PPMU_8MA_RANGE              0x6
#define EVr_PPMU_2VM_RANGE              0x0             /* bits for FSU voltage measure range */
#define EVr_PPMU_4VM_RANGE              0x1             /* bits for FSU voltage measure range */
#define EVr_PPMU_8VM_RANGE              0x2             /* bits for FSU voltage measure range */
#define EVr_PPMU_10VM_RANGE             0x3             /* bits for FSU voltage measure range */
#define EVr_FSU_RANGE_MASK              0x1C0           /* bits for FSU range in PEBOARD reg */
#define EVr_FSU_RANGE_SHIFT             6               /* bits for FSU range in PEBOARD reg */
#define EVr_FSU_RANGE_WP                0x200           /* bits for FSU range in PEBOARD reg */
#define EVr_PPMU_RANGE_MASK             0x7             /* bits for FSU range in PEFSUIR reg */
#define EVr_PPMU_MODE_MASK              0x10            /* bits for FSU mode in PEFSUIR & PEBOARD reg */
#define EVr_PPMU_MODE_SHIFT             4               /* bits for FSU mode in PEFSUIR & PEBOARD reg */
#define EVr_PPMU_MODE_WP                0x20            /* bits for FSU mode in PEFSUIR & PEBOARD reg */
#define EVr_PPMU_MUX_MASK               0x4000
#define EVr_PPMU_MUX_SHIFT              14
#define EVr_PPMU_MUX_WP                 0x8000
#define EVr_PPMU_MUX_ON                 0xc000
#define EVr_PPMU_MUX_OFF                0x8000
#define EVr_PPMU_VFIM_MODE              0x20
#define EVr_PPMU_IFVM_MODE              0x30

/*----- Response bit definitions ----*/
#define EVr_RE_MUX_WP			0x2
#define EVr_RE_MODE_WP			0x40000
#define EVr_RE_MODE_SHIFT		0
#define EVr_RE_DUAL_WP			0x8
#define EVr_RE_DUAL_SHIFT		0

#define EVr_RE_NORM			0x40000
#define EVr_RE_MASK			0x58000
#define EVr_RE_FLOAT			0x50000
#define EVr_RE_STATE			0x48000
#define EVr_RE_LEVEL			0x70000
#define EVr_RE_STROBE_MASK		0x38000         /* bits used for strobe mode without wp bits */
#define EVr_RE_STROBE_WP		0x40000         /* write protect bits for strobe mode */

/*---- DUTP bit definitions ----*/
#define EVr_PS_MEAS_NONE                0x0
#define EVr_PS_MEAS_TEST                0x4
#define EVr_PS_MEAS_I_STATIC            0x5
#define EVr_PS_MEAS_I_HOLD              0x6
#define EVr_PS_MEAS_V                   0x7
#define EVr_DPS_I_RANGE_DELAY           200e-6          /* DUTP make-before-break range delay */
#define EVr_PS_POWER_UP			0x03
#define EVr_PS_POWER_DOWN		0x02
#define EVr_PS_RELAY_CONNECT 		0x1F		/* DUTP relays */
#define EVr_PS_RELAY_DISCONNECT 	0x0
#define EVr_PS_RELAY_MASK		0x1F
#define EVr_PS_COMP_LEVEL0		0x0		/* DUTP capacitance load compensation (min) */
#define EVr_PS_COMP_LEVEL1		0x1
#define EVr_PS_COMP_LEVEL2		0x2
#define EVr_PS_COMP_LEVEL3		0x3		/* DUTP capacitance load compensation (max) */

/* Internal Source Sync Clock pin channels */
#define EVr_INT_SSCP_A                          6
#define EVr_INT_SSCN_A                          7
#define EVr_INT_SSCP_B                          8
#define EVr_INT_SSCN_B                          9

/* bits used to program PEBIBBCT */
#define EVs_SS_CNTRL_WP                         0x8
#define EVs_SS_CNTRL_DMM                        0x1
#define EVs_SS_CNTRL_INV                        0x2
#define EVs_SS_CNTRL_DDR                        0x4
#define EVs_SS_CNTRL_DATA_MASK                  (EVs_SS_CNTRL_DMM | EVs_SS_CNTRL_INV | EVs_SS_CNTRL_DDR)

/* bits used to program PETMUCH */
#define EVs_SS_LCMP_WP                          0x00000004
#define EVs_SS_HCMP_WP                          0x00000020
#define EVs_SS_WP                               0x00000024
#define EVs_SS_DDR_CHA                          0x00000012
#define EVs_SS_DDR_CHB                          0x0000001B
#define EVs_SS_SET_DDR_CHA                      (EVs_SS_WP | EVs_SS_DDR_CHA)
#define EVs_SS_SET_DDR_CHB                      (EVs_SS_WP | EVs_SS_DDR_CHB)
#define EVs_SS_SDR_CHA                          0x00000010
#define EVs_SS_SDR_CHB                          0x00000003
#define EVs_SS_SET_SDR_CHA                      (EVs_SS_HCMP_WP | EVs_SS_SDR_CHA)
#define EVs_SS_SET_SDR_CHB                      (EVs_SS_LCMP_WP | EVs_SS_SDR_CHB)
/* SS clks are distributed thru the HCMP on the board (the LCMP is not used for the SS clks) */
#define EVs_SS_CLK_CHA                          0x00000010
#define EVs_SS_CLK_CHB                          0x00000018
#define EVs_SS_SET_CLK_CHA                      (EVs_SS_HCMP_WP | EVs_SS_CLK_CHA)
#define EVs_SS_SET_CLK_CHB                      (EVs_SS_HCMP_WP | EVs_SS_CLK_CHA)
#define EVs_DDSS_MIN_CLK_DELAY                  5.4e-9

#define EVr_SSCP_MEAS_RELAY_ON                  0x00000300
#define EVr_SSCN_MEAS_RELAY_ON                  0x00000C00
#define EVr_SSCP_MEAS_RELAY_OFF                 0x00000200
#define EVr_SSCN_MEAS_RELAY_OFF                 0x00000800
#define EVr_SSCP_DUT_RELAY_ON                   0x00003000
#define EVr_SSCN_DUT_RELAY_ON                   0x0000C000
#define EVr_SSCP_DUT_RELAY_OFF                  0x00002000
#define EVr_SSCN_DUT_RELAY_OFF                  0x00008000

/* Constants bit-values used for register : PEDIFF */
#define EVr_PEDIFF_COMPARE_MODE_DATA_MASK	0x00000F00
#define EVr_PEDIFF_COMPARE_MODE_WP_MASK		0x00001000
#define EVr_PEDIFF_COMPARE_NORMAL		0x00000000
#define EVr_PEDIFF_COMPARE_DIFF			0x00000400
#define EVr_PEDIFF_COMPARE_ZRTD_A		0x00000500
#define EVr_PEDIFF_COMPARE_ZRTD_B		0x00000600
#define EVr_PEDIFF_COMPARE_ZRTD_AB		0x00000700
#define EVr_PEDIFF_COMPARE_MUX_A		0x00000900
#define EVr_PEDIFF_COMPARE_MUX_B		0x00000A00
#define EVr_PEDIFF_COMPARE_SWAP_AB		0x00000B00
#define EVr_PEDIFF_COMPARE_ZRTD_MUX_A		0x00000D00
#define EVr_PEDIFF_COMPARE_ZRTD_MUX_B		0x00000E00
#define EVr_PEDIFF_COMPARE_ZRTD_SWAP_AB		0x00000F00
#define EVr_PEDIFF_COMPARE_RECLK_A_DATA_MASK	0x00002000
#define EVr_PEDIFF_COMPARE_RECLK_B_DATA_MASK	0x00004000
#define EVr_PEDIFF_COMPARE_RECLK_AB_DATA_MASK	(EVr_PEDIFF_COMPARE_RECLK_A_DATA_MASK | EVr_PEDIFF_COMPARE_RECLK_B_DATA_MASK)
#define EVr_PEDIFF_COMPARE_RECLK_WP_MASK	0x00008000
#define EVr_PEDIFF_COMPARE_DDR                  0x00010000
#define EVr_PEDIFF_COMPARE_SS_SDR               0x00020000
#define EVr_PEDIFF_COMPARE_SS_DDR               0x00030000
#define EVr_PEDIFF_COMPARE_SS_DATA_MASK         0x00030000
#define EVr_PEDIFF_COMPARE_SS_WP_MASK           0x00040000

#define EVr_PEDIFF_DRIVE_MODE_DATA_MASK		0x0000000F
#define EVr_PEDIFF_DRIVE_MODE_WP_MASK		0x00000010
#define EVr_PEDIFF_DRIVE_INV_A_DATA_MASK	0x00000020
#define EVr_PEDIFF_DRIVE_INV_B_DATA_MASK	0x00000040
#define EVr_PEDIFF_DRIVE_INV_AB_DATA_MASK	(EVr_PEDIFF_DRIVE_INV_A_DATA_MASK | EVr_PEDIFF_DRIVE_INV_B_DATA_MASK)
#define EVr_PEDIFF_DRIVE_INV_WP_MASK		0x00000080
#define EVr_PEDIFF_DRIVE_NORMAL			0x00000000
#define EVr_PEDIFF_DRIVE_MUX_A			0x00000002
#define EVr_PEDIFF_DRIVE_MUX_B			0x00000003
#define EVr_PEDIFF_DRIVE_MUX_RECLK_A		0x00000004
#define EVr_PEDIFF_DRIVE_MUX_RECLK_B		0x00000005
#define EVr_PEDIFF_DRIVE_MUX_RECLK_AB		0x00000006
#define EVr_PEDIFF_DRIVE_MUX_LV_A		0x00000008
#define EVr_PEDIFF_DRIVE_MUX_LV_B		0x00000009
#define EVr_PEDIFF_DRIVE_MUX_LV_RECLK_A		0x0000000C
#define EVr_PEDIFF_DRIVE_MUX_LV_RECLK_B		0x0000000D
#define EVr_PEDIFF_DRIVE_MUX_LV_RECLK_AB	0x0000000E

/* Constants bit-values used for register : PEDIFF on JPEC */
#define EVr_PEDIFF_DRIVE_LV_WP_MASK           	0x00200000
#define EVr_PEDIFF_DRIVE_LV_DATA_MASK          	0x00080000
#define EVr_PEDIFF_DRIVE_SET_LV_MODE           	(EVr_PEDIFF_DRIVE_LV_WP_MASK | EVr_PEDIFF_DRIVE_LV_DATA_MASK)
#define EVr_PEDIFF_DRIVE_RESET_LV_MODE         	EVr_PEDIFF_DRIVE_LV_WP_MASK
#define EVr_PEDIFF_FIRE_WIRE_WP_MASK            0x00800000
#define EVr_PEDIFF_FIRE_WIRE_DATA_MASK          0x00400000

#define EVr_DNT_PERIOD_MASK     0x0FFFFFFF
#define EVr_DNT_TGEV_NOA        0
#define EVr_DNT_TGEV_LOW        2
#define EVr_DNT_TGEV_HIGH       3
#define EVr_DNT_TGEV_OFF        4
#define EVr_DNT_TGEV_ON         5
#define EVr_DNT_TGEV_ON_LOW     6
#define EVr_DNT_TGEV_ON_HIGH    7
#define EVr_DNT_TGEV_ES1_FLOAT   1
#define EVr_DNT_TGEV_ES1_LOW     2
#define EVr_DNT_TGEV_ES1_HIGH    3
#define EVr_DNT_TGEV_OW_VALID    4
#define EVr_DNT_TGEV_OW_FLOAT    5
#define EVr_DNT_TGEV_OW_LOW      6
#define EVr_DNT_TGEV_OW_HIGH     7
#define EVr_DNT_TGEV_ES1_VALID   8
#define EVr_DNT_TGEV_ES2_FLOAT   1
#define EVr_DNT_TGEV_ES2_LOW     2
#define EVr_DNT_TGEV_ES2_HIGH    3
#define EVr_DNT_TGEV_ES2_VALID   8
#define EVr_DNT_TGEV_WIN        12 /*understand as CW maker value*/

/* Support for EMR mode */

#define EVr_AC_TGMARKER_MSK     0x0003FFFF
#define EVr_AC_TGMARKER_MSK_EMR 0x3FFC0000
#define EVr_AC_TGMARKER_BITS    18
#define EVr_AC_TGEMR_T13        0x00000040
#define EVr_AC_TGEMR_T24        0x00400000

/* CPATM1 */

#define EVr_AC_STPADD_OFF	0x8     /* CPATM1 : Stop on Address */
#define EVr_AC_STPADD_ON	0x9
#define EVr_AC_STPCNT_OFF	0x8     /* CPATM1 : Stop on Count */
#define EVr_AC_STPCNT_ON	0xA
#define EVr_AC_STPDLY_OFF	0x8     /* CPATM1 : Stop on Delay */
#define EVr_AC_STPDLY_ON	0xC

#define EVr_AC_IGNADD_OFF	0x80    /* CPATM1 : IgnoreFail on Address */
#define EVr_AC_IGNADD_ON	0x90
#define EVr_AC_IGNCNT_OFF	0x80    /* CPATM1 : IgnoreFail on Count */
#define EVr_AC_IGNCNT_ON	0xA0
#define EVr_AC_IGNDLY_OFF	0x80    /* CPATM1 : IgnoreFail on Delay */
#define EVr_AC_IGNDLY_ON	0xC0

#define EVr_AC_TRIGADD_OFF	0x8000  /* CPATM1 : Trigger on Address */
#define EVr_AC_TRIGADD_ON	0x9000
#define EVr_AC_TRIGCNT_OFF	0x8000  /* CPATM1 : Trigger on Count */
#define EVr_AC_TRIGCNT_ON	0xA000
#define EVr_AC_TRIGDLY_OFF	0x8000  /* CPATM1 : Trigger on Delay */
#define EVr_AC_TRIGDLY_ON	0xC000

#define EVr_AC_PMADD_OFF      0x8000  
#define EVr_AC_PMADD_ON       0x9000
#define EVr_AC_PMCNT_OFF      0x8000
#define EVr_AC_PMCNT_ON       0xA000

#define EVr_AC_DPS_TRIGADD_OFF          0x80000   /* CPATM1 : DPSTrigger on Address */
#define EVr_AC_DPS_TRIGADD_ON           0x90000
#define EVr_AC_DPS_TRIGCNT_OFF          0x80000   /* CPATM1 : DPSTrigger on Count */
#define EVr_AC_DPS_TRIGCNT_ON           0xA0000
#define EVr_AC_DPS_TRIGDLY_OFF          0x80000   /* CPATM1 : DPSTrigger on Delay */
#define EVr_AC_DPS_TRIGDLY_ON           0xC0000

#define EVr_AC_TCISO_ON                 0x300000  /* CPATM1 : Stop On TCI mask */ 
#define EVr_AC_TCISO_OFF                0x200000
#define EVr_AC_TCIIF_ON                 0xC00000  /* CPATM1 : Ignore Fail TCI mask */
#define EVr_AC_TCIIF_OFF                0x800000
#define EVr_AC_TCIFT_ON                 0xC000000 /* CPATM1 : Frequency trigger TCI mask */
#define EVr_AC_TCIFT_OFF                0x8000000
#define EVr_AC_TCIDT_ON                 0x30000000/* CPATM1 : DPS Trigger TCI mask */
#define EVr_AC_TCIDT_OFF                0x20000000

/* Keep Alive (KAP) bits */
#define EVr_AC_KAP_EXEC         0xC00     /* TSMODE value to execute a pattern when KAP is busy */
#define EVr_AC_KAP_REG_LOCK     0x400     /* TSMODE readback to determine if reg writes are locked during KAP exec */
#define EVr_AC_KAP_BUSY         0x2000000 /* TSMODE readback to determine if KAP is busy */

/* CBALL register */
#define EVr_EXEC_BIT            0x4
#define EVr_EXEC_WP             0x8

/* PMDG register */
#define EVr_DNT_LOG_WRAP_OFF		0x180000   /* Log NoWrap Mode */
#define EVr_DNT_LOG_WRAP_ON		0x100000
#define EVr_DNT_TRIG_LOG_OFF		0x40000    /* Use Trigger on Address/Count to Start Logging */
#define EVr_DNT_TRIG_LOG_ON		0x60000
#define EVr_DNT_DLOGA			0x0000     /* Datalog Mode (LGMD) Field */
#define EVr_DNT_DLOGB			0x0100
#define EVr_DNT_DLOGC			0x0200
#define EVr_DNT_DLOGD			0x0300
#define EVr_DNT_DPRO1			0x0400
#define EVr_DNT_DPRO2			0x0500
#define EVr_DNT_DPRO4			0x0600
#define EVr_DNT_FLMY			0x0800
#define EVr_DNT_DLOGWFC			0x1600
#define EVr_DNT_DLOG_WP			0x2000
#define EVr_DNT_NON_FAIL_ONLY_MODE	0x20       /* Fail Only Mode */
#define EVr_DNT_FAIL_ONLY_MODE		0x30
#define EVr_DNT_SSELECT_BIT0		0x600000
#define EVr_DNT_SSELECT_BIT1		0x400000

/* Sequence Table pattern type bit settings for REG: SQSO */
#define EVP_SEQ_CPM_PAT         0x00000000
#define EVP_SEQ_CPMK_PAT        0x20000000
#define EVP_SEQ_DPM_PAT         0x40000000
#define EVP_SEQ_KAP_PAT         0x60000000
#define EVP_SEQ_ILDA            0x80000000
#define EVP_SEQ_DPMOS           0xA0000000 
#define EVP_SEQ_TYPE_MASK       0xE0000000
/* Register SQSA */
#define EVP_SEQ_END_BIT         0x80000000
#define EVP_SEQ_DPM_MASK        0x0FFFFFFF
/* Register SQCN */
#define EVP_SEQ_CPM_MASK        0x0000FFFF
/* Register LGPTR*/
#define EVP_LGPTR_USE_FOM       0x80000000
                                            /* bits for SQCN to set pat select */
#define EVP_SEQ_CPM_PATSEL_APG  0x00000000  /* CPM, DPM, SCAN, APG */
#define EVP_SEQ_CPM_PATSEL_DSP  0x40000000  /* CPM, DSPS, CXS */
#define EVP_SEQ_CPM_PATSEL_DXS  0x80000000  /* CPM, DPM, CXS, DXS */

/* TSSMODE register */
#define EVr_AC_NON_BUSY_BIT		0x4000000	/* Test Run OFF (NOT BUSY) bit of TSSMODE (Used to check for any one domain/segment has stopped) */
#define EVr_SET_IGN_FAIL_TO_SHUTDOWN	0x300		/* Set   Ignore Fail to Shutdown (SF) */
#define EVr_RST_IGN_FAIL_TO_SHUTDOWN	0x200		/* Reset Ignore Fail to Shutdown (SF) */
#define EVr_SET_IGN_ALL_FAIL		0xC0		/* Set   Ignore All Fail */
#define EVr_RST_IGN_ALL_FAIL		0x80		/* Reset Ignore All Fail */

/* PEBIBBMD register bits */
#define EVr_PEBIBBMD_MODE_WP			0x00000100
#define EVr_PEBIBBMD_MODE_MASK			0x000000F0
#define EVr_PEBIBBMD_MODE_CPM_OVERLAY_SAVE	0x00000010
#define EVr_PEBIBBMD_MODE_CPM_OVERLAY_RESTORE	0x00000020
#define EVr_PEBIBBMD_MODE_STORED_STATE_SAVE	0x00000030
#define EVr_PEBIBBMD_MODE_STORED_STATE_RESTORE	0x00000040
#define EVr_PEBIBBMD_MODE_NON_BUSY_DONE		0x00000000
#define EVr_PEBIBBMD_CPM_OVERLAY_SVM_MODE	0x00000800
#define EVr_PEBIBBMD_CPM_OVERLAY_DVM_MODE	0x00000C00
#define EVr_PEBIBBMD_CPM_OVERLAY_VECCNT_WP	0x20000000
#define EVr_PEBIBBMD_CPM_OVERLAY_VECCNT_MASK	0x1FFF0000

/* WFCPSYNC register bits */
#define EVr_WFCPSYNC_FX2_MODE_WP		0x00000800
#define EVr_WFCPSYNC_FX2_DPASTR_FIX     	0x00000100
#define EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX     (EVr_WFCPSYNC_FX2_MODE_WP | EVr_WFCPSYNC_FX2_DPASTR_FIX)
#define EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX      (EVr_WFCPSYNC_FX2_MODE_WP)

/* Software PEPINFUN register programming hardare PEMODE register */
#define EVr_PEVX_NORMAL         EVr_PE2_NORMAL
#define EVr_PEVX_LOAD_OFF       EVr_PE2_LOAD_OFF
#define EVr_PEVX_LOAD_ON        EVr_PE2_LOAD_ON
#define EVr_PEVX_DRIVE_LO       EVr_PE2_DRIVE_LO
#define EVr_PEVX_PULL_DOWN      EVr_PE2_PULL_DOWN
#define EVr_PEVX_DRIVE_HI       EVr_PE2_DRIVE_HI
#define EVr_PEVX_PULL_UP        EVr_PE2_PULL_UP


#define EVr_PPMU_AVG_START_BIT  27
#define EVr_PPMU_AVG_MAX_REG    0x7
#define EVr_PPMU_AVG_WP         0x80000000
#define EVr_PPMU_AVG_MASK       (EVr_PPMU_AVG_MAX_REG<<EVr_PPMU_AVG_START_BIT)//0x78000000

#define EVr_DUT_RELAY_OFF	0x2
#define EVr_DUT_RELAY_MASK      0x1
#define EVr_DUT_RELAY_ON        0x3

/* Constants bit-values used for register : SPEDIFF */
/* #define EVr_SPEDIFF_COMPARE_ALL_WP_MASK		0x000002AA	When all compare bits are used */
#define EVr_SPEDIFF_COMPARE_ALL_WP_MASK		0x0000002A
#define EVr_SPEDIFF_COMPARE_DIFF_WP_MASK	0x00000002
#define EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK	0x00000001
#define EVr_SPEDIFF_COMPARE_SET_DIFF		(EVr_SPEDIFF_COMPARE_DIFF_WP_MASK | EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK)
#define EVr_SPEDIFF_COMPARE_RESET_DIFF		(EVr_SPEDIFF_COMPARE_DIFF_WP_MASK)
#define EVr_SPEDIFF_COMPARE_MUX_WP_MASK		0x00000008
#define EVr_SPEDIFF_COMPARE_MUX_DATA_MASK	0x00000004
#define EVr_SPEDIFF_COMPARE_SET_MUX		(EVr_SPEDIFF_COMPARE_MUX_WP_MASK | EVr_SPEDIFF_COMPARE_MUX_DATA_MASK)
#define EVr_SPEDIFF_COMPARE_RESET_MUX		(EVr_SPEDIFF_COMPARE_MUX_WP_MASK)
#define EVr_SPEDIFF_COMPARE_ZRTD_WP_MASK	0x00000020
#define EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK	0x00000010
#define EVr_SPEDIFF_COMPARE_SET_ZRTD		(EVr_SPEDIFF_COMPARE_ZRTD_WP_MASK | EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK)
#define EVr_SPEDIFF_COMPARE_RESET_ZRTD		(EVr_SPEDIFF_COMPARE_ZRTD_WP_MASK)
#define EVr_SPEDIFF_COMPARE_RECLK_WP_MASK	0x00000080
#define EVr_SPEDIFF_COMPARE_RECLK_DATA_MASK	0x00000040
#define EVr_SPEDIFF_COMPARE_SET_RECLK		(EVr_SPEDIFF_COMPARE_RECLK_WP_MASK | EVr_SPEDIFF_COMPARE_RECLK_DATA_MASK)
#define EVr_SPEDIFF_COMPARE_RESET_RECLK		(EVr_SPEDIFF_COMPARE_RECLK_WP_MASK)
#define EVr_SPEDIFF_COMPARE_SWAP_WP_MASK	0x00000200
#define EVr_SPEDIFF_COMPARE_SWAP_DATA_MASK	0x00000100
#define EVr_SPEDIFF_COMPARE_SET_SWAP		(EVr_SPEDIFF_COMPARE_SWAP_WP_MASK | EVr_SPEDIFF_COMPARE_SWAP_DATA_MASK)
#define EVr_SPEDIFF_COMPARE_RESET_SWAP		(EVr_SPEDIFF_COMPARE_SWAP_WP_MASK)
#define EVr_SPEDIFF_COMPARE_SS_WP_MASK          0x00400000
#define EVr_SPEDIFF_COMPARE_SS_SDR              0x00100000
#define EVr_SPEDIFF_COMPARE_SS_DDR              0x00200000
#define EVr_SPEDIFF_COMPARE_DDSS_DDR            0x00300000
#define EVr_SPEDIFF_COMPARE_SET_SS_SDR          (EVr_SPEDIFF_COMPARE_SS_WP_MASK | EVr_SPEDIFF_COMPARE_SS_SDR)
#define EVr_SPEDIFF_COMPARE_SET_SS_DDR          (EVr_SPEDIFF_COMPARE_SS_WP_MASK | EVr_SPEDIFF_COMPARE_SS_DDR)
#define EVr_SPEDIFF_COMPARE_SET_DDSS_DDR        (EVr_SPEDIFF_COMPARE_SS_WP_MASK | EVr_SPEDIFF_COMPARE_DDSS_DDR)
#define EVr_SPEDIFF_COMPARE_RESET_SS            EVr_SPEDIFF_COMPARE_SS_WP_MASK

/* #define EVr_SPEDIFF_DRIVE_ALL_WP_MASK		0x000AA000	Wnen all drive bits are used */
#define EVr_SPEDIFF_DRIVE_ALL_WP_MASK		0x0000A000
#define EVr_SPEDIFF_DRIVE_MUX_WP_MASK		0x00002000
#define EVr_SPEDIFF_DRIVE_MUX_DATA_MASK		0x00001000
#define EVr_SPEDIFF_DRIVE_SET_MUX		(EVr_SPEDIFF_DRIVE_MUX_WP_MASK | EVr_SPEDIFF_DRIVE_MUX_DATA_MASK)
#define EVr_SPEDIFF_DRIVE_RESET_MUX		(EVr_SPEDIFF_DRIVE_MUX_WP_MASK)
#define EVr_SPEDIFF_DRIVE_INV_WP_MASK		0x00008000
#define EVr_SPEDIFF_DRIVE_INV_DATA_MASK		0x00004000
#define EVr_SPEDIFF_DRIVE_SET_INV		(EVr_SPEDIFF_DRIVE_INV_WP_MASK | EVr_SPEDIFF_DRIVE_INV_DATA_MASK)
#define EVr_SPEDIFF_DRIVE_RESET_INV		(EVr_SPEDIFF_DRIVE_INV_WP_MASK)
#define EVr_SPEDIFF_DRIVE_LV_WP_MASK		0x00020000
#define EVr_SPEDIFF_DRIVE_LV_DATA_MASK		0x00010000
#define EVr_SPEDIFF_DRIVE_SET_LV		(EVr_SPEDIFF_DRIVE_LV_WP_MASK | EVr_SPEDIFF_DRIVE_LV_DATA_MASK)
#define EVr_SPEDIFF_DRIVE_RESET_LV		(EVr_SPEDIFF_DRIVE_LV_WP_MASK)
#define EVr_SPEDIFF_DRIVE_RECLK_WP_MASK		0x00080000
#define EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK	0x00040000
#define EVr_SPEDIFF_DRIVE_SET_RECLK		(EVr_SPEDIFF_DRIVE_RECLK_WP_MASK | EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK)
#define EVr_SPEDIFF_DRIVE_RESET_RECLK		(EVr_SPEDIFF_DRIVE_RECLK_WP_MASK)


/* Constants bit-values used for register : DCLCR on PECHS/HD/HV */

#define EVr_DCLCR_COMPARE_MODE_WP_MASK		0x00080000
#define EVr_DCLCR_COMPARE_NORMAL		0x00000000
#define EVr_DCLCR_COMPARE_MODE_DATA_MASK	0x00010000

#define EVr_DCLCR_HV_WP_MASK		        0x02000000
#define EVr_DCLCR_HV_NORMAL		        0x00000000
#define EVr_DCLCR_HV_DATA_MASK	                0x01000000

#define EVr_DCLCR_TC_WP_MASK		        0x0C000000
#define EVr_DCLCR_TC_NORMAL		        0x00000000
#define EVr_DCLCR_TC_DATA_MASK	                0x04000000

#define EVr_DCLCR_CS_DATA_MASK	                0x40000000

#define EVr_EXECMD_WP		0x10

#define EVr_FATSPTR_WP    0x80
#define EVr_FATSPTR_MASK  0x7f
#define EVr_BYPASS_CACHE  0x80000000
#define EVr_TIMESET_RANGE_START_MASK    0x000000FF
#define EVr_TIMESET_RANGE_STOP_MASK     0x0000FF00
#define EVr_TIMESET_RANGE_STOP_SHIFT    8
#define EVr_TIMESET_RANGE_HS4_MASK      0x00010000
#define EVr_TIMESET_RANGE_EMR_BIT       0x00020000
#define EVr_TIMESET_RANGE_NON_EMR_BIT   0x00040000
#define EVr_TIMESET_RANGE_EMR_MASK      0x00060000

// FX1 stuff:
#define EVr_TMBUSENB_REFCLK_ENABLE		0x00000003
#define EVr_TMBUSENB_REFCLK_DISABLE		0x00000002

#define EVr_TMMUXSEL_BACKPLANE_10MHZ		0x00000002
#define EVr_TMMUXSEL_EXTERNAL_10MHZ		0x00000003
#define EVr_TMMUXSEL_PTS0_ENABLE		0x0000000C
#define EVr_TMMUXSEL_PTS0_DISABLE		0x00000008
#define EVr_TMMUXSEL_PTS1_ENABLE		0x00000030
#define EVr_TMMUXSEL_PTS1_DISABLE		0x00000020
#define EVr_TMMUXSEL_CLK0_PTS	  	        0x000000C0
#define EVr_TMMUXSEL_CLK0_LOCAL	  	        0x00000080
#define EVr_TMMUXSEL_CLK1_PTS	  	        0x00000300
#define EVr_TMMUXSEL_CLK1_LOCAL	  	        0x00000200
#define EVr_TMMUXSEL_TEST_CLK0_ENABLE	  	0x00000C00
#define EVr_TMMUXSEL_TEST_CLK0_DISABLE	  	0x00000800
#define EVr_TMMUXSEL_TEST_CLK1_ENABLE	  	0x00003000
#define EVr_TMMUXSEL_TEST_CLK1_DISABLE	  	0x00002000

#define EVr_TMCLKSEL_CLK0		        0x00000010

#define EVr_RCENABLE_CLK0_ENABLE		0x00000003
#define EVr_RCENABLE_CLK0_DISABLE		0x00000002
#define EVr_RCENABLE_DDS0_ENABLE		0x0000000C
#define EVr_RCENABLE_CLK1_ENABLE		0x00000030
#define EVr_RCENABLE_CLK1_DISABLE		0x00000020
#define EVr_RCENABLE_DDS1_ENABLE		0x000000C0

#define EVr_RCDDSCTRL_RESET		        0xEABF0888
#define EVr_RCDDSCTRL_TMBD_10MHZ		0x80000000
#define EVr_RCDDSCTRL_EXTERNAL_10MHZ		0xC0000000

#define EVr_RCDDSDATA_CFR1		        0x00004010
#define EVr_RCDDSDATA_CFR2_LSW		        0x0079FF07
#define EVr_RCDDSDATA_CFR2_MSW		        0x00000000
#define EVr_RCDDSDATA_DDSR_PCR0_LSW		0x68000000
#define EVr_RCDDSDATA_DDSR_PCR0_MSW		0x00000989
#define EVr_RCDDSDATA_DDS_PCR0_LSW		0x84000000
#define EVr_RCDDSDATA_DDS_PCR0_MSW		0x000017D7

#define EVr_RCDDSINST_WRITE_CFR1		0x00000100
#define EVr_RCDDSINST_WRITE_CFR2		0x00000101
#define EVr_RCDDSINST_WRITE_PCR0		0x00000106
#define EVr_RCDDSINST_INST_MASK		        0x0000001F

#define EVr_RCDDSINST_SEL_DDSR		        0x00000800
#define EVr_RCDDSINST_SEL_DDS0		        0x00000A00
#define EVr_RCDDSINST_SEL_DDS1		        0x00000C00

#define EVr_RCDDSSTAT_BUSY		        0x0000000F

#define EVr_VXSCMD_WRITE_ALL		        0x000004AA
#define EVr_VXSCMD_SLAVE		        0x00000100
#define EVr_VXSCMD_FREE_RUN		        0x00000200
#define EVr_VXSCMDCT_SBUS		        0x00000730

#define EVr_TGD12EV_SBUS_DATA0		        0x00A300A2
#define EVr_TGD34EV_SBUS_DATA0		        0x00A000A4
#define EVr_TGD12EV_SBUS_DATA1		        0x00A300A2
#define EVr_TGD34EV_SBUS_DATA1		        0x00A000A5

#define EVr_MSFMMCTC		 	        0xF0F0F0F0
#define EVr_MSFMM_ALWAYS_DRIVE_OFF		0x37C7F0F7
#define EVr_MSFMM_DRIVE_OFF_AT_RECEIVE		0x37C7F8F7
#define EVr_MSFMM_DRIVE_OFF_AT_RECEIVE_DVM	0xD7E7F8F7

#define EVr_FX1_PPMU_VFORCE_BIT                 0x4000       /* Force voltage bit position */
#define EVr_FX1_PPMU_IFORCE_MODE                0xC000       /* Force current */
#define EVr_FX1_PPMU_VFORCE_MODE                0x8000       /* Force voltage */
   
#define EVr_FX1_PPMU_VMEAS_MODE                 0x2000       /*Measure voltage mode*/
#define EVr_FX1_PPMU_IMEAS_MODE                 0x3000       /*Measure current mode*/
#define EVr_FX1_PPMU_IRANGE_MASK                0x700
#define EVr_FX1_PPMU_CLAMP_LO                   0x0
#define EVr_FX1_PPMU_CLAMP_HI                   0xFFF8

#define EVr_LEVEL_BUSY_BIT			0x80000000  /* levels 31 busy bit */

#define EVr_CAPCNL_SVM_MODE                     0x8         /* REG_CAP mem */
#define EVr_CAPCNL_DVM_MODE                     0xC
#define EVr_REGCNL_SVM_MODE                     0x8
#define EVr_REGCNL_DVM_MODE                     0xC

#define EVr_REG_BUSY_BIT			0x80000000

#if defined(TPA)

/*********************************************************************************/
/* Common lookup tables                                                          */
/*********************************************************************************/
extern evR_lookup_t evR_adc_ranges;
extern evR_lookup_t evR_dps5A8R_ranges;

#endif /* TPA */


#if defined(PHASE_EXEC_LIB) || defined(TPA)
#define ATTR_NUM_ATTRIBUTES 12

/*
 * For each attribute, we specify:
 *   a. the number of bits used to specify the value of the attribute;
 *   b. how many bits from the right end of the ATTR_VAL the value is shifted;
 *   c. a mask for extracting the value of the attribute from an ATTR_VAL.
 */

#define ATTR_level_N_BITS 1
#define ATTR_level_SHIFT 0
#define ATTR_level_MASK 0x1

#define ATTR_cmp_invert_N_BITS 1
#define ATTR_cmp_invert_SHIFT 1
#define ATTR_cmp_invert_MASK 0x2

#define ATTR_cmp_mask_N_BITS 2
#define ATTR_cmp_mask_SHIFT 2
#define ATTR_cmp_mask_MASK 0xc

#define ATTR_cmp_format_N_BITS 2
#define ATTR_cmp_format_SHIFT 4
#define ATTR_cmp_format_MASK 0x30

#define ATTR_enable_N_BITS 1
#define ATTR_enable_SHIFT 8
#define ATTR_enable_MASK 0x100

#define ATTR_drv_invert_N_BITS 1
#define ATTR_drv_invert_SHIFT 9
#define ATTR_drv_invert_MASK 0x200

#define ATTR_drv_mask_N_BITS 2
#define ATTR_drv_mask_SHIFT 10
#define ATTR_drv_mask_MASK 0xc00

#define ATTR_drv_format_N_BITS 2
#define ATTR_drv_format_SHIFT 12
#define ATTR_drv_format_MASK 0x3000

#define ATTR_pattsel_N_BITS 2
#define ATTR_pattsel_SHIFT 14
#define ATTR_pattsel_MASK 0xc000

#define ATTR_ftmap_N_BITS 5
#define ATTR_ftmap_SHIFT 16
#define ATTR_ftmap_MASK 0x1f0000

#define ATTR_remap_N_BITS 5
#define ATTR_remap_SHIFT 24
#define ATTR_remap_MASK 0x1f000000

#define ATTR_explicit_N_BITS 1
#define ATTR_explicit_SHIFT 29
#define ATTR_explicit_MASK 0x20000000

#endif


/*
  Following #defines have been changed to constant variables. They are defined
  in $ms/rtm/$TESTER_files/$TESTER_globals.cxx
*/
extern double const EVr_DNT_MARKER_LSB;
extern double const EVr_DNT_MARKER_HALF_LSB;
extern double const EVr_DNT_MarkerMulti;
extern double const EVr_DNT_PERIOD_LSB;
extern double const EVr_DNT_PERIOD_HALF_LSB;
extern double const EVr_DNT_PeriodMulti;
extern double const EVr_DNT_TG_RETRIGGER;
extern double const EVr_DNT_MIN_PULSE_WIDTH;
extern double const EVr_DNT_LIM_TSPERIOD_LO;
extern double const EVr_DNT_LIM_TSPERIOD_HI;
extern double const EVr_DNT_PERIOD_OFFSET;



enum EVt_reg_type_enum {
    EVt_INVALID_REG,
    EVt_FMT0,
    EVt_FMT1,
    EVt_FMT4,
    EVt_FMT8,
    EVt_FMT16,
    EVt_FMT32,
    EVt_FMT64,
    EVt_FMT128,
    EVt_FMT256,
    EVt_FMTTPA,
    EVt_FMTSWT,
    EVt_FMT2,
    EVt_FMT512,
    EVt_FMT1024,
    EVt_FMT2048
};

enum EVr_digital_types {
    EVr_DIGITAL_VX250   = 0x1,
    EVr_DIGITAL_VX500   = 0x2,
    EVr_DIGITAL_VX4     = 0x4,
    EVr_DIGITAL_VX5     = 0x8,
    EVr_DIGITAL_FX1     = 0x10,
    EVr_DIGITAL_HV      = 0x20,
    EVr_DIGITAL_HS      = 0x40,
    EVr_DIGITAL_HD      = 0x80,
    EVr_DIGITAL_TR      = 0X100,            // TMBD RESPIN register
    EVr_DIGITAL_TMBDSYN = 0x200,
    EVr_DIGITAL_ALL     = 0XFF  
}; 

#endif          /* ifndef TR_REG_BIT_VALUES_H */



/* temparay */
#define EVr_PGL_RELAY_ON                0x300    
#define EVr_PGL_RELAY_OFF               0x200           /* PGL relay */ 
#define EVr_PGL_RELAY_MASK		0x100







