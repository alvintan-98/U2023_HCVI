/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#ifndef AWGHSB_REGISTER_MAP_H
#define AWGHSB_REGISTER_MAP_H

// AWGHSB board register map.
// StepBus Interface Address Space - BIF registers [0x000 - 0x07F]
#define AWGHSB_BD_ID	          0x000 // board ID 
#define AWGHSB_BD_PROM	          0x001 // ID PROM access 
//Unused
#define AWGHSB_BD_IRQEN	          0x002 // enable board interrupts
#define AWGHSB_BD_IRQ	          0x003 // board interrupt readback
//////////////

#define AWGHSB_BD_BCNT_H          0x004 // burst count high
#define AWGHSB_BD_BCNT_L          0x005 // burst count low

//Old firmware only///////////////////////
#define AWGHSB_CTRL	          0x008 // board level control
#define AWGHSB_TEST	          0x011 // 
#define AWGHSB_BDFW	          0x012 // board firmware version
//////////////////////////////////////////

 
#define AWGHSB_SYN_INT_RCV        0x01a // Syncbus FPGA tranceiver Receive Control
#define AWGHSB_SYN_INT_DRV        0x01b // Syncbus FPGA tranceiver Drive Control
#define AWGHSB_SYN_EXT_RCV        0x01c // Syncbus Board tranceiver Receive Control
#define AWGHSB_SYN_EXT_DRV        0x01d // Syncbus Board tranceiver Drive Control
#define AWGHSB_SYN_NEW_FW_OFFSET        0x046
                                       

#define AWGHSB_DIV_DDS_DATA1      0x020 // AD9956 DDS Data Word 1 (LSB)
#define AWGHSB_DIV_DDS_DATA2      0x021 // AD9956 DDS Data Word 2
#define AWGHSB_DIV_DDS_DATA3      0x022 // AD9956 DDS Data Word 3
#define AWGHSB_DIV_DDS_DATA4      0x023 // AD9956 DDS Data Word 4 (MSB)
#define AWGHSB_DIV_DDS_INST       0x024 // AD9956 DDS Instruction Register
#define AWGHSB_DIV_DDS_STS        0x025 // AD9956 DDS Status Register
#define AWGHSB_DIV_DDS_CTRL       0x026 // AD9956 DDS Profile Register
#define AWGHSB_DIV_DDS_IORST      0x027 // AD9956 DDS I/O Reset
#define AWGHSB_DIV_DDS_IOUPD      0x028 // AD9956 DDS I/O Update
#define AWGHSB_DIV_DDS_NEW_FW_OFFSET    0x060

#define AWGHSB_DAC_REG_DATA       0x030 // Dac Serial Data
#define AWGHSB_DAC_REG_INST       0x031 // Dac Serial Instruction -  RW X X A4 A3 A2 A1 A0
#define AWGHSB_DAC_REG_STATUS     0x032 // Dac Serial Status - 0 = Idle 1 = Busy

#define AWGHSB_FR_DDS_DATA1       0x060 // AD9956 DDS Data Word 1 (LSB)
#define AWGHSB_FR_DDS_DATA2       0x061 // AD9956 DDS Data Word 2
#define AWGHSB_FR_DDS_DATA3       0x062 // AD9956 DDS Data Word 3
#define AWGHSB_FR_DDS_DATA4       0x063 // AD9956 DDS Data Word 4 (MSB)
#define AWGHSB_FR_DDS_INST        0x064 // AD9956 DDS Instruction Register
#define AWGHSB_FR_DDS_STS         0x065 // AD9956 DDS Status Register
#define AWGHSB_FR_DDS_CTRL        0x066 // AD9956 DDS Control Register 
#define AWGHSB_FR_DDS_IORST       0x067 // AD9956 DDS Reset
#define AWGHSB_FR_DDS_IOUPD       0x068 // AD9956 DDS Update
#define AWGHSB_FR_DDS_NEW_FW_OFFSET     0x040

//Old firmware only///////////////////////
#define AWGHSB_LCL_RST            0x077 // Local Reset
#define AWGHSB_DCM_RST            0x078 // Digital Clock Manager Reset
#define AWGHSB_MEM_RST            0x079 // Memory Control Reset
#define AWGHSB_DSP_RST            0x07a // DSP Domain Reset

