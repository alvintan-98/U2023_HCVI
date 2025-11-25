/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#ifndef AWGHS_REGISTER_MAP_H
#define AWGHS_REGISTER_MAP_H

// address map
// StepBus Interface Low:		0x000 - 0x03F
// StepBus Interface Hi:		0x040 - 0x07F
// High Speed Serial Bus:		0x080 - 0x0FF
// Waveform Memory Ctrlr:		0x100 - 0x1FF

#define BOARD_ID            0x0000
#define INVENTORY_EEPROM    0x0001

// AWGHS board register map.
// StepBus Interface Address Space
#define AWGHS_BD_ID			0x000 // board ID 
#define AWGHS_BD_PROM		0x001 // ID PROM access 
#define AWGHS_BD_IRQEN		0x002 // enable board interrupts
#define AWGHS_BD_IRQ		0x003 // board interrupt readback

#define AWGHS_CTRL			0x008 // board level control
#define AWGHS_SYN_DIR		0x009 // Sync bus transceiver control 
#define AWGHS_CLKGEN_CTRL	0x00A // clock generation circuit control
#define AWGHS_DDS_REF_PLL	0x00B // 400MHz DDS reference PLL config
#define AWGHS_DDS_INST		0x00C // AD9857 DDS Instruction
#define AWGHS_DDS_DATA1		0x00D // AD9857 DDS data register 1
#define AWGHS_DDS_DATA2		0x00E // AD9857 DDS data register 2
#define AWGHS_PLL_DIV		0x00F // PLL divider register
#define AWGHS_ADC_CLK_PLL	0x010 // Internal ADC clock PLL config

#define AWGHS_DUT_RLY		0x040 // relay ctl DUT I/O connect
#define AWGHS_ACBUS_RLY		0x041 // relay ctl analog/cal bus connect
#define AWGHS_CH1_RLY		0x042 // relay chan 1 ctl; filter, range, coax, offset
#define AWGHS_CH2_RLY		0x043 // relay chan 2 ctl; filter, range, coax, offset
#define AWGHS_CHAN_RLY(p)	(AWGHS_CH1_RLY+(p-1))

// High Speed Serial Bus Interface Address Space
#define AWGHS_HSS_VER		0x080 // high speed serial interface FPGA version

// Waveform Memory Controller Address Space
#define AWGHS_WFMC_VER		0x100 // Waveform Memory Controller FPGA version
#define AWGHS_SYN_CTRL		0x101 // WFMC syncbus ctrl
#define AWGHS_SYN_DRV_SEL	0x102 // WFMC syncbus line driver source select
#define AWGHS_SYN_CLK_SEL	0x103 // WFMC syncbus clock select
#define AWGHS_WFMC_HSS		0x104 // WFMC High Speed Serial control
#define AWGHS_DMDATA_DIAG	0x105 // WFMC HSS data mover data bus diagnostic
#define AWGHS_DMCTRL_DIAG	0x106 // WFMC HSS data mover bus ctrl line diagnostic
#define AWGHS_WFMC_DCM		0x107 // WFMC Digital Clock Manager control

// two channels' worth of Waveform Memory Controller registers are represented below
#define AWGHS_WFMC_CH2_OFFSET	0x080 // ch 2 is offset from ch 1 by fixed amount

// channel dependent register definitions (unit tested 11/25/02)
#define AWGHS_DMA_CTRL(p)		(0x0108 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // Waveform Memory DMA ctrl
#define AWGHS_DMA_ADDR_L(p)		(0x0109 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WM DMA address, 16 LSb
#define AWGHS_DMA_ADDR_H(p)		(0x010A + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WM DMA address, 5 MSb
#define AWGHS_DMA_DATA_L(p)		(0x010B + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WM DMA data port 16 LSb
#define AWGHS_DMA_DATA_H(p)		(0x010C + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WM DMA data port 5 MSb
#define AWGHS_WF_CTRL(p)		(0x010D + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WaveForm memory sample control
#define AWGHS_LIST_CTRL(p)		(0x010E + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WF sample list control
#define AWGHS_LIST_ADDR_L(p)	(0x010F + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WF list start address 16 LSb
#define AWGHS_LIST_ADDR_H(p)	(0x0110 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WF list start address 5 MSb
#define AWGHS_LIST_LEN_L(p)		(0x0111 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WF list length 16 LSb
#define AWGHS_LIST_LEN_H(p)		(0x0112 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // WF list length 5 MSb
#define AWGHS_LIST_LOOP(p)		(0x0113 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // Waveform list loop count register
#define AWGHS_STATUS(p)			(0x0114 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // Waveform source status register
#define AWGHS_FORCE(p)			(0x0115 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // Waveform DAC force register
#define AWGHS_GAIN(p)			(0x0116 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // Waveform Gain DAC control register
#define AWGHS_OFFSET(p)			(0x0117 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // Waveform Offset DAC control register
#define AWGHS_LIST_REPLAY(p)	(0x0118 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // Waveform Stack Replay Count register
#define AWGHS_LIST_REPLAY_TRIG(p)	(0x0119 + AWGHS_WFMC_CH2_OFFSET * (p-1)) // Waveform Stack Replay Trigger register





