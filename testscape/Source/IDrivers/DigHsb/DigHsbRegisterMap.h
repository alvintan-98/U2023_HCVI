//-----------------------------------------------------------------------------
// DIGHSB primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

#ifndef DIGHSB_REG_MAP_H
#define DIGHSB_REG_MAP_H

// 1 memory device per channel.  2^22 addresses, 36 bits wide accessed through 3 12-bit data registers
#define DIGHSB_MEM_SIZE           1<<24    // 16M
#define DIGHSB_NUM_CHANNELS       2

// DIGHSB board register map.

// StepBus Interface Address Space - BIF registers [0x000 - 0x07F]
#define DIGHSB_BD_ID              0x000 // board ID 
#define DIGHSB_BD_PROM            0x001 // ID PROM access 
#define DIGHSB_BD_IRQEN           0x002 // enable board interrupts
#define DIGHSB_BD_IRQ             0x003 // board interrupt readback
#define DIGHSB_BD_BCNT_H          0x004 // burst count high
#define DIGHSB_BD_BCNT_L          0x005 // burst count low
#define DIGHSB_CTRL               0x008 // board level control
#define DIGHSB_TEST               0x011 // Test register

#define DIGHSB_SYN_INT_RCV        0x01a // Syncbus FPGA tranceiver Receive Control
#define DIGHSB_SYN_INT_DRV        0x01b // Syncbus FPGA tranceiver Drive Control
#define DIGHSB_SYN_EXT_RCV        0x01c // Syncbus Board tranceiver Receive Control
#define DIGHSB_SYN_EXT_DRV        0x01d // Syncbus Board tranceiver Drive Control
#define DIGHSB_SYN_NEW_FW_OFFSET  0x046

#define DIGHSB_DIV_DDS_DATA1      0x020 // AD9956 DDS Data Word 1 (LSB)
#define DIGHSB_DIV_DDS_DATA2      0x021 // AD9956 DDS Data Word 2
#define DIGHSB_DIV_DDS_DATA3      0x022 // AD9956 DDS Data Word 3
#define DIGHSB_DIV_DDS_DATA4      0x023 // AD9956 DDS Data Word 4 (MSB)
#define DIGHSB_DIV_DDS_INST       0x024 // AD9956 DDS Instruction Register
#define DIGHSB_DIV_DDS_STS        0x025 // AD9956 DDS Status Register
#define DIGHSB_DIV_DDS_CTRL       0x026 // AD9956 DDS Control Register
#define DIGHSB_DIV_DDS_IORST      0x027 // AD9956 DDS I/O Reset Register
#define DIGHSB_DIV_DDS_IOUPD      0x028 // AD9956 DDS I/O Update Register
#define DIGHSB_DIV_DDS_NEW_FW_OFFSET     0x060


#define DIGHSB_FR_DDS_DATA1       0x060 // AD9956 DDS Data Word 1 (LSB)
#define DIGHSB_FR_DDS_DATA2       0x061 // AD9956 DDS Data Word 2
#define DIGHSB_FR_DDS_DATA3       0x062 // AD9956 DDS Data Word 3
#define DIGHSB_FR_DDS_DATA4       0x063 // AD9956 DDS Data Word 4 (MSB)
#define DIGHSB_FR_DDS_INST        0x064 // AD9956 DDS Instruction Register
#define DIGHSB_FR_DDS_STS         0x065 // AD9956 DDS Status Register
#define DIGHSB_FR_DDS_CTRL        0x066 // AD9956 DDS Control Register 
#define DIGHSB_FR_DDS_IORST       0x067 // AD9956 DDS I/O Reset Register
#define DIGHSB_FR_DDS_IOUPD       0x068 // AD9956 DDS I/O Update Register
#define DIGHSB_FR_DDS_NEW_FW_OFFSET      0x040

#define DIGHSB_LCL_RST            0x077 // Local Software Reset for LCL bus
#define DIGHSB_DCM_RST            0x078 // Digital Clock Manager Reset
#define DIGHSB_MEM_RST            0x079 // Memory Control Reset
#define DIGHSB_DSP_RST            0x07a // DSP Domain Reset