#define AWGHSB_CLK_MUX_SEL        0x07B // DSP Clock phase select register
#define AWGHSB_BURST_TYPE         0x07D // 00-complex32
                                        // 01-complex16
                                        // 10-Real32
                                        // 11-Real16
//////////////////////////////////////////


// AWGHSB Relay Registers - EXT Registers [0x080 - 0x0FF] - CPLD1 and CPLD2
#define AWGHSB_CPLD_STAT          0x080 // Re-desgined firmwave only
#define AWGHSB_DUT_RLY            0x081 // DUT I/O connect
#define AWGHSB_ABUS_CAL_RLY       0x082 // Analog Bus or Cal Bus connect
#define AWGHSB_AC_SENSE_RLY       0x083 // Analog Bus & Cal Bus Sense Relays
#define AWGHSB_SRC_OFFSET_RLY     0x084 // Source Offset connect
#define AWGHSB_ATTEN_2_RLY        0x085 // Diff Output Attenuator (2)
#define AWGHSB_COMP_DAC_P_REG     0x086 // Comp+ Dac 
#define AWGHSB_COMP_DAC_M_REG     0x087 // Comp- Dac
#define AWGHSB_CPLD1_FW_VER       0x08F // CPLD1 firmware version

#define AWGHSB_ATTEN_1_RLY        0x0A1 // Diff Input Attenuator (1)
#define AWGHSB_ATTEN_3_RLY        0x0A2 // User Coax Attenuator (3)
#define AWGHSB_ATTEN_4_RLY        0x0A3 // Sys Coax Attenuator (4)
#define AWGHSB_FILTER_RLY         0x0A4 // Filter Select Relays
#define AWGHSB_COAX_SEL_RLY       0x0A5 // Coax Output selection Relays
#define AWGHSB_COMP_SEL_RLY       0x0A6 // Comp selection relays
#define AWGHSB_OFFSET_DAC_REG     0x0A7 // Offset Reference Dac
#define AWGHSB_CLK_SELECT         0x0A8 //  Sample clock dividers register
#define AWGHSB_CLK_DIV            0x0A9 //  Sample clock dividers register
#define AWGHSB_10MHZ_SEL          0x0AA //  10MHz select register
#define AWGHSB_CPLD2_FW_VER       0x0AF // CPLD2 firmware version

#define AWGHSB_CPLD_ADR_OFFSET    0x010 // ch 2 addresses are offset from ch 1 by fixed amount
#define AWGHSB_CPLD_NEW_FW_OFFSET 0x40

//Old firmware only///////////////////////
// DSP Registers [0x100 - 0x17F]        //
#define AWGHSB_DSP_TEST           0x101 // Test register
#define AWGHSB_DSP_STATUS         0x108 // Status register
#define AWGHSB_DSP_START          0x10A // CPU Start register
#define AWGHSB_DSP_STOP           0x10B // CPU Stop register
#define AWGHSB_DSP_START_MUX      0x10C
#define AWGHSB_DSP_STOP_MUX       0x10D
#define AWGHSB_DSP_DAC            0x10F // DAC Force value register
#define AWGHSB_DSP_START_SYNL     0x110
#define AWGHSB_DSP_STOP_SYNL      0x111
#define AWGHSB_DSP_FIFO_RST       0x11D //DSP FIFO reset

#define AWGHSB_DSP_DIV_VAL        0x126
#define AWGHSB_DSP_DIV_CNT        0x127
#define AWGHSB_DSP_TRIG_MUX       0x128
#define AWGHSB_DSP_TRIG_SYNL      0x129
#define AWGHSB_DSP_TUNE_W0        0x130
#define AWGHSB_DSP_TUNE_W1        0x131
#define AWGHSB_DSP_TUNE_W2        0x132
#define AWGHSB_DSP_DUC_SEL        0x133
#define AWGHSB_DSP_INT_SEL        0x134
#define AWGHSB_DSP_GAIN_ADJ       0x135

#define AWGHSB_DSP_ADR_OFFSET     0x040 // ch 2 adr offset from chan 1

// MEM Registers [0x180 - 0x1FF]

