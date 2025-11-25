class SEG0 :
    class CPIN : #CPI_Seg0_Page01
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
        SEG0_CTL_BP_HVAUTHZD_NC_WE = 0x2000
        SEG0_CTL_BP_HVAUTHZD_NC_WE_OFFSET = 13
        SEG0_CTL_BP_HVAUTHZD_NC = 0x1000
        SEG0_CTL_BP_HVAUTHZD_NC_OFFSET = 12
        SEG0_CTL_BP_HVAUTHZD_NC_RESET = 0x1
        SEG0_CTL_HVAUTHZD_OVR_WE = 0x800
        SEG0_CTL_HVAUTHZD_OVR_WE_OFFSET = 11
        SEG0_CTL_HVAUTHZD_OVR = 0x600
        SEG0_CTL_HVAUTHZD_OVR_OFFSET = 9
        SEG0_CTL_HVAUTHZD_OVR_RESET = 0x0
        SEG0_CTL_IC_HVAUTHZD = 0x100
        SEG0_CTL_IC_HVAUTHZD_OFFSET = 8
        SEG0_CTL_BP_HVAUTHZD = 0x80
        SEG0_CTL_BP_HVAUTHZD_OFFSET = 7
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
        # Definitions for CPI_Seg0_Page01::CALBUS
        CALBUS = 0x20
        CALBUS_CVAL_WE = 0x80000000
        CALBUS_CVAL_WE_OFFSET = 31
        CALBUS_CVAL_WE_RESET = 0x0
        CALBUS_CVAL = 0x7fff0000
        CALBUS_CVAL_OFFSET = 16
        CALBUS_CVAL_RESET = 0x1388
        CALBUS_STORE_ALL = 0x1000
        CALBUS_STORE_ALL_OFFSET = 12
        CALBUS_STORE_ALL_RESET = 0x0
        CALBUS_CBRST = 0x800
        CALBUS_CBRST_OFFSET = 11
        CALBUS_CBUSY = 0x400
        CALBUS_CBUSY_OFFSET = 10
        CALBUS_CBUSY_RESET = 0x0
        CALBUS_G_WE = 0x200
        CALBUS_G_WE_OFFSET = 9
        CALBUS_G_WE_RESET = 0x0
        CALBUS_G = 0x100
        CALBUS_G_OFFSET = 8
        CALBUS_G_RESET = 0x0
        CALBUS_LS_WE = 0x80
        CALBUS_LS_WE_OFFSET = 7
        CALBUS_LS_WE_RESET = 0x0
        CALBUS_LS = 0x40
        CALBUS_LS_OFFSET = 6
        CALBUS_LS_RESET = 0x0
        CALBUS_HS_WE = 0x20
        CALBUS_HS_WE_OFFSET = 5
        CALBUS_HS_WE_RESET = 0x0
        CALBUS_HS = 0x10
        CALBUS_HS_OFFSET = 4
        CALBUS_HS_RESET = 0x0
        CALBUS_LF_WE = 0x8
        CALBUS_LF_WE_OFFSET = 3
        CALBUS_LF_WE_RESET = 0x0
        CALBUS_LF = 0x4
        CALBUS_LF_OFFSET = 2
        CALBUS_LF_RESET = 0x0
        CALBUS_HF_WE = 0x2
        CALBUS_HF_WE_OFFSET = 1
        CALBUS_HF_WE_RESET = 0x0
        CALBUS_HF = 0x1
        CALBUS_HF_OFFSET = 0
        CALBUS_HF_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::DCSYNC_CLK2
        DCSYNC_CLK2 = 0x24
        DCSYNC_CLK2_MODE = 0x80000000
        DCSYNC_CLK2_MODE_OFFSET = 31
        DCSYNC_CLK2_SWMODE_WE = 0x40000000
        DCSYNC_CLK2_SWMODE_WE_OFFSET = 30
        DCSYNC_CLK2_SWMODE = 0x20000000
        DCSYNC_CLK2_SWMODE_OFFSET = 29
        DCSYNC_CLK2_SWMODE_RESET = 0x0
        DCSYNC_CLK2_SEL_WE = 0x10000000
        DCSYNC_CLK2_SEL_WE_OFFSET = 28
        DCSYNC_CLK2_SEL = 0xc000000
        DCSYNC_CLK2_SEL_OFFSET = 26
        DCSYNC_CLK2_SEL_RESET = 0x0
        DCSYNC_CLK2_EN_WE = 0x400000
        DCSYNC_CLK2_EN_WE_OFFSET = 22
        DCSYNC_CLK2_EN = 0x200000
        DCSYNC_CLK2_EN_OFFSET = 21
        DCSYNC_CLK2_EN_RESET = 0x0
        DCSYNC_CLK2_RST = 0x100000
        DCSYNC_CLK2_RST_OFFSET = 20
        DCSYNC_CLK2_PHASE_WE = 0x80000
        DCSYNC_CLK2_PHASE_WE_OFFSET = 19
        DCSYNC_CLK2_PHASE = 0x60000
        DCSYNC_CLK2_PHASE_OFFSET = 17
        DCSYNC_CLK2_CNT_WE = 0x10000
        DCSYNC_CLK2_CNT_WE_OFFSET = 16
        DCSYNC_CLK2_CNT = 0xffff
        DCSYNC_CLK2_CNT_OFFSET = 0
        DCSYNC_CLK2_CNT_RESET = 0x50
        # Definitions for CPI_Seg0_Page01::BRDCST_EN
        BRDCST_EN = 0x28
        BRDCST_EN_SEG_WE = 0x10
        BRDCST_EN_SEG_WE_OFFSET = 4
        BRDCST_EN_SEG_WE_RESET = 0x0
        BRDCST_EN_SEG = 0xf
        BRDCST_EN_SEG_OFFSET = 0
        BRDCST_EN_SEG_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::BRDCST_MRW
        BRDCST_MRW = 0x2c
        BRDCST_MRW_CNT = 0xffff
        BRDCST_MRW_CNT_OFFSET = 0
        BRDCST_MRW_CNT_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::BRDCST_MRR
        BRDCST_MRR = 0x30
        BRDCST_MRR_CNT = 0xffff
        BRDCST_MRR_CNT_OFFSET = 0
        BRDCST_MRR_CNT_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::BAR5_MRR
        BAR5_MRR = 0x34
        BAR5_MRR_DAT = 0xffffffff
        BAR5_MRR_DAT_OFFSET = 0
        BAR5_MRR_DAT_RESET = 0xdeadbad0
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
 
        #class CPIN : #CPI_Itr_Control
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
 
        #class CPIN : #CPI_Seg0_Event
        # Definitions for CPI_Seg0_Event::ETX_CSR
        ETX_CSR = 0x200
        ETX_CSR_FDAT_WE = 0x40000000
        ETX_CSR_FDAT_WE_OFFSET = 30
        ETX_CSR_FDAT = 0x3f000000
        ETX_CSR_FDAT_OFFSET = 24
        ETX_CSR_FDAT_RESET = 0x0
        ETX_CSR_FLDBG_WE = 0x100
        ETX_CSR_FLDBG_WE_OFFSET = 8
        ETX_CSR_FLDBG = 0xc0
        ETX_CSR_FLDBG_OFFSET = 6
        ETX_CSR_TXI_WE = 0x20
        ETX_CSR_TXI_WE_OFFSET = 5
        ETX_CSR_TXI = 0x10
        ETX_CSR_TXI_OFFSET = 4
        ETX_CSR_TXI_RESET = 0x0
        ETX_CSR_PLLCK = 0x8
        ETX_CSR_PLLCK_OFFSET = 3
        ETX_CSR_SRC_WE = 0x4
        ETX_CSR_SRC_WE_OFFSET = 2
        ETX_CSR_SRC = 0x3
        ETX_CSR_SRC_OFFSET = 0
        ETX_CSR_SRC_RESET = 0x1
        # Definitions for CPI_Seg0_Event::ERX_CSR
        ERX_CSR = 0x204
        ERX_CSR_RXD = 0xfc000000
        ERX_CSR_RXD_OFFSET = 26
        ERX_CSR_LP_WE = 0x2000000
        ERX_CSR_LP_WE_OFFSET = 25
        ERX_CSR_LP = 0x1000000
        ERX_CSR_LP_OFFSET = 24
        ERX_CSR_LP_RESET = 0x0
        ERX_CSR_RPHS_WE = 0x800000
        ERX_CSR_RPHS_WE_OFFSET = 23
        ERX_CSR_RPHS = 0x600000
        ERX_CSR_RPHS_OFFSET = 21
        ERX_CSR_RPHS_RESET = 0x1
        ERX_CSR_SM = 0x1f0000
        ERX_CSR_SM_OFFSET = 16
        ERX_CSR_SM_RESET = 0x0
        ERX_CSR_PLLEN_WE = 0x8000
        ERX_CSR_PLLEN_WE_OFFSET = 15
        ERX_CSR_PLLEN = 0x4000
        ERX_CSR_PLLEN_OFFSET = 14
        ERX_CSR_PLLEN_RESET = 0x0
        ERX_CSR_EN_WE = 0x2000
        ERX_CSR_EN_WE_OFFSET = 13
        ERX_CSR_EN = 0x1000
        ERX_CSR_EN_OFFSET = 12
        ERX_CSR_EN_RESET = 0x0
        ERX_CSR_CHKR_WE = 0x800
        ERX_CSR_CHKR_WE_OFFSET = 11
        ERX_CSR_CHKR_SOE = 0x400
        ERX_CSR_CHKR_SOE_OFFSET = 10
        ERX_CSR_CHKR_SOE_RESET = 0x0
        ERX_CSR_CHKR = 0x300
        ERX_CSR_CHKR_OFFSET = 8
        ERX_CSR_CHKR_RESET = 0x0
        ERX_CSR_CHKERR = 0x80
        ERX_CSR_CHKERR_OFFSET = 7
        ERX_CSR_CHKERR_RESET = 0x0
        ERX_CSR_APEND = 0x40
        ERX_CSR_APEND_OFFSET = 6
        ERX_CSR_APEND_RESET = 0x1
        ERX_CSR_ABUSY = 0x20
        ERX_CSR_ABUSY_OFFSET = 5
        ERX_CSR_ABUSY_RESET = 0x0
        ERX_CSR_ADONE = 0x10
        ERX_CSR_ADONE_OFFSET = 4
        ERX_CSR_ADONE_RESET = 0x0
        ERX_CSR_AULCK = 0x8
        ERX_CSR_AULCK_OFFSET = 3
        ERX_CSR_ALCK = 0x4
        ERX_CSR_ALCK_OFFSET = 2
        ERX_CSR_ALCK_RESET = 0x0
        ERX_CSR_AERR = 0x2
        ERX_CSR_AERR_OFFSET = 1
        ERX_CSR_AERR_RESET = 0x0
        ERX_CSR_LNKERR = 0x1
        ERX_CSR_LNKERR_OFFSET = 0
        ERX_CSR_LNKERR_RESET = 0x0
        # Definitions for CPI_Seg0_Event::EMSYNC_OP
        EMSYNC_OP = 0x208
        EMSYNC_OP_LMSYNC = 0x10000000
        EMSYNC_OP_LMSYNC_OFFSET = 28
        EMSYNC_OP_LAST = 0xfff0000
        EMSYNC_OP_LAST_OFFSET = 16
        EMSYNC_OP_DAT_WE = 0x1000
        EMSYNC_OP_DAT_WE_OFFSET = 12
        EMSYNC_OP_DAT = 0xfff
        EMSYNC_OP_DAT_OFFSET = 0
        EMSYNC_OP_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ERX_SOC
        ERX_SOC = 0x20c
        ERX_SOC_DAT = 0x3ff
        ERX_SOC_DAT_OFFSET = 0
        ERX_SOC_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ERX_ECTR
        ERX_ECTR = 0x210
        ERX_ECTR_OVF = 0x400
        ERX_ECTR_OVF_OFFSET = 10
        ERX_ECTR_OVF_RESET = 0x0
        ERX_ECTR_DAT = 0x3ff
        ERX_ECTR_DAT_OFFSET = 0
        ERX_ECTR_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ERX_EDAT
        ERX_EDAT = 0x214
        ERX_EDAT_EXP = 0x3ffff000
        ERX_EDAT_EXP_OFFSET = 12
        ERX_EDAT_EXP_RESET = 0x0
        ERX_EDAT_ACT = 0xff
        ERX_EDAT_ACT_OFFSET = 0
        ERX_EDAT_ACT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETST_CSR
        ETST_CSR = 0x218
        ETST_CSR_FRC_ERR_WE = 0x8
        ETST_CSR_FRC_ERR_WE_OFFSET = 3
        ETST_CSR_FRC_ERR = 0x4
        ETST_CSR_FRC_ERR_OFFSET = 2
        ETST_CSR_FRC_ERR_RESET = 0x0
        ETST_CSR_START_WE = 0x2
        ETST_CSR_START_WE_OFFSET = 1
        ETST_CSR_START = 0x1
        ETST_CSR_START_OFFSET = 0
        ETST_CSR_START_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETPRBS
        ETPRBS = 0x21c
        ETPRBS_PAT = 0x3ffff
        ETPRBS_PAT_OFFSET = 0
        ETPRBS_PAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETFRCERR
        ETFRCERR = 0x220
        ETFRCERR_DAT = 0x3ffff
        ETFRCERR_DAT_OFFSET = 0
        ETFRCERR_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETFRCXOR
        ETFRCXOR = 0x224
        ETFRCXOR_DAT = 0x3ffff
        ETFRCXOR_DAT_OFFSET = 0
        ETFRCXOR_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ELOGTRG
        ELOGTRG = 0x228
        ELOGTRG_SHRD_WE = 0x2000000
        ELOGTRG_SHRD_WE_OFFSET = 25
        ELOGTRG_SHRD = 0x1000000
        ELOGTRG_SHRD_OFFSET = 24
        ELOGTRG_SHRD_RESET = 0x0
        ELOGTRG_TRG = 0x800000
        ELOGTRG_TRG_OFFSET = 23
        ELOGTRG_TRGT_WE = 0x400000
        ELOGTRG_TRGT_WE_OFFSET = 22
        ELOGTRG_TRGT_EN = 0x200000
        ELOGTRG_TRGT_EN_OFFSET = 21
        ELOGTRG_TRGT_EN_RESET = 0x0
        ELOGTRG_TRGR_EN = 0x100000
        ELOGTRG_TRGR_EN_OFFSET = 20
        ELOGTRG_TRGR_EN_RESET = 0x0
        ELOGTRG_NOP_WE = 0x80000
        ELOGTRG_NOP_WE_OFFSET = 19
        ELOGTRG_NOP = 0x40000
        ELOGTRG_NOP_OFFSET = 18
        ELOGTRG_NOP_RESET = 0x0
        ELOGTRG_CRC = 0x20000
        ELOGTRG_CRC_OFFSET = 17
        ELOGTRG_CRC_RESET = 0x0
        ELOGTRG_CP_SZ_WE = 0x10000
        ELOGTRG_CP_SZ_WE_OFFSET = 16
        ELOGTRG_CP_SZ = 0x3fe0
        ELOGTRG_CP_SZ_OFFSET = 5
        ELOGTRG_CP_SZ_RESET = 0x0
        ELOGTRG_SEL_WE = 0x10
        ELOGTRG_SEL_WE_OFFSET = 4
        ELOGTRG_GBL = 0x8
        ELOGTRG_GBL_OFFSET = 3
        ELOGTRG_GBL_RESET = 0x0
        ELOGTRG_SEL = 0x4
        ELOGTRG_SEL_OFFSET = 2
        ELOGTRG_SEL_RESET = 0x0
        ELOGTRG_EN_WE = 0x2
        ELOGTRG_EN_WE_OFFSET = 1
        ELOGTRG_EN = 0x1
        ELOGTRG_EN_OFFSET = 0
        ELOGTRG_EN_RESET = 0x1
        # Definitions for CPI_Seg0_Event::ELTRG_HO
        ELTRG_HO = 0x230
        ELTRG_HO_TCTR = 0xffff0000
        ELTRG_HO_TCTR_OFFSET = 16
        ELTRG_HO_TCTR_RESET = 0x0
        ELTRG_HO_TVAL = 0xffff
        ELTRG_HO_TVAL_OFFSET = 0
        ELTRG_HO_TVAL_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ERXLOG
        ERXLOG = 0x238
        ERXLOG_DAT = 0xffffffff
        ERXLOG_DAT_OFFSET = 0
        ERXLOG_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ERXLOG_P
        ERXLOG_P = 0x23c
        ERXLOG_P_WADR_WE = 0x80000000
        ERXLOG_P_WADR_WE_OFFSET = 31
        ERXLOG_P_WADR = 0x1ff0000
        ERXLOG_P_WADR_OFFSET = 16
        ERXLOG_P_WADR_RESET = 0x0
        ERXLOG_P_ADR_WE = 0x8000
        ERXLOG_P_ADR_WE_OFFSET = 15
        ERXLOG_P_ADR = 0x3ff
        ERXLOG_P_ADR_OFFSET = 0
        ERXLOG_P_ADR_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ERXLOGFTR
        ERXLOGFTR = 0x240
        ERXLOGFTR_DAT = 0x1fffff
        ERXLOGFTR_DAT_OFFSET = 0
        ERXLOGFTR_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ERXLTRG
        ERXLTRG = 0x244
        ERXLTRG_DAT = 0x1fffff
        ERXLTRG_DAT_OFFSET = 0
        ERXLTRG_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ERXLTMSK
        ERXLTMSK = 0x248
        ERXLTMSK_DAT = 0x1fffff
        ERXLTMSK_DAT_OFFSET = 0
        ERXLTMSK_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETXLOG
        ETXLOG = 0x250
        ETXLOG_DAT = 0xffffffff
        ETXLOG_DAT_OFFSET = 0
        ETXLOG_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETXLOG_P
        ETXLOG_P = 0x254
        ETXLOG_P_WADR_WE = 0x80000000
        ETXLOG_P_WADR_WE_OFFSET = 31
        ETXLOG_P_WADR = 0x1ff0000
        ETXLOG_P_WADR_OFFSET = 16
        ETXLOG_P_WADR_RESET = 0x0
        ETXLOG_P_ADR_WE = 0x8000
        ETXLOG_P_ADR_WE_OFFSET = 15
        ETXLOG_P_ADR = 0x3ff
        ETXLOG_P_ADR_OFFSET = 0
        ETXLOG_P_ADR_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETXLOGFTR
        ETXLOGFTR = 0x258
        ETXLOGFTR_DAT = 0xfffff
        ETXLOGFTR_DAT_OFFSET = 0
        ETXLOGFTR_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETXLTRG
        ETXLTRG = 0x25c
        ETXLTRG_DAT = 0xfffff
        ETXLTRG_DAT_OFFSET = 0
        ETXLTRG_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::ETXLTMSK
        ETXLTMSK = 0x260
        ETXLTMSK_DAT = 0xfffff
        ETXLTMSK_DAT_OFFSET = 0
        ETXLTMSK_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Event::EV1DBG
        EV1DBG = 0x264
        EV1DBG_ALGN_EN = 0x80000000
        EV1DBG_ALGN_EN_OFFSET = 31
        EV1DBG_ALGN_EN_RESET = 0x0
        EV1DBG_FRC_WE = 0x40000000
        EV1DBG_FRC_WE_OFFSET = 30
        EV1DBG_FRC = 0x20000000
        EV1DBG_FRC_OFFSET = 29
        EV1DBG_FRC_RESET = 0x0
        EV1DBG_XDAT = 0x1f800000
        EV1DBG_XDAT_OFFSET = 23
        EV1DBG_FAIL = 0x300000
        EV1DBG_FAIL_OFFSET = 20
        EV1DBG_OPC = 0xf0000
        EV1DBG_OPC_OFFSET = 16
        EV1DBG_OPR = 0xff00
        EV1DBG_OPR_OFFSET = 8
        EV1DBG_EV = 0xff
        EV1DBG_EV_OFFSET = 0
        EV1DBG_EV_RESET = 0x0
        # Definitions for CPI_Seg0_Event::EV2DBG
        EV2DBG = 0x268
        EV2DBG_ALGN_EN = 0x80000000
        EV2DBG_ALGN_EN_OFFSET = 31
        EV2DBG_ALGN_EN_RESET = 0x0
        EV2DBG_FRC_WE = 0x40000000
        EV2DBG_FRC_WE_OFFSET = 30
        EV2DBG_FRC = 0x20000000
        EV2DBG_FRC_OFFSET = 29
        EV2DBG_FRC_RESET = 0x0
        EV2DBG_XDAT = 0x1f800000
        EV2DBG_XDAT_OFFSET = 23
        EV2DBG_FAIL = 0x300000
        EV2DBG_FAIL_OFFSET = 20
        EV2DBG_OPC = 0xf0000
        EV2DBG_OPC_OFFSET = 16
        EV2DBG_OPR = 0xff00
        EV2DBG_OPR_OFFSET = 8
        EV2DBG_EV = 0xff
        EV2DBG_EV_OFFSET = 0
        EV2DBG_EV_RESET = 0x0
        # Definitions for CPI_Seg0_Event::RTC
        RTC = 0x26c
        RTC_DAT = 0xfffff
        RTC_DAT_OFFSET = 0
        # Definitions for CPI_Seg0_Event::ERTC
        ERTC = 0x270
        ERTC_DAT = 0x3ffffff
        ERTC_DAT_OFFSET = 0
        # Definitions for CPI_Seg0_Event::EVFRM_DBG
        EVFRM_DBG = 0x274
        EVFRM_DBG_ISF4 = 0xf0000000
        EVFRM_DBG_ISF4_OFFSET = 28
        EVFRM_DBG_ISF3 = 0xf000000
        EVFRM_DBG_ISF3_OFFSET = 24
        EVFRM_DBG_ISF2 = 0xf00000
        EVFRM_DBG_ISF2_OFFSET = 20
        EVFRM_DBG_ISF1 = 0xf0000
        EVFRM_DBG_ISF1_OFFSET = 16
        EVFRM_DBG_ID4 = 0xf000
        EVFRM_DBG_ID4_OFFSET = 12
        EVFRM_DBG_ID3 = 0xf00
        EVFRM_DBG_ID3_OFFSET = 8
        EVFRM_DBG_ID2 = 0xf0
        EVFRM_DBG_ID2_OFFSET = 4
        EVFRM_DBG_ID1 = 0xf
        EVFRM_DBG_ID1_OFFSET = 0
        # Definitions for CPI_Seg0_Event::EVDONE_DBG
        EVDONE_DBG = 0x278
        EVDONE_DBG_ISD4 = 0xf0000000
        EVDONE_DBG_ISD4_OFFSET = 28
        EVDONE_DBG_ISD3 = 0xf000000
        EVDONE_DBG_ISD3_OFFSET = 24
        EVDONE_DBG_ISD2 = 0xf00000
        EVDONE_DBG_ISD2_OFFSET = 20
        EVDONE_DBG_ISD1 = 0xf0000
        EVDONE_DBG_ISD1_OFFSET = 16
        EVDONE_DBG_ID4 = 0xf000
        EVDONE_DBG_ID4_OFFSET = 12
        EVDONE_DBG_ID3 = 0xf00
        EVDONE_DBG_ID3_OFFSET = 8
        EVDONE_DBG_ID2 = 0xf0
        EVDONE_DBG_ID2_OFFSET = 4
        EVDONE_DBG_ID1 = 0xf
        EVDONE_DBG_ID1_OFFSET = 0
        # Definitions for CPI_Seg0_Event::EV1FRMCTR
        EV1FRMCTR = 0x27c
        EV1FRMCTR_DAT = 0xffff
        EV1FRMCTR_DAT_OFFSET = 0
        # Definitions for CPI_Seg0_Event::EV2FRMCTR
        EV2FRMCTR = 0x280
        EV2FRMCTR_DAT = 0xffff
        EV2FRMCTR_DAT_OFFSET = 0
        # Definitions for CPI_Seg0_Event::EV1RATE0
        EV1RATE0 = 0x284
        EV1RATE0_FRC_WE = 0x80
        EV1RATE0_FRC_WE_OFFSET = 7
        EV1RATE0_FRC = 0x40
        EV1RATE0_FRC_OFFSET = 6
        EV1RATE0_FRC_RESET = 0x0
        EV1RATE0_XDAT = 0x30
        EV1RATE0_XDAT_OFFSET = 4
        EV1RATE0_XDAT_RESET = 0x0
        EV1RATE0_MSYNC_WE = 0x8
        EV1RATE0_MSYNC_WE_OFFSET = 3
        EV1RATE0_MSYNC = 0x4
        EV1RATE0_MSYNC_OFFSET = 2
        EV1RATE0_MSYNC_RESET = 0x0
        EV1RATE0_EN_WE = 0x2
        EV1RATE0_EN_WE_OFFSET = 1
        EV1RATE0_EN = 0x1
        EV1RATE0_EN_OFFSET = 0
        EV1RATE0_EN_RESET = 0x0
        # Definitions for CPI_Seg0_Event::EV2RATE0
        EV2RATE0 = 0x298
        EV2RATE0_FRC_WE = 0x80
        EV2RATE0_FRC_WE_OFFSET = 7
        EV2RATE0_FRC = 0x40
        EV2RATE0_FRC_OFFSET = 6
        EV2RATE0_FRC_RESET = 0x0
        EV2RATE0_XDAT = 0x30
        EV2RATE0_XDAT_OFFSET = 4
        EV2RATE0_XDAT_RESET = 0x0
        EV2RATE0_MSYNC_WE = 0x8
        EV2RATE0_MSYNC_WE_OFFSET = 3
        EV2RATE0_MSYNC = 0x4
        EV2RATE0_MSYNC_OFFSET = 2
        EV2RATE0_MSYNC_RESET = 0x0
        EV2RATE0_EN_WE = 0x2
        EV2RATE0_EN_WE_OFFSET = 1
        EV2RATE0_EN = 0x1
        EV2RATE0_EN_OFFSET = 0
        EV2RATE0_EN_RESET = 0x0
 
        #class CPIN : #CPI_Seg0_Debug
        # Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        IPP_LOG_CSR = 0x300
        IPP_LOG_CSR_BAR_MSK_WE = 0x80000000
        IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31
        IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0
        IPP_LOG_CSR_BAR_MSK5 = 0x40000000
        IPP_LOG_CSR_BAR_MSK5_OFFSET = 30
        IPP_LOG_CSR_BAR_MSK5_RESET = 0x1
        IPP_LOG_CSR_BAR_MSK34 = 0x30000000
        IPP_LOG_CSR_BAR_MSK34_OFFSET = 28
        IPP_LOG_CSR_BAR_MSK34_RESET = 0x3
        IPP_LOG_CSR_BAR_MSK = 0xe000000
        IPP_LOG_CSR_BAR_MSK_OFFSET = 25
        IPP_LOG_CSR_BAR_MSK_RESET = 0x7
        IPP_LOG_CSR_BAR_CMP_WE = 0x1000000
        IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24
        IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0
        IPP_LOG_CSR_BAR_CMP5 = 0x800000
        IPP_LOG_CSR_BAR_CMP5_OFFSET = 23
        IPP_LOG_CSR_BAR_CMP5_RESET = 0x1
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
        IPP_LOG_FILT_BAR5 = 0x4000
        IPP_LOG_FILT_BAR5_OFFSET = 14
        IPP_LOG_FILT_BAR5_RESET = 0x0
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
        OPA_LOG_CSR_BAR_MASK5 = 0x40000000
        OPA_LOG_CSR_BAR_MASK5_OFFSET = 30
        OPA_LOG_CSR_BAR_MASK5_RESET = 0x1
        OPA_LOG_CSR_BAR_MASK34 = 0x30000000
        OPA_LOG_CSR_BAR_MASK34_OFFSET = 28
        OPA_LOG_CSR_BAR_MASK34_RESET = 0x3
        OPA_LOG_CSR_BAR_MASK = 0xe000000
        OPA_LOG_CSR_BAR_MASK_OFFSET = 25
        OPA_LOG_CSR_BAR_MASK_RESET = 0x7
        OPA_LOG_CSR_BAR_CMP_WE = 0x1000000
        OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24
        OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0
        OPA_LOG_CSR_BAR_CMP5 = 0x800000
        OPA_LOG_CSR_BAR_CMP5_OFFSET = 23
        OPA_LOG_CSR_BAR_CMP5_RESET = 0x1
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
        OPA_LOG_FILT_BAR5 = 0x4000
        OPA_LOG_FILT_BAR5_OFFSET = 14
        OPA_LOG_FILT_BAR5_RESET = 0x0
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
        # Definitions for CPI_Seg0_Debug::SQR_BIST_CSR
        SQR_BIST_CSR = 0x370
        SQR_BIST_CSR_ERR = 0x10
        SQR_BIST_CSR_ERR_OFFSET = 4
        SQR_BIST_CSR_ERR_RESET = 0x0
        SQR_BIST_CSR_DAT_SEL_WE = 0x8
        SQR_BIST_CSR_DAT_SEL_WE_OFFSET = 3
        SQR_BIST_CSR_DAT_SEL_WE_RESET = 0x0
        SQR_BIST_CSR_DAT_SEL = 0x6
        SQR_BIST_CSR_DAT_SEL_OFFSET = 1
        SQR_BIST_CSR_DAT_SEL_RESET = 0x0
        SQR_BIST_CSR_START = 0x1
        SQR_BIST_CSR_START_OFFSET = 0
        SQR_BIST_CSR_START_RESET = 0x1
        # Definitions for CPI_Seg0_Debug::SQR_BIST_DPTH
        SQR_BIST_DPTH = 0x374
        SQR_BIST_DPTH_DEPTH = 0x3ffffff
        SQR_BIST_DPTH_DEPTH_OFFSET = 0
        SQR_BIST_DPTH_DEPTH_RESET = 0x3fffffc
        # Definitions for CPI_Seg0_Debug::SQR_BIST_EADR
        SQR_BIST_EADR = 0x378
        SQR_BIST_EADR_ADDR = 0x3ffffff
        SQR_BIST_EADR_ADDR_OFFSET = 0
        SQR_BIST_EADR_ADDR_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::SQR_BIST_EDAT
        SQR_BIST_EDAT = 0x37c
        SQR_BIST_EDAT_BITS = 0xffffffff
        SQR_BIST_EDAT_BITS_OFFSET = 0
        SQR_BIST_EDAT_BITS_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::SQR_ERR
        SQR_ERR = 0x380
        SQR_ERR_S4_DLY = 0x800
        SQR_ERR_S4_DLY_OFFSET = 11
        SQR_ERR_S4_DLY_RESET = 0x0
        SQR_ERR_S3_DLY = 0x400
        SQR_ERR_S3_DLY_OFFSET = 10
        SQR_ERR_S3_DLY_RESET = 0x0
        SQR_ERR_S4_TIM = 0x200
        SQR_ERR_S4_TIM_OFFSET = 9
        SQR_ERR_S4_TIM_RESET = 0x0
        SQR_ERR_S3_TIM = 0x100
        SQR_ERR_S3_TIM_OFFSET = 8
        SQR_ERR_S3_TIM_RESET = 0x0
        SQR_ERR_PLL_LCK = 0x10
        SQR_ERR_PLL_LCK_OFFSET = 4
        SQR_ERR_PLL_LCK_RESET = 0x0
        SQR_ERR_S2_DLY = 0x8
        SQR_ERR_S2_DLY_OFFSET = 3
        SQR_ERR_S2_DLY_RESET = 0x0
        SQR_ERR_S1_DLY = 0x4
        SQR_ERR_S1_DLY_OFFSET = 2
        SQR_ERR_S1_DLY_RESET = 0x0
        SQR_ERR_S2_TIM = 0x2
        SQR_ERR_S2_TIM_OFFSET = 1
        SQR_ERR_S2_TIM_RESET = 0x0
        SQR_ERR_S1_TIM = 0x1
        SQR_ERR_S1_TIM_OFFSET = 0
        SQR_ERR_S1_TIM_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::SQR_CSR_ADR
        SQR_CSR_ADR = 0x384
        SQR_CSR_ADR_ADDR = 0xffff
        SQR_CSR_ADR_ADDR_OFFSET = 0
        SQR_CSR_ADR_ADDR_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::SQR_CSR_DAT
        SQR_CSR_DAT = 0x388
        SQR_CSR_DAT_BITS = 0xffffffff
        SQR_CSR_DAT_BITS_OFFSET = 0
        SQR_CSR_DAT_BITS_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::SQR_SG0_DPADR
        SQR_SG0_DPADR = 0x3f0
        SQR_SG0_DPADR_ADR = 0x1ffffff
        SQR_SG0_DPADR_ADR_OFFSET = 0
        SQR_SG0_DPADR_ADR_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::SQR_SG0_DPDAT
        SQR_SG0_DPDAT = 0x3f4
        SQR_SG0_DPDAT_DATA = 0xffffffff
        SQR_SG0_DPDAT_DATA_OFFSET = 0
        SQR_SG0_DPDAT_DATA_RESET = 0x1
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
 
        #class CPIN : #CPI_Seg0_Pg48_to_SegIF_pg0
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
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S1
        DSQ_CTL_S1 = 0x430
        DSQ_CTL_S1_RO_DAT = 0xffffffff
        DSQ_CTL_S1_RO_DAT_OFFSET = 0
        DSQ_CTL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S1
        DSQ_STAT_S1 = 0x434
        DSQ_STAT_S1_RO_DAT = 0xffffffff
        DSQ_STAT_S1_RO_DAT_OFFSET = 0
        DSQ_STAT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S1
        DSQ_BASE_S1 = 0x438
        DSQ_BASE_S1_RO_DAT = 0xffffffff
        DSQ_BASE_S1_RO_DAT_OFFSET = 0
        DSQ_BASE_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S1
        DSQ_MCTR_S1 = 0x43c
        DSQ_MCTR_S1_RO_DAT = 0xffffffff
        DSQ_MCTR_S1_RO_DAT_OFFSET = 0
        DSQ_MCTR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S1
        DSQ_MFIFO_P_S1 = 0x444
        DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff
        DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0
        DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S1
        DSQ_MEM_P_S1 = 0x44c
        DSQ_MEM_P_S1_RO_DAT = 0xffffffff
        DSQ_MEM_P_S1_RO_DAT_OFFSET = 0
        DSQ_MEM_P_S1_RO_DAT_RESET = 0x0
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
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S1
        EVDSQ_S1 = 0x4d0
        EVDSQ_S1_RO_DAT = 0xffffffff
        EVDSQ_S1_RO_DAT_OFFSET = 0
        EVDSQ_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S1
        EVMAP_S1 = 0x4d4
        EVMAP_S1_RO_DAT = 0xffffffff
        EVMAP_S1_RO_DAT_OFFSET = 0
        EVMAP_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S1
        EVGEN_S1 = 0x4d8
        EVGEN_S1_RO_DAT = 0xffffffff
        EVGEN_S1_RO_DAT_OFFSET = 0
        EVGEN_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S1
        EVTRG_DLY_S1 = 0x4dc
        EVTRG_DLY_S1_RO_DAT = 0xffffffff
        EVTRG_DLY_S1_RO_DAT_OFFSET = 0
        EVTRG_DLY_S1_RO_DAT_RESET = 0x0
 
        #class CPIN : #CPI_Seg0_Serial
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
 
        #class CPIN : #CPI_Itr_Control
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
 
        #class CPIN : #CPI_Dbg_Segment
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
        # Definitions for CPI_Dbg_Segment::SST_QDSQ_S1
        SST_QDSQ_S1 = 0x754
        SST_QDSQ_S1_OVF = 0x100000
        SST_QDSQ_S1_OVF_OFFSET = 20
        SST_QDSQ_S1_OVF_RESET = 0x0
        SST_QDSQ_S1_CTR = 0xfffff
        SST_QDSQ_S1_CTR_OFFSET = 0
        SST_QDSQ_S1_CTR_RESET = 0x0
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
        # Definitions for CPI_Dbg_Segment::SST_DDSQ_S1
        SST_DDSQ_S1 = 0x764
        SST_DDSQ_S1_OVF = 0x100000
        SST_DDSQ_S1_OVF_OFFSET = 20
        SST_DDSQ_S1_OVF_RESET = 0x0
        SST_DDSQ_S1_CTR = 0xfffff
        SST_DDSQ_S1_CTR_OFFSET = 0
        SST_DDSQ_S1_CTR_RESET = 0x0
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
 
        #class CPIN : #CPI_Seg0_Pg48_to_SegIF_pg0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S2
        TAGDELAY_S2 = 0x804
        TAGDELAY_S2_RO_DAT = 0xffffffff
        TAGDELAY_S2_RO_DAT_OFFSET = 0
        TAGDELAY_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S2
        SEG_STATL_S2 = 0x808
        SEG_STATL_S2_RO_DAT = 0xffffffff
        SEG_STATL_S2_RO_DAT_OFFSET = 0
        SEG_STATL_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S2
        SEG_STATU_S2 = 0x80c
        SEG_STATU_S2_RO_DAT = 0xffffffff
        SEG_STATU_S2_RO_DAT_OFFSET = 0
        SEG_STATU_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S2
        SBUS_CTL_S2 = 0x810
        SBUS_CTL_S2_RO_DAT = 0xffffffff
        SBUS_CTL_S2_RO_DAT_OFFSET = 0
        SBUS_CTL_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S2
        SBUS_STAT_S2 = 0x814
        SBUS_STAT_S2_RO_DAT = 0xffffffff
        SBUS_STAT_S2_RO_DAT_OFFSET = 0
        SBUS_STAT_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S2
        DMA_CSR_S2 = 0x820
        DMA_CSR_S2_RO_DAT = 0xffffffff
        DMA_CSR_S2_RO_DAT_OFFSET = 0
        DMA_CSR_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S2
        DMA_CPUL_S2 = 0x824
        DMA_CPUL_S2_RO_DAT = 0xffffffff
        DMA_CPUL_S2_RO_DAT_OFFSET = 0
        DMA_CPUL_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S2
        DMA_CPUU_S2 = 0x828
        DMA_CPUU_S2_RO_DAT = 0xffffffff
        DMA_CPUU_S2_RO_DAT_OFFSET = 0
        DMA_CPUU_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S2
        DSQ_CTL_S2 = 0x830
        DSQ_CTL_S2_RO_DAT = 0xffffffff
        DSQ_CTL_S2_RO_DAT_OFFSET = 0
        DSQ_CTL_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S2
        DSQ_STAT_S2 = 0x834
        DSQ_STAT_S2_RO_DAT = 0xffffffff
        DSQ_STAT_S2_RO_DAT_OFFSET = 0
        DSQ_STAT_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S2
        DSQ_BASE_S2 = 0x838
        DSQ_BASE_S2_RO_DAT = 0xffffffff
        DSQ_BASE_S2_RO_DAT_OFFSET = 0
        DSQ_BASE_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S2
        DSQ_MCTR_S2 = 0x83c
        DSQ_MCTR_S2_RO_DAT = 0xffffffff
        DSQ_MCTR_S2_RO_DAT_OFFSET = 0
        DSQ_MCTR_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S2
        DSQ_MFIFO_P_S2 = 0x844
        DSQ_MFIFO_P_S2_RO_DAT = 0xffffffff
        DSQ_MFIFO_P_S2_RO_DAT_OFFSET = 0
        DSQ_MFIFO_P_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S2
        DSQ_MEM_P_S2 = 0x84c
        DSQ_MEM_P_S2_RO_DAT = 0xffffffff
        DSQ_MEM_P_S2_RO_DAT_OFFSET = 0
        DSQ_MEM_P_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S2
        STP_CSR_S2 = 0x858
        STP_CSR_S2_RO_DAT = 0xffffffff
        STP_CSR_S2_RO_DAT_OFFSET = 0
        STP_CSR_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S2
        STP_INSTR_P_S2 = 0x854
        STP_INSTR_P_S2_RO_DAT = 0xffffffff
        STP_INSTR_P_S2_RO_DAT_OFFSET = 0
        STP_INSTR_P_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S2
        JTAG_CSR_S2 = 0x860
        JTAG_CSR_S2_RO_DAT = 0xffffffff
        JTAG_CSR_S2_RO_DAT_OFFSET = 0
        JTAG_CSR_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S2
        JTAG_WR_S2 = 0x864
        JTAG_WR_S2_RO_DAT = 0xffffffff
        JTAG_WR_S2_RO_DAT_OFFSET = 0
        JTAG_WR_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S2
        JTAG_RD0_S2 = 0x868
        JTAG_RD0_S2_RO_DAT = 0xffffffff
        JTAG_RD0_S2_RO_DAT_OFFSET = 0
        JTAG_RD0_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S2
        JTAG_RD1_S2 = 0x86c
        JTAG_RD1_S2_RO_DAT = 0xffffffff
        JTAG_RD1_S2_RO_DAT_OFFSET = 0
        JTAG_RD1_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S2
        EVDSQ_S2 = 0x8d0
        EVDSQ_S2_RO_DAT = 0xffffffff
        EVDSQ_S2_RO_DAT_OFFSET = 0
        EVDSQ_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S2
        EVMAP_S2 = 0x8d4
        EVMAP_S2_RO_DAT = 0xffffffff
        EVMAP_S2_RO_DAT_OFFSET = 0
        EVMAP_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S2
        EVGEN_S2 = 0x8d8
        EVGEN_S2_RO_DAT = 0xffffffff
        EVGEN_S2_RO_DAT_OFFSET = 0
        EVGEN_S2_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S2
        EVTRG_DLY_S2 = 0x8dc
        EVTRG_DLY_S2_RO_DAT = 0xffffffff
        EVTRG_DLY_S2_RO_DAT_OFFSET = 0
        EVTRG_DLY_S2_RO_DAT_RESET = 0x0
 
        #class CPIN : #CPI_Itr_Control
        # Definitions for CPI_Itr_Control::MIR_MSKL_S2
        MIR_MSKL_S2 = 0x900
        MIR_MSKL_S2_DAT = 0xffffffff
        MIR_MSKL_S2_DAT_OFFSET = 0
        MIR_MSKL_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::MIR_MSKU_S2
        MIR_MSKU_S2 = 0x904
        MIR_MSKU_S2_DAT = 0xffffff
        MIR_MSKU_S2_DAT_OFFSET = 0
        MIR_MSKU_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_POLL_S2
        ITR_POLL_S2 = 0x908
        ITR_POLL_S2_DAT = 0xffffffff
        ITR_POLL_S2_DAT_OFFSET = 0
        ITR_POLL_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_POLU_S2
        ITR_POLU_S2 = 0x90c
        ITR_POLU_S2_DAT = 0xffffff
        ITR_POLU_S2_DAT_OFFSET = 0
        ITR_POLU_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_EDGL_S2
        ITR_EDGL_S2 = 0x910
        ITR_EDGL_S2_DAT = 0xffffffff
        ITR_EDGL_S2_DAT_OFFSET = 0
        ITR_EDGL_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_EDGU_S2
        ITR_EDGU_S2 = 0x914
        ITR_EDGU_S2_DAT = 0xffffff
        ITR_EDGU_S2_DAT_OFFSET = 0
        ITR_EDGU_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_ENAL_S2
        ITR_ENAL_S2 = 0x918
        ITR_ENAL_S2_DAT = 0xffffffff
        ITR_ENAL_S2_DAT_OFFSET = 0
        ITR_ENAL_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_ENAU_S2
        ITR_ENAU_S2 = 0x91c
        ITR_ENAU_S2_DAT = 0x1ffffff
        ITR_ENAU_S2_DAT_OFFSET = 0
        ITR_ENAU_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_MODL_S2
        ITR_MODL_S2 = 0x920
        ITR_MODL_S2_DAT = 0xffffffff
        ITR_MODL_S2_DAT_OFFSET = 0
        ITR_MODL_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_MODU_S2
        ITR_MODU_S2 = 0x924
        ITR_MODU_S2_DAT = 0xffffff
        ITR_MODU_S2_DAT_OFFSET = 0
        ITR_MODU_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CAUSL_S2
        ITR_CAUSL_S2 = 0x928
        ITR_CAUSL_S2_DAT = 0xffffffff
        ITR_CAUSL_S2_DAT_OFFSET = 0
        ITR_CAUSL_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CAUSU_S2
        ITR_CAUSU_S2 = 0x92c
        ITR_CAUSU_S2_DAT = 0xffffff
        ITR_CAUSU_S2_DAT_OFFSET = 0
        ITR_CAUSU_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CFALL_S2
        ITR_CFALL_S2 = 0x930
        ITR_CFALL_S2_DAT = 0xffffffff
        ITR_CFALL_S2_DAT_OFFSET = 0
        ITR_CFALL_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::ITR_CFALU_S2
        ITR_CFALU_S2 = 0x934
        ITR_CFALU_S2_DAT = 0xffffff
        ITR_CFALU_S2_DAT_OFFSET = 0
        ITR_CFALU_S2_DAT_RESET = 0x0
        # Definitions for CPI_Itr_Control::MIR_ACCL_S2
        MIR_ACCL_S2 = 0x938
        MIR_ACCL_S2_DAT = 0xffffffff
        MIR_ACCL_S2_DAT_OFFSET = 0
        # Definitions for CPI_Itr_Control::MIR_ACCU_S2
        MIR_ACCU_S2 = 0x93c
        MIR_ACCU_S2_DAT = 0x1ffffff
        MIR_ACCU_S2_DAT_OFFSET = 0
        # Definitions for CPI_Itr_Control::MIR_CTR_S2
        MIR_CTR_S2 = 0x940
        MIR_CTR_S2_DAT = 0xffff
        MIR_CTR_S2_DAT_OFFSET = 0
        MIR_CTR_S2_DAT_RESET = 0x0
 
        #class CPIN : #CPI_Dbg_Segment
        # Definitions for CPI_Dbg_Segment::SLG_MEM_S2
        SLG_MEM_S2 = 0xb08
        SLG_MEM_S2_DATA = 0xffffffff
        SLG_MEM_S2_DATA_OFFSET = 0
        SLG_MEM_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLG_MEM_P_S2
        SLG_MEM_P_S2 = 0xb0c
        SLG_MEM_P_S2_WADR_WE = 0x80000000
        SLG_MEM_P_S2_WADR_WE_OFFSET = 31
        SLG_MEM_P_S2_WADR_WE_RESET = 0x0
        SLG_MEM_P_S2_WADR = 0x1ff0000
        SLG_MEM_P_S2_WADR_OFFSET = 16
        SLG_MEM_P_S2_WADR_RESET = 0x0
        SLG_MEM_P_S2_RADR_WE = 0x8000
        SLG_MEM_P_S2_RADR_WE_OFFSET = 15
        SLG_MEM_P_S2_RADR_WE_RESET = 0x0
        SLG_MEM_P_S2_RADR = 0x3ff
        SLG_MEM_P_S2_RADR_OFFSET = 0
        SLG_MEM_P_S2_RADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLG_CSR_S2
        SLG_CSR_S2 = 0xb10
        SLG_CSR_S2_TRG = 0x80000000
        SLG_CSR_S2_TRG_OFFSET = 31
        SLG_CSR_S2_TRG_RESET = 0x0
        SLG_CSR_S2_TRGAD = 0x40000000
        SLG_CSR_S2_TRGAD_OFFSET = 30
        SLG_CSR_S2_TRGAD_RESET = 0x0
        SLG_CSR_S2_TRGRD = 0x20000000
        SLG_CSR_S2_TRGRD_OFFSET = 29
        SLG_CSR_S2_TRGRD_RESET = 0x0
        SLG_CSR_S2_TRGWR = 0x10000000
        SLG_CSR_S2_TRGWR_OFFSET = 28
        SLG_CSR_S2_TRGWR_RESET = 0x0
        SLG_CSR_S2_TRG_EN_WE = 0x4000000
        SLG_CSR_S2_TRG_EN_WE_OFFSET = 26
        SLG_CSR_S2_TRG_EN_WE_RESET = 0x0
        SLG_CSR_S2_RDT_EN = 0x2000000
        SLG_CSR_S2_RDT_EN_OFFSET = 25
        SLG_CSR_S2_RDT_EN_RESET = 0x0
        SLG_CSR_S2_WRT_EN = 0x1000000
        SLG_CSR_S2_WRT_EN_OFFSET = 24
        SLG_CSR_S2_WRT_EN_RESET = 0x0
        SLG_CSR_S2_HDRFLT_WE = 0x80000
        SLG_CSR_S2_HDRFLT_WE_OFFSET = 19
        SLG_CSR_S2_HDRFLT_WE_RESET = 0x0
        SLG_CSR_S2_HDRFLT = 0x40000
        SLG_CSR_S2_HDRFLT_OFFSET = 18
        SLG_CSR_S2_HDRFLT_RESET = 0x0
        SLG_CSR_S2_CP_SZ_WE = 0x20000
        SLG_CSR_S2_CP_SZ_WE_OFFSET = 17
        SLG_CSR_S2_CP_SZ_WE_RESET = 0x0
        SLG_CSR_S2_CP_SZ = 0x3fe0
        SLG_CSR_S2_CP_SZ_OFFSET = 5
        SLG_CSR_S2_CP_SZ_RESET = 0x0
        SLG_CSR_S2_TRIG_WE = 0x10
        SLG_CSR_S2_TRIG_WE_OFFSET = 4
        SLG_CSR_S2_TRIG_WE_RESET = 0x0
        SLG_CSR_S2_GBL = 0x8
        SLG_CSR_S2_GBL_OFFSET = 3
        SLG_CSR_S2_GBL_RESET = 0x0
        SLG_CSR_S2_SEL = 0x4
        SLG_CSR_S2_SEL_OFFSET = 2
        SLG_CSR_S2_SEL_RESET = 0x0
        SLG_CSR_S2_EN_WE = 0x2
        SLG_CSR_S2_EN_WE_OFFSET = 1
        SLG_CSR_S2_EN_WE_RESET = 0x0
        SLG_CSR_S2_EN = 0x1
        SLG_CSR_S2_EN_OFFSET = 0
        SLG_CSR_S2_EN_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S2
        SLG_HLDOFF_S2 = 0xb14
        SLG_HLDOFF_S2_TCNT = 0xffff0000
        SLG_HLDOFF_S2_TCNT_OFFSET = 16
        SLG_HLDOFF_S2_TCNT_RESET = 0x0
        SLG_HLDOFF_S2_TVAL = 0xffff
        SLG_HLDOFF_S2_TVAL_OFFSET = 0
        SLG_HLDOFF_S2_TVAL_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLG_TADR_S2
        SLG_TADR_S2 = 0xb18
        SLG_TADR_S2_RSRC = 0xffe000
        SLG_TADR_S2_RSRC_OFFSET = 13
        SLG_TADR_S2_RSRC_RESET = 0x0
        SLG_TADR_S2_FUNC = 0x1fff
        SLG_TADR_S2_FUNC_OFFSET = 0
        SLG_TADR_S2_FUNC_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLG_AMSK_S2
        SLG_AMSK_S2 = 0xb1c
        SLG_AMSK_S2_RSRC = 0xffe000
        SLG_AMSK_S2_RSRC_OFFSET = 13
        SLG_AMSK_S2_RSRC_RESET = 0x0
        SLG_AMSK_S2_FUNC = 0x1fff
        SLG_AMSK_S2_FUNC_OFFSET = 0
        SLG_AMSK_S2_FUNC_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLG_DTRG_S2
        SLG_DTRG_S2 = 0xb20
        SLG_DTRG_S2_DATA = 0xffffffff
        SLG_DTRG_S2_DATA_OFFSET = 0
        SLG_DTRG_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLG_DMSK_S2
        SLG_DMSK_S2 = 0xb24
        SLG_DMSK_S2_MASK = 0xffffffff
        SLG_DMSK_S2_MASK_OFFSET = 0
        SLG_DMSK_S2_MASK_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_MAXIO_S2
        SST_MAXIO_S2 = 0xb40
        SST_MAXIO_S2_RST = 0x80000000
        SST_MAXIO_S2_RST_OFFSET = 31
        SST_MAXIO_S2_RST_RESET = 0x0
        SST_MAXIO_S2_RDACNT = 0x3ff0000
        SST_MAXIO_S2_RDACNT_OFFSET = 16
        SST_MAXIO_S2_RDACNT_RESET = 0x0
        SST_MAXIO_S2_INFCNT = 0x7ff
        SST_MAXIO_S2_INFCNT_OFFSET = 0
        SST_MAXIO_S2_INFCNT_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_MAXQ_S2
        SST_MAXQ_S2 = 0xb44
        SST_MAXQ_S2_HTIM = 0x7f0000
        SST_MAXQ_S2_HTIM_OFFSET = 16
        SST_MAXQ_S2_HTIM_RESET = 0x0
        SST_MAXQ_S2_WCNT = 0x3ff
        SST_MAXQ_S2_WCNT_OFFSET = 0
        SST_MAXQ_S2_WCNT_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_QCPU_S2
        SST_QCPU_S2 = 0xb50
        SST_QCPU_S2_OVF = 0x100000
        SST_QCPU_S2_OVF_OFFSET = 20
        SST_QCPU_S2_OVF_RESET = 0x0
        SST_QCPU_S2_CTR = 0xfffff
        SST_QCPU_S2_CTR_OFFSET = 0
        SST_QCPU_S2_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_QDSQ_S2
        SST_QDSQ_S2 = 0xb54
        SST_QDSQ_S2_OVF = 0x100000
        SST_QDSQ_S2_OVF_OFFSET = 20
        SST_QDSQ_S2_OVF_RESET = 0x0
        SST_QDSQ_S2_CTR = 0xfffff
        SST_QDSQ_S2_CTR_OFFSET = 0
        SST_QDSQ_S2_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_QSTP_S2
        SST_QSTP_S2 = 0xb58
        SST_QSTP_S2_OVF = 0x100000
        SST_QSTP_S2_OVF_OFFSET = 20
        SST_QSTP_S2_OVF_RESET = 0x0
        SST_QSTP_S2_CTR = 0xfffff
        SST_QSTP_S2_CTR_OFFSET = 0
        SST_QSTP_S2_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_QDMA_S2
        SST_QDMA_S2 = 0xb5c
        SST_QDMA_S2_OVF = 0x100000
        SST_QDMA_S2_OVF_OFFSET = 20
        SST_QDMA_S2_OVF_RESET = 0x0
        SST_QDMA_S2_CTR = 0xfffff
        SST_QDMA_S2_CTR_OFFSET = 0
        SST_QDMA_S2_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_DCPU_S2
        SST_DCPU_S2 = 0xb60
        SST_DCPU_S2_OVF = 0x100000
        SST_DCPU_S2_OVF_OFFSET = 20
        SST_DCPU_S2_OVF_RESET = 0x0
        SST_DCPU_S2_CTR = 0xfffff
        SST_DCPU_S2_CTR_OFFSET = 0
        SST_DCPU_S2_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_DDSQ_S2
        SST_DDSQ_S2 = 0xb64
        SST_DDSQ_S2_OVF = 0x100000
        SST_DDSQ_S2_OVF_OFFSET = 20
        SST_DDSQ_S2_OVF_RESET = 0x0
        SST_DDSQ_S2_CTR = 0xfffff
        SST_DDSQ_S2_CTR_OFFSET = 0
        SST_DDSQ_S2_CTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_DDMA_S2
        SST_DDMA_S2 = 0xb6c
        SST_DDMA_S2_OVF = 0x100000
        SST_DDMA_S2_OVF_OFFSET = 20
        SST_DDMA_S2_OVF_RESET = 0x0
        SST_DDMA_S2_QCTR = 0xfffff
        SST_DDMA_S2_QCTR_OFFSET = 0
        SST_DDMA_S2_QCTR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_INF_S2
        DBG_INF_S2 = 0xb80
        DBG_INF_S2_DATA = 0xffffffff
        DBG_INF_S2_DATA_OFFSET = 0
        DBG_INF_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_INF_P_S2
        DBG_INF_P_S2 = 0xb84
        DBG_INF_P_S2_ADR = 0x3ff
        DBG_INF_P_S2_ADR_OFFSET = 0
        DBG_INF_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_CMQ_S2
        DBG_CMQ_S2 = 0xb88
        DBG_CMQ_S2_DATA = 0xffffffff
        DBG_CMQ_S2_DATA_OFFSET = 0
        DBG_CMQ_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S2
        DBG_CMQ_P_S2 = 0xb8c
        DBG_CMQ_P_S2_ADR = 0x3ff
        DBG_CMQ_P_S2_ADR_OFFSET = 0
        DBG_CMQ_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_RDA_S2
        DBG_RDA_S2 = 0xb90
        DBG_RDA_S2_DATA = 0xffffffff
        DBG_RDA_S2_DATA_OFFSET = 0
        DBG_RDA_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_RDA_P_S2
        DBG_RDA_P_S2 = 0xb94
        DBG_RDA_P_S2_ADR = 0x3ff
        DBG_RDA_P_S2_ADR_OFFSET = 0
        DBG_RDA_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DSQ_S2
        DBG_DSQ_S2 = 0xba0
        DBG_DSQ_S2_DATA = 0xffffffff
        DBG_DSQ_S2_DATA_OFFSET = 0
        DBG_DSQ_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S2
        DBG_DSQ_P_S2 = 0xba4
        DBG_DSQ_P_S2_ADR = 0xff
        DBG_DSQ_P_S2_ADR_OFFSET = 0
        DBG_DSQ_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_STP_S2
        DBG_STP_S2 = 0xb98
        DBG_STP_S2_DATA = 0xffffffff
        DBG_STP_S2_DATA_OFFSET = 0
        DBG_STP_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_STP_P_S2
        DBG_STP_P_S2 = 0xb9c
        DBG_STP_P_S2_ADR = 0x1ff
        DBG_STP_P_S2_ADR_OFFSET = 0
        DBG_STP_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DTA_S2
        DBG_DTA_S2 = 0xba8
        DBG_DTA_S2_DATA = 0xffffffff
        DBG_DTA_S2_DATA_OFFSET = 0
        DBG_DTA_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DTA_P_S2
        DBG_DTA_P_S2 = 0xbac
        DBG_DTA_P_S2_ADR = 0x3ff
        DBG_DTA_P_S2_ADR_OFFSET = 0
        DBG_DTA_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DCPL_S2
        DBG_DCPL_S2 = 0xbb0
        DBG_DCPL_S2_DATA = 0xffffffff
        DBG_DCPL_S2_DATA_OFFSET = 0
        DBG_DCPL_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S2
        DBG_DCPL_P_S2 = 0xbb4
        DBG_DCPL_P_S2_ADR = 0x1fff
        DBG_DCPL_P_S2_ADR_OFFSET = 0
        DBG_DCPL_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DMRX_S2
        DBG_DMRX_S2 = 0xbb8
        DBG_DMRX_S2_DATA = 0xffffffff
        DBG_DMRX_S2_DATA_OFFSET = 0
        DBG_DMRX_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S2
        DBG_DMRX_P_S2 = 0xbbc
        DBG_DMRX_P_S2_ADR = 0x3ff
        DBG_DMRX_P_S2_ADR_OFFSET = 0
        DBG_DMRX_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_ICDC_S2
        DBG_ICDC_S2 = 0xbc0
        DBG_ICDC_S2_DATA = 0xffffffff
        DBG_ICDC_S2_DATA_OFFSET = 0
        DBG_ICDC_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S2
        DBG_ICDC_P_S2 = 0xbc4
        DBG_ICDC_P_S2_ADR = 0x1ff
        DBG_ICDC_P_S2_ADR_OFFSET = 0
        DBG_ICDC_P_S2_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_ISDC_S2
        DBG_ISDC_S2 = 0xbc8
        DBG_ISDC_S2_DATA = 0xffffffff
        DBG_ISDC_S2_DATA_OFFSET = 0
        DBG_ISDC_S2_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S2
        DBG_ISDC_P_S2 = 0xbcc
        DBG_ISDC_P_S2_ADR = 0x1ff
        DBG_ISDC_P_S2_ADR_OFFSET = 0
        DBG_ISDC_P_S2_ADR_RESET = 0x0