#define DIGHSB_CLK_MUX_SEL        0x07B // DSP Clock phase select register
#define DIGHSB_BURST_TYPE         0x07D // 00-complex32
                                        // 01-complex16
                                        // 10-Real32
                                        // 11-Real16

// DIGHSB Relay Registers - EXT Registers [0x080 - 0x0FF]
#define DIGHSB_CPLD_STAT          0x080 // Re-desgined firmwave only
#define DIGHSB_DUT_RLY            0x081 // DUT I/O connect
#define DIGHSB_ABUS_CAL_RLY       0x082 // Analog Bus or Cal Bus connect
#define DIGHSB_MEAS_OFFSET_RLY    0x083 // Measure Offset connect
#define DIGHSB_ATTEN_GND_RLY      0x084 // Attenuator Gnd Relays
#define DIGHSB_ATTEN_3A_RLY       0x085 // 3dB Attenuator (A)
#define DIGHSB_ATTEN_3B_RLY       0x086 // 3dB Attenuator (B)
#define DIGHSB_ATTEN_6C_RLY       0x087 // 6dB Attenuator
#define DIGHSB_BYPASS_RLY         0x088 // Bypass Select Relays
#define DIGHSB_GAIN_IN_RLY        0x089 // Gain Stage Input Relays
#define DIGHSB_AC_SENSE_RLY       0x08A // Analog Bus & Cal Bus Sense Relays
#define DIGHSB_COMP_DAC_P_REG     0x08B // Comp+ Dac
#define DIGHSB_COMP_DAC_N_REG     0x08C // Comp- Dac
#define DIGHSB_CPLD1_FW_VER       0x08F // CLPD1 Firmware Version

#define DIGHSB_GAIN_OUT_RLY       0x0A1 // Gain Stage Output Relays
#define DIGHSB_FILTER_IN_RLY      0x0A2 // Filter Input Select Relays
#define DIGHSB_FILTER_RLY         0x0A3 // Filter Select Relays
#define DIGHSB_GATE_ENABLE        0x0A4 // Gate Enables
#define DIGHSB_OFFSET_DAC_REG     0x0A5 // Offset Reference Dac
#define DIGHSB_CLK_SELECT         0x0A6 //  Sample clock dividers register
#define DIGHSB_CLK_DIV            0x0A7 //  Sample clock dividers register
#define DIGHSB_10MHZ_SEL          0x0A8 //  10MHz select register - clock ref
#define DIGHSB_CPLD2_FW_VER       0x0AF // CLPD2 Firmware Version

#define DIGHSB_CPLD_ADR_OFFSET    0x010 // External(CLPD1 and CLPD2) regs - ch 2 addresses are offset from 
                                        // ch 1 by fixed amount
#define DIGHSB_CPLD_NEW_FW_OFFSET  0x40

#define DIGHSB_DSP_CLK_SEL        0x07b // DSP Clock phase select register
#define DIGHSB_DSP_TEST           0x101 
#define DIGHSB_DSP_CPU_TRIG       0x103
#define DIGHSB_DSP_LEN_H          0x104
#define DIGHSB_DSP_LEN_L          0x105
#define DIGHSB_DSP_SCNT_H         0x106
#define DIGHSB_DSP_SCNT_L         0x107
#define DIGHSB_DSP_STATUS         0x108


#define DIGHSB_DSP_START          0x10A
#define DIGHSB_DSP_STOP           0x10B
#define DIGHSB_DSP_START_MUX      0x10C
#define DIGHSB_DSP_STOP_MUX       0x10D
#define DIGHSB_DSP_ADC_OVERRANGE  0x10E
#define DIGHSB_DSP_ADC_DATA       0x10F
#define DIGHSB_DSP_START_SYNL     0x110
#define DIGHSB_DSP_STOP_SYNL      0x111
#define DIGHSB_DSP_FIFO_RST       0x11D //DSP FIFO reset