#define AWGHSB_MEM_STATUS       0x180 //MEM status
#define AWGHSB_MEM_TEST         0x181 // DMA test Reg
#define AWGHSB_MEM_ADDR_H       0x182 // WM DMA address, 16 LSb
#define AWGHSB_MEM_ADDR_L       0x183 // WM DMA address, 5 MSb
#define AWGHSB_MEM_LEN_H        0x184  
#define AWGHSB_MEM_LEN_L        0x185 
//Obsolete memory symbols
#define AWGHSB_MEM_DATA_H       0x186 // WM DMA data port 4 MSb
#define AWGHSB_MEM_DATA_M       0x187 // WM DMA data port 16 MidSb
#define AWGHSB_MEM_DATA_L       0x188 // WM DMA data port 16 LSb
#define AWGHSB_MEM_XFER         0x189 // WM MEM data transfer Reg

#define AWGHSB_MEM_DATA_IH      0x186 // WM MEM left justified real (HSW)
#define AWGHSB_MEM_DATA_IL      0x187 // WM MEM left justified real (LSW)
#define AWGHSB_MEM_DATA_QH      0x188 // WM MEM imaginary high
#define AWGHSB_MEM_DATA_QL      0x189 // WM MEM imaginary low

#define AWGHSB_MEM_ARM          0x18A // 
#define AWGHSB_MEM_ECHO         0x18C // WM DMA ECHO Clock Read Reg
#define AWGHSB_MEM_DELAY        0x18D // WM DMA Memort Delay Reg

#define AWGHSB_MEM_FLOW         0x18F // Flow Switch (BIF<->MEM(0) vs. DSP<->MEM(1))
#define AWGHSB_MEM_LOOP         0x194 // 
#define AWGHSB_MEM_FIFO_RST     0x19D // MEM FIFO reset
                                      //
#define AWGHSB_MEM_ADR_OFFSET   0x040 //
////////////////////////////////////////

// Modified Version of the Register Map

//DCM_IF Address Space  0x20 - 0x03F
#define AWGHSB_DCM_REGTST         0x20
#define AWGHSB_DCM_STAT           0x21
#define AWGHSB_DCM_CLKENA         0x22
#define AWGHSB_DCM_QK_CAL         0x24 // Firmware version >= 53
#define AWGHSB_DCM_IDELAY         0x25 // Firmware version >= 53

//MEM PORT Address Space 0x100 - 0x11F

//Per channel

#define AWGHSB_MEMPRT_REGTST      0x100
#define AWGHSB_MEMPRT_DATA        0x104

#define AWGHSB_MEMPRT_ADR_OFFSET  0x80

//MEM DMA Address Space  0x120 - 0x13F

//Per channel
#define AWGHSB_MEMDMA_WR          0x120
#define AWGHSB_MEMDMA_RD          0x121
#define AWGHSB_MEMDMA_TEST        0x122
#define AWGHSB_MEMDMA_SRC         0x123
#define AWGHSB_MEMDMA_LEN_L       0x124
#define AWGHSB_MEMDMA_LEN_H       0x125
#define AWGHSB_MEMDMA_ADDR_L      0x126
#define AWGHSB_MEMDMA_ADDR_H      0x127
#define AWGHSB_MEMDMA_STAT        0x128
#define AWGHSB_MEMDMA_DELAY       0x129
#define AWGHSB_MEMDMA_RST         0x12A

#define AWGHSB_MEMDMA_ADR_OFFSET  0x80

