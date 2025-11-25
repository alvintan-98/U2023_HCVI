class SPIBUS :
    class SMTX : #SpiIP
        # Definitions for SpiIP::STATUS
        STATUS = 0x0
        STATUS_ERROR = 0x4000
        STATUS_ERROR_OFFSET = 14
        STATUS_ERROR_RESET = 0x0
        STATUS_BUSY = 0x2000
        STATUS_BUSY_OFFSET = 13
        STATUS_BUSY_RESET = 0x0
        STATUS_DELAY = 0x1000
        STATUS_DELAY_OFFSET = 12
        STATUS_DELAY_RESET = 0x0
        STATUS_F_ERR = 0x800
        STATUS_F_ERR_OFFSET = 11
        STATUS_F_ERR_RESET = 0x0
        STATUS_F_OVF = 0x400
        STATUS_F_OVF_OFFSET = 10
        STATUS_F_OVF_RESET = 0x0
        STATUS_F_50 = 0x200
        STATUS_F_50_OFFSET = 9
        STATUS_F_50_RESET = 0x0
        STATUS_F_25 = 0x100
        STATUS_F_25_OFFSET = 8
        STATUS_F_25_RESET = 0x0
        STATUS_UNDEFINED = 0xff
        STATUS_UNDEFINED_OFFSET = 0
        STATUS_UNDEFINED_RESET = 0x0
        # Definitions for SpiIP::FPGA_REV
        FPGA_REV = 0x4
        FPGA_REV_MAJOR = 0xf000
        FPGA_REV_MAJOR_OFFSET = 12
        FPGA_REV_MINOR = 0xf00
        FPGA_REV_MINOR_OFFSET = 8
        FPGA_REV_REV = 0xff
        FPGA_REV_REV_OFFSET = 0
        # Definitions for SpiIP::SPI_LFSR
        SPI_LFSR = 0x8
        SPI_LFSR_SEED = 0xffff
        SPI_LFSR_SEED_OFFSET = 0
        SPI_LFSR_SEED_RESET = 0x0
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
        RSRC_MSK_DATA = 0xffff
        RSRC_MSK_DATA_OFFSET = 0
        RSRC_MSK_DATA_RESET = 0x0
        # Definitions for SpiIP::RSRC_MSK_P
        RSRC_MSK_P = 0x14
        RSRC_MSK_P_MAXR = 0xe000
        RSRC_MSK_P_MAXR_OFFSET = 13
        RSRC_MSK_P_MAXR_RESET = 0x0
        RSRC_MSK_P_UNUSED = 0x1c00
        RSRC_MSK_P_UNUSED_OFFSET = 10
        RSRC_MSK_P_UNUSED_RESET = 0x0
        RSRC_MSK_P_SPI_LFSR_ERR = 0x200
        RSRC_MSK_P_SPI_LFSR_ERR_OFFSET = 9
        RSRC_MSK_P_SPI_LFSR_ERR_RESET = 0x0
        RSRC_MSK_P_CLR = 0x100
        RSRC_MSK_P_CLR_OFFSET = 8
        RSRC_MSK_P_CLR_RESET = 0x0
        RSRC_MSK_P_ADR_WE = 0x80
        RSRC_MSK_P_ADR_WE_OFFSET = 7
        RSRC_MSK_P_ADR_WE_RESET = 0x0
        RSRC_MSK_P_ADR = 0x7f
        RSRC_MSK_P_ADR_OFFSET = 0
        RSRC_MSK_P_ADR_RESET = 0x0