#define DIGHSB_DSP_DIV_VAL        0x126
#define DIGHSB_DSP_DIV_CNT        0x127
#define DIGHSB_DSP_TRIG_MUX       0x128
#define DIGHSB_DSP_TRIG_SYNL      0x129
#define DIGHSB_DSP_TUNE_W0        0x130
#define DIGHSB_DSP_TUNE_W1        0x131
#define DIGHSB_DSP_TUNE_W2        0x132
#define DIGHSB_DSP_DDC_SEL        0x133
#define DIGHSB_DSP_DEC_SEL        0x134
#define DIGHSB_DSP_AVG_SEL        0x135
#define DIGHSB_DSP_NUM_AVG_H      0x136
#define DIGHSB_DSP_UTP_LEN_H      0x137
#define DIGHSB_DSP_UTP_LEN_L      0x138


#define DIGHSB_DSP_ADR_OFFSET     0x040 // Channel 2 MEM address offset

/* MEM Registers [0x180 - 0x1FFF] */

#define DIGHSB_MEM_STATUS         0x180 // MEM status register
#define DIGHSB_MEM_TEST           0x181 // MEM test Reg
#define DIGHSB_MEM_ADDR_H         0x182 // WM MEM address, 5 MSb
#define DIGHSB_MEM_ADDR_L         0x183 // WM MEM address, 16 LSb
#define DIGHSB_MEM_LEN_H          0x184 // WM MEM length, 5 MSb
#define DIGHSB_MEM_LEN_L          0x185 // WM MEM length, 16 LSb
// Obsolete memory symbols.
#define DIGHSB_MEM_DATA_H         0x186 // WM MEM data port 4 MSb
#define DIGHSB_MEM_DATA_M         0x187 // WM MEM data port 16 MidSb
#define DIGHSB_MEM_DATA_L         0x188 // WM MEM data port 16 LSb
#define DIGHSB_MEM_XFER           0x189 // WM MEM data transfer Reg
//
#define DIGHSB_MEM_DATA_IH        0x186 // WM MEM left justified real (HSW)
#define DIGHSB_MEM_DATA_IL        0x187 // WM MEM left justified real (LSW)
#define DIGHSB_MEM_DATA_QH        0x188 // WM MEM imaginary high
#define DIGHSB_MEM_DATA_QL        0x189 // WM MEM imaginary low
#define DIGHSB_MEM_ARM            0x18A // MEM arm

#define DIGHSB_MEM_ECHO           0x18C // WM MEM ECHO Clock Read Reg
#define DIGHSB_MEM_DELAY          0x18D // WM MEM Delay Reg

#define DIGHSB_MEM_FLOW           0x18F // Flow Switch (BIF<->MEM(0) vs. DSP<->MEM(1)) 
#define DIGHSB_MEM_LOOP           0x194 // 
#define DIGHSB_MEM_FIFO_RST       0x19D // MEM FIFO reset

#define DIGHSB_MEM_ADR_OFFSET     0x040 // Channel 2 MEM address offset


// Modified Version of the Register Map

//DCM_IF Address Space  0x20 - 0x03F
#define DIGHSB_DCM_REGTST         0x20
#define DIGHSB_DCM_STAT           0x21
#define DIGHSB_DCM_CLKENA         0x22
#define DIGHSB_DCM_QK_RDBCK       0x24 // 40 <= Firmware version <= 52
#define DIGHSB_DCM_QK_CAL         0x24 // Firmware version >= 53
#define DIGHSB_DCM_IDELAY         0x25 // Firmware version >= 53

#define DIGHSB_DCM_QK_OVRRIDE     0x26 //channel 2 = 27


//Sync IF Address Spaces 0x60 - 0x7F


//MEM PORT Address Space 0x100 - 0x11F

//Per channel

#define DIGHSB_MEMPRT_REGTST      0x100
#define DIGHSB_MEMPRT_STAT        0x101
#define DIGHSB_MEMPRT_RST         0x102
#define DIGHSB_MEMPRT_MODE        0x103
#define DIGHSB_MEMPRT_DATA        0x104
#define DIGHSB_MEMPRT_MKR         0x105