//SEQDMA Address Space 0x140 - 0x1C0
#define AWGHSB_SEQDMA_INIT_ADDR_L           0x140
#define AWGHSB_SEQDMA_INIT_ADDR_H_JUMP_DMA  0x141
#define AWGHSB_SEQDMA_OVERRIDE_JUMP         0x142
#define AWGHSB_SEQDMA_CPU_CTRL              0x143
#define AWGHSB_SEQDMA_FLAGS                 0x144
#define AWGHSB_SEQDMA_STAT                  0x145
#define AWGHSB_SEQDMA_CUR_FRAME_DMA         0x146
#define AWGHSB_SEQDMA_ADDR_L                0x147
#define AWGHSB_SEQDMA_LEN_L                 0x148
#define AWGHSB_SEQDMA_STOP_ADDR_L           0x149
#define AWGHSB_SEQDMA_ADDR_LEN_STOP_H_RPT   0x14A
#define AWGHSB_SEQDMA_PATTERN_FLAGS         0x14B
#define AWGHSB_SEQDMA_MKR_L                 0x14C
#define AWGHSB_SEQDMA_MKR_H_SYNC_MKR_FLAGS  0x14D
#define AWGHSB_SEQDMA_JUMP_DMA              0x14E
#define AWGHSB_SEQDMA_LOOP_CNT              0x14F
#define AWGHSB_SEQDMA_SYN_SEL_ARM           0x150
#define AWGHSB_SEQDMA_SYN_SEL_STOP          0x151
#define AWGHSB_SEQDMA_SYN_ARM_STOP_ENA      0x152
#define AWGHSB_SEQDMA_RST                   0x153
#define AWGHSB_SEQDMA_MODE                  0x154
#define AWGHSB_AWGDMA_LEN_H                 0x155
#define AWGHSB_AWGDMA_ADDR_L                0x156
#define AWGHSB_SEQDMA_ADR_OFFSET            0x080

//DSP DAT Address Space 0x160 - 0x17F

//Per channel

#define AWGHSB_DSPDAT_REGTST            0x160
#define AWGHSB_DSPDAT_STAT              0x161 //bit 0 is adc_overrage
#define AWGHSB_DSPDAT_CPU_TRIG          0x162
#define AWGHSB_DSPDAT_SYN_TRIG_ENA      0x163
#define AWGHSB_DSPDAT_TUNE_W0           0x164
#define AWGHSB_DSPDAT_TUNE_W1           0x165
#define AWGHSB_DSPDAT_TUNE_W2           0x166
#define AWGHSB_DSPDAT_MODE              0x167 //DDC_SEL,DEC_SEL and AVG_SEL
#define AWGHSB_DSPDAT_PCD_VAL           0x168
#define AWGHSB_DSPDAT_INT_SEL           0x169
#define AWGHSB_DSPDAT_FINE_DELAY_SEL    0x16A
#define AWGHSB_DSPDAT_GAIN_ADJ          0x16B
#define AWGHSB_DSPDAT_INVERT_Q          0x16C
#define AWGHSB_DSPDAT_DDS_RST           0x16D

#define AWGHSB_DSPDAT_ADR_OFFSET        0x80

// control constant declarations
#define AWGHSB_SYNC_DISABLE             0
#define AWGHSB_SYNC_DRIVE               1
#define AWGHSB_SYNC_RECEIVE             2
#define AWGHSB_LCB_CLK_ENA              1
#define AWGHSB_MEM_CLK_ENA              2
#define AWGHSB_DSP_CLK_ENA              4

#define AWGHSB_STATE_MASK               0x0070

#define AWGHSB_DUT_RLY_A_POS                  0x0001
#define AWGHSB_DUT_RLY_A_NEG                  0x0002
#define AWGHSB_DUT_RLY_REF_A                  0x0004
#define AWGHSB_DUT_RLY_B_POS                  0x0008
#define AWGHSB_DUT_RLY_B_NEG                  0x0010
#define AWGHSB_DUT_RLY_REF_B                  0x0020
#define AWGHSB_DUT_RLY_ACBUS_POS              0x0040
#define AWGHSB_DUT_RLY_ACBUS_NEG              0x0080
#define AWGHSB_DUT_RLY_ALL                    (AWGHSB_DUT_RLY_A_POS|AWGHSB_DUT_RLY_A_NEG|AWGHSB_DUT_RLY_REF_A\
                                               |AWGHSB_DUT_RLY_B_POS|AWGHSB_DUT_RLY_B_NEG|AWGHSB_DUT_RLY_REF_B\
                                               |AWGHSB_DUT_RLY_ACBUS_POS|AWGHSB_DUT_RLY_ACBUS_NEG)


