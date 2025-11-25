class SEG0 :
    class SB3 : #CPI_Seg0_Page01
        # Definitions for CPI_Seg0_Page01::SEG_DIAG
        SEG_DIAG = 0x0
        SEG_DIAG_B3 = 0xff000000
        SEG_DIAG_B3_OFFSET = 24
        SEG_DIAG_B3_RESET = 0x0
        SEG_DIAG_B2 = 0xff0000
        SEG_DIAG_B2_OFFSET = 16
        SEG_DIAG_B2_RESET = 0x0
        SEG_DIAG_B1 = 0xff00
        SEG_DIAG_B1_OFFSET = 8
        SEG_DIAG_B1_RESET = 0x0
        SEG_DIAG_N1 = 0xf0
        SEG_DIAG_N1_OFFSET = 4
        SEG_DIAG_N1_RESET = 0x0
        SEG_DIAG_N0 = 0xf
        SEG_DIAG_N0_OFFSET = 0
        SEG_DIAG_N0_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::TAGDELAY
        TAGDELAY = 0x4
        TAGDELAY_TAG = 0xff000000
        TAGDELAY_TAG_OFFSET = 24
        TAGDELAY_TAG_RESET = 0x0
        TAGDELAY_DLY = 0xffffff
        TAGDELAY_DLY_OFFSET = 0
        TAGDELAY_DLY_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::SEG0_STATL
        SEG0_STATL = 0x8
        SEG0_STATL_EVC_STAT = 0xff000000
        SEG0_STATL_EVC_STAT_OFFSET = 24
        SEG0_STATL_OPA_STAUS = 0xff0000
        SEG0_STATL_OPA_STAUS_OFFSET = 16
        SEG0_STATL_OPA_STAUS_RESET = 0x40
        SEG0_STATL_IPP_STATUS = 0xff00
        SEG0_STATL_IPP_STATUS_OFFSET = 8
        SEG0_STATL_IPP_STATUS_RESET = 0x40
        SEG0_STATL_WCHDOG = 0x4
        SEG0_STATL_WCHDOG_OFFSET = 2
        SEG0_STATL_WCHDOG_RESET = 0x0
        SEG0_STATL_TIMEOUT_STATUS = 0x2
        SEG0_STATL_TIMEOUT_STATUS_OFFSET = 1
        SEG0_STATL_TIMEOUT_STATUS_RESET = 0x0
        SEG0_STATL_MSI_TIMEOUT_STATUS = 0x1
        SEG0_STATL_MSI_TIMEOUT_STATUS_OFFSET = 0
        SEG0_STATL_MSI_TIMEOUT_STATUS_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::SEG0_STATU
        SEG0_STATU = 0xc
        SEG0_STATU_SEG_TAG = 0xff000000
        SEG0_STATU_SEG_TAG_OFFSET = 24
        SEG0_STATU_SEG_TAG_RESET = 0x0
        SEG0_STATU_SQR_STAT = 0xff
        SEG0_STATU_SQR_STAT_OFFSET = 0
        SEG0_STATU_SQR_STAT_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::SEG0_CTL
        SEG0_CTL = 0x10
        SEG0_CTL_TMO_WE = 0x40
        SEG0_CTL_TMO_WE_OFFSET = 6
        SEG0_CTL_TMO_WE_RESET = 0x0
        SEG0_CTL_TMO = 0x3f
        SEG0_CTL_TMO_OFFSET = 0
        SEG0_CTL_TMO_RESET = 0xa
        # Definitions for CPI_Seg0_Page01::CKR_RST
        CKR_RST = 0x18
        CKR_RST_PCIE_RST = 0x8
        CKR_RST_PCIE_RST_OFFSET = 3
        CKR_RST_PCIE_RST_RESET = 0x0
        CKR_RST_SDR_RST = 0x4
        CKR_RST_SDR_RST_OFFSET = 2
        CKR_RST_SDR_RST_RESET = 0x0
        CKR_RST_LCL_RST = 0x2
        CKR_RST_LCL_RST_OFFSET = 1
        CKR_RST_LCL_RST_RESET = 0x0
        CKR_RST_GLBL_RST = 0x1
        CKR_RST_GLBL_RST_OFFSET = 0
        CKR_RST_GLBL_RST_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::DCSYNC_CLK
        DCSYNC_CLK = 0x1c
        DCSYNC_CLK_CNT = 0xffff
        DCSYNC_CLK_CNT_OFFSET = 0
        DCSYNC_CLK_CNT_RESET = 0x140
        # Definitions for CPI_Seg0_Page01::FPGA_REV
        FPGA_REV = 0xfc
        FPGA_REV_MAJOR = 0xff0000
        FPGA_REV_MAJOR_OFFSET = 16
        FPGA_REV_MINOR = 0xff00
        FPGA_REV_MINOR_OFFSET = 8
        FPGA_REV_REV = 0xff
        FPGA_REV_REV_OFFSET = 0
        # Definitions for CPI_Seg0_Page01::ITR_CTL
        ITR_CTL = 0x144
        ITR_CTL_MSI_INC_WE = 0x20000
        ITR_CTL_MSI_INC_WE_OFFSET = 17
        ITR_CTL_MSI_INC_WE_RESET = 0x0
        ITR_CTL_MSI_INC = 0x10000
        ITR_CTL_MSI_INC_OFFSET = 16
        ITR_CTL_MSI_INC_RESET = 0x0
        ITR_CTL_INTRPT_MSI_WE = 0x8000
        ITR_CTL_INTRPT_MSI_WE_OFFSET = 15
        ITR_CTL_INTRPT_MSI_WE_RESET = 0x0
        ITR_CTL_INTRPT_MSI = 0x4000
        ITR_CTL_INTRPT_MSI_OFFSET = 14
        ITR_CTL_INTRPT_MSI_RESET = 0x0
        ITR_CTL_INTRPT_EN_WE = 0x2000
        ITR_CTL_INTRPT_EN_WE_OFFSET = 13
        ITR_CTL_INTRPT_EN_WE_RESET = 0x0
        ITR_CTL_INTRPT_EN = 0x1000
        ITR_CTL_INTRPT_EN_OFFSET = 12
        ITR_CTL_INTRPT_EN_RESET = 0x0
        ITR_CTL_MIR_EN_WE = 0x800
        ITR_CTL_MIR_EN_WE_OFFSET = 11
        ITR_CTL_MIR_EN_WE_RESET = 0x0
        ITR_CTL_MIR_EN = 0x400
        ITR_CTL_MIR_EN_OFFSET = 10
        ITR_CTL_MIR_EN_RESET = 0x0
        ITR_CTL_CLR_ERR_WE = 0x200
        ITR_CTL_CLR_ERR_WE_OFFSET = 9
        ITR_CTL_CLR_ERR_WE_RESET = 0x0
        ITR_CTL_CLR_ERR = 0x100
        ITR_CTL_CLR_ERR_OFFSET = 8
        ITR_CTL_CLR_ERR_RESET = 0x0
        ITR_CTL_HOLD_OFF_WE = 0x80
        ITR_CTL_HOLD_OFF_WE_OFFSET = 7
        ITR_CTL_HOLD_OFF_WE_RESET = 0x0
        ITR_CTL_HOLD_OFF = 0x70
        ITR_CTL_HOLD_OFF_OFFSET = 4
        ITR_CTL_HOLD_OFF_RESET = 0x0
        ITR_CTL_WD_TIMER_WE = 0x8
        ITR_CTL_WD_TIMER_WE_OFFSET = 3
        ITR_CTL_WD_TIMER_WE_RESET = 0x0
        ITR_CTL_WD_TIMER = 0x7
        ITR_CTL_WD_TIMER_OFFSET = 0
        ITR_CTL_WD_TIMER_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::MIR_CPUL
        MIR_CPUL = 0x148
        MIR_CPUL_ADDR = 0xffffffff
        MIR_CPUL_ADDR_OFFSET = 0
        MIR_CPUL_ADDR_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::MIR_CPUU
        MIR_CPUU = 0x14c
        MIR_CPUU_ADDR = 0xffffffff
        MIR_CPUU_ADDR_OFFSET = 0
        MIR_CPUU_ADDR_RESET = 0x0
 
        #class SB3 : #CPI_Itr_Control
        # Definitions for CPI_Itr_Control::MIR_MSKL_S0
        MIR_MSKL_S0 = 0x100
        MIR_MSKL_S0_DAT = 0xffffffff
        MIR_MSKL_S0_DAT_OFFSET = 0
        MIR_MSKL_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::MIR_MSKU_S0
        MIR_MSKU_S0 = 0x104
        MIR_MSKU_S0_DAT = 0xffffff
        MIR_MSKU_S0_DAT_OFFSET = 0
        MIR_MSKU_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_POLL_S0
        ITR_POLL_S0 = 0x108
        ITR_POLL_S0_DAT = 0xffffffff
        ITR_POLL_S0_DAT_OFFSET = 0
        ITR_POLL_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_POLU_S0
        ITR_POLU_S0 = 0x10c
        ITR_POLU_S0_DAT = 0xffffff
        ITR_POLU_S0_DAT_OFFSET = 0
        ITR_POLU_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_EDGL_S0
        ITR_EDGL_S0 = 0x110
        ITR_EDGL_S0_DAT = 0xffffffff
        ITR_EDGL_S0_DAT_OFFSET = 0
        ITR_EDGL_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_EDGU_S0
        ITR_EDGU_S0 = 0x114
        ITR_EDGU_S0_DAT = 0xffffff
        ITR_EDGU_S0_DAT_OFFSET = 0
        ITR_EDGU_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_ENAL_S0
        ITR_ENAL_S0 = 0x118
        ITR_ENAL_S0_DAT = 0xffffffff
        ITR_ENAL_S0_DAT_OFFSET = 0
        ITR_ENAL_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_ENAU_S0
        ITR_ENAU_S0 = 0x11c
        ITR_ENAU_S0_DAT = 0x1ffffff
        ITR_ENAU_S0_DAT_OFFSET = 0
        ITR_ENAU_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_MODL_S0
        ITR_MODL_S0 = 0x120
        ITR_MODL_S0_DAT = 0xffffffff
        ITR_MODL_S0_DAT_OFFSET = 0
        ITR_MODL_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_MODU_S0
        ITR_MODU_S0 = 0x124
        ITR_MODU_S0_DAT = 0xffffff
        ITR_MODU_S0_DAT_OFFSET = 0
        ITR_MODU_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CAUSL_S0
        ITR_CAUSL_S0 = 0x128
        ITR_CAUSL_S0_DAT = 0xffffffff
        ITR_CAUSL_S0_DAT_OFFSET = 0
        ITR_CAUSL_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CAUSU_S0
        ITR_CAUSU_S0 = 0x12c
        ITR_CAUSU_S0_DAT = 0xffffff
        ITR_CAUSU_S0_DAT_OFFSET = 0
        ITR_CAUSU_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CFALL_S0
        ITR_CFALL_S0 = 0x130
        ITR_CFALL_S0_DAT = 0xffffffff
        ITR_CFALL_S0_DAT_OFFSET = 0
        ITR_CFALL_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CFALU_S0
        ITR_CFALU_S0 = 0x134
        ITR_CFALU_S0_DAT = 0xffffff
        ITR_CFALU_S0_DAT_OFFSET = 0
        ITR_CFALU_S0_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::MIR_ACCL_S0
        MIR_ACCL_S0 = 0x138
        MIR_ACCL_S0_DAT = 0xffffffff
        MIR_ACCL_S0_DAT_OFFSET = 0
        # Definitions for CPI_Itr_Control::MIR_ACCU_S0
        MIR_ACCU_S0 = 0x13c
        MIR_ACCU_S0_DAT = 0x1ffffff
        MIR_ACCU_S0_DAT_OFFSET = 0
        # Definitions for CPI_Itr_Control::MIR_CTR_S0
        MIR_CTR_S0 = 0x140
        MIR_CTR_S0_DAT = 0xffff
        MIR_CTR_S0_DAT_OFFSET = 0
        MIR_CTR_S0_DAT_RESET = 0x0
 
        #class SB3 : #CPI_Seg0_Debug
        # Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        IPP_LOG_CSR = 0x300
        IPP_LOG_CSR_BAR_MSK_WE = 0x80000000
        IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31
        IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0
        IPP_LOG_CSR_BAR_MSK34 = 0x30000000
        IPP_LOG_CSR_BAR_MSK34_OFFSET = 28
        IPP_LOG_CSR_BAR_MSK34_RESET = 0x3
        IPP_LOG_CSR_BAR_MSK = 0xe000000
        IPP_LOG_CSR_BAR_MSK_OFFSET = 25
        IPP_LOG_CSR_BAR_MSK_RESET = 0x7
        IPP_LOG_CSR_BAR_CMP_WE = 0x1000000
        IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24
        IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0
        IPP_LOG_CSR_BAR_CMP34 = 0x600000
        IPP_LOG_CSR_BAR_CMP34_OFFSET = 21
        IPP_LOG_CSR_BAR_CMP34_RESET = 0x3
        IPP_LOG_CSR_BAR_CMP = 0x1c0000
        IPP_LOG_CSR_BAR_CMP_OFFSET = 18
        IPP_LOG_CSR_BAR_CMP_RESET = 0x7
        IPP_LOG_CSR_SIZE_WE = 0x20000
        IPP_LOG_CSR_SIZE_WE_OFFSET = 17
        IPP_LOG_CSR_SIZE_WE_RESET = 0x0
        IPP_LOG_CSR_SIZE = 0x1fe0
        IPP_LOG_CSR_SIZE_OFFSET = 5
        IPP_LOG_CSR_SIZE_RESET = 0x0
        IPP_LOG_CSR_TRIG_WE = 0x10
        IPP_LOG_CSR_TRIG_WE_OFFSET = 4
        IPP_LOG_CSR_TRIG_WE_RESET = 0x0
        IPP_LOG_CSR_GBL = 0x8
        IPP_LOG_CSR_GBL_OFFSET = 3
        IPP_LOG_CSR_GBL_RESET = 0x0
        IPP_LOG_CSR_SEL = 0x4
        IPP_LOG_CSR_SEL_OFFSET = 2
        IPP_LOG_CSR_SEL_RESET = 0x0
        IPP_LOG_CSR_EN_WE = 0x2
        IPP_LOG_CSR_EN_WE_OFFSET = 1
        IPP_LOG_CSR_EN_WE_RESET = 0x0
        IPP_LOG_CSR_EN = 0x1
        IPP_LOG_CSR_EN_OFFSET = 0
        IPP_LOG_CSR_EN_RESET = 0x1
        # Definitions for CPI_Seg0_Debug::IPP_LOG_FILT
        IPP_LOG_FILT = 0x304
        IPP_LOG_FILT_BAR_WE = 0x8000
        IPP_LOG_FILT_BAR_WE_OFFSET = 15
        IPP_LOG_FILT_BAR_WE_RESET = 0x0
        IPP_LOG_FILT_BAR34 = 0x3000
        IPP_LOG_FILT_BAR34_OFFSET = 12
        IPP_LOG_FILT_BAR34_RESET = 0x0
        IPP_LOG_FILT_BAR = 0xe00
        IPP_LOG_FILT_BAR_OFFSET = 9
        IPP_LOG_FILT_BAR_RESET = 0x0
        IPP_LOG_FILT_TYPE_EN_WE = 0x100
        IPP_LOG_FILT_TYPE_EN_WE_OFFSET = 8
        IPP_LOG_FILT_TYPE_EN_WE_RESET = 0x0
        IPP_LOG_FILT_CPLD_EN = 0x80
        IPP_LOG_FILT_CPLD_EN_OFFSET = 7
        IPP_LOG_FILT_CPLD_EN_RESET = 0x0
        IPP_LOG_FILT_CPL_EN = 0x40
        IPP_LOG_FILT_CPL_EN_OFFSET = 6
        IPP_LOG_FILT_CPL_EN_RESET = 0x0
        IPP_LOG_FILT_MW64_EN = 0x20
        IPP_LOG_FILT_MW64_EN_OFFSET = 5
        IPP_LOG_FILT_MW64_EN_RESET = 0x0
        IPP_LOG_FILT_MW32_EN = 0x10
        IPP_LOG_FILT_MW32_EN_OFFSET = 4
        IPP_LOG_FILT_MW32_EN_RESET = 0x0
        IPP_LOG_FILT_MR64_EN = 0x8
        IPP_LOG_FILT_MR64_EN_OFFSET = 3
        IPP_LOG_FILT_MR64_EN_RESET = 0x0
        IPP_LOG_FILT_MR32_EN = 0x4
        IPP_LOG_FILT_MR32_EN_OFFSET = 2
        IPP_LOG_FILT_MR32_EN_RESET = 0x0
        IPP_LOG_FILT_EN_WE = 0x2
        IPP_LOG_FILT_EN_WE_OFFSET = 1
        IPP_LOG_FILT_EN_WE_RESET = 0x0
        IPP_LOG_FILT_EN = 0x1
        IPP_LOG_FILT_EN_OFFSET = 0
        IPP_LOG_FILT_EN_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_CMP0
        IPP_LOG_CMP0 = 0x308
        IPP_LOG_CMP0_CMP = 0xffffffff
        IPP_LOG_CMP0_CMP_OFFSET = 0
        IPP_LOG_CMP0_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_CMP1
        IPP_LOG_CMP1 = 0x30c
        IPP_LOG_CMP1_CMP = 0xffffffff
        IPP_LOG_CMP1_CMP_OFFSET = 0
        IPP_LOG_CMP1_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_CMP2
        IPP_LOG_CMP2 = 0x310
        IPP_LOG_CMP2_CMP = 0xffffffff
        IPP_LOG_CMP2_CMP_OFFSET = 0
        IPP_LOG_CMP2_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_CMP3
        IPP_LOG_CMP3 = 0x314
        IPP_LOG_CMP3_CMP = 0xffffffff
        IPP_LOG_CMP3_CMP_OFFSET = 0
        IPP_LOG_CMP3_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_MSK0
        IPP_LOG_MSK0 = 0x318
        IPP_LOG_MSK0_MSK = 0xffffffff
        IPP_LOG_MSK0_MSK_OFFSET = 0
        IPP_LOG_MSK0_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_MSK1
        IPP_LOG_MSK1 = 0x31c
        IPP_LOG_MSK1_MSK = 0xffffffff
        IPP_LOG_MSK1_MSK_OFFSET = 0
        IPP_LOG_MSK1_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_MSK2
        IPP_LOG_MSK2 = 0x320
        IPP_LOG_MSK2_MSK = 0xffffffff
        IPP_LOG_MSK2_MSK_OFFSET = 0
        IPP_LOG_MSK2_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_MSK3
        IPP_LOG_MSK3 = 0x324
        IPP_LOG_MSK3_MSK = 0xffffffff
        IPP_LOG_MSK3_MSK_OFFSET = 0
        IPP_LOG_MSK3_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_PTR
        IPP_LOG_PTR = 0x328
        IPP_LOG_PTR_WADR_WE = 0x80000000
        IPP_LOG_PTR_WADR_WE_OFFSET = 31
        IPP_LOG_PTR_WADR = 0x1ff0000
        IPP_LOG_PTR_WADR_OFFSET = 16
        IPP_LOG_PTR_WADR_RESET = 0x0
        IPP_LOG_PTR_RADR_WE = 0x8000
        IPP_LOG_PTR_RADR_WE_OFFSET = 15
        IPP_LOG_PTR_RADR = 0x7ff
        IPP_LOG_PTR_RADR_OFFSET = 0
        IPP_LOG_PTR_RADR_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_LOG_RDAT
        IPP_LOG_RDAT = 0x330
        IPP_LOG_RDAT_DATA = 0xffffffff
        IPP_LOG_RDAT_DATA_OFFSET = 0
        IPP_LOG_RDAT_DATA_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::IPP_PKT_ERR
        IPP_PKT_ERR = 0x334
        IPP_PKT_ERR_BYTE = 0x20
        IPP_PKT_ERR_BYTE_OFFSET = 5
        IPP_PKT_ERR_BYTE_RESET = 0x0
        IPP_PKT_ERR_TYPE = 0x10
        IPP_PKT_ERR_TYPE_OFFSET = 4
        IPP_PKT_ERR_TYPE_RESET = 0x0
        IPP_PKT_ERR_POIS = 0x8
        IPP_PKT_ERR_POIS_OFFSET = 3
        IPP_PKT_ERR_POIS_RESET = 0x0
        IPP_PKT_ERR_LEN = 0x4
        IPP_PKT_ERR_LEN_OFFSET = 2
        IPP_PKT_ERR_LEN_RESET = 0x0
        IPP_PKT_ERR_FRM = 0x2
        IPP_PKT_ERR_FRM_OFFSET = 1
        IPP_PKT_ERR_FRM_RESET = 0x0
        IPP_PKT_ERR_PCIE = 0x1
        IPP_PKT_ERR_PCIE_OFFSET = 0
        IPP_PKT_ERR_PCIE_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_CSR
        OPA_LOG_CSR = 0x338
        OPA_LOG_CSR_BAR_MSK_WE = 0x80000000
        OPA_LOG_CSR_BAR_MSK_WE_OFFSET = 31
        OPA_LOG_CSR_BAR_MSK_WE_RESET = 0x0
        OPA_LOG_CSR_BAR_MASK34 = 0x30000000
        OPA_LOG_CSR_BAR_MASK34_OFFSET = 28
        OPA_LOG_CSR_BAR_MASK34_RESET = 0x3
        OPA_LOG_CSR_BAR_MASK = 0xe000000
        OPA_LOG_CSR_BAR_MASK_OFFSET = 25
        OPA_LOG_CSR_BAR_MASK_RESET = 0x7
        OPA_LOG_CSR_BAR_CMP_WE = 0x1000000
        OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24
        OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0
        OPA_LOG_CSR_BAR_CMP34 = 0x600000
        OPA_LOG_CSR_BAR_CMP34_OFFSET = 21
        OPA_LOG_CSR_BAR_CMP34_RESET = 0x3
        OPA_LOG_CSR_BAR_CMP = 0x1c0000
        OPA_LOG_CSR_BAR_CMP_OFFSET = 18
        OPA_LOG_CSR_BAR_CMP_RESET = 0x7
        OPA_LOG_CSR_SIZE_WE = 0x20000
        OPA_LOG_CSR_SIZE_WE_OFFSET = 17
        OPA_LOG_CSR_SIZE_WE_RESET = 0x0
        OPA_LOG_CSR_SIZE = 0x1fe0
        OPA_LOG_CSR_SIZE_OFFSET = 5
        OPA_LOG_CSR_SIZE_RESET = 0x0
        OPA_LOG_CSR_TRIG_WE = 0x10
        OPA_LOG_CSR_TRIG_WE_OFFSET = 4
        OPA_LOG_CSR_TRIG_WE_RESET = 0x0
        OPA_LOG_CSR_GBL = 0x8
        OPA_LOG_CSR_GBL_OFFSET = 3
        OPA_LOG_CSR_GBL_RESET = 0x0
        OPA_LOG_CSR_SEL = 0x4
        OPA_LOG_CSR_SEL_OFFSET = 2
        OPA_LOG_CSR_SEL_RESET = 0x0
        OPA_LOG_CSR_EN_WE = 0x2
        OPA_LOG_CSR_EN_WE_OFFSET = 1
        OPA_LOG_CSR_EN_WE_RESET = 0x0
        OPA_LOG_CSR_EN = 0x1
        OPA_LOG_CSR_EN_OFFSET = 0
        OPA_LOG_CSR_EN_RESET = 0x1
        # Definitions for CPI_Seg0_Debug::OPA_LOG_FILT
        OPA_LOG_FILT = 0x33c
        OPA_LOG_FILT_BAR_WE = 0x8000
        OPA_LOG_FILT_BAR_WE_OFFSET = 15
        OPA_LOG_FILT_BAR_WE_RESET = 0x0
        OPA_LOG_FILT_BAR34 = 0x3000
        OPA_LOG_FILT_BAR34_OFFSET = 12
        OPA_LOG_FILT_BAR34_RESET = 0x0
        OPA_LOG_FILT_BAR = 0xe00
        OPA_LOG_FILT_BAR_OFFSET = 9
        OPA_LOG_FILT_BAR_RESET = 0x0
        OPA_LOG_FILT_TYPE_EN_WE = 0x100
        OPA_LOG_FILT_TYPE_EN_WE_OFFSET = 8
        OPA_LOG_FILT_TYPE_EN_WE_RESET = 0x0
        OPA_LOG_FILT_CPLD_EN = 0x80
        OPA_LOG_FILT_CPLD_EN_OFFSET = 7
        OPA_LOG_FILT_CPLD_EN_RESET = 0x0
        OPA_LOG_FILT_CPL_EN = 0x40
        OPA_LOG_FILT_CPL_EN_OFFSET = 6
        OPA_LOG_FILT_CPL_EN_RESET = 0x0
        OPA_LOG_FILT_MW64_EN = 0x20
        OPA_LOG_FILT_MW64_EN_OFFSET = 5
        OPA_LOG_FILT_MW64_EN_RESET = 0x0
        OPA_LOG_FILT_MW32_EN = 0x10
        OPA_LOG_FILT_MW32_EN_OFFSET = 4
        OPA_LOG_FILT_MW32_EN_RESET = 0x0
        OPA_LOG_FILT_MR64_EN = 0x8
        OPA_LOG_FILT_MR64_EN_OFFSET = 3
        OPA_LOG_FILT_MR64_EN_RESET = 0x0
        OPA_LOG_FILT_MR32_EN = 0x4
        OPA_LOG_FILT_MR32_EN_OFFSET = 2
        OPA_LOG_FILT_MR32_EN_RESET = 0x0
        OPA_LOG_FILT_CAP_EN_WE = 0x2
        OPA_LOG_FILT_CAP_EN_WE_OFFSET = 1
        OPA_LOG_FILT_CAP_EN_WE_RESET = 0x0
        OPA_LOG_FILT_CAP_EN = 0x1
        OPA_LOG_FILT_CAP_EN_OFFSET = 0
        OPA_LOG_FILT_CAP_EN_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_CMP0
        OPA_LOG_CMP0 = 0x340
        OPA_LOG_CMP0_CMP = 0xffffffff
        OPA_LOG_CMP0_CMP_OFFSET = 0
        OPA_LOG_CMP0_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_CMP1
        OPA_LOG_CMP1 = 0x344
        OPA_LOG_CMP1_CMP = 0xffffffff
        OPA_LOG_CMP1_CMP_OFFSET = 0
        OPA_LOG_CMP1_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_CMP2
        OPA_LOG_CMP2 = 0x348
        OPA_LOG_CMP2_CMP = 0xffffffff
        OPA_LOG_CMP2_CMP_OFFSET = 0
        OPA_LOG_CMP2_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_CMP3
        OPA_LOG_CMP3 = 0x34c
        OPA_LOG_CMP3_CMP = 0xffffffff
        OPA_LOG_CMP3_CMP_OFFSET = 0
        OPA_LOG_CMP3_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_MSK0
        OPA_LOG_MSK0 = 0x350
        OPA_LOG_MSK0_MSK = 0xffffffff
        OPA_LOG_MSK0_MSK_OFFSET = 0
        OPA_LOG_MSK0_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_MSK1
        OPA_LOG_MSK1 = 0x354
        OPA_LOG_MSK1_MSK = 0xffffffff
        OPA_LOG_MSK1_MSK_OFFSET = 0
        OPA_LOG_MSK1_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_MSK2
        OPA_LOG_MSK2 = 0x358
        OPA_LOG_MSK2_MSK = 0xffffffff
        OPA_LOG_MSK2_MSK_OFFSET = 0
        OPA_LOG_MSK2_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_MSK3
        OPA_LOG_MSK3 = 0x35c
        OPA_LOG_MSK3_MSK = 0xffffffff
        OPA_LOG_MSK3_MSK_OFFSET = 0
        OPA_LOG_MSK3_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_PTR
        OPA_LOG_PTR = 0x360
        OPA_LOG_PTR_WADR_WE = 0x80000000
        OPA_LOG_PTR_WADR_WE_OFFSET = 31
        OPA_LOG_PTR_WADR = 0x1ff0000
        OPA_LOG_PTR_WADR_OFFSET = 16
        OPA_LOG_PTR_WADR_RESET = 0x0
        OPA_LOG_PTR_RADR_WE = 0x8000
        OPA_LOG_PTR_RADR_WE_OFFSET = 15
        OPA_LOG_PTR_RADR = 0x7ff
        OPA_LOG_PTR_RADR_OFFSET = 0
        OPA_LOG_PTR_RADR_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_LOG_RDAT
        OPA_LOG_RDAT = 0x368
        OPA_LOG_RDAT_DATA = 0xffffffff
        OPA_LOG_RDAT_DATA_OFFSET = 0
        OPA_LOG_RDAT_DATA_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::OPA_PKT_ERR
        OPA_PKT_ERR = 0x36c
        OPA_PKT_ERR_CRDCNT = 0x3ff00
        OPA_PKT_ERR_CRDCNT_OFFSET = 8
        OPA_PKT_ERR_CRDCNT_RESET = 0x230
        OPA_PKT_ERR_CRED = 0x8
        OPA_PKT_ERR_CRED_OFFSET = 3
        OPA_PKT_ERR_CRED_RESET = 0x0
        OPA_PKT_ERR_LEN = 0x4
        OPA_PKT_ERR_LEN_OFFSET = 2
        OPA_PKT_ERR_LEN_RESET = 0x0
        OPA_PKT_ERR_ARB = 0x2
        OPA_PKT_ERR_ARB_OFFSET = 1
        OPA_PKT_ERR_ARB_RESET = 0x0
        OPA_PKT_ERR_CMD = 0x1
        OPA_PKT_ERR_CMD_OFFSET = 0
        OPA_PKT_ERR_CMD_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::SEG0STATS_MAXIOCTR
        SEG0STATS_MAXIOCTR = 0x3fc
        SEG0STATS_MAXIOCTR_SGS_RESET = 0x80000000
        SEG0STATS_MAXIOCTR_SGS_RESET_OFFSET = 31
        SEG0STATS_MAXIOCTR_SGS_RESET_RESET = 0x0
        SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR = 0x3ff0000
        SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_OFFSET = 16
        SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_RESET = 0x0
        SEG0STATS_MAXIOCTR_SGS_INFWRDCTR = 0x7ff
        SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_OFFSET = 0
        SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_RESET = 0x0
 
        #class SB3 : #CPI_Seg0_Pg48_to_SegIF_pg0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S1
        TAGDELAY_S1 = 0x404
        TAGDELAY_S1_RO_DAT = 0xffffffff
        TAGDELAY_S1_RO_DAT_OFFSET = 0
        TAGDELAY_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S1
        SEG_STATL_S1 = 0x408
        SEG_STATL_S1_RO_DAT = 0xffffffff
        SEG_STATL_S1_RO_DAT_OFFSET = 0
        SEG_STATL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S1
        SEG_STATU_S1 = 0x40c
        SEG_STATU_S1_RO_DAT = 0xffffffff
        SEG_STATU_S1_RO_DAT_OFFSET = 0
        SEG_STATU_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S1
        SBUS_CTL_S1 = 0x410
        SBUS_CTL_S1_RO_DAT = 0xffffffff
        SBUS_CTL_S1_RO_DAT_OFFSET = 0
        SBUS_CTL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S1
        SBUS_STAT_S1 = 0x414
        SBUS_STAT_S1_RO_DAT = 0xffffffff
        SBUS_STAT_S1_RO_DAT_OFFSET = 0
        SBUS_STAT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S1
        DMA_CSR_S1 = 0x420
        DMA_CSR_S1_RO_DAT = 0xffffffff
        DMA_CSR_S1_RO_DAT_OFFSET = 0
        DMA_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S1
        DMA_CPUL_S1 = 0x424
        DMA_CPUL_S1_RO_DAT = 0xffffffff
        DMA_CPUL_S1_RO_DAT_OFFSET = 0
        DMA_CPUL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S1
        DMA_CPUU_S1 = 0x428
        DMA_CPUU_S1_RO_DAT = 0xffffffff
        DMA_CPUU_S1_RO_DAT_OFFSET = 0
        DMA_CPUU_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S1
        STP_CSR_S1 = 0x458
        STP_CSR_S1_RO_DAT = 0xffffffff
        STP_CSR_S1_RO_DAT_OFFSET = 0
        STP_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S1
        STP_INSTR_P_S1 = 0x454
        STP_INSTR_P_S1_RO_DAT = 0xffffffff
        STP_INSTR_P_S1_RO_DAT_OFFSET = 0
        STP_INSTR_P_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S1
        JTAG_CSR_S1 = 0x460
        JTAG_CSR_S1_RO_DAT = 0xffffffff
        JTAG_CSR_S1_RO_DAT_OFFSET = 0
        JTAG_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S1
        JTAG_WR_S1 = 0x464
        JTAG_WR_S1_RO_DAT = 0xffffffff
        JTAG_WR_S1_RO_DAT_OFFSET = 0
        JTAG_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S1
        JTAG_RD0_S1 = 0x468
        JTAG_RD0_S1_RO_DAT = 0xffffffff
        JTAG_RD0_S1_RO_DAT_OFFSET = 0
        JTAG_RD0_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S1
        JTAG_RD1_S1 = 0x46c
        JTAG_RD1_S1_RO_DAT = 0xffffffff
        JTAG_RD1_S1_RO_DAT_OFFSET = 0
        JTAG_RD1_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SB3_TBDEL_S1
        SB3_TBDEL_S1 = 0x4c4
        SB3_TBDEL_S1_RO_DAT = 0xffffffff
        SB3_TBDEL_S1_RO_DAT_OFFSET = 0
        SB3_TBDEL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SB3_INT_S1
        SB3_INT_S1 = 0x4c8
        SB3_INT_S1_RO_DAT = 0xffffffff
        SB3_INT_S1_RO_DAT_OFFSET = 0
        SB3_INT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SB3_BCNT_S1
        SB3_BCNT_S1 = 0x4cc
        SB3_BCNT_S1_RO_DAT = 0xffffffff
        SB3_BCNT_S1_RO_DAT_OFFSET = 0
        SB3_BCNT_S1_RO_DAT_RESET = 0x0
 
        #class SB3 : #CPI_Seg0_Serial
        # Definitions for CPI_Seg0_Serial::I2C_CSR_S1
        I2C_CSR_S1 = 0x470
        I2C_CSR_S1_RO_DAT = 0xffffffff
        I2C_CSR_S1_RO_DAT_OFFSET = 0
        I2C_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Serial::I2C_WR_S1
        I2C_WR_S1 = 0x474
        I2C_WR_S1_RO_DAT = 0xffffffff
        I2C_WR_S1_RO_DAT_OFFSET = 0
        I2C_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Serial::I2C_RD_S1
        I2C_RD_S1 = 0x478
        I2C_RD_S1_RO_DAT = 0xffffffff
        I2C_RD_S1_RO_DAT_OFFSET = 0
        I2C_RD_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Serial::GPIO_S1
        GPIO_S1 = 0x47c
        GPIO_S1_RO_DAT = 0xffffffff
        GPIO_S1_RO_DAT_OFFSET = 0
        GPIO_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Serial::SPI_CSR_S1
        SPI_CSR_S1 = 0x480
        SPI_CSR_S1_RO_DAT = 0xffffffff
        SPI_CSR_S1_RO_DAT_OFFSET = 0
        SPI_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Serial::SPI_WR_S1
        SPI_WR_S1 = 0x484
        SPI_WR_S1_RO_DAT = 0xffffffff
        SPI_WR_S1_RO_DAT_OFFSET = 0
        SPI_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Serial::SPI_RD_S1
        SPI_RD_S1 = 0x48c
        SPI_RD_S1_RO_DAT = 0xffffffff
        SPI_RD_S1_RO_DAT_OFFSET = 0
        SPI_RD_S1_RO_DAT_RESET = 0x0
 
        #class SB3 : #CPI_Itr_Control
        # Definitions for CPI_Itr_Control::MIR_MSKL_S1
        MIR_MSKL_S1 = 0x500
        MIR_MSKL_S1_DAT = 0xffffffff
        MIR_MSKL_S1_DAT_OFFSET = 0
        MIR_MSKL_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::MIR_MSKU_S1
        MIR_MSKU_S1 = 0x504
        MIR_MSKU_S1_DAT = 0xffffff
        MIR_MSKU_S1_DAT_OFFSET = 0
        MIR_MSKU_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_POLL_S1
        ITR_POLL_S1 = 0x508
        ITR_POLL_S1_DAT = 0xffffffff
        ITR_POLL_S1_DAT_OFFSET = 0
        ITR_POLL_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_POLU_S1
        ITR_POLU_S1 = 0x50c
        ITR_POLU_S1_DAT = 0xffffff
        ITR_POLU_S1_DAT_OFFSET = 0
        ITR_POLU_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_EDGL_S1
        ITR_EDGL_S1 = 0x510
        ITR_EDGL_S1_DAT = 0xffffffff
        ITR_EDGL_S1_DAT_OFFSET = 0
        ITR_EDGL_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_EDGU_S1
        ITR_EDGU_S1 = 0x514
        ITR_EDGU_S1_DAT = 0xffffff
        ITR_EDGU_S1_DAT_OFFSET = 0
        ITR_EDGU_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_ENAL_S1
        ITR_ENAL_S1 = 0x518
        ITR_ENAL_S1_DAT = 0xffffffff
        ITR_ENAL_S1_DAT_OFFSET = 0
        ITR_ENAL_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_ENAU_S1
        ITR_ENAU_S1 = 0x51c
        ITR_ENAU_S1_DAT = 0x1ffffff
        ITR_ENAU_S1_DAT_OFFSET = 0
        ITR_ENAU_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_MODL_S1
        ITR_MODL_S1 = 0x520
        ITR_MODL_S1_DAT = 0xffffffff
        ITR_MODL_S1_DAT_OFFSET = 0
        ITR_MODL_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_MODU_S1
        ITR_MODU_S1 = 0x524
        ITR_MODU_S1_DAT = 0xffffff
        ITR_MODU_S1_DAT_OFFSET = 0
        ITR_MODU_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CAUSL_S1
        ITR_CAUSL_S1 = 0x528
        ITR_CAUSL_S1_DAT = 0xffffffff
        ITR_CAUSL_S1_DAT_OFFSET = 0
        ITR_CAUSL_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CAUSU_S1
        ITR_CAUSU_S1 = 0x52c
        ITR_CAUSU_S1_DAT = 0xffffff
        ITR_CAUSU_S1_DAT_OFFSET = 0
        ITR_CAUSU_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CFALL_S1
        ITR_CFALL_S1 = 0x530
        ITR_CFALL_S1_DAT = 0xffffffff
        ITR_CFALL_S1_DAT_OFFSET = 0
        ITR_CFALL_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CFALU_S1
        ITR_CFALU_S1 = 0x534
        ITR_CFALU_S1_DAT = 0xffffff
        ITR_CFALU_S1_DAT_OFFSET = 0
        ITR_CFALU_S1_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::MIR_ACCL_S1
        MIR_ACCL_S1 = 0x538
        MIR_ACCL_S1_DAT = 0xffffffff
        MIR_ACCL_S1_DAT_OFFSET = 0
        # Definitions for CPI_Itr_Control::MIR_ACCU_S1
        MIR_ACCU_S1 = 0x53c
        MIR_ACCU_S1_DAT = 0x1ffffff
        MIR_ACCU_S1_DAT_OFFSET = 0
        # Definitions for CPI_Itr_Control::MIR_CTR_S1
        MIR_CTR_S1 = 0x540
        MIR_CTR_S1_DAT = 0xffff
        MIR_CTR_S1_DAT_OFFSET = 0
        MIR_CTR_S1_DAT_RESET = 0x0
 
        #class SB3 : #CPI_Dbg_Segment
        # Definitions for CPI_Dbg_Segment::SLG_MEM_S1
        SLG_MEM_S1 = 0x708
        SLG_MEM_S1_DATA = 0xffffffff
        SLG_MEM_S1_DATA_OFFSET = 0
        SLG_MEM_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLG_MEM_P_S1
        SLG_MEM_P_S1 = 0x70c
        SLG_MEM_P_S1_WADR_WE = 0x80000000
        SLG_MEM_P_S1_WADR_WE_OFFSET = 31
        SLG_MEM_P_S1_WADR_WE_RESET = 0x0
        SLG_MEM_P_S1_WADR = 0x1ff0000
        SLG_MEM_P_S1_WADR_OFFSET = 16
        SLG_MEM_P_S1_WADR_RESET = 0x0
        SLG_MEM_P_S1_RADR_WE = 0x8000
        SLG_MEM_P_S1_RADR_WE_OFFSET = 15
        SLG_MEM_P_S1_RADR_WE_RESET = 0x0
        SLG_MEM_P_S1_RADR = 0x3ff
        SLG_MEM_P_S1_RADR_OFFSET = 0
        SLG_MEM_P_S1_RADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLG_CSR_S1
        SLG_CSR_S1 = 0x710
        SLG_CSR_S1_TRG = 0x80000000
        SLG_CSR_S1_TRG_OFFSET = 31
        SLG_CSR_S1_TRG_RESET = 0x0
        SLG_CSR_S1_TRGAD = 0x40000000
        SLG_CSR_S1_TRGAD_OFFSET = 30
        SLG_CSR_S1_TRGAD_RESET = 0x0
        SLG_CSR_S1_TRGRD = 0x20000000
        SLG_CSR_S1_TRGRD_OFFSET = 29
        SLG_CSR_S1_TRGRD_RESET = 0x0
        SLG_CSR_S1_TRGWR = 0x10000000
        SLG_CSR_S1_TRGWR_OFFSET = 28
        SLG_CSR_S1_TRGWR_RESET = 0x0
        SLG_CSR_S1_TRG_EN_WE = 0x4000000
        SLG_CSR_S1_TRG_EN_WE_OFFSET = 26
        SLG_CSR_S1_TRG_EN_WE_RESET = 0x0
        SLG_CSR_S1_RDT_EN = 0x2000000
        SLG_CSR_S1_RDT_EN_OFFSET = 25
        SLG_CSR_S1_RDT_EN_RESET = 0x0
        SLG_CSR_S1_WRT_EN = 0x1000000
        SLG_CSR_S1_WRT_EN_OFFSET = 24
        SLG_CSR_S1_WRT_EN_RESET = 0x0
        SLG_CSR_S1_HDRFLT_WE = 0x80000
        SLG_CSR_S1_HDRFLT_WE_OFFSET = 19
        SLG_CSR_S1_HDRFLT_WE_RESET = 0x0
        SLG_CSR_S1_HDRFLT = 0x40000
        SLG_CSR_S1_HDRFLT_OFFSET = 18
        SLG_CSR_S1_HDRFLT_RESET = 0x0
        SLG_CSR_S1_CP_SZ_WE = 0x20000
        SLG_CSR_S1_CP_SZ_WE_OFFSET = 17
        SLG_CSR_S1_CP_SZ_WE_RESET = 0x0
        SLG_CSR_S1_CP_SZ = 0x3fe0
        SLG_CSR_S1_CP_SZ_OFFSET = 5
        SLG_CSR_S1_CP_SZ_RESET = 0x0
        SLG_CSR_S1_TRIG_WE = 0x10
        SLG_CSR_S1_TRIG_WE_OFFSET = 4
        SLG_CSR_S1_TRIG_WE_RESET = 0x0
        SLG_CSR_S1_GBL = 0x8
        SLG_CSR_S1_GBL_OFFSET = 3
        SLG_CSR_S1_GBL_RESET = 0x0
        SLG_CSR_S1_SEL = 0x4
        SLG_CSR_S1_SEL_OFFSET = 2
        SLG_CSR_S1_SEL_RESET = 0x0
        SLG_CSR_S1_EN_WE = 0x2
        SLG_CSR_S1_EN_WE_OFFSET = 1
        SLG_CSR_S1_EN_WE_RESET = 0x0
        SLG_CSR_S1_EN = 0x1
        SLG_CSR_S1_EN_OFFSET = 0
        SLG_CSR_S1_EN_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S1
        SLG_HLDOFF_S1 = 0x714
        SLG_HLDOFF_S1_TCNT = 0xffff0000
        SLG_HLDOFF_S1_TCNT_OFFSET = 16
        SLG_HLDOFF_S1_TCNT_RESET = 0x0
        SLG_HLDOFF_S1_TVAL = 0xffff
        SLG_HLDOFF_S1_TVAL_OFFSET = 0
        SLG_HLDOFF_S1_TVAL_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLG_TADR_S1
        SLG_TADR_S1 = 0x718
        SLG_TADR_S1_RSRC = 0xffe000
        SLG_TADR_S1_RSRC_OFFSET = 13
        SLG_TADR_S1_RSRC_RESET = 0x0
        SLG_TADR_S1_FUNC = 0x1fff
        SLG_TADR_S1_FUNC_OFFSET = 0
        SLG_TADR_S1_FUNC_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLG_AMSK_S1
        SLG_AMSK_S1 = 0x71c
        SLG_AMSK_S1_RSRC = 0xffe000
        SLG_AMSK_S1_RSRC_OFFSET = 13
        SLG_AMSK_S1_RSRC_RESET = 0x0
        SLG_AMSK_S1_FUNC = 0x1fff
        SLG_AMSK_S1_FUNC_OFFSET = 0
        SLG_AMSK_S1_FUNC_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLG_DTRG_S1
        SLG_DTRG_S1 = 0x720
        SLG_DTRG_S1_DATA = 0xffffffff
        SLG_DTRG_S1_DATA_OFFSET = 0
        SLG_DTRG_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLG_DMSK_S1
        SLG_DMSK_S1 = 0x724
        SLG_DMSK_S1_MASK = 0xffffffff
        SLG_DMSK_S1_MASK_OFFSET = 0
        SLG_DMSK_S1_MASK_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_MAXIO_S1
        SST_MAXIO_S1 = 0x740
        SST_MAXIO_S1_RST = 0x80000000
        SST_MAXIO_S1_RST_OFFSET = 31
        SST_MAXIO_S1_RST_RESET = 0x0
        SST_MAXIO_S1_RDACNT = 0x3ff0000
        SST_MAXIO_S1_RDACNT_OFFSET = 16
        SST_MAXIO_S1_RDACNT_RESET = 0x0
        SST_MAXIO_S1_INFCNT = 0x7ff
        SST_MAXIO_S1_INFCNT_OFFSET = 0
        SST_MAXIO_S1_INFCNT_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_MAXQ_S1
        SST_MAXQ_S1 = 0x744
        SST_MAXQ_S1_HTIM = 0x7f0000
        SST_MAXQ_S1_HTIM_OFFSET = 16
        SST_MAXQ_S1_HTIM_RESET = 0x0
        SST_MAXQ_S1_WCNT = 0x3ff
        SST_MAXQ_S1_WCNT_OFFSET = 0
        SST_MAXQ_S1_WCNT_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_QCPU_S1
        SST_QCPU_S1 = 0x750
        SST_QCPU_S1_OVF = 0x100000
        SST_QCPU_S1_OVF_OFFSET = 20
        SST_QCPU_S1_OVF_RESET = 0x0
        SST_QCPU_S1_CTR = 0xfffff
        SST_QCPU_S1_CTR_OFFSET = 0
        SST_QCPU_S1_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_QSTP_S1
        SST_QSTP_S1 = 0x758
        SST_QSTP_S1_OVF = 0x100000
        SST_QSTP_S1_OVF_OFFSET = 20
        SST_QSTP_S1_OVF_RESET = 0x0
        SST_QSTP_S1_CTR = 0xfffff
        SST_QSTP_S1_CTR_OFFSET = 0
        SST_QSTP_S1_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_QDMA_S1
        SST_QDMA_S1 = 0x75c
        SST_QDMA_S1_OVF = 0x100000
        SST_QDMA_S1_OVF_OFFSET = 20
        SST_QDMA_S1_OVF_RESET = 0x0
        SST_QDMA_S1_CTR = 0xfffff
        SST_QDMA_S1_CTR_OFFSET = 0
        SST_QDMA_S1_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_DCPU_S1
        SST_DCPU_S1 = 0x760
        SST_DCPU_S1_OVF = 0x100000
        SST_DCPU_S1_OVF_OFFSET = 20
        SST_DCPU_S1_OVF_RESET = 0x0
        SST_DCPU_S1_CTR = 0xfffff
        SST_DCPU_S1_CTR_OFFSET = 0
        SST_DCPU_S1_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_DDMA_S1
        SST_DDMA_S1 = 0x76c
        SST_DDMA_S1_OVF = 0x100000
        SST_DDMA_S1_OVF_OFFSET = 20
        SST_DDMA_S1_OVF_RESET = 0x0
        SST_DDMA_S1_QCTR = 0xfffff
        SST_DDMA_S1_QCTR_OFFSET = 0
        SST_DDMA_S1_QCTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_INF_S1
        DBG_INF_S1 = 0x780
        DBG_INF_S1_DATA = 0xffffffff
        DBG_INF_S1_DATA_OFFSET = 0
        DBG_INF_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_INF_P_S1
        DBG_INF_P_S1 = 0x784
        DBG_INF_P_S1_ADR = 0x3ff
        DBG_INF_P_S1_ADR_OFFSET = 0
        DBG_INF_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_CMQ_S1
        DBG_CMQ_S1 = 0x788
        DBG_CMQ_S1_DATA = 0xffffffff
        DBG_CMQ_S1_DATA_OFFSET = 0
        DBG_CMQ_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S1
        DBG_CMQ_P_S1 = 0x78c
        DBG_CMQ_P_S1_ADR = 0x3ff
        DBG_CMQ_P_S1_ADR_OFFSET = 0
        DBG_CMQ_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_RDA_S1
        DBG_RDA_S1 = 0x790
        DBG_RDA_S1_DATA = 0xffffffff
        DBG_RDA_S1_DATA_OFFSET = 0
        DBG_RDA_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_RDA_P_S1
        DBG_RDA_P_S1 = 0x794
        DBG_RDA_P_S1_ADR = 0x3ff
        DBG_RDA_P_S1_ADR_OFFSET = 0
        DBG_RDA_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DSQ_S1
        DBG_DSQ_S1 = 0x7a0
        DBG_DSQ_S1_DATA = 0xffffffff
        DBG_DSQ_S1_DATA_OFFSET = 0
        DBG_DSQ_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S1
        DBG_DSQ_P_S1 = 0x7a4
        DBG_DSQ_P_S1_ADR = 0xff
        DBG_DSQ_P_S1_ADR_OFFSET = 0
        DBG_DSQ_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_STP_S1
        DBG_STP_S1 = 0x798
        DBG_STP_S1_DATA = 0xffffffff
        DBG_STP_S1_DATA_OFFSET = 0
        DBG_STP_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_STP_P_S1
        DBG_STP_P_S1 = 0x79c
        DBG_STP_P_S1_ADR = 0x1ff
        DBG_STP_P_S1_ADR_OFFSET = 0
        DBG_STP_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DTA_S1
        DBG_DTA_S1 = 0x7a8
        DBG_DTA_S1_DATA = 0xffffffff
        DBG_DTA_S1_DATA_OFFSET = 0
        DBG_DTA_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DTA_P_S1
        DBG_DTA_P_S1 = 0x7ac
        DBG_DTA_P_S1_ADR = 0x3ff
        DBG_DTA_P_S1_ADR_OFFSET = 0
        DBG_DTA_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DCPL_S1
        DBG_DCPL_S1 = 0x7b0
        DBG_DCPL_S1_DATA = 0xffffffff
        DBG_DCPL_S1_DATA_OFFSET = 0
        DBG_DCPL_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S1
        DBG_DCPL_P_S1 = 0x7b4
        DBG_DCPL_P_S1_ADR = 0x1fff
        DBG_DCPL_P_S1_ADR_OFFSET = 0
        DBG_DCPL_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DMRX_S1
        DBG_DMRX_S1 = 0x7b8
        DBG_DMRX_S1_DATA = 0xffffffff
        DBG_DMRX_S1_DATA_OFFSET = 0
        DBG_DMRX_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S1
        DBG_DMRX_P_S1 = 0x7bc
        DBG_DMRX_P_S1_ADR = 0x3ff
        DBG_DMRX_P_S1_ADR_OFFSET = 0
        DBG_DMRX_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_ICDC_S1
        DBG_ICDC_S1 = 0x7c0
        DBG_ICDC_S1_DATA = 0xffffffff
        DBG_ICDC_S1_DATA_OFFSET = 0
        DBG_ICDC_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S1
        DBG_ICDC_P_S1 = 0x7c4
        DBG_ICDC_P_S1_ADR = 0x1ff
        DBG_ICDC_P_S1_ADR_OFFSET = 0
        DBG_ICDC_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_ISDC_S1
        DBG_ISDC_S1 = 0x7c8
        DBG_ISDC_S1_DATA = 0xffffffff
        DBG_ISDC_S1_DATA_OFFSET = 0
        DBG_ISDC_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S1
        DBG_ISDC_P_S1 = 0x7cc
        DBG_ISDC_P_S1_ADR = 0x1ff
        DBG_ISDC_P_S1_ADR_OFFSET = 0
        DBG_ISDC_P_S1_ADR_RESET = 0x0
