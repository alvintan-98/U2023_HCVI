class SEG0 :
    class CPIX : #CPI_Seg0_Page01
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
        # Definitions for CPI_Seg0_Page01::CALBUS
        CALBUS = 0x20
        CALBUS_CVAL_WE = 0x80000000
        CALBUS_CVAL_WE_OFFSET = 31
        CALBUS_CVAL_WE_RESET = 0x0
        CALBUS_CVAL = 0x7fff0000
        CALBUS_CVAL_OFFSET = 16
        CALBUS_CVAL_RESET = 0x1388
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
 
        #class CPIX : #CPI_Itr_Control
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
 
        #class CPIX : #CPI_Seg0_Event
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
 
        #class CPIX : #CPI_Seg0_Debug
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
 
        #class CPIX : #CPI_Seg0_Pg4_to_Seg1_Pg0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::TAGDELAY_S1
        TAGDELAY_S1 = 0x404
        TAGDELAY_S1_RO_DAT = 0xffffffff
        TAGDELAY_S1_RO_DAT_OFFSET = 0
        TAGDELAY_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SEG_STATL_S1
        SEG_STATL_S1 = 0x408
        SEG_STATL_S1_RO_DAT = 0xffffffff
        SEG_STATL_S1_RO_DAT_OFFSET = 0
        SEG_STATL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SEG_STATU_S1
        SEG_STATU_S1 = 0x40c
        SEG_STATU_S1_RO_DAT = 0xffffffff
        SEG_STATU_S1_RO_DAT_OFFSET = 0
        SEG_STATU_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SBUS_CTL_S1
        SBUS_CTL_S1 = 0x410
        SBUS_CTL_S1_RO_DAT = 0xffffffff
        SBUS_CTL_S1_RO_DAT_OFFSET = 0
        SBUS_CTL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SBUS_STAT_S1
        SBUS_STAT_S1 = 0x414
        SBUS_STAT_S1_RO_DAT = 0xffffffff
        SBUS_STAT_S1_RO_DAT_OFFSET = 0
        SBUS_STAT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CSR_S1
        DMA_CSR_S1 = 0x420
        DMA_CSR_S1_RO_DAT = 0xffffffff
        DMA_CSR_S1_RO_DAT_OFFSET = 0
        DMA_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CPUL_S1
        DMA_CPUL_S1 = 0x424
        DMA_CPUL_S1_RO_DAT = 0xffffffff
        DMA_CPUL_S1_RO_DAT_OFFSET = 0
        DMA_CPUL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CPUU_S1
        DMA_CPUU_S1 = 0x428
        DMA_CPUU_S1_RO_DAT = 0xffffffff
        DMA_CPUU_S1_RO_DAT_OFFSET = 0
        DMA_CPUU_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_CTL_S1
        DSQ_CTL_S1 = 0x430
        DSQ_CTL_S1_RO_DAT = 0xffffffff
        DSQ_CTL_S1_RO_DAT_OFFSET = 0
        DSQ_CTL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_STAT_S1
        DSQ_STAT_S1 = 0x434
        DSQ_STAT_S1_RO_DAT = 0xffffffff
        DSQ_STAT_S1_RO_DAT_OFFSET = 0
        DSQ_STAT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_BASE_S1
        DSQ_BASE_S1 = 0x438
        DSQ_BASE_S1_RO_DAT = 0xffffffff
        DSQ_BASE_S1_RO_DAT_OFFSET = 0
        DSQ_BASE_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MCTR_S1
        DSQ_MCTR_S1 = 0x43c
        DSQ_MCTR_S1_RO_DAT = 0xffffffff
        DSQ_MCTR_S1_RO_DAT_OFFSET = 0
        DSQ_MCTR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MFIFO_P_S1
        DSQ_MFIFO_P_S1 = 0x444
        DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff
        DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0
        DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MEM_P_S1
        DSQ_MEM_P_S1 = 0x44c
        DSQ_MEM_P_S1_RO_DAT = 0xffffffff
        DSQ_MEM_P_S1_RO_DAT_OFFSET = 0
        DSQ_MEM_P_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::STP_CSR_S1
        STP_CSR_S1 = 0x458
        STP_CSR_S1_RO_DAT = 0xffffffff
        STP_CSR_S1_RO_DAT_OFFSET = 0
        STP_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::STP_INSTR_P_S1
        STP_INSTR_P_S1 = 0x454
        STP_INSTR_P_S1_RO_DAT = 0xffffffff
        STP_INSTR_P_S1_RO_DAT_OFFSET = 0
        STP_INSTR_P_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_CSR_S1
        JTAG_CSR_S1 = 0x460
        JTAG_CSR_S1_RO_DAT = 0xffffffff
        JTAG_CSR_S1_RO_DAT_OFFSET = 0
        JTAG_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_WR_S1
        JTAG_WR_S1 = 0x464
        JTAG_WR_S1_RO_DAT = 0xffffffff
        JTAG_WR_S1_RO_DAT_OFFSET = 0
        JTAG_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_RD0_S1
        JTAG_RD0_S1 = 0x468
        JTAG_RD0_S1_RO_DAT = 0xffffffff
        JTAG_RD0_S1_RO_DAT_OFFSET = 0
        JTAG_RD0_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_RD1_S1
        JTAG_RD1_S1 = 0x46c
        JTAG_RD1_S1_RO_DAT = 0xffffffff
        JTAG_RD1_S1_RO_DAT_OFFSET = 0
        JTAG_RD1_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVDSQ_S1
        EVDSQ_S1 = 0x4d0
        EVDSQ_S1_RO_DAT = 0xffffffff
        EVDSQ_S1_RO_DAT_OFFSET = 0
        EVDSQ_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVMAP_S1
        EVMAP_S1 = 0x4d4
        EVMAP_S1_RO_DAT = 0xffffffff
        EVMAP_S1_RO_DAT_OFFSET = 0
        EVMAP_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVGEN_S1
        EVGEN_S1 = 0x4d8
        EVGEN_S1_RO_DAT = 0xffffffff
        EVGEN_S1_RO_DAT_OFFSET = 0
        EVGEN_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_CSR_S1
        I2C_CSR_S1 = 0x470
        I2C_CSR_S1_RO_DAT = 0xffffffff
        I2C_CSR_S1_RO_DAT_OFFSET = 0
        I2C_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_WR_S1
        I2C_WR_S1 = 0x474
        I2C_WR_S1_RO_DAT = 0xffffffff
        I2C_WR_S1_RO_DAT_OFFSET = 0
        I2C_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_RD_S1
        I2C_RD_S1 = 0x478
        I2C_RD_S1_RO_DAT = 0xffffffff
        I2C_RD_S1_RO_DAT_OFFSET = 0
        I2C_RD_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::GPIO_S1
        GPIO_S1 = 0x47c
        GPIO_S1_RO_DAT = 0xffffffff
        GPIO_S1_RO_DAT_OFFSET = 0
        GPIO_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_CSR_S1
        SPI_CSR_S1 = 0x480
        SPI_CSR_S1_RO_DAT = 0xffffffff
        SPI_CSR_S1_RO_DAT_OFFSET = 0
        SPI_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_WR_S1
        SPI_WR_S1 = 0x484
        SPI_WR_S1_RO_DAT = 0xffffffff
        SPI_WR_S1_RO_DAT_OFFSET = 0
        SPI_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_RD_S1
        SPI_RD_S1 = 0x48c
        SPI_RD_S1_RO_DAT = 0xffffffff
        SPI_RD_S1_RO_DAT_OFFSET = 0
        SPI_RD_S1_RO_DAT_RESET = 0x0
 
        #class CPIX : #CPI_Dbg_Segment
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
 
        #class CPIX : #CPI_Itr_Control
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
 
        #class CPIX : #CPI_Seg0_Pg8_to_Seg1_Pg1
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCSR_S1P1
        XCSR_S1P1 = 0x800
        XCSR_S1P1_RO_DAT = 0xffffffff
        XCSR_S1P1_RO_DAT_OFFSET = 0
        XCSR_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_CSR_S1P1
        XCAL_CSR_S1P1 = 0x804
        XCAL_CSR_S1P1_RO_DAT = 0xffffffff
        XCAL_CSR_S1P1_RO_DAT_OFFSET = 0
        XCAL_CSR_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_TMR_S1P1
        XCAL_TMR_S1P1 = 0x808
        XCAL_TMR_S1P1_RO_DAT = 0xffffffff
        XCAL_TMR_S1P1_RO_DAT_OFFSET = 0
        XCAL_TMR_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_STAT_S1P1
        XCAL_STAT_S1P1 = 0x80c
        XCAL_STAT_S1P1_RO_DAT = 0xffffffff
        XCAL_STAT_S1P1_RO_DAT_OFFSET = 0
        XCAL_STAT_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCLKDCSYNC_S1P1
        XCLKDCSYNC_S1P1 = 0x810
        XCLKDCSYNC_S1P1_RO_DAT = 0xffffffff
        XCLKDCSYNC_S1P1_RO_DAT_OFFSET = 0
        XCLKDCSYNC_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCLK2DCSYNC_S1P1
        XCLK2DCSYNC_S1P1 = 0x814
        XCLK2DCSYNC_S1P1_RO_DAT = 0xffffffff
        XCLK2DCSYNC_S1P1_RO_DAT_OFFSET = 0
        XCLK2DCSYNC_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XMISC_S1P1
        XMISC_S1P1 = 0x820
        XMISC_S1P1_RO_DAT = 0xffffffff
        XMISC_S1P1_RO_DAT_OFFSET = 0
        XMISC_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSBB_S1P1
        XSBB_S1P1 = 0x824
        XSBB_S1P1_RO_DAT = 0xffffffff
        XSBB_S1P1_RO_DAT_OFFSET = 0
        XSBB_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSLOW_S1P1
        XSLOW_S1P1 = 0x828
        XSLOW_S1P1_RO_DAT = 0xffffffff
        XSLOW_S1P1_RO_DAT_OFFSET = 0
        XSLOW_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XBCNT_S1P1
        XBCNT_S1P1 = 0x82c
        XBCNT_S1P1_RO_DAT = 0xffffffff
        XBCNT_S1P1_RO_DAT_OFFSET = 0
        XBCNT_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSYNCEN_S1P1
        XSYNCEN_S1P1 = 0x830
        XSYNCEN_S1P1_RO_DAT = 0xffffffff
        XSYNCEN_S1P1_RO_DAT_OFFSET = 0
        XSYNCEN_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAGE_S1P1
        XCAGE_S1P1 = 0x834
        XCAGE_S1P1_RO_DAT = 0xffffffff
        XCAGE_S1P1_RO_DAT_OFFSET = 0
        XCAGE_S1P1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::FXEVDLY_S1P1
        FXEVDLY_S1P1 = 0x840
        FXEVDLY_S1P1_RO_DAT = 0xffffffff
        FXEVDLY_S1P1_RO_DAT_OFFSET = 0
        FXEVDLY_S1P1_RO_DAT_RESET = 0x0