#define DIGHSB_MEMPORT_ADR_OFFSET  0x80
//MEM DMA Address Space  0x120 - 0x13F

//Per channel

#define DIGHSB_MEMDMA_WR          0x120
#define DIGHSB_MEMDMA_RD          0x121
#define DIGHSB_MEMDMA_TEST        0x122
#define DIGHSB_MEMDMA_SRC         0x123
#define DIGHSB_MEMDMA_LEN_L       0x124
#define DIGHSB_MEMDMA_LEN_H       0x125
#define DIGHSB_MEMDMA_ADDR_L      0x126
#define DIGHSB_MEMDMA_ADDR_H      0x127
#define DIGHSB_MEMDMA_STAT        0x128
#define DIGHSB_MEMDMA_DELAY       0x129
#define DIGHSB_MEMDMA_RST         0x12A
#define DIGHSB_MKR_CNT            0x12B

#define DIGHSB_MEMDMA_ADR_OFFSET  0x80
//DSP DMA Address Space  0x140 - 0x15F

//Per channel

#define DIGHSB_DSPDMA_REGTST       0x140 // Test Register
#define DIGHSB_DSPDMA_STAT         0x141
#define DIGHSB_DSPDMA_RST          0x142
#define DIGHSB_DSPDMA_MODE         0x143
#define DIGHSB_DSPDMA_SYN_ENA      0x144
#define DIGHSB_DSPDMA_SYN_SEL_ARM  0x145
#define DIGHSB_DSPDMA_SYN_SEL_TRIG 0x146
#define DIGHSB_DSPDMA_SYN_SEL_STOP 0x147
#define DIGHSB_DSPDMA_CPU_ARM      0x148
#define DIGHSB_DSPDMA_CPU_TRIG     0x149
#define DIGHSB_DSPDMA_CPU_STOP     0x14A
#define DIGHSB_DSPDMA_SMP_LEN_H    0x14B
#define DIGHSB_DSPDMA_SMP_LEN_L    0x14C
#define DIGHSB_DSPDMA_LOOP_LEN     0x14D
#define DIGHSB_DSPDMA_LOOP_CNT     0x14E
#define DIGHSB_DSPDMA_PCD_VAL      0x14F

#define DIGHSB_DSPDMA_ADR_OFFSET   0x80
//DSP DAT Address Space 0x160 - 0x17F

//Per channel

#define DIGHSB_DSPDAT_REGTST        0x160
#define DIGHSB_DSPDAT_STAT          0x161 //bit 0 is adc_overrage
#define DIGHSB_DSPDAT_RST           0x162
#define DIGHSB_DSPDAT_ADC           0x163
#define DIGHSB_DSPDAT_TUNE_W0       0x164
#define DIGHSB_DSPDAT_TUNE_W1       0x165
#define DIGHSB_DSPDAT_TUNE_W2       0x166
#define DIGHSB_DSPDAT_MODE          0x167 //DDC_SEL,DEC_SEL and AVG_SEL
#define DIGHSB_DSPDAT_NUM_AVG       0x168
#define DIGHSB_DSPDAT_UTP_LEN_H     0x169
#define DIGHSB_DSPDAT_UTP_LEN_L     0x16A
#define DIGHSB_DSPDAT_UTP_PCD       0x16B
#define DIGHSB_DSPDAT_DSPCNTA       0x16C
#define DIGHSB_DSPDAT_DSPCNTB       0x16D

#define DIGHSB_DSPDAT_ADR_OFFSET     0x80

// control constant declarations
#define DIGHSB_SYNC_DISABLE               0
#define DIGHSB_SYNC_DRIVE                 1
#define DIGHSB_SYNC_RECEIVE               2
#define DIGHSB_LCB_CLK_ENA                1
#define DIGHSB_MEM_CLK_ENA                2
#define DIGHSB_DSP_CLK_ENA                4
#define DIGHSB_STATE_MASK            0x0070
#define DIGHSB_STATE_MASK_NEWFW      0x0F00
#define DIGHSB_ADC_OVERRANGE         0x0002