class SEG1 :
    class SB3 : #CPI_SegIF_Page0
        # Definitions for CPI_SegIF_Page0::SEG_DIAG
        SEG_DIAG = 0x0
        SEG_DIAG_B3 = 0xff000000
        SEG_DIAG_B3_OFFSET = 24
        SEG_DIAG_B3_RESET = 0x0
        SEG_DIAG_B2 = 0xff0000
        SEG_DIAG_B2_OFFSET = 16
        SEG_DIAG_B2_RESET = 0x0
        SEG_DIAG_B1 = 0xff00
        SEG_DIAG_B1_OFFSET = 8
        SEG_DIAG_B1_RESET = 0x0
        SEG_DIAG_N1 = 0xf0
        SEG_DIAG_N1_OFFSET = 4
        SEG_DIAG_N1_RESET = 0x0
        SEG_DIAG_N0 = 0xf
        SEG_DIAG_N0_OFFSET = 0
        SEG_DIAG_N0_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::TAGDELAY
        TAGDELAY = 0x4
        TAGDELAY_TAG = 0xff000000
        TAGDELAY_TAG_OFFSET = 24
        TAGDELAY_TAG_RESET = 0x0
        TAGDELAY_DLY = 0xffffff
        TAGDELAY_DLY_OFFSET = 0
        TAGDELAY_DLY_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::SEG_STATL
        SEG_STATL = 0x8
        SEG_STATL_PBITS = 0xffff0000
        SEG_STATL_PBITS_OFFSET = 16
        SEG_STATL_PBITS_RESET = 0x0
        SEG_STATL_STL_STP = 0x8000
        SEG_STATL_STL_STP_OFFSET = 15
        SEG_STATL_STL_STP_RESET = 0x0
        SEG_STATL_STL_DSQ = 0x4000
        SEG_STATL_STL_DSQ_OFFSET = 14
        SEG_STATL_STL_DSQ_RESET = 0x0
        SEG_STATL_DMA_ERR = 0x2000
        SEG_STATL_DMA_ERR_OFFSET = 13
        SEG_STATL_DMA_ERR_RESET = 0x0
        SEG_STATL_DMA_BUSY = 0x1000
        SEG_STATL_DMA_BUSY_OFFSET = 12
        SEG_STATL_DMA_BUSY_RESET = 0x0
        SEG_STATL_STP_ERR = 0x800
        SEG_STATL_STP_ERR_OFFSET = 11
        SEG_STATL_STP_ERR_RESET = 0x0
        SEG_STATL_STP_BUSY = 0x400
        SEG_STATL_STP_BUSY_OFFSET = 10
        SEG_STATL_STP_BUSY_RESET = 0x0
        SEG_STATL_SEG_ERR = 0x200
        SEG_STATL_SEG_ERR_OFFSET = 9
        SEG_STATL_SEG_ERR_RESET = 0x0
        SEG_STATL_SGB_OFF = 0x100
        SEG_STATL_SGB_OFF_OFFSET = 8
        SEG_STATL_SGB_OFF_RESET = 0x0
        SEG_STATL_SSBI_INT = 0x10
        SEG_STATL_SSBI_INT_OFFSET = 4
        SEG_STATL_SSBI_INT_RESET = 0x0
        SEG_STATL_DSQ_ERR = 0x8
        SEG_STATL_DSQ_ERR_OFFSET = 3
        SEG_STATL_DSQ_ERR_RESET = 0x0
        SEG_STATL_DSQ_BUSY = 0x4
        SEG_STATL_DSQ_BUSY_OFFSET = 2
        SEG_STATL_DSQ_BUSY_RESET = 0x0
        SEG_STATL_MF_DATA = 0x2
        SEG_STATL_MF_DATA_OFFSET = 1
        SEG_STATL_MF_DATA_RESET = 0x0
        SEG_STATL_DAC_NZ = 0x1
        SEG_STATL_DAC_NZ_OFFSET = 0
        SEG_STATL_DAC_NZ_RESET = 0x1
        # Definitions for CPI_SegIF_Page0::SEG_STATU
        SEG_STATU = 0xc
        SEG_STATU_TAG = 0xff000000
        SEG_STATU_TAG_OFFSET = 24
        SEG_STATU_TAG_RESET = 0x0
        SEG_STATU_PBITS = 0xffffff
        SEG_STATU_PBITS_OFFSET = 0
        SEG_STATU_PBITS_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::SBUS_CTL
        SBUS_CTL = 0x10
        SBUS_CTL_RST = 0x80000000
        SBUS_CTL_RST_OFFSET = 31
        SBUS_CTL_RST_RESET = 0x0
        SBUS_CTL_ST_DSQ_WE = 0x8000
        SBUS_CTL_ST_DSQ_WE_OFFSET = 15
        SBUS_CTL_ST_DSQ_WE_RESET = 0x0
        SBUS_CTL_ST_DSQ = 0x4000
        SBUS_CTL_ST_DSQ_OFFSET = 14
        SBUS_CTL_ST_DSQ_RESET = 0x0
        SBUS_CTL_ST_STP_WE = 0x2000
        SBUS_CTL_ST_STP_WE_OFFSET = 13
        SBUS_CTL_ST_STP_WE_RESET = 0x0
        SBUS_CTL_ST_STP = 0x1000
        SBUS_CTL_ST_STP_OFFSET = 12
        SBUS_CTL_ST_STP_RESET = 0x0
        SBUS_CTL_TMO_WE = 0x80
        SBUS_CTL_TMO_WE_OFFSET = 7
        SBUS_CTL_TMO_WE_RESET = 0x0
        SBUS_CTL_TMO = 0x7f
        SBUS_CTL_TMO_OFFSET = 0
        SBUS_CTL_TMO_RESET = 0xa
        # Definitions for CPI_SegIF_Page0::SBUS_STAT
        SBUS_STAT = 0x14
        SBUS_STAT_CMQ_ST = 0xf0000
        SBUS_STAT_CMQ_ST_OFFSET = 16
        SBUS_STAT_CMQ_ST_RESET = 0x0
        SBUS_STAT_RD_TO = 0x40
        SBUS_STAT_RD_TO_OFFSET = 6
        SBUS_STAT_RD_TO_RESET = 0x0
        SBUS_STAT_SB_ERR = 0x20
        SBUS_STAT_SB_ERR_OFFSET = 5
        SBUS_STAT_SB_ERR_RESET = 0x0
        SBUS_STAT_SB_HLD = 0x10
        SBUS_STAT_SB_HLD_OFFSET = 4
        SBUS_STAT_SB_HLD_RESET = 0x0
        SBUS_STAT_P0_TO = 0x8
        SBUS_STAT_P0_TO_OFFSET = 3
        SBUS_STAT_P0_TO_RESET = 0x0
        SBUS_STAT_SB_TO = 0x4
        SBUS_STAT_SB_TO_OFFSET = 2
        SBUS_STAT_SB_TO_RESET = 0x0
        SBUS_STAT_LFSR_ERR = 0x2
        SBUS_STAT_LFSR_ERR_OFFSET = 1
        SBUS_STAT_LFSR_ERR_RESET = 0x0
        SBUS_STAT_SB_OFF = 0x1
        SBUS_STAT_SB_OFF_OFFSET = 0
        SBUS_STAT_SB_OFF_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::SEG_LFSR
        SEG_LFSR = 0x18
        SEG_LFSR_SEED = 0xffffffff
        SEG_LFSR_SEED_OFFSET = 0
        SEG_LFSR_SEED_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::SEG_LFSRU
        SEG_LFSRU = 0x1c
        SEG_LFSRU_SEED = 0xffffffff
        SEG_LFSRU_SEED_OFFSET = 0
        SEG_LFSRU_SEED_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DMA_CSR
        DMA_CSR = 0x20
        DMA_CSR_DT_P = 0x7fc00000
        DMA_CSR_DT_P_OFFSET = 22
        DMA_CSR_DT_P_RESET = 0x0
        DMA_CSR_MRX_ERR = 0x200000
        DMA_CSR_MRX_ERR_OFFSET = 21
        DMA_CSR_MRX_ERR_RESET = 0x0
        DMA_CSR_RDR_ERR = 0x100000
        DMA_CSR_RDR_ERR_OFFSET = 20
        DMA_CSR_RDR_ERR_RESET = 0x0
        DMA_CSR_SPF_ERR = 0x80000
        DMA_CSR_SPF_ERR_OFFSET = 19
        DMA_CSR_SPF_ERR_RESET = 0x0
        DMA_CSR_CPL_ERR = 0x40000
        DMA_CSR_CPL_ERR_OFFSET = 18
        DMA_CSR_CPL_ERR_RESET = 0x0
        DMA_CSR_SEQ_ERR = 0x20000
        DMA_CSR_SEQ_ERR_OFFSET = 17
        DMA_CSR_SEQ_ERR_RESET = 0x0
        DMA_CSR_BSY = 0x10000
        DMA_CSR_BSY_OFFSET = 16
        DMA_CSR_BSY_RESET = 0x0
        DMA_CSR_EN_WE = 0x2000
        DMA_CSR_EN_WE_OFFSET = 13
        DMA_CSR_EN_WE_RESET = 0x0
        DMA_CSR_EN = 0x1000
        DMA_CSR_EN_OFFSET = 12
        DMA_CSR_EN_RESET = 0x0
        DMA_CSR_SZ_WE = 0x200
        DMA_CSR_SZ_WE_OFFSET = 9
        DMA_CSR_SZ_WE_RESET = 0x0
        DMA_CSR_SZ = 0x1ff
        DMA_CSR_SZ_OFFSET = 0
        DMA_CSR_SZ_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DMA_CPUL
        DMA_CPUL = 0x24
        DMA_CPUL_ADR = 0xfffffffc
        DMA_CPUL_ADR_OFFSET = 2
        DMA_CPUL_ADR_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DMA_CPUU
        DMA_CPUU = 0x28
        DMA_CPUU_ADR = 0xffffffff
        DMA_CPUU_ADR_OFFSET = 0
        DMA_CPUU_ADR_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::STP_CSR
        STP_CSR = 0x58
        STP_CSR_CPOS = 0xff0000
        STP_CSR_CPOS_OFFSET = 16
        STP_CSR_CPOS_RESET = 0x0
        STP_CSR_BSY = 0x8000
        STP_CSR_BSY_OFFSET = 15
        STP_CSR_BSY_RESET = 0x0
        STP_CSR_RD_ERR = 0x4000
        STP_CSR_RD_ERR_OFFSET = 14
        STP_CSR_RD_ERR_RESET = 0x0
        STP_CSR_P0_ERR = 0x2000
        STP_CSR_P0_ERR_OFFSET = 13
        STP_CSR_P0_ERR_RESET = 0x0
        STP_CSR_SQ_ERR = 0x1000
        STP_CSR_SQ_ERR_OFFSET = 12
        STP_CSR_SQ_ERR_RESET = 0x0
        STP_CSR_EN_WE = 0x800
        STP_CSR_EN_WE_OFFSET = 11
        STP_CSR_EN_WE_RESET = 0x0
        STP_CSR_EN = 0x400
        STP_CSR_EN_OFFSET = 10
        STP_CSR_EN_RESET = 0x0
        STP_CSR_TSZ_WE = 0x100
        STP_CSR_TSZ_WE_OFFSET = 8
        STP_CSR_TSZ_WE_RESET = 0x0
        STP_CSR_TSZ = 0xff
        STP_CSR_TSZ_OFFSET = 0
        STP_CSR_TSZ_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::STP_INSTR
        STP_INSTR = 0x50
        STP_INSTR_DAT = 0xffffffff
        STP_INSTR_DAT_OFFSET = 0
        STP_INSTR_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::STP_INSTR_P
        STP_INSTR_P = 0x54
        STP_INSTR_P_ADR = 0x1ff
        STP_INSTR_P_ADR_OFFSET = 0
        STP_INSTR_P_ADR_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::JTAG_CSR
        JTAG_CSR = 0x60
        JTAG_CSR_BUSY = 0x80000000
        JTAG_CSR_BUSY_OFFSET = 31
        JTAG_CSR_BUSY_RESET = 0x0
        JTAG_CSR_SM = 0x7000000
        JTAG_CSR_SM_OFFSET = 24
        JTAG_CSR_SM_RESET = 0x0
        JTAG_CSR_RD1_ERR = 0x40000
        JTAG_CSR_RD1_ERR_OFFSET = 18
        JTAG_CSR_RD1_ERR_RESET = 0x0
        JTAG_CSR_RD0_ERR = 0x20000
        JTAG_CSR_RD0_ERR_OFFSET = 17
        JTAG_CSR_RD0_ERR_RESET = 0x0
        JTAG_CSR_WR_ERR = 0x10000
        JTAG_CSR_WR_ERR_OFFSET = 16
        JTAG_CSR_WR_ERR_RESET = 0x0
        JTAG_CSR_GLBL_WE = 0x200
        JTAG_CSR_GLBL_WE_OFFSET = 9
        JTAG_CSR_GLBL_WE_RESET = 0x0
        JTAG_CSR_GLBL_OE1 = 0x100
        JTAG_CSR_GLBL_OE1_OFFSET = 8
        JTAG_CSR_GLBL_OE1_RESET = 0x0
        JTAG_CSR_GLBL_OE0 = 0x80
        JTAG_CSR_GLBL_OE0_OFFSET = 7
        JTAG_CSR_GLBL_OE0_RESET = 0x0
        JTAG_CSR_PORT_WE = 0x40
        JTAG_CSR_PORT_WE_OFFSET = 6
        JTAG_CSR_PORT_WE_RESET = 0x0
        JTAG_CSR_PORT1_EN = 0x20
        JTAG_CSR_PORT1_EN_OFFSET = 5
        JTAG_CSR_PORT1_EN_RESET = 0x0
        JTAG_CSR_PORT0_EN = 0x10
        JTAG_CSR_PORT0_EN_OFFSET = 4
        JTAG_CSR_PORT0_EN_RESET = 0x0
        JTAG_CSR_SPEED_WE = 0x4
        JTAG_CSR_SPEED_WE_OFFSET = 2
        JTAG_CSR_SPEED_WE_RESET = 0x0
        JTAG_CSR_SPEED = 0x3
        JTAG_CSR_SPEED_OFFSET = 0
        JTAG_CSR_SPEED_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::JTAG_WR
        JTAG_WR = 0x64
        JTAG_WR_SHFT_CNT = 0x70000
        JTAG_WR_SHFT_CNT_OFFSET = 16
        JTAG_WR_SHFT_CNT_RESET = 0x0
        JTAG_WR_TMS = 0xff00
        JTAG_WR_TMS_OFFSET = 8
        JTAG_WR_TMS_RESET = 0x0
        JTAG_WR_TDI = 0xff
        JTAG_WR_TDI_OFFSET = 0
        JTAG_WR_TDI_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::JTAG_RD0
        JTAG_RD0 = 0x68
        JTAG_RD0_DAT = 0xffffffff
        JTAG_RD0_DAT_OFFSET = 0
        JTAG_RD0_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::JTAG_RD1
        JTAG_RD1 = 0x6c
        JTAG_RD1_DAT = 0xffffffff
        JTAG_RD1_DAT_OFFSET = 0
        JTAG_RD1_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::SB3_TBDEL
        SB3_TBDEL = 0xc4
        SB3_TBDEL_DAT = 0xff
        SB3_TBDEL_DAT_OFFSET = 0
        SB3_TBDEL_DAT_RESET = 0x4
        # Definitions for CPI_SegIF_Page0::SB3_INT
        SB3_INT = 0xc8
        SB3_INT_VAL = 0x1
        SB3_INT_VAL_OFFSET = 0
        SB3_INT_VAL_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::SB3_BCNT
        SB3_BCNT = 0xcc
        SB3_BCNT_ON_WE = 0x80000000
        SB3_BCNT_ON_WE_OFFSET = 31
        SB3_BCNT_ON = 0x40000000
        SB3_BCNT_ON_OFFSET = 30
        SB3_BCNT_ON_RESET = 0x0
        SB3_BCNT_ERR_BCNTL = 0x20000000
        SB3_BCNT_ERR_BCNTL_OFFSET = 29
        SB3_BCNT_ERR_BCNTL_RESET = 0x0
        SB3_BCNT_ERR_BCNTH = 0x10000000
        SB3_BCNT_ERR_BCNTH_OFFSET = 28
        SB3_BCNT_ERR_BCNTH_RESET = 0x0
        SB3_BCNT_ERR_HCNTL = 0x8000000
        SB3_BCNT_ERR_HCNTL_OFFSET = 27
        SB3_BCNT_ERR_HCNTL_RESET = 0x0
        SB3_BCNT_ERR_HCNTH = 0x4000000
        SB3_BCNT_ERR_HCNTH_OFFSET = 26
        SB3_BCNT_ERR_HCNTH_RESET = 0x0
        SB3_BCNT_DAT_WE = 0x1000000
        SB3_BCNT_DAT_WE_OFFSET = 24
        SB3_BCNT_DAT = 0xffffff
        SB3_BCNT_DAT_OFFSET = 0
        SB3_BCNT_DAT_RESET = 0x800
 
        #class SB3 : #CPI_SegIF_Serial
        # Definitions for CPI_SegIF_Serial::I2C_CSR
        I2C_CSR = 0x70
        I2C_CSR_BUSY = 0x80000000
        I2C_CSR_BUSY_OFFSET = 31
        I2C_CSR_BUSY_RESET = 0x0
        I2C_CSR_ACT_IDLE = 0x40000000
        I2C_CSR_ACT_IDLE_OFFSET = 30
        I2C_CSR_ACT_IDLE_RESET = 0x0
        I2C_CSR_SM = 0xf000000
        I2C_CSR_SM_OFFSET = 24
        I2C_CSR_SM_RESET = 0x0
        I2C_CSR_RD_PTR = 0xc00000
        I2C_CSR_RD_PTR_OFFSET = 22
        I2C_CSR_RD_PTR_RESET = 0x0
        I2C_CSR_COL_ERR = 0x200000
        I2C_CSR_COL_ERR_OFFSET = 21
        I2C_CSR_COL_ERR_RESET = 0x0
        I2C_CSR_NAK_ERR = 0x100000
        I2C_CSR_NAK_ERR_OFFSET = 20
        I2C_CSR_NAK_ERR_RESET = 0x0
        I2C_CSR_NSI_ERR = 0x80000
        I2C_CSR_NSI_ERR_OFFSET = 19
        I2C_CSR_NSI_ERR_RESET = 0x0
        I2C_CSR_RD_ERR = 0x40000
        I2C_CSR_RD_ERR_OFFSET = 18
        I2C_CSR_RD_ERR_RESET = 0x0
        I2C_CSR_WR_ERR = 0x10000
        I2C_CSR_WR_ERR_OFFSET = 16
        I2C_CSR_WR_ERR_RESET = 0x0
        I2C_CSR_SDA_DLY_WE = 0x400
        I2C_CSR_SDA_DLY_WE_OFFSET = 10
        I2C_CSR_SDA_DLY_WE_RESET = 0x0
        I2C_CSR_SDA_DLY = 0x300
        I2C_CSR_SDA_DLY_OFFSET = 8
        I2C_CSR_SDA_DLY_RESET = 0x0
        I2C_CSR_RST = 0x80
        I2C_CSR_RST_OFFSET = 7
        I2C_CSR_RST_RESET = 0x0
        I2C_CSR_PORT_WE = 0x40
        I2C_CSR_PORT_WE_OFFSET = 6
        I2C_CSR_PORT_WE_RESET = 0x0
        I2C_CSR_PORT = 0x30
        I2C_CSR_PORT_OFFSET = 4
        I2C_CSR_PORT_RESET = 0x0
        I2C_CSR_SPEED_WE = 0x4
        I2C_CSR_SPEED_WE_OFFSET = 2
        I2C_CSR_SPEED_WE_RESET = 0x0
        I2C_CSR_SPEED = 0x3
        I2C_CSR_SPEED_OFFSET = 0
        I2C_CSR_SPEED_RESET = 0x0
        # Definitions for CPI_SegIF_Serial::I2C_WR
        I2C_WR = 0x74
        I2C_WR_RD_RST = 0x20000000
        I2C_WR_RD_RST_OFFSET = 29
        I2C_WR_RD_RST_RESET = 0x0
        I2C_WR_START = 0x10000000
        I2C_WR_START_OFFSET = 28
        I2C_WR_START_RESET = 0x0
        I2C_WR_STOP = 0x8000000
        I2C_WR_STOP_OFFSET = 27
        I2C_WR_STOP_RESET = 0x0
        I2C_WR_MODE = 0x4000000
        I2C_WR_MODE_OFFSET = 26
        I2C_WR_MODE_RESET = 0x0
        I2C_WR_SHFT_CNT = 0x3000000
        I2C_WR_SHFT_CNT_OFFSET = 24
        I2C_WR_SHFT_CNT_RESET = 0x0
        I2C_WR_BYTE2 = 0xff0000
        I2C_WR_BYTE2_OFFSET = 16
        I2C_WR_BYTE2_RESET = 0x0
        I2C_WR_BYTE1 = 0xff00
        I2C_WR_BYTE1_OFFSET = 8
        I2C_WR_BYTE1_RESET = 0x0
        I2C_WR_BYTE0 = 0xff
        I2C_WR_BYTE0_OFFSET = 0
        I2C_WR_BYTE0_RESET = 0x0
        # Definitions for CPI_SegIF_Serial::I2C_RD
        I2C_RD = 0x78
        I2C_RD_DAT = 0xffffffff
        I2C_RD_DAT_OFFSET = 0
        I2C_RD_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Serial::GPIO
        GPIO = 0x7c
        GPIO_GPIO8_RDAT = 0x80000000
        GPIO_GPIO8_RDAT_OFFSET = 31
        GPIO_GPIO8_WE = 0x40000000
        GPIO_GPIO8_WE_OFFSET = 30
        GPIO_GPIO8_RX = 0x20000000
        GPIO_GPIO8_RX_OFFSET = 29
        GPIO_GPIO8_RX_RESET = 0x0
        GPIO_GPIO8_WDAT = 0x10000000
        GPIO_GPIO8_WDAT_OFFSET = 28
        GPIO_GPIO8_WDAT_RESET = 0x0
        GPIO_GPIO7_RDAT = 0x8000000
        GPIO_GPIO7_RDAT_OFFSET = 27
        GPIO_GPIO7_WE = 0x4000000
        GPIO_GPIO7_WE_OFFSET = 26
        GPIO_GPIO7_RX = 0x2000000
        GPIO_GPIO7_RX_OFFSET = 25
        GPIO_GPIO7_RX_RESET = 0x0
        GPIO_GPIO7_WDAT = 0x1000000
        GPIO_GPIO7_WDAT_OFFSET = 24
        GPIO_GPIO7_WDAT_RESET = 0x0
        GPIO_GPIO6_RDAT = 0x800000
        GPIO_GPIO6_RDAT_OFFSET = 23
        GPIO_GPIO6_WE = 0x400000
        GPIO_GPIO6_WE_OFFSET = 22
        GPIO_GPIO6_RX = 0x200000
        GPIO_GPIO6_RX_OFFSET = 21
        GPIO_GPIO6_RX_RESET = 0x0
        GPIO_GPIO6_WDAT = 0x100000
        GPIO_GPIO6_WDAT_OFFSET = 20
        GPIO_GPIO6_WDAT_RESET = 0x0
        GPIO_GPIO5_RDAT = 0x80000
        GPIO_GPIO5_RDAT_OFFSET = 19
        GPIO_GPIO5_WE = 0x40000
        GPIO_GPIO5_WE_OFFSET = 18
        GPIO_GPIO5_RX = 0x20000
        GPIO_GPIO5_RX_OFFSET = 17
        GPIO_GPIO5_RX_RESET = 0x0
        GPIO_GPIO5_WDAT = 0x10000
        GPIO_GPIO5_WDAT_OFFSET = 16
        GPIO_GPIO5_WDAT_RESET = 0x0
        GPIO_GPIO4_RDAT = 0x8000
        GPIO_GPIO4_RDAT_OFFSET = 15
        GPIO_GPIO4_WE = 0x4000
        GPIO_GPIO4_WE_OFFSET = 14
        GPIO_GPIO4_RX = 0x2000
        GPIO_GPIO4_RX_OFFSET = 13
        GPIO_GPIO4_RX_RESET = 0x0
        GPIO_GPIO4_WDAT = 0x1000
        GPIO_GPIO4_WDAT_OFFSET = 12
        GPIO_GPIO4_WDAT_RESET = 0x0
        GPIO_GPIO3_RDAT = 0x800
        GPIO_GPIO3_RDAT_OFFSET = 11
        GPIO_GPIO3_WE = 0x400
        GPIO_GPIO3_WE_OFFSET = 10
        GPIO_GPIO3_RX = 0x200
        GPIO_GPIO3_RX_OFFSET = 9
        GPIO_GPIO3_RX_RESET = 0x0
        GPIO_GPIO3_WDAT = 0x100
        GPIO_GPIO3_WDAT_OFFSET = 8
        GPIO_GPIO3_WDAT_RESET = 0x0
        GPIO_GPIO2_RDAT = 0x80
        GPIO_GPIO2_RDAT_OFFSET = 7
        GPIO_GPIO2_WE = 0x40
        GPIO_GPIO2_WE_OFFSET = 6
        GPIO_GPIO2_RX = 0x20
        GPIO_GPIO2_RX_OFFSET = 5
        GPIO_GPIO2_RX_RESET = 0x0
        GPIO_GPIO2_WDAT = 0x10
        GPIO_GPIO2_WDAT_OFFSET = 4
        GPIO_GPIO2_WDAT_RESET = 0x0
        GPIO_GPIO1_RDAT = 0x8
        GPIO_GPIO1_RDAT_OFFSET = 3
        GPIO_GPIO1_WE = 0x4
        GPIO_GPIO1_WE_OFFSET = 2
        GPIO_GPIO1_RX = 0x2
        GPIO_GPIO1_RX_OFFSET = 1
        GPIO_GPIO1_RX_RESET = 0x0
        GPIO_GPIO1_WDAT = 0x1
        GPIO_GPIO1_WDAT_OFFSET = 0
        GPIO_GPIO1_WDAT_RESET = 0x0
        # Definitions for CPI_SegIF_Serial::SPI_CSR
        SPI_CSR = 0x80
        SPI_CSR_BUSY = 0x80000000
        SPI_CSR_BUSY_OFFSET = 31
        SPI_CSR_BUSY_RESET = 0x0
        SPI_CSR_SM = 0x7000000
        SPI_CSR_SM_OFFSET = 24
        SPI_CSR_SM_RESET = 0x0
        SPI_CSR_RD_PTR = 0xc00000
        SPI_CSR_RD_PTR_OFFSET = 22
        SPI_CSR_RD_PTR_RESET = 0x0
        SPI_CSR_RD_ERR = 0x20000
        SPI_CSR_RD_ERR_OFFSET = 17
        SPI_CSR_RD_ERR_RESET = 0x0
        SPI_CSR_WR_ERR = 0x10000
        SPI_CSR_WR_ERR_OFFSET = 16
        SPI_CSR_WR_ERR_RESET = 0x0
        SPI_CSR_SFL_WE = 0x8000
        SPI_CSR_SFL_WE_OFFSET = 15
        SPI_CSR_SFL_WE_RESET = 0x0
        SPI_CSR_SFL_SEL = 0x4000
        SPI_CSR_SFL_SEL_OFFSET = 14
        SPI_CSR_SFL_SEL_RESET = 0x0
        SPI_CSR_MODE_WE = 0x800
        SPI_CSR_MODE_WE_OFFSET = 11
        SPI_CSR_MODE_WE_RESET = 0x0
        SPI_CSR_MODE = 0x600
        SPI_CSR_MODE_OFFSET = 9
        SPI_CSR_MODE_RESET = 0x0
        SPI_CSR_GLBL_WE = 0x100
        SPI_CSR_GLBL_WE_OFFSET = 8
        SPI_CSR_GLBL_WE_RESET = 0x0
        SPI_CSR_GLBL_OE = 0x80
        SPI_CSR_GLBL_OE_OFFSET = 7
        SPI_CSR_GLBL_OE_RESET = 0x0
        SPI_CSR_PORT_WE = 0x40
        SPI_CSR_PORT_WE_OFFSET = 6
        SPI_CSR_PORT_WE_RESET = 0x0
        SPI_CSR_PORT = 0x30
        SPI_CSR_PORT_OFFSET = 4
        SPI_CSR_PORT_RESET = 0x0
        SPI_CSR_SPEED_WE = 0x4
        SPI_CSR_SPEED_WE_OFFSET = 2
        SPI_CSR_SPEED_WE_RESET = 0x0
        SPI_CSR_SPEED = 0x3
        SPI_CSR_SPEED_OFFSET = 0
        SPI_CSR_SPEED_RESET = 0x0
        # Definitions for CPI_SegIF_Serial::SPI_WR
        SPI_WR = 0x84
        SPI_WR_RD_RST = 0x8000000
        SPI_WR_RD_RST_OFFSET = 27
        SPI_WR_RD_RST_RESET = 0x0
        SPI_WR_CS = 0x4000000
        SPI_WR_CS_OFFSET = 26
        SPI_WR_CS_RESET = 0x0
        SPI_WR_SHFT_CNT = 0x3000000
        SPI_WR_SHFT_CNT_OFFSET = 24
        SPI_WR_SHFT_CNT_RESET = 0x0
        SPI_WR_BYTE2 = 0xff0000
        SPI_WR_BYTE2_OFFSET = 16
        SPI_WR_BYTE2_RESET = 0x0
        SPI_WR_BYTE1 = 0xff00
        SPI_WR_BYTE1_OFFSET = 8
        SPI_WR_BYTE1_RESET = 0x0
        SPI_WR_BYTE0 = 0xff
        SPI_WR_BYTE0_OFFSET = 0
        SPI_WR_BYTE0_RESET = 0x0
        # Definitions for CPI_SegIF_Serial::SPI_RD
        SPI_RD = 0x8c
        SPI_RD_DAT = 0xffffffff
        SPI_RD_DAT_OFFSET = 0
        SPI_RD_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Serial::SPI_RD_DMA
        SPI_RD_DMA = 0x88
        SPI_RD_DMA_DAT = 0xffffffff
        SPI_RD_DMA_DAT_OFFSET = 0
 
        #class SB3 : #TBILA
        # Definitions for TBILA_rev0::TB_CSR
        TB_CSR = 0x1e00
        TB_CSR_LAST_ADR = 0xffff0000
        TB_CSR_LAST_ADR_OFFSET = 16
        TB_CSR_WRAP = 0x8000
        TB_CSR_WRAP_OFFSET = 15
        TB_CSR_TMODE_WE = 0x40
        TB_CSR_TMODE_WE_OFFSET = 6
        TB_CSR_TMODE = 0x30
        TB_CSR_TMODE_OFFSET = 4
        TB_CSR_TMODE_RESET = 0x0
        TB_CSR_ALL_DAT_WE = 0x8
        TB_CSR_ALL_DAT_WE_OFFSET = 3
        TB_CSR_ALL_DAT = 0x4
        TB_CSR_ALL_DAT_OFFSET = 2
        TB_CSR_ALL_DAT_RESET = 0x0
        TB_CSR_ARM_WE = 0x2
        TB_CSR_ARM_WE_OFFSET = 1
        TB_CSR_ARM = 0x1
        TB_CSR_ARM_OFFSET = 0
        # Definitions for TBILA_rev0::TB_DAT_P
        TB_DAT_P = 0x1e08
        TB_DAT_P_PTR_WE = 0x20000
        TB_DAT_P_PTR_WE_OFFSET = 17
        TB_DAT_P_PTR = 0x1ffff
        TB_DAT_P_PTR_OFFSET = 0
        TB_DAT_P_PTR_RESET = 0x0
        # Definitions for TBILA_rev0::TB_DAT
        TB_DAT = 0x1e0c
        TB_DAT_DAT = 0xffffffff
        TB_DAT_DAT_OFFSET = 0
        TB_DAT_DAT_RESET = 0x0
        # Definitions for TBILA_rev0::TB_CMD
        TB_CMD = 0x1e10
        TB_CMD_CMD_WE = 0x80000000
        TB_CMD_CMD_WE_OFFSET = 31
        TB_CMD_CMD = 0x70000000
        TB_CMD_CMD_OFFSET = 28
        TB_CMD_CMD_RESET = 0x0
        TB_CMD_ADR_WE = 0x4000000
        TB_CMD_ADR_WE_OFFSET = 26
        TB_CMD_ADR = 0x3ffffff
        TB_CMD_ADR_OFFSET = 0
        TB_CMD_ADR_RESET = 0x0
        # Definitions for TBILA_rev0::TB_WR
        TB_WR = 0x1e14
        TB_WR_DAT = 0xffffffff
        TB_WR_DAT_OFFSET = 0
        TB_WR_DAT_RESET = 0x0
        # Definitions for TBILA_rev0::TB_RD
        TB_RD = 0x1e18
        TB_RD_DAT = 0xffffffff
        TB_RD_DAT_OFFSET = 0
        TB_RD_DAT_RESET = 0x0
        # Definitions for TBILA_rev0::TB_CMD_ENA
        TB_CMD_ENA = 0x1e20
        TB_CMD_ENA_CMD_WE = 0x80000000
        TB_CMD_ENA_CMD_WE_OFFSET = 31
        TB_CMD_ENA_CMD = 0x70000000
        TB_CMD_ENA_CMD_OFFSET = 28
        TB_CMD_ENA_CMD_RESET = 0x0
        TB_CMD_ENA_ADR_WE = 0x4000000
        TB_CMD_ENA_ADR_WE_OFFSET = 26
        TB_CMD_ENA_ADR = 0x3ffffff
        TB_CMD_ENA_ADR_OFFSET = 0
        TB_CMD_ENA_ADR_RESET = 0x0
        # Definitions for TBILA_rev0::TB_WR_ENA
        TB_WR_ENA = 0x1e24
        TB_WR_ENA_DAT = 0xffffffff
        TB_WR_ENA_DAT_OFFSET = 0
        TB_WR_ENA_DAT_RESET = 0x0
        # Definitions for TBILA_rev0::TB_RD_ENA
        TB_RD_ENA = 0x1e28
        TB_RD_ENA_DAT = 0xffffffff
        TB_RD_ENA_DAT_OFFSET = 0
        TB_RD_ENA_DAT_RESET = 0x0
 
        #class SB3 : #LBILA
        # Definitions for LBILA_rev0::ILA_CSR
        ILA_CSR = 0x1f00
        ILA_CSR_MXB = 0x1f000000
        ILA_CSR_MXB_OFFSET = 24
        ILA_CSR_MXP = 0xf00000
        ILA_CSR_MXP_OFFSET = 20
        ILA_CSR_LEN_WE = 0x20000
        ILA_CSR_LEN_WE_OFFSET = 17
        ILA_CSR_LEN_WE_RESET = 0x0
        ILA_CSR_LEN = 0x1fff0
        ILA_CSR_LEN_OFFSET = 4
        ILA_CSR_LEN_RESET = 0x0
        ILA_CSR_DONE = 0x8
        ILA_CSR_DONE_OFFSET = 3
        ILA_CSR_DONE_RESET = 0x0
        ILA_CSR_TRGD = 0x4
        ILA_CSR_TRGD_OFFSET = 2
        ILA_CSR_TRGD_RESET = 0x0
        ILA_CSR_ARM_WE = 0x2
        ILA_CSR_ARM_WE_OFFSET = 1
        ILA_CSR_ARM_WE_RESET = 0x0
        ILA_CSR_ARM = 0x1
        ILA_CSR_ARM_OFFSET = 0
        ILA_CSR_ARM_RESET = 0x0
        # Definitions for LBILA_rev0::ILA_DAT_P
        ILA_DAT_P = 0x1f04
        ILA_DAT_P_BLOCK_WE = 0x80000
        ILA_DAT_P_BLOCK_WE_OFFSET = 19
        ILA_DAT_P_BLOCK = 0x7c000
        ILA_DAT_P_BLOCK_OFFSET = 14
        ILA_DAT_P_BLOCK_RESET = 0x0
        ILA_DAT_P_PTR_WE = 0x2000
        ILA_DAT_P_PTR_WE_OFFSET = 13
        ILA_DAT_P_PTR = 0x1fff
        ILA_DAT_P_PTR_OFFSET = 0
        ILA_DAT_P_PTR_RESET = 0x0
        # Definitions for LBILA_rev0::ILA_DAT
        ILA_DAT = 0x1f08
        ILA_DAT_DAT = 0xffffffff
        ILA_DAT_DAT_OFFSET = 0
        ILA_DAT_DAT_RESET = 0x0
        # Definitions for LBILA_rev0::ILA_TRG_LOC
        ILA_TRG_LOC = 0x1f0c
        ILA_TRG_LOC_ADR = 0x1fff
        ILA_TRG_LOC_ADR_OFFSET = 0
        ILA_TRG_LOC_ADR_RESET = 0x0
        # Definitions for LBILA_rev0::ILA_TRG_VAL
        ILA_TRG_VAL = 0x1f10
        ILA_TRG_VAL_DAT = 0xffffffff
        ILA_TRG_VAL_DAT_OFFSET = 0
        ILA_TRG_VAL_DAT_RESET = 0x0
        # Definitions for LBILA_rev0::ILA_TRG_MSK
        ILA_TRG_MSK = 0x1f14
        ILA_TRG_MSK_DAT = 0xffffffff
        ILA_TRG_MSK_DAT_OFFSET = 0
        ILA_TRG_MSK_DAT_RESET = 0x0
        # Definitions for LBILA_rev0::ILA_TRG_HO
        ILA_TRG_HO = 0x1f18
        ILA_TRG_HO_MATCHNUM = 0xffff0000
        ILA_TRG_HO_MATCHNUM_OFFSET = 16
        ILA_TRG_HO_MATCHNUM_RESET = 0x0
        ILA_TRG_HO_DAT = 0xffff
        ILA_TRG_HO_DAT_OFFSET = 0
        ILA_TRG_HO_DAT_RESET = 0x0