#define AWGHSB_AC_SENSE_RLY_ABUS2_ABUS1       0x0001
#define AWGHSB_AC_SENSE_RLY_ABUS4_ABUS3       0x0002
#define AWGHSB_AC_SENSE_RLY_CAL_SH_FH         0x0004
#define AWGHSB_AC_SENSE_RLY_CAL_SL_FL         0x0008
#define AWGHSB_AC_SENSE_RLY_CAL_FL_GND        0x0010
#define AWGHSB_AC_SENSE_RLY_ALL               (AWGHSB_AC_SENSE_RLY_ABUS2_ABUS1|AWGHSB_AC_SENSE_RLY_ABUS4_ABUS3\
                                               |AWGHSB_AC_SENSE_RLY_CAL_SH_FH|AWGHSB_AC_SENSE_RLY_CAL_SL_FL\
                                               |AWGHSB_AC_SENSE_RLY_CAL_FL_GND)


#define AWGHSB_ABUS_CAL_RLY_ABUS1_POS         0x0001
#define AWGHSB_ABUS_CAL_RLY_ABUS3_NEG         0x0002
#define AWGHSB_ABUS_CAL_RLY_FH_POS            0x0004
#define AWGHSB_ABUS_CAL_RLY_FH_NEG            0x0008
#define AWGHSB_ABUS_CAL_RLY_FL_NEG            0x0010
#define AWGHSB_ABUS_CAL_RLY_ALL               (AWGHSB_ABUS_CAL_RLY_ABUS1_POS|AWGHSB_ABUS_CAL_RLY_ABUS3_NEG\
                                               |AWGHSB_ABUS_CAL_RLY_FH_POS|AWGHSB_ABUS_CAL_RLY_FH_NEG\
                                               |AWGHSB_ABUS_CAL_RLY_FL_NEG)


#define AWGHSB_SRC_OFFSET_RLY_INT_REF         0x0001
#define AWGHSB_SRC_OFFSET_RLY_DUT_REF         0x0002
#define AWGHSB_SRC_OFFSET_RLY_ABUS            0x0004
#define AWGHSB_SRC_OFFSET_RLY_GND             0x0008
#define AWGHSB_SRC_OFFSET_RLY_ALL             (AWGHSB_SRC_OFFSET_RLY_INT_REF|AWGHSB_SRC_OFFSET_RLY_DUT_REF\
                                               |AWGHSB_SRC_OFFSET_RLY_ABUS|AWGHSB_SRC_OFFSET_RLY_GND)


#define AWGHSB_ATTEN_IN_RLY_6DB_POS_IN        0x0001
#define AWGHSB_ATTEN_IN_RLY_6DB_POS_OUT       0x0002
#define AWGHSB_ATTEN_IN_RLY_6DB_POS_BYPASS    0x0004
#define AWGHSB_ATTEN_IN_RLY_6DB_NEG_IN        0x0008  
#define AWGHSB_ATTEN_IN_RLY_6DB_NEG_OUT       0x0010
#define AWGHSB_ATTEN_IN_RLY_6DB_NEG_BYPASS    0x0020
#define AWGHSB_ATTEN_IN_RLY_3DB_POS_IN        0x0040
#define AWGHSB_ATTEN_IN_RLY_3DB_POS_OUT       0x0080
#define AWGHSB_ATTEN_IN_RLY_3DB_POS_BYPASS    0x0100
#define AWGHSB_ATTEN_IN_RLY_3DB_NEG_IN        0x0200  
#define AWGHSB_ATTEN_IN_RLY_3DB_NEG_OUT       0x0400
#define AWGHSB_ATTEN_IN_RLY_3DB_NEG_BYPASS    0x0800
#define AWGHSB_ATTEN_IN_RLY_ALL               (AWGHSB_ATTEN_IN_RLY_6DB_POS_IN|AWGHSB_ATTEN_IN_RLY_6DB_POS_OUT\
                                               |AWGHSB_ATTEN_IN_RLY_6DB_POS_BYPASS|AWGHSB_ATTEN_IN_RLY_6DB_NEG_IN\
                                               |AWGHSB_ATTEN_IN_RLY_6DB_NEG_OUT|AWGHSB_ATTEN_IN_RLY_6DB_NEG_BYPASS\
                                               |AWGHSB_ATTEN_IN_RLY_3DB_POS_IN|AWGHSB_ATTEN_IN_RLY_3DB_POS_OUT\
                                               |AWGHSB_ATTEN_IN_RLY_3DB_POS_BYPASS|AWGHSB_ATTEN_IN_RLY_3DB_NEG_IN\
                                               |AWGHSB_ATTEN_IN_RLY_3DB_NEG_OUT|AWGHSB_ATTEN_IN_RLY_3DB_NEG_BYPASS)