#define DIGHSB_DUT_RLY_A_POS                  0x0001
#define DIGHSB_DUT_RLY_A_NEG                  0x0002
#define DIGHSB_DUT_RLY_REF_A                  0x0004
#define DIGHSB_DUT_RLY_B_POS                  0x0008
#define DIGHSB_DUT_RLY_B_NEG                  0x0010
#define DIGHSB_DUT_RLY_REF_B                  0x0020
#define DIGHSB_DUT_RLY_ACBUS_POS              0x0040
#define DIGHSB_DUT_RLY_ACBUS_NEG              0x0080
#define DIGHSB_DUT_RLY_ALL                    (DIGHSB_DUT_RLY_A_POS|DIGHSB_DUT_RLY_A_NEG|DIGHSB_DUT_RLY_REF_A\
                                               |DIGHSB_DUT_RLY_B_POS|DIGHSB_DUT_RLY_B_NEG|DIGHSB_DUT_RLY_REF_B\
                                               |DIGHSB_DUT_RLY_ACBUS_POS|DIGHSB_DUT_RLY_ACBUS_NEG)

#define DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1       0x0001
#define DIGHSB_AC_SENSE_RLY_ABUS4_ABUS3       0x0002
#define DIGHSB_AC_SENSE_RLY_CAL_SH_FH         0x0004
#define DIGHSB_AC_SENSE_RLY_CAL_SL_FL         0x0008
#define DIGHSB_AC_SENSE_RLY_CAL_FL_GND        0x0010
#define DIGHSB_AC_SENSE_RLY_ALL               (DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1|DIGHSB_AC_SENSE_RLY_ABUS4_ABUS3\
                                               |DIGHSB_AC_SENSE_RLY_CAL_SH_FH|DIGHSB_AC_SENSE_RLY_CAL_SL_FL\
                                               |DIGHSB_AC_SENSE_RLY_CAL_FL_GND)

#define DIGHSB_ABUS_CAL_RLY_ABUS1_POS         0x0001
#define DIGHSB_ABUS_CAL_RLY_ABUS3_NEG         0x0002
#define DIGHSB_ABUS_CAL_RLY_FH_POS            0x0004
#define DIGHSB_ABUS_CAL_RLY_FH_NEG            0x0008
#define DIGHSB_ABUS_CAL_RLY_FL_NEG            0x0010
#define DIGHSB_ABUS_CAL_RLY_ALL               (DIGHSB_ABUS_CAL_RLY_ABUS1_POS|DIGHSB_ABUS_CAL_RLY_ABUS3_NEG\
                                               |DIGHSB_ABUS_CAL_RLY_FH_POS|DIGHSB_ABUS_CAL_RLY_FH_NEG\
                                               |DIGHSB_ABUS_CAL_RLY_FL_NEG)

#define DIGHSB_MEAS_OFFSET_RLY_INT_REF        0x0001
#define DIGHSB_MEAS_OFFSET_RLY_DUT_REF        0x0002
#define DIGHSB_MEAS_OFFSET_RLY_ABUS           0x0004
#define DIGHSB_MEAS_OFFSET_RLY_GND            0x0008
#define DIGHSB_MEAS_OFFSET_RLY_ALL            (DIGHSB_MEAS_OFFSET_RLY_INT_REF|DIGHSB_MEAS_OFFSET_RLY_DUT_REF\
                                               |DIGHSB_MEAS_OFFSET_RLY_ABUS|DIGHSB_MEAS_OFFSET_RLY_GND)
    
#define DIGHSB_ATTEN_GND_RLY_POS              0x0001
#define DIGHSB_ATTEN_GND_RLY_NEG              0x0002
#define DIGHSB_ATTEN_GND_RLY_ALL              (DIGHSB_ATTEN_GND_RLY_POS|DIGHSB_ATTEN_GND_RLY_NEG)

