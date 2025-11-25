/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1998, LTX Corporation
 *
 *  PPS_PMPC_MS_HW.H -- header file for PPS PMPC hardware registers
 *
 *  Revision History:
 *
 *  00-05-26    ll  PPS_ALL_FAULTS_MASK and PPS_ALL_FAULTS_UNMASK defines have been corrected.
 *  98-02-18    rtp Created from pvi_psc_ms_hw.h and the design spec
 *
 */

#ifndef PPS_PMPC_HW_H
#define PPS_PMPC_HW_H

#define PMPC_PPS_SLOT_BASE_H1  121
#define PMPC_PPS_SLOT_MAX_H1   ((PMPC_PPS_SLOT_BASE_H1 + (PPS_MAX_CHAN / PPS_CHANS_PER_MODULE)) - 1)

#define PMPC_PPS_SLOT_BASE_H2  131
#define PMPC_PPS_SLOT_MAX_H2   ((PMPC_PPS_SLOT_BASE_H2 + (PPS_MAX_CHAN / PPS_CHANS_PER_MODULE)) - 1)

#define PMPC_CPS_SLOT_BASE_H1  141
#define PMPC_CPS_SLOT_MAX_H1   ((PMPC_CPS_SLOT_BASE_H1 + (PPS_MAX_CHAN / PPS_CHANS_PER_MODULE)) - 1)

#define PMPC_CPS_SLOT_BASE_H2  151
#define PMPC_CPS_SLOT_MAX_H2   ((PMPC_CPS_SLOT_BASE_H2 + (PPS_MAX_CHAN / PPS_CHANS_PER_MODULE)) - 1)

/* PMPC CHANEN */
#define PPS_CABLE_FAULT_EN      0x2000
#define PPS_CABLE_FAULT_DISABLE   0x20

#define PPS_ALL_FAULTS_MASK     0x80
#define PPS_ALL_FAULTS_UNMASK   0x8000 /* DEFAULT ON RESET */

#define PPS_HEAD_12V_ON           0x40
#define PPS_HEAD_12V_OFF        0x4000

#define PPS_HEAD_RESET           0x100

#define PPS_HEAD_READ_ENABLE      0x10
#define PPS_PMPC_READ_ENABLE    0x1000

#define PPS_HEAD_AMP_CABLE_LOOP    0x3
#define PPS_PMPC_CABLE_LOOP        0xc

#define PPS_CABLE_LOOP_INVERT    (0x200)
#define PPS_CABLE_LOOP_NO_INVERT (0x400)
#define PPS_CTRL_LOOP_SELECT     (0x800)

#define PPS_ACTIVE_HA_RST        0x100

#define PPS_PRAIL_OVER_V       0x1111
#define PPS_PRAIL_UNDER_V     (0x1111*2)
#define PPS_NRAIL_OVER_V      (0x1111*4)
#define PPS_NRAIL_UNDER_V     (0x1111*8)

#define PPS_SUB_CHAN_A            0xf
#define PPS_SUB_CHAN_B           0xf0
#define PPS_SUB_CHAN_C          0xf00
#define PPS_SUB_CHAN_D         0xf000

#define PPS_GAS_GUAGE          0x1111
#define PPS_GLOBAL_LIMIT      (0x1111*2)
#define PPS_OVER_TEMP         (0x1111*4)
#define PPS_INDUCE_FAULT        0x8000
#define PPS_CLR_INDUCE_FAULT       0X8
#define PPS_READ_INDUCE_FAULT      0x8
#define PPS_HA_FAULT	       0x80
#define PPS_HA_ALARM 	       0x800 

/* RAIL CONSTANTS */
#define PPS_VRAIL_HI_RANGE  100.0  /* Volts */
#define PPS_VRAIL_LO_RANGE    8.0  /* Volts */
#define PPS_VRAIL_INITIAL_RNG 15.0  /* Volts */

#define PPS_IRAIL_HI_RANGE  10.0   /* Amps */
#define PPS_IRAIL_LO_RANGE   5.0   /* Amps */

/* PMPC CONSTANTS */

#define PMPC_RST_GAS_GUAGE_ALARMS (0x1111*0x1)
#define PMPC_RST_GBL_LIMIT_ALARMS (0x1111*0x2)
#define PMPC_RST_OVER_TEMP_ALARMS (0x1111*0x4)

#define PMPC_RST_OVER_V_P_ALARMS  (0x1111*0x1)
#define PMPC_RST_UNDER_V_P_ALARMS (0x1111*0x2)
#define PMPC_RST_OVER_V_N_ALARMS  (0x1111*0x4)
#define PMPC_RST_UNDER_V_N_ALARMS (0x1111*0x8)

#define PMPC_DISABLE_HOLD_FCTS    0x10
#define PMPC_ENABLE_HOLD_FCTS     0x20

#define PMPC_ENABLE_RD_PMPC       0x1