class SEG1 :
    class CPIN : #CPI_SegIF_Page0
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
        SBUS_CTL_REFRATE_WE = 0x80000
        SBUS_CTL_REFRATE_WE_OFFSET = 19
        SBUS_CTL_REFRATE = 0x70000
        SBUS_CTL_REFRATE_OFFSET = 16
        SBUS_CTL_REFRATE_RESET = 0x0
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
        SBUS_CTL_EEVL_WE = 0x400
        SBUS_CTL_EEVL_WE_OFFSET = 10
        SBUS_CTL_EEVL_WE_RESET = 0x0
        SBUS_CTL_EEVL = 0x300
        SBUS_CTL_EEVL_OFFSET = 8
        SBUS_CTL_EEVL_RESET = 0x0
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
        SBUS_STAT_REF = 0x800
        SBUS_STAT_REF_OFFSET = 11
        SBUS_STAT_REF_RESET = 0x0
        SBUS_STAT_RATE = 0x400
        SBUS_STAT_RATE_OFFSET = 10
        SBUS_STAT_RATE_RESET = 0x0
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
        # Definitions for CPI_SegIF_Page0::DSQ_CTL
        DSQ_CTL = 0x30
        DSQ_CTL_FL_MF = 0x10000000
        DSQ_CTL_FL_MF_OFFSET = 28
        DSQ_CTL_FL_MF_RESET = 0x0
        DSQ_CTL_DMAEN_WE = 0x8000000
        DSQ_CTL_DMAEN_WE_OFFSET = 27
        DSQ_CTL_DMAEN_WE_RESET = 0x0
        DSQ_CTL_DMAEN = 0x4000000
        DSQ_CTL_DMAEN_OFFSET = 26
        DSQ_CTL_DMAEN_RESET = 0x0
        DSQ_CTL_EN_WE = 0x2000000
        DSQ_CTL_EN_WE_OFFSET = 25
        DSQ_CTL_EN_WE_RESET = 0x0
        DSQ_CTL_EN = 0x1000000
        DSQ_CTL_EN_OFFSET = 24
        DSQ_CTL_EN_RESET = 0x0
        DSQ_CTL_OFST_WE = 0x200000
        DSQ_CTL_OFST_WE_OFFSET = 21
        DSQ_CTL_OFST_WE_RESET = 0x0
        DSQ_CTL_OFST = 0x1fffff
        DSQ_CTL_OFST_OFFSET = 0
        DSQ_CTL_OFST_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DSQ_STAT
        DSQ_STAT = 0x34
        DSQ_STAT_MF_UF = 0x4000000
        DSQ_STAT_MF_UF_OFFSET = 26
        DSQ_STAT_MF_UF_RESET = 0x0
        DSQ_STAT_P0RD_ER = 0x2000000
        DSQ_STAT_P0RD_ER_OFFSET = 25
        DSQ_STAT_P0RD_ER_RESET = 0x0
        DSQ_STAT_P0WR_ER = 0x1000000
        DSQ_STAT_P0WR_ER_OFFSET = 24
        DSQ_STAT_P0WR_ER_RESET = 0x0
        DSQ_STAT_LEF3 = 0x800000
        DSQ_STAT_LEF3_OFFSET = 23
        DSQ_STAT_LEF3_RESET = 0x0
        DSQ_STAT_LEF2 = 0x400000
        DSQ_STAT_LEF2_OFFSET = 22
        DSQ_STAT_LEF2_RESET = 0x0
        DSQ_STAT_LEF1 = 0x200000
        DSQ_STAT_LEF1_OFFSET = 21
        DSQ_STAT_LEF1_RESET = 0x0
        DSQ_STAT_LEF0 = 0x100000
        DSQ_STAT_LEF0_OFFSET = 20
        DSQ_STAT_LEF0_RESET = 0x0
        DSQ_STAT_EF3 = 0x80000
        DSQ_STAT_EF3_OFFSET = 19
        DSQ_STAT_EF3_RESET = 0x0
        DSQ_STAT_EF2 = 0x40000
        DSQ_STAT_EF2_OFFSET = 18
        DSQ_STAT_EF2_RESET = 0x0
        DSQ_STAT_EF1 = 0x20000
        DSQ_STAT_EF1_OFFSET = 17
        DSQ_STAT_EF1_RESET = 0x0
        DSQ_STAT_EF0 = 0x10000
        DSQ_STAT_EF0_OFFSET = 16
        DSQ_STAT_EF0_RESET = 0x0
        DSQ_STAT_TOST = 0xc000
        DSQ_STAT_TOST_OFFSET = 14
        DSQ_STAT_CRST = 0x3000
        DSQ_STAT_CRST_OFFSET = 12
        DSQ_STAT_CRST_RESET = 0x0
        DSQ_STAT_T2ST = 0xc00
        DSQ_STAT_T2ST_OFFSET = 10
        DSQ_STAT_T2ST_RESET = 0x0
        DSQ_STAT_T1ST = 0x300
        DSQ_STAT_T1ST_OFFSET = 8
        DSQ_STAT_T1ST_RESET = 0x0
        DSQ_STAT_HCND = 0xf0
        DSQ_STAT_HCND_OFFSET = 4
        DSQ_STAT_HCND_RESET = 0x0
        DSQ_STAT_SQ_ERR = 0x8
        DSQ_STAT_SQ_ERR_OFFSET = 3
        DSQ_STAT_SQ_ERR_RESET = 0x0
        DSQ_STAT_MF_OF = 0x4
        DSQ_STAT_MF_OF_OFFSET = 2
        DSQ_STAT_MF_OF_RESET = 0x0
        DSQ_STAT_MFC_OF = 0x2
        DSQ_STAT_MFC_OF_OFFSET = 1
        DSQ_STAT_MFC_OF_RESET = 0x0
        DSQ_STAT_BSY = 0x1
        DSQ_STAT_BSY_OFFSET = 0
        DSQ_STAT_BSY_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DSQ_BASE
        DSQ_BASE = 0x38
        DSQ_BASE_BNK_WE = 0x4000000
        DSQ_BASE_BNK_WE_OFFSET = 26
        DSQ_BASE_BNK_WE_RESET = 0x0
        DSQ_BASE_BNK = 0x3800000
        DSQ_BASE_BNK_OFFSET = 23
        DSQ_BASE_BNK_RESET = 0x0
        DSQ_BASE_OFST_WE = 0x400000
        DSQ_BASE_OFST_WE_OFFSET = 22
        DSQ_BASE_OFST_WE_RESET = 0x0
        DSQ_BASE_OFST = 0x3ffffe
        DSQ_BASE_OFST_OFFSET = 1
        DSQ_BASE_OFST_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DSQ_MCTR
        DSQ_MCTR = 0x3c
        DSQ_MCTR_CNT = 0xffffff
        DSQ_MCTR_CNT_OFFSET = 0
        DSQ_MCTR_CNT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DSQ_MFIFO
        DSQ_MFIFO = 0x40
        DSQ_MFIFO_DAT = 0xffffffff
        DSQ_MFIFO_DAT_OFFSET = 0
        DSQ_MFIFO_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DSQ_MFIFO_P
        DSQ_MFIFO_P = 0x44
        DSQ_MFIFO_P_WCNT = 0x1ff0000
        DSQ_MFIFO_P_WCNT_OFFSET = 16
        DSQ_MFIFO_P_WCNT_RESET = 0x0
        DSQ_MFIFO_P_ADR = 0xff
        DSQ_MFIFO_P_ADR_OFFSET = 0
        DSQ_MFIFO_P_ADR_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DSQ_MEM
        DSQ_MEM = 0x48
        DSQ_MEM_DAT = 0xffffffff
        DSQ_MEM_DAT_OFFSET = 0
        DSQ_MEM_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::DSQ_MEM_P
        DSQ_MEM_P = 0x4c
        DSQ_MEM_P_BNK = 0x1c00000
        DSQ_MEM_P_BNK_OFFSET = 22
        DSQ_MEM_P_BNK_RESET = 0x0
        DSQ_MEM_P_ADR = 0x3fffff
        DSQ_MEM_P_ADR_OFFSET = 0
        DSQ_MEM_P_ADR_RESET = 0x0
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
        # Definitions for CPI_SegIF_Page0::EVDSQ
        EVDSQ = 0xd0
        EVDSQ_PTR_WE = 0x8000
        EVDSQ_PTR_WE_OFFSET = 15
        EVDSQ_PTR_WE_RESET = 0x0
        EVDSQ_PTR = 0x6000
        EVDSQ_PTR_OFFSET = 13
        EVDSQ_PTR_RESET = 0x0
        EVDSQ_OPC_WE = 0x1000
        EVDSQ_OPC_WE_OFFSET = 12
        EVDSQ_OPC_WE_RESET = 0x0
        EVDSQ_OPC = 0xf00
        EVDSQ_OPC_OFFSET = 8
        EVDSQ_OPC_RESET = 0x0
        EVDSQ_EV = 0xff
        EVDSQ_EV_OFFSET = 0
        EVDSQ_EV_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::EVMAP
        EVMAP = 0xd4
        EVMAP_PTR_WE = 0x10000000
        EVMAP_PTR_WE_OFFSET = 28
        EVMAP_PTR_WE_RESET = 0x0
        EVMAP_OUT = 0x8000000
        EVMAP_OUT_OFFSET = 27
        EVMAP_OUT_RESET = 0x0
        EVMAP_PTR = 0x7000000
        EVMAP_PTR_OFFSET = 24
        EVMAP_PTR_RESET = 0x0
        EVMAP_OPID_WE = 0x100000
        EVMAP_OPID_WE_OFFSET = 20
        EVMAP_OPID_WE_RESET = 0x0
        EVMAP_OPID = 0xff000
        EVMAP_OPID_OFFSET = 12
        EVMAP_OPID_RESET = 0x0
        EVMAP_SHRID = 0x700
        EVMAP_SHRID_OFFSET = 8
        EVMAP_SHRID_RESET = 0x0
        EVMAP_EV_WE = 0x8
        EVMAP_EV_WE_OFFSET = 3
        EVMAP_EV_WE_RESET = 0x0
        EVMAP_EV = 0x7
        EVMAP_EV_OFFSET = 0
        EVMAP_EV_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::EVGEN
        EVGEN = 0xd8
        EVGEN_FRM_WE = 0x2000000
        EVGEN_FRM_WE_OFFSET = 25
        EVGEN_FRM = 0x1000000
        EVGEN_FRM_OFFSET = 24
        EVGEN_FRM_RESET = 0x0
        EVGEN_DONE_WE = 0x800000
        EVGEN_DONE_WE_OFFSET = 23
        EVGEN_DONE_WE_RESET = 0x0
        EVGEN_DONE = 0x300000
        EVGEN_DONE_OFFSET = 20
        EVGEN_DONE_RESET = 0x0
        EVGEN_EV_WE = 0x10000
        EVGEN_EV_WE_OFFSET = 16
        EVGEN_EV_WE_RESET = 0x0
        EVGEN_LEV = 0xff00
        EVGEN_LEV_OFFSET = 8
        EVGEN_LEV_RESET = 0x0
        EVGEN_EV = 0xff
        EVGEN_EV_OFFSET = 0
        EVGEN_EV_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::EVTRG_DLY
        EVTRG_DLY = 0xdc
        EVTRG_DLY_ENEVA_WE = 0x80
        EVTRG_DLY_ENEVA_WE_OFFSET = 7
        EVTRG_DLY_ENEVA = 0x40
        EVTRG_DLY_ENEVA_OFFSET = 6
        EVTRG_DLY_ENEVA_RESET = 0x0
        EVTRG_DLY_SCDLY_WE = 0x20
        EVTRG_DLY_SCDLY_WE_OFFSET = 5
        EVTRG_DLY_SCDLY = 0x1f
        EVTRG_DLY_SCDLY_OFFSET = 0
        EVTRG_DLY_SCDLY_RESET = 0x0
 
        #class CPIN : #CPI_SegRemote_Page0
        # Definitions for CPI_SegRemote_Page0::EVRGEN
        EVRGEN = 0xe0
        EVRGEN_FLDBG = 0x1000000
        EVRGEN_FLDBG_OFFSET = 24
        EVRGEN_DONE_WE = 0x800000
        EVRGEN_DONE_WE_OFFSET = 23
        EVRGEN_DONE_WE_RESET = 0x0
        EVRGEN_DONE = 0x300000
        EVRGEN_DONE_OFFSET = 20
        EVRGEN_DONE_RESET = 0x0
        EVRGEN_EV_WE = 0x10000
        EVRGEN_EV_WE_OFFSET = 16
        EVRGEN_EV_WE_RESET = 0x0
        EVRGEN_LEV = 0xff00
        EVRGEN_LEV_OFFSET = 8
        EVRGEN_LEV_RESET = 0x0
        EVRGEN_EV = 0xff
        EVRGEN_EV_OFFSET = 0
        EVRGEN_EV_RESET = 0x0
        # Definitions for CPI_SegRemote_Page0::EVRDBG
        EVRDBG = 0xe4
        EVRDBG_ALGN_EN = 0x80000000
        EVRDBG_ALGN_EN_OFFSET = 31
        EVRDBG_ALGN_EN_RESET = 0x0
        EVRDBG_FRC_WE = 0x40000000
        EVRDBG_FRC_WE_OFFSET = 30
        EVRDBG_FRC = 0x20000000
        EVRDBG_FRC_OFFSET = 29
        EVRDBG_FRC_RESET = 0x0
        EVRDBG_XDAT = 0x1f800000
        EVRDBG_XDAT_OFFSET = 23
        EVRDBG_FAIL = 0x300000
        EVRDBG_FAIL_OFFSET = 20
        EVRDBG_FAIL_RESET = 0x0
        EVRDBG_OPC = 0xf0000
        EVRDBG_OPC_OFFSET = 16
        EVRDBG_OPC_RESET = 0x0
        EVRDBG_OPR = 0xff00
        EVRDBG_OPR_OFFSET = 8
        EVRDBG_OPR_RESET = 0x0
        EVRDBG_EV = 0xff
        EVRDBG_EV_OFFSET = 0
        EVRDBG_EV_RESET = 0x0
        # Definitions for CPI_SegRemote_Page0::SBUS_LFSR
        SBUS_LFSR = 0xe8
        SBUS_LFSR_SEED = 0xffffffff
        SBUS_LFSR_SEED_OFFSET = 0
        SBUS_LFSR_SEED_RESET = 0x0
        # Definitions for CPI_SegRemote_Page0::SBUS_LFSRU
        SBUS_LFSRU = 0xec
        SBUS_LFSRU_SEED = 0xffffffff
        SBUS_LFSRU_SEED_OFFSET = 0
        SBUS_LFSRU_SEED_RESET = 0x0
        # Definitions for CPI_SegRemote_Page0::RSRC_MSK
        RSRC_MSK = 0xf0
        RSRC_MSK_DATA = 0xffffffff
        RSRC_MSK_DATA_OFFSET = 0
        RSRC_MSK_DATA_RESET = 0x0
        # Definitions for CPI_SegRemote_Page0::RSRC_MSK_P
        RSRC_MSK_P = 0xf4
        RSRC_MSK_P_RM_EXT = 0x7000000
        RSRC_MSK_P_RM_EXT_OFFSET = 24
        RSRC_MSK_P_RM_EXT_RESET = 0x0
        RSRC_MSK_P_RM_WR = 0x800000
        RSRC_MSK_P_RM_WR_OFFSET = 23
        RSRC_MSK_P_RM_WR_RESET = 0x0
        RSRC_MSK_P_RM_RD = 0x400000
        RSRC_MSK_P_RM_RD_OFFSET = 22
        RSRC_MSK_P_RM_RD_RESET = 0x0
        RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000
        RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21
        RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000
        RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19
        RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0
        RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000
        RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18
        RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0
        RSRC_MSK_P_MAXR = 0x3ff00
        RSRC_MSK_P_MAXR_OFFSET = 8
        RSRC_MSK_P_MAXR_RESET = 0x0
        RSRC_MSK_P_CLR = 0x80
        RSRC_MSK_P_CLR_OFFSET = 7
        RSRC_MSK_P_CLR_RESET = 0x0
        RSRC_MSK_P_ADR_WE = 0x40
        RSRC_MSK_P_ADR_WE_OFFSET = 6
        RSRC_MSK_P_ADR_WE_RESET = 0x0
        RSRC_MSK_P_ADR = 0x3f
        RSRC_MSK_P_ADR_OFFSET = 0
        RSRC_MSK_P_ADR_RESET = 0x0
        # Definitions for CPI_SegRemote_Page0::FPGA_DIAG
        FPGA_DIAG = 0xf8
        FPGA_DIAG_B3 = 0xff000000
        FPGA_DIAG_B3_OFFSET = 24
        FPGA_DIAG_B3_RESET = 0x0
        FPGA_DIAG_B2 = 0xff0000
        FPGA_DIAG_B2_OFFSET = 16
        FPGA_DIAG_B2_RESET = 0x0
        FPGA_DIAG_B1 = 0xff00
        FPGA_DIAG_B1_OFFSET = 8
        FPGA_DIAG_B1_RESET = 0x0
        FPGA_DIAG_N1 = 0xf0
        FPGA_DIAG_N1_OFFSET = 4
        FPGA_DIAG_N1_RESET = 0x0
        FPGA_DIAG_N0 = 0xf
        FPGA_DIAG_N0_OFFSET = 0
        FPGA_DIAG_N0_RESET = 0x0
        # Definitions for CPI_SegRemote_Page0::FPGA_REV
        FPGA_REV = 0xfc
        FPGA_REV_MAJOR = 0xff0000
        FPGA_REV_MAJOR_OFFSET = 16
        FPGA_REV_MINOR = 0xff00
        FPGA_REV_MINOR_OFFSET = 8
        FPGA_REV_REV = 0xff
        FPGA_REV_REV_OFFSET = 0
 
        #class CPIN : #CPI_SegIF_Serial
        # Definitions for CPI_SegIF_Serial::I2C_CSR
        I2C_CSR = 0x70
        I2C_CSR_BUSY = 0x80000000
        I2C_CSR_BUSY_OFFSET = 31
        I2C_CSR_BUSY_RESET = 0x0
        I2C_CSR_ACT_IDLE = 0x40000000
        I2C_CSR_ACT_IDLE_OFFSET = 30
        I2C_CSR_ACT_IDLE_RESET = 0x0
        I2C_CSR_RSC_BUSY = 0x20000000
        I2C_CSR_RSC_BUSY_OFFSET = 29
        I2C_CSR_RSC_BUSY_RESET = 0x0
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
        SPI_CSR_HALF_SPEED = 0x8
        SPI_CSR_HALF_SPEED_OFFSET = 3
        SPI_CSR_HALF_SPEED_RESET = 0x0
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
    class HAWK : #DPS_FPGA_Common_Page1
        # Definitions for DPS_FPGA_Common_Page1::FPGA_BUILD_DATE
        FPGA_BUILD_DATE = 0x104
        FPGA_BUILD_DATE_YEAR = 0xff0000
        FPGA_BUILD_DATE_YEAR_OFFSET = 16
        FPGA_BUILD_DATE_MONTH = 0xff00
        FPGA_BUILD_DATE_MONTH_OFFSET = 8
        FPGA_BUILD_DATE_DAY = 0xff
        FPGA_BUILD_DATE_DAY_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::FPGA_STATUS
        FPGA_STATUS = 0x110
        FPGA_STATUS_PWR_OVLD_LATCHED_WE = 0x4000000
        FPGA_STATUS_PWR_OVLD_LATCHED_WE_OFFSET = 26
        FPGA_STATUS_PWR_OVLD_LATCHED_WE_RESET = 0x0
        FPGA_STATUS_DPS_FULL_WE = 0x100000
        FPGA_STATUS_DPS_FULL_WE_OFFSET = 20
        FPGA_STATUS_DPS_FULL_WE_RESET = 0x0
        FPGA_STATUS_EVNT_OVLD_WE = 0x80000
        FPGA_STATUS_EVNT_OVLD_WE_OFFSET = 19
        FPGA_STATUS_EVNT_OVLD_WE_RESET = 0x0
        FPGA_STATUS_MULTI_MEAS_BUSY = 0x1000
        FPGA_STATUS_MULTI_MEAS_BUSY_OFFSET = 12
        FPGA_STATUS_WAVE_BUSY = 0x800
        FPGA_STATUS_WAVE_BUSY_OFFSET = 11
        FPGA_STATUS_PWR_OVLD_LATCHED = 0x400
        FPGA_STATUS_PWR_OVLD_LATCHED_OFFSET = 10
        FPGA_STATUS_DDR2_HF = 0x200
        FPGA_STATUS_DDR2_HF_OFFSET = 9
        FPGA_STATUS_DDR2_RW_ERR = 0x100
        FPGA_STATUS_DDR2_RW_ERR_OFFSET = 8
        FPGA_STATUS_PCL_ALM = 0x80
        FPGA_STATUS_PCL_ALM_OFFSET = 7
        FPGA_STATUS_DPS_ALM = 0x40
        FPGA_STATUS_DPS_ALM_OFFSET = 6
        FPGA_STATUS_PWR_OVLD = 0x20
        FPGA_STATUS_PWR_OVLD_OFFSET = 5
        FPGA_STATUS_DPS_FULL = 0x10
        FPGA_STATUS_DPS_FULL_OFFSET = 4
        FPGA_STATUS_EVNT_OVLD = 0x8
        FPGA_STATUS_EVNT_OVLD_OFFSET = 3
        FPGA_STATUS_TMU_BSY = 0x4
        FPGA_STATUS_TMU_BSY_OFFSET = 2
        FPGA_STATUS_DPS_BSY = 0x2
        FPGA_STATUS_DPS_BSY_OFFSET = 1
        FPGA_STATUS_MOD_BSY = 0x1
        FPGA_STATUS_MOD_BSY_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::RESET_AD5560
        RESET_AD5560 = 0x114
        RESET_AD5560_RESET_WE = 0x10000
        RESET_AD5560_RESET_WE_OFFSET = 16
        RESET_AD5560_RESET_WE_RESET = 0x0
        RESET_AD5560_RESET = 0x1
        RESET_AD5560_RESET_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::DPS_ALARM_1
        DPS_ALARM_1 = 0x140
        DPS_ALARM_1_ALM = 0xffffffff
        DPS_ALARM_1_ALM_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::DPS_ALARM_2
        DPS_ALARM_2 = 0x144
        DPS_ALARM_2_ALM = 0xff
        DPS_ALARM_2_ALM_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::PCL_ALARM
        PCL_ALARM = 0x148
        PCL_ALARM_ALM9 = 0x200
        PCL_ALARM_ALM9_OFFSET = 9
        PCL_ALARM_ALM8 = 0x100
        PCL_ALARM_ALM8_OFFSET = 8
        PCL_ALARM_ALM7 = 0x80
        PCL_ALARM_ALM7_OFFSET = 7
        PCL_ALARM_ALM6 = 0x40
        PCL_ALARM_ALM6_OFFSET = 6
        PCL_ALARM_ALM5 = 0x20
        PCL_ALARM_ALM5_OFFSET = 5
        PCL_ALARM_ALM4 = 0x10
        PCL_ALARM_ALM4_OFFSET = 4
        PCL_ALARM_ALM3 = 0x8
        PCL_ALARM_ALM3_OFFSET = 3
        PCL_ALARM_ALM2 = 0x4
        PCL_ALARM_ALM2_OFFSET = 2
        PCL_ALARM_ALM1 = 0x2
        PCL_ALARM_ALM1_OFFSET = 1
        PCL_ALARM_ALM0 = 0x1
        PCL_ALARM_ALM0_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::EVENT_TIMER
        EVENT_TIMER = 0x160
        EVENT_TIMER_VAL = 0xffffffff
        EVENT_TIMER_VAL_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::TEST_REG
        TEST_REG = 0x170
        TEST_REG_VAL = 0xffffffff
        TEST_REG_VAL_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::SEG_DIAG
        SEG_DIAG = 0x174
        SEG_DIAG_VAL = 0xffffffff
        SEG_DIAG_VAL_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::BUSY_FLAGS
        BUSY_FLAGS = 0x178
        BUSY_FLAGS_TMU_BUSY = 0x40
        BUSY_FLAGS_TMU_BUSY_OFFSET = 6
        BUSY_FLAGS_DDR2_BUSY = 0x20
        BUSY_FLAGS_DDR2_BUSY_OFFSET = 5
        BUSY_FLAGS_BLK4_BUSY = 0x10
        BUSY_FLAGS_BLK4_BUSY_OFFSET = 4
        BUSY_FLAGS_BLK3_BUSY = 0x8
        BUSY_FLAGS_BLK3_BUSY_OFFSET = 3
        BUSY_FLAGS_BLK2_BUSY = 0x4
        BUSY_FLAGS_BLK2_BUSY_OFFSET = 2
        BUSY_FLAGS_BLK1_BUSY = 0x2
        BUSY_FLAGS_BLK1_BUSY_OFFSET = 1
        BUSY_FLAGS_BLK0_BUSY = 0x1
        BUSY_FLAGS_BLK0_BUSY_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::DPS_ADC_CONFIG
        DPS_ADC_CONFIG = 0x180
        DPS_ADC_CONFIG_OS_WE = 0x70000
        DPS_ADC_CONFIG_OS_WE_OFFSET = 16
        DPS_ADC_CONFIG_OS_WE_RESET = 0x0
        DPS_ADC_CONFIG_OS = 0x7
        DPS_ADC_CONFIG_OS_OFFSET = 0
        # Definitions for DPS_FPGA_Common_Page1::PCL_ADC_CONFIG
        PCL_ADC_CONFIG = 0x184
        PCL_ADC_CONFIG_RANGE_WE = 0x80000
        PCL_ADC_CONFIG_RANGE_WE_OFFSET = 19
        PCL_ADC_CONFIG_RANGE_WE_RESET = 0x0
        PCL_ADC_CONFIG_OS_WE = 0x70000
        PCL_ADC_CONFIG_OS_WE_OFFSET = 16
        PCL_ADC_CONFIG_OS_WE_RESET = 0x0
        PCL_ADC_CONFIG_RANGE = 0x8
        PCL_ADC_CONFIG_RANGE_OFFSET = 3
        PCL_ADC_CONFIG_RANGE_RESET = 0x0
        PCL_ADC_CONFIG_OS = 0x7
        PCL_ADC_CONFIG_OS_OFFSET = 0
        PCL_ADC_CONFIG_OS_RESET = 0x0
 
        #class HAWK : #DDR2_Memory_Page2
        # Definitions for DDR2_Memory_Page2::DDR_SOURCE_POINTER
        DDR_SOURCE_POINTER = 0x200
        DDR_SOURCE_POINTER_RESOURCES = "0-39"
        DDR_SOURCE_POINTER_ADR = 0xffff
        DDR_SOURCE_POINTER_ADR_OFFSET = 0
        DDR_SOURCE_POINTER_ADR_RESET = 0x0
        # Definitions for DDR2_Memory_Page2::DDR_STATUS
        DDR_STATUS = 0x204
        DDR_STATUS_RESOURCES = "0-39"
        DDR_STATUS_SRC_ERROR_WE = 0x1000000
        DDR_STATUS_SRC_ERROR_WE_OFFSET = 24
        DDR_STATUS_SRC_ERROR_WE_RESET = 0x0
        DDR_STATUS_SRC_OVERFLOW_WE = 0x800000
        DDR_STATUS_SRC_OVERFLOW_WE_OFFSET = 23
        DDR_STATUS_SRC_OVERFLOW_WE_RESET = 0x0
        DDR_STATUS_CAP_WR_ERROR_WE = 0x400000
        DDR_STATUS_CAP_WR_ERROR_WE_OFFSET = 22
        DDR_STATUS_CAP_WR_ERROR_WE_RESET = 0x0
        DDR_STATUS_CAP_WR_UNDERRUN_WE = 0x200000
        DDR_STATUS_CAP_WR_UNDERRUN_WE_OFFSET = 21
        DDR_STATUS_CAP_WR_UNDERRUN_WE_RESET = 0x0
        DDR_STATUS_WR_ERROR_WE = 0x100000
        DDR_STATUS_WR_ERROR_WE_OFFSET = 20
        DDR_STATUS_WR_ERROR_WE_RESET = 0x0
        DDR_STATUS_WR_UNDERRUN_WE = 0x80000
        DDR_STATUS_WR_UNDERRUN_WE_OFFSET = 19
        DDR_STATUS_WR_UNDERRUN_WE_RESET = 0x0
        DDR_STATUS_RD_ERROR_WE = 0x40000
        DDR_STATUS_RD_ERROR_WE_OFFSET = 18
        DDR_STATUS_RD_ERROR_WE_RESET = 0x0
        DDR_STATUS_RD_OVERFLOW_WE = 0x20000
        DDR_STATUS_RD_OVERFLOW_WE_OFFSET = 17
        DDR_STATUS_RD_OVERFLOW_WE_RESET = 0x0
        DDR_STATUS_SRC_ERROR = 0x100
        DDR_STATUS_SRC_ERROR_OFFSET = 8
        DDR_STATUS_SRC_ERROR_RESET = 0x0
        DDR_STATUS_SRC_OVERFLOW = 0x80
        DDR_STATUS_SRC_OVERFLOW_OFFSET = 7
        DDR_STATUS_SRC_OVERFLOW_RESET = 0x0
        DDR_STATUS_CAP_WR_ERROR = 0x40
        DDR_STATUS_CAP_WR_ERROR_OFFSET = 6
        DDR_STATUS_CAP_WR_ERROR_RESET = 0x0
        DDR_STATUS_CAP_WR_UNDERRUN = 0x20
        DDR_STATUS_CAP_WR_UNDERRUN_OFFSET = 5
        DDR_STATUS_CAP_WR_UNDERRUN_RESET = 0x0
        DDR_STATUS_WR_ERROR = 0x10
        DDR_STATUS_WR_ERROR_OFFSET = 4
        DDR_STATUS_WR_ERROR_RESET = 0x0
        DDR_STATUS_WR_UNDERRUN = 0x8
        DDR_STATUS_WR_UNDERRUN_OFFSET = 3
        DDR_STATUS_WR_UNDERRUN_RESET = 0x0
        DDR_STATUS_RD_ERROR = 0x4
        DDR_STATUS_RD_ERROR_OFFSET = 2
        DDR_STATUS_RD_ERROR_RESET = 0x0
        DDR_STATUS_RD_OVERFLOW = 0x2
        DDR_STATUS_RD_OVERFLOW_OFFSET = 1
        DDR_STATUS_RD_OVERFLOW_RESET = 0x0
        DDR_STATUS_BUSY = 0x1
        DDR_STATUS_BUSY_OFFSET = 0
        DDR_STATUS_BUSY_RESET = 0x0
        # Definitions for DDR2_Memory_Page2::SOURCE_MEMORY_DATA
        SOURCE_MEMORY_DATA = 0x210
        SOURCE_MEMORY_DATA_RESOURCES = "0-39"
        SOURCE_MEMORY_DATA_VAL = 0xffffffff
        SOURCE_MEMORY_DATA_VAL_OFFSET = 0
        # Definitions for DDR2_Memory_Page2::DDR_CAPTURE_POINTER
        DDR_CAPTURE_POINTER = 0x280
        DDR_CAPTURE_POINTER_RESOURCES = "0-39"
        DDR_CAPTURE_POINTER_ADR = 0xffff
        DDR_CAPTURE_POINTER_ADR_OFFSET = 0
        DDR_CAPTURE_POINTER_ADR_RESET = 0x0
        # Definitions for DDR2_Memory_Page2::CAPTURE_MEMORY_DATA
        CAPTURE_MEMORY_DATA = 0x290
        CAPTURE_MEMORY_DATA_RESOURCES = "0-39"
        CAPTURE_MEMORY_DATA_M_MODE = 0xc0000000
        CAPTURE_MEMORY_DATA_M_MODE_OFFSET = 30
        CAPTURE_MEMORY_DATA_RANGE = 0x38000000
        CAPTURE_MEMORY_DATA_RANGE_OFFSET = 27
        CAPTURE_MEMORY_DATA_ADC_OVLD = 0x4000000
        CAPTURE_MEMORY_DATA_ADC_OVLD_OFFSET = 26
        CAPTURE_MEMORY_DATA_ADC_ERROR = 0x2000000
        CAPTURE_MEMORY_DATA_ADC_ERROR_OFFSET = 25
        CAPTURE_MEMORY_DATA_PCL_ERROR = 0x1000000
        CAPTURE_MEMORY_DATA_PCL_ERROR_OFFSET = 24
        CAPTURE_MEMORY_DATA_M_VAL = 0xffffff
        CAPTURE_MEMORY_DATA_M_VAL_OFFSET = 0
 
        #class HAWK : #AD5560_REGS
        # Definitions for AD5560_REGS::AD5560_NOP
        AD5560_NOP = 0x400
        AD5560_NOP_RESOURCES = "0-39"
        AD5560_NOP_VAL = 0xffff
        AD5560_NOP_VAL_OFFSET = 0
        AD5560_NOP_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_SYS_CTRL
        AD5560_SYS_CTRL = 0x404
        AD5560_SYS_CTRL_RESOURCES = "0-39"
        AD5560_SYS_CTRL_TMP_WE = 0xc0000000
        AD5560_SYS_CTRL_TMP_WE_OFFSET = 30
        AD5560_SYS_CTRL_TMP_WE_RESET = 0x0
        AD5560_SYS_CTRL_GAIN_WE = 0x30000000
        AD5560_SYS_CTRL_GAIN_WE_OFFSET = 28
        AD5560_SYS_CTRL_GAIN_WE_RESET = 0x0
        AD5560_SYS_CTRL_FINGND_WE = 0x8000000
        AD5560_SYS_CTRL_FINGND_WE_OFFSET = 27
        AD5560_SYS_CTRL_FINGND_WE_RESET = 0x0
        AD5560_SYS_CTRL_CPO_WE = 0x4000000
        AD5560_SYS_CTRL_CPO_WE_OFFSET = 26
        AD5560_SYS_CTRL_CPO_WE_RESET = 0x0
        AD5560_SYS_CTRL_PD_WE = 0x2000000
        AD5560_SYS_CTRL_PD_WE_OFFSET = 25
        AD5560_SYS_CTRL_PD_WE_RESET = 0x0
        AD5560_SYS_CTRL_LOAD_WE = 0x1800000
        AD5560_SYS_CTRL_LOAD_WE_OFFSET = 23
        AD5560_SYS_CTRL_LOAD_WE_RESET = 0x0
        AD5560_SYS_CTRL_TMP = 0xc000
        AD5560_SYS_CTRL_TMP_OFFSET = 14
        AD5560_SYS_CTRL_TMP_RESET = 0x0
        AD5560_SYS_CTRL_GAIN = 0x3000
        AD5560_SYS_CTRL_GAIN_OFFSET = 12
        AD5560_SYS_CTRL_GAIN_RESET = 0x0
        AD5560_SYS_CTRL_FINGND = 0x800
        AD5560_SYS_CTRL_FINGND_OFFSET = 11
        AD5560_SYS_CTRL_FINGND_RESET = 0x0
        AD5560_SYS_CTRL_CPO = 0x400
        AD5560_SYS_CTRL_CPO_OFFSET = 10
        AD5560_SYS_CTRL_CPO_RESET = 0x0
        AD5560_SYS_CTRL_PD = 0x200
        AD5560_SYS_CTRL_PD_OFFSET = 9
        AD5560_SYS_CTRL_PD_RESET = 0x0
        AD5560_SYS_CTRL_LOAD = 0x180
        AD5560_SYS_CTRL_LOAD_OFFSET = 7
        AD5560_SYS_CTRL_LOAD_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_DPS_REG1
        AD5560_DPS_REG1 = 0x408
        AD5560_DPS_REG1_RESOURCES = "0-39"
        AD5560_DPS_REG1_SW_INH_WE = 0x80000000
        AD5560_DPS_REG1_SW_INH_WE_OFFSET = 31
        AD5560_DPS_REG1_SW_INH_WE_RESET = 0x0
        AD5560_DPS_REG1_R14_WE = 0x40000000
        AD5560_DPS_REG1_R14_WE_OFFSET = 30
        AD5560_DPS_REG1_R14_WE_RESET = 0x0
        AD5560_DPS_REG1_I_WE = 0x38000000
        AD5560_DPS_REG1_I_WE_OFFSET = 27
        AD5560_DPS_REG1_I_WE_RESET = 0x0
        AD5560_DPS_REG1_CMP_WE = 0x6000000
        AD5560_DPS_REG1_CMP_WE_OFFSET = 25
        AD5560_DPS_REG1_CMP_WE_RESET = 0x0
        AD5560_DPS_REG1_ME_WE = 0x1e00000
        AD5560_DPS_REG1_ME_WE_OFFSET = 21
        AD5560_DPS_REG1_ME_WE_RESET = 0x0
        AD5560_DPS_REG1_CLEN_WE = 0x100000
        AD5560_DPS_REG1_CLEN_WE_OFFSET = 20
        AD5560_DPS_REG1_CLEN_WE_RESET = 0x0
        AD5560_DPS_REG1_SW_INH = 0x8000
        AD5560_DPS_REG1_SW_INH_OFFSET = 15
        AD5560_DPS_REG1_SW_INH_RESET = 0x0
        AD5560_DPS_REG1_R14 = 0x4000
        AD5560_DPS_REG1_R14_OFFSET = 14
        AD5560_DPS_REG1_R14_RESET = 0x0
        AD5560_DPS_REG1_I = 0x3800
        AD5560_DPS_REG1_I_OFFSET = 11
        AD5560_DPS_REG1_I_RESET = 0x0
        AD5560_DPS_REG1_CMP = 0x600
        AD5560_DPS_REG1_CMP_OFFSET = 9
        AD5560_DPS_REG1_CMP_RESET = 0x0
        AD5560_DPS_REG1_ME = 0x1e0
        AD5560_DPS_REG1_ME_OFFSET = 5
        AD5560_DPS_REG1_ME_RESET = 0x0
        AD5560_DPS_REG1_CLEN = 0x10
        AD5560_DPS_REG1_CLEN_OFFSET = 4
        AD5560_DPS_REG1_CLEN_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_DPS_REG2
        AD5560_DPS_REG2 = 0x40c
        AD5560_DPS_REG2_RESOURCES = "0-39"
        AD5560_DPS_REG2_SF0_WE = 0x80000000
        AD5560_DPS_REG2_SF0_WE_OFFSET = 31
        AD5560_DPS_REG2_SF0_WE_RESET = 0x0
        AD5560_DPS_REG2_SR_WE = 0x70000000
        AD5560_DPS_REG2_SR_WE_OFFSET = 28
        AD5560_DPS_REG2_SR_WE_RESET = 0x0
        AD5560_DPS_REG2_GPO_WE = 0x8000000
        AD5560_DPS_REG2_GPO_WE_OFFSET = 27
        AD5560_DPS_REG2_GPO_WE_RESET = 0x0
        AD5560_DPS_REG2_SLAVE_WE = 0x6000000
        AD5560_DPS_REG2_SLAVE_WE_OFFSET = 25
        AD5560_DPS_REG2_SLAVE_WE_RESET = 0x0
        AD5560_DPS_REG2_INT10K_WE = 0x1000000
        AD5560_DPS_REG2_INT10K_WE_OFFSET = 24
        AD5560_DPS_REG2_INT10K_WE_RESET = 0x0
        AD5560_DPS_REG2_GUARD_WE = 0x800000
        AD5560_DPS_REG2_GUARD_WE_OFFSET = 23
        AD5560_DPS_REG2_GUARD_WE_RESET = 0x0
        AD5560_DPS_REG2_SF0 = 0x8000
        AD5560_DPS_REG2_SF0_OFFSET = 15
        AD5560_DPS_REG2_SF0_RESET = 0x0
        AD5560_DPS_REG2_SR = 0x7000
        AD5560_DPS_REG2_SR_OFFSET = 12
        AD5560_DPS_REG2_SR_RESET = 0x0
        AD5560_DPS_REG2_GPO = 0x800
        AD5560_DPS_REG2_GPO_OFFSET = 11
        AD5560_DPS_REG2_GPO_RESET = 0x0
        AD5560_DPS_REG2_SLAVE = 0x600
        AD5560_DPS_REG2_SLAVE_OFFSET = 9
        AD5560_DPS_REG2_SLAVE_RESET = 0x0
        AD5560_DPS_REG2_INT10K = 0x100
        AD5560_DPS_REG2_INT10K_OFFSET = 8
        AD5560_DPS_REG2_INT10K_RESET = 0x0
        AD5560_DPS_REG2_GUARD = 0x80
        AD5560_DPS_REG2_GUARD_OFFSET = 7
        AD5560_DPS_REG2_GUARD_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_COMP_REG1
        AD5560_COMP_REG1 = 0x410
        AD5560_COMP_REG1_RESOURCES = "0-39"
        AD5560_COMP_REG1_CDUT_WE = 0xf0000000
        AD5560_COMP_REG1_CDUT_WE_OFFSET = 28
        AD5560_COMP_REG1_CDUT_WE_RESET = 0x0
        AD5560_COMP_REG1_ESR_WE = 0xf000000
        AD5560_COMP_REG1_ESR_WE_OFFSET = 24
        AD5560_COMP_REG1_ESR_WE_RESET = 0x0
        AD5560_COMP_REG1_SAFEMODE_WE = 0x800000
        AD5560_COMP_REG1_SAFEMODE_WE_OFFSET = 23
        AD5560_COMP_REG1_SAFEMODE_WE_RESET = 0x0
        AD5560_COMP_REG1_CDUT = 0xf000
        AD5560_COMP_REG1_CDUT_OFFSET = 12
        AD5560_COMP_REG1_CDUT_RESET = 0x0
        AD5560_COMP_REG1_ESR = 0xf00
        AD5560_COMP_REG1_ESR_OFFSET = 8
        AD5560_COMP_REG1_ESR_RESET = 0x0
        AD5560_COMP_REG1_SAFEMODE = 0x80
        AD5560_COMP_REG1_SAFEMODE_OFFSET = 7
        AD5560_COMP_REG1_SAFEMODE_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_COMP_REG2
        AD5560_COMP_REG2 = 0x414
        AD5560_COMP_REG2_RESOURCES = "0-39"
        AD5560_COMP_REG2_MC_WE = 0x80000000
        AD5560_COMP_REG2_MC_WE_OFFSET = 31
        AD5560_COMP_REG2_MC_WE_RESET = 0x0
        AD5560_COMP_REG2_RZ_WE = 0x70000000
        AD5560_COMP_REG2_RZ_WE_OFFSET = 28
        AD5560_COMP_REG2_RZ_WE_RESET = 0x0
        AD5560_COMP_REG2_RP_WE = 0xe000000
        AD5560_COMP_REG2_RP_WE_OFFSET = 25
        AD5560_COMP_REG2_RP_WE_RESET = 0x0
        AD5560_COMP_REG2_GM_WE = 0x1800000
        AD5560_COMP_REG2_GM_WE_OFFSET = 23
        AD5560_COMP_REG2_GM_WE_RESET = 0x0
        AD5560_COMP_REG2_CF_WE = 0x700000
        AD5560_COMP_REG2_CF_WE_OFFSET = 20
        AD5560_COMP_REG2_CF_WE_RESET = 0x0
        AD5560_COMP_REG2_CC3_WE = 0x80000
        AD5560_COMP_REG2_CC3_WE_OFFSET = 19
        AD5560_COMP_REG2_CC3_WE_RESET = 0x0
        AD5560_COMP_REG2_CC2_WE = 0x40000
        AD5560_COMP_REG2_CC2_WE_OFFSET = 18
        AD5560_COMP_REG2_CC2_WE_RESET = 0x0
        AD5560_COMP_REG2_CC1_WE = 0x20000
        AD5560_COMP_REG2_CC1_WE_OFFSET = 17
        AD5560_COMP_REG2_CC1_WE_RESET = 0x0
        AD5560_COMP_REG2_MC = 0x8000
        AD5560_COMP_REG2_MC_OFFSET = 15
        AD5560_COMP_REG2_MC_RESET = 0x0
        AD5560_COMP_REG2_RZ = 0x7000
        AD5560_COMP_REG2_RZ_OFFSET = 12
        AD5560_COMP_REG2_RZ_RESET = 0x0
        AD5560_COMP_REG2_RP = 0xe00
        AD5560_COMP_REG2_RP_OFFSET = 9
        AD5560_COMP_REG2_RP_RESET = 0x0
        AD5560_COMP_REG2_GM = 0x180
        AD5560_COMP_REG2_GM_OFFSET = 7
        AD5560_COMP_REG2_GM_RESET = 0x2
        AD5560_COMP_REG2_CF = 0x70
        AD5560_COMP_REG2_CF_OFFSET = 4
        AD5560_COMP_REG2_CF_RESET = 0x1
        AD5560_COMP_REG2_CC3 = 0x8
        AD5560_COMP_REG2_CC3_OFFSET = 3
        AD5560_COMP_REG2_CC3_RESET = 0x0
        AD5560_COMP_REG2_CC2 = 0x4
        AD5560_COMP_REG2_CC2_OFFSET = 2
        AD5560_COMP_REG2_CC2_RESET = 0x0
        AD5560_COMP_REG2_CC1 = 0x2
        AD5560_COMP_REG2_CC1_OFFSET = 1
        AD5560_COMP_REG2_CC1_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_DIAG_REG
        AD5560_DIAG_REG = 0x41c
        AD5560_DIAG_REG_RESOURCES = "0-39"
        AD5560_DIAG_REG_DIAG_WE = 0xf0000000
        AD5560_DIAG_REG_DIAG_WE_OFFSET = 28
        AD5560_DIAG_REG_DIAG_WE_RESET = 0x0
        AD5560_DIAG_REG_TSENSE_WE = 0xf800000
        AD5560_DIAG_REG_TSENSE_WE_OFFSET = 23
        AD5560_DIAG_REG_TSENSE_WE_RESET = 0x0
        AD5560_DIAG_REG_TESTFORCE_WE = 0x600000
        AD5560_DIAG_REG_TESTFORCE_WE_OFFSET = 21
        AD5560_DIAG_REG_TESTFORCE_WE_RESET = 0x0
        AD5560_DIAG_REG_DIAG = 0xf000
        AD5560_DIAG_REG_DIAG_OFFSET = 12
        AD5560_DIAG_REG_DIAG_RESET = 0x0
        AD5560_DIAG_REG_TSENSE = 0xf80
        AD5560_DIAG_REG_TSENSE_OFFSET = 7
        AD5560_DIAG_REG_TSENSE_RESET = 0x0
        AD5560_DIAG_REG_TESTFORCE = 0x60
        AD5560_DIAG_REG_TESTFORCE_OFFSET = 5
        AD5560_DIAG_REG_TESTFORCE_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_FIN_DAC_X1
        AD5560_FIN_DAC_X1 = 0x420
        AD5560_FIN_DAC_X1_RESOURCES = "0-39"
        AD5560_FIN_DAC_X1_VAL = 0xffff
        AD5560_FIN_DAC_X1_VAL_OFFSET = 0
        AD5560_FIN_DAC_X1_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_FIN_DAC_M
        AD5560_FIN_DAC_M = 0x424
        AD5560_FIN_DAC_M_RESOURCES = "0-39"
        AD5560_FIN_DAC_M_VAL = 0xffff
        AD5560_FIN_DAC_M_VAL_OFFSET = 0
        AD5560_FIN_DAC_M_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_FIN_DAC_C
        AD5560_FIN_DAC_C = 0x428
        AD5560_FIN_DAC_C_RESOURCES = "0-39"
        AD5560_FIN_DAC_C_VAL = 0xffff
        AD5560_FIN_DAC_C_VAL_OFFSET = 0
        AD5560_FIN_DAC_C_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_OFFSET_DAC_X
        AD5560_OFFSET_DAC_X = 0x42c
        AD5560_OFFSET_DAC_X_RESOURCES = "0-39"
        AD5560_OFFSET_DAC_X_VAL = 0xffff
        AD5560_OFFSET_DAC_X_VAL_OFFSET = 0
        AD5560_OFFSET_DAC_X_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_OSD_DAC_X
        AD5560_OSD_DAC_X = 0x430
        AD5560_OSD_DAC_X_RESOURCES = "0-39"
        AD5560_OSD_DAC_X_VAL = 0xffff
        AD5560_OSD_DAC_X_VAL_OFFSET = 0
        AD5560_OSD_DAC_X_VAL_RESET = 0x1fff
        # Definitions for AD5560_REGS::AD5560_CLL_DAC_X1
        AD5560_CLL_DAC_X1 = 0x434
        AD5560_CLL_DAC_X1_RESOURCES = "0-39"
        AD5560_CLL_DAC_X1_VAL = 0xffff
        AD5560_CLL_DAC_X1_VAL_OFFSET = 0
        AD5560_CLL_DAC_X1_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CLL_DAC_M
        AD5560_CLL_DAC_M = 0x438
        AD5560_CLL_DAC_M_RESOURCES = "0-39"
        AD5560_CLL_DAC_M_VAL = 0xffff
        AD5560_CLL_DAC_M_VAL_OFFSET = 0
        AD5560_CLL_DAC_M_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CLL_DAC_C
        AD5560_CLL_DAC_C = 0x43c
        AD5560_CLL_DAC_C_RESOURCES = "0-39"
        AD5560_CLL_DAC_C_VAL = 0xffff
        AD5560_CLL_DAC_C_VAL_OFFSET = 0
        AD5560_CLL_DAC_C_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CLH_DAC_X1
        AD5560_CLH_DAC_X1 = 0x440
        AD5560_CLH_DAC_X1_RESOURCES = "0-39"
        AD5560_CLH_DAC_X1_VAL = 0xffff
        AD5560_CLH_DAC_X1_VAL_OFFSET = 0
        AD5560_CLH_DAC_X1_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CLH_DAC_M
        AD5560_CLH_DAC_M = 0x444
        AD5560_CLH_DAC_M_RESOURCES = "0-39"
        AD5560_CLH_DAC_M_VAL = 0xffff
        AD5560_CLH_DAC_M_VAL_OFFSET = 0
        AD5560_CLH_DAC_M_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CLH_DAC_C
        AD5560_CLH_DAC_C = 0x448
        AD5560_CLH_DAC_C_RESOURCES = "0-39"
        AD5560_CLH_DAC_C_VAL = 0xffff
        AD5560_CLH_DAC_C_VAL_OFFSET = 0
        AD5560_CLH_DAC_C_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_5UA
        AD5560_CPL_DAC_X1_5UA = 0x44c
        AD5560_CPL_DAC_X1_5UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_X1_5UA_VAL = 0xffff
        AD5560_CPL_DAC_X1_5UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_X1_5UA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_M_5UA
        AD5560_CPL_DAC_M_5UA = 0x450
        AD5560_CPL_DAC_M_5UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_M_5UA_VAL = 0xffff
        AD5560_CPL_DAC_M_5UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_M_5UA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_C_5UA
        AD5560_CPL_DAC_C_5UA = 0x454
        AD5560_CPL_DAC_C_5UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_C_5UA_VAL = 0xffff
        AD5560_CPL_DAC_C_5UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_C_5UA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_25UA
        AD5560_CPL_DAC_X1_25UA = 0x458
        AD5560_CPL_DAC_X1_25UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_X1_25UA_VAL = 0xffff
        AD5560_CPL_DAC_X1_25UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_X1_25UA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_M_25UA
        AD5560_CPL_DAC_M_25UA = 0x45c
        AD5560_CPL_DAC_M_25UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_M_25UA_VAL = 0xffff
        AD5560_CPL_DAC_M_25UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_M_25UA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_C_25UA
        AD5560_CPL_DAC_C_25UA = 0x460
        AD5560_CPL_DAC_C_25UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_C_25UA_VAL = 0xffff
        AD5560_CPL_DAC_C_25UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_C_25UA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_250UA
        AD5560_CPL_DAC_X1_250UA = 0x464
        AD5560_CPL_DAC_X1_250UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_X1_250UA_VAL = 0xffff
        AD5560_CPL_DAC_X1_250UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_X1_250UA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_M_250UA
        AD5560_CPL_DAC_M_250UA = 0x468
        AD5560_CPL_DAC_M_250UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_M_250UA_VAL = 0xffff
        AD5560_CPL_DAC_M_250UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_M_250UA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_C_250UA
        AD5560_CPL_DAC_C_250UA = 0x46c
        AD5560_CPL_DAC_C_250UA_RESOURCES = "0-39"
        AD5560_CPL_DAC_C_250UA_VAL = 0xffff
        AD5560_CPL_DAC_C_250UA_VAL_OFFSET = 0
        AD5560_CPL_DAC_C_250UA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_2_5MA
        AD5560_CPL_DAC_X1_2_5MA = 0x470
        AD5560_CPL_DAC_X1_2_5MA_RESOURCES = "0-39"
        AD5560_CPL_DAC_X1_2_5MA_VAL = 0xffff
        AD5560_CPL_DAC_X1_2_5MA_VAL_OFFSET = 0
        AD5560_CPL_DAC_X1_2_5MA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_M_2_5MA
        AD5560_CPL_DAC_M_2_5MA = 0x474
        AD5560_CPL_DAC_M_2_5MA_RESOURCES = "0-39"
        AD5560_CPL_DAC_M_2_5MA_VAL = 0xffff
        AD5560_CPL_DAC_M_2_5MA_VAL_OFFSET = 0
        AD5560_CPL_DAC_M_2_5MA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_C_2_5MA
        AD5560_CPL_DAC_C_2_5MA = 0x478
        AD5560_CPL_DAC_C_2_5MA_RESOURCES = "0-39"
        AD5560_CPL_DAC_C_2_5MA_VAL = 0xffff
        AD5560_CPL_DAC_C_2_5MA_VAL_OFFSET = 0
        AD5560_CPL_DAC_C_2_5MA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_25MA
        AD5560_CPL_DAC_X1_25MA = 0x47c
        AD5560_CPL_DAC_X1_25MA_RESOURCES = "0-39"
        AD5560_CPL_DAC_X1_25MA_VAL = 0xffff
        AD5560_CPL_DAC_X1_25MA_VAL_OFFSET = 0
        AD5560_CPL_DAC_X1_25MA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_M_25MA
        AD5560_CPL_DAC_M_25MA = 0x480
        AD5560_CPL_DAC_M_25MA_RESOURCES = "0-39"
        AD5560_CPL_DAC_M_25MA_VAL = 0xffff
        AD5560_CPL_DAC_M_25MA_VAL_OFFSET = 0
        AD5560_CPL_DAC_M_25MA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_C_25MA
        AD5560_CPL_DAC_C_25MA = 0x484
        AD5560_CPL_DAC_C_25MA_RESOURCES = "0-39"
        AD5560_CPL_DAC_C_25MA_VAL = 0xffff
        AD5560_CPL_DAC_C_25MA_VAL_OFFSET = 0
        AD5560_CPL_DAC_C_25MA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_EXT_R2
        AD5560_CPL_DAC_X1_EXT_R2 = 0x488
        AD5560_CPL_DAC_X1_EXT_R2_RESOURCES = "0-39"
        AD5560_CPL_DAC_X1_EXT_R2_VAL = 0xffff
        AD5560_CPL_DAC_X1_EXT_R2_VAL_OFFSET = 0
        AD5560_CPL_DAC_X1_EXT_R2_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_M_EXT_R2
        AD5560_CPL_DAC_M_EXT_R2 = 0x48c
        AD5560_CPL_DAC_M_EXT_R2_RESOURCES = "0-39"
        AD5560_CPL_DAC_M_EXT_R2_VAL = 0xffff
        AD5560_CPL_DAC_M_EXT_R2_VAL_OFFSET = 0
        AD5560_CPL_DAC_M_EXT_R2_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_C_EXT_R2
        AD5560_CPL_DAC_C_EXT_R2 = 0x490
        AD5560_CPL_DAC_C_EXT_R2_RESOURCES = "0-39"
        AD5560_CPL_DAC_C_EXT_R2_VAL = 0xffff
        AD5560_CPL_DAC_C_EXT_R2_VAL_OFFSET = 0
        AD5560_CPL_DAC_C_EXT_R2_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_EXT_R1
        AD5560_CPL_DAC_X1_EXT_R1 = 0x494
        AD5560_CPL_DAC_X1_EXT_R1_RESOURCES = "0-39"
        AD5560_CPL_DAC_X1_EXT_R1_VAL = 0xffff
        AD5560_CPL_DAC_X1_EXT_R1_VAL_OFFSET = 0
        AD5560_CPL_DAC_X1_EXT_R1_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_M_EXT_R1
        AD5560_CPL_DAC_M_EXT_R1 = 0x498
        AD5560_CPL_DAC_M_EXT_R1_RESOURCES = "0-39"
        AD5560_CPL_DAC_M_EXT_R1_VAL = 0xffff
        AD5560_CPL_DAC_M_EXT_R1_VAL_OFFSET = 0
        AD5560_CPL_DAC_M_EXT_R1_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_C_EXT_R1
        AD5560_CPL_DAC_C_EXT_R1 = 0x49c
        AD5560_CPL_DAC_C_EXT_R1_RESOURCES = "0-39"
        AD5560_CPL_DAC_C_EXT_R1_VAL = 0xffff
        AD5560_CPL_DAC_C_EXT_R1_VAL_OFFSET = 0
        AD5560_CPL_DAC_C_EXT_R1_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_5UA
        AD5560_CPH_DAC_X1_5UA = 0x4a0
        AD5560_CPH_DAC_X1_5UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_X1_5UA_VAL = 0xffff
        AD5560_CPH_DAC_X1_5UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_X1_5UA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_M_5UA
        AD5560_CPH_DAC_M_5UA = 0x4a4
        AD5560_CPH_DAC_M_5UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_M_5UA_VAL = 0xffff
        AD5560_CPH_DAC_M_5UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_M_5UA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_C_5UA
        AD5560_CPH_DAC_C_5UA = 0x4a8
        AD5560_CPH_DAC_C_5UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_C_5UA_VAL = 0xffff
        AD5560_CPH_DAC_C_5UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_C_5UA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_25UA
        AD5560_CPH_DAC_X1_25UA = 0x4ac
        AD5560_CPH_DAC_X1_25UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_X1_25UA_VAL = 0xffff
        AD5560_CPH_DAC_X1_25UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_X1_25UA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_M_25UA
        AD5560_CPH_DAC_M_25UA = 0x4b0
        AD5560_CPH_DAC_M_25UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_M_25UA_VAL = 0xffff
        AD5560_CPH_DAC_M_25UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_M_25UA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_C_25UA
        AD5560_CPH_DAC_C_25UA = 0x4b4
        AD5560_CPH_DAC_C_25UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_C_25UA_VAL = 0xffff
        AD5560_CPH_DAC_C_25UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_C_25UA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_250UA
        AD5560_CPH_DAC_X1_250UA = 0x4b8
        AD5560_CPH_DAC_X1_250UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_X1_250UA_VAL = 0xffff
        AD5560_CPH_DAC_X1_250UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_X1_250UA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_M_250UA
        AD5560_CPH_DAC_M_250UA = 0x4bc
        AD5560_CPH_DAC_M_250UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_M_250UA_VAL = 0xffff
        AD5560_CPH_DAC_M_250UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_M_250UA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_C_250UA
        AD5560_CPH_DAC_C_250UA = 0x4c0
        AD5560_CPH_DAC_C_250UA_RESOURCES = "0-39"
        AD5560_CPH_DAC_C_250UA_VAL = 0xffff
        AD5560_CPH_DAC_C_250UA_VAL_OFFSET = 0
        AD5560_CPH_DAC_C_250UA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_2_5MA
        AD5560_CPH_DAC_X1_2_5MA = 0x4c4
        AD5560_CPH_DAC_X1_2_5MA_RESOURCES = "0-39"
        AD5560_CPH_DAC_X1_2_5MA_VAL = 0xffff
        AD5560_CPH_DAC_X1_2_5MA_VAL_OFFSET = 0
        AD5560_CPH_DAC_X1_2_5MA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_M_2_5MA
        AD5560_CPH_DAC_M_2_5MA = 0x4c8
        AD5560_CPH_DAC_M_2_5MA_RESOURCES = "0-39"
        AD5560_CPH_DAC_M_2_5MA_VAL = 0xffff
        AD5560_CPH_DAC_M_2_5MA_VAL_OFFSET = 0
        AD5560_CPH_DAC_M_2_5MA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_C_2_5MA
        AD5560_CPH_DAC_C_2_5MA = 0x4cc
        AD5560_CPH_DAC_C_2_5MA_RESOURCES = "0-39"
        AD5560_CPH_DAC_C_2_5MA_VAL = 0xffff
        AD5560_CPH_DAC_C_2_5MA_VAL_OFFSET = 0
        AD5560_CPH_DAC_C_2_5MA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_25MA
        AD5560_CPH_DAC_X1_25MA = 0x4d0
        AD5560_CPH_DAC_X1_25MA_RESOURCES = "0-39"
        AD5560_CPH_DAC_X1_25MA_VAL = 0xffff
        AD5560_CPH_DAC_X1_25MA_VAL_OFFSET = 0
        AD5560_CPH_DAC_X1_25MA_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_M_25MA
        AD5560_CPH_DAC_M_25MA = 0x4d4
        AD5560_CPH_DAC_M_25MA_RESOURCES = "0-39"
        AD5560_CPH_DAC_M_25MA_VAL = 0xffff
        AD5560_CPH_DAC_M_25MA_VAL_OFFSET = 0
        AD5560_CPH_DAC_M_25MA_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_C_25MA
        AD5560_CPH_DAC_C_25MA = 0x4d8
        AD5560_CPH_DAC_C_25MA_RESOURCES = "0-39"
        AD5560_CPH_DAC_C_25MA_VAL = 0xffff
        AD5560_CPH_DAC_C_25MA_VAL_OFFSET = 0
        AD5560_CPH_DAC_C_25MA_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_EXT_R2
        AD5560_CPH_DAC_X1_EXT_R2 = 0x4dc
        AD5560_CPH_DAC_X1_EXT_R2_RESOURCES = "0-39"
        AD5560_CPH_DAC_X1_EXT_R2_VAL = 0xffff
        AD5560_CPH_DAC_X1_EXT_R2_VAL_OFFSET = 0
        AD5560_CPH_DAC_X1_EXT_R2_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_M_EXT_R2
        AD5560_CPH_DAC_M_EXT_R2 = 0x4e0
        AD5560_CPH_DAC_M_EXT_R2_RESOURCES = "0-39"
        AD5560_CPH_DAC_M_EXT_R2_VAL = 0xffff
        AD5560_CPH_DAC_M_EXT_R2_VAL_OFFSET = 0
        AD5560_CPH_DAC_M_EXT_R2_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_C_EXT_R2
        AD5560_CPH_DAC_C_EXT_R2 = 0x4e4
        AD5560_CPH_DAC_C_EXT_R2_RESOURCES = "0-39"
        AD5560_CPH_DAC_C_EXT_R2_VAL = 0xffff
        AD5560_CPH_DAC_C_EXT_R2_VAL_OFFSET = 0
        AD5560_CPH_DAC_C_EXT_R2_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_EXT_R1
        AD5560_CPH_DAC_X1_EXT_R1 = 0x4e8
        AD5560_CPH_DAC_X1_EXT_R1_RESOURCES = "0-39"
        AD5560_CPH_DAC_X1_EXT_R1_VAL = 0xffff
        AD5560_CPH_DAC_X1_EXT_R1_VAL_OFFSET = 0
        AD5560_CPH_DAC_X1_EXT_R1_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_M_EXT_R1
        AD5560_CPH_DAC_M_EXT_R1 = 0x4ec
        AD5560_CPH_DAC_M_EXT_R1_RESOURCES = "0-39"
        AD5560_CPH_DAC_M_EXT_R1_VAL = 0xffff
        AD5560_CPH_DAC_M_EXT_R1_VAL_OFFSET = 0
        AD5560_CPH_DAC_M_EXT_R1_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_C_EXT_R1
        AD5560_CPH_DAC_C_EXT_R1 = 0x4f0
        AD5560_CPH_DAC_C_EXT_R1_RESOURCES = "0-39"
        AD5560_CPH_DAC_C_EXT_R1_VAL = 0xffff
        AD5560_CPH_DAC_C_EXT_R1_VAL_OFFSET = 0
        AD5560_CPH_DAC_C_EXT_R1_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_X1
        AD5560_CPL_DAC_X1 = 0x514
        AD5560_CPL_DAC_X1_RESOURCES = "0-39"
        AD5560_CPL_DAC_X1_VAL = 0xffff
        AD5560_CPL_DAC_X1_VAL_OFFSET = 0
        AD5560_CPL_DAC_X1_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_M
        AD5560_CPL_DAC_M = 0x518
        AD5560_CPL_DAC_M_RESOURCES = "0-39"
        AD5560_CPL_DAC_M_VAL = 0xffff
        AD5560_CPL_DAC_M_VAL_OFFSET = 0
        AD5560_CPL_DAC_M_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPL_DAC_C
        AD5560_CPL_DAC_C = 0x51c
        AD5560_CPL_DAC_C_RESOURCES = "0-39"
        AD5560_CPL_DAC_C_VAL = 0xffff
        AD5560_CPL_DAC_C_VAL_OFFSET = 0
        AD5560_CPL_DAC_C_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_X1
        AD5560_CPH_DAC_X1 = 0x520
        AD5560_CPH_DAC_X1_RESOURCES = "0-39"
        AD5560_CPH_DAC_X1_VAL = 0xffff
        AD5560_CPH_DAC_X1_VAL_OFFSET = 0
        AD5560_CPH_DAC_X1_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_M
        AD5560_CPH_DAC_M = 0x524
        AD5560_CPH_DAC_M_RESOURCES = "0-39"
        AD5560_CPH_DAC_M_VAL = 0xffff
        AD5560_CPH_DAC_M_VAL_OFFSET = 0
        AD5560_CPH_DAC_M_VAL_RESET = 0xffff
        # Definitions for AD5560_REGS::AD5560_CPH_DAC_C
        AD5560_CPH_DAC_C = 0x528
        AD5560_CPH_DAC_C_RESOURCES = "0-39"
        AD5560_CPH_DAC_C_VAL = 0xffff
        AD5560_CPH_DAC_C_VAL_OFFSET = 0
        AD5560_CPH_DAC_C_VAL_RESET = 0x8000
        # Definitions for AD5560_REGS::AD5560_DGS_DAC
        AD5560_DGS_DAC = 0x4f4
        AD5560_DGS_DAC_RESOURCES = "0-39"
        AD5560_DGS_DAC_VAL = 0xffff
        AD5560_DGS_DAC_VAL_OFFSET = 0
        AD5560_DGS_DAC_VAL_RESET = 0x3333
        # Definitions for AD5560_REGS::AD5560_RAMP_END_CODE
        AD5560_RAMP_END_CODE = 0x4f8
        AD5560_RAMP_END_CODE_RESOURCES = "0-39"
        AD5560_RAMP_END_CODE_VAL = 0xffff
        AD5560_RAMP_END_CODE_VAL_OFFSET = 0
        AD5560_RAMP_END_CODE_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_RAMP_STEP_SIZE
        AD5560_RAMP_STEP_SIZE = 0x4fc
        AD5560_RAMP_STEP_SIZE_RESOURCES = "0-39"
        AD5560_RAMP_STEP_SIZE_VAL = 0xffff
        AD5560_RAMP_STEP_SIZE_VAL_OFFSET = 0
        AD5560_RAMP_STEP_SIZE_VAL_RESET = 0x1
        # Definitions for AD5560_REGS::AD5560_RCLK_DIV
        AD5560_RCLK_DIV = 0x500
        AD5560_RCLK_DIV_RESOURCES = "0-39"
        AD5560_RCLK_DIV_VAL = 0xffff
        AD5560_RCLK_DIV_VAL_OFFSET = 0
        AD5560_RCLK_DIV_VAL_RESET = 0x1
        # Definitions for AD5560_REGS::AD5560_ENABLE_RAMP
        AD5560_ENABLE_RAMP = 0x504
        AD5560_ENABLE_RAMP_RESOURCES = "0-39"
        AD5560_ENABLE_RAMP_VAL = 0xffff
        AD5560_ENABLE_RAMP_VAL_OFFSET = 0
        AD5560_ENABLE_RAMP_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::AD5560_INT_RAMP
        AD5560_INT_RAMP = 0x508
        AD5560_INT_RAMP_RESOURCES = "0-39"
        AD5560_INT_RAMP_VAL = 0xffff
        AD5560_INT_RAMP_VAL_OFFSET = 0
        AD5560_INT_RAMP_VAL_RESET = 0x0
        # Definitions for AD5560_REGS::SWITCH_CONTROL
        SWITCH_CONTROL = 0x56c
        SWITCH_CONTROL_RESOURCES = "0-39"
        SWITCH_CONTROL_BYPASS_WE = 0x200000
        SWITCH_CONTROL_BYPASS_WE_OFFSET = 21
        SWITCH_CONTROL_BYPASS_WE_RESET = 0x0
        SWITCH_CONTROL_CBIT_WE = 0x100000
        SWITCH_CONTROL_CBIT_WE_OFFSET = 20
        SWITCH_CONTROL_CBIT_WE_RESET = 0x0
        SWITCH_CONTROL_CAL_MOS_WE = 0x80000
        SWITCH_CONTROL_CAL_MOS_WE_OFFSET = 19
        SWITCH_CONTROL_CAL_MOS_WE_RESET = 0x0
        SWITCH_CONTROL_CON_PVM_WE = 0x20000
        SWITCH_CONTROL_CON_PVM_WE_OFFSET = 17
        SWITCH_CONTROL_CON_PVM_WE_RESET = 0x0
        SWITCH_CONTROL_BYPASS = 0x20
        SWITCH_CONTROL_BYPASS_OFFSET = 5
        SWITCH_CONTROL_BYPASS_RESET = 0x0
        SWITCH_CONTROL_CBIT = 0x10
        SWITCH_CONTROL_CBIT_OFFSET = 4
        SWITCH_CONTROL_CBIT_RESET = 0x0
        SWITCH_CONTROL_CAL_MOS = 0x8
        SWITCH_CONTROL_CAL_MOS_OFFSET = 3
        SWITCH_CONTROL_CAL_MOS_RESET = 0x0
        SWITCH_CONTROL_CON_PVM = 0x2
        SWITCH_CONTROL_CON_PVM_OFFSET = 1
        SWITCH_CONTROL_CON_PVM_RESET = 0x0
        # Definitions for AD5560_REGS::READ_HW_REGISTER
        READ_HW_REGISTER = 0x570
        READ_HW_REGISTER_RESOURCES = "0-39"
        READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE = 0x10000000
        READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE_OFFSET = 28
        READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE_RESET = 0x0
        READ_HW_REGISTER_ADDR_WE = 0xfff0000
        READ_HW_REGISTER_ADDR_WE_OFFSET = 16
        READ_HW_REGISTER_ADDR_WE_RESET = 0x0
        READ_HW_REGISTER_BLK_SHADOW_UPDATE = 0x1000
        READ_HW_REGISTER_BLK_SHADOW_UPDATE_OFFSET = 12
        READ_HW_REGISTER_BLK_SHADOW_UPDATE_RESET = 0x0
        READ_HW_REGISTER_ADDR = 0xfff
        READ_HW_REGISTER_ADDR_OFFSET = 0
        READ_HW_REGISTER_ADDR_RESET = 0x0
 
        #class HAWK : #ALARM_REGS
        # Definitions for ALARM_REGS::AD5560_ALARM_REG
        AD5560_ALARM_REG = 0x418
        AD5560_ALARM_REG_RESOURCES = "0-39"
        AD5560_ALARM_REG_L_TMPALM_WE = 0x80000000
        AD5560_ALARM_REG_L_TMPALM_WE_OFFSET = 31
        AD5560_ALARM_REG_L_TMPALM_WE_RESET = 0x0
        AD5560_ALARM_REG_DIS_TMPALM_WE = 0x40000000
        AD5560_ALARM_REG_DIS_TMPALM_WE_OFFSET = 30
        AD5560_ALARM_REG_DIS_TMPALM_WE_RESET = 0x0
        AD5560_ALARM_REG_L_OSALM_WE = 0x20000000
        AD5560_ALARM_REG_L_OSALM_WE_OFFSET = 29
        AD5560_ALARM_REG_L_OSALM_WE_RESET = 0x0
        AD5560_ALARM_REG_DIS_OSALM_WE = 0x10000000
        AD5560_ALARM_REG_DIS_OSALM_WE_OFFSET = 28
        AD5560_ALARM_REG_DIS_OSALM_WE_RESET = 0x0
        AD5560_ALARM_REG_L_DUTALM_WE = 0x8000000
        AD5560_ALARM_REG_L_DUTALM_WE_OFFSET = 27
        AD5560_ALARM_REG_L_DUTALM_WE_RESET = 0x0
        AD5560_ALARM_REG_DIS_DUTALM_WE = 0x4000000
        AD5560_ALARM_REG_DIS_DUTALM_WE_OFFSET = 26
        AD5560_ALARM_REG_DIS_DUTALM_WE_RESET = 0x0
        AD5560_ALARM_REG_L_CLALM_WE = 0x2000000
        AD5560_ALARM_REG_L_CLALM_WE_OFFSET = 25
        AD5560_ALARM_REG_L_CLALM_WE_RESET = 0x0
        AD5560_ALARM_REG_DIS_CLALM_WE = 0x1000000
        AD5560_ALARM_REG_DIS_CLALM_WE_OFFSET = 24
        AD5560_ALARM_REG_DIS_CLALM_WE_RESET = 0x0
        AD5560_ALARM_REG_L_GRDALM_WE = 0x800000
        AD5560_ALARM_REG_L_GRDALM_WE_OFFSET = 23
        AD5560_ALARM_REG_L_GRDALM_WE_RESET = 0x0
        AD5560_ALARM_REG_DIS_GRDALM_WE = 0x400000
        AD5560_ALARM_REG_DIS_GRDALM_WE_OFFSET = 22
        AD5560_ALARM_REG_DIS_GRDALM_WE_RESET = 0x0
        AD5560_ALARM_REG_L_TMPALM = 0x8000
        AD5560_ALARM_REG_L_TMPALM_OFFSET = 15
        AD5560_ALARM_REG_L_TMPALM_RESET = 0x0
        AD5560_ALARM_REG_DIS_TMPALM = 0x4000
        AD5560_ALARM_REG_DIS_TMPALM_OFFSET = 14
        AD5560_ALARM_REG_DIS_TMPALM_RESET = 0x0
        AD5560_ALARM_REG_L_OSALM = 0x2000
        AD5560_ALARM_REG_L_OSALM_OFFSET = 13
        AD5560_ALARM_REG_L_OSALM_RESET = 0x0
        AD5560_ALARM_REG_DIS_OSALM = 0x1000
        AD5560_ALARM_REG_DIS_OSALM_OFFSET = 12
        AD5560_ALARM_REG_DIS_OSALM_RESET = 0x0
        AD5560_ALARM_REG_L_DUTALM = 0x800
        AD5560_ALARM_REG_L_DUTALM_OFFSET = 11
        AD5560_ALARM_REG_L_DUTALM_RESET = 0x0
        AD5560_ALARM_REG_DIS_DUTALM = 0x400
        AD5560_ALARM_REG_DIS_DUTALM_OFFSET = 10
        AD5560_ALARM_REG_DIS_DUTALM_RESET = 0x0
        AD5560_ALARM_REG_L_CLALM = 0x200
        AD5560_ALARM_REG_L_CLALM_OFFSET = 9
        AD5560_ALARM_REG_L_CLALM_RESET = 0x0
        AD5560_ALARM_REG_DIS_CLALM = 0x100
        AD5560_ALARM_REG_DIS_CLALM_OFFSET = 8
        AD5560_ALARM_REG_DIS_CLALM_RESET = 0x0
        AD5560_ALARM_REG_L_GRDALM = 0x80
        AD5560_ALARM_REG_L_GRDALM_OFFSET = 7
        AD5560_ALARM_REG_L_GRDALM_RESET = 0x0
        AD5560_ALARM_REG_DIS_GRDALM = 0x40
        AD5560_ALARM_REG_DIS_GRDALM_OFFSET = 6
        AD5560_ALARM_REG_DIS_GRDALM_RESET = 0x0
        # Definitions for ALARM_REGS::AD5560_ALARM_STATUS
        AD5560_ALARM_STATUS = 0x50c
        AD5560_ALARM_STATUS_RESOURCES = "0-39"
        AD5560_ALARM_STATUS_LTMPALM = 0x8000
        AD5560_ALARM_STATUS_LTMPALM_OFFSET = 15
        AD5560_ALARM_STATUS_LTMPALM_RESET = 0x0
        AD5560_ALARM_STATUS_TMPALM = 0x4000
        AD5560_ALARM_STATUS_TMPALM_OFFSET = 14
        AD5560_ALARM_STATUS_TMPALM_RESET = 0x0
        AD5560_ALARM_STATUS_LOSALM = 0x2000
        AD5560_ALARM_STATUS_LOSALM_OFFSET = 13
        AD5560_ALARM_STATUS_LOSALM_RESET = 0x0
        AD5560_ALARM_STATUS_OSALM = 0x1000
        AD5560_ALARM_STATUS_OSALM_OFFSET = 12
        AD5560_ALARM_STATUS_OSALM_RESET = 0x0
        AD5560_ALARM_STATUS_LDUTALM = 0x800
        AD5560_ALARM_STATUS_LDUTALM_OFFSET = 11
        AD5560_ALARM_STATUS_LDUTALM_RESET = 0x0
        AD5560_ALARM_STATUS_DUTALM = 0x400
        AD5560_ALARM_STATUS_DUTALM_OFFSET = 10
        AD5560_ALARM_STATUS_DUTALM_RESET = 0x0
        AD5560_ALARM_STATUS_LCLALM = 0x200
        AD5560_ALARM_STATUS_LCLALM_OFFSET = 9
        AD5560_ALARM_STATUS_LCLALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLALM = 0x100
        AD5560_ALARM_STATUS_CLALM_OFFSET = 8
        AD5560_ALARM_STATUS_CLALM_RESET = 0x0
        AD5560_ALARM_STATUS_LGRDALM = 0x80
        AD5560_ALARM_STATUS_LGRDALM_OFFSET = 7
        AD5560_ALARM_STATUS_LGRDALM_RESET = 0x0
        AD5560_ALARM_STATUS_GRDALM = 0x40
        AD5560_ALARM_STATUS_GRDALM_OFFSET = 6
        AD5560_ALARM_STATUS_GRDALM_RESET = 0x0
        AD5560_ALARM_STATUS_CPOL = 0x20
        AD5560_ALARM_STATUS_CPOL_OFFSET = 5
        AD5560_ALARM_STATUS_CPOL_RESET = 0x0
        AD5560_ALARM_STATUS_CPOH = 0x10
        AD5560_ALARM_STATUS_CPOH_OFFSET = 4
        AD5560_ALARM_STATUS_CPOH_RESET = 0x0
        # Definitions for ALARM_REGS::AD5560_ALARM_STATUS_CLEAR
        AD5560_ALARM_STATUS_CLEAR = 0x510
        AD5560_ALARM_STATUS_CLEAR_RESOURCES = "0-39"
        AD5560_ALARM_STATUS_CLEAR_LTMPALM = 0x8000
        AD5560_ALARM_STATUS_CLEAR_LTMPALM_OFFSET = 15
        AD5560_ALARM_STATUS_CLEAR_LTMPALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_TMPALM = 0x4000
        AD5560_ALARM_STATUS_CLEAR_TMPALM_OFFSET = 14
        AD5560_ALARM_STATUS_CLEAR_TMPALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_LOSALM = 0x2000
        AD5560_ALARM_STATUS_CLEAR_LOSALM_OFFSET = 13
        AD5560_ALARM_STATUS_CLEAR_LOSALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_OSALM = 0x1000
        AD5560_ALARM_STATUS_CLEAR_OSALM_OFFSET = 12
        AD5560_ALARM_STATUS_CLEAR_OSALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_LDUTALM = 0x800
        AD5560_ALARM_STATUS_CLEAR_LDUTALM_OFFSET = 11
        AD5560_ALARM_STATUS_CLEAR_LDUTALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_DUTALM = 0x400
        AD5560_ALARM_STATUS_CLEAR_DUTALM_OFFSET = 10
        AD5560_ALARM_STATUS_CLEAR_DUTALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_LCLALM = 0x200
        AD5560_ALARM_STATUS_CLEAR_LCLALM_OFFSET = 9
        AD5560_ALARM_STATUS_CLEAR_LCLALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_CLALM = 0x100
        AD5560_ALARM_STATUS_CLEAR_CLALM_OFFSET = 8
        AD5560_ALARM_STATUS_CLEAR_CLALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_LGRDALM = 0x80
        AD5560_ALARM_STATUS_CLEAR_LGRDALM_OFFSET = 7
        AD5560_ALARM_STATUS_CLEAR_LGRDALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_GRDALM = 0x40
        AD5560_ALARM_STATUS_CLEAR_GRDALM_OFFSET = 6
        AD5560_ALARM_STATUS_CLEAR_GRDALM_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_CPOL = 0x20
        AD5560_ALARM_STATUS_CLEAR_CPOL_OFFSET = 5
        AD5560_ALARM_STATUS_CLEAR_CPOL_RESET = 0x0
        AD5560_ALARM_STATUS_CLEAR_CPOH = 0x10
        AD5560_ALARM_STATUS_CLEAR_CPOH_OFFSET = 4
        AD5560_ALARM_STATUS_CLEAR_CPOH_RESET = 0x0
 
        #class HAWK : #DPS_WAVE_REGS
        # Definitions for DPS_WAVE_REGS::WAVE_CONFIG
        WAVE_CONFIG = 0x600
        WAVE_CONFIG_RESOURCES = "0-39"
        WAVE_CONFIG_START_WAVE_WE = 0x2000000
        WAVE_CONFIG_START_WAVE_WE_OFFSET = 25
        WAVE_CONFIG_START_WAVE_WE_RESET = 0x0
        WAVE_CONFIG_PRELOAD_WE = 0x1000000
        WAVE_CONFIG_PRELOAD_WE_OFFSET = 24
        WAVE_CONFIG_PRELOAD_WE_RESET = 0x0
        WAVE_CONFIG_LOOPCOUNT_WE = 0xff0000
        WAVE_CONFIG_LOOPCOUNT_WE_OFFSET = 16
        WAVE_CONFIG_LOOPCOUNT_WE_RESET = 0x0
        WAVE_CONFIG_START_WAVE = 0x200
        WAVE_CONFIG_START_WAVE_OFFSET = 9
        WAVE_CONFIG_START_WAVE_RESET = 0x0
        WAVE_CONFIG_PRELOAD = 0x100
        WAVE_CONFIG_PRELOAD_OFFSET = 8
        WAVE_CONFIG_PRELOAD_RESET = 0x0
        WAVE_CONFIG_LOOPCOUNT = 0xff
        WAVE_CONFIG_LOOPCOUNT_OFFSET = 0
        WAVE_CONFIG_LOOPCOUNT_RESET = 0x0
        # Definitions for DPS_WAVE_REGS::WAVE_BUF_POINTER
        WAVE_BUF_POINTER = 0x604
        WAVE_BUF_POINTER_RESOURCES = "0-39"
        WAVE_BUF_POINTER_VAL = 0xffff
        WAVE_BUF_POINTER_VAL_OFFSET = 0
        WAVE_BUF_POINTER_VAL_RESET = 0x0
        # Definitions for DPS_WAVE_REGS::WAVE_BUF_START
        WAVE_BUF_START = 0x608
        WAVE_BUF_START_RESOURCES = "0-39"
        WAVE_BUF_START_VAL = 0xffff
        WAVE_BUF_START_VAL_OFFSET = 0
        WAVE_BUF_START_VAL_RESET = 0x0
        # Definitions for DPS_WAVE_REGS::WAVE_BUF_END
        WAVE_BUF_END = 0x60c
        WAVE_BUF_END_RESOURCES = "0-39"
        WAVE_BUF_END_VAL = 0xffff
        WAVE_BUF_END_VAL_OFFSET = 0
        WAVE_BUF_END_VAL_RESET = 0x0
        # Definitions for DPS_WAVE_REGS::FORCE_EVENTS_CONFIG
        FORCE_EVENTS_CONFIG = 0x610
        FORCE_EVENTS_CONFIG_RESOURCES = "0-39"
        FORCE_EVENTS_CONFIG_EVNT1_EN_WE = 0x1000000
        FORCE_EVENTS_CONFIG_EVNT1_EN_WE_OFFSET = 24
        FORCE_EVENTS_CONFIG_EVNT1_EN_WE_RESET = 0x0
        FORCE_EVENTS_CONFIG_EVNT1_NO_WE = 0xe00000
        FORCE_EVENTS_CONFIG_EVNT1_NO_WE_OFFSET = 21
        FORCE_EVENTS_CONFIG_EVNT1_NO_WE_RESET = 0x0
        FORCE_EVENTS_CONFIG_EVNT_EN_WE = 0x100000
        FORCE_EVENTS_CONFIG_EVNT_EN_WE_OFFSET = 20
        FORCE_EVENTS_CONFIG_EVNT_EN_WE_RESET = 0x0
        FORCE_EVENTS_CONFIG_EVNT_NO_WE = 0xf0000
        FORCE_EVENTS_CONFIG_EVNT_NO_WE_OFFSET = 16
        FORCE_EVENTS_CONFIG_EVNT_NO_WE_RESET = 0x0
        FORCE_EVENTS_CONFIG_EVNT1_EN = 0x100
        FORCE_EVENTS_CONFIG_EVNT1_EN_OFFSET = 8
        FORCE_EVENTS_CONFIG_EVNT1_EN_RESET = 0x0
        FORCE_EVENTS_CONFIG_EVNT1_NO = 0xe0
        FORCE_EVENTS_CONFIG_EVNT1_NO_OFFSET = 5
        FORCE_EVENTS_CONFIG_EVNT1_NO_RESET = 0x0
        FORCE_EVENTS_CONFIG_EVNT_EN = 0x10
        FORCE_EVENTS_CONFIG_EVNT_EN_OFFSET = 4
        FORCE_EVENTS_CONFIG_EVNT_EN_RESET = 0x0
        FORCE_EVENTS_CONFIG_EVNT_NO = 0xf
        FORCE_EVENTS_CONFIG_EVNT_NO_OFFSET = 0
        FORCE_EVENTS_CONFIG_EVNT_NO_RESET = 0x0
        # Definitions for DPS_WAVE_REGS::WAVE_STATUS
        WAVE_STATUS = 0x618
        WAVE_STATUS_RESOURCES = "0-39"
        WAVE_STATUS_STARTED_WAVE = 0x200
        WAVE_STATUS_STARTED_WAVE_OFFSET = 9
        WAVE_STATUS_STARTED_WAVE_RESET = 0x0
        WAVE_STATUS_LOOPCOUNT = 0xff
        WAVE_STATUS_LOOPCOUNT_OFFSET = 0
        WAVE_STATUS_LOOPCOUNT_RESET = 0x0
 
        #class HAWK : #GLOB_MEASURE
        # Definitions for GLOB_MEASURE::START_MEASUREMENT
        START_MEASUREMENT = 0x620
        START_MEASUREMENT_RESOURCES = "0-39"
        START_MEASUREMENT_GATE_EN_WE = 0x80000
        START_MEASUREMENT_GATE_EN_WE_OFFSET = 19
        START_MEASUREMENT_GATE_EN_WE_RESET = 0x0
        START_MEASUREMENT_PVM_WE = 0x40000
        START_MEASUREMENT_PVM_WE_OFFSET = 18
        START_MEASUREMENT_PVM_WE_RESET = 0x0
        START_MEASUREMENT_PCL_WE = 0x20000
        START_MEASUREMENT_PCL_WE_OFFSET = 17
        START_MEASUREMENT_PCL_WE_RESET = 0x0
        START_MEASUREMENT_DPS_WE = 0x10000
        START_MEASUREMENT_DPS_WE_OFFSET = 16
        START_MEASUREMENT_DPS_WE_RESET = 0x0
        START_MEASUREMENT_GATE_EN = 0x8
        START_MEASUREMENT_GATE_EN_OFFSET = 3
        START_MEASUREMENT_GATE_EN_RESET = 0x0
        START_MEASUREMENT_PVM = 0x4
        START_MEASUREMENT_PVM_OFFSET = 2
        START_MEASUREMENT_PVM_RESET = 0x0
        START_MEASUREMENT_PCL = 0x2
        START_MEASUREMENT_PCL_OFFSET = 1
        START_MEASUREMENT_PCL_RESET = 0x0
        START_MEASUREMENT_DPS = 0x1
        START_MEASUREMENT_DPS_OFFSET = 0
        START_MEASUREMENT_DPS_RESET = 0x0
        # Definitions for GLOB_MEASURE::GATE_EVENT_CONFIG
        GATE_EVENT_CONFIG = 0x624
        GATE_EVENT_CONFIG_RESOURCES = "0-39"
        GATE_EVENT_CONFIG_M_CNT_WE = 0xfff00000
        GATE_EVENT_CONFIG_M_CNT_WE_OFFSET = 20
        GATE_EVENT_CONFIG_M_CNT_WE_RESET = 0x0
        GATE_EVENT_CONFIG_EVNT_EN_WE = 0x80000
        GATE_EVENT_CONFIG_EVNT_EN_WE_OFFSET = 19
        GATE_EVENT_CONFIG_EVNT_EN_WE_RESET = 0x0
        GATE_EVENT_CONFIG_EVNT_NO_WE = 0x70000
        GATE_EVENT_CONFIG_EVNT_NO_WE_OFFSET = 16
        GATE_EVENT_CONFIG_EVNT_NO_WE_RESET = 0x0
        GATE_EVENT_CONFIG_M_CNT = 0xfff0
        GATE_EVENT_CONFIG_M_CNT_OFFSET = 4
        GATE_EVENT_CONFIG_M_CNT_RESET = 0x0
        GATE_EVENT_CONFIG_EVNT_EN = 0x8
        GATE_EVENT_CONFIG_EVNT_EN_OFFSET = 3
        GATE_EVENT_CONFIG_EVNT_EN_RESET = 0x0
        GATE_EVENT_CONFIG_EVNT_NO = 0x7
        GATE_EVENT_CONFIG_EVNT_NO_OFFSET = 0
        GATE_EVENT_CONFIG_EVNT_NO_RESET = 0x0
        # Definitions for GLOB_MEASURE::MEASURED_VALUE
        MEASURED_VALUE = 0x628
        MEASURED_VALUE_RESOURCES = "0-39"
        MEASURED_VALUE_M_MODE = 0xc0000000
        MEASURED_VALUE_M_MODE_OFFSET = 30
        MEASURED_VALUE_RANGE = 0x38000000
        MEASURED_VALUE_RANGE_OFFSET = 27
        MEASURED_VALUE_ADC_OVLD = 0x4000000
        MEASURED_VALUE_ADC_OVLD_OFFSET = 26
        MEASURED_VALUE_PCL_ERROR = 0x1000000
        MEASURED_VALUE_PCL_ERROR_OFFSET = 24
        MEASURED_VALUE_M_VAL = 0xffffff
        MEASURED_VALUE_M_VAL_OFFSET = 0
        # Definitions for GLOB_MEASURE::MEAS_BUF_POINTER
        MEAS_BUF_POINTER = 0x630
        MEAS_BUF_POINTER_RESOURCES = "0-39"
        MEAS_BUF_POINTER_OVERFLOW = 0x10000
        MEAS_BUF_POINTER_OVERFLOW_OFFSET = 16
        MEAS_BUF_POINTER_OVERFLOW_RESET = 0x0
        MEAS_BUF_POINTER_POINTER = 0xffff
        MEAS_BUF_POINTER_POINTER_OFFSET = 0
        MEAS_BUF_POINTER_POINTER_RESET = 0x0
        # Definitions for GLOB_MEASURE::MEASURE_EVENTS_CONFIG
        MEASURE_EVENTS_CONFIG = 0x638
        MEASURE_EVENTS_CONFIG_RESOURCES = "0-39"
        MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE = 0x40000000
        MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE_OFFSET = 30
        MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_PVM_WE = 0x3c000000
        MEASURE_EVENTS_CONFIG_PVM_WE_OFFSET = 26
        MEASURE_EVENTS_CONFIG_PVM_WE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE = 0x2000000
        MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE_OFFSET = 25
        MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_PCL_WE = 0x1e00000
        MEASURE_EVENTS_CONFIG_PCL_WE_OFFSET = 21
        MEASURE_EVENTS_CONFIG_PCL_WE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE = 0x100000
        MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE_OFFSET = 20
        MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_DPS_WE = 0xf0000
        MEASURE_EVENTS_CONFIG_DPS_WE_OFFSET = 16
        MEASURE_EVENTS_CONFIG_DPS_WE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_PVM_ENABLE = 0x4000
        MEASURE_EVENTS_CONFIG_PVM_ENABLE_OFFSET = 14
        MEASURE_EVENTS_CONFIG_PVM_ENABLE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_PVM = 0x3c00
        MEASURE_EVENTS_CONFIG_PVM_OFFSET = 10
        MEASURE_EVENTS_CONFIG_PVM_RESET = 0x0
        MEASURE_EVENTS_CONFIG_PCL_ENABLE = 0x200
        MEASURE_EVENTS_CONFIG_PCL_ENABLE_OFFSET = 9
        MEASURE_EVENTS_CONFIG_PCL_ENABLE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_PCL = 0x1e0
        MEASURE_EVENTS_CONFIG_PCL_OFFSET = 5
        MEASURE_EVENTS_CONFIG_PCL_RESET = 0x0
        MEASURE_EVENTS_CONFIG_DPS_ENABLE = 0x10
        MEASURE_EVENTS_CONFIG_DPS_ENABLE_OFFSET = 4
        MEASURE_EVENTS_CONFIG_DPS_ENABLE_RESET = 0x0
        MEASURE_EVENTS_CONFIG_DPS = 0xf
        MEASURE_EVENTS_CONFIG_DPS_OFFSET = 0
        MEASURE_EVENTS_CONFIG_DPS_RESET = 0x0
        # Definitions for GLOB_MEASURE::MEASURE_EVENTS_COUNT
        MEASURE_EVENTS_COUNT = 0x63c
        MEASURE_EVENTS_COUNT_RESOURCES = "0-39"
        MEASURE_EVENTS_COUNT_GATE_EN = 0x8000
        MEASURE_EVENTS_COUNT_GATE_EN_OFFSET = 15
        MEASURE_EVENTS_COUNT_GATE_EN_RESET = 0x0
        MEASURE_EVENTS_COUNT_LOOP = 0x4000
        MEASURE_EVENTS_COUNT_LOOP_OFFSET = 14
        MEASURE_EVENTS_COUNT_LOOP_RESET = 0x0
        MEASURE_EVENTS_COUNT_LOOP_CNT = 0xfff
        MEASURE_EVENTS_COUNT_LOOP_CNT_OFFSET = 0
        MEASURE_EVENTS_COUNT_LOOP_CNT_RESET = 0x0
 
        #class HAWK : #DAC_PCL_VALUES
        # Definitions for DAC_PCL_VALUES::PCL_SET_CURRENT
        PCL_SET_CURRENT = 0x640
        PCL_SET_CURRENT_RESOURCES = "0-39"
        PCL_SET_CURRENT_VAL = 0xffff
        PCL_SET_CURRENT_VAL_OFFSET = 0
        PCL_SET_CURRENT_VAL_RESET = 0x0
        # Definitions for DAC_PCL_VALUES::PCL_SET_LEVEL
        PCL_SET_LEVEL = 0x644
        PCL_SET_LEVEL_RESOURCES = "0-39"
        PCL_SET_LEVEL_VAL = 0xffff
        PCL_SET_LEVEL_VAL_OFFSET = 0
        PCL_SET_LEVEL_VAL_RESET = 0x0
        # Definitions for DAC_PCL_VALUES::PCL_INTERNAL
        PCL_INTERNAL = 0x64c
        PCL_INTERNAL_RESOURCES = "0-39"
        PCL_INTERNAL_CON_PCL_WE = 0x40000
        PCL_INTERNAL_CON_PCL_WE_OFFSET = 18
        PCL_INTERNAL_CON_PCL_WE_RESET = 0x0
        PCL_INTERNAL_CON_STAT_WE = 0x30000
        PCL_INTERNAL_CON_STAT_WE_OFFSET = 16
        PCL_INTERNAL_CON_STAT_WE_RESET = 0x0
        PCL_INTERNAL_CON_PCL = 0x4
        PCL_INTERNAL_CON_PCL_OFFSET = 2
        PCL_INTERNAL_CON_PCL_RESET = 0x0
        PCL_INTERNAL_CON_STAT = 0x3
        PCL_INTERNAL_CON_STAT_OFFSET = 0
        PCL_INTERNAL_CON_STAT_RESET = 0x0
        # Definitions for DAC_PCL_VALUES::PCL_Q2_GAIN
        PCL_Q2_GAIN = 0x650
        PCL_Q2_GAIN_RESOURCES = "0-39"
        PCL_Q2_GAIN_VAL = 0xffff
        PCL_Q2_GAIN_VAL_OFFSET = 0
        PCL_Q2_GAIN_VAL_RESET = 0x8000
        # Definitions for DAC_PCL_VALUES::PCL_Q2_OFFSET
        PCL_Q2_OFFSET = 0x654
        PCL_Q2_OFFSET_RESOURCES = "0-39"
        PCL_Q2_OFFSET_VAL = 0xffff
        PCL_Q2_OFFSET_VAL_OFFSET = 0
        PCL_Q2_OFFSET_VAL_RESET = 0x0
        # Definitions for DAC_PCL_VALUES::PCL_Q4_LO_GAIN
        PCL_Q4_LO_GAIN = 0x658
        PCL_Q4_LO_GAIN_RESOURCES = "0-39"
        PCL_Q4_LO_GAIN_VAL = 0xffff
        PCL_Q4_LO_GAIN_VAL_OFFSET = 0
        PCL_Q4_LO_GAIN_VAL_RESET = 0x8000
        # Definitions for DAC_PCL_VALUES::PCL_Q4_LO_OFFSET
        PCL_Q4_LO_OFFSET = 0x65c
        PCL_Q4_LO_OFFSET_RESOURCES = "0-39"
        PCL_Q4_LO_OFFSET_VAL = 0xffff
        PCL_Q4_LO_OFFSET_VAL_OFFSET = 0
        PCL_Q4_LO_OFFSET_VAL_RESET = 0x0
        # Definitions for DAC_PCL_VALUES::PCL_Q4_HI_GAIN
        PCL_Q4_HI_GAIN = 0x660
        PCL_Q4_HI_GAIN_RESOURCES = "0-39"
        PCL_Q4_HI_GAIN_VAL = 0xffff
        PCL_Q4_HI_GAIN_VAL_OFFSET = 0
        PCL_Q4_HI_GAIN_VAL_RESET = 0x8000
        # Definitions for DAC_PCL_VALUES::PCL_Q4_HI_OFFSET
        PCL_Q4_HI_OFFSET = 0x664
        PCL_Q4_HI_OFFSET_RESOURCES = "0-39"
        PCL_Q4_HI_OFFSET_VAL = 0xffff
        PCL_Q4_HI_OFFSET_VAL_OFFSET = 0
        PCL_Q4_HI_OFFSET_VAL_RESET = 0x0
        # Definitions for DAC_PCL_VALUES::PCL_LEV_GAIN
        PCL_LEV_GAIN = 0x668
        PCL_LEV_GAIN_RESOURCES = "0-39"
        PCL_LEV_GAIN_VAL = 0xffff
        PCL_LEV_GAIN_VAL_OFFSET = 0
        PCL_LEV_GAIN_VAL_RESET = 0x8000
        # Definitions for DAC_PCL_VALUES::PCL_LEV_OFFSET
        PCL_LEV_OFFSET = 0x66c
        PCL_LEV_OFFSET_RESOURCES = "0-39"
        PCL_LEV_OFFSET_VAL = 0xffff
        PCL_LEV_OFFSET_VAL_OFFSET = 0
        PCL_LEV_OFFSET_VAL_RESET = 0x0
        # Definitions for DAC_PCL_VALUES::PCL_VPROT_POS_GAIN
        PCL_VPROT_POS_GAIN = 0x670
        PCL_VPROT_POS_GAIN_RESOURCES = "0-39"
        PCL_VPROT_POS_GAIN_VAL = 0xffff
        PCL_VPROT_POS_GAIN_VAL_OFFSET = 0
        PCL_VPROT_POS_GAIN_VAL_RESET = 0x8000
        # Definitions for DAC_PCL_VALUES::PCL_VPROT_POS_OFFSET
        PCL_VPROT_POS_OFFSET = 0x674
        PCL_VPROT_POS_OFFSET_RESOURCES = "0-39"
        PCL_VPROT_POS_OFFSET_VAL = 0xffff
        PCL_VPROT_POS_OFFSET_VAL_OFFSET = 0
        PCL_VPROT_POS_OFFSET_VAL_RESET = 0x0
 
        #class HAWK : #DPS_MEASURE
        # Definitions for DPS_MEASURE::DPS_MEASURE_CONFIG
        DPS_MEASURE_CONFIG = 0x680
        DPS_MEASURE_CONFIG_RESOURCES = "0-39"
        DPS_MEASURE_CONFIG_STORE_ALL_WE = 0x80000000
        DPS_MEASURE_CONFIG_STORE_ALL_WE_OFFSET = 31
        DPS_MEASURE_CONFIG_STORE_ALL_WE_RESET = 0x0
        DPS_MEASURE_CONFIG_AVG_COUNT_WE = 0xf000000
        DPS_MEASURE_CONFIG_AVG_COUNT_WE_OFFSET = 24
        DPS_MEASURE_CONFIG_AVG_COUNT_WE_RESET = 0x0
        DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE = 0xff0000
        DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE_OFFSET = 16
        DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE_RESET = 0x0
        DPS_MEASURE_CONFIG_STORE_ALL = 0x8000
        DPS_MEASURE_CONFIG_STORE_ALL_OFFSET = 15
        DPS_MEASURE_CONFIG_STORE_ALL_RESET = 0x0
        DPS_MEASURE_CONFIG_AVG_COUNT = 0xf00
        DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET = 8
        DPS_MEASURE_CONFIG_AVG_COUNT_RESET = 0x0
        DPS_MEASURE_CONFIG_SAMPLE_PERIOD = 0xff
        DPS_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET = 0
        DPS_MEASURE_CONFIG_SAMPLE_PERIOD_RESET = 0x0
        # Definitions for DPS_MEASURE::DPS_SETTLING_DELAY
        DPS_SETTLING_DELAY = 0x684
        DPS_SETTLING_DELAY_RESOURCES = "0-39"
        DPS_SETTLING_DELAY_RANGE_WE = 0x1000000
        DPS_SETTLING_DELAY_RANGE_WE_OFFSET = 24
        DPS_SETTLING_DELAY_RANGE_WE_RESET = 0x0
        DPS_SETTLING_DELAY_DELAY_WE = 0xff0000
        DPS_SETTLING_DELAY_DELAY_WE_OFFSET = 16
        DPS_SETTLING_DELAY_DELAY_WE_RESET = 0x0
        DPS_SETTLING_DELAY_RANGE = 0x100
        DPS_SETTLING_DELAY_RANGE_OFFSET = 8
        DPS_SETTLING_DELAY_DELAY = 0xff
        DPS_SETTLING_DELAY_DELAY_OFFSET = 0
 
        #class HAWK : #PVM_MEASURE
        # Definitions for PVM_MEASURE::PVM_MEASURE_CONFIG
        PVM_MEASURE_CONFIG = 0x700
        PVM_MEASURE_CONFIG_RESOURCES = "0-39"
        PVM_MEASURE_CONFIG_STORE_ALL_WE = 0x80000000
        PVM_MEASURE_CONFIG_STORE_ALL_WE_OFFSET = 31
        PVM_MEASURE_CONFIG_STORE_ALL_WE_RESET = 0x0
        PVM_MEASURE_CONFIG_LOOPBACK_WE = 0x40000000
        PVM_MEASURE_CONFIG_LOOPBACK_WE_OFFSET = 30
        PVM_MEASURE_CONFIG_LOOPBACK_WE_RESET = 0x0
        PVM_MEASURE_CONFIG_NULL_WE = 0x20000000
        PVM_MEASURE_CONFIG_NULL_WE_OFFSET = 29
        PVM_MEASURE_CONFIG_NULL_WE_RESET = 0x0
        PVM_MEASURE_CONFIG_AUTO_NULL_WE = 0x10000000
        PVM_MEASURE_CONFIG_AUTO_NULL_WE_OFFSET = 28
        PVM_MEASURE_CONFIG_AUTO_NULL_WE_RESET = 0x0
        PVM_MEASURE_CONFIG_AVG_COUNT_WE = 0xf000000
        PVM_MEASURE_CONFIG_AVG_COUNT_WE_OFFSET = 24
        PVM_MEASURE_CONFIG_AVG_COUNT_WE_RESET = 0x0
        PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE = 0xff0000
        PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE_OFFSET = 16
        PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE_RESET = 0x0
        PVM_MEASURE_CONFIG_STORE_ALL = 0x8000
        PVM_MEASURE_CONFIG_STORE_ALL_OFFSET = 15
        PVM_MEASURE_CONFIG_STORE_ALL_RESET = 0x0
        PVM_MEASURE_CONFIG_LOOPBACK = 0x4000
        PVM_MEASURE_CONFIG_LOOPBACK_OFFSET = 14
        PVM_MEASURE_CONFIG_LOOPBACK_RESET = 0x0
        PVM_MEASURE_CONFIG_NULL = 0x2000
        PVM_MEASURE_CONFIG_NULL_OFFSET = 13
        PVM_MEASURE_CONFIG_NULL_RESET = 0x0
        PVM_MEASURE_CONFIG_AUTO_NULL = 0x1000
        PVM_MEASURE_CONFIG_AUTO_NULL_OFFSET = 12
        PVM_MEASURE_CONFIG_AUTO_NULL_RESET = 0x0
        PVM_MEASURE_CONFIG_AVG_COUNT = 0xf00
        PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET = 8
        PVM_MEASURE_CONFIG_AVG_COUNT_RESET = 0x0
        PVM_MEASURE_CONFIG_SAMPLE_PERIOD = 0xff
        PVM_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET = 0
        PVM_MEASURE_CONFIG_SAMPLE_PERIOD_RESET = 0x0
        # Definitions for PVM_MEASURE::PVM_SETTLING_DELAY
        PVM_SETTLING_DELAY = 0x704
        PVM_SETTLING_DELAY_RESOURCES = "0-39"
        PVM_SETTLING_DELAY_MANU_WE = 0x2000000
        PVM_SETTLING_DELAY_MANU_WE_OFFSET = 25
        PVM_SETTLING_DELAY_MANU_WE_RESET = 0x0
        PVM_SETTLING_DELAY_RANGE_WE = 0x1000000
        PVM_SETTLING_DELAY_RANGE_WE_OFFSET = 24
        PVM_SETTLING_DELAY_RANGE_WE_RESET = 0x0
        PVM_SETTLING_DELAY_VAL_WE = 0xff0000
        PVM_SETTLING_DELAY_VAL_WE_OFFSET = 16
        PVM_SETTLING_DELAY_VAL_WE_RESET = 0x0
        PVM_SETTLING_DELAY_MANU = 0x200
        PVM_SETTLING_DELAY_MANU_OFFSET = 9
        PVM_SETTLING_DELAY_MANU_RESET = 0x0
        PVM_SETTLING_DELAY_RANGE = 0x100
        PVM_SETTLING_DELAY_RANGE_OFFSET = 8
        PVM_SETTLING_DELAY_RANGE_RESET = 0x0
        PVM_SETTLING_DELAY_VAL = 0xff
        PVM_SETTLING_DELAY_VAL_OFFSET = 0
        PVM_SETTLING_DELAY_VAL_RESET = 0x0
        # Definitions for PVM_MEASURE::PVM_LOOP_DATA
        PVM_LOOP_DATA = 0x708
        PVM_LOOP_DATA_RESOURCES = "0-39"
        PVM_LOOP_DATA_VAL = 0x1fffff
        PVM_LOOP_DATA_VAL_OFFSET = 0
 
        #class HAWK : #PCL_MEASURE
        # Definitions for PCL_MEASURE::PCL_MEASURE_CONFIG
        PCL_MEASURE_CONFIG = 0x780
        PCL_MEASURE_CONFIG_RESOURCES = "0-39"
        PCL_MEASURE_CONFIG_STORE_ALL_WE = 0x80000000
        PCL_MEASURE_CONFIG_STORE_ALL_WE_OFFSET = 31
        PCL_MEASURE_CONFIG_STORE_ALL_WE_RESET = 0x0
        PCL_MEASURE_CONFIG_AVG_COUNT_WE = 0xf000000
        PCL_MEASURE_CONFIG_AVG_COUNT_WE_OFFSET = 24
        PCL_MEASURE_CONFIG_AVG_COUNT_WE_RESET = 0x0
        PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE = 0xff0000
        PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE_OFFSET = 16
        PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE_RESET = 0x0
        PCL_MEASURE_CONFIG_STORE_ALL = 0x8000
        PCL_MEASURE_CONFIG_STORE_ALL_OFFSET = 15
        PCL_MEASURE_CONFIG_STORE_ALL_RESET = 0x0
        PCL_MEASURE_CONFIG_AVG_COUNT = 0xf00
        PCL_MEASURE_CONFIG_AVG_COUNT_OFFSET = 8
        PCL_MEASURE_CONFIG_AVG_COUNT_RESET = 0x0
        PCL_MEASURE_CONFIG_SAMPLE_PERIOD = 0xff
        PCL_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET = 0
        PCL_MEASURE_CONFIG_SAMPLE_PERIOD_RESET = 0x0
        # Definitions for PCL_MEASURE::PCL_SETTLING_DELAY
        PCL_SETTLING_DELAY = 0x784
        PCL_SETTLING_DELAY_RESOURCES = "0-39"
        PCL_SETTLING_DELAY_VAL_WE = 0xff0000
        PCL_SETTLING_DELAY_VAL_WE_OFFSET = 16
        PCL_SETTLING_DELAY_VAL = 0xff
        PCL_SETTLING_DELAY_VAL_OFFSET = 0
        # Definitions for PCL_MEASURE::PCL_CONNECT
        PCL_CONNECT = 0x788
        PCL_CONNECT_RESOURCES = "0-39"
        PCL_CONNECT_ENABLE_WE = 0x200000
        PCL_CONNECT_ENABLE_WE_OFFSET = 21
        PCL_CONNECT_ENABLE_WE_RESET = 0x0
        PCL_CONNECT_CON_SNS_WE = 0x100000
        PCL_CONNECT_CON_SNS_WE_OFFSET = 20
        PCL_CONNECT_CON_SNS_WE_RESET = 0x0
        PCL_CONNECT_CON_FRC_WE = 0x80000
        PCL_CONNECT_CON_FRC_WE_OFFSET = 19
        PCL_CONNECT_CON_FRC_WE_RESET = 0x0
        PCL_CONNECT_CONNECT_WE = 0x40000
        PCL_CONNECT_CONNECT_WE_OFFSET = 18
        PCL_CONNECT_CONNECT_WE_RESET = 0x0
        PCL_CONNECT_PCL_MODE_WE = 0x30000
        PCL_CONNECT_PCL_MODE_WE_OFFSET = 16
        PCL_CONNECT_PCL_MODE_WE_RESET = 0x0
        PCL_CONNECT_PCL_SEL = 0xf00
        PCL_CONNECT_PCL_SEL_OFFSET = 8
        PCL_CONNECT_PCL_SEL_RESET = 0x0
        PCL_CONNECT_ENABLE = 0x20
        PCL_CONNECT_ENABLE_OFFSET = 5
        PCL_CONNECT_CON_SNS = 0x10
        PCL_CONNECT_CON_SNS_OFFSET = 4
        PCL_CONNECT_CON_FRC = 0x8
        PCL_CONNECT_CON_FRC_OFFSET = 3
        PCL_CONNECT_CONNECT = 0x4
        PCL_CONNECT_CONNECT_OFFSET = 2
        PCL_CONNECT_PCL_MODE = 0x3
        PCL_CONNECT_PCL_MODE_OFFSET = 0
        # Definitions for PCL_MEASURE::PCL_STATUS
        PCL_STATUS = 0x78c
        PCL_STATUS_RESOURCES = "0-39"
        PCL_STATUS_TSD_HI_WE = 0x100000
        PCL_STATUS_TSD_HI_WE_OFFSET = 20
        PCL_STATUS_TSD_HI_WE_RESET = 0x0
        PCL_STATUS_TSD_LO_WE = 0x80000
        PCL_STATUS_TSD_LO_WE_OFFSET = 19
        PCL_STATUS_TSD_LO_WE_RESET = 0x0
        PCL_STATUS_PCL_OVLD_WE = 0x20000
        PCL_STATUS_PCL_OVLD_WE_OFFSET = 17
        PCL_STATUS_PCL_OVLD_WE_RESET = 0x0
        PCL_STATUS_ALM_WE = 0x10000
        PCL_STATUS_ALM_WE_OFFSET = 16
        PCL_STATUS_ALM_WE_RESET = 0x0
        PCL_STATUS_TSD_HI_LEV = 0x100
        PCL_STATUS_TSD_HI_LEV_OFFSET = 8
        PCL_STATUS_TSD_LO_LEV = 0x80
        PCL_STATUS_TSD_LO_LEV_OFFSET = 7
        PCL_STATUS_PCL_OLVD_LEV = 0x20
        PCL_STATUS_PCL_OLVD_LEV_OFFSET = 5
        PCL_STATUS_TSD_HI = 0x10
        PCL_STATUS_TSD_HI_OFFSET = 4
        PCL_STATUS_TSD_LO = 0x8
        PCL_STATUS_TSD_LO_OFFSET = 3
        PCL_STATUS_PCL_OVLD = 0x2
        PCL_STATUS_PCL_OVLD_OFFSET = 1
        PCL_STATUS_ALM = 0x1
        PCL_STATUS_ALM_OFFSET = 0
        # Definitions for PCL_MEASURE::PCL0_CONFIG
        PCL0_CONFIG = 0x790
        PCL0_CONFIG_RESOURCES = "0-39"
        PCL0_CONFIG_LO_CON_WE = 0x10000000
        PCL0_CONFIG_LO_CON_WE_OFFSET = 28
        PCL0_CONFIG_LO_CON_WE_RESET = 0x0
        PCL0_CONFIG_HI_CON_WE = 0x8000000
        PCL0_CONFIG_HI_CON_WE_OFFSET = 27
        PCL0_CONFIG_HI_CON_WE_RESET = 0x0
        PCL0_CONFIG_LO_EN_WE = 0x4000000
        PCL0_CONFIG_LO_EN_WE_OFFSET = 26
        PCL0_CONFIG_LO_EN_WE_RESET = 0x0
        PCL0_CONFIG_HI_EN_WE = 0x2000000
        PCL0_CONFIG_HI_EN_WE_OFFSET = 25
        PCL0_CONFIG_HI_EN_WE_RESET = 0x0
        PCL0_CONFIG_SEL_Q4_WE = 0x1000000
        PCL0_CONFIG_SEL_Q4_WE_OFFSET = 24
        PCL0_CONFIG_SEL_Q4_WE_RESET = 0x0
        PCL0_CONFIG_CON_SNS_WE = 0xf00000
        PCL0_CONFIG_CON_SNS_WE_OFFSET = 20
        PCL0_CONFIG_CON_SNS_WE_RESET = 0x0
        PCL0_CONFIG_CON_FRC_WE = 0xf0000
        PCL0_CONFIG_CON_FRC_WE_OFFSET = 16
        PCL0_CONFIG_CON_FRC_WE_RESET = 0x0
        PCL0_CONFIG_LO_CON = 0x1000
        PCL0_CONFIG_LO_CON_OFFSET = 12
        PCL0_CONFIG_LO_CON_RESET = 0x0
        PCL0_CONFIG_HI_CON = 0x800
        PCL0_CONFIG_HI_CON_OFFSET = 11
        PCL0_CONFIG_HI_CON_RESET = 0x0
        PCL0_CONFIG_LO_EN = 0x400
        PCL0_CONFIG_LO_EN_OFFSET = 10
        PCL0_CONFIG_LO_EN_RESET = 0x0
        PCL0_CONFIG_HI_EN = 0x200
        PCL0_CONFIG_HI_EN_OFFSET = 9
        PCL0_CONFIG_HI_EN_RESET = 0x0
        PCL0_CONFIG_SEL_Q4 = 0x100
        PCL0_CONFIG_SEL_Q4_OFFSET = 8
        PCL0_CONFIG_SEL_Q4_RESET = 0x0
        PCL0_CONFIG_CON_SNS = 0xf0
        PCL0_CONFIG_CON_SNS_OFFSET = 4
        PCL0_CONFIG_CON_SNS_RESET = 0x0
        PCL0_CONFIG_CON_FRC = 0xf
        PCL0_CONFIG_CON_FRC_OFFSET = 0
        PCL0_CONFIG_CON_FRC_RESET = 0x0
        # Definitions for PCL_MEASURE::PCL1_CONFIG
        PCL1_CONFIG = 0x794
        PCL1_CONFIG_RESOURCES = "0-39"
        PCL1_CONFIG_LO_CON_WE = 0x10000000
        PCL1_CONFIG_LO_CON_WE_OFFSET = 28
        PCL1_CONFIG_LO_CON_WE_RESET = 0x0
        PCL1_CONFIG_HI_CON_WE = 0x8000000
        PCL1_CONFIG_HI_CON_WE_OFFSET = 27
        PCL1_CONFIG_HI_CON_WE_RESET = 0x0
        PCL1_CONFIG_LO_EN_WE = 0x4000000
        PCL1_CONFIG_LO_EN_WE_OFFSET = 26
        PCL1_CONFIG_LO_EN_WE_RESET = 0x0
        PCL1_CONFIG_HI_EN_WE = 0x2000000
        PCL1_CONFIG_HI_EN_WE_OFFSET = 25
        PCL1_CONFIG_HI_EN_WE_RESET = 0x0
        PCL1_CONFIG_SEL_Q4_WE = 0x1000000
        PCL1_CONFIG_SEL_Q4_WE_OFFSET = 24
        PCL1_CONFIG_SEL_Q4_WE_RESET = 0x0
        PCL1_CONFIG_CON_SNS_WE = 0xf00000
        PCL1_CONFIG_CON_SNS_WE_OFFSET = 20
        PCL1_CONFIG_CON_SNS_WE_RESET = 0x0
        PCL1_CONFIG_CON_FRC_WE = 0xf0000
        PCL1_CONFIG_CON_FRC_WE_OFFSET = 16
        PCL1_CONFIG_CON_FRC_WE_RESET = 0x0
        PCL1_CONFIG_LO_CON = 0x1000
        PCL1_CONFIG_LO_CON_OFFSET = 12
        PCL1_CONFIG_LO_CON_RESET = 0x0
        PCL1_CONFIG_HI_CON = 0x800
        PCL1_CONFIG_HI_CON_OFFSET = 11
        PCL1_CONFIG_HI_CON_RESET = 0x0
        PCL1_CONFIG_LO_EN = 0x400
        PCL1_CONFIG_LO_EN_OFFSET = 10
        PCL1_CONFIG_LO_EN_RESET = 0x0
        PCL1_CONFIG_HI_EN = 0x200
        PCL1_CONFIG_HI_EN_OFFSET = 9
        PCL1_CONFIG_HI_EN_RESET = 0x0
        PCL1_CONFIG_SEL_Q4 = 0x100
        PCL1_CONFIG_SEL_Q4_OFFSET = 8
        PCL1_CONFIG_SEL_Q4_RESET = 0x0
        PCL1_CONFIG_CON_SNS = 0xf0
        PCL1_CONFIG_CON_SNS_OFFSET = 4
        PCL1_CONFIG_CON_SNS_RESET = 0x0
        PCL1_CONFIG_CON_FRC = 0xf
        PCL1_CONFIG_CON_FRC_OFFSET = 0
        PCL1_CONFIG_CON_FRC_RESET = 0x0
 
        #class HAWK : #PORT_EXP_REGS
        # Definitions for PORT_EXP_REGS::PORT_EXP1
        PORT_EXP1 = 0x7c0
        PORT_EXP1_RESOURCES = "0-39"
        PORT_EXP1_PCL1_SEL_Q4 = 0x2000000
        PORT_EXP1_PCL1_SEL_Q4_OFFSET = 25
        PORT_EXP1_PCL1_SEL_Q4_RESET = 0x0
        PORT_EXP1_PCL1_HI_CON = 0x1000000
        PORT_EXP1_PCL1_HI_CON_OFFSET = 24
        PORT_EXP1_PCL1_HI_CON_RESET = 0x0
        PORT_EXP1_PCL1_CON_FRC_CH0 = 0x800000
        PORT_EXP1_PCL1_CON_FRC_CH0_OFFSET = 23
        PORT_EXP1_PCL1_CON_FRC_CH0_RESET = 0x0
        PORT_EXP1_PCL1_LO_CON = 0x400000
        PORT_EXP1_PCL1_LO_CON_OFFSET = 22
        PORT_EXP1_PCL1_LO_CON_RESET = 0x0
        PORT_EXP1_PCL0_HI_EN = 0x200000
        PORT_EXP1_PCL0_HI_EN_OFFSET = 21
        PORT_EXP1_PCL0_HI_EN_RESET = 0x0
        PORT_EXP1_PCL1_LO_EN = 0x100000
        PORT_EXP1_PCL1_LO_EN_OFFSET = 20
        PORT_EXP1_PCL1_LO_EN_RESET = 0x0
        PORT_EXP1_PCL0_HI_CON = 0x80000
        PORT_EXP1_PCL0_HI_CON_OFFSET = 19
        PORT_EXP1_PCL0_HI_CON_RESET = 0x0
        PORT_EXP1_PCL0_CON_FRC_CH2 = 0x40000
        PORT_EXP1_PCL0_CON_FRC_CH2_OFFSET = 18
        PORT_EXP1_PCL0_CON_FRC_CH2_RESET = 0x0
        PORT_EXP1_PCL0_CON_FRC_CH1 = 0x20000
        PORT_EXP1_PCL0_CON_FRC_CH1_OFFSET = 17
        PORT_EXP1_PCL0_CON_FRC_CH1_RESET = 0x0
        PORT_EXP1_PCL0_CON_FRC_CH3 = 0x10000
        PORT_EXP1_PCL0_CON_FRC_CH3_OFFSET = 16
        PORT_EXP1_PCL0_CON_FRC_CH3_RESET = 0x0
        PORT_EXP1_PCL1_CON_FRC_CH1 = 0x8000
        PORT_EXP1_PCL1_CON_FRC_CH1_OFFSET = 15
        PORT_EXP1_PCL1_CON_FRC_CH1_RESET = 0x0
        PORT_EXP1_PCL1_CON_FRC_CH2 = 0x4000
        PORT_EXP1_PCL1_CON_FRC_CH2_OFFSET = 14
        PORT_EXP1_PCL1_CON_FRC_CH2_RESET = 0x0
        PORT_EXP1_PCL1_CON_SNS_CH1 = 0x2000
        PORT_EXP1_PCL1_CON_SNS_CH1_OFFSET = 13
        PORT_EXP1_PCL1_CON_SNS_CH1_RESET = 0x0
        PORT_EXP1_PCL1_CON_SNS_CH0 = 0x1000
        PORT_EXP1_PCL1_CON_SNS_CH0_OFFSET = 12
        PORT_EXP1_PCL1_CON_SNS_CH0_RESET = 0x0
        PORT_EXP1_PCL1_CON_SNS_CH2 = 0x800
        PORT_EXP1_PCL1_CON_SNS_CH2_OFFSET = 11
        PORT_EXP1_PCL1_CON_SNS_CH2_RESET = 0x0
        PORT_EXP1_PCL1_CON_FRC_CH3 = 0x400
        PORT_EXP1_PCL1_CON_FRC_CH3_OFFSET = 10
        PORT_EXP1_PCL1_CON_FRC_CH3_RESET = 0x0
        PORT_EXP1_PCL1_CON_SNS_CH3 = 0x200
        PORT_EXP1_PCL1_CON_SNS_CH3_OFFSET = 9
        PORT_EXP1_PCL1_CON_SNS_CH3_RESET = 0x0
        PORT_EXP1_PCL0_SEL_Q4 = 0x100
        PORT_EXP1_PCL0_SEL_Q4_OFFSET = 8
        PORT_EXP1_PCL0_SEL_Q4_RESET = 0x0
        PORT_EXP1_PCL0_LO_EN = 0x80
        PORT_EXP1_PCL0_LO_EN_OFFSET = 7
        PORT_EXP1_PCL0_LO_EN_RESET = 0x0
        PORT_EXP1_PCL0_CON_SNS_CH2 = 0x40
        PORT_EXP1_PCL0_CON_SNS_CH2_OFFSET = 6
        PORT_EXP1_PCL0_CON_SNS_CH2_RESET = 0x0
        PORT_EXP1_PCL0_CON_SNS_CH3 = 0x20
        PORT_EXP1_PCL0_CON_SNS_CH3_OFFSET = 5
        PORT_EXP1_PCL0_CON_SNS_CH3_RESET = 0x0
        PORT_EXP1_PCL0_CON_SNS_CH1 = 0x10
        PORT_EXP1_PCL0_CON_SNS_CH1_OFFSET = 4
        PORT_EXP1_PCL0_CON_SNS_CH1_RESET = 0x0
        PORT_EXP1_PCL0_CON_SNS_CH0 = 0x8
        PORT_EXP1_PCL0_CON_SNS_CH0_OFFSET = 3
        PORT_EXP1_PCL0_CON_SNS_CH0_RESET = 0x0
        PORT_EXP1_PCL0_LO_CON = 0x4
        PORT_EXP1_PCL0_LO_CON_OFFSET = 2
        PORT_EXP1_PCL0_LO_CON_RESET = 0x0
        PORT_EXP1_PCL0_CON_FRC_CH0 = 0x2
        PORT_EXP1_PCL0_CON_FRC_CH0_OFFSET = 1
        PORT_EXP1_PCL0_CON_FRC_CH0_RESET = 0x0
        PORT_EXP1_PCL1_HI_EN = 0x1
        PORT_EXP1_PCL1_HI_EN_OFFSET = 0
        PORT_EXP1_PCL1_HI_EN_RESET = 0x0
        # Definitions for PORT_EXP_REGS::PORT_EXP2
        PORT_EXP2 = 0x7c8
        PORT_EXP2_RESOURCES = "0-39"
        PORT_EXP2_CON_BP = 0xff000000
        PORT_EXP2_CON_BP_OFFSET = 24
        PORT_EXP2_CON_BP_RESET = 0x0
        PORT_EXP2_CBIT = 0xff0000
        PORT_EXP2_CBIT_OFFSET = 16
        PORT_EXP2_CBIT_RESET = 0x0
        PORT_EXP2_DPS_CON_CAL = 0xff00
        PORT_EXP2_DPS_CON_CAL_OFFSET = 8
        PORT_EXP2_DPS_CON_CAL_RESET = 0x0
        PORT_EXP2_PVM_BYPASS3 = 0x80
        PORT_EXP2_PVM_BYPASS3_OFFSET = 7
        PORT_EXP2_PVM_BYPASS3_RESET = 0x0
        PORT_EXP2_PVM_BYPASS6 = 0x40
        PORT_EXP2_PVM_BYPASS6_OFFSET = 6
        PORT_EXP2_PVM_BYPASS6_RESET = 0x0
        PORT_EXP2_PVM_BYPASS4 = 0x20
        PORT_EXP2_PVM_BYPASS4_OFFSET = 5
        PORT_EXP2_PVM_BYPASS4_RESET = 0x0
        PORT_EXP2_PVM_BYPASS7 = 0x10
        PORT_EXP2_PVM_BYPASS7_OFFSET = 4
        PORT_EXP2_PVM_BYPASS7_RESET = 0x0
        PORT_EXP2_PVM_BYPASS1 = 0x8
        PORT_EXP2_PVM_BYPASS1_OFFSET = 3
        PORT_EXP2_PVM_BYPASS1_RESET = 0x0
        PORT_EXP2_PVM_BYPASS0 = 0x4
        PORT_EXP2_PVM_BYPASS0_OFFSET = 2
        PORT_EXP2_PVM_BYPASS0_RESET = 0x0
        PORT_EXP2_PVM_BYPASS2 = 0x2
        PORT_EXP2_PVM_BYPASS2_OFFSET = 1
        PORT_EXP2_PVM_BYPASS2_RESET = 0x0
        PORT_EXP2_PVM_BYPASS5 = 0x1
        PORT_EXP2_PVM_BYPASS5_OFFSET = 0
        PORT_EXP2_PVM_BYPASS5_RESET = 0x0
 
        #class HAWK : #LBW_TMU_REGS_Page8
        # Definitions for LBW_TMU_REGS_Page8::TMU_LB_FREQ_CSR
        TMU_LB_FREQ_CSR = 0x800
        TMU_LB_FREQ_CSR_MB = 0xe0000000
        TMU_LB_FREQ_CSR_MB_OFFSET = 29
        TMU_LB_FREQ_CSR_MB_RESET = 0x0
        TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE = 0x18000000
        TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE_OFFSET = 27
        TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE_RESET = 0x0
        TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE = 0x7e00000
        TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE_OFFSET = 21
        TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE_RESET = 0x0
        TMU_LB_FREQ_CSR_EN_WE = 0x1c0000
        TMU_LB_FREQ_CSR_EN_WE_OFFSET = 18
        TMU_LB_FREQ_CSR_EN_WE_RESET = 0x0
        TMU_LB_FREQ_CSR_TMU_WRITE_ERROR = 0x8000
        TMU_LB_FREQ_CSR_TMU_WRITE_ERROR_OFFSET = 15
        TMU_LB_FREQ_CSR_TMU_WRITE_ERROR_RESET = 0x0
        TMU_LB_FREQ_CSR_RESOURCE_TYPE = 0x1800
        TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET = 11
        TMU_LB_FREQ_CSR_RESOURCE_TYPE_RESET = 0x0
        TMU_LB_FREQ_CSR_RESOURCE_NUMBER = 0x7e0
        TMU_LB_FREQ_CSR_RESOURCE_NUMBER_OFFSET = 5
        TMU_LB_FREQ_CSR_RESOURCE_NUMBER_RESET = 0x0
        TMU_LB_FREQ_CSR_EN = 0x1c
        TMU_LB_FREQ_CSR_EN_OFFSET = 2
        TMU_LB_FREQ_CSR_EN_RESET = 0x0
        TMU_LB_FREQ_CSR_ARMD = 0x2
        TMU_LB_FREQ_CSR_ARMD_OFFSET = 1
        TMU_LB_FREQ_CSR_ARMD_RESET = 0x0
        TMU_LB_FREQ_CSR_BSY = 0x1
        TMU_LB_FREQ_CSR_BSY_OFFSET = 0
        TMU_LB_FREQ_CSR_BSY_RESET = 0x0
        # Definitions for LBW_TMU_REGS_Page8::TMU_LB_FREQ_GATE
        TMU_LB_FREQ_GATE = 0x804
        TMU_LB_FREQ_GATE_VAL = 0xffffffff
        TMU_LB_FREQ_GATE_VAL_OFFSET = 0
        TMU_LB_FREQ_GATE_VAL_RESET = 0x0
        TMU_LB_FREQ_GATE_VAL_LSB = 20.0e-9
        # Definitions for LBW_TMU_REGS_Page8::TMU_LB_FREQ_CTR
        TMU_LB_FREQ_CTR = 0x808
        TMU_LB_FREQ_CTR_RESOURCES = "0-39"
        TMU_LB_FREQ_CTR_OVF = 0x10000000
        TMU_LB_FREQ_CTR_OVF_OFFSET = 28
        TMU_LB_FREQ_CTR_OVF_RESET = 0x0
        TMU_LB_FREQ_CTR_CTR = 0xfffffff
        TMU_LB_FREQ_CTR_CTR_OFFSET = 0
        TMU_LB_FREQ_CTR_CTR_RESET = 0x0
        # Definitions for LBW_TMU_REGS_Page8::TMU_LB_GATE_DLY
        TMU_LB_GATE_DLY = 0x80c
        TMU_LB_GATE_DLY_RESOURCES = "0-39"
        TMU_LB_GATE_DLY_EN_WE = 0x2000000
        TMU_LB_GATE_DLY_EN_WE_OFFSET = 25
        TMU_LB_GATE_DLY_EN_WE_RESET = 0x0
        TMU_LB_GATE_DLY_CMP_WE = 0x1000000
        TMU_LB_GATE_DLY_CMP_WE_OFFSET = 24
        TMU_LB_GATE_DLY_CMP_WE_RESET = 0x0
        TMU_LB_GATE_DLY_DLY_WE = 0xff0000
        TMU_LB_GATE_DLY_DLY_WE_OFFSET = 16
        TMU_LB_GATE_DLY_DLY_WE_RESET = 0x0
        TMU_LB_GATE_DLY_EN = 0x200
        TMU_LB_GATE_DLY_EN_OFFSET = 9
        TMU_LB_GATE_DLY_EN_RESET = 0x0
        TMU_LB_GATE_DLY_CMP = 0x100
        TMU_LB_GATE_DLY_CMP_OFFSET = 8
        TMU_LB_GATE_DLY_CMP_RESET = 0x0
        TMU_LB_GATE_DLY_DLY = 0xff
        TMU_LB_GATE_DLY_DLY_OFFSET = 0
        TMU_LB_GATE_DLY_DLY_RESET = 0x0
        TMU_LB_GATE_DLY_DLY_LSB = 5.0e-9
        # Definitions for LBW_TMU_REGS_Page8::TSU_LB_CSR
        TSU_LB_CSR = 0x810
        TSU_LB_CSR_RSRC_TYPE_WE = 0x18000000
        TSU_LB_CSR_RSRC_TYPE_WE_OFFSET = 27
        TSU_LB_CSR_RSRC_TYPE_WE_RESET = 0x0
        TSU_LB_CSR_RSRC_NUM_WE = 0x7e00000
        TSU_LB_CSR_RSRC_NUM_WE_OFFSET = 21
        TSU_LB_CSR_RSRC_NUM_WE_RESET = 0x0
        TSU_LB_CSR_EN_WE = 0x1c0000
        TSU_LB_CSR_EN_WE_OFFSET = 18
        TSU_LB_CSR_EN_WE_RESET = 0x0
        TSU_LB_CSR_TSU_WR_ERR = 0x8000
        TSU_LB_CSR_TSU_WR_ERR_OFFSET = 15
        TSU_LB_CSR_TSU_WR_ERR_RESET = 0x0
        TSU_LB_CSR_RSRC_TYPE = 0x1800
        TSU_LB_CSR_RSRC_TYPE_OFFSET = 11
        TSU_LB_CSR_RSRC_TYPE_RESET = 0x0
        TSU_LB_CSR_RSRC_NUM = 0x7e0
        TSU_LB_CSR_RSRC_NUM_OFFSET = 5
        TSU_LB_CSR_RSRC_NUM_RESET = 0x0
        TSU_LB_CSR_EN = 0x1c
        TSU_LB_CSR_EN_OFFSET = 2
        TSU_LB_CSR_EN_RESET = 0x0
        TSU_LB_CSR_WT = 0x2
        TSU_LB_CSR_WT_OFFSET = 1
        TSU_LB_CSR_WT_RESET = 0x0
        TSU_LB_CSR_BSY = 0x1
        TSU_LB_CSR_BSY_OFFSET = 0
        TSU_LB_CSR_BSY_RESET = 0x0
        # Definitions for LBW_TMU_REGS_Page8::TSU_LB_STMP
        TSU_LB_STMP = 0x814
        TSU_LB_STMP_DAT = 0xfffffff
        TSU_LB_STMP_DAT_OFFSET = 0
        TSU_LB_STMP_DAT_RESET = 0x0
        TSU_LB_STMP_DAT_LSB = 20.0e-9
        # Definitions for LBW_TMU_REGS_Page8::TSU_LB_ADDR
        TSU_LB_ADDR = 0x818
        TSU_LB_ADDR_RESOURCES = "0-39"
        TSU_LB_ADDR_ADR = 0x1ff
        TSU_LB_ADDR_ADR_OFFSET = 0
        # Definitions for LBW_TMU_REGS_Page8::TSU_LB_MEM
        TSU_LB_MEM = 0x81c
        TSU_LB_MEM_RESOURCES = "0-39"
        TSU_LB_MEM_CHR = 0x80000000
        TSU_LB_MEM_CHR_OFFSET = 31
        TSU_LB_MEM_CHF = 0x40000000
        TSU_LB_MEM_CHF_OFFSET = 30
        TSU_LB_MEM_CLF = 0x20000000
        TSU_LB_MEM_CLF_OFFSET = 29
        TSU_LB_MEM_CLR = 0x10000000
        TSU_LB_MEM_CLR_OFFSET = 28
        TSU_LB_MEM_DATA = 0xfffffff
        TSU_LB_MEM_DATA_OFFSET = 0
        # Definitions for LBW_TMU_REGS_Page8::TSU_LB_CAPT_ADDR
        TSU_LB_CAPT_ADDR = 0x820
        TSU_LB_CAPT_ADDR_RESOURCES = "0-39"
        TSU_LB_CAPT_ADDR_VAL = 0x1ff
        TSU_LB_CAPT_ADDR_VAL_OFFSET = 0
        TSU_LB_CAPT_ADDR_VAL_RESET = 0x0
        # Definitions for LBW_TMU_REGS_Page8::TSU_LB_REQ_SMPL
        TSU_LB_REQ_SMPL = 0x824
        TSU_LB_REQ_SMPL_RESOURCES = "0-39"
        TSU_LB_REQ_SMPL_VAL = 0x1ff
        TSU_LB_REQ_SMPL_VAL_OFFSET = 0
        TSU_LB_REQ_SMPL_VAL_RESET = 0x0
        # Definitions for LBW_TMU_REGS_Page8::TSU_LB_MODE
        TSU_LB_MODE = 0x828
        TSU_LB_MODE_RESOURCES = "0-39"
        TSU_LB_MODE_CHR_WE = 0x2000000
        TSU_LB_MODE_CHR_WE_OFFSET = 25
        TSU_LB_MODE_CHR_WE_RESET = 0x0
        TSU_LB_MODE_CHF_WE = 0x1000000
        TSU_LB_MODE_CHF_WE_OFFSET = 24
        TSU_LB_MODE_CHF_WE_RESET = 0x0
        TSU_LB_MODE_CLF_WE = 0x800000
        TSU_LB_MODE_CLF_WE_OFFSET = 23
        TSU_LB_MODE_CLF_WE_RESET = 0x0
        TSU_LB_MODE_CLR_WE = 0x400000
        TSU_LB_MODE_CLR_WE_OFFSET = 22
        TSU_LB_MODE_CLR_WE_RESET = 0x0
        TSU_LB_MODE_REC_WE = 0x1c0000
        TSU_LB_MODE_REC_WE_OFFSET = 18
        TSU_LB_MODE_REC_WE_RESET = 0x0
        TSU_LB_MODE_BUSY_WE = 0x20000
        TSU_LB_MODE_BUSY_WE_OFFSET = 17
        TSU_LB_MODE_BUSY_WE_RESET = 0x0
        TSU_LB_MODE_CPOH = 0x800
        TSU_LB_MODE_CPOH_OFFSET = 11
        TSU_LB_MODE_CPOH_RESET = 0x0
        TSU_LB_MODE_CPOL = 0x400
        TSU_LB_MODE_CPOL_OFFSET = 10
        TSU_LB_MODE_CPOL_RESET = 0x0
        TSU_LB_MODE_CHR = 0x200
        TSU_LB_MODE_CHR_OFFSET = 9
        TSU_LB_MODE_CHR_RESET = 0x0
        TSU_LB_MODE_CHF = 0x100
        TSU_LB_MODE_CHF_OFFSET = 8
        TSU_LB_MODE_CHF_RESET = 0x0
        TSU_LB_MODE_CLF = 0x80
        TSU_LB_MODE_CLF_OFFSET = 7
        TSU_LB_MODE_CLF_RESET = 0x0
        TSU_LB_MODE_CLR = 0x40
        TSU_LB_MODE_CLR_OFFSET = 6
        TSU_LB_MODE_CLR_RESET = 0x0
        TSU_LB_MODE_REC = 0x1c
        TSU_LB_MODE_REC_OFFSET = 2
        TSU_LB_MODE_REC_RESET = 0x0
        TSU_LB_MODE_BUSY = 0x2
        TSU_LB_MODE_BUSY_OFFSET = 1
        TSU_LB_MODE_BUSY_RESET = 0x0
 
        #class HAWK : #OVERLOAD_PROT
        # Definitions for OVERLOAD_PROT::PWR_BLK0
        PWR_BLK0 = 0x300
        PWR_BLK0_RESOURCES = "0-39"
        PWR_BLK0_VAL = 0xffff
        PWR_BLK0_VAL_OFFSET = 0
        PWR_BLK0_VAL_RESET = 0x0
        # Definitions for OVERLOAD_PROT::PWR_BLK1
        PWR_BLK1 = 0x304
        PWR_BLK1_RESOURCES = "0-39"
        PWR_BLK1_VAL = 0xffff
        PWR_BLK1_VAL_OFFSET = 0
        PWR_BLK1_VAL_RESET = 0x0
        # Definitions for OVERLOAD_PROT::PWR_BLK2
        PWR_BLK2 = 0x308
        PWR_BLK2_RESOURCES = "0-39"
        PWR_BLK2_VAL = 0xffff
        PWR_BLK2_VAL_OFFSET = 0
        PWR_BLK2_VAL_RESET = 0x0
        # Definitions for OVERLOAD_PROT::PWR_BLK3
        PWR_BLK3 = 0x30c
        PWR_BLK3_RESOURCES = "0-39"
        PWR_BLK3_VAL = 0xffff
        PWR_BLK3_VAL_OFFSET = 0
        PWR_BLK3_VAL_RESET = 0x0
        # Definitions for OVERLOAD_PROT::PWR_BLK4
        PWR_BLK4 = 0x310
        PWR_BLK4_RESOURCES = "0-39"
        PWR_BLK4_VAL = 0xffff
        PWR_BLK4_VAL_OFFSET = 0
        PWR_BLK4_VAL_RESET = 0x0
        # Definitions for OVERLOAD_PROT::PWR_CUR_FPGA
        PWR_CUR_FPGA = 0x314
        PWR_CUR_FPGA_RESOURCES = "0-39"
        PWR_CUR_FPGA_VAL = 0xffff
        PWR_CUR_FPGA_VAL_OFFSET = 0
        PWR_CUR_FPGA_VAL_RESET = 0x0
        # Definitions for OVERLOAD_PROT::PWR_OTHER_FPGA
        PWR_OTHER_FPGA = 0x318
        PWR_OTHER_FPGA_RESOURCES = "0-39"
        PWR_OTHER_FPGA_VAL = 0xffff
        PWR_OTHER_FPGA_VAL_OFFSET = 0
        PWR_OTHER_FPGA_VAL_RESET = 0x0
        # Definitions for OVERLOAD_PROT::TOTAL_CALCULATED_POWER
        TOTAL_CALCULATED_POWER = 0x31c
        TOTAL_CALCULATED_POWER_RESOURCES = "0-39"
        TOTAL_CALCULATED_POWER_VAL = 0xffff
        TOTAL_CALCULATED_POWER_VAL_OFFSET = 0
        TOTAL_CALCULATED_POWER_VAL_RESET = 0x0
        # Definitions for OVERLOAD_PROT::PWR_LIMIT_CODE
        PWR_LIMIT_CODE = 0x320
        PWR_LIMIT_CODE_RESOURCES = "0-39"
        PWR_LIMIT_CODE_VAL = 0xffff
        PWR_LIMIT_CODE_VAL_OFFSET = 0
        # Definitions for OVERLOAD_PROT::PWR_LIMIT
        PWR_LIMIT = 0x324
        PWR_LIMIT_RESOURCES = "0-39"
        PWR_LIMIT_VAL = 0xffff
        PWR_LIMIT_VAL_OFFSET = 0
        PWR_LIMIT_VAL_RESET = 0x960
 
        #class HAWK : #CURRENT_CLAMPS
        # Definitions for CURRENT_CLAMPS::CLL_DAC
        CLL_DAC = 0x560
        CLL_DAC_RESOURCES = "0-39"
        CLL_DAC_VAL = 0xffffffff
        CLL_DAC_VAL_OFFSET = 0
        # Definitions for CURRENT_CLAMPS::CLH_DAC
        CLH_DAC = 0x564
        CLH_DAC_RESOURCES = "0-39"
        CLH_DAC_VAL = 0xffffffff
        CLH_DAC_VAL_OFFSET = 0
 
        #class HAWK : #TRIGGER_STATUS
        # Definitions for TRIGGER_STATUS::EVENTS_SKIPPED
        EVENTS_SKIPPED = 0x540
        EVENTS_SKIPPED_FAIL = 0xffff
        EVENTS_SKIPPED_FAIL_OFFSET = 0
        EVENTS_SKIPPED_FAIL_RESET = 0x0
        # Definitions for TRIGGER_STATUS::ADC_EVENTS_SKIPPED
        ADC_EVENTS_SKIPPED = 0x544
        ADC_EVENTS_SKIPPED_FAIL = 0xffff
        ADC_EVENTS_SKIPPED_FAIL_OFFSET = 0
        ADC_EVENTS_SKIPPED_FAIL_RESET = 0x0