#define DIGHSB_BYPASS_RLY_POS_OUT             0x0001
#define DIGHSB_BYPASS_RLY_NEG_OUT             0x0002
#define DIGHSB_BYPASS_RLY_POS_IN              0x0004
#define DIGHSB_BYPASS_RLY_NEG_IN              0x0008
#define DIGHSB_BYPASS_RLY_ALL                 (DIGHSB_BYPASS_RLY_POS_OUT|DIGHSB_BYPASS_RLY_NEG_OUT\
                                               |DIGHSB_BYPASS_RLY_POS_IN|DIGHSB_BYPASS_RLY_NEG_IN)


#define DIGHSB_ATTEN_3A_RLY_POS_IN            0x0001
#define DIGHSB_ATTEN_3A_RLY_POS_OUT           0x0002
#define DIGHSB_ATTEN_3A_RLY_NEG_IN            0x0004
#define DIGHSB_ATTEN_3A_RLY_NEG_OUT           0x0008
#define DIGHSB_ATTEN_3A_RLY_POS_BYPASS        0x0010
#define DIGHSB_ATTEN_3A_RLY_NEG_BYPASS        0x0020
#define DIGHSB_ATTEN_3A_RLY_ALL               (DIGHSB_ATTEN_3A_RLY_POS_IN|DIGHSB_ATTEN_3A_RLY_POS_OUT\
                                               |DIGHSB_ATTEN_3A_RLY_NEG_IN|DIGHSB_ATTEN_3A_RLY_NEG_OUT\
                                               |DIGHSB_ATTEN_3A_RLY_POS_BYPASS|DIGHSB_ATTEN_3A_RLY_NEG_BYPASS)

#define DIGHSB_ATTEN_3B_RLY_POS_IN            0x0001
#define DIGHSB_ATTEN_3B_RLY_POS_OUT           0x0002
#define DIGHSB_ATTEN_3B_RLY_NEG_IN            0x0004
#define DIGHSB_ATTEN_3B_RLY_NEG_OUT           0x0008
#define DIGHSB_ATTEN_3B_RLY_POS_BYPASS        0x0010
#define DIGHSB_ATTEN_3B_RLY_NEG_BYPASS        0x0020
#define DIGHSB_ATTEN_3B_RLY_ALL               (DIGHSB_ATTEN_3B_RLY_POS_IN|DIGHSB_ATTEN_3B_RLY_POS_OUT\
                                               |DIGHSB_ATTEN_3B_RLY_NEG_IN|DIGHSB_ATTEN_3B_RLY_NEG_OUT\
                                               |DIGHSB_ATTEN_3B_RLY_POS_BYPASS|DIGHSB_ATTEN_3B_RLY_NEG_BYPASS)

#define DIGHSB_ATTEN_6C_RLY_POS_IN            0x0001
#define DIGHSB_ATTEN_6C_RLY_POS_OUT           0x0002
#define DIGHSB_ATTEN_6C_RLY_NEG_IN            0x0004
#define DIGHSB_ATTEN_6C_RLY_NEG_OUT           0x0008
#define DIGHSB_ATTEN_6C_RLY_POS_BYPASS        0x0010
#define DIGHSB_ATTEN_6C_RLY_NEG_BYPASS        0x0020
#define DIGHSB_ATTEN_6C_RLY_ALL               (DIGHSB_ATTEN_6C_RLY_POS_IN|DIGHSB_ATTEN_6C_RLY_POS_OUT\
                                               |DIGHSB_ATTEN_6C_RLY_NEG_IN|DIGHSB_ATTEN_6C_RLY_NEG_OUT\
                                               |DIGHSB_ATTEN_6C_RLY_POS_BYPASS|DIGHSB_ATTEN_6C_RLY_NEG_BYPASS)
    