#define PMPC_PM_DISCHARGE         0x0
#define PMPC_P15_M15_OUT          0x1
#define PMPC_P111_M15_OUT         0x2
#define PMPC_P15_M111_OUT         0x3
#define PMPC_P63_M15_OUT          0x4
#define PMPC_P15_M63_OUT          0x5
#define PMPC_PM_DISCHARGE_B       0x6
#define PMPC_PM_DISCHARGE_C       0x7
#define PMPC_P7P5_M15_OUT         0x8
#define PMPC_P7P5_M7P5_OUT        0x9
#define PMPC_P15_M7P5_OUT         0xA

#define PMPC_GATE_15V_ON          (0x1111*0x1)
#define PMPC_GATE_15V_OFF         (0x1111*0x2)
#define PMPC_GATE_48V_ON          (0x1111*0x4)
#define PMPC_GATE_48V_OFF         (0x1111*0x8)

/* PMPC WR_SW_MASK register */

/* PPS PMPC REGISTER BIT MASKS */
#define HD1_CONN_MASK 1
#define HD2_CONN_MASK 2

/* PMPC LATCHED/UNLATCHED STATUS REGISTER */
#define PMPC_OTEMP           (0x1111*4)
#define PMPC_OVP             0x0002
#define PMPC_ICLAMP_FAULT    0x0004

#define PMPC_ICLAMP_ALARM    0x8000

#define PMPC_FAULT_MASK  (PMPC_OTEMP | PMPC_OVP | PMPC_ICLAMP_FAULT)

#define PMPC_ALARM_MASK  (PMPC_ICLAMP_ALARM)

 /* the led on the PMPC
          ---A---
          |     |
          F     B
          |     |
          ---G---
          |     |
          E     C
          |     |
          ---D---
 */
#define LED_SEG_A                        0x0808
#define LED_SEG_B                        0x0404
#define LED_SEG_C                        0x0202
#define LED_SEG_D                        0x8080
#define LED_SEG_E                        0x4040
#define LED_SEG_F                        0x2020
#define LED_SEG_G                        0x1010
#define LED_SEG_DP                       0x0101

#define PMPC_LEFT_LED                    0xff00
#define PMPC_RIGHT_LED                   0x00ff

#define PMPC_CHAR_0 (LED_SEG_A|LED_SEG_F|LED_SEG_B|LED_SEG_E|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_1 (LED_SEG_B|LED_SEG_C)
#define PMPC_CHAR_2 (LED_SEG_A|LED_SEG_B|LED_SEG_G|LED_SEG_E|LED_SEG_D)
#define PMPC_CHAR_3 (LED_SEG_A|LED_SEG_B|LED_SEG_G|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_4 (LED_SEG_F|LED_SEG_B|LED_SEG_G|LED_SEG_C)
#define PMPC_CHAR_5 (LED_SEG_A|LED_SEG_F|LED_SEG_G|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_6 (LED_SEG_A|LED_SEG_F|LED_SEG_G|LED_SEG_E|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_7 (LED_SEG_A|LED_SEG_B|LED_SEG_C)
#define PMPC_CHAR_8 (LED_SEG_A|LED_SEG_F|LED_SEG_B|LED_SEG_G|LED_SEG_E|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_9 (LED_SEG_A|LED_SEG_F|LED_SEG_B|LED_SEG_G|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_A (LED_SEG_A|LED_SEG_F|LED_SEG_B|LED_SEG_G|LED_SEG_E|LED_SEG_C)
#define PMPC_CHAR_B (LED_SEG_F|LED_SEG_G|LED_SEG_E|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_C (LED_SEG_G|LED_SEG_E|LED_SEG_D)
#define PMPC_CHAR_D (LED_SEG_B|LED_SEG_G|LED_SEG_E|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_E (LED_SEG_A|LED_SEG_F|LED_SEG_G|LED_SEG_E|LED_SEG_D)
#define PMPC_CHAR_F (LED_SEG_A|LED_SEG_F|LED_SEG_G|LED_SEG_E)
#define PMPC_CHAR_G (LED_SEG_A|LED_SEG_F|LED_SEG_B|LED_SEG_G|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_H (LED_SEG_F|LED_SEG_B|LED_SEG_G|LED_SEG_E|LED_SEG_C)
#define PMPC_CHAR_I (LED_SEG_C)
#define PMPC_CHAR_J (LED_SEG_B|LED_SEG_E|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_L (LED_SEG_F|LED_SEG_E|LED_SEG_D)
#define PMPC_CHAR_O (LED_SEG_G|LED_SEG_E|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_P (LED_SEG_A|LED_SEG_F|LED_SEG_B|LED_SEG_G|LED_SEG_E)
#define PMPC_CHAR_U (LED_SEG_F|LED_SEG_B|LED_SEG_E|LED_SEG_C|LED_SEG_D)
#define PMPC_CHAR_MINUS (LED_SEG_G)

/* PMPC Hardware Register / Shadow Register  MACROS */
#ifdef SIM


#define WR_PMPC_VDAC_REG(_val) \
    pps_hdr.wr_fpga_hw->vdac = \
    pps_hdr.fpga_shadow.vdac = _val; \
    DEBUG_SHDW_(pr("SHDW_WR_PMPC_VDAC_REG, ...fpga_shadow.vdac is 0x%4hs\n", pps_hdr.fpga_shadow.vdac));