#define AWGHSB_ATTEN_OUT_RLY_6DB_POS_IN       0x0001
#define AWGHSB_ATTEN_OUT_RLY_6DB_POS_OUT      0x0002
#define AWGHSB_ATTEN_OUT_RLY_6DB_NEG_IN       0x0004  
#define AWGHSB_ATTEN_OUT_RLY_6DB_NEG_OUT      0x0008
#define AWGHSB_ATTEN_OUT_RLY_6DB_POS_BYPASS   0x0010
#define AWGHSB_ATTEN_OUT_RLY_6DB_NEG_BYPASS   0x0020
#define AWGHSB_ATTEN_OUT_RLY_3DB_POS_IN       0x0040
#define AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT      0x0080
#define AWGHSB_ATTEN_OUT_RLY_3DB_NEG_IN       0x0100  
#define AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT      0x0200
#define AWGHSB_ATTEN_OUT_RLY_3DB_POS_BYPASS   0x0400
#define AWGHSB_ATTEN_OUT_RLY_3DB_NEG_BYPASS   0x0800
#define AWGHSB_ATTEN_OUT_RLY_ALL              (AWGHSB_ATTEN_OUT_RLY_6DB_POS_IN|AWGHSB_ATTEN_OUT_RLY_6DB_POS_OUT\
                                              |AWGHSB_ATTEN_OUT_RLY_6DB_NEG_IN|AWGHSB_ATTEN_OUT_RLY_6DB_NEG_OUT\
                                              |AWGHSB_ATTEN_OUT_RLY_6DB_POS_BYPASS|AWGHSB_ATTEN_OUT_RLY_6DB_NEG_BYPASS\
                                              |AWGHSB_ATTEN_OUT_RLY_3DB_POS_IN|AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT\
                                              |AWGHSB_ATTEN_OUT_RLY_3DB_NEG_IN|AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT\
                                              |AWGHSB_ATTEN_OUT_RLY_3DB_POS_BYPASS|AWGHSB_ATTEN_OUT_RLY_3DB_NEG_BYPASS)

#define AWGHSB_ATTEN_SYS_OUT_RLY_6DB_IN       0x0001  
#define AWGHSB_ATTEN_SYS_OUT_RLY_6DB_OUT      0x0002
#define AWGHSB_ATTEN_SYS_OUT_RLY_6DB_BYPASS   0x0004
#define AWGHSB_ATTEN_SYS_OUT_RLY_3DB_IN       0x0008  
#define AWGHSB_ATTEN_SYS_OUT_RLY_3DB_OUT      0x0010
#define AWGHSB_ATTEN_SYS_OUT_RLY_3DB_BYPASS   0x0020
#define AWGHSB_ATTEN_SYS_OUT_RLY_ALL          (AWGHSB_ATTEN_SYS_OUT_RLY_6DB_IN|AWGHSB_ATTEN_SYS_OUT_RLY_6DB_OUT\
                                               |AWGHSB_ATTEN_SYS_OUT_RLY_6DB_BYPASS|AWGHSB_ATTEN_SYS_OUT_RLY_3DB_IN\
                                               |AWGHSB_ATTEN_SYS_OUT_RLY_3DB_OUT|AWGHSB_ATTEN_SYS_OUT_RLY_3DB_BYPASS)

#define AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN      0x0001  
#define AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT     0x0002
#define AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS  0x0004
#define AWGHSB_ATTEN_USER_OUT_RLY_3DB_IN      0x0008  
#define AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT     0x0010
#define AWGHSB_ATTEN_USER_OUT_RLY_3DB_BYPASS  0x0020
#define AWGHSB_ATTEN_USER_OUT_RLY_ALL         (AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN|AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT\
                                               |AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS|AWGHSB_ATTEN_USER_OUT_RLY_3DB_IN\
                                               |AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT|AWGHSB_ATTEN_USER_OUT_RLY_3DB_BYPASS)