// Channel(n) Relay register bits
#define CH_22MHZ_IN			(1<<0)
#define CH_22MHZ_OUT		(1<<1)
#define CH_22MHZ_SEL		(CH_22MHZ_IN | CH_22MHZ_OUT)
#define CH_10MHZ_IN			(1<<2)
#define CH_10MHZ_OUT		(1<<3)
#define	CH_10MHZ_SEL		(CH_10MHZ_IN | CH_10MHZ_OUT) 
#define CH_NOLPF_IN			(1<<4)
#define CH_NOLPF_OUT		(1<<5)
#define CH_NOLPF_SEL		(CH_NOLPF_IN |CH_NOLPF_OUT)
#define CH_0DB_IN			(1<<6)
#define	CH_0DB_OUT			(1<<7)
#define	CH_0DB_SEL			(CH_0DB_IN | CH_0DB_OUT)
#define CH_12DB_IN			(1<<8)
#define	CH_12DB_OUT			(1<<9)
#define	CH_12DB_SEL			(CH_12DB_IN | CH_12DB_OUT)
#define CH_SYS_COAX			(1<<10)
#define CH_USR_COAX			(1<<11)
#define CH_INT_OFF_REF		(1<<12)
#define CH_EXT_OFF_REF		(1<<13)

// DUT RELAY register bits
#define DUT_A_P(p)		((1<<0)<<((p-1)*7))
#define DUT_A_N(p)		((1<<1)<<((p-1)*7))
#define DUT_A_DIFF(p)   DUT_A_P(p) | DUT_A_N(p)
#define DUT_A_REF(p)	((1<<2)<<((p-1)*7))
#define DUT_B_P(p)		((1<<3)<<((p-1)*7))
#define DUT_B_N(p)		((1<<4)<<((p-1)*7))
#define DUT_B_DIFF(p)   DUT_B_P(p) | DUT_B_N(p)
#define DUT_B_REF(p)	((1<<5)<<((p-1)*7))
#define DUT_REF_GND(p)	((1<<6)<<((p-1)*7))

// ACBUS RELAY register bits
#define AC_CFLO_GND			(1<<14)
#define AC_ACB_CH_P(p)		((1<<0)<<((p-1)*2))
#define AC_ACB_CH_N(p)		((1<<1)<<((p-1)*2))
#define AC_ACB_CH_DIFF(p)	(AC_ACB_CH_P(p)			| AC_ACB_CH_N(p))
#define AC_ABUS_CH_P(p)		(((1<<4)<<((p-1)*2))	| AC_ACB_CH_P(p))
#define AC_ABUS_CH_N(p)		(((1<<5)<<((p-1)*2))	| AC_ACB_CH_N(p))
#define AC_ABUS_CH_DIFF(p)	(AC_ABUS_CH_P(p)		| AC_ABUS_CH_N(p))
#define AC_CFHI_CH_P(p)		(((1<<8)<<((p-1)*2))	| AC_ACB_CH_P(p) | AC_CFLO_GND)
#define AC_CFHI_CH_N(p)		(((1<<9)<<((p-1)*2))	| AC_ACB_CH_N(p) | AC_CFLO_GND)
#define AC_CFLO_CH_N(p)		(((1<<12)<<(p-1))		| AC_ACB_CH_N(p))
#define AC_CBUS_DIFF(p)		((AC_CFHI_CH_P(p)		| AC_CFLO_CH_N(p)) & ~AC_CFLO_GND)


#define WF_CTL_CPU_TRIG		(1<<0)
#define WF_CTL_MRKR_EN		(1<<4)
#define WF_CTL_SBUS_MASK	(7<<1)

#define WF_LIST_PUSH		(1<<0)
#define WF_LIST_POP			(1<<1)
#define WF_LIST_RESET		(1<<2)
#define WF_LIST_IMM_END_N	(1<<3)
#define WF_LIST_IN_OUT_N	(1<<4)
#define WF_LIST_STOP_START	(1<<5)
#define WF_LIST_LOOP_INF	(1<<6)
#define WF_LIST_CPU_TRIG	(1<<7)
#define WF_LIST_SBUS_TRIG	(1<<8)
#define WF_LIST_PREV_TRIG	(1<<9)
#define WF_LIST_DUAL_TRIG	(1<<10)

#define WF_LIST_START_AT_END_OOP	0
#define WF_LIST_START_IMM_OOP		(WF_LIST_IMM_END_N)
#define WF_LIST_START_AT_END_IP		(WF_LIST_IN_OUT_N)
#define WF_LIST_START_IMM_IP		(WF_LIST_IMM_END_N | WF_LIST_IN_OUT_N)
#define WF_LIST_STOP_AT_END			(WF_LIST_STOP_START)
#define WF_LIST_STOP_IMMEDIATE		(WF_LIST_IMM_END_N | WF_LIST_STOP_START)

#define WF_STATUS_RUNNING			(1<<0)
#define WF_STATUS_ARMED				(1<<1)
#define WF_STATUS_STACK_EMPTY		(1<<2)
#define WF_STATUS_STACK_FULL		(1<<3)
#define WF_STATUS_STACK_ADDR_MASK	(0xF<<4)


 #define AWGHS_LIST_REPLAY_REV 11
 #define AWGHS_LIST_REPLAY_FPGA_REV 6

#endif
