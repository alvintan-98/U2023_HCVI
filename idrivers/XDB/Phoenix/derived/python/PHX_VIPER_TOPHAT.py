class SPIBUS :
    class VTHAT : #SpiIP
        # Definitions for SpiIP::STATUS
        STATUS = 0x0
        STATUS_WG_BSY = 0x4000
        STATUS_WG_BSY_OFFSET = 14
        STATUS_WG_BSY_RESET = 0x0
        # Definitions for SpiIP::FPGA_REV
        FPGA_REV = 0x4
        FPGA_REV_MAJOR = 0xf000
        FPGA_REV_MAJOR_OFFSET = 12
        FPGA_REV_MINOR = 0xf00
        FPGA_REV_MINOR_OFFSET = 8
        FPGA_REV_REV = 0xff
        FPGA_REV_REV_OFFSET = 0
        # Definitions for SpiIP::SBUS_LFSR
        SBUS_LFSR = 0x8
        SBUS_LFSR_SEED = 0xffff
        SBUS_LFSR_SEED_OFFSET = 0
        SBUS_LFSR_SEED_RESET = 0x0
        # Definitions for SpiIP::FPGA_DIAG
        FPGA_DIAG = 0xc
        FPGA_DIAG_B1 = 0xff00
        FPGA_DIAG_B1_OFFSET = 8
        FPGA_DIAG_B1_RESET = 0x0
        FPGA_DIAG_N1 = 0xf0
        FPGA_DIAG_N1_OFFSET = 4
        FPGA_DIAG_N1_RESET = 0x0
        FPGA_DIAG_N0 = 0xf
        FPGA_DIAG_N0_OFFSET = 0
        FPGA_DIAG_N0_RESET = 0x0
        # Definitions for SpiIP::RSRC_MSK
        RSRC_MSK = 0x10
        # Definitions for SpiIP::RSRC_MSK_P
        RSRC_MSK_P = 0x14
        RSRC_MSK_P_MAXR = 0xe000
        RSRC_MSK_P_MAXR_OFFSET = 13
        RSRC_MSK_P_MAXR_RESET = 0x0
        RSRC_MSK_P_SBUS_LFSR_ERR = 0x200
        RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 9
        RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0
 
        #class VTHAT : #WAVEG
        # Definitions for WAVEG::WAVEG_CTRL
        WAVEG_CTRL = 0x20
        WAVEG_CTRL_TX2_RST = 0x80
        WAVEG_CTRL_TX2_RST_OFFSET = 7
        WAVEG_CTRL_RX2_RST = 0x40
        WAVEG_CTRL_RX2_RST_OFFSET = 6
        WAVEG_CTRL_TX1_RST = 0x20
        WAVEG_CTRL_TX1_RST_OFFSET = 5
        WAVEG_CTRL_RX1_RST = 0x10
        WAVEG_CTRL_RX1_RST_OFFSET = 4
        WAVEG_CTRL_TX2_XFER = 0x8
        WAVEG_CTRL_TX2_XFER_OFFSET = 3
        WAVEG_CTRL_RX2_XFER = 0x4
        WAVEG_CTRL_RX2_XFER_OFFSET = 2
        WAVEG_CTRL_TX1_XFER = 0x2
        WAVEG_CTRL_TX1_XFER_OFFSET = 1
        WAVEG_CTRL_RX1_XFER = 0x1
        WAVEG_CTRL_RX1_XFER_OFFSET = 0
        # Definitions for WAVEG::RX1_WAVEG
        RX1_WAVEG = 0x24
        RX1_WAVEG_RW = 0x1000
        RX1_WAVEG_RW_OFFSET = 12
        RX1_WAVEG_RW_RESET = 0x0
        RX1_WAVEG_ADDR = 0xf00
        RX1_WAVEG_ADDR_OFFSET = 8
        RX1_WAVEG_ADDR_RESET = 0x0
        RX1_WAVEG_DATA = 0xff
        RX1_WAVEG_DATA_OFFSET = 0
        RX1_WAVEG_DATA_RESET = 0x0
        # Definitions for WAVEG::TX1_WAVEG
        TX1_WAVEG = 0x28
        TX1_WAVEG_RW = 0x1000
        TX1_WAVEG_RW_OFFSET = 12
        TX1_WAVEG_RW_RESET = 0x0
        TX1_WAVEG_ADDR = 0xf00
        TX1_WAVEG_ADDR_OFFSET = 8
        TX1_WAVEG_ADDR_RESET = 0x0
        TX1_WAVEG_DATA = 0xff
        TX1_WAVEG_DATA_OFFSET = 0
        TX1_WAVEG_DATA_RESET = 0x0
        # Definitions for WAVEG::RX2_WAVEG
        RX2_WAVEG = 0x2c
        RX2_WAVEG_RW = 0x1000
        RX2_WAVEG_RW_OFFSET = 12
        RX2_WAVEG_RW_RESET = 0x0
        RX2_WAVEG_ADDR = 0xf00
        RX2_WAVEG_ADDR_OFFSET = 8
        RX2_WAVEG_ADDR_RESET = 0x0
        RX2_WAVEG_DATA = 0xff
        RX2_WAVEG_DATA_OFFSET = 0
        RX2_WAVEG_DATA_RESET = 0x0
        # Definitions for WAVEG::TX2_WAVEG
        TX2_WAVEG = 0x30
        TX2_WAVEG_RW = 0x1000
        TX2_WAVEG_RW_OFFSET = 12
        TX2_WAVEG_RW_RESET = 0x0
        TX2_WAVEG_ADDR = 0xf00
        TX2_WAVEG_ADDR_OFFSET = 8
        TX2_WAVEG_ADDR_RESET = 0x0
        TX2_WAVEG_DATA = 0xff
        TX2_WAVEG_DATA_OFFSET = 0
        TX2_WAVEG_DATA_RESET = 0x0
        # Definitions for WAVEG::RX1_WAVEG_RD
        RX1_WAVEG_RD = 0x34
        RX1_WAVEG_RD_DATA = 0xff
        RX1_WAVEG_RD_DATA_OFFSET = 0
        RX1_WAVEG_RD_DATA_RESET = 0x0
        # Definitions for WAVEG::TX1_WAVEG_RD
        TX1_WAVEG_RD = 0x38
        TX1_WAVEG_RD_DATA = 0xff
        TX1_WAVEG_RD_DATA_OFFSET = 0
        TX1_WAVEG_RD_DATA_RESET = 0x0
        # Definitions for WAVEG::RX2_WAVEG_RD
        RX2_WAVEG_RD = 0x3c
        RX2_WAVEG_RD_DATA = 0xff
        RX2_WAVEG_RD_DATA_OFFSET = 0
        RX2_WAVEG_RD_DATA_RESET = 0x0
        # Definitions for WAVEG::TX2_WAVEG_RD
        TX2_WAVEG_RD = 0x40
        TX2_WAVEG_RD_DATA = 0xff
        TX2_WAVEG_RD_DATA_OFFSET = 0
        TX2_WAVEG_RD_DATA_RESET = 0x0
        # Definitions for WAVEG::RX1_SW
        RX1_SW = 0x44
        RX1_SW_SW_WE = 0xff00
        RX1_SW_SW_WE_OFFSET = 8
        RX1_SW_SW_WE_RESET = 0x0
        RX1_SW_SW = 0xff
        RX1_SW_SW_OFFSET = 0
        RX1_SW_SW_RESET = 0x0
        # Definitions for WAVEG::TX1_SW
        TX1_SW = 0x48
        TX1_SW_SW_WE = 0xff00
        TX1_SW_SW_WE_OFFSET = 8
        TX1_SW_SW_WE_RESET = 0x0
        TX1_SW_SW = 0xff
        TX1_SW_SW_OFFSET = 0
        TX1_SW_SW_RESET = 0x0
        # Definitions for WAVEG::RX2_SW
        RX2_SW = 0x4c
        RX2_SW_SW_WE = 0xff00
        RX2_SW_SW_WE_OFFSET = 8
        RX2_SW_SW_WE_RESET = 0x0
        RX2_SW_SW = 0xff
        RX2_SW_SW_OFFSET = 0
        RX2_SW_SW_RESET = 0x0
        # Definitions for WAVEG::TX2_SW
        TX2_SW = 0x50
        TX2_SW_SW_WE = 0xff00
        TX2_SW_SW_WE_OFFSET = 8
        TX2_SW_SW_WE_RESET = 0x0
        TX2_SW_SW = 0xff
        TX2_SW_SW_OFFSET = 0
        TX2_SW_SW_RESET = 0x0