#define AWGHSB_COAX_SEL_RLY_USER_ABUS         0x0001
#define AWGHSB_COAX_SEL_RLY_SYS_ABUS          0x0002
#define AWGHSB_COAX_SEL_RLY_SYS_OUT           0x0004
#define AWGHSB_COAX_SEL_RLY_SYS_CAL           0x0008
#define AWGHSB_COAX_SEL_RLY_ALL               (AWGHSB_COAX_SEL_RLY_USER_ABUS|AWGHSB_COAX_SEL_RLY_SYS_ABUS\
                                              |AWGHSB_COAX_SEL_RLY_SYS_OUT|AWGHSB_COAX_SEL_RLY_SYS_CAL)

#define AWGHSB_COMP_RLY_DAC_POS               0x0001
#define AWGHSB_COMP_RLY_GND_POS               0x0002
#define AWGHSB_COMP_RLY_DAC_NEG               0x0004
#define AWGHSB_COMP_RLY_GND_NEG               0x0008
#define AWGHSB_COMP_RLY_50_OHM_POS            0x0010
#define AWGHSB_COMP_RLY_50_OHM_NEG            0x0020
#define AWGHSB_COMP_RLY_ALL                   (AWGHSB_COMP_RLY_DAC_POS|AWGHSB_COMP_RLY_GND_POS|AWGHSB_COMP_RLY_DAC_NEG\
                                               |AWGHSB_COMP_RLY_GND_NEG|AWGHSB_COMP_RLY_50_OHM_POS|AWGHSB_COMP_RLY_50_OHM_NEG)

#define AWGHSB_FILTER_RLY_50MHZ_IN_POS        0x0001
#define AWGHSB_FILTER_RLY_50MHZ_OUT_POS       0x0002
#define AWGHSB_FILTER_RLY_50MHZ_IN_NEG        0x0004
#define AWGHSB_FILTER_RLY_50MHZ_OUT_NEG       0x0008
#define AWGHSB_FILTER_RLY_70MHZ_IN_POS        0x0010
#define AWGHSB_FILTER_RLY_70MHZ_OUT_POS       0x0020    
#define AWGHSB_FILTER_RLY_70MHZ_IN_NEG        0x0040
#define AWGHSB_FILTER_RLY_70MHZ_OUT_NEG       0x0080    
#define AWGHSB_FILTER_RLY_100MHZ_IN_POS       0x0100
#define AWGHSB_FILTER_RLY_100MHZ_OUT_POS      0x0200    
#define AWGHSB_FILTER_RLY_100MHZ_IN_NEG       0x0400
#define AWGHSB_FILTER_RLY_100MHZ_OUT_NEG      0x0800    
#define AWGHSB_FILTER_RLY_BYPASS_IN_POS       0x1000
#define AWGHSB_FILTER_RLY_BYPASS_OUT_POS      0x2000    
#define AWGHSB_FILTER_RLY_BYPASS_IN_NEG       0x4000
#define AWGHSB_FILTER_RLY_BYPASS_OUT_NEG      0x8000    
#define AWGHSB_FILTER_RLY_ALL                 (AWGHSB_FILTER_RLY_50MHZ_IN_POS|AWGHSB_FILTER_RLY_50MHZ_OUT_POS\
                                              |AWGHSB_FILTER_RLY_50MHZ_IN_NEG|AWGHSB_FILTER_RLY_50MHZ_OUT_NEG\
                                              |AWGHSB_FILTER_RLY_70MHZ_IN_POS|AWGHSB_FILTER_RLY_70MHZ_OUT_POS\
                                              |AWGHSB_FILTER_RLY_70MHZ_IN_NEG|AWGHSB_FILTER_RLY_70MHZ_OUT_NEG\
                                              |AWGHSB_FILTER_RLY_100MHZ_IN_POS|AWGHSB_FILTER_RLY_100MHZ_OUT_POS\
                                              |AWGHSB_FILTER_RLY_100MHZ_IN_NEG|AWGHSB_FILTER_RLY_100MHZ_OUT_NEG\
                                              |AWGHSB_FILTER_RLY_BYPASS_IN_POS|AWGHSB_FILTER_RLY_BYPASS_OUT_POS\
                                              |AWGHSB_FILTER_RLY_BYPASS_IN_NEG|AWGHSB_FILTER_RLY_BYPASS_OUT_NEG)

#endif