#define DIGHSB_FILTER_RLY_22MHZ_IN_POS        0x0001
#define DIGHSB_FILTER_RLY_22MHZ_OUT_POS       0x0002
#define DIGHSB_FILTER_RLY_22MHZ_IN_NEG        0x0004
#define DIGHSB_FILTER_RLY_22MHZ_OUT_NEG       0x0008
#define DIGHSB_FILTER_RLY_28MHZ_IN_POS        0x0010
#define DIGHSB_FILTER_RLY_28MHZ_OUT_POS       0x0020   
#define DIGHSB_FILTER_RLY_28MHZ_IN_NEG        0x0040
#define DIGHSB_FILTER_RLY_28MHZ_OUT_NEG       0x0080    
#define DIGHSB_FILTER_RLY_40MHZ_IN_POS        0x0100
#define DIGHSB_FILTER_RLY_40MHZ_OUT_POS       0x0200    
#define DIGHSB_FILTER_RLY_40MHZ_IN_NEG        0x0400
#define DIGHSB_FILTER_RLY_40MHZ_OUT_NEG       0x0800    
#define DIGHSB_FILTER_RLY_BYPASS_IN_POS       0x1000
#define DIGHSB_FILTER_RLY_BYPASS_OUT_POS      0x2000    
#define DIGHSB_FILTER_RLY_BYPASS_IN_NEG       0x4000
#define DIGHSB_FILTER_RLY_BYPASS_OUT_NEG      0x8000    
#define DIGHSB_FILTER_RLY_ALL                 (DIGHSB_FILTER_RLY_22MHZ_IN_POS|DIGHSB_FILTER_RLY_22MHZ_OUT_POS\
                                               |DIGHSB_FILTER_RLY_22MHZ_IN_NEG|DIGHSB_FILTER_RLY_22MHZ_OUT_NEG\
                                               |DIGHSB_FILTER_RLY_28MHZ_IN_POS|DIGHSB_FILTER_RLY_28MHZ_OUT_POS\
                                               |DIGHSB_FILTER_RLY_28MHZ_IN_NEG|DIGHSB_FILTER_RLY_28MHZ_OUT_NEG\
                                               |DIGHSB_FILTER_RLY_40MHZ_IN_POS|DIGHSB_FILTER_RLY_40MHZ_OUT_POS\
                                               |DIGHSB_FILTER_RLY_40MHZ_IN_NEG|DIGHSB_FILTER_RLY_40MHZ_OUT_NEG\
                                               |DIGHSB_FILTER_RLY_BYPASS_IN_POS|DIGHSB_FILTER_RLY_BYPASS_OUT_POS\
                                               |DIGHSB_FILTER_RLY_BYPASS_IN_NEG|DIGHSB_FILTER_RLY_BYPASS_OUT_NEG)

#define DIGHSB_GAIN_IN_RLY_X1_IN_POS          0x0001
#define DIGHSB_GAIN_IN_RLY_X1_IN_NEG          0x0002
#define DIGHSB_GAIN_IN_RLY_X1_OFFSET_POS      0x0004
#define DIGHSB_GAIN_IN_RLY_X1_OFFSET_NEG      0x0008
#define DIGHSB_GAIN_IN_RLY_X4_IN_POS          0x0010
#define DIGHSB_GAIN_IN_RLY_X4_IN_NEG          0x0020
#define DIGHSB_GAIN_IN_RLY_X4_OFFSET_POS      0x0040
#define DIGHSB_GAIN_IN_RLY_X4_OFFSET_NEG      0x0080
#define DIGHSB_GAIN_IN_RLY_X16_IN_POS         0x0100
#define DIGHSB_GAIN_IN_RLY_X16_IN_NEG         0x0200
#define DIGHSB_GAIN_IN_RLY_X16_OFFSET_POS     0x0400
#define DIGHSB_GAIN_IN_RLY_X16_OFFSET_NEG     0x0800
#define DIGHSB_GAIN_IN_RLY_ALL                (DIGHSB_GAIN_IN_RLY_X1_IN_POS|DIGHSB_GAIN_IN_RLY_X1_IN_NEG\
                                               |DIGHSB_GAIN_IN_RLY_X1_OFFSET_POS|DIGHSB_GAIN_IN_RLY_X1_OFFSET_NEG\
                                               |DIGHSB_GAIN_IN_RLY_X4_IN_POS|DIGHSB_GAIN_IN_RLY_X4_IN_NEG\
                                               |DIGHSB_GAIN_IN_RLY_X4_OFFSET_POS|DIGHSB_GAIN_IN_RLY_X4_OFFSET_NEG\
                                               |DIGHSB_GAIN_IN_RLY_X16_IN_POS|DIGHSB_GAIN_IN_RLY_X16_IN_NEG\
                                               |DIGHSB_GAIN_IN_RLY_X16_OFFSET_POS|DIGHSB_GAIN_IN_RLY_X16_OFFSET_NEG)