#define WR_PMPC_IDAC_REG(_val) \
    pps_hdr.wr_fpga_hw->idac = \
    pps_hdr.fpga_shadow.idac = _val; \
    DEBUG_SHDW_(pr("SHDW_WR_PMPC_IDAC_REG, ...fpga_shadow.idac is 0x%4hs\n", pps_hdr.fpga_shadow.idac));

#define WR_PMPC_MODE_REG(_mask,_val) \
    pps_hdr.fpga_shadow.mode &= ~_mask; \
    pps_hdr.fpga_shadow.mode |= _val;   \
    pps_hdr.wr_fpga_hw->mode  = \
    pps_hdr.rd_pmpc_hw->status = pps_hdr.fpga_shadow.mode; \
    DEBUG_SHDW_(pr("SHDW_WR_PMPC_MODE_REG, mask is 0x%4hs, val is 0x%4hs ...fpga_shadow.mode is 0x%4hs\n", _mask, _val, pps_hdr.fpga_shadow.mode));

#define CLOSE_PMPC_RLYS(_mask,_val) \
    pps_hdr.fpga_shadow.dc_disconn &= ~_mask; \
    pps_hdr.fpga_shadow.dc_disconn |= _val; \
    pps_hdr.wr_fpga_hw->dc_disconn = \
    pps_hdr.rd_pmpc_hw->dc_disconn  = pps_hdr.fpga_shadow.dc_disconn; \
    DEBUG_SHDW_(pr("SHDW_CLOSE_PMPC_RLYS, mask is 0x%4hs, val is 0x%4hs ...fpga_shadow.dc_disconn is 0x%4hs\n", _mask, _val, pps_hdr.fpga_shadow.dc_disconn));

#define OPEN_PMPC_RLYS() \
    pps_hdr.fpga_shadow.dc_disconn = \
    pps_hdr.wr_fpga_hw->dc_disconn = \
    pps_hdr.rd_pmpc_hw->dc_disconn  = PMPC_DISCONN_HEAD; \
    DEBUG_SHDW_(pr("SHDW_OPEN_PMPC_RLYS, ...fpga_shadow.dc_disconn is 0x%4hs\n", pps_hdr.fpga_shadow.dc_disconn));

#define WR_PHIL_MASK_REG(_mask,_val) \
    pps_hdr.fpga_shadow.status_mask_en &= ~_mask; \
    pps_hdr.fpga_shadow.status_mask_en |= _val; \
    pps_hdr.wr_fpga_hw->status_mask_en = pps_hdr.fpga_shadow.status_mask_en; \
    DEBUG_SHDW_(pr("SHDW_WR_PHIL_MASK_REG, mask is 0x%4hs, val is 0x%4hs ...fpga_shadow.status_mask_en is 0x%4hs\n", _mask, _val, pps_hdr.fpga_shadow.status_mask_en));

#define WR_PMPC_RESET(_val) \
    pps_hdr.fpga_shadow.pmpc_reset = \
    phdr->wr_fpga_hw->pmpc_reset   = _val; \
    DEBUG_SHDW_(pr("SHDW_WR_EN_SEQ_CLK, ...fpga_shadow.pmpc_reset is 0x%4hs\n", pps_hdr.fpga_shadow.pmpc_reset));


#else
#define WR_PMPC_VDAC_REG(_val) \
    pps_hdr.fpga_shadow.vdac = \
    pps_hdr.wr_fpga_hw->vdac = _val;

#define WR_PMPC_IDAC_REG(_val) \
    pps_hdr.fpga_shadow.idac = \
    pps_hdr.wr_fpga_hw->idac = _val;

#define WR_PMPC_MODE_REG(_mask,_val) \
    pps_hdr.fpga_shadow.mode &= ~_mask; \
    pps_hdr.fpga_shadow.mode |= _val; \
    pps_hdr.wr_fpga_hw->mode  = pps_hdr.fpga_shadow.mode;

#define CLOSE_PMPC_RLYS(_mask,_val) \
    pps_hdr.fpga_shadow.dc_disconn &= ~_mask; \
    pps_hdr.fpga_shadow.dc_disconn |= _val; \
    pps_hdr.wr_fpga_hw->dc_disconn  = pps_hdr.fpga_shadow.dc_disconn;

#define OPEN_PMPC_RLYS() \
    pps_hdr.fpga_shadow.dc_disconn = \
    pps_hdr.wr_fpga_hw->dc_disconn = PMPC_DISCONN_HEAD;

#define WR_PHIL_MASK_REG(_mask,_val) \
    pps_hdr.fpga_shadow.status_mask_en &= ~_mask; \
    pps_hdr.fpga_shadow.status_mask_en |= _val; \
    pps_hdr.wr_fpga_hw->status_mask_en  = pps_hdr.fpga_shadow.status_mask_en;

#define WR_PMPC_RESET(_val) \
    pps_hdr.fpga_shadow.pmpc_reset = \
    phdr->wr_fpga_hw->pmpc_reset   = _val;

#endif

#endif  /* PPS_PMPC_HW_H */
