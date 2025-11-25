#ifndef rt_data_DEFINED
#define rt_data_DEFINED


#ifdef __cplusplus
extern "C" {
#endif

/*******************************
        B (DATA) MACROS
*******************************/

/* A_PMU_FRC_MODE */
#define B_PMU_FRC_OFF       0x0
#define B_PMU_FRC_FFV       0x1
#define B_PMU_FRC_FV        0x2
#define B_PMU_FRC_FI        0x3

/* A_PMU_MEAS_MODE */
#define B_PMU_MEAS_PMUV		0x0
#define B_PMU_MEAS_PMUI		0x1
#define B_PMU_MEAS_DPS      0x2
#define B_PMU_MEAS_ANAMUX   0x3
#define B_PMU_MEAS_SW       0x4
#define B_PMU_MEAS_LVL      0x5
#define B_PMU_MEAS_5V_REF	0x6
#define B_PMU_MEAS_SENSE	0x7

/* A_PMU_IRANGE */
#define B_PMU_IRANGE_OFF    0x0
#define B_PMU_IRANGE_2D5UA  0x1
#define B_PMU_IRANGE_25UA   0x2
#define B_PMU_IRANGE_250UA  0x3
#define B_PMU_IRANGE_2D5MA  0x4
#define B_PMU_IRANGE_25MA   0x5

/* A_PMU_ADC_GAIN_SEL */
#define B_PMU_ADC_GAIN_X1	0x1
#define B_PMU_ADC_GAIN_X10	0x0	

/* A_PMU_CLAMP */
#define B_PMU_CLAMP_N1_7D5  0x0
#define B_PMU_CLAMP_N5_15   0x1

/* A_PMU_CAL_MODE_SEL */
#define B_PMU_CAL_MODE_OFF	0x0
#define B_PMU_CAL_MODE_A	0x4
#define B_PMU_CAL_MODE_B	0x5
#define B_PMU_CAL_MODE_C	0x6
#define B_PMU_CAL_MODE_D	0x7

/* A_ANC_CTRL */    /* outdated, need to be removed */
#define B_ANC_CTRL_SSET		0x0
#define B_ANC_CTRL_LSET		0x1
#define B_ANC_CTRL_GAIN		0x2
#define B_ANC_CTRL_OFFSET   0x4

/* A_ANC_SSET_SW_CTRL */
#define B_ANC_SSET_SW_CTRL_SWA	0x001
#define B_ANC_SSET_SW_CTRL_SWB	0x002
#define B_ANC_SSET_SW_CTRL_SWC	0x004
#define B_ANC_SSET_SW_CTRL_SWDE	0x008
#define B_ANC_SSET_SW_CTRL_DB	0x080
#define B_ANC_SSET_SW_CTRL_TG	0x000

/* A_ANC_ALRM_REG */
#define B_ANC_ALRM_PE_OVERT     0x1
#define B_ANC_ALRM_LO_CLAMP     0x2
#define B_ANC_ALRM_HI_CLAMP     0x4

/* A_ANC_FRC_PE_DATA */
#define B_FRC_PE_DRV_LO         0x20
#define B_FRC_PE_DRV_HI         0x21
#define B_FRC_PE_HIZ_DIS        0x40
#define B_FRC_PE_HIZ_ENA        0x42

/* A_ANC_BDZ_CTRL_SEL */
#define B_ANC_BDZ_CTRL_SEL_DZ    0x1
#define B_ANC_BDZ_CTRL_SEL_AGND  0x2
#define B_ANC_BDZ_CTRL_SEL_D5V   0x4

/* A_ANC_CAL_RLOAD_SEL */
#define B_ANC_CAL_RLOAD_SEL_NONE    0x00
#define B_ANC_CAL_RLOAD_SEL_2M      0x01
#define B_ANC_CAL_RLOAD_SEL_200K    0x02
#define B_ANC_CAL_RLOAD_SEL_20K     0x04
#define B_ANC_CAL_RLOAD_SEL_2K      0x08
#define B_ANC_CAL_RLOAD_SEL_200     0x10

/* A_ABC_STATUS */
#define B_ABC_STATUS_PG0HLD            0x0001
#define B_ABC_STATUS_PG1HLD            0x0002
#define B_ABC_STATUS_PG2HLD            0x0004
#define B_ABC_STATUS_PG0INT            0x0008
#define B_ABC_STATUS_PG1INT            0x0010
#define B_ABC_STATUS_PG2INT            0x0020
#define B_ABC_STATUS_PG_BUSY           0x0040
#define B_ABC_STATUS_PACBUSY           0x0080
#define B_ABC_STATUS_ABUS_COLLISION    0x0100
#define B_ABC_STATUS_SLAVE_PG0INT      0x0200
#define B_ABC_STATUS_SLAVE_PG1INT      0x0400
#define B_ABC_STATUS_SLAVE_PG2INT      0x0800
#define B_ABC_STATUS_SLAVE_PG_BUSY     0x1000
#define B_ABC_STATUS_SLAVE_PACBUSY     0x2000

/*******************************
       L (LSB) MACROS
********************************/

/* TG */
#define L_TG_TSET               125e-12
#define L_TG_PER                125e-12
#define L_TG_CAL                62.5e-12

/* A_PMU_ADC_VAL */
#define L_PMU_ADC_VAL           0.153e-3
#define L_PMU_ADC_MV            0.305e-3
#define L_PMU_ADC_MI_2D5UA      76.295e-12
#define L_PMU_ADC_MI_25UA       762.95e-12
#define L_PMU_ADC_MI_250UA      7.6295e-9
#define L_PMU_ADC_MI_2D5MA      76.295e-9
#define L_PMU_ADC_MI_25MA       762.95e-9

/* A_PMU_DAC_VAL */
#define L_PMU_DAC_FFV           0.153e-3
#define L_PMU_DAC_FV            0.305e-3
#define L_PMU_DAC_FI_2D5UA      76.295e-12
#define L_PMU_DAC_FI_25UA       762.95e-12
#define L_PMU_DAC_FI_250UA      7.6295e-9
#define L_PMU_DAC_FI_2D5MA      76.295e-9
#define L_PMU_DAC_FI_25MA       762.95e-9

/* A_ANC_LSET_VIH_VAL */
#define L_ANC_LSET_VIH_VAL		2.5e-4

/* A_ANC_LSET_VIL_VAL */
#define L_ANC_LSET_VIL_VAL		2.5e-4

/* A_ANC_LSET_VOH_VAL */
#define L_ANC_LSET_VOH_VAL		2.5e-4

/* A_ANC_LSET_VOL_VAL */
#define L_ANC_LSET_VOL_VAL		2.5e-4

/* A_ANC_LSET_IOH_VAL */
#define L_ANC_LSET_IOH_VAL		2.5e-4

/* A_ANC_LSET_IOL_VAL */
#define L_ANC_LSET_IOL_VAL		2.5e-4

/* A_ANC_LSET_VTH_VAL */
#define L_ANC_LSET_VTH_VAL		2.5e-4

/* A_ANC_LSET_VIHH_VAL */
#define L_ANC_LSET_VIHH_VAL		5.0e-4


/*********************************
        P (PAUSE) MACROS
**********************************/

/* A_PMU_ADC_CTRL */
#define P_PMU_ADC_CTRL      10e-6    /* ADC sample time 10uS        */
#define P_PMU_ADC_GAIN_SEL  100e-6   /* PMU FORCE MODE 100uS        */
#define P_PMU_MEAS_MODE     100e-6   /* PMU ADC INPUT MUX SEL 100uS */
#define P_PMU_FRC_MODE      100e-6   /* PMU ADC GAIN SEL 100uS      */
#define P_PMU_IRANGE        30e-3    /* PMU CURRENT RANGE 30MS      */
#define P_PMU_CLAMP         100e-6   /* PMU CLAMP 100uS             */
#define P_PMU_DAC_VAL       10e-3    /* PMU FORCE DAC 10mS          */
#define P_PMU_CAL_MODE_SEL  100e-3   /* PMU CALMODE 100mS           */

#define P_PPMU_SETTLE	    30e-6  /* PPMU settling time switch from normal mode to FV/MIh */

/* A_ANC_LVL_DIAG */
#define P_ANC_LVL_DIAG      (16*2.0e-3)  /* DCCS level connect time */

/* A_ANC_LVL_CTRL */
#define P_ANC_LVL_CTRL      (2.0e-3)  /* level refresh twice */
#define P_DPS_LVL_CTRL      (2.0e-3)  /* level refresh twice */

/* A_ANC_SW_CTRL */
#define P_ANC_SW_CTRL       55.0e-6  /* switch asic down load cycle: 51uS */    

#define P_DPS_SETTLE		200e-6	 /* DPS voltage settling time */
#ifdef __cplusplus
}
#endif

#endif