class SEG1 :
    class CPIX : #CPI_Seg1_Page0
        # Definitions for CPI_Seg1_Page0::SEG_DIAG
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
        # Definitions for CPI_Seg1_Page0::TAGDELAY
        TAGDELAY = 0x4
        TAGDELAY_TAG = 0xff000000
        TAGDELAY_TAG_OFFSET = 24
        TAGDELAY_TAG_RESET = 0x0
        TAGDELAY_DLY = 0xffffff
        TAGDELAY_DLY_OFFSET = 0
        TAGDELAY_DLY_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::SEG_STATL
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
        SEG_STATL_XERR = 0x80
        SEG_STATL_XERR_OFFSET = 7
        SEG_STATL_XERR_RESET = 0x0
        SEG_STATL_XBRST_BSY = 0x40
        SEG_STATL_XBRST_BSY_OFFSET = 6
        SEG_STATL_XBRST_BSY_RESET = 0x0
        SEG_STATL_CAL_BUSY = 0x20
        SEG_STATL_CAL_BUSY_OFFSET = 5
        SEG_STATL_CAL_BUSY_RESET = 0x0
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
        # Definitions for CPI_Seg1_Page0::SEG_STATU
        SEG_STATU = 0xc
        SEG_STATU_TAG = 0xff000000
        SEG_STATU_TAG_OFFSET = 24
        SEG_STATU_TAG_RESET = 0x0
        SEG_STATU_PBITS = 0xffffff
        SEG_STATU_PBITS_OFFSET = 0
        SEG_STATU_PBITS_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::SBUS_CTL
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
        # Definitions for CPI_Seg1_Page0::SBUS_STAT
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
        # Definitions for CPI_Seg1_Page0::SEG_LFSR
        SEG_LFSR = 0x18
        SEG_LFSR_SEED = 0xffffffff
        SEG_LFSR_SEED_OFFSET = 0
        SEG_LFSR_SEED_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::SEG_LFSRU
        SEG_LFSRU = 0x1c
        SEG_LFSRU_SEED = 0xffffffff
        SEG_LFSRU_SEED_OFFSET = 0
        SEG_LFSRU_SEED_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::DMA_CSR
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
        # Definitions for CPI_Seg1_Page0::DMA_CPUL
        DMA_CPUL = 0x24
        DMA_CPUL_ADR = 0xfffffffc
        DMA_CPUL_ADR_OFFSET = 2
        DMA_CPUL_ADR_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::DMA_CPUU
        DMA_CPUU = 0x28
        DMA_CPUU_ADR = 0xffffffff
        DMA_CPUU_ADR_OFFSET = 0
        DMA_CPUU_ADR_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::DSQ_CTL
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
        # Definitions for CPI_Seg1_Page0::DSQ_STAT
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
        # Definitions for CPI_Seg1_Page0::DSQ_BASE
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
        # Definitions for CPI_Seg1_Page0::DSQ_MCTR
        DSQ_MCTR = 0x3c
        DSQ_MCTR_CNT = 0xffffff
        DSQ_MCTR_CNT_OFFSET = 0
        DSQ_MCTR_CNT_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::DSQ_MFIFO
        DSQ_MFIFO = 0x40
        DSQ_MFIFO_DAT = 0xffffffff
        DSQ_MFIFO_DAT_OFFSET = 0
        DSQ_MFIFO_DAT_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::DSQ_MFIFO_P
        DSQ_MFIFO_P = 0x44
        DSQ_MFIFO_P_WCNT = 0x1ff0000
        DSQ_MFIFO_P_WCNT_OFFSET = 16
        DSQ_MFIFO_P_WCNT_RESET = 0x0
        DSQ_MFIFO_P_ADR = 0xff
        DSQ_MFIFO_P_ADR_OFFSET = 0
        DSQ_MFIFO_P_ADR_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::DSQ_MEM
        DSQ_MEM = 0x48
        DSQ_MEM_DAT = 0xffffffff
        DSQ_MEM_DAT_OFFSET = 0
        DSQ_MEM_DAT_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::DSQ_MEM_P
        DSQ_MEM_P = 0x4c
        DSQ_MEM_P_BNK = 0x1c00000
        DSQ_MEM_P_BNK_OFFSET = 22
        DSQ_MEM_P_BNK_RESET = 0x0
        DSQ_MEM_P_ADR = 0x3fffff
        DSQ_MEM_P_ADR_OFFSET = 0
        DSQ_MEM_P_ADR_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::STP_CSR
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
        # Definitions for CPI_Seg1_Page0::STP_INSTR
        STP_INSTR = 0x50
        STP_INSTR_DAT = 0xffffffff
        STP_INSTR_DAT_OFFSET = 0
        STP_INSTR_DAT_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::STP_INSTR_P
        STP_INSTR_P = 0x54
        STP_INSTR_P_ADR = 0x1ff
        STP_INSTR_P_ADR_OFFSET = 0
        STP_INSTR_P_ADR_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::JTAG_CSR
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
        # Definitions for CPI_Seg1_Page0::JTAG_WR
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
        # Definitions for CPI_Seg1_Page0::JTAG_RD0
        JTAG_RD0 = 0x68
        JTAG_RD0_DAT = 0xffffffff
        JTAG_RD0_DAT_OFFSET = 0
        JTAG_RD0_DAT_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::JTAG_RD1
        JTAG_RD1 = 0x6c
        JTAG_RD1_DAT = 0xffffffff
        JTAG_RD1_DAT_OFFSET = 0
        JTAG_RD1_DAT_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::EVDSQ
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
        # Definitions for CPI_Seg1_Page0::EVMAP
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
        # Definitions for CPI_Seg1_Page0::EVGEN
        EVGEN = 0xd8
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
        # Definitions for CPI_Seg1_Page0::I2C_CSR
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
        # Definitions for CPI_Seg1_Page0::I2C_WR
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
        # Definitions for CPI_Seg1_Page0::I2C_RD
        I2C_RD = 0x78
        I2C_RD_DAT = 0xffffffff
        I2C_RD_DAT_OFFSET = 0
        I2C_RD_DAT_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::GPIO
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
        # Definitions for CPI_Seg1_Page0::SPI_CSR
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
        # Definitions for CPI_Seg1_Page0::SPI_WR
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
        # Definitions for CPI_Seg1_Page0::SPI_RD
        SPI_RD = 0x8c
        SPI_RD_DAT = 0xffffffff
        SPI_RD_DAT_OFFSET = 0
        SPI_RD_DAT_RESET = 0x0
        # Definitions for CPI_Seg1_Page0::SPI_RD_DMA
        SPI_RD_DMA = 0x88
        SPI_RD_DMA_DAT = 0xffffffff
        SPI_RD_DMA_DAT_OFFSET = 0
 
        #class CPIX : #CPI_Seg1_Page1
        # Definitions for CPI_Seg1_Page1::XCSR
        XCSR = 0x100
        XCSR_ERR_SBB = 0x10000
        XCSR_ERR_SBB_OFFSET = 16
        XCSR_ERR_SBB_RESET = 0x0
        XCSR_BSY_CAL = 0x40
        XCSR_BSY_CAL_OFFSET = 6
        XCSR_BSY_CAL_RESET = 0x0
        XCSR_BSY_ABUS = 0x20
        XCSR_BSY_ABUS_OFFSET = 5
        XCSR_BSY_ABUS_RESET = 0x0
        XCSR_BSY_BRST = 0x8
        XCSR_BSY_BRST_OFFSET = 3
        XCSR_BSY_BRST_RESET = 0x0
        XCSR_BSY_XBRST = 0x4
        XCSR_BSY_XBRST_OFFSET = 2
        XCSR_BSY_XBRST_RESET = 0x0
        XCSR_BSY_IDL = 0x2
        XCSR_BSY_IDL_OFFSET = 1
        XCSR_BSY_IDL_RESET = 0x0
        XCSR_BSY_CMD = 0x1
        XCSR_BSY_CMD_OFFSET = 0
        XCSR_BSY_CMD_RESET = 0x0
        # Definitions for CPI_Seg1_Page1::XCAL_CSR
        XCAL_CSR = 0x104
        XCAL_CSR_ABUSY = 0x20000
        XCAL_CSR_ABUSY_OFFSET = 17
        XCAL_CSR_ABUSY_RESET = 0x0
        XCAL_CSR_ABUS_WE = 0x10000
        XCAL_CSR_ABUS_WE_OFFSET = 16
        XCAL_CSR_ABUS_WE_RESET = 0x0
        XCAL_CSR_ABUS = 0xf000
        XCAL_CSR_ABUS_OFFSET = 12
        XCAL_CSR_ABUS_RESET = 0x0
        XCAL_CSR_CBRST = 0x800
        XCAL_CSR_CBRST_OFFSET = 11
        XCAL_CSR_CBUSY = 0x400
        XCAL_CSR_CBUSY_OFFSET = 10
        XCAL_CSR_CBUSY_RESET = 0x0
        XCAL_CSR_G_WE = 0x200
        XCAL_CSR_G_WE_OFFSET = 9
        XCAL_CSR_G_WE_RESET = 0x0
        XCAL_CSR_G = 0x100
        XCAL_CSR_G_OFFSET = 8
        XCAL_CSR_G_RESET = 0x0
        XCAL_CSR_LS_WE = 0x80
        XCAL_CSR_LS_WE_OFFSET = 7
        XCAL_CSR_LS_WE_RESET = 0x0
        XCAL_CSR_LS = 0x40
        XCAL_CSR_LS_OFFSET = 6
        XCAL_CSR_LS_RESET = 0x0
        XCAL_CSR_HS_WE = 0x20
        XCAL_CSR_HS_WE_OFFSET = 5
        XCAL_CSR_HS_WE_RESET = 0x0
        XCAL_CSR_HS = 0x10
        XCAL_CSR_HS_OFFSET = 4
        XCAL_CSR_HS_RESET = 0x0
        XCAL_CSR_LF_WE = 0x8
        XCAL_CSR_LF_WE_OFFSET = 3
        XCAL_CSR_LF_WE_RESET = 0x0
        XCAL_CSR_LF = 0x4
        XCAL_CSR_LF_OFFSET = 2
        XCAL_CSR_LF_RESET = 0x0
        XCAL_CSR_HF_WE = 0x2
        XCAL_CSR_HF_WE_OFFSET = 1
        XCAL_CSR_HF_WE_RESET = 0x0
        XCAL_CSR_HF = 0x1
        XCAL_CSR_HF_OFFSET = 0
        XCAL_CSR_HF_RESET = 0x0
        # Definitions for CPI_Seg1_Page1::XCAL_TMR
        XCAL_TMR = 0x108
        XCAL_TMR_AVAL_WE = 0x80000000
        XCAL_TMR_AVAL_WE_OFFSET = 31
        XCAL_TMR_AVAL_WE_RESET = 0x0
        XCAL_TMR_AVAL = 0x7fff0000
        XCAL_TMR_AVAL_OFFSET = 16
        XCAL_TMR_AVAL_RESET = 0x32
        XCAL_TMR_CVAL_WE = 0x8000
        XCAL_TMR_CVAL_WE_OFFSET = 15
        XCAL_TMR_CVAL_WE_RESET = 0x0
        XCAL_TMR_CVAL = 0x7fff
        XCAL_TMR_CVAL_OFFSET = 0
        XCAL_TMR_CVAL_RESET = 0x32
        # Definitions for CPI_Seg1_Page1::XCAL_STAT
        XCAL_STAT = 0x10c
        XCAL_STAT_ATMR = 0x7fff0000
        XCAL_STAT_ATMR_OFFSET = 16
        XCAL_STAT_ATMR_RESET = 0x32
        XCAL_STAT_CTMR = 0x7fff
        XCAL_STAT_CTMR_OFFSET = 0
        XCAL_STAT_CTMR_RESET = 0x32
        # Definitions for CPI_Seg1_Page1::XCLKDCSYNC
        XCLKDCSYNC = 0x110
        XCLKDCSYNC_CNT = 0xffff
        XCLKDCSYNC_CNT_OFFSET = 0
        XCLKDCSYNC_CNT_RESET = 0x140
        # Definitions for CPI_Seg1_Page1::XCLK2DCSYNC
        XCLK2DCSYNC = 0x114
        XCLK2DCSYNC_CNT = 0xffff
        XCLK2DCSYNC_CNT_OFFSET = 0
        XCLK2DCSYNC_CNT_RESET = 0x32
        # Definitions for CPI_Seg1_Page1::XMISC
        XMISC = 0x120
        XMISC_CKR_SB2_50REF_WE = 0x20000000
        XMISC_CKR_SB2_50REF_WE_OFFSET = 29
        XMISC_CKR_SB2_50REF_WE_RESET = 0x0
        XMISC_CKR_SB2_50REF = 0x10000000
        XMISC_CKR_SB2_50REF_OFFSET = 28
        XMISC_CKR_SB2_50REF_RESET = 0x0
        XMISC_CKR_SB1_50REF_WE = 0x8000000
        XMISC_CKR_SB1_50REF_WE_OFFSET = 27
        XMISC_CKR_SB1_50REF_WE_RESET = 0x0
        XMISC_CKR_SB1_50REF = 0x4000000
        XMISC_CKR_SB1_50REF_OFFSET = 26
        XMISC_CKR_SB1_50REF_RESET = 0x0
        XMISC_DUT_SITE_ON = 0x2000000
        XMISC_DUT_SITE_ON_OFFSET = 25
        XMISC_DUT_SITE_ON_RESET = 0x0
        XMISC_HVAUTHZD = 0x1000000
        XMISC_HVAUTHZD_OFFSET = 24
        XMISC_HVAUTHZD_RESET = 0x0
        XMISC_PROGB_WE = 0x800000
        XMISC_PROGB_WE_OFFSET = 23
        XMISC_PROGB_WE_RESET = 0x0
        XMISC_PROGB = 0x400000
        XMISC_PROGB_OFFSET = 22
        XMISC_PROGB_RESET = 0x0
        XMISC_JTAGSEL_WE = 0x200000
        XMISC_JTAGSEL_WE_OFFSET = 21
        XMISC_JTAGSEL_WE_RESET = 0x0
        XMISC_JTAGSEL = 0x1c0000
        XMISC_JTAGSEL_OFFSET = 18
        XMISC_JTAGSEL_RESET = 0x0
        XMISC_JTAGEN_WE = 0x20000
        XMISC_JTAGEN_WE_OFFSET = 17
        XMISC_JTAGEN_WE_RESET = 0x0
        XMISC_JTAGEN = 0x10000
        XMISC_JTAGEN_OFFSET = 16
        XMISC_JTAGEN_RESET = 0x0
        XMISC_ARST_WE = 0x4000
        XMISC_ARST_WE_OFFSET = 14
        XMISC_ARST_WE_RESET = 0x0
        XMISC_ARST = 0x2000
        XMISC_ARST_OFFSET = 13
        XMISC_ARST_RESET = 0x0
        XMISC_RSTSBB = 0x1000
        XMISC_RSTSBB_OFFSET = 12
        XMISC_RSTSBB_RESET = 0x0
        XMISC_STRAP_CPIXP = 0x800
        XMISC_STRAP_CPIXP_OFFSET = 11
        XMISC_STRAP_BUS = 0x400
        XMISC_STRAP_BUS_OFFSET = 10
        XMISC_STRAP_FX2 = 0x200
        XMISC_STRAP_FX2_OFFSET = 9
        XMISC_HVAUTHZD_OVR_WE = 0x80
        XMISC_HVAUTHZD_OVR_WE_OFFSET = 7
        XMISC_HVAUTHZD_OVR = 0x60
        XMISC_HVAUTHZD_OVR_OFFSET = 5
        XMISC_HVAUTHZD_OVR_RESET = 0x0
        XMISC_DUT_SITE_ON_OVR_WE = 0x10
        XMISC_DUT_SITE_ON_OVR_WE_OFFSET = 4
        XMISC_DUT_SITE_ON_OVR_WE_RESET = 0x0
        XMISC_DUT_SITE_ON_OVR = 0xc
        XMISC_DUT_SITE_ON_OVR_OFFSET = 2
        XMISC_DUT_SITE_ON_OVR_RESET = 0x0
        XMISC_CLKON_WE = 0x2
        XMISC_CLKON_WE_OFFSET = 1
        XMISC_CLKON_WE_RESET = 0x0
        XMISC_CLKON = 0x1
        XMISC_CLKON_OFFSET = 0
        XMISC_CLKON_RESET = 0x1
        # Definitions for CPI_Seg1_Page1::XSBB
        XSBB = 0x124
        XSBB_ERR_RSTA = 0x80000000
        XSBB_ERR_RSTA_OFFSET = 31
        XSBB_ERR_RSTA_RESET = 0x0
        XSBB_ERR_RSTB = 0x40000000
        XSBB_ERR_RSTB_OFFSET = 30
        XSBB_ERR_RSTB_RESET = 0x0
        XSBB_ERR_BCNTL = 0x20000000
        XSBB_ERR_BCNTL_OFFSET = 29
        XSBB_ERR_BCNTL_RESET = 0x0
        XSBB_ERR_BCNTH = 0x10000000
        XSBB_ERR_BCNTH_OFFSET = 28
        XSBB_ERR_BCNTH_RESET = 0x0
        XSBB_ERR_HCNTL = 0x8000000
        XSBB_ERR_HCNTL_OFFSET = 27
        XSBB_ERR_HCNTL_RESET = 0x0
        XSBB_ERR_HCNTH = 0x4000000
        XSBB_ERR_HCNTH_OFFSET = 26
        XSBB_ERR_HCNTH_RESET = 0x0
        XSBB_ERR_TMO_WT = 0x2000000
        XSBB_ERR_TMO_WT_OFFSET = 25
        XSBB_ERR_TMO_WT_RESET = 0x0
        XSBB_ERR_TMO_RD = 0x1000000
        XSBB_ERR_TMO_RD_OFFSET = 24
        XSBB_ERR_TMO_RD_RESET = 0x0
        XSBB_ERR_TMO_R2R = 0x800000
        XSBB_ERR_TMO_R2R_OFFSET = 23
        XSBB_ERR_TMO_R2R_RESET = 0x0
        XSBB_ERR_ITR = 0x400000
        XSBB_ERR_ITR_OFFSET = 22
        XSBB_ERR_ITR_RESET = 0x0
        XSBB_ERR_ROV = 0x200000
        XSBB_ERR_ROV_OFFSET = 21
        XSBB_ERR_ROV_RESET = 0x0
        XSBB_ERR_STALL = 0x100000
        XSBB_ERR_STALL_OFFSET = 20
        XSBB_ERR_STALL_RESET = 0x0
        XSBB_SBSM = 0x7c000
        XSBB_SBSM_OFFSET = 14
        XSBB_SBSM_RESET = 0x0
        XSBB_CMDSM = 0x3c00
        XSBB_CMDSM_OFFSET = 10
        XSBB_CMDSM_RESET = 0x0
        XSBB_BSY_SBB = 0x200
        XSBB_BSY_SBB_OFFSET = 9
        XSBB_BSY_SBB_RESET = 0x0
        XSBB_TMO_R2R_WE = 0x100
        XSBB_TMO_R2R_WE_OFFSET = 8
        XSBB_TMO_R2R_WE_RESET = 0x0
        XSBB_TMO_R2R = 0xc0
        XSBB_TMO_R2R_OFFSET = 6
        XSBB_TMO_R2R_RESET = 0x0
        XSBB_TMO_RDAT_WE = 0x20
        XSBB_TMO_RDAT_WE_OFFSET = 5
        XSBB_TMO_RDAT_WE_RESET = 0x0
        XSBB_TMO_RDAT = 0x18
        XSBB_TMO_RDAT_OFFSET = 3
        XSBB_TMO_RDAT_RESET = 0x2
        XSBB_TMO_WAIT_WE = 0x4
        XSBB_TMO_WAIT_WE_OFFSET = 2
        XSBB_TMO_WAIT_WE_RESET = 0x0
        XSBB_TMO_WAIT = 0x3
        XSBB_TMO_WAIT_OFFSET = 0
        XSBB_TMO_WAIT_RESET = 0x1
        # Definitions for CPI_Seg1_Page1::XSLOW
        XSLOW = 0x128
        XSLOW_VAL = 0xffff
        XSLOW_VAL_OFFSET = 0
        XSLOW_VAL_RESET = 0x0
        # Definitions for CPI_Seg1_Page1::XBCNT
        XBCNT = 0x12c
        XBCNT_BURST_WE = 0x20000000
        XBCNT_BURST_WE_OFFSET = 29
        XBCNT_BURST_WE_RESET = 0x0
        XBCNT_BURST = 0x10000000
        XBCNT_BURST_OFFSET = 28
        XBCNT_BURST_RESET = 0x0
        XBCNT_DAT_WE = 0x1000000
        XBCNT_DAT_WE_OFFSET = 24
        XBCNT_DAT_WE_RESET = 0x0
        XBCNT_DAT = 0xffffff
        XBCNT_DAT_OFFSET = 0
        XBCNT_DAT_RESET = 0x0
        # Definitions for CPI_Seg1_Page1::XSYNCEN
        XSYNCEN = 0x130
        XSYNCEN_S8_WE = 0x80000000
        XSYNCEN_S8_WE_OFFSET = 31
        XSYNCEN_S8_WE_RESET = 0x0
        XSYNCEN_S8 = 0x70000000
        XSYNCEN_S8_OFFSET = 28
        XSYNCEN_S8_RESET = 0x0
        XSYNCEN_S7_WE = 0x8000000
        XSYNCEN_S7_WE_OFFSET = 27
        XSYNCEN_S7_WE_RESET = 0x0
        XSYNCEN_S7 = 0x7000000
        XSYNCEN_S7_OFFSET = 24
        XSYNCEN_S7_RESET = 0x0
        XSYNCEN_S6_WE = 0x800000
        XSYNCEN_S6_WE_OFFSET = 23
        XSYNCEN_S6_WE_RESET = 0x0
        XSYNCEN_S6 = 0x700000
        XSYNCEN_S6_OFFSET = 20
        XSYNCEN_S6_RESET = 0x0
        XSYNCEN_S5_WE = 0x80000
        XSYNCEN_S5_WE_OFFSET = 19
        XSYNCEN_S5_WE_RESET = 0x0
        XSYNCEN_S5 = 0x70000
        XSYNCEN_S5_OFFSET = 16
        XSYNCEN_S5_RESET = 0x0
        XSYNCEN_S4_WE = 0x8000
        XSYNCEN_S4_WE_OFFSET = 15
        XSYNCEN_S4_WE_RESET = 0x0
        XSYNCEN_S4 = 0x7000
        XSYNCEN_S4_OFFSET = 12
        XSYNCEN_S4_RESET = 0x0
        XSYNCEN_S3_WE = 0x800
        XSYNCEN_S3_WE_OFFSET = 11
        XSYNCEN_S3_WE_RESET = 0x0
        XSYNCEN_S3 = 0x700
        XSYNCEN_S3_OFFSET = 8
        XSYNCEN_S3_RESET = 0x0
        XSYNCEN_S2_WE = 0x80
        XSYNCEN_S2_WE_OFFSET = 7
        XSYNCEN_S2_WE_RESET = 0x0
        XSYNCEN_S2 = 0x70
        XSYNCEN_S2_OFFSET = 4
        XSYNCEN_S2_RESET = 0x0
        XSYNCEN_S1_WE = 0x8
        XSYNCEN_S1_WE_OFFSET = 3
        XSYNCEN_S1_WE_RESET = 0x0
        XSYNCEN_S1 = 0x7
        XSYNCEN_S1_OFFSET = 0
        XSYNCEN_S1_RESET = 0x0
        # Definitions for CPI_Seg1_Page1::XCAGE
        XCAGE = 0x134
        XCAGE_CAGE_WE = 0x400
        XCAGE_CAGE_WE_OFFSET = 10
        XCAGE_CAGE_WE_RESET = 0x0
        XCAGE_CAGE = 0x300
        XCAGE_CAGE_OFFSET = 8
        XCAGE_CAGE_RESET = 0x0
        XCAGE_SLOT_WE = 0x20
        XCAGE_SLOT_WE_OFFSET = 5
        XCAGE_SLOT_WE_RESET = 0x0
        XCAGE_SLOT = 0x1f
        XCAGE_SLOT_OFFSET = 0
        XCAGE_SLOT_RESET = 0x2
        # Definitions for CPI_Seg1_Page1::FXEVDLY
        FXEVDLY = 0x140
        FXEVDLY_PTR_WE = 0x100000
        FXEVDLY_PTR_WE_OFFSET = 20
        FXEVDLY_PTR = 0xc0000
        FXEVDLY_PTR_OFFSET = 18
        FXEVDLY_PTR_RESET = 0x0
        FXEVDLY_DLY_WE = 0x20000
        FXEVDLY_DLY_WE_OFFSET = 17
        FXEVDLY_EN = 0x10000
        FXEVDLY_EN_OFFSET = 16
        FXEVDLY_EN_RESET = 0x0
        FXEVDLY_OPC = 0xf000
        FXEVDLY_OPC_OFFSET = 12
        FXEVDLY_OPC_RESET = 0x0
        FXEVDLY_DLY = 0xfff
        FXEVDLY_DLY_OFFSET = 0
        FXEVDLY_DLY_RESET = 0x0