#define DIGHSB_GAIN_OUT_RLY_X1_OUT_POS        0x0001
#define DIGHSB_GAIN_OUT_RLY_X1_OUT_NEG        0x0002
#define DIGHSB_GAIN_OUT_RLY_X4_OUT_POS        0x0004
#define DIGHSB_GAIN_OUT_RLY_X4_OUT_NEG        0x0008
#define DIGHSB_GAIN_OUT_RLY_X16_OUT_POS       0x0010
#define DIGHSB_GAIN_OUT_RLY_X16_OUT_NEG       0x0020
#define DIGHSB_GAIN_OUT_RLY_ALL               (DIGHSB_GAIN_OUT_RLY_X1_OUT_POS|DIGHSB_GAIN_OUT_RLY_X1_OUT_NEG\
                                               |DIGHSB_GAIN_OUT_RLY_X4_OUT_POS|DIGHSB_GAIN_OUT_RLY_X4_OUT_NEG\
                                               |DIGHSB_GAIN_OUT_RLY_X16_OUT_POS|DIGHSB_GAIN_OUT_RLY_X16_OUT_NEG)

#define DIGHSB_FILTER_IN_RLY_DIFF_AMP_POS     0x0001
#define DIGHSB_FILTER_IN_RLY_DIFF_AMP_NEG     0x0002
#define DIGHSB_FILTER_IN_RLY_USER_POS         0x0004
#define DIGHSB_FILTER_IN_RLY_USER_NEG         0x0008
#define DIGHSB_FILTER_IN_RLY_SYS_POS          0x0010
#define DIGHSB_FILTER_IN_RLY_SYS_NEG          0x0020
#define DIGHSB_FILTER_IN_RLY_CAL_COAX_POS     0x0040
#define DIGHSB_FILTER_IN_RLY_CAL_COAX_NEG     0x0080
#define DIGHSB_FILTER_IN_RLY_COAX_SEL_POS     0x0100
#define DIGHSB_FILTER_IN_RLY_COAX_SEL_NEG     0x0200
#define DIGHSB_FILTER_IN_RLY_ALL              (DIGHSB_FILTER_IN_RLY_DIFF_AMP_POS|DIGHSB_FILTER_IN_RLY_DIFF_AMP_NEG\
                                               |DIGHSB_FILTER_IN_RLY_USER_POS|DIGHSB_FILTER_IN_RLY_USER_NEG\
                                               |DIGHSB_FILTER_IN_RLY_SYS_POS|DIGHSB_FILTER_IN_RLY_SYS_NEG\
                                               |DIGHSB_FILTER_IN_RLY_CAL_COAX_POS|DIGHSB_FILTER_IN_RLY_CAL_COAX_NEG\
                                               |DIGHSB_FILTER_IN_RLY_COAX_SEL_POS|DIGHSB_FILTER_IN_RLY_COAX_SEL_NEG)


#define DIGHSB_GATE_ENABLE_X1                 0x0001        
#define DIGHSB_GATE_ENABLE_X4                 0x0002        
#define DIGHSB_GATE_ENABLE_X16                0x0004
#define DIGHSB_GATE_ENABLE_DIFF_AMP           0x0008
#define DIGHSB_GATE_ENABLE_ALL                (DIGHSB_GATE_ENABLE_X1|DIGHSB_GATE_ENABLE_X4\
                                               |DIGHSB_GATE_ENABLE_X16|DIGHSB_GATE_ENABLE_DIFF_AMP)

#endif //ifndef DIGHSB_REG_MAP_H