class BIG :
    class AWGHSB : #SCB2LCB
        # Definitions for SCB2LCB_AWGHSB::SCB_BD_ID
        SCB_BD_ID = 0x0
        SCB_BD_ID_BOARD_ID = 0xffff
        SCB_BD_ID_BOARD_ID_OFFSET = 0
        SCB_BD_ID_BOARD_ID_RESET = 0x3ec
        # Definitions for SCB2LCB_AWGHSB::FPGA_REV
        FPGA_REV = 0x1
        FPGA_REV_REV_ID = 0xff00
        FPGA_REV_REV_ID_OFFSET = 8
        FPGA_REV_REV_ID_RESET = 0x47
        FPGA_REV_EE_RDAT = 0x80
        FPGA_REV_EE_RDAT_OFFSET = 7
        FPGA_REV_EE_RDAT_RESET = 0x0
        FPGA_REV_EE_WREN = 0x4
        FPGA_REV_EE_WREN_OFFSET = 2
        FPGA_REV_EE_WREN_RESET = 0x0
        FPGA_REV_EE_CLK = 0x2
        FPGA_REV_EE_CLK_OFFSET = 1
        FPGA_REV_EE_CLK_RESET = 0x0
        FPGA_REV_EE_WDAT = 0x1
        FPGA_REV_EE_WDAT_OFFSET = 0
        FPGA_REV_EE_WDAT_RESET = 0x0
        # Definitions for SCB2LCB_AWGHSB::BURST_CNTH
        BURST_CNTH = 0x4
        BURST_CNTH_DAT = 0xffff
        BURST_CNTH_DAT_OFFSET = 0
        BURST_CNTH_DAT_RESET = 0x0
        # Definitions for SCB2LCB_AWGHSB::BURST_CNTL
        BURST_CNTL = 0x5
        BURST_CNTL_DAT = 0xffff
        BURST_CNTL_DAT_OFFSET = 0
        BURST_CNTL_DAT_RESET = 0x0
 
        #class AWGHSB : #DCMDAC
        # Definitions for DCMDAC_AWGHSB::DCM_TEST
        DCM_TEST = 0x20
        DCM_TEST_DAT = 0xffff
        DCM_TEST_DAT_OFFSET = 0
        DCM_TEST_DAT_RESET = 0x0
        # Definitions for DCMDAC_AWGHSB::DCM_STAT
        DCM_STAT = 0x21
        DCM_STAT_CH2_MEM_INIT_DONE = 0x80
        DCM_STAT_CH2_MEM_INIT_DONE_OFFSET = 7
        DCM_STAT_CH2_MEM_INIT_DONE_RESET = 0x0
        DCM_STAT_CH1_MEM_INIT_DONE = 0x40
        DCM_STAT_CH1_MEM_INIT_DONE_OFFSET = 6
        DCM_STAT_CH1_MEM_INIT_DONE_RESET = 0x0
        DCM_STAT_DUT_SITE_ON = 0x20
        DCM_STAT_DUT_SITE_ON_OFFSET = 5
        DCM_STAT_DUT_SITE_ON_RESET = 0x0
        DCM_STAT_REF_IDY_RDY = 0x10
        DCM_STAT_REF_IDY_RDY_OFFSET = 4
        DCM_STAT_REF_IDY_RDY_RESET = 0x0
        DCM_STAT_REF_DCM = 0x8
        DCM_STAT_REF_DCM_OFFSET = 3
        DCM_STAT_REF_DCM_RESET = 0x0
        DCM_STAT_MEM_DCM_90 = 0x4
        DCM_STAT_MEM_DCM_90_OFFSET = 2
        DCM_STAT_MEM_DCM_90_RESET = 0x0
        DCM_STAT_MEM_DCM_X2 = 0x2
        DCM_STAT_MEM_DCM_X2_OFFSET = 1
        DCM_STAT_MEM_DCM_X2_RESET = 0x0
        DCM_STAT_LCB_DCM = 0x1
        DCM_STAT_LCB_DCM_OFFSET = 0
        DCM_STAT_LCB_DCM_RESET = 0x0
        # Definitions for DCMDAC_AWGHSB::DCM_CLKENA
        DCM_CLKENA = 0x22
        DCM_CLKENA_DSP_CLK_ENA = 0x4
        DCM_CLKENA_DSP_CLK_ENA_OFFSET = 2
        DCM_CLKENA_DSP_CLK_ENA_RESET = 0x0
        DCM_CLKENA_MEM_CLK_ENA = 0x2
        DCM_CLKENA_MEM_CLK_ENA_OFFSET = 1
        DCM_CLKENA_MEM_CLK_ENA_RESET = 0x0
        DCM_CLKENA_LCB_CLK_ENA = 0x1
        DCM_CLKENA_LCB_CLK_ENA_OFFSET = 0
        DCM_CLKENA_LCB_CLK_ENA_RESET = 0x0
        # Definitions for DCMDAC_AWGHSB::DCM_QKCAL
        DCM_QKCAL = 0x24
        DCM_QKCAL_FIRST = 0x10
        DCM_QKCAL_FIRST_OFFSET = 4
        DCM_QKCAL_CH2_INC = 0x8
        DCM_QKCAL_CH2_INC_OFFSET = 3
        DCM_QKCAL_CH2_RST = 0x4
        DCM_QKCAL_CH2_RST_OFFSET = 2
        DCM_QKCAL_CH1_INC = 0x2
        DCM_QKCAL_CH1_INC_OFFSET = 1
        DCM_QKCAL_CH1_RST = 0x1
        DCM_QKCAL_CH1_RST_OFFSET = 0
        # Definitions for DCMDAC_AWGHSB::CH1_DAC_DATA
        CH1_DAC_DATA = 0x30
        CH1_DAC_DATA_DAT = 0xff
        CH1_DAC_DATA_DAT_OFFSET = 0
        CH1_DAC_DATA_DAT_RESET = 0x0
        # Definitions for DCMDAC_AWGHSB::CH1_DAC_INST
        CH1_DAC_INST = 0x31
        CH1_DAC_INST_DAT = 0x1f
        CH1_DAC_INST_DAT_OFFSET = 0
        CH1_DAC_INST_DAT_RESET = 0x0
        # Definitions for DCMDAC_AWGHSB::CH1_DAC_STAT
        CH1_DAC_STAT = 0x32
        CH1_DAC_STAT_STAT = 0x1
        CH1_DAC_STAT_STAT_OFFSET = 0
        CH1_DAC_STAT_STAT_RESET = 0x0
        # Definitions for DCMDAC_AWGHSB::CH2_DAC_DATA
        CH2_DAC_DATA = 0x34
        CH2_DAC_DATA_DAT = 0xff
        CH2_DAC_DATA_DAT_OFFSET = 0
        CH2_DAC_DATA_DAT_RESET = 0x0
        # Definitions for DCMDAC_AWGHSB::CH2_DAC_INST
        CH2_DAC_INST = 0x35
        CH2_DAC_INST_DAT = 0x1f
        CH2_DAC_INST_DAT_OFFSET = 0
        CH2_DAC_INST_DAT_RESET = 0x0
        # Definitions for DCMDAC_AWGHSB::CH2_DAC_STAT
        CH2_DAC_STAT = 0x36
        CH2_DAC_STAT_STAT = 0x1
        CH2_DAC_STAT_STAT_OFFSET = 0
        CH2_DAC_STAT_STAT_RESET = 0x0
 
        #class AWGHSB : #SYNC
        # Definitions for SYNC_AWGHSB::SYN_INT_RCV
        SYN_INT_RCV = 0x60
        SYN_INT_RCV_DAT = 0xff
        SYN_INT_RCV_DAT_OFFSET = 0
        SYN_INT_RCV_DAT_RESET = 0x0
        # Definitions for SYNC_AWGHSB::SYN_INT_DRV
        SYN_INT_DRV = 0x61
        SYN_INT_DRV_DAT = 0xff
        SYN_INT_DRV_DAT_OFFSET = 0
        SYN_INT_DRV_DAT_RESET = 0x0
        # Definitions for SYNC_AWGHSB::SYN_EXT_RCV
        SYN_EXT_RCV = 0x62
        SYN_EXT_RCV_DAT = 0xff
        SYN_EXT_RCV_DAT_OFFSET = 0
        SYN_EXT_RCV_DAT_RESET = 0xff
        # Definitions for SYNC_AWGHSB::SYN_EXT_DRV
        SYN_EXT_DRV = 0x63
        SYN_EXT_DRV_DAT = 0xff
        SYN_EXT_DRV_DAT_OFFSET = 0
        SYN_EXT_DRV_DAT_RESET = 0x0
 
        #class AWGHSB : #AD9956
        # Definitions for AD9956_AWGHSB::DDS_DAT1_DIV
        DDS_DAT1_DIV = 0x80
        DDS_DAT1_DIV_DAT = 0xffff
        DDS_DAT1_DIV_DAT_OFFSET = 0
        DDS_DAT1_DIV_DAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_DAT2_DIV
        DDS_DAT2_DIV = 0x81
        DDS_DAT2_DIV_DAT = 0xffff
        DDS_DAT2_DIV_DAT_OFFSET = 0
        DDS_DAT2_DIV_DAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_DAT3_DIV
        DDS_DAT3_DIV = 0x82
        DDS_DAT3_DIV_DAT = 0xffff
        DDS_DAT3_DIV_DAT_OFFSET = 0
        DDS_DAT3_DIV_DAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_DAT4_DIV
        DDS_DAT4_DIV = 0x83
        DDS_DAT4_DIV_DAT = 0xffff
        DDS_DAT4_DIV_DAT_OFFSET = 0
        DDS_DAT4_DIV_DAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_INST_DIV
        DDS_INST_DIV = 0x84
        DDS_INST_DIV_READ = 0x80
        DDS_INST_DIV_READ_OFFSET = 7
        DDS_INST_DIV_READ_RESET = 0x0
        DDS_INST_DIV_ADDR = 0x1f
        DDS_INST_DIV_ADDR_OFFSET = 0
        DDS_INST_DIV_ADDR_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_STAT_DIV
        DDS_STAT_DIV = 0x85
        DDS_STAT_DIV_STAT = 0x1
        DDS_STAT_DIV_STAT_OFFSET = 0
        DDS_STAT_DIV_STAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_CTRL_DIV
        DDS_CTRL_DIV = 0x86
        DDS_CTRL_DIV_OE = 0x8
        DDS_CTRL_DIV_OE_OFFSET = 3
        DDS_CTRL_DIV_OE_RESET = 0x0
        DDS_CTRL_DIV_WORD = 0x7
        DDS_CTRL_DIV_WORD_OFFSET = 0
        DDS_CTRL_DIV_WORD_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_IORST_DIV
        DDS_IORST_DIV = 0x87
        DDS_IORST_DIV_RST = 0xffff
        DDS_IORST_DIV_RST_OFFSET = 0
        DDS_IORST_DIV_RST_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_IOUPD_DIV
        DDS_IOUPD_DIV = 0x88
        DDS_IOUPD_DIV_DAT = 0xffff
        DDS_IOUPD_DIV_DAT_OFFSET = 0
        DDS_IOUPD_DIV_DAT_RESET = 0x0
 
        #class AWGHSB : #AD9956
        # Definitions for AD9956_AWGHSB::DDS_DAT1_FR
        DDS_DAT1_FR = 0xa0
        DDS_DAT1_FR_DAT = 0xffff
        DDS_DAT1_FR_DAT_OFFSET = 0
        DDS_DAT1_FR_DAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_DAT2_FR
        DDS_DAT2_FR = 0xa1
        DDS_DAT2_FR_DAT = 0xffff
        DDS_DAT2_FR_DAT_OFFSET = 0
        DDS_DAT2_FR_DAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_DAT3_FR
        DDS_DAT3_FR = 0xa2
        DDS_DAT3_FR_DAT = 0xffff
        DDS_DAT3_FR_DAT_OFFSET = 0
        DDS_DAT3_FR_DAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_DAT4_FR
        DDS_DAT4_FR = 0xa3
        DDS_DAT4_FR_DAT = 0xffff
        DDS_DAT4_FR_DAT_OFFSET = 0
        DDS_DAT4_FR_DAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_INST_FR
        DDS_INST_FR = 0xa4
        DDS_INST_FR_READ = 0x80
        DDS_INST_FR_READ_OFFSET = 7
        DDS_INST_FR_READ_RESET = 0x0
        DDS_INST_FR_ADDR = 0x1f
        DDS_INST_FR_ADDR_OFFSET = 0
        DDS_INST_FR_ADDR_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_STAT_FR
        DDS_STAT_FR = 0xa5
        DDS_STAT_FR_STAT = 0x1
        DDS_STAT_FR_STAT_OFFSET = 0
        DDS_STAT_FR_STAT_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_CTRL_FR
        DDS_CTRL_FR = 0xa6
        DDS_CTRL_FR_OE = 0x8
        DDS_CTRL_FR_OE_OFFSET = 3
        DDS_CTRL_FR_OE_RESET = 0x0
        DDS_CTRL_FR_WORD = 0x7
        DDS_CTRL_FR_WORD_OFFSET = 0
        DDS_CTRL_FR_WORD_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_IORST_FR
        DDS_IORST_FR = 0xa7
        DDS_IORST_FR_RST = 0xffff
        DDS_IORST_FR_RST_OFFSET = 0
        DDS_IORST_FR_RST_RESET = 0x0
        # Definitions for AD9956_AWGHSB::DDS_IOUPD_FR
        DDS_IOUPD_FR = 0xa8
        DDS_IOUPD_FR_DAT = 0xffff
        DDS_IOUPD_FR_DAT_OFFSET = 0
        DDS_IOUPD_FR_DAT_RESET = 0x0
 
        #class AWGHSB : #CPLD1
        # Definitions for CPLD1_AWGHSB::CPLD1_STAT
        CPLD1_STAT = 0xc0
        CPLD1_STAT_STATUS = 0x1
        CPLD1_STAT_STATUS_OFFSET = 0
        CPLD1_STAT_STATUS_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH1_DUTIO
        CPLD1_CH1_DUTIO = 0xc1
        CPLD1_CH1_DUTIO_B7 = 0x80
        CPLD1_CH1_DUTIO_B7_OFFSET = 7
        CPLD1_CH1_DUTIO_B7_RESET = 0x0
        CPLD1_CH1_DUTIO_B6 = 0x40
        CPLD1_CH1_DUTIO_B6_OFFSET = 6
        CPLD1_CH1_DUTIO_B6_RESET = 0x0
        CPLD1_CH1_DUTIO_B5 = 0x20
        CPLD1_CH1_DUTIO_B5_OFFSET = 5
        CPLD1_CH1_DUTIO_B5_RESET = 0x0
        CPLD1_CH1_DUTIO_B4 = 0x10
        CPLD1_CH1_DUTIO_B4_OFFSET = 4
        CPLD1_CH1_DUTIO_B4_RESET = 0x0
        CPLD1_CH1_DUTIO_B3 = 0x8
        CPLD1_CH1_DUTIO_B3_OFFSET = 3
        CPLD1_CH1_DUTIO_B3_RESET = 0x0
        CPLD1_CH1_DUTIO_B2 = 0x4
        CPLD1_CH1_DUTIO_B2_OFFSET = 2
        CPLD1_CH1_DUTIO_B2_RESET = 0x0
        CPLD1_CH1_DUTIO_B1 = 0x2
        CPLD1_CH1_DUTIO_B1_OFFSET = 1
        CPLD1_CH1_DUTIO_B1_RESET = 0x0
        CPLD1_CH1_DUTIO_B0 = 0x1
        CPLD1_CH1_DUTIO_B0_OFFSET = 0
        CPLD1_CH1_DUTIO_B0_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH1_ABUSCAL
        CPLD1_CH1_ABUSCAL = 0xc2
        CPLD1_CH1_ABUSCAL_B4 = 0x10
        CPLD1_CH1_ABUSCAL_B4_OFFSET = 4
        CPLD1_CH1_ABUSCAL_B4_RESET = 0x0
        CPLD1_CH1_ABUSCAL_B3 = 0x8
        CPLD1_CH1_ABUSCAL_B3_OFFSET = 3
        CPLD1_CH1_ABUSCAL_B3_RESET = 0x0
        CPLD1_CH1_ABUSCAL_B2 = 0x4
        CPLD1_CH1_ABUSCAL_B2_OFFSET = 2
        CPLD1_CH1_ABUSCAL_B2_RESET = 0x0
        CPLD1_CH1_ABUSCAL_B1 = 0x2
        CPLD1_CH1_ABUSCAL_B1_OFFSET = 1
        CPLD1_CH1_ABUSCAL_B1_RESET = 0x0
        CPLD1_CH1_ABUSCAL_B0 = 0x1
        CPLD1_CH1_ABUSCAL_B0_OFFSET = 0
        CPLD1_CH1_ABUSCAL_B0_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH1_ABUSSENS
        CPLD1_CH1_ABUSSENS = 0xc3
        CPLD1_CH1_ABUSSENS_B4 = 0x10
        CPLD1_CH1_ABUSSENS_B4_OFFSET = 4
        CPLD1_CH1_ABUSSENS_B4_RESET = 0x0
        CPLD1_CH1_ABUSSENS_B3 = 0x8
        CPLD1_CH1_ABUSSENS_B3_OFFSET = 3
        CPLD1_CH1_ABUSSENS_B3_RESET = 0x0
        CPLD1_CH1_ABUSSENS_B2 = 0x4
        CPLD1_CH1_ABUSSENS_B2_OFFSET = 2
        CPLD1_CH1_ABUSSENS_B2_RESET = 0x0
        CPLD1_CH1_ABUSSENS_B1 = 0x2
        CPLD1_CH1_ABUSSENS_B1_OFFSET = 1
        CPLD1_CH1_ABUSSENS_B1_RESET = 0x0
        CPLD1_CH1_ABUSSENS_B0 = 0x1
        CPLD1_CH1_ABUSSENS_B0_OFFSET = 0
        CPLD1_CH1_ABUSSENS_B0_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH1_SRCSEL
        CPLD1_CH1_SRCSEL = 0xc4
        CPLD1_CH1_SRCSEL_B3 = 0x8
        CPLD1_CH1_SRCSEL_B3_OFFSET = 3
        CPLD1_CH1_SRCSEL_B3_RESET = 0x0
        CPLD1_CH1_SRCSEL_B2 = 0x4
        CPLD1_CH1_SRCSEL_B2_OFFSET = 2
        CPLD1_CH1_SRCSEL_B2_RESET = 0x0
        CPLD1_CH1_SRCSEL_B1 = 0x2
        CPLD1_CH1_SRCSEL_B1_OFFSET = 1
        CPLD1_CH1_SRCSEL_B1_RESET = 0x0
        CPLD1_CH1_SRCSEL_B0 = 0x1
        CPLD1_CH1_SRCSEL_B0_OFFSET = 0
        CPLD1_CH1_SRCSEL_B0_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH1_ATTEN
        CPLD1_CH1_ATTEN = 0xc5
        CPLD1_CH1_ATTEN_K11 = 0x800
        CPLD1_CH1_ATTEN_K11_OFFSET = 11
        CPLD1_CH1_ATTEN_K11_RESET = 0x0
        CPLD1_CH1_ATTEN_K33 = 0x400
        CPLD1_CH1_ATTEN_K33_OFFSET = 10
        CPLD1_CH1_ATTEN_K33_RESET = 0x0
        CPLD1_CH1_ATTEN_K10 = 0x200
        CPLD1_CH1_ATTEN_K10_OFFSET = 9
        CPLD1_CH1_ATTEN_K10_RESET = 0x0
        CPLD1_CH1_ATTEN_K12 = 0x100
        CPLD1_CH1_ATTEN_K12_OFFSET = 8
        CPLD1_CH1_ATTEN_K12_RESET = 0x0
        CPLD1_CH1_ATTEN_K20 = 0x80
        CPLD1_CH1_ATTEN_K20_OFFSET = 7
        CPLD1_CH1_ATTEN_K20_RESET = 0x0
        CPLD1_CH1_ATTEN_K29 = 0x40
        CPLD1_CH1_ATTEN_K29_OFFSET = 6
        CPLD1_CH1_ATTEN_K29_RESET = 0x0
        CPLD1_CH1_ATTEN_K30 = 0x20
        CPLD1_CH1_ATTEN_K30_OFFSET = 5
        CPLD1_CH1_ATTEN_K30_RESET = 0x0
        CPLD1_CH1_ATTEN_K7 = 0x10
        CPLD1_CH1_ATTEN_K7_OFFSET = 4
        CPLD1_CH1_ATTEN_K7_RESET = 0x0
        CPLD1_CH1_ATTEN_K19 = 0x8
        CPLD1_CH1_ATTEN_K19_OFFSET = 3
        CPLD1_CH1_ATTEN_K19_RESET = 0x0
        CPLD1_CH1_ATTEN_K16 = 0x4
        CPLD1_CH1_ATTEN_K16_OFFSET = 2
        CPLD1_CH1_ATTEN_K16_RESET = 0x0
        CPLD1_CH1_ATTEN_K1 = 0x2
        CPLD1_CH1_ATTEN_K1_OFFSET = 1
        CPLD1_CH1_ATTEN_K1_RESET = 0x0
        CPLD1_CH1_ATTEN_K34 = 0x1
        CPLD1_CH1_ATTEN_K34_OFFSET = 0
        CPLD1_CH1_ATTEN_K34_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH1_POSCOMP
        CPLD1_CH1_POSCOMP = 0xc6
        CPLD1_CH1_POSCOMP_DAT = 0xffff
        CPLD1_CH1_POSCOMP_DAT_OFFSET = 0
        CPLD1_CH1_POSCOMP_DAT_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH1_NEGCOMP
        CPLD1_CH1_NEGCOMP = 0xc7
        CPLD1_CH1_NEGCOMP_DAT = 0xffff
        CPLD1_CH1_NEGCOMP_DAT_OFFSET = 0
        CPLD1_CH1_NEGCOMP_DAT_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_REV
        CPLD1_REV = 0xcf
        CPLD1_REV_REV = 0xff
        CPLD1_REV_REV_OFFSET = 0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH2_DUTIO
        CPLD1_CH2_DUTIO = 0xd1
        CPLD1_CH2_DUTIO_B7 = 0x80
        CPLD1_CH2_DUTIO_B7_OFFSET = 7
        CPLD1_CH2_DUTIO_B7_RESET = 0x0
        CPLD1_CH2_DUTIO_B6 = 0x40
        CPLD1_CH2_DUTIO_B6_OFFSET = 6
        CPLD1_CH2_DUTIO_B6_RESET = 0x0
        CPLD1_CH2_DUTIO_B5 = 0x20
        CPLD1_CH2_DUTIO_B5_OFFSET = 5
        CPLD1_CH2_DUTIO_B5_RESET = 0x0
        CPLD1_CH2_DUTIO_B4 = 0x10
        CPLD1_CH2_DUTIO_B4_OFFSET = 4
        CPLD1_CH2_DUTIO_B4_RESET = 0x0
        CPLD1_CH2_DUTIO_B3 = 0x8
        CPLD1_CH2_DUTIO_B3_OFFSET = 3
        CPLD1_CH2_DUTIO_B3_RESET = 0x0
        CPLD1_CH2_DUTIO_B2 = 0x4
        CPLD1_CH2_DUTIO_B2_OFFSET = 2
        CPLD1_CH2_DUTIO_B2_RESET = 0x0
        CPLD1_CH2_DUTIO_B1 = 0x2
        CPLD1_CH2_DUTIO_B1_OFFSET = 1
        CPLD1_CH2_DUTIO_B1_RESET = 0x0
        CPLD1_CH2_DUTIO_B0 = 0x1
        CPLD1_CH2_DUTIO_B0_OFFSET = 0
        CPLD1_CH2_DUTIO_B0_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH2_ABUSCAL
        CPLD1_CH2_ABUSCAL = 0xd2
        CPLD1_CH2_ABUSCAL_B4 = 0x10
        CPLD1_CH2_ABUSCAL_B4_OFFSET = 4
        CPLD1_CH2_ABUSCAL_B4_RESET = 0x0
        CPLD1_CH2_ABUSCAL_B3 = 0x8
        CPLD1_CH2_ABUSCAL_B3_OFFSET = 3
        CPLD1_CH2_ABUSCAL_B3_RESET = 0x0
        CPLD1_CH2_ABUSCAL_B2 = 0x4
        CPLD1_CH2_ABUSCAL_B2_OFFSET = 2
        CPLD1_CH2_ABUSCAL_B2_RESET = 0x0
        CPLD1_CH2_ABUSCAL_B1 = 0x2
        CPLD1_CH2_ABUSCAL_B1_OFFSET = 1
        CPLD1_CH2_ABUSCAL_B1_RESET = 0x0
        CPLD1_CH2_ABUSCAL_B0 = 0x1
        CPLD1_CH2_ABUSCAL_B0_OFFSET = 0
        CPLD1_CH2_ABUSCAL_B0_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH2_SRCSEL
        CPLD1_CH2_SRCSEL = 0xd4
        CPLD1_CH2_SRCSEL_B3 = 0x8
        CPLD1_CH2_SRCSEL_B3_OFFSET = 3
        CPLD1_CH2_SRCSEL_B3_RESET = 0x0
        CPLD1_CH2_SRCSEL_B2 = 0x4
        CPLD1_CH2_SRCSEL_B2_OFFSET = 2
        CPLD1_CH2_SRCSEL_B2_RESET = 0x0
        CPLD1_CH2_SRCSEL_B1 = 0x2
        CPLD1_CH2_SRCSEL_B1_OFFSET = 1
        CPLD1_CH2_SRCSEL_B1_RESET = 0x0
        CPLD1_CH2_SRCSEL_B0 = 0x1
        CPLD1_CH2_SRCSEL_B0_OFFSET = 0
        CPLD1_CH2_SRCSEL_B0_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH2_ATTEN
        CPLD1_CH2_ATTEN = 0xd5
        CPLD1_CH2_ATTEN_K116 = 0x800
        CPLD1_CH2_ATTEN_K116_OFFSET = 11
        CPLD1_CH2_ATTEN_K116_RESET = 0x0
        CPLD1_CH2_ATTEN_K87 = 0x400
        CPLD1_CH2_ATTEN_K87_OFFSET = 10
        CPLD1_CH2_ATTEN_K87_RESET = 0x0
        CPLD1_CH2_ATTEN_K110 = 0x200
        CPLD1_CH2_ATTEN_K110_OFFSET = 9
        CPLD1_CH2_ATTEN_K110_RESET = 0x0
        CPLD1_CH2_ATTEN_K67 = 0x100
        CPLD1_CH2_ATTEN_K67_OFFSET = 8
        CPLD1_CH2_ATTEN_K67_RESET = 0x0
        CPLD1_CH2_ATTEN_K118 = 0x80
        CPLD1_CH2_ATTEN_K118_OFFSET = 7
        CPLD1_CH2_ATTEN_K118_RESET = 0x0
        CPLD1_CH2_ATTEN_K88 = 0x40
        CPLD1_CH2_ATTEN_K88_OFFSET = 6
        CPLD1_CH2_ATTEN_K88_RESET = 0x0
        CPLD1_CH2_ATTEN_K93 = 0x20
        CPLD1_CH2_ATTEN_K93_OFFSET = 5
        CPLD1_CH2_ATTEN_K93_RESET = 0x0
        CPLD1_CH2_ATTEN_K96A_WHY2 = 0x10
        CPLD1_CH2_ATTEN_K96A_WHY2_OFFSET = 4
        CPLD1_CH2_ATTEN_K96A_WHY2_RESET = 0x0
        CPLD1_CH2_ATTEN_K98 = 0x8
        CPLD1_CH2_ATTEN_K98_OFFSET = 3
        CPLD1_CH2_ATTEN_K98_RESET = 0x0
        CPLD1_CH2_ATTEN_K90 = 0x4
        CPLD1_CH2_ATTEN_K90_OFFSET = 2
        CPLD1_CH2_ATTEN_K90_RESET = 0x0
        CPLD1_CH2_ATTEN_K121 = 0x2
        CPLD1_CH2_ATTEN_K121_OFFSET = 1
        CPLD1_CH2_ATTEN_K121_RESET = 0x0
        CPLD1_CH2_ATTEN_K96B_WHY2 = 0x1
        CPLD1_CH2_ATTEN_K96B_WHY2_OFFSET = 0
        CPLD1_CH2_ATTEN_K96B_WHY2_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH2_POSCOMP
        CPLD1_CH2_POSCOMP = 0xd6
        CPLD1_CH2_POSCOMP_DAT = 0xffff
        CPLD1_CH2_POSCOMP_DAT_OFFSET = 0
        CPLD1_CH2_POSCOMP_DAT_RESET = 0x0
        # Definitions for CPLD1_AWGHSB::CPLD1_CH2_NEGCOMP
        CPLD1_CH2_NEGCOMP = 0xd7
        CPLD1_CH2_NEGCOMP_DAT = 0xffff
        CPLD1_CH2_NEGCOMP_DAT_OFFSET = 0
        CPLD1_CH2_NEGCOMP_DAT_RESET = 0x0
 
        #class AWGHSB : #CPLD2
        # Definitions for CPLD2_AWGHSB::CPLD2_STAT
        CPLD2_STAT = 0xe0
        CPLD2_STAT_STATUS = 0x1
        CPLD2_STAT_STATUS_OFFSET = 0
        CPLD2_STAT_STATUS_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH1_ATTEN1
        CPLD2_CH1_ATTEN1 = 0xe1
        CPLD2_CH1_ATTEN1_K57 = 0x800
        CPLD2_CH1_ATTEN1_K57_OFFSET = 11
        CPLD2_CH1_ATTEN1_K57_RESET = 0x0
        CPLD2_CH1_ATTEN1_K49 = 0x400
        CPLD2_CH1_ATTEN1_K49_OFFSET = 10
        CPLD2_CH1_ATTEN1_K49_RESET = 0x0
        CPLD2_CH1_ATTEN1_K61 = 0x200
        CPLD2_CH1_ATTEN1_K61_OFFSET = 9
        CPLD2_CH1_ATTEN1_K61_RESET = 0x0
        CPLD2_CH1_ATTEN1_K53 = 0x100
        CPLD2_CH1_ATTEN1_K53_OFFSET = 8
        CPLD2_CH1_ATTEN1_K53_RESET = 0x0
        CPLD2_CH1_ATTEN1_K60 = 0x80
        CPLD2_CH1_ATTEN1_K60_OFFSET = 7
        CPLD2_CH1_ATTEN1_K60_RESET = 0x0
        CPLD2_CH1_ATTEN1_K51 = 0x40
        CPLD2_CH1_ATTEN1_K51_OFFSET = 6
        CPLD2_CH1_ATTEN1_K51_RESET = 0x0
        CPLD2_CH1_ATTEN1_K65 = 0x20
        CPLD2_CH1_ATTEN1_K65_OFFSET = 5
        CPLD2_CH1_ATTEN1_K65_RESET = 0x0
        CPLD2_CH1_ATTEN1_K62 = 0x10
        CPLD2_CH1_ATTEN1_K62_OFFSET = 4
        CPLD2_CH1_ATTEN1_K62_RESET = 0x0
        CPLD2_CH1_ATTEN1_K47 = 0x8
        CPLD2_CH1_ATTEN1_K47_OFFSET = 3
        CPLD2_CH1_ATTEN1_K47_RESET = 0x0
        CPLD2_CH1_ATTEN1_K54 = 0x4
        CPLD2_CH1_ATTEN1_K54_OFFSET = 2
        CPLD2_CH1_ATTEN1_K54_RESET = 0x0
        CPLD2_CH1_ATTEN1_K58 = 0x2
        CPLD2_CH1_ATTEN1_K58_OFFSET = 1
        CPLD2_CH1_ATTEN1_K58_RESET = 0x0
        CPLD2_CH1_ATTEN1_K50 = 0x1
        CPLD2_CH1_ATTEN1_K50_OFFSET = 0
        CPLD2_CH1_ATTEN1_K50_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH1_ATTEN3
        CPLD2_CH1_ATTEN3 = 0xe2
        CPLD2_CH1_ATTEN3_K37 = 0x20
        CPLD2_CH1_ATTEN3_K37_OFFSET = 5
        CPLD2_CH1_ATTEN3_K37_RESET = 0x0
        CPLD2_CH1_ATTEN3_K4 = 0x10
        CPLD2_CH1_ATTEN3_K4_OFFSET = 4
        CPLD2_CH1_ATTEN3_K4_RESET = 0x0
        CPLD2_CH1_ATTEN3_K44 = 0x8
        CPLD2_CH1_ATTEN3_K44_OFFSET = 3
        CPLD2_CH1_ATTEN3_K44_RESET = 0x0
        CPLD2_CH1_ATTEN3_K14 = 0x4
        CPLD2_CH1_ATTEN3_K14_OFFSET = 2
        CPLD2_CH1_ATTEN3_K14_RESET = 0x0
        CPLD2_CH1_ATTEN3_K41 = 0x2
        CPLD2_CH1_ATTEN3_K41_OFFSET = 1
        CPLD2_CH1_ATTEN3_K41_RESET = 0x0
        CPLD2_CH1_ATTEN3_K27 = 0x1
        CPLD2_CH1_ATTEN3_K27_OFFSET = 0
        CPLD2_CH1_ATTEN3_K27_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH1_ATTEN4
        CPLD2_CH1_ATTEN4 = 0xe3
        CPLD2_CH1_ATTEN4_K39 = 0x20
        CPLD2_CH1_ATTEN4_K39_OFFSET = 5
        CPLD2_CH1_ATTEN4_K39_RESET = 0x0
        CPLD2_CH1_ATTEN4_K31 = 0x10
        CPLD2_CH1_ATTEN4_K31_OFFSET = 4
        CPLD2_CH1_ATTEN4_K31_RESET = 0x0
        CPLD2_CH1_ATTEN4_K46 = 0x8
        CPLD2_CH1_ATTEN4_K46_OFFSET = 3
        CPLD2_CH1_ATTEN4_K46_RESET = 0x0
        CPLD2_CH1_ATTEN4_K5 = 0x4
        CPLD2_CH1_ATTEN4_K5_OFFSET = 2
        CPLD2_CH1_ATTEN4_K5_RESET = 0x0
        CPLD2_CH1_ATTEN4_K38 = 0x2
        CPLD2_CH1_ATTEN4_K38_OFFSET = 1
        CPLD2_CH1_ATTEN4_K38_RESET = 0x0
        CPLD2_CH1_ATTEN4_K2 = 0x1
        CPLD2_CH1_ATTEN4_K2_OFFSET = 0
        CPLD2_CH1_ATTEN4_K2_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH1_FILTREL
        CPLD2_CH1_FILTREL = 0xe4
        CPLD2_CH1_FILTREL_K83 = 0x8000
        CPLD2_CH1_FILTREL_K83_OFFSET = 15
        CPLD2_CH1_FILTREL_K83_RESET = 0x0
        CPLD2_CH1_FILTREL_K82 = 0x4000
        CPLD2_CH1_FILTREL_K82_OFFSET = 14
        CPLD2_CH1_FILTREL_K82_RESET = 0x0
        CPLD2_CH1_FILTREL_K81 = 0x2000
        CPLD2_CH1_FILTREL_K81_OFFSET = 13
        CPLD2_CH1_FILTREL_K81_RESET = 0x0
        CPLD2_CH1_FILTREL_K80 = 0x1000
        CPLD2_CH1_FILTREL_K80_OFFSET = 12
        CPLD2_CH1_FILTREL_K80_RESET = 0x0
        CPLD2_CH1_FILTREL_K77 = 0x800
        CPLD2_CH1_FILTREL_K77_OFFSET = 11
        CPLD2_CH1_FILTREL_K77_RESET = 0x0
        CPLD2_CH1_FILTREL_K76 = 0x400
        CPLD2_CH1_FILTREL_K76_OFFSET = 10
        CPLD2_CH1_FILTREL_K76_RESET = 0x0
        CPLD2_CH1_FILTREL_K79 = 0x200
        CPLD2_CH1_FILTREL_K79_OFFSET = 9
        CPLD2_CH1_FILTREL_K79_RESET = 0x0
        CPLD2_CH1_FILTREL_K78 = 0x100
        CPLD2_CH1_FILTREL_K78_OFFSET = 8
        CPLD2_CH1_FILTREL_K78_RESET = 0x0
        CPLD2_CH1_FILTREL_K75 = 0x80
        CPLD2_CH1_FILTREL_K75_OFFSET = 7
        CPLD2_CH1_FILTREL_K75_RESET = 0x0
        CPLD2_CH1_FILTREL_K74 = 0x40
        CPLD2_CH1_FILTREL_K74_OFFSET = 6
        CPLD2_CH1_FILTREL_K74_RESET = 0x0
        CPLD2_CH1_FILTREL_K73 = 0x20
        CPLD2_CH1_FILTREL_K73_OFFSET = 5
        CPLD2_CH1_FILTREL_K73_RESET = 0x0
        CPLD2_CH1_FILTREL_K72 = 0x10
        CPLD2_CH1_FILTREL_K72_OFFSET = 4
        CPLD2_CH1_FILTREL_K72_RESET = 0x0
        CPLD2_CH1_FILTREL_K69 = 0x8
        CPLD2_CH1_FILTREL_K69_OFFSET = 3
        CPLD2_CH1_FILTREL_K69_RESET = 0x0
        CPLD2_CH1_FILTREL_K68 = 0x4
        CPLD2_CH1_FILTREL_K68_OFFSET = 2
        CPLD2_CH1_FILTREL_K68_RESET = 0x0
        CPLD2_CH1_FILTREL_K71 = 0x2
        CPLD2_CH1_FILTREL_K71_OFFSET = 1
        CPLD2_CH1_FILTREL_K71_RESET = 0x0
        CPLD2_CH1_FILTREL_K70 = 0x1
        CPLD2_CH1_FILTREL_K70_OFFSET = 0
        CPLD2_CH1_FILTREL_K70_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH1_COAX
        CPLD2_CH1_COAX = 0xe5
        CPLD2_CH1_COAX_NOTSURE = 0xffff
        CPLD2_CH1_COAX_NOTSURE_OFFSET = 0
        CPLD2_CH1_COAX_NOTSURE_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH1_COMSELREL
        CPLD2_CH1_COMSELREL = 0xe6
        CPLD2_CH1_COMSELREL_K28 = 0x20
        CPLD2_CH1_COMSELREL_K28_OFFSET = 5
        CPLD2_CH1_COMSELREL_K28_RESET = 0x0
        CPLD2_CH1_COMSELREL_K40 = 0x10
        CPLD2_CH1_COMSELREL_K40_OFFSET = 4
        CPLD2_CH1_COMSELREL_K40_RESET = 0x0
        CPLD2_CH1_COMSELREL_K55 = 0x8
        CPLD2_CH1_COMSELREL_K55_OFFSET = 3
        CPLD2_CH1_COMSELREL_K55_RESET = 0x0
        CPLD2_CH1_COMSELREL_K64 = 0x4
        CPLD2_CH1_COMSELREL_K64_OFFSET = 2
        CPLD2_CH1_COMSELREL_K64_RESET = 0x0
        CPLD2_CH1_COMSELREL_K63 = 0x2
        CPLD2_CH1_COMSELREL_K63_OFFSET = 1
        CPLD2_CH1_COMSELREL_K63_RESET = 0x0
        CPLD2_CH1_COMSELREL_K56 = 0x1
        CPLD2_CH1_COMSELREL_K56_OFFSET = 0
        CPLD2_CH1_COMSELREL_K56_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH1_OFFDAC
        CPLD2_CH1_OFFDAC = 0xe7
        CPLD2_CH1_OFFDAC_VAL = 0xffff
        CPLD2_CH1_OFFDAC_VAL_OFFSET = 0
        CPLD2_CH1_OFFDAC_VAL_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CLKSEL
        CPLD2_CLKSEL = 0xe8
        CPLD2_CLKSEL_B3 = 0x8
        CPLD2_CLKSEL_B3_OFFSET = 3
        CPLD2_CLKSEL_B3_RESET = 0x0
        CPLD2_CLKSEL_B2 = 0x4
        CPLD2_CLKSEL_B2_OFFSET = 2
        CPLD2_CLKSEL_B2_RESET = 0x0
        CPLD2_CLKSEL_B1 = 0x2
        CPLD2_CLKSEL_B1_OFFSET = 1
        CPLD2_CLKSEL_B1_RESET = 0x0
        CPLD2_CLKSEL_B0 = 0x1
        CPLD2_CLKSEL_B0_OFFSET = 0
        CPLD2_CLKSEL_B0_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_ISMPL
        CPLD2_ISMPL = 0xe9
        CPLD2_ISMPL_ISCDIV = 0x38
        CPLD2_ISMPL_ISCDIV_OFFSET = 3
        CPLD2_ISMPL_ISCDIV_RESET = 0x0
        CPLD2_ISMPL_CCDIV = 0x7
        CPLD2_ISMPL_CCDIV_OFFSET = 0
        CPLD2_ISMPL_CCDIV_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CLKGEN
        CPLD2_CLKGEN = 0xea
        CPLD2_CLKGEN_EXTERN = 0x1
        CPLD2_CLKGEN_EXTERN_OFFSET = 0
        CPLD2_CLKGEN_EXTERN_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_REV
        CPLD2_REV = 0xef
        CPLD2_REV_REV = 0xff
        CPLD2_REV_REV_OFFSET = 0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH2_ATTEN1
        CPLD2_CH2_ATTEN1 = 0xf1
        CPLD2_CH2_ATTEN1_K141 = 0x800
        CPLD2_CH2_ATTEN1_K141_OFFSET = 11
        CPLD2_CH2_ATTEN1_K141_RESET = 0x0
        CPLD2_CH2_ATTEN1_K137 = 0x400
        CPLD2_CH2_ATTEN1_K137_OFFSET = 10
        CPLD2_CH2_ATTEN1_K137_RESET = 0x0
        CPLD2_CH2_ATTEN1_K139 = 0x200
        CPLD2_CH2_ATTEN1_K139_OFFSET = 9
        CPLD2_CH2_ATTEN1_K139_RESET = 0x0
        CPLD2_CH2_ATTEN1_K132 = 0x100
        CPLD2_CH2_ATTEN1_K132_OFFSET = 8
        CPLD2_CH2_ATTEN1_K132_RESET = 0x0
        CPLD2_CH2_ATTEN1_K133 = 0x80
        CPLD2_CH2_ATTEN1_K133_OFFSET = 7
        CPLD2_CH2_ATTEN1_K133_RESET = 0x0
        CPLD2_CH2_ATTEN1_K140 = 0x40
        CPLD2_CH2_ATTEN1_K140_OFFSET = 6
        CPLD2_CH2_ATTEN1_K140_RESET = 0x0
        CPLD2_CH2_ATTEN1_K128 = 0x20
        CPLD2_CH2_ATTEN1_K128_OFFSET = 5
        CPLD2_CH2_ATTEN1_K128_RESET = 0x0
        CPLD2_CH2_ATTEN1_K144 = 0x10
        CPLD2_CH2_ATTEN1_K144_OFFSET = 4
        CPLD2_CH2_ATTEN1_K144_RESET = 0x0
        CPLD2_CH2_ATTEN1_K134 = 0x8
        CPLD2_CH2_ATTEN1_K134_OFFSET = 3
        CPLD2_CH2_ATTEN1_K134_RESET = 0x0
        CPLD2_CH2_ATTEN1_K147 = 0x4
        CPLD2_CH2_ATTEN1_K147_OFFSET = 2
        CPLD2_CH2_ATTEN1_K147_RESET = 0x0
        CPLD2_CH2_ATTEN1_K146 = 0x2
        CPLD2_CH2_ATTEN1_K146_OFFSET = 1
        CPLD2_CH2_ATTEN1_K146_RESET = 0x0
        CPLD2_CH2_ATTEN1_K131 = 0x1
        CPLD2_CH2_ATTEN1_K131_OFFSET = 0
        CPLD2_CH2_ATTEN1_K131_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH2_ATTEN3
        CPLD2_CH2_ATTEN3 = 0xf2
        CPLD2_CH2_ATTEN3_K123 = 0x20
        CPLD2_CH2_ATTEN3_K123_OFFSET = 5
        CPLD2_CH2_ATTEN3_K123_RESET = 0x0
        CPLD2_CH2_ATTEN3_K89 = 0x10
        CPLD2_CH2_ATTEN3_K89_OFFSET = 4
        CPLD2_CH2_ATTEN3_K89_RESET = 0x0
        CPLD2_CH2_ATTEN3_K112 = 0x8
        CPLD2_CH2_ATTEN3_K112_OFFSET = 3
        CPLD2_CH2_ATTEN3_K112_RESET = 0x0
        CPLD2_CH2_ATTEN3_K113 = 0x4
        CPLD2_CH2_ATTEN3_K113_OFFSET = 2
        CPLD2_CH2_ATTEN3_K113_RESET = 0x0
        CPLD2_CH2_ATTEN3_K115 = 0x2
        CPLD2_CH2_ATTEN3_K115_OFFSET = 1
        CPLD2_CH2_ATTEN3_K115_RESET = 0x0
        CPLD2_CH2_ATTEN3_K103 = 0x1
        CPLD2_CH2_ATTEN3_K103_OFFSET = 0
        CPLD2_CH2_ATTEN3_K103_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH2_ATTEN4
        CPLD2_CH2_ATTEN4 = 0xf3
        CPLD2_CH2_ATTEN4_K194 = 0x20
        CPLD2_CH2_ATTEN4_K194_OFFSET = 5
        CPLD2_CH2_ATTEN4_K194_RESET = 0x0
        CPLD2_CH2_ATTEN4_K99 = 0x10
        CPLD2_CH2_ATTEN4_K99_OFFSET = 4
        CPLD2_CH2_ATTEN4_K99_RESET = 0x0
        CPLD2_CH2_ATTEN4_K122 = 0x8
        CPLD2_CH2_ATTEN4_K122_OFFSET = 3
        CPLD2_CH2_ATTEN4_K122_RESET = 0x0
        CPLD2_CH2_ATTEN4_K111 = 0x4
        CPLD2_CH2_ATTEN4_K111_OFFSET = 2
        CPLD2_CH2_ATTEN4_K111_RESET = 0x0
        CPLD2_CH2_ATTEN4_K84 = 0x2
        CPLD2_CH2_ATTEN4_K84_OFFSET = 1
        CPLD2_CH2_ATTEN4_K84_RESET = 0x0
        CPLD2_CH2_ATTEN4_K127 = 0x1
        CPLD2_CH2_ATTEN4_K127_OFFSET = 0
        CPLD2_CH2_ATTEN4_K127_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH2_FILTREL
        CPLD2_CH2_FILTREL = 0xf4
        CPLD2_CH2_FILTREL_K164 = 0x8000
        CPLD2_CH2_FILTREL_K164_OFFSET = 15
        CPLD2_CH2_FILTREL_K164_RESET = 0x0
        CPLD2_CH2_FILTREL_K165 = 0x4000
        CPLD2_CH2_FILTREL_K165_OFFSET = 14
        CPLD2_CH2_FILTREL_K165_RESET = 0x0
        CPLD2_CH2_FILTREL_K166 = 0x2000
        CPLD2_CH2_FILTREL_K166_OFFSET = 13
        CPLD2_CH2_FILTREL_K166_RESET = 0x0
        CPLD2_CH2_FILTREL_K167 = 0x1000
        CPLD2_CH2_FILTREL_K167_OFFSET = 12
        CPLD2_CH2_FILTREL_K167_RESET = 0x0
        CPLD2_CH2_FILTREL_K156 = 0x800
        CPLD2_CH2_FILTREL_K156_OFFSET = 11
        CPLD2_CH2_FILTREL_K156_RESET = 0x0
        CPLD2_CH2_FILTREL_K157 = 0x400
        CPLD2_CH2_FILTREL_K157_OFFSET = 10
        CPLD2_CH2_FILTREL_K157_RESET = 0x0
        CPLD2_CH2_FILTREL_K158 = 0x200
        CPLD2_CH2_FILTREL_K158_OFFSET = 9
        CPLD2_CH2_FILTREL_K158_RESET = 0x0
        CPLD2_CH2_FILTREL_K159 = 0x100
        CPLD2_CH2_FILTREL_K159_OFFSET = 8
        CPLD2_CH2_FILTREL_K159_RESET = 0x0
        CPLD2_CH2_FILTREL_K162 = 0x80
        CPLD2_CH2_FILTREL_K162_OFFSET = 7
        CPLD2_CH2_FILTREL_K162_RESET = 0x0
        CPLD2_CH2_FILTREL_K163 = 0x40
        CPLD2_CH2_FILTREL_K163_OFFSET = 6
        CPLD2_CH2_FILTREL_K163_RESET = 0x0
        CPLD2_CH2_FILTREL_K160 = 0x20
        CPLD2_CH2_FILTREL_K160_OFFSET = 5
        CPLD2_CH2_FILTREL_K160_RESET = 0x0
        CPLD2_CH2_FILTREL_K161 = 0x10
        CPLD2_CH2_FILTREL_K161_OFFSET = 4
        CPLD2_CH2_FILTREL_K161_RESET = 0x0
        CPLD2_CH2_FILTREL_K154 = 0x8
        CPLD2_CH2_FILTREL_K154_OFFSET = 3
        CPLD2_CH2_FILTREL_K154_RESET = 0x0
        CPLD2_CH2_FILTREL_K155 = 0x4
        CPLD2_CH2_FILTREL_K155_OFFSET = 2
        CPLD2_CH2_FILTREL_K155_RESET = 0x0
        CPLD2_CH2_FILTREL_K152 = 0x2
        CPLD2_CH2_FILTREL_K152_OFFSET = 1
        CPLD2_CH2_FILTREL_K152_RESET = 0x0
        CPLD2_CH2_FILTREL_K153 = 0x1
        CPLD2_CH2_FILTREL_K153_OFFSET = 0
        CPLD2_CH2_FILTREL_K153_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH2_COAX
        CPLD2_CH2_COAX = 0xf5
        CPLD2_CH2_COAX_NOTSURE = 0xffff
        CPLD2_CH2_COAX_NOTSURE_OFFSET = 0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH2_COMSELREL
        CPLD2_CH2_COMSELREL = 0xf6
        CPLD2_CH2_COMSELREL_K117 = 0x20
        CPLD2_CH2_COMSELREL_K117_OFFSET = 5
        CPLD2_CH2_COMSELREL_K117_RESET = 0x0
        CPLD2_CH2_COMSELREL_K104 = 0x10
        CPLD2_CH2_COMSELREL_K104_OFFSET = 4
        CPLD2_CH2_COMSELREL_K104_RESET = 0x0
        CPLD2_CH2_COMSELREL_K145 = 0x8
        CPLD2_CH2_COMSELREL_K145_OFFSET = 3
        CPLD2_CH2_COMSELREL_K145_RESET = 0x0
        CPLD2_CH2_COMSELREL_K142 = 0x4
        CPLD2_CH2_COMSELREL_K142_OFFSET = 2
        CPLD2_CH2_COMSELREL_K142_RESET = 0x0
        CPLD2_CH2_COMSELREL_K130 = 0x2
        CPLD2_CH2_COMSELREL_K130_OFFSET = 1
        CPLD2_CH2_COMSELREL_K130_RESET = 0x0
        CPLD2_CH2_COMSELREL_K136 = 0x1
        CPLD2_CH2_COMSELREL_K136_OFFSET = 0
        CPLD2_CH2_COMSELREL_K136_RESET = 0x0
        # Definitions for CPLD2_AWGHSB::CPLD2_CH2_OFFDAC
        CPLD2_CH2_OFFDAC = 0xf7
        CPLD2_CH2_OFFDAC_VAL = 0xffff
        CPLD2_CH2_OFFDAC_VAL_OFFSET = 0
        CPLD2_CH2_OFFDAC_VAL_RESET = 0x0
 
        #class AWGHSB : #MEMPRT
        # Definitions for MEMPRT_AWGHSB::MEMPRT_TEST_CH1
        MEMPRT_TEST_CH1 = 0x100
        MEMPRT_TEST_CH1_DAT = 0xffff
        MEMPRT_TEST_CH1_DAT_OFFSET = 0
        MEMPRT_TEST_CH1_DAT_RESET = 0x0
        # Definitions for MEMPRT_AWGHSB::MEMPRT_DAT_CH1
        MEMPRT_DAT_CH1 = 0x104
        MEMPRT_DAT_CH1_DAT = 0xffff
        MEMPRT_DAT_CH1_DAT_OFFSET = 0
        MEMPRT_DAT_CH1_DAT_RESET = 0x0
 
        #class AWGHSB : #MEMPRT
        # Definitions for MEMPRT_AWGHSB::MEMPRT_TEST_CH2
        MEMPRT_TEST_CH2 = 0x180
        MEMPRT_TEST_CH2_DAT = 0xffff
        MEMPRT_TEST_CH2_DAT_OFFSET = 0
        MEMPRT_TEST_CH2_DAT_RESET = 0x0
        # Definitions for MEMPRT_AWGHSB::MEMPRT_DAT_CH2
        MEMPRT_DAT_CH2 = 0x184
        MEMPRT_DAT_CH2_DAT = 0xffff
        MEMPRT_DAT_CH2_DAT_OFFSET = 0
        MEMPRT_DAT_CH2_DAT_RESET = 0x0
 
        #class AWGHSB : #MEMDMA
        # Definitions for MEMDMA_AWGHSB::MEMDMA_WR_CH1
        MEMDMA_WR_CH1 = 0x120
        MEMDMA_WR_CH1_MEMDMA_WR = 0x1
        MEMDMA_WR_CH1_MEMDMA_WR_OFFSET = 0
        MEMDMA_WR_CH1_MEMDMA_WR_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_RD_CH1
        MEMDMA_RD_CH1 = 0x121
        MEMDMA_RD_CH1_MEMDMA_RD = 0x1
        MEMDMA_RD_CH1_MEMDMA_RD_OFFSET = 0
        MEMDMA_RD_CH1_MEMDMA_RD_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_TST_CH1
        MEMDMA_TST_CH1 = 0x122
        MEMDMA_TST_CH1_MEMDMA_TST = 0x1
        MEMDMA_TST_CH1_MEMDMA_TST_OFFSET = 0
        MEMDMA_TST_CH1_MEMDMA_TST_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_SRC_CH1
        MEMDMA_SRC_CH1 = 0x123
        MEMDMA_SRC_CH1_SRC = 0x1
        MEMDMA_SRC_CH1_SRC_OFFSET = 0
        MEMDMA_SRC_CH1_SRC_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_LENL_CH1
        MEMDMA_LENL_CH1 = 0x124
        MEMDMA_LENL_CH1_MEMDMA_LEN_L = 0xffff
        MEMDMA_LENL_CH1_MEMDMA_LEN_L_OFFSET = 0
        MEMDMA_LENL_CH1_MEMDMA_LEN_L_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_LENH_CH1
        MEMDMA_LENH_CH1 = 0x125
        MEMDMA_LENH_CH1_MEMDMA_LEN_H = 0x1ff
        MEMDMA_LENH_CH1_MEMDMA_LEN_H_OFFSET = 0
        MEMDMA_LENH_CH1_MEMDMA_LEN_H_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_ADDRL_CH1
        MEMDMA_ADDRL_CH1 = 0x126
        MEMDMA_ADDRL_CH1_MEMDMA_ADDR_L = 0xffff
        MEMDMA_ADDRL_CH1_MEMDMA_ADDR_L_OFFSET = 0
        MEMDMA_ADDRL_CH1_MEMDMA_ADDR_L_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_ADDRH_CH1
        MEMDMA_ADDRH_CH1 = 0x127
        MEMDMA_ADDRH_CH1_MEMDMA_ADDR_H = 0xff
        MEMDMA_ADDRH_CH1_MEMDMA_ADDR_H_OFFSET = 0
        MEMDMA_ADDRH_CH1_MEMDMA_ADDR_H_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_STAT_CH1
        MEMDMA_STAT_CH1 = 0x128
        MEMDMA_STAT_CH1_B15 = 0x8000
        MEMDMA_STAT_CH1_B15_OFFSET = 15
        MEMDMA_STAT_CH1_B15_RESET = 0x1
        MEMDMA_STAT_CH1_B14 = 0x4000
        MEMDMA_STAT_CH1_B14_OFFSET = 14
        MEMDMA_STAT_CH1_B14_RESET = 0x0
        MEMDMA_STAT_CH1_B13 = 0x2000
        MEMDMA_STAT_CH1_B13_OFFSET = 13
        MEMDMA_STAT_CH1_B13_RESET = 0x0
        MEMDMA_STAT_CH1_B12 = 0x1000
        MEMDMA_STAT_CH1_B12_OFFSET = 12
        MEMDMA_STAT_CH1_B12_RESET = 0x0
        MEMDMA_STAT_CH1_B11 = 0x800
        MEMDMA_STAT_CH1_B11_OFFSET = 11
        MEMDMA_STAT_CH1_B11_RESET = 0x0
        MEMDMA_STAT_CH1_B10 = 0x400
        MEMDMA_STAT_CH1_B10_OFFSET = 10
        MEMDMA_STAT_CH1_B10_RESET = 0x0
        MEMDMA_STAT_CH1_B9 = 0x200
        MEMDMA_STAT_CH1_B9_OFFSET = 9
        MEMDMA_STAT_CH1_B9_RESET = 0x0
        MEMDMA_STAT_CH1_B8 = 0x100
        MEMDMA_STAT_CH1_B8_OFFSET = 8
        MEMDMA_STAT_CH1_B8_RESET = 0x0
        MEMDMA_STAT_CH1_B7 = 0x80
        MEMDMA_STAT_CH1_B7_OFFSET = 7
        MEMDMA_STAT_CH1_B7_RESET = 0x0
        MEMDMA_STAT_CH1_B6 = 0x40
        MEMDMA_STAT_CH1_B6_OFFSET = 6
        MEMDMA_STAT_CH1_B6_RESET = 0x0
        MEMDMA_STAT_CH1_B5 = 0x20
        MEMDMA_STAT_CH1_B5_OFFSET = 5
        MEMDMA_STAT_CH1_B5_RESET = 0x0
        MEMDMA_STAT_CH1_B4 = 0x10
        MEMDMA_STAT_CH1_B4_OFFSET = 4
        MEMDMA_STAT_CH1_B4_RESET = 0x0
        MEMDMA_STAT_CH1_B3 = 0x8
        MEMDMA_STAT_CH1_B3_OFFSET = 3
        MEMDMA_STAT_CH1_B3_RESET = 0x0
        MEMDMA_STAT_CH1_B2 = 0x4
        MEMDMA_STAT_CH1_B2_OFFSET = 2
        MEMDMA_STAT_CH1_B2_RESET = 0x0
        MEMDMA_STAT_CH1_B1 = 0x2
        MEMDMA_STAT_CH1_B1_OFFSET = 1
        MEMDMA_STAT_CH1_B1_RESET = 0x0
        MEMDMA_STAT_CH1_B0 = 0x1
        MEMDMA_STAT_CH1_B0_OFFSET = 0
        MEMDMA_STAT_CH1_B0_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_DELAY_CH1
        MEMDMA_DELAY_CH1 = 0x129
        MEMDMA_DELAY_CH1_MEMDMA_DELAY = 0x3
        MEMDMA_DELAY_CH1_MEMDMA_DELAY_OFFSET = 0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_RST_CH1
        MEMDMA_RST_CH1 = 0x12a
        MEMDMA_RST_CH1_MEMDMA_RST = 0x1
        MEMDMA_RST_CH1_MEMDMA_RST_OFFSET = 0
        MEMDMA_RST_CH1_MEMDMA_RST_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_HOVR_CH1
        MEMDMA_HOVR_CH1 = 0x12b
        MEMDMA_HOVR_CH1_HARDWARE_OVERRIDE = 0x1
        MEMDMA_HOVR_CH1_HARDWARE_OVERRIDE_OFFSET = 0
        MEMDMA_HOVR_CH1_HARDWARE_OVERRIDE_RESET = 0x0
 
        #class AWGHSB : #MEMDMA
        # Definitions for MEMDMA_AWGHSB::MEMDMA_WR_CH2
        MEMDMA_WR_CH2 = 0x1a0
        MEMDMA_WR_CH2_MEMDMA_WR = 0x1
        MEMDMA_WR_CH2_MEMDMA_WR_OFFSET = 0
        MEMDMA_WR_CH2_MEMDMA_WR_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_RD_CH2
        MEMDMA_RD_CH2 = 0x1a1
        MEMDMA_RD_CH2_MEMDMA_RD = 0x1
        MEMDMA_RD_CH2_MEMDMA_RD_OFFSET = 0
        MEMDMA_RD_CH2_MEMDMA_RD_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_TST_CH2
        MEMDMA_TST_CH2 = 0x1a2
        MEMDMA_TST_CH2_MEMDMA_TST = 0x1
        MEMDMA_TST_CH2_MEMDMA_TST_OFFSET = 0
        MEMDMA_TST_CH2_MEMDMA_TST_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_SRC_CH2
        MEMDMA_SRC_CH2 = 0x1a3
        MEMDMA_SRC_CH2_SRC = 0x1
        MEMDMA_SRC_CH2_SRC_OFFSET = 0
        MEMDMA_SRC_CH2_SRC_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_LENL_CH2
        MEMDMA_LENL_CH2 = 0x1a4
        MEMDMA_LENL_CH2_MEMDMA_LEN_L = 0xffff
        MEMDMA_LENL_CH2_MEMDMA_LEN_L_OFFSET = 0
        MEMDMA_LENL_CH2_MEMDMA_LEN_L_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_LENH_CH2
        MEMDMA_LENH_CH2 = 0x1a5
        MEMDMA_LENH_CH2_MEMDMA_LEN_H = 0x1ff
        MEMDMA_LENH_CH2_MEMDMA_LEN_H_OFFSET = 0
        MEMDMA_LENH_CH2_MEMDMA_LEN_H_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_ADDRL_CH2
        MEMDMA_ADDRL_CH2 = 0x1a6
        MEMDMA_ADDRL_CH2_MEMDMA_ADDR_L = 0xffff
        MEMDMA_ADDRL_CH2_MEMDMA_ADDR_L_OFFSET = 0
        MEMDMA_ADDRL_CH2_MEMDMA_ADDR_L_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_ADDRH_CH2
        MEMDMA_ADDRH_CH2 = 0x1a7
        MEMDMA_ADDRH_CH2_MEMDMA_ADDR_H = 0xff
        MEMDMA_ADDRH_CH2_MEMDMA_ADDR_H_OFFSET = 0
        MEMDMA_ADDRH_CH2_MEMDMA_ADDR_H_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_STAT_CH2
        MEMDMA_STAT_CH2 = 0x1a8
        MEMDMA_STAT_CH2_B15 = 0x8000
        MEMDMA_STAT_CH2_B15_OFFSET = 15
        MEMDMA_STAT_CH2_B15_RESET = 0x1
        MEMDMA_STAT_CH2_B14 = 0x4000
        MEMDMA_STAT_CH2_B14_OFFSET = 14
        MEMDMA_STAT_CH2_B14_RESET = 0x0
        MEMDMA_STAT_CH2_B13 = 0x2000
        MEMDMA_STAT_CH2_B13_OFFSET = 13
        MEMDMA_STAT_CH2_B13_RESET = 0x0
        MEMDMA_STAT_CH2_B12 = 0x1000
        MEMDMA_STAT_CH2_B12_OFFSET = 12
        MEMDMA_STAT_CH2_B12_RESET = 0x0
        MEMDMA_STAT_CH2_B11 = 0x800
        MEMDMA_STAT_CH2_B11_OFFSET = 11
        MEMDMA_STAT_CH2_B11_RESET = 0x0
        MEMDMA_STAT_CH2_B10 = 0x400
        MEMDMA_STAT_CH2_B10_OFFSET = 10
        MEMDMA_STAT_CH2_B10_RESET = 0x0
        MEMDMA_STAT_CH2_B9 = 0x200
        MEMDMA_STAT_CH2_B9_OFFSET = 9
        MEMDMA_STAT_CH2_B9_RESET = 0x0
        MEMDMA_STAT_CH2_B8 = 0x100
        MEMDMA_STAT_CH2_B8_OFFSET = 8
        MEMDMA_STAT_CH2_B8_RESET = 0x0
        MEMDMA_STAT_CH2_B7 = 0x80
        MEMDMA_STAT_CH2_B7_OFFSET = 7
        MEMDMA_STAT_CH2_B7_RESET = 0x0
        MEMDMA_STAT_CH2_B6 = 0x40
        MEMDMA_STAT_CH2_B6_OFFSET = 6
        MEMDMA_STAT_CH2_B6_RESET = 0x0
        MEMDMA_STAT_CH2_B5 = 0x20
        MEMDMA_STAT_CH2_B5_OFFSET = 5
        MEMDMA_STAT_CH2_B5_RESET = 0x0
        MEMDMA_STAT_CH2_B4 = 0x10
        MEMDMA_STAT_CH2_B4_OFFSET = 4
        MEMDMA_STAT_CH2_B4_RESET = 0x0
        MEMDMA_STAT_CH2_B3 = 0x8
        MEMDMA_STAT_CH2_B3_OFFSET = 3
        MEMDMA_STAT_CH2_B3_RESET = 0x0
        MEMDMA_STAT_CH2_B2 = 0x4
        MEMDMA_STAT_CH2_B2_OFFSET = 2
        MEMDMA_STAT_CH2_B2_RESET = 0x0
        MEMDMA_STAT_CH2_B1 = 0x2
        MEMDMA_STAT_CH2_B1_OFFSET = 1
        MEMDMA_STAT_CH2_B1_RESET = 0x0
        MEMDMA_STAT_CH2_B0 = 0x1
        MEMDMA_STAT_CH2_B0_OFFSET = 0
        MEMDMA_STAT_CH2_B0_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_DELAY_CH2
        MEMDMA_DELAY_CH2 = 0x1a9
        MEMDMA_DELAY_CH2_MEMDMA_DELAY = 0x3
        MEMDMA_DELAY_CH2_MEMDMA_DELAY_OFFSET = 0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_RST_CH2
        MEMDMA_RST_CH2 = 0x1aa
        MEMDMA_RST_CH2_MEMDMA_RST = 0x1
        MEMDMA_RST_CH2_MEMDMA_RST_OFFSET = 0
        MEMDMA_RST_CH2_MEMDMA_RST_RESET = 0x0
        # Definitions for MEMDMA_AWGHSB::MEMDMA_HOVR_CH2
        MEMDMA_HOVR_CH2 = 0x1ab
        MEMDMA_HOVR_CH2_HARDWARE_OVERRIDE = 0x1
        MEMDMA_HOVR_CH2_HARDWARE_OVERRIDE_OFFSET = 0
        MEMDMA_HOVR_CH2_HARDWARE_OVERRIDE_RESET = 0x0
 
        #class AWGHSB : #SEQDMA
        # Definitions for SEQDMA_AWGHSB::SEQDMA_WIOL_CH1
        SEQDMA_WIOL_CH1 = 0x140
        SEQDMA_WIOL_CH1_WAVE_INDEX_OFF_L = 0xffff
        SEQDMA_WIOL_CH1_WAVE_INDEX_OFF_L_OFFSET = 0
        SEQDMA_WIOL_CH1_WAVE_INDEX_OFF_L_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_WIOH_IJDMA_CH1
        SEQDMA_WIOH_IJDMA_CH1 = 0x141
        SEQDMA_WIOH_IJDMA_CH1_WAVE_INDEX_OFF_H = 0x3000
        SEQDMA_WIOH_IJDMA_CH1_WAVE_INDEX_OFF_H_OFFSET = 12
        SEQDMA_WIOH_IJDMA_CH1_WAVE_INDEX_OFF_H_RESET = 0x0
        SEQDMA_WIOH_IJDMA_CH1_INIT_JUMP_DMA = 0x7ff
        SEQDMA_WIOH_IJDMA_CH1_INIT_JUMP_DMA_OFFSET = 0
        SEQDMA_WIOH_IJDMA_CH1_INIT_JUMP_DMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DUAL_OVER_CH1
        SEQDMA_DUAL_OVER_CH1 = 0x142
        SEQDMA_DUAL_OVER_CH1_DUAL_SELECTION = 0xc000
        SEQDMA_DUAL_OVER_CH1_DUAL_SELECTION_OFFSET = 14
        SEQDMA_DUAL_OVER_CH1_DUAL_SELECTION_RESET = 0x0
        SEQDMA_DUAL_OVER_CH1_OVER_FLAG = 0x1000
        SEQDMA_DUAL_OVER_CH1_OVER_FLAG_OFFSET = 12
        SEQDMA_DUAL_OVER_CH1_OVER_FLAG_RESET = 0x0
        SEQDMA_DUAL_OVER_CH1_OVER_JUMP_DMA = 0x7ff
        SEQDMA_DUAL_OVER_CH1_OVER_JUMP_DMA_OFFSET = 0
        SEQDMA_DUAL_OVER_CH1_OVER_JUMP_DMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_CPU_CH1
        SEQDMA_CPU_CH1 = 0x143
        SEQDMA_CPU_CH1_CPU_STOP = 0x8
        SEQDMA_CPU_CH1_CPU_STOP_OFFSET = 3
        SEQDMA_CPU_CH1_CPU_STOP_RESET = 0x0
        SEQDMA_CPU_CH1_CPU_NEXT = 0x4
        SEQDMA_CPU_CH1_CPU_NEXT_OFFSET = 2
        SEQDMA_CPU_CH1_CPU_NEXT_RESET = 0x0
        SEQDMA_CPU_CH1_CPU_ARM = 0x2
        SEQDMA_CPU_CH1_CPU_ARM_OFFSET = 1
        SEQDMA_CPU_CH1_CPU_ARM_RESET = 0x0
        SEQDMA_CPU_CH1_CPU_WRDMA = 0x1
        SEQDMA_CPU_CH1_CPU_WRDMA_OFFSET = 0
        SEQDMA_CPU_CH1_CPU_WRDMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_FLAG_DUAL_CH1
        SEQDMA_FLAG_DUAL_CH1 = 0x144
        SEQDMA_FLAG_DUAL_CH1_TRIG_SYNC = 0x1000
        SEQDMA_FLAG_DUAL_CH1_TRIG_SYNC_OFFSET = 12
        SEQDMA_FLAG_DUAL_CH1_FLAGDUAL_WE = 0x200
        SEQDMA_FLAG_DUAL_CH1_FLAGDUAL_WE_OFFSET = 9
        SEQDMA_FLAG_DUAL_CH1_FLAGDUAL_WE_RESET = 0x0
        SEQDMA_FLAG_DUAL_CH1_DUAL_LINK = 0x100
        SEQDMA_FLAG_DUAL_CH1_DUAL_LINK_OFFSET = 8
        SEQDMA_FLAG_DUAL_CH1_DUAL_LINK_RESET = 0x0
        SEQDMA_FLAG_DUAL_CH1_FLAGS = 0xff
        SEQDMA_FLAG_DUAL_CH1_FLAGS_OFFSET = 0
        SEQDMA_FLAG_DUAL_CH1_FLAGS_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_STATUS_CH1
        SEQDMA_STATUS_CH1 = 0x145
        SEQDMA_STATUS_CH1_ECFF = 0x8000
        SEQDMA_STATUS_CH1_ECFF_OFFSET = 15
        SEQDMA_STATUS_CH1_ECFF_RESET = 0x0
        SEQDMA_STATUS_CH1_M2DFHF = 0x4000
        SEQDMA_STATUS_CH1_M2DFHF_OFFSET = 14
        SEQDMA_STATUS_CH1_M2DFHF_RESET = 0x1
        SEQDMA_STATUS_CH1_M2DFE = 0x2000
        SEQDMA_STATUS_CH1_M2DFE_OFFSET = 13
        SEQDMA_STATUS_CH1_M2DFE_RESET = 0x1
        SEQDMA_STATUS_CH1_WORDS = 0x1fe0
        SEQDMA_STATUS_CH1_WORDS_OFFSET = 5
        SEQDMA_STATUS_CH1_WORDS_RESET = 0x0
        SEQDMA_STATUS_CH1_SEQSTATE = 0x1f
        SEQDMA_STATUS_CH1_SEQSTATE_OFFSET = 0
        SEQDMA_STATUS_CH1_SEQSTATE_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_CURDMA_CH1
        SEQDMA_CURDMA_CH1 = 0x146
        SEQDMA_CURDMA_CH1_CUR_DMA = 0x7ff
        SEQDMA_CURDMA_CH1_CUR_DMA_OFFSET = 0
        SEQDMA_CURDMA_CH1_CUR_DMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA1_CH1
        SEQDMA_DMA1_CH1 = 0x147
        SEQDMA_DMA1_CH1_WAVE_ADDR_OFFSET_M = 0xffff
        SEQDMA_DMA1_CH1_WAVE_ADDR_OFFSET_M_OFFSET = 0
        SEQDMA_DMA1_CH1_WAVE_ADDR_OFFSET_M_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA2_CH1
        SEQDMA_DMA2_CH1 = 0x148
        SEQDMA_DMA2_CH1_WAVE_LEN_L = 0xffff
        SEQDMA_DMA2_CH1_WAVE_LEN_L_OFFSET = 0
        SEQDMA_DMA2_CH1_WAVE_LEN_L_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA3_CH1
        SEQDMA_DMA3_CH1 = 0x149
        SEQDMA_DMA3_CH1_STOP_OFFSET_L = 0xffff
        SEQDMA_DMA3_CH1_STOP_OFFSET_L_OFFSET = 0
        SEQDMA_DMA3_CH1_STOP_OFFSET_L_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA4_CH1
        SEQDMA_DMA4_CH1 = 0x14a
        SEQDMA_DMA4_CH1_WAVE_ADDR_OFFSET_H = 0xc000
        SEQDMA_DMA4_CH1_WAVE_ADDR_OFFSET_H_OFFSET = 14
        SEQDMA_DMA4_CH1_WAVE_ADDR_OFFSET_H_RESET = 0x0
        SEQDMA_DMA4_CH1_WAVE_LEN_H = 0x3000
        SEQDMA_DMA4_CH1_WAVE_LEN_H_OFFSET = 12
        SEQDMA_DMA4_CH1_WAVE_LEN_H_RESET = 0x0
        SEQDMA_DMA4_CH1_STOP_OFFSET_H = 0xc00
        SEQDMA_DMA4_CH1_STOP_OFFSET_H_OFFSET = 10
        SEQDMA_DMA4_CH1_STOP_OFFSET_H_RESET = 0x0
        SEQDMA_DMA4_CH1_WAVE_REPEAT = 0x3ff
        SEQDMA_DMA4_CH1_WAVE_REPEAT_OFFSET = 0
        SEQDMA_DMA4_CH1_WAVE_REPEAT_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA5_CH1
        SEQDMA_DMA5_CH1 = 0x14b
        SEQDMA_DMA5_CH1_SET_FLAG = 0xff00
        SEQDMA_DMA5_CH1_SET_FLAG_OFFSET = 8
        SEQDMA_DMA5_CH1_SET_FLAG_RESET = 0x0
        SEQDMA_DMA5_CH1_RST_FLAG = 0xff
        SEQDMA_DMA5_CH1_RST_FLAG_OFFSET = 0
        SEQDMA_DMA5_CH1_RST_FLAG_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA6_CH1
        SEQDMA_DMA6_CH1 = 0x14c
        SEQDMA_DMA6_CH1_MARKER_OFFSET_L = 0xffff
        SEQDMA_DMA6_CH1_MARKER_OFFSET_L_OFFSET = 0
        SEQDMA_DMA6_CH1_MARKER_OFFSET_L_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA7_CH1
        SEQDMA_DMA7_CH1 = 0x14d
        SEQDMA_DMA7_CH1_MARKER_OFFSET_H = 0xc000
        SEQDMA_DMA7_CH1_MARKER_OFFSET_H_OFFSET = 14
        SEQDMA_DMA7_CH1_MARKER_OFFSET_H_RESET = 0x0
        SEQDMA_DMA7_CH1_MARKER_FLAG = 0x2000
        SEQDMA_DMA7_CH1_MARKER_FLAG_OFFSET = 13
        SEQDMA_DMA7_CH1_MARKER_FLAG_RESET = 0x0
        SEQDMA_DMA7_CH1_MARKER_SS = 0x1000
        SEQDMA_DMA7_CH1_MARKER_SS_OFFSET = 12
        SEQDMA_DMA7_CH1_MARKER_SS_RESET = 0x0
        SEQDMA_DMA7_CH1_FRAME_FLAG = 0x800
        SEQDMA_DMA7_CH1_FRAME_FLAG_OFFSET = 11
        SEQDMA_DMA7_CH1_FRAME_FLAG_RESET = 0x0
        SEQDMA_DMA7_CH1_STOP_FLAG = 0x400
        SEQDMA_DMA7_CH1_STOP_FLAG_OFFSET = 10
        SEQDMA_DMA7_CH1_STOP_FLAG_RESET = 0x0
        SEQDMA_DMA7_CH1_RST_OFFSET = 0x200
        SEQDMA_DMA7_CH1_RST_OFFSET_OFFSET = 9
        SEQDMA_DMA7_CH1_RST_OFFSET_RESET = 0x0
        SEQDMA_DMA7_CH1_NEXT_IMMEDIATE = 0x100
        SEQDMA_DMA7_CH1_NEXT_IMMEDIATE_OFFSET = 8
        SEQDMA_DMA7_CH1_NEXT_IMMEDIATE_RESET = 0x0
        SEQDMA_DMA7_CH1_CAD_OVER_DIS = 0x2
        SEQDMA_DMA7_CH1_CAD_OVER_DIS_OFFSET = 1
        SEQDMA_DMA7_CH1_CAD_OVER_DIS_RESET = 0x0
        SEQDMA_DMA7_CH1_NEXT_ENABLE = 0x1
        SEQDMA_DMA7_CH1_NEXT_ENABLE_OFFSET = 0
        SEQDMA_DMA7_CH1_NEXT_ENABLE_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA8_CH1
        SEQDMA_DMA8_CH1 = 0x14e
        SEQDMA_DMA8_CH1_JUMP_DMA = 0x7ff
        SEQDMA_DMA8_CH1_JUMP_DMA_OFFSET = 0
        SEQDMA_DMA8_CH1_JUMP_DMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA9_CH1
        SEQDMA_DMA9_CH1 = 0x14f
        SEQDMA_DMA9_CH1_WAVE_ADDR_OFFSET_L = 0xf000
        SEQDMA_DMA9_CH1_WAVE_ADDR_OFFSET_L_OFFSET = 12
        SEQDMA_DMA9_CH1_WAVE_ADDR_OFFSET_L_RESET = 0x0
        SEQDMA_DMA9_CH1_LOOP_COUNT = 0x3ff
        SEQDMA_DMA9_CH1_LOOP_COUNT_OFFSET = 0
        SEQDMA_DMA9_CH1_LOOP_COUNT_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_SYNSEL1_CH1
        SEQDMA_SYNSEL1_CH1 = 0x150
        SEQDMA_SYNSEL1_CH1_SYN_SEL_ARM = 0x7
        SEQDMA_SYNSEL1_CH1_SYN_SEL_ARM_OFFSET = 0
        SEQDMA_SYNSEL1_CH1_SYN_SEL_ARM_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_SYNSEL2_CH1
        SEQDMA_SYNSEL2_CH1 = 0x151
        SEQDMA_SYNSEL2_CH1_SYN_SEL_NEXT = 0x70
        SEQDMA_SYNSEL2_CH1_SYN_SEL_NEXT_OFFSET = 4
        SEQDMA_SYNSEL2_CH1_SYN_SEL_NEXT_RESET = 0x0
        SEQDMA_SYNSEL2_CH1_SYN_SEL_STOP = 0x7
        SEQDMA_SYNSEL2_CH1_SYN_SEL_STOP_OFFSET = 0
        SEQDMA_SYNSEL2_CH1_SYN_SEL_STOP_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_SYNEN_CH1
        SEQDMA_SYNEN_CH1 = 0x152
        SEQDMA_SYNEN_CH1_SYNENA_NEXT = 0x20
        SEQDMA_SYNEN_CH1_SYNENA_NEXT_OFFSET = 5
        SEQDMA_SYNEN_CH1_SYNENA_NEXT_RESET = 0x0
        SEQDMA_SYNEN_CH1_SLAVE_NEXT = 0x10
        SEQDMA_SYNEN_CH1_SLAVE_NEXT_OFFSET = 4
        SEQDMA_SYNEN_CH1_SLAVE_NEXT_RESET = 0x0
        SEQDMA_SYNEN_CH1_SYNENA_ARM = 0x8
        SEQDMA_SYNEN_CH1_SYNENA_ARM_OFFSET = 3
        SEQDMA_SYNEN_CH1_SYNENA_ARM_RESET = 0x0
        SEQDMA_SYNEN_CH1_SYNENA_STOP = 0x4
        SEQDMA_SYNEN_CH1_SYNENA_STOP_OFFSET = 2
        SEQDMA_SYNEN_CH1_SYNENA_STOP_RESET = 0x0
        SEQDMA_SYNEN_CH1_SLAVE_ARM = 0x2
        SEQDMA_SYNEN_CH1_SLAVE_ARM_OFFSET = 1
        SEQDMA_SYNEN_CH1_SLAVE_ARM_RESET = 0x0
        SEQDMA_SYNEN_CH1_SLAVE_STOP = 0x1
        SEQDMA_SYNEN_CH1_SLAVE_STOP_OFFSET = 0
        SEQDMA_SYNEN_CH1_SLAVE_STOP_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_RST_CH1
        SEQDMA_RST_CH1 = 0x153
        SEQDMA_RST_CH1_RST = 0x1
        SEQDMA_RST_CH1_RST_OFFSET = 0
        SEQDMA_RST_CH1_RST_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_MODE_MARK_CH1
        SEQDMA_MODE_MARK_CH1 = 0x154
        SEQDMA_MODE_MARK_CH1_SEQ_MODE = 0x8000
        SEQDMA_MODE_MARK_CH1_SEQ_MODE_OFFSET = 15
        SEQDMA_MODE_MARK_CH1_SEQ_MODE_RESET = 0x0
        SEQDMA_MODE_MARK_CH1_MARKER_SYN = 0xff
        SEQDMA_MODE_MARK_CH1_MARKER_SYN_OFFSET = 0
        SEQDMA_MODE_MARK_CH1_MARKER_SYN_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_AWG1_CH1
        SEQDMA_AWG1_CH1 = 0x155
        SEQDMA_AWG1_CH1_AWG_WAVE_LEN_H = 0xf000
        SEQDMA_AWG1_CH1_AWG_WAVE_LEN_H_OFFSET = 12
        SEQDMA_AWG1_CH1_AWG_WAVE_LEN_H_RESET = 0x0
        SEQDMA_AWG1_CH1_AWG_WAVE_LEN_L = 0x300
        SEQDMA_AWG1_CH1_AWG_WAVE_LEN_L_OFFSET = 8
        SEQDMA_AWG1_CH1_AWG_WAVE_LEN_L_RESET = 0x0
        SEQDMA_AWG1_CH1_MARKER_OFFSET_H2 = 0xf0
        SEQDMA_AWG1_CH1_MARKER_OFFSET_H2_OFFSET = 4
        SEQDMA_AWG1_CH1_MARKER_OFFSET_H2_RESET = 0x0
        SEQDMA_AWG1_CH1_MARKER_OFFSET_L2 = 0x3
        SEQDMA_AWG1_CH1_MARKER_OFFSET_L2_OFFSET = 0
        SEQDMA_AWG1_CH1_MARKER_OFFSET_L2_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_AWG2_CH1
        SEQDMA_AWG2_CH1 = 0x156
        SEQDMA_AWG2_CH1_AWG_WAVE_ADDR_OFFSET_L = 0x3
        SEQDMA_AWG2_CH1_AWG_WAVE_ADDR_OFFSET_L_OFFSET = 0
        SEQDMA_AWG2_CH1_AWG_WAVE_ADDR_OFFSET_L_RESET = 0x0
 
        #class AWGHSB : #SEQDMA
        # Definitions for SEQDMA_AWGHSB::SEQDMA_WIOL_CH2
        SEQDMA_WIOL_CH2 = 0x1c0
        SEQDMA_WIOL_CH2_WAVE_INDEX_OFF_L = 0xffff
        SEQDMA_WIOL_CH2_WAVE_INDEX_OFF_L_OFFSET = 0
        SEQDMA_WIOL_CH2_WAVE_INDEX_OFF_L_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_WIOH_IJDMA_CH2
        SEQDMA_WIOH_IJDMA_CH2 = 0x1c1
        SEQDMA_WIOH_IJDMA_CH2_WAVE_INDEX_OFF_H = 0x3000
        SEQDMA_WIOH_IJDMA_CH2_WAVE_INDEX_OFF_H_OFFSET = 12
        SEQDMA_WIOH_IJDMA_CH2_WAVE_INDEX_OFF_H_RESET = 0x0
        SEQDMA_WIOH_IJDMA_CH2_INIT_JUMP_DMA = 0x7ff
        SEQDMA_WIOH_IJDMA_CH2_INIT_JUMP_DMA_OFFSET = 0
        SEQDMA_WIOH_IJDMA_CH2_INIT_JUMP_DMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DUAL_OVER_CH2
        SEQDMA_DUAL_OVER_CH2 = 0x1c2
        SEQDMA_DUAL_OVER_CH2_DUAL_SELECTION = 0xc000
        SEQDMA_DUAL_OVER_CH2_DUAL_SELECTION_OFFSET = 14
        SEQDMA_DUAL_OVER_CH2_DUAL_SELECTION_RESET = 0x0
        SEQDMA_DUAL_OVER_CH2_OVER_FLAG = 0x1000
        SEQDMA_DUAL_OVER_CH2_OVER_FLAG_OFFSET = 12
        SEQDMA_DUAL_OVER_CH2_OVER_FLAG_RESET = 0x0
        SEQDMA_DUAL_OVER_CH2_OVER_JUMP_DMA = 0x7ff
        SEQDMA_DUAL_OVER_CH2_OVER_JUMP_DMA_OFFSET = 0
        SEQDMA_DUAL_OVER_CH2_OVER_JUMP_DMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_CPU_CH2
        SEQDMA_CPU_CH2 = 0x1c3
        SEQDMA_CPU_CH2_CPU_STOP = 0x8
        SEQDMA_CPU_CH2_CPU_STOP_OFFSET = 3
        SEQDMA_CPU_CH2_CPU_STOP_RESET = 0x0
        SEQDMA_CPU_CH2_CPU_NEXT = 0x4
        SEQDMA_CPU_CH2_CPU_NEXT_OFFSET = 2
        SEQDMA_CPU_CH2_CPU_NEXT_RESET = 0x0
        SEQDMA_CPU_CH2_CPU_ARM = 0x2
        SEQDMA_CPU_CH2_CPU_ARM_OFFSET = 1
        SEQDMA_CPU_CH2_CPU_ARM_RESET = 0x0
        SEQDMA_CPU_CH2_CPU_WRDMA = 0x1
        SEQDMA_CPU_CH2_CPU_WRDMA_OFFSET = 0
        SEQDMA_CPU_CH2_CPU_WRDMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_FLAG_DUAL_CH2
        SEQDMA_FLAG_DUAL_CH2 = 0x1c4
        SEQDMA_FLAG_DUAL_CH2_TRIG_SYNC = 0x1000
        SEQDMA_FLAG_DUAL_CH2_TRIG_SYNC_OFFSET = 12
        SEQDMA_FLAG_DUAL_CH2_FLAGDUAL_WE = 0x200
        SEQDMA_FLAG_DUAL_CH2_FLAGDUAL_WE_OFFSET = 9
        SEQDMA_FLAG_DUAL_CH2_FLAGDUAL_WE_RESET = 0x0
        SEQDMA_FLAG_DUAL_CH2_DUAL_LINK = 0x100
        SEQDMA_FLAG_DUAL_CH2_DUAL_LINK_OFFSET = 8
        SEQDMA_FLAG_DUAL_CH2_DUAL_LINK_RESET = 0x0
        SEQDMA_FLAG_DUAL_CH2_FLAGS = 0xff
        SEQDMA_FLAG_DUAL_CH2_FLAGS_OFFSET = 0
        SEQDMA_FLAG_DUAL_CH2_FLAGS_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_STATUS_CH2
        SEQDMA_STATUS_CH2 = 0x1c5
        SEQDMA_STATUS_CH2_ECFF = 0x8000
        SEQDMA_STATUS_CH2_ECFF_OFFSET = 15
        SEQDMA_STATUS_CH2_ECFF_RESET = 0x0
        SEQDMA_STATUS_CH2_M2DFHF = 0x4000
        SEQDMA_STATUS_CH2_M2DFHF_OFFSET = 14
        SEQDMA_STATUS_CH2_M2DFHF_RESET = 0x1
        SEQDMA_STATUS_CH2_M2DFE = 0x2000
        SEQDMA_STATUS_CH2_M2DFE_OFFSET = 13
        SEQDMA_STATUS_CH2_M2DFE_RESET = 0x1
        SEQDMA_STATUS_CH2_WORDS = 0x1fe0
        SEQDMA_STATUS_CH2_WORDS_OFFSET = 5
        SEQDMA_STATUS_CH2_WORDS_RESET = 0x0
        SEQDMA_STATUS_CH2_SEQSTATE = 0x1f
        SEQDMA_STATUS_CH2_SEQSTATE_OFFSET = 0
        SEQDMA_STATUS_CH2_SEQSTATE_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_CURDMA_CH2
        SEQDMA_CURDMA_CH2 = 0x1c6
        SEQDMA_CURDMA_CH2_CUR_DMA = 0x7ff
        SEQDMA_CURDMA_CH2_CUR_DMA_OFFSET = 0
        SEQDMA_CURDMA_CH2_CUR_DMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA1_CH2
        SEQDMA_DMA1_CH2 = 0x1c7
        SEQDMA_DMA1_CH2_WAVE_ADDR_OFFSET_M = 0xffff
        SEQDMA_DMA1_CH2_WAVE_ADDR_OFFSET_M_OFFSET = 0
        SEQDMA_DMA1_CH2_WAVE_ADDR_OFFSET_M_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA2_CH2
        SEQDMA_DMA2_CH2 = 0x1c8
        SEQDMA_DMA2_CH2_WAVE_LEN_L = 0xffff
        SEQDMA_DMA2_CH2_WAVE_LEN_L_OFFSET = 0
        SEQDMA_DMA2_CH2_WAVE_LEN_L_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA3_CH2
        SEQDMA_DMA3_CH2 = 0x1c9
        SEQDMA_DMA3_CH2_STOP_OFFSET_L = 0xffff
        SEQDMA_DMA3_CH2_STOP_OFFSET_L_OFFSET = 0
        SEQDMA_DMA3_CH2_STOP_OFFSET_L_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA4_CH2
        SEQDMA_DMA4_CH2 = 0x1ca
        SEQDMA_DMA4_CH2_WAVE_ADDR_OFFSET_H = 0xc000
        SEQDMA_DMA4_CH2_WAVE_ADDR_OFFSET_H_OFFSET = 14
        SEQDMA_DMA4_CH2_WAVE_ADDR_OFFSET_H_RESET = 0x0
        SEQDMA_DMA4_CH2_WAVE_LEN_H = 0x3000
        SEQDMA_DMA4_CH2_WAVE_LEN_H_OFFSET = 12
        SEQDMA_DMA4_CH2_WAVE_LEN_H_RESET = 0x0
        SEQDMA_DMA4_CH2_STOP_OFFSET_H = 0xc00
        SEQDMA_DMA4_CH2_STOP_OFFSET_H_OFFSET = 10
        SEQDMA_DMA4_CH2_STOP_OFFSET_H_RESET = 0x0
        SEQDMA_DMA4_CH2_WAVE_REPEAT = 0x3ff
        SEQDMA_DMA4_CH2_WAVE_REPEAT_OFFSET = 0
        SEQDMA_DMA4_CH2_WAVE_REPEAT_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA5_CH2
        SEQDMA_DMA5_CH2 = 0x1cb
        SEQDMA_DMA5_CH2_SET_FLAG = 0xff00
        SEQDMA_DMA5_CH2_SET_FLAG_OFFSET = 8
        SEQDMA_DMA5_CH2_SET_FLAG_RESET = 0x0
        SEQDMA_DMA5_CH2_RST_FLAG = 0xff
        SEQDMA_DMA5_CH2_RST_FLAG_OFFSET = 0
        SEQDMA_DMA5_CH2_RST_FLAG_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA6_CH2
        SEQDMA_DMA6_CH2 = 0x1cc
        SEQDMA_DMA6_CH2_MARKER_OFFSET_L = 0xffff
        SEQDMA_DMA6_CH2_MARKER_OFFSET_L_OFFSET = 0
        SEQDMA_DMA6_CH2_MARKER_OFFSET_L_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA7_CH2
        SEQDMA_DMA7_CH2 = 0x1cd
        SEQDMA_DMA7_CH2_MARKER_OFFSET_H = 0xc000
        SEQDMA_DMA7_CH2_MARKER_OFFSET_H_OFFSET = 14
        SEQDMA_DMA7_CH2_MARKER_OFFSET_H_RESET = 0x0
        SEQDMA_DMA7_CH2_MARKER_FLAG = 0x2000
        SEQDMA_DMA7_CH2_MARKER_FLAG_OFFSET = 13
        SEQDMA_DMA7_CH2_MARKER_FLAG_RESET = 0x0
        SEQDMA_DMA7_CH2_MARKER_SS = 0x1000
        SEQDMA_DMA7_CH2_MARKER_SS_OFFSET = 12
        SEQDMA_DMA7_CH2_MARKER_SS_RESET = 0x0
        SEQDMA_DMA7_CH2_FRAME_FLAG = 0x800
        SEQDMA_DMA7_CH2_FRAME_FLAG_OFFSET = 11
        SEQDMA_DMA7_CH2_FRAME_FLAG_RESET = 0x0
        SEQDMA_DMA7_CH2_STOP_FLAG = 0x400
        SEQDMA_DMA7_CH2_STOP_FLAG_OFFSET = 10
        SEQDMA_DMA7_CH2_STOP_FLAG_RESET = 0x0
        SEQDMA_DMA7_CH2_RST_OFFSET = 0x200
        SEQDMA_DMA7_CH2_RST_OFFSET_OFFSET = 9
        SEQDMA_DMA7_CH2_RST_OFFSET_RESET = 0x0
        SEQDMA_DMA7_CH2_NEXT_IMMEDIATE = 0x100
        SEQDMA_DMA7_CH2_NEXT_IMMEDIATE_OFFSET = 8
        SEQDMA_DMA7_CH2_NEXT_IMMEDIATE_RESET = 0x0
        SEQDMA_DMA7_CH2_CAD_OVER_DIS = 0x2
        SEQDMA_DMA7_CH2_CAD_OVER_DIS_OFFSET = 1
        SEQDMA_DMA7_CH2_CAD_OVER_DIS_RESET = 0x0
        SEQDMA_DMA7_CH2_NEXT_ENABLE = 0x1
        SEQDMA_DMA7_CH2_NEXT_ENABLE_OFFSET = 0
        SEQDMA_DMA7_CH2_NEXT_ENABLE_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA8_CH2
        SEQDMA_DMA8_CH2 = 0x1ce
        SEQDMA_DMA8_CH2_JUMP_DMA = 0x7ff
        SEQDMA_DMA8_CH2_JUMP_DMA_OFFSET = 0
        SEQDMA_DMA8_CH2_JUMP_DMA_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_DMA9_CH2
        SEQDMA_DMA9_CH2 = 0x1cf
        SEQDMA_DMA9_CH2_WAVE_ADDR_OFFSET_L = 0xf000
        SEQDMA_DMA9_CH2_WAVE_ADDR_OFFSET_L_OFFSET = 12
        SEQDMA_DMA9_CH2_WAVE_ADDR_OFFSET_L_RESET = 0x0
        SEQDMA_DMA9_CH2_LOOP_COUNT = 0x3ff
        SEQDMA_DMA9_CH2_LOOP_COUNT_OFFSET = 0
        SEQDMA_DMA9_CH2_LOOP_COUNT_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_SYNSEL1_CH2
        SEQDMA_SYNSEL1_CH2 = 0x1d0
        SEQDMA_SYNSEL1_CH2_SYN_SEL_ARM = 0x7
        SEQDMA_SYNSEL1_CH2_SYN_SEL_ARM_OFFSET = 0
        SEQDMA_SYNSEL1_CH2_SYN_SEL_ARM_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_SYNSEL2_CH2
        SEQDMA_SYNSEL2_CH2 = 0x1d1
        SEQDMA_SYNSEL2_CH2_SYN_SEL_NEXT = 0x70
        SEQDMA_SYNSEL2_CH2_SYN_SEL_NEXT_OFFSET = 4
        SEQDMA_SYNSEL2_CH2_SYN_SEL_NEXT_RESET = 0x0
        SEQDMA_SYNSEL2_CH2_SYN_SEL_STOP = 0x7
        SEQDMA_SYNSEL2_CH2_SYN_SEL_STOP_OFFSET = 0
        SEQDMA_SYNSEL2_CH2_SYN_SEL_STOP_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_SYNEN_CH2
        SEQDMA_SYNEN_CH2 = 0x1d2
        SEQDMA_SYNEN_CH2_SYNENA_NEXT = 0x20
        SEQDMA_SYNEN_CH2_SYNENA_NEXT_OFFSET = 5
        SEQDMA_SYNEN_CH2_SYNENA_NEXT_RESET = 0x0
        SEQDMA_SYNEN_CH2_SLAVE_NEXT = 0x10
        SEQDMA_SYNEN_CH2_SLAVE_NEXT_OFFSET = 4
        SEQDMA_SYNEN_CH2_SLAVE_NEXT_RESET = 0x0
        SEQDMA_SYNEN_CH2_SYNENA_ARM = 0x8
        SEQDMA_SYNEN_CH2_SYNENA_ARM_OFFSET = 3
        SEQDMA_SYNEN_CH2_SYNENA_ARM_RESET = 0x0
        SEQDMA_SYNEN_CH2_SYNENA_STOP = 0x4
        SEQDMA_SYNEN_CH2_SYNENA_STOP_OFFSET = 2
        SEQDMA_SYNEN_CH2_SYNENA_STOP_RESET = 0x0
        SEQDMA_SYNEN_CH2_SLAVE_ARM = 0x2
        SEQDMA_SYNEN_CH2_SLAVE_ARM_OFFSET = 1
        SEQDMA_SYNEN_CH2_SLAVE_ARM_RESET = 0x0
        SEQDMA_SYNEN_CH2_SLAVE_STOP = 0x1
        SEQDMA_SYNEN_CH2_SLAVE_STOP_OFFSET = 0
        SEQDMA_SYNEN_CH2_SLAVE_STOP_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_RST_CH2
        SEQDMA_RST_CH2 = 0x1d3
        SEQDMA_RST_CH2_RST = 0x1
        SEQDMA_RST_CH2_RST_OFFSET = 0
        SEQDMA_RST_CH2_RST_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_MODE_MARK_CH2
        SEQDMA_MODE_MARK_CH2 = 0x1d4
        SEQDMA_MODE_MARK_CH2_SEQ_MODE = 0x8000
        SEQDMA_MODE_MARK_CH2_SEQ_MODE_OFFSET = 15
        SEQDMA_MODE_MARK_CH2_SEQ_MODE_RESET = 0x0
        SEQDMA_MODE_MARK_CH2_MARKER_SYN = 0xff
        SEQDMA_MODE_MARK_CH2_MARKER_SYN_OFFSET = 0
        SEQDMA_MODE_MARK_CH2_MARKER_SYN_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_AWG1_CH2
        SEQDMA_AWG1_CH2 = 0x1d5
        SEQDMA_AWG1_CH2_AWG_WAVE_LEN_H = 0xf000
        SEQDMA_AWG1_CH2_AWG_WAVE_LEN_H_OFFSET = 12
        SEQDMA_AWG1_CH2_AWG_WAVE_LEN_H_RESET = 0x0
        SEQDMA_AWG1_CH2_AWG_WAVE_LEN_L = 0x300
        SEQDMA_AWG1_CH2_AWG_WAVE_LEN_L_OFFSET = 8
        SEQDMA_AWG1_CH2_AWG_WAVE_LEN_L_RESET = 0x0
        SEQDMA_AWG1_CH2_MARKER_OFFSET_H2 = 0xf0
        SEQDMA_AWG1_CH2_MARKER_OFFSET_H2_OFFSET = 4
        SEQDMA_AWG1_CH2_MARKER_OFFSET_H2_RESET = 0x0
        SEQDMA_AWG1_CH2_MARKER_OFFSET_L2 = 0x3
        SEQDMA_AWG1_CH2_MARKER_OFFSET_L2_OFFSET = 0
        SEQDMA_AWG1_CH2_MARKER_OFFSET_L2_RESET = 0x0
        # Definitions for SEQDMA_AWGHSB::SEQDMA_AWG2_CH2
        SEQDMA_AWG2_CH2 = 0x1d6
        SEQDMA_AWG2_CH2_AWG_WAVE_ADDR_OFFSET_L = 0x3
        SEQDMA_AWG2_CH2_AWG_WAVE_ADDR_OFFSET_L_OFFSET = 0
        SEQDMA_AWG2_CH2_AWG_WAVE_ADDR_OFFSET_L_RESET = 0x0
 
        #class AWGHSB : #DSPDAT
        # Definitions for DSPDAT_AWGHSB::DSPDAT_TEST_CH1
        DSPDAT_TEST_CH1 = 0x160
        DSPDAT_TEST_CH1_DAT = 0xffff
        DSPDAT_TEST_CH1_DAT_OFFSET = 0
        DSPDAT_TEST_CH1_DAT_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_STAT_CH1
        DSPDAT_STAT_CH1 = 0x161
        DSPDAT_STAT_CH1_DSP_STATE = 0xf0
        DSPDAT_STAT_CH1_DSP_STATE_OFFSET = 4
        DSPDAT_STAT_CH1_DSP_STATE_RESET = 0x0
        DSPDAT_STAT_CH1_INT_MUXSEL = 0x4
        DSPDAT_STAT_CH1_INT_MUXSEL_OFFSET = 2
        DSPDAT_STAT_CH1_INT_MUXSEL_RESET = 0x0
        DSPDAT_STAT_CH1_NORMAL_RUN = 0x2
        DSPDAT_STAT_CH1_NORMAL_RUN_OFFSET = 1
        DSPDAT_STAT_CH1_NORMAL_RUN_RESET = 0x0
        DSPDAT_STAT_CH1_SSRUN = 0x1
        DSPDAT_STAT_CH1_SSRUN_OFFSET = 0
        DSPDAT_STAT_CH1_SSRUN_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_CPU_CH1
        DSPDAT_CPU_CH1 = 0x162
        DSPDAT_CPU_CH1_CPU_TRIG = 0x1
        DSPDAT_CPU_CH1_CPU_TRIG_OFFSET = 0
        DSPDAT_CPU_CH1_CPU_TRIG_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_SYNC_CH1
        DSPDAT_SYNC_CH1 = 0x163
        DSPDAT_SYNC_CH1_SYNC_EN_TRIG = 0x200
        DSPDAT_SYNC_CH1_SYNC_EN_TRIG_OFFSET = 9
        DSPDAT_SYNC_CH1_SYNC_EN_TRIG_RESET = 0x0
        DSPDAT_SYNC_CH1_SLAVE_TRIG = 0x100
        DSPDAT_SYNC_CH1_SLAVE_TRIG_OFFSET = 8
        DSPDAT_SYNC_CH1_SLAVE_TRIG_RESET = 0x0
        DSPDAT_SYNC_CH1_SYN_SEL_TRIG = 0x7
        DSPDAT_SYNC_CH1_SYN_SEL_TRIG_OFFSET = 0
        DSPDAT_SYNC_CH1_SYN_SEL_TRIG_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDL_CH1
        DSPDAT_TWRDL_CH1 = 0x164
        DSPDAT_TWRDL_CH1_TUNING_WORD1 = 0xffff
        DSPDAT_TWRDL_CH1_TUNING_WORD1_OFFSET = 0
        DSPDAT_TWRDL_CH1_TUNING_WORD1_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDM_CH1
        DSPDAT_TWRDM_CH1 = 0x165
        DSPDAT_TWRDM_CH1_TUNING_WORD2 = 0xffff
        DSPDAT_TWRDM_CH1_TUNING_WORD2_OFFSET = 0
        DSPDAT_TWRDM_CH1_TUNING_WORD2_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDH_CH1
        DSPDAT_TWRDH_CH1 = 0x166
        DSPDAT_TWRDH_CH1_TUNING_WORD3 = 0xffff
        DSPDAT_TWRDH_CH1_TUNING_WORD3_OFFSET = 0
        DSPDAT_TWRDH_CH1_TUNING_WORD3_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_MISC_CH1
        DSPDAT_MISC_CH1 = 0x167
        DSPDAT_MISC_CH1_SS = 0x80
        DSPDAT_MISC_CH1_SS_OFFSET = 7
        DSPDAT_MISC_CH1_TEST_IDLE = 0x20
        DSPDAT_MISC_CH1_TEST_IDLE_OFFSET = 5
        DSPDAT_MISC_CH1_COMPLEX = 0x2
        DSPDAT_MISC_CH1_COMPLEX_OFFSET = 1
        # Definitions for DSPDAT_AWGHSB::DSPDAT_PCD_CH1
        DSPDAT_PCD_CH1 = 0x168
        DSPDAT_PCD_CH1_PCD = 0xffff
        DSPDAT_PCD_CH1_PCD_OFFSET = 0
        DSPDAT_PCD_CH1_PCD_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_INTERP_CH1
        DSPDAT_INTERP_CH1 = 0x169
        DSPDAT_INTERP_CH1_DAT = 0x3
        DSPDAT_INTERP_CH1_DAT_OFFSET = 0
        DSPDAT_INTERP_CH1_DAT_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_DELAY_CH1
        DSPDAT_DELAY_CH1 = 0x16a
        DSPDAT_DELAY_CH1_MARKER_DELAY = 0xff00
        DSPDAT_DELAY_CH1_MARKER_DELAY_OFFSET = 8
        DSPDAT_DELAY_CH1_MARKER_DELAY_RESET = 0x19
        DSPDAT_DELAY_CH1_OOR_ERR = 0x80
        DSPDAT_DELAY_CH1_OOR_ERR_OFFSET = 7
        DSPDAT_DELAY_CH1_OOR_ERR_RESET = 0x0
        DSPDAT_DELAY_CH1_FINE_DELAY_SELECT = 0x3
        DSPDAT_DELAY_CH1_FINE_DELAY_SELECT_OFFSET = 0
        DSPDAT_DELAY_CH1_FINE_DELAY_SELECT_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_SCALE_CH1
        DSPDAT_SCALE_CH1 = 0x16b
        DSPDAT_SCALE_CH1_DAT = 0xffff
        DSPDAT_SCALE_CH1_DAT_OFFSET = 0
        DSPDAT_SCALE_CH1_DAT_RESET = 0x7fff
        # Definitions for DSPDAT_AWGHSB::DSPDAT_MODSIGN_CH1
        DSPDAT_MODSIGN_CH1 = 0x16c
        DSPDAT_MODSIGN_CH1_MODULATOR_SIGN = 0x1
        DSPDAT_MODSIGN_CH1_MODULATOR_SIGN_OFFSET = 0
        DSPDAT_MODSIGN_CH1_MODULATOR_SIGN_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_DDSRST_CH1
        DSPDAT_DDSRST_CH1 = 0x16d
        DSPDAT_DDSRST_CH1_DUAL_DDSRST_WE = 0x200
        DSPDAT_DDSRST_CH1_DUAL_DDSRST_WE_OFFSET = 9
        DSPDAT_DDSRST_CH1_DUAL_DDSRST = 0x100
        DSPDAT_DDSRST_CH1_DUAL_DDSRST_OFFSET = 8
        DSPDAT_DDSRST_CH1_DUAL_DDSRST_RESET = 0x0
        DSPDAT_DDSRST_CH1_LOCAL_DDSRST = 0x1
        DSPDAT_DDSRST_CH1_LOCAL_DDSRST_OFFSET = 0
        DSPDAT_DDSRST_CH1_LOCAL_DDSRST_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_DSPCNT1_CH1
        DSPDAT_DSPCNT1_CH1 = 0x16e
        DSPDAT_DSPCNT1_CH1_DSPCNT_L = 0xffff
        DSPDAT_DSPCNT1_CH1_DSPCNT_L_OFFSET = 0
        DSPDAT_DSPCNT1_CH1_DSPCNT_L_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_DSPCNT2_CH1
        DSPDAT_DSPCNT2_CH1 = 0x16f
        DSPDAT_DSPCNT2_CH1_MODE_WE = 0x8000
        DSPDAT_DSPCNT2_CH1_MODE_WE_OFFSET = 15
        DSPDAT_DSPCNT2_CH1_ENA = 0x4000
        DSPDAT_DSPCNT2_CH1_ENA_OFFSET = 14
        DSPDAT_DSPCNT2_CH1_ENA_RESET = 0x0
        DSPDAT_DSPCNT2_CH1_DUAL = 0x2000
        DSPDAT_DSPCNT2_CH1_DUAL_OFFSET = 13
        DSPDAT_DSPCNT2_CH1_DUAL_RESET = 0x0
        DSPDAT_DSPCNT2_CH1_DSPCNTH_WE = 0x1000
        DSPDAT_DSPCNT2_CH1_DSPCNTH_WE_OFFSET = 12
        DSPDAT_DSPCNT2_CH1_DSPCNTH = 0xfff
        DSPDAT_DSPCNT2_CH1_DSPCNTH_OFFSET = 0
        DSPDAT_DSPCNT2_CH1_DSPCNTH_RESET = 0x0
 
        #class AWGHSB : #DSPDAT
        # Definitions for DSPDAT_AWGHSB::DSPDAT_TEST_CH2
        DSPDAT_TEST_CH2 = 0x1e0
        DSPDAT_TEST_CH2_DAT = 0xffff
        DSPDAT_TEST_CH2_DAT_OFFSET = 0
        DSPDAT_TEST_CH2_DAT_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_STAT_CH2
        DSPDAT_STAT_CH2 = 0x1e1
        DSPDAT_STAT_CH2_DSP_STATE = 0xf0
        DSPDAT_STAT_CH2_DSP_STATE_OFFSET = 4
        DSPDAT_STAT_CH2_DSP_STATE_RESET = 0x0
        DSPDAT_STAT_CH2_INT_MUXSEL = 0x4
        DSPDAT_STAT_CH2_INT_MUXSEL_OFFSET = 2
        DSPDAT_STAT_CH2_INT_MUXSEL_RESET = 0x0
        DSPDAT_STAT_CH2_NORMAL_RUN = 0x2
        DSPDAT_STAT_CH2_NORMAL_RUN_OFFSET = 1
        DSPDAT_STAT_CH2_NORMAL_RUN_RESET = 0x0
        DSPDAT_STAT_CH2_SSRUN = 0x1
        DSPDAT_STAT_CH2_SSRUN_OFFSET = 0
        DSPDAT_STAT_CH2_SSRUN_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_CPU_CH2
        DSPDAT_CPU_CH2 = 0x1e2
        DSPDAT_CPU_CH2_CPU_TRIG = 0x1
        DSPDAT_CPU_CH2_CPU_TRIG_OFFSET = 0
        DSPDAT_CPU_CH2_CPU_TRIG_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_SYNC_CH2
        DSPDAT_SYNC_CH2 = 0x1e3
        DSPDAT_SYNC_CH2_SYNC_EN_TRIG = 0x200
        DSPDAT_SYNC_CH2_SYNC_EN_TRIG_OFFSET = 9
        DSPDAT_SYNC_CH2_SYNC_EN_TRIG_RESET = 0x0
        DSPDAT_SYNC_CH2_SLAVE_TRIG = 0x100
        DSPDAT_SYNC_CH2_SLAVE_TRIG_OFFSET = 8
        DSPDAT_SYNC_CH2_SLAVE_TRIG_RESET = 0x0
        DSPDAT_SYNC_CH2_SYN_SEL_TRIG = 0x7
        DSPDAT_SYNC_CH2_SYN_SEL_TRIG_OFFSET = 0
        DSPDAT_SYNC_CH2_SYN_SEL_TRIG_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDL_CH2
        DSPDAT_TWRDL_CH2 = 0x1e4
        DSPDAT_TWRDL_CH2_TUNING_WORD1 = 0xffff
        DSPDAT_TWRDL_CH2_TUNING_WORD1_OFFSET = 0
        DSPDAT_TWRDL_CH2_TUNING_WORD1_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDM_CH2
        DSPDAT_TWRDM_CH2 = 0x1e5
        DSPDAT_TWRDM_CH2_TUNING_WORD2 = 0xffff
        DSPDAT_TWRDM_CH2_TUNING_WORD2_OFFSET = 0
        DSPDAT_TWRDM_CH2_TUNING_WORD2_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDH_CH2
        DSPDAT_TWRDH_CH2 = 0x1e6
        DSPDAT_TWRDH_CH2_TUNING_WORD3 = 0xffff
        DSPDAT_TWRDH_CH2_TUNING_WORD3_OFFSET = 0
        DSPDAT_TWRDH_CH2_TUNING_WORD3_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_MISC_CH2
        DSPDAT_MISC_CH2 = 0x1e7
        DSPDAT_MISC_CH2_SS = 0x80
        DSPDAT_MISC_CH2_SS_OFFSET = 7
        DSPDAT_MISC_CH2_TEST_IDLE = 0x20
        DSPDAT_MISC_CH2_TEST_IDLE_OFFSET = 5
        DSPDAT_MISC_CH2_COMPLEX = 0x2
        DSPDAT_MISC_CH2_COMPLEX_OFFSET = 1
        # Definitions for DSPDAT_AWGHSB::DSPDAT_PCD_CH2
        DSPDAT_PCD_CH2 = 0x1e8
        DSPDAT_PCD_CH2_PCD = 0xffff
        DSPDAT_PCD_CH2_PCD_OFFSET = 0
        DSPDAT_PCD_CH2_PCD_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_INTERP_CH2
        DSPDAT_INTERP_CH2 = 0x1e9
        DSPDAT_INTERP_CH2_DAT = 0x3
        DSPDAT_INTERP_CH2_DAT_OFFSET = 0
        DSPDAT_INTERP_CH2_DAT_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_DELAY_CH2
        DSPDAT_DELAY_CH2 = 0x1ea
        DSPDAT_DELAY_CH2_MARKER_DELAY = 0xff00
        DSPDAT_DELAY_CH2_MARKER_DELAY_OFFSET = 8
        DSPDAT_DELAY_CH2_MARKER_DELAY_RESET = 0x19
        DSPDAT_DELAY_CH2_OOR_ERR = 0x80
        DSPDAT_DELAY_CH2_OOR_ERR_OFFSET = 7
        DSPDAT_DELAY_CH2_OOR_ERR_RESET = 0x0
        DSPDAT_DELAY_CH2_FINE_DELAY_SELECT = 0x3
        DSPDAT_DELAY_CH2_FINE_DELAY_SELECT_OFFSET = 0
        DSPDAT_DELAY_CH2_FINE_DELAY_SELECT_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_SCALE_CH2
        DSPDAT_SCALE_CH2 = 0x1eb
        DSPDAT_SCALE_CH2_DAT = 0xffff
        DSPDAT_SCALE_CH2_DAT_OFFSET = 0
        DSPDAT_SCALE_CH2_DAT_RESET = 0x7fff
        # Definitions for DSPDAT_AWGHSB::DSPDAT_MODSIGN_CH2
        DSPDAT_MODSIGN_CH2 = 0x1ec
        DSPDAT_MODSIGN_CH2_MODULATOR_SIGN = 0x1
        DSPDAT_MODSIGN_CH2_MODULATOR_SIGN_OFFSET = 0
        DSPDAT_MODSIGN_CH2_MODULATOR_SIGN_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_DDSRST_CH2
        DSPDAT_DDSRST_CH2 = 0x1ed
        DSPDAT_DDSRST_CH2_DUAL_DDSRST_WE = 0x200
        DSPDAT_DDSRST_CH2_DUAL_DDSRST_WE_OFFSET = 9
        DSPDAT_DDSRST_CH2_DUAL_DDSRST = 0x100
        DSPDAT_DDSRST_CH2_DUAL_DDSRST_OFFSET = 8
        DSPDAT_DDSRST_CH2_DUAL_DDSRST_RESET = 0x0
        DSPDAT_DDSRST_CH2_LOCAL_DDSRST = 0x1
        DSPDAT_DDSRST_CH2_LOCAL_DDSRST_OFFSET = 0
        DSPDAT_DDSRST_CH2_LOCAL_DDSRST_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_DSPCNT1_CH2
        DSPDAT_DSPCNT1_CH2 = 0x1ee
        DSPDAT_DSPCNT1_CH2_DSPCNT_L = 0xffff
        DSPDAT_DSPCNT1_CH2_DSPCNT_L_OFFSET = 0
        DSPDAT_DSPCNT1_CH2_DSPCNT_L_RESET = 0x0
        # Definitions for DSPDAT_AWGHSB::DSPDAT_DSPCNT2_CH2
        DSPDAT_DSPCNT2_CH2 = 0x1ef
        DSPDAT_DSPCNT2_CH2_MODE_WE = 0x8000
        DSPDAT_DSPCNT2_CH2_MODE_WE_OFFSET = 15
        DSPDAT_DSPCNT2_CH2_ENA = 0x4000
        DSPDAT_DSPCNT2_CH2_ENA_OFFSET = 14
        DSPDAT_DSPCNT2_CH2_ENA_RESET = 0x0
        DSPDAT_DSPCNT2_CH2_DUAL = 0x2000
        DSPDAT_DSPCNT2_CH2_DUAL_OFFSET = 13
        DSPDAT_DSPCNT2_CH2_DUAL_RESET = 0x0
        DSPDAT_DSPCNT2_CH2_DSPCNTH_WE = 0x1000
        DSPDAT_DSPCNT2_CH2_DSPCNTH_WE_OFFSET = 12
        DSPDAT_DSPCNT2_CH2_DSPCNTH = 0xfff
        DSPDAT_DSPCNT2_CH2_DSPCNTH_OFFSET = 0
        DSPDAT_DSPCNT2_CH2_DSPCNTH_RESET = 0x0
