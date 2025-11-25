class SEG0 :
    class CPID : #CPI_Seg0_Page01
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
        SEG0_STATL_POA_STATUS = 0xff0000
        SEG0_STATL_POA_STATUS_OFFSET = 16
        SEG0_STATL_POA_STATUS_RESET = 0x40
        SEG0_STATL_PTP_STATUS = 0xff00
        SEG0_STATL_PTP_STATUS_OFFSET = 8
        SEG0_STATL_PTP_STATUS_RESET = 0x40
        SEG0_STATL_WCHDOG = 0x4
        SEG0_STATL_WCHDOG_OFFSET = 2
        SEG0_STATL_TIMEOUT_STATUS = 0x2
        SEG0_STATL_TIMEOUT_STATUS_OFFSET = 1
        SEG0_STATL_TIMEOUT_STATUS_RESET = 0x0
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
        CKR_RST_SDR_RST = 0x4
        CKR_RST_SDR_RST_OFFSET = 2
        CKR_RST_SDR_RST_RESET = 0x0
        CKR_RST_LCL_RST = 0x2
        CKR_RST_LCL_RST_OFFSET = 1
        CKR_RST_LCL_RST_RESET = 0x0
        CKR_RST_GLBL_RST = 0x1
        CKR_RST_GLBL_RST_OFFSET = 0
        CKR_RST_GLBL_RST_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::VTP
        VTP = 0x1c
        VTP_SEL_WE = 0x8
        VTP_SEL_WE_OFFSET = 3
        VTP_SEL_WE_RESET = 0x0
        VTP_SEL = 0x4
        VTP_SEL_OFFSET = 2
        VTP_SEL_RESET = 0x0
        VTP_SET_WE = 0x2
        VTP_SET_WE_OFFSET = 1
        VTP_SET_WE_RESET = 0x0
        VTP_SET = 0x1
        VTP_SET_OFFSET = 0
        VTP_SET_RESET = 0x0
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
        # Definitions for CPI_Seg0_Page01::MSI_ADDR
        MSI_ADDR = 0x150
        MSI_ADDR_ADDR = 0xffffffff
        MSI_ADDR_ADDR_OFFSET = 0
        MSI_ADDR_ADDR_RESET = 0x0
        # Definitions for CPI_Seg0_Page01::MSI_DATA
        MSI_DATA = 0x154
        MSI_DATA_DATA = 0xffffffff
        MSI_DATA_DATA_OFFSET = 0
        MSI_DATA_DATA_RESET = 0x0
 
        #class CPID : #CPI_Itr_Control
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
 
        #class CPID : #CPI_Seg0_Event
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
 
        #class CPID : #CPI_Seg0_Debug
        # Definitions for CPI_Seg0_Debug::PTP_LOG_CSR
        PTP_LOG_CSR = 0x300
        PTP_LOG_CSR_BAR_MSK_WE = 0x80000000
        PTP_LOG_CSR_BAR_MSK_WE_OFFSET = 31
        PTP_LOG_CSR_BAR_MSK_WE_RESET = 0x0
        PTP_LOG_CSR_BAR_MSK = 0x6000000
        PTP_LOG_CSR_BAR_MSK_OFFSET = 25
        PTP_LOG_CSR_BAR_MSK_RESET = 0x3
        PTP_LOG_CSR_BAR_CMP_WE = 0x1000000
        PTP_LOG_CSR_BAR_CMP_WE_OFFSET = 24
        PTP_LOG_CSR_BAR_CMP_WE_RESET = 0x0
        PTP_LOG_CSR_BAR_CMP = 0xc0000
        PTP_LOG_CSR_BAR_CMP_OFFSET = 18
        PTP_LOG_CSR_BAR_CMP_RESET = 0x3
        PTP_LOG_CSR_SIZE_WE = 0x20000
        PTP_LOG_CSR_SIZE_WE_OFFSET = 17
        PTP_LOG_CSR_SIZE_WE_RESET = 0x0
        PTP_LOG_CSR_SIZE = 0x1fe0
        PTP_LOG_CSR_SIZE_OFFSET = 5
        PTP_LOG_CSR_SIZE_RESET = 0x0
        PTP_LOG_CSR_TRIG_WE = 0x10
        PTP_LOG_CSR_TRIG_WE_OFFSET = 4
        PTP_LOG_CSR_TRIG_WE_RESET = 0x0
        PTP_LOG_CSR_GBL = 0x8
        PTP_LOG_CSR_GBL_OFFSET = 3
        PTP_LOG_CSR_GBL_RESET = 0x0
        PTP_LOG_CSR_SEL = 0x4
        PTP_LOG_CSR_SEL_OFFSET = 2
        PTP_LOG_CSR_SEL_RESET = 0x0
        PTP_LOG_CSR_EN_WE = 0x2
        PTP_LOG_CSR_EN_WE_OFFSET = 1
        PTP_LOG_CSR_EN_WE_RESET = 0x0
        PTP_LOG_CSR_EN = 0x1
        PTP_LOG_CSR_EN_OFFSET = 0
        PTP_LOG_CSR_EN_RESET = 0x1
        # Definitions for CPI_Seg0_Debug::PTP_LOG_FILT
        PTP_LOG_FILT = 0x304
        PTP_LOG_FILT_BAR_WE = 0x8000
        PTP_LOG_FILT_BAR_WE_OFFSET = 15
        PTP_LOG_FILT_BAR_WE_RESET = 0x0
        PTP_LOG_FILT_BAR = 0x600
        PTP_LOG_FILT_BAR_OFFSET = 9
        PTP_LOG_FILT_BAR_RESET = 0x0
        PTP_LOG_FILT_TYPE_EN_WE = 0x100
        PTP_LOG_FILT_TYPE_EN_WE_OFFSET = 8
        PTP_LOG_FILT_TYPE_EN_WE_RESET = 0x0
        PTP_LOG_FILT_MW32_EN = 0x8
        PTP_LOG_FILT_MW32_EN_OFFSET = 3
        PTP_LOG_FILT_MW32_EN_RESET = 0x0
        PTP_LOG_FILT_MR32_EN = 0x4
        PTP_LOG_FILT_MR32_EN_OFFSET = 2
        PTP_LOG_FILT_MR32_EN_RESET = 0x0
        PTP_LOG_FILT_EN_WE = 0x2
        PTP_LOG_FILT_EN_WE_OFFSET = 1
        PTP_LOG_FILT_EN_WE_RESET = 0x0
        PTP_LOG_FILT_EN = 0x1
        PTP_LOG_FILT_EN_OFFSET = 0
        PTP_LOG_FILT_EN_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_CMP0
        PTP_LOG_CMP0 = 0x308
        PTP_LOG_CMP0_TPD0_CMP = 0xffffffff
        PTP_LOG_CMP0_TPD0_CMP_OFFSET = 0
        PTP_LOG_CMP0_TPD0_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_CMP1
        PTP_LOG_CMP1 = 0x30c
        PTP_LOG_CMP1_CMD0_CMP = 0xf
        PTP_LOG_CMP1_CMD0_CMP_OFFSET = 0
        PTP_LOG_CMP1_CMD0_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_CMP2
        PTP_LOG_CMP2 = 0x310
        PTP_LOG_CMP2_TPD1_CMP = 0xffffffff
        PTP_LOG_CMP2_TPD1_CMP_OFFSET = 0
        PTP_LOG_CMP2_TPD1_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_CMP3
        PTP_LOG_CMP3 = 0x314
        PTP_LOG_CMP3_CMD1_CMP = 0xf
        PTP_LOG_CMP3_CMD1_CMP_OFFSET = 0
        PTP_LOG_CMP3_CMD1_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_MSK0
        PTP_LOG_MSK0 = 0x318
        PTP_LOG_MSK0_TPD0_MSK = 0xffffffff
        PTP_LOG_MSK0_TPD0_MSK_OFFSET = 0
        PTP_LOG_MSK0_TPD0_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_MSK1
        PTP_LOG_MSK1 = 0x31c
        PTP_LOG_MSK1_CMD0_MSK = 0xf
        PTP_LOG_MSK1_CMD0_MSK_OFFSET = 0
        PTP_LOG_MSK1_CMD0_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_MSK2
        PTP_LOG_MSK2 = 0x320
        PTP_LOG_MSK2_TPD1_MSK = 0xffffffff
        PTP_LOG_MSK2_TPD1_MSK_OFFSET = 0
        PTP_LOG_MSK2_TPD1_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_MSK3
        PTP_LOG_MSK3 = 0x324
        PTP_LOG_MSK3_CMD1_MSK = 0xf
        PTP_LOG_MSK3_CMD1_MSK_OFFSET = 0
        PTP_LOG_MSK3_CMD1_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_PTR
        PTP_LOG_PTR = 0x328
        PTP_LOG_PTR_WADR_WE = 0x80000000
        PTP_LOG_PTR_WADR_WE_OFFSET = 31
        PTP_LOG_PTR_WADR = 0x1ff0000
        PTP_LOG_PTR_WADR_OFFSET = 16
        PTP_LOG_PTR_WADR_RESET = 0x0
        PTP_LOG_PTR_RADR_WE = 0x8000
        PTP_LOG_PTR_RADR_WE_OFFSET = 15
        PTP_LOG_PTR_RADR = 0x3ff
        PTP_LOG_PTR_RADR_OFFSET = 0
        PTP_LOG_PTR_RADR_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_LOG_RDAT
        PTP_LOG_RDAT = 0x330
        PTP_LOG_RDAT_DAT = 0xffffffff
        PTP_LOG_RDAT_DAT_OFFSET = 0
        PTP_LOG_RDAT_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::PTP_ERR
        PTP_ERR = 0x334
        PTP_ERR_DISC = 0x4
        PTP_ERR_DISC_OFFSET = 2
        PTP_ERR_DISC_RESET = 0x0
        PTP_ERR_BE = 0x2
        PTP_ERR_BE_OFFSET = 1
        PTP_ERR_BE_RESET = 0x0
        PTP_ERR_PCI = 0x1
        PTP_ERR_PCI_OFFSET = 0
        PTP_ERR_PCI_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_CSR
        POA_LOG_CSR = 0x338
        POA_LOG_CSR_BAR_MSK_WE = 0x80000000
        POA_LOG_CSR_BAR_MSK_WE_OFFSET = 31
        POA_LOG_CSR_BAR_MSK_WE_RESET = 0x0
        POA_LOG_CSR_BAR_MASK = 0x6000000
        POA_LOG_CSR_BAR_MASK_OFFSET = 25
        POA_LOG_CSR_BAR_MASK_RESET = 0x3
        POA_LOG_CSR_BAR_CMP_WE = 0x1000000
        POA_LOG_CSR_BAR_CMP_WE_OFFSET = 24
        POA_LOG_CSR_BAR_CMP_WE_RESET = 0x0
        POA_LOG_CSR_BAR_CMP = 0xc0000
        POA_LOG_CSR_BAR_CMP_OFFSET = 18
        POA_LOG_CSR_BAR_CMP_RESET = 0x3
        POA_LOG_CSR_SIZE_WE = 0x20000
        POA_LOG_CSR_SIZE_WE_OFFSET = 17
        POA_LOG_CSR_SIZE_WE_RESET = 0x0
        POA_LOG_CSR_SIZE = 0x1fe0
        POA_LOG_CSR_SIZE_OFFSET = 5
        POA_LOG_CSR_SIZE_RESET = 0x0
        POA_LOG_CSR_TRIG_WE = 0x10
        POA_LOG_CSR_TRIG_WE_OFFSET = 4
        POA_LOG_CSR_TRIG_WE_RESET = 0x0
        POA_LOG_CSR_GBL = 0x8
        POA_LOG_CSR_GBL_OFFSET = 3
        POA_LOG_CSR_GBL_RESET = 0x0
        POA_LOG_CSR_SEL = 0x4
        POA_LOG_CSR_SEL_OFFSET = 2
        POA_LOG_CSR_SEL_RESET = 0x0
        POA_LOG_CSR_EN_WE = 0x2
        POA_LOG_CSR_EN_WE_OFFSET = 1
        POA_LOG_CSR_EN_WE_RESET = 0x0
        POA_LOG_CSR_EN = 0x1
        POA_LOG_CSR_EN_OFFSET = 0
        POA_LOG_CSR_EN_RESET = 0x1
        # Definitions for CPI_Seg0_Debug::POA_LOG_FILT
        POA_LOG_FILT = 0x33c
        POA_LOG_FILT_BAR_WE = 0x8000
        POA_LOG_FILT_BAR_WE_OFFSET = 15
        POA_LOG_FILT_BAR_WE_RESET = 0x0
        POA_LOG_FILT_BAR = 0x600
        POA_LOG_FILT_BAR_OFFSET = 9
        POA_LOG_FILT_BAR_RESET = 0x0
        POA_LOG_FILT_TYPE_EN_WE = 0x100
        POA_LOG_FILT_TYPE_EN_WE_OFFSET = 8
        POA_LOG_FILT_TYPE_EN_WE_RESET = 0x0
        POA_LOG_FILT_MW32_EN = 0x8
        POA_LOG_FILT_MW32_EN_OFFSET = 3
        POA_LOG_FILT_MW32_EN_RESET = 0x0
        POA_LOG_FILT_MR32_EN = 0x4
        POA_LOG_FILT_MR32_EN_OFFSET = 2
        POA_LOG_FILT_MR32_EN_RESET = 0x0
        POA_LOG_FILT_CAP_EN_WE = 0x2
        POA_LOG_FILT_CAP_EN_WE_OFFSET = 1
        POA_LOG_FILT_CAP_EN_WE_RESET = 0x0
        POA_LOG_FILT_CAP_EN = 0x1
        POA_LOG_FILT_CAP_EN_OFFSET = 0
        POA_LOG_FILT_CAP_EN_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_CMP0
        POA_LOG_CMP0 = 0x340
        POA_LOG_CMP0_TPD0_CMP = 0xffffffff
        POA_LOG_CMP0_TPD0_CMP_OFFSET = 0
        POA_LOG_CMP0_TPD0_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_CMP1
        POA_LOG_CMP1 = 0x344
        POA_LOG_CMP1_CMD0_CMP = 0xf
        POA_LOG_CMP1_CMD0_CMP_OFFSET = 0
        POA_LOG_CMP1_CMD0_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_CMP2
        POA_LOG_CMP2 = 0x348
        POA_LOG_CMP2_TPD1_CMP = 0xffffffff
        POA_LOG_CMP2_TPD1_CMP_OFFSET = 0
        POA_LOG_CMP2_TPD1_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_CMP3
        POA_LOG_CMP3 = 0x34c
        POA_LOG_CMP3_CMD1_CMP = 0xf
        POA_LOG_CMP3_CMD1_CMP_OFFSET = 0
        POA_LOG_CMP3_CMD1_CMP_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_MSK0
        POA_LOG_MSK0 = 0x350
        POA_LOG_MSK0_TPD0_MSK = 0xffffffff
        POA_LOG_MSK0_TPD0_MSK_OFFSET = 0
        POA_LOG_MSK0_TPD0_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_MSK1
        POA_LOG_MSK1 = 0x354
        POA_LOG_MSK1_CMD0_MSK = 0xf
        POA_LOG_MSK1_CMD0_MSK_OFFSET = 0
        POA_LOG_MSK1_CMD0_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_MSK2
        POA_LOG_MSK2 = 0x358
        POA_LOG_MSK2_TPD1_MSK = 0xffffffff
        POA_LOG_MSK2_TPD1_MSK_OFFSET = 0
        POA_LOG_MSK2_TPD1_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_MSK3
        POA_LOG_MSK3 = 0x35c
        POA_LOG_MSK3_CMD1_MSK = 0xf
        POA_LOG_MSK3_CMD1_MSK_OFFSET = 0
        POA_LOG_MSK3_CMD1_MSK_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_PTR
        POA_LOG_PTR = 0x364
        POA_LOG_PTR_WADR_WE = 0x80000000
        POA_LOG_PTR_WADR_WE_OFFSET = 31
        POA_LOG_PTR_WADR = 0x1ff0000
        POA_LOG_PTR_WADR_OFFSET = 16
        POA_LOG_PTR_WADR_RESET = 0x0
        POA_LOG_PTR_RADR_WE = 0x8000
        POA_LOG_PTR_RADR_WE_OFFSET = 15
        POA_LOG_PTR_RADR = 0x3ff
        POA_LOG_PTR_RADR_OFFSET = 0
        POA_LOG_PTR_RADR_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_LOG_RDAT
        POA_LOG_RDAT = 0x360
        POA_LOG_RDAT_DATA = 0xffffffff
        POA_LOG_RDAT_DATA_OFFSET = 0
        POA_LOG_RDAT_DATA_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_ERR_ADR
        POA_ERR_ADR = 0x368
        POA_ERR_ADR_ADR = 0xffffffff
        POA_ERR_ADR_ADR_OFFSET = 0
        POA_ERR_ADR_ADR_RESET = 0x0
        # Definitions for CPI_Seg0_Debug::POA_ERR
        POA_ERR = 0x36c
        POA_ERR_LEN = 0x10
        POA_ERR_LEN_OFFSET = 4
        POA_ERR_LEN_RESET = 0x0
        POA_ERR_END = 0x8
        POA_ERR_END_OFFSET = 3
        POA_ERR_END_RESET = 0x0
        POA_ERR_ABRT = 0x4
        POA_ERR_ABRT_OFFSET = 2
        POA_ERR_ABRT_RESET = 0x0
        POA_ERR_ARB = 0x2
        POA_ERR_ARB_OFFSET = 1
        POA_ERR_ARB_RESET = 0x0
        POA_ERR_CMD = 0x1
        POA_ERR_CMD_OFFSET = 0
        POA_ERR_CMD_RESET = 0x0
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
        SEG0STATS_MAXIOCTR_SGS_INFWRDCTR = 0x3ff
        SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_OFFSET = 0
        SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_RESET = 0x0
 
        #class CPID : #CPI_Seg0_Pg4_to_SegIF_pg0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::TAGDELAY_S1
        TAGDELAY_S1 = 0x404
        TAGDELAY_S1_RO_DAT = 0xffffffff
        TAGDELAY_S1_RO_DAT_OFFSET = 0
        TAGDELAY_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SEG_STATL_S1
        SEG_STATL_S1 = 0x408
        SEG_STATL_S1_RO_DAT = 0xffffffff
        SEG_STATL_S1_RO_DAT_OFFSET = 0
        SEG_STATL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SEG_STATU_S1
        SEG_STATU_S1 = 0x40c
        SEG_STATU_S1_RO_DAT = 0xffffffff
        SEG_STATU_S1_RO_DAT_OFFSET = 0
        SEG_STATU_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::CMDQ_CTL_S1
        CMDQ_CTL_S1 = 0x410
        CMDQ_CTL_S1_RO_DAT = 0xffffffff
        CMDQ_CTL_S1_RO_DAT_OFFSET = 0
        CMDQ_CTL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::CMDQ_STAT_S1
        CMDQ_STAT_S1 = 0x414
        CMDQ_STAT_S1_RO_DAT = 0xffffffff
        CMDQ_STAT_S1_RO_DAT_OFFSET = 0
        CMDQ_STAT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DMA_CSR_S1
        DMA_CSR_S1 = 0x420
        DMA_CSR_S1_RO_DAT = 0xffffffff
        DMA_CSR_S1_RO_DAT_OFFSET = 0
        DMA_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DMA_CPUL_S1
        DMA_CPUL_S1 = 0x424
        DMA_CPUL_S1_RO_DAT = 0xffffffff
        DMA_CPUL_S1_RO_DAT_OFFSET = 0
        DMA_CPUL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DMA_CPUU_S1
        DMA_CPUU_S1 = 0x428
        DMA_CPUU_S1_RO_DAT = 0xffffffff
        DMA_CPUU_S1_RO_DAT_OFFSET = 0
        DMA_CPUU_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_CTL_S1
        DSQ_CTL_S1 = 0x430
        DSQ_CTL_S1_RO_DAT = 0xffffffff
        DSQ_CTL_S1_RO_DAT_OFFSET = 0
        DSQ_CTL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_STAT_S1
        DSQ_STAT_S1 = 0x434
        DSQ_STAT_S1_RO_DAT = 0xffffffff
        DSQ_STAT_S1_RO_DAT_OFFSET = 0
        DSQ_STAT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_BASE_S1
        DSQ_BASE_S1 = 0x438
        DSQ_BASE_S1_RO_DAT = 0xffffffff
        DSQ_BASE_S1_RO_DAT_OFFSET = 0
        DSQ_BASE_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_MCTR_S1
        DSQ_MCTR_S1 = 0x43c
        DSQ_MCTR_S1_RO_DAT = 0xffffffff
        DSQ_MCTR_S1_RO_DAT_OFFSET = 0
        DSQ_MCTR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_MFIFO_P_S1
        DSQ_MFIFO_P_S1 = 0x444
        DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff
        DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0
        DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_MEM_P_S1
        DSQ_MEM_P_S1 = 0x44c
        DSQ_MEM_P_S1_RO_DAT = 0xffffffff
        DSQ_MEM_P_S1_RO_DAT_OFFSET = 0
        DSQ_MEM_P_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::STP_CSR_S1
        STP_CSR_S1 = 0x458
        STP_CSR_S1_RO_DAT = 0xffffffff
        STP_CSR_S1_RO_DAT_OFFSET = 0
        STP_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::STP_INSTR_P_S1
        STP_INSTR_P_S1 = 0x454
        STP_INSTR_P_S1_RO_DAT = 0xffffffff
        STP_INSTR_P_S1_RO_DAT_OFFSET = 0
        STP_INSTR_P_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::JTAG_CSR_S1
        JTAG_CSR_S1 = 0x460
        JTAG_CSR_S1_RO_DAT = 0xffffffff
        JTAG_CSR_S1_RO_DAT_OFFSET = 0
        JTAG_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::JTAG_WR_S1
        JTAG_WR_S1 = 0x464
        JTAG_WR_S1_RO_DAT = 0xffffffff
        JTAG_WR_S1_RO_DAT_OFFSET = 0
        JTAG_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::JTAG_RD0_S1
        JTAG_RD0_S1 = 0x468
        JTAG_RD0_S1_RO_DAT = 0xffffffff
        JTAG_RD0_S1_RO_DAT_OFFSET = 0
        JTAG_RD0_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::JTAG_RD1_S1
        JTAG_RD1_S1 = 0x46c
        JTAG_RD1_S1_RO_DAT = 0xffffffff
        JTAG_RD1_S1_RO_DAT_OFFSET = 0
        JTAG_RD1_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RA_CSR_S1
        RA_CSR_S1 = 0x490
        RA_CSR_S1_RO_DAT = 0xffffffff
        RA_CSR_S1_RO_DAT_OFFSET = 0
        RA_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RA_CPU_S1
        RA_CPU_S1 = 0x494
        RA_CPU_S1_RO_DAT = 0xffffffff
        RA_CPU_S1_RO_DAT_OFFSET = 0
        RA_CPU_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RA_DIA_S1
        RA_DIA_S1 = 0x498
        RA_DIA_S1_RO_DAT = 0xffffffff
        RA_DIA_S1_RO_DAT_OFFSET = 0
        RA_DIA_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RA_DATA_S1
        RA_DATA_S1 = 0x49c
        RA_DATA_S1_RO_DAT = 0xffffffff
        RA_DATA_S1_RO_DAT_OFFSET = 0
        RA_DATA_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::EVTRG_DLY_S1
        EVTRG_DLY_S1 = 0x4cc
        EVTRG_DLY_S1_RO_DAT = 0xffffffff
        EVTRG_DLY_S1_RO_DAT_OFFSET = 0
        EVTRG_DLY_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::EVDSQ_S1
        EVDSQ_S1 = 0x4d0
        EVDSQ_S1_RO_DAT = 0xffffffff
        EVDSQ_S1_RO_DAT_OFFSET = 0
        EVDSQ_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::EVMAP_S1
        EVMAP_S1 = 0x4d4
        EVMAP_S1_RO_DAT = 0xffffffff
        EVMAP_S1_RO_DAT_OFFSET = 0
        EVMAP_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::EVGEN_S1
        EVGEN_S1 = 0x4d8
        EVGEN_S1_RO_DAT = 0xffffffff
        EVGEN_S1_RO_DAT_OFFSET = 0
        EVGEN_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::MOON_CTL_S1
        MOON_CTL_S1 = 0x4dc
        MOON_CTL_S1_RO_DAT = 0xffffffff
        MOON_CTL_S1_RO_DAT_OFFSET = 0
        MOON_CTL_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_PM_S1
        PAT_ST_PM_S1 = 0x4e0
        PAT_ST_PM_S1_RO_DAT = 0xffffffff
        PAT_ST_PM_S1_RO_DAT_OFFSET = 0
        PAT_ST_PM_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_LAT_S1
        PAT_ST_LAT_S1 = 0x4e4
        PAT_ST_LAT_S1_RO_DAT = 0xffffffff
        PAT_ST_LAT_S1_RO_DAT_OFFSET = 0
        PAT_ST_LAT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_MCNT_S1
        PAT_ST_MCNT_S1 = 0x4e8
        PAT_ST_MCNT_S1_RO_DAT = 0xffffffff
        PAT_ST_MCNT_S1_RO_DAT_OFFSET = 0
        PAT_ST_MCNT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_CCNT_S1
        PAT_ST_CCNT_S1 = 0x4ec
        PAT_ST_CCNT_S1_RO_DAT = 0xffffffff
        PAT_ST_CCNT_S1_RO_DAT_OFFSET = 0
        PAT_ST_CCNT_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::MSYNC_DLY_S1
        MSYNC_DLY_S1 = 0x4f4
        MSYNC_DLY_S1_RO_DAT = 0xffffffff
        MSYNC_DLY_S1_RO_DAT_OFFSET = 0
        MSYNC_DLY_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_CSR_S1
        PAT_ST_CSR_S1 = 0x4f8
        PAT_ST_CSR_S1_RO_DAT = 0xffffffff
        PAT_ST_CSR_S1_RO_DAT_OFFSET = 0
        PAT_ST_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RESUME_CSR_S1
        RESUME_CSR_S1 = 0x4fc
        RESUME_CSR_S1_RO_DAT = 0xffffffff
        RESUME_CSR_S1_RO_DAT_OFFSET = 0
        RESUME_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::I2C_CSR_S1
        I2C_CSR_S1 = 0x470
        I2C_CSR_S1_RO_DAT = 0xffffffff
        I2C_CSR_S1_RO_DAT_OFFSET = 0
        I2C_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::I2C_WR_S1
        I2C_WR_S1 = 0x474
        I2C_WR_S1_RO_DAT = 0xffffffff
        I2C_WR_S1_RO_DAT_OFFSET = 0
        I2C_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::I2C_RD_S1
        I2C_RD_S1 = 0x478
        I2C_RD_S1_RO_DAT = 0xffffffff
        I2C_RD_S1_RO_DAT_OFFSET = 0
        I2C_RD_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::GPIO_S1
        GPIO_S1 = 0x47c
        GPIO_S1_RO_DAT = 0xffffffff
        GPIO_S1_RO_DAT_OFFSET = 0
        GPIO_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SPI_CSR_S1
        SPI_CSR_S1 = 0x480
        SPI_CSR_S1_RO_DAT = 0xffffffff
        SPI_CSR_S1_RO_DAT_OFFSET = 0
        SPI_CSR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SPI_WR_S1
        SPI_WR_S1 = 0x484
        SPI_WR_S1_RO_DAT = 0xffffffff
        SPI_WR_S1_RO_DAT_OFFSET = 0
        SPI_WR_S1_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SPI_RD_S1
        SPI_RD_S1 = 0x48c
        SPI_RD_S1_RO_DAT = 0xffffffff
        SPI_RD_S1_RO_DAT_OFFSET = 0
        SPI_RD_S1_RO_DAT_RESET = 0x0
 
        #class CPID : #CPI_Dbg_Segment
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
        SST_MAXIO_S1_INFCNT = 0x1ff
        SST_MAXIO_S1_INFCNT_OFFSET = 0
        SST_MAXIO_S1_INFCNT_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SST_MAXQ_S1
        SST_MAXQ_S1 = 0x744
        SST_MAXQ_S1_XCNT = 0x1ff00000
        SST_MAXQ_S1_XCNT_OFFSET = 20
        SST_MAXQ_S1_XCNT_RESET = 0x0
        SST_MAXQ_S1_HTIM = 0x7f000
        SST_MAXQ_S1_HTIM_OFFSET = 12
        SST_MAXQ_S1_HTIM_RESET = 0x0
        SST_MAXQ_S1_WCNT = 0x1ff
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
        # Definitions for CPI_Dbg_Segment::DBG_INT_S1
        DBG_INT_S1 = 0x778
        DBG_INT_S1_DATA = 0xffffffff
        DBG_INT_S1_DATA_OFFSET = 0
        DBG_INT_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_INT_P_S1
        DBG_INT_P_S1 = 0x77c
        DBG_INT_P_S1_ADR = 0x1ff
        DBG_INT_P_S1_ADR_OFFSET = 0
        DBG_INT_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_INF_S1
        DBG_INF_S1 = 0x780
        DBG_INF_S1_DATA = 0xffffffff
        DBG_INF_S1_DATA_OFFSET = 0
        DBG_INF_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_INF_P_S1
        DBG_INF_P_S1 = 0x784
        DBG_INF_P_S1_ADR = 0x1ff
        DBG_INF_P_S1_ADR_OFFSET = 0
        DBG_INF_P_S1_ADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_EXT_S1
        DBG_EXT_S1 = 0x788
        DBG_EXT_S1_DATA = 0xffffffff
        DBG_EXT_S1_DATA_OFFSET = 0
        DBG_EXT_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::DBG_EXT_P_S1
        DBG_EXT_P_S1 = 0x78c
        DBG_EXT_P_S1_ADR = 0x1ff
        DBG_EXT_P_S1_ADR_OFFSET = 0
        DBG_EXT_P_S1_ADR_RESET = 0x0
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
        # Definitions for CPI_Dbg_Segment::SLGE_MEM_S1
        SLGE_MEM_S1 = 0x7d0
        SLGE_MEM_S1_DATA = 0xffffffff
        SLGE_MEM_S1_DATA_OFFSET = 0
        SLGE_MEM_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLGE_MEM_P_S1
        SLGE_MEM_P_S1 = 0x7d4
        SLGE_MEM_P_S1_WADR_WE = 0x80000000
        SLGE_MEM_P_S1_WADR_WE_OFFSET = 31
        SLGE_MEM_P_S1_WADR_WE_RESET = 0x0
        SLGE_MEM_P_S1_WADR = 0x1ff0000
        SLGE_MEM_P_S1_WADR_OFFSET = 16
        SLGE_MEM_P_S1_WADR_RESET = 0x0
        SLGE_MEM_P_S1_RADR_WE = 0x8000
        SLGE_MEM_P_S1_RADR_WE_OFFSET = 15
        SLGE_MEM_P_S1_RADR_WE_RESET = 0x0
        SLGE_MEM_P_S1_RADR = 0x3ff
        SLGE_MEM_P_S1_RADR_OFFSET = 0
        SLGE_MEM_P_S1_RADR_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLGE_CSR_S1
        SLGE_CSR_S1 = 0x7d8
        SLGE_CSR_S1_TRG = 0x80000000
        SLGE_CSR_S1_TRG_OFFSET = 31
        SLGE_CSR_S1_TRG_RESET = 0x0
        SLGE_CSR_S1_TRGAD = 0x40000000
        SLGE_CSR_S1_TRGAD_OFFSET = 30
        SLGE_CSR_S1_TRGAD_RESET = 0x0
        SLGE_CSR_S1_TRGRD = 0x20000000
        SLGE_CSR_S1_TRGRD_OFFSET = 29
        SLGE_CSR_S1_TRGRD_RESET = 0x0
        SLGE_CSR_S1_TRGWR = 0x10000000
        SLGE_CSR_S1_TRGWR_OFFSET = 28
        SLGE_CSR_S1_TRGWR_RESET = 0x0
        SLGE_CSR_S1_TRG_EN_WE = 0x4000000
        SLGE_CSR_S1_TRG_EN_WE_OFFSET = 26
        SLGE_CSR_S1_TRG_EN_WE_RESET = 0x0
        SLGE_CSR_S1_RDT_EN = 0x2000000
        SLGE_CSR_S1_RDT_EN_OFFSET = 25
        SLGE_CSR_S1_RDT_EN_RESET = 0x0
        SLGE_CSR_S1_WRT_EN = 0x1000000
        SLGE_CSR_S1_WRT_EN_OFFSET = 24
        SLGE_CSR_S1_WRT_EN_RESET = 0x0
        SLGE_CSR_S1_HDRFLT_WE = 0x80000
        SLGE_CSR_S1_HDRFLT_WE_OFFSET = 19
        SLGE_CSR_S1_HDRFLT_WE_RESET = 0x0
        SLGE_CSR_S1_HDRFLT = 0x40000
        SLGE_CSR_S1_HDRFLT_OFFSET = 18
        SLGE_CSR_S1_HDRFLT_RESET = 0x0
        SLGE_CSR_S1_CP_SZ_WE = 0x20000
        SLGE_CSR_S1_CP_SZ_WE_OFFSET = 17
        SLGE_CSR_S1_CP_SZ_WE_RESET = 0x0
        SLGE_CSR_S1_CP_SZ = 0x3fe0
        SLGE_CSR_S1_CP_SZ_OFFSET = 5
        SLGE_CSR_S1_CP_SZ_RESET = 0x0
        SLGE_CSR_S1_TRIG_WE = 0x10
        SLGE_CSR_S1_TRIG_WE_OFFSET = 4
        SLGE_CSR_S1_TRIG_WE_RESET = 0x0
        SLGE_CSR_S1_GBL = 0x8
        SLGE_CSR_S1_GBL_OFFSET = 3
        SLGE_CSR_S1_GBL_RESET = 0x0
        SLGE_CSR_S1_SEL = 0x4
        SLGE_CSR_S1_SEL_OFFSET = 2
        SLGE_CSR_S1_SEL_RESET = 0x0
        SLGE_CSR_S1_EN_WE = 0x2
        SLGE_CSR_S1_EN_WE_OFFSET = 1
        SLGE_CSR_S1_EN_WE_RESET = 0x0
        SLGE_CSR_S1_EN = 0x1
        SLGE_CSR_S1_EN_OFFSET = 0
        SLGE_CSR_S1_EN_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLGE_HLDOFF_S1
        SLGE_HLDOFF_S1 = 0x7dc
        SLGE_HLDOFF_S1_TCNT = 0xffff0000
        SLGE_HLDOFF_S1_TCNT_OFFSET = 16
        SLGE_HLDOFF_S1_TCNT_RESET = 0x0
        SLGE_HLDOFF_S1_TVAL = 0xffff
        SLGE_HLDOFF_S1_TVAL_OFFSET = 0
        SLGE_HLDOFF_S1_TVAL_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLGE_TADR_S1
        SLGE_TADR_S1 = 0x7e0
        SLGE_TADR_S1_RSRC = 0xffe000
        SLGE_TADR_S1_RSRC_OFFSET = 13
        SLGE_TADR_S1_RSRC_RESET = 0x0
        SLGE_TADR_S1_FUNC = 0x1fff
        SLGE_TADR_S1_FUNC_OFFSET = 0
        SLGE_TADR_S1_FUNC_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLGE_AMSK_S1
        SLGE_AMSK_S1 = 0x7e4
        SLGE_AMSK_S1_RSRC = 0xffe000
        SLGE_AMSK_S1_RSRC_OFFSET = 13
        SLGE_AMSK_S1_RSRC_RESET = 0x0
        SLGE_AMSK_S1_FUNC = 0x1fff
        SLGE_AMSK_S1_FUNC_OFFSET = 0
        SLGE_AMSK_S1_FUNC_RESET = 0x1
        # Definitions for CPI_Dbg_Segment::SLGE_DTRG_S1
        SLGE_DTRG_S1 = 0x7e8
        SLGE_DTRG_S1_DATA = 0xffffffff
        SLGE_DTRG_S1_DATA_OFFSET = 0
        SLGE_DTRG_S1_DATA_RESET = 0x0
        # Definitions for CPI_Dbg_Segment::SLGE_DMSK_S1
        SLGE_DMSK_S1 = 0x7ec
        SLGE_DMSK_S1_MASK = 0xffffffff
        SLGE_DMSK_S1_MASK_OFFSET = 0
        SLGE_DMSK_S1_MASK_RESET = 0x0
 
        #class CPID : #CPI_Seg0_Pg8_to_SegIF_pg1
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::INST_CSR_S0
        INST_CSR_S0 = 0x800
        INST_CSR_S0_RO_DAT = 0xffffffff
        INST_CSR_S0_RO_DAT_OFFSET = 0
        INST_CSR_S0_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::CAL_CSR_S0
        CAL_CSR_S0 = 0x804
        CAL_CSR_S0_RO_DAT = 0xffffffff
        CAL_CSR_S0_RO_DAT_OFFSET = 0
        CAL_CSR_S0_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::CAL_TMR_S0
        CAL_TMR_S0 = 0x808
        CAL_TMR_S0_RO_DAT = 0xffffffff
        CAL_TMR_S0_RO_DAT_OFFSET = 0
        CAL_TMR_S0_RO_DAT_RESET = 0x1388
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::CAL_STAT_S0
        CAL_STAT_S0 = 0x80c
        CAL_STAT_S0_RO_DAT = 0xffffffff
        CAL_STAT_S0_RO_DAT_OFFSET = 0
        CAL_STAT_S0_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::CLK_DCSYNC_S0
        CLK_DCSYNC_S0 = 0x810
        CLK_DCSYNC_S0_RO_DAT = 0xffffffff
        CLK_DCSYNC_S0_RO_DAT_OFFSET = 0
        CLK_DCSYNC_S0_RO_DAT_RESET = 0x140
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::JTAG2_CSR_S0
        JTAG2_CSR_S0 = 0x860
        JTAG2_CSR_S0_RO_DAT = 0xffffffff
        JTAG2_CSR_S0_RO_DAT_OFFSET = 0
        JTAG2_CSR_S0_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::JTAG2_WR_S0
        JTAG2_WR_S0 = 0x864
        JTAG2_WR_S0_RO_DAT = 0xffffffff
        JTAG2_WR_S0_RO_DAT_OFFSET = 0
        JTAG2_WR_S0_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::JTAG2_RD0_S0
        JTAG2_RD0_S0 = 0x868
        JTAG2_RD0_S0_RO_DAT = 0xffffffff
        JTAG2_RD0_S0_RO_DAT_OFFSET = 0
        JTAG2_RD0_S0_RO_DAT_RESET = 0x0
        # Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::JTAG2_RD1_S0
        JTAG2_RD1_S0 = 0x86c
        JTAG2_RD1_S0_RO_DAT = 0xffffffff
        JTAG2_RD1_S0_RO_DAT_OFFSET = 0
        JTAG2_RD1_S0_RO_DAT_RESET = 0x0
 
        #class CPID : #CPI_Itr_Control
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
class SEG1 :
    class CPID : #CPI_SegIF_Page0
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
        SEG_STATL_CAL_BUSY = 0x100
        SEG_STATL_CAL_BUSY_OFFSET = 8
        SEG_STATL_CAL_BUSY_RESET = 0x0
        SEG_STATL_RA_ERR = 0x80
        SEG_STATL_RA_ERR_OFFSET = 7
        SEG_STATL_RA_ERR_RESET = 0x0
        SEG_STATL_RA_BUSY = 0x40
        SEG_STATL_RA_BUSY_OFFSET = 6
        SEG_STATL_RA_BUSY_RESET = 0x0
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
        # Definitions for CPI_SegIF_Page0::CMDQ_CTL
        CMDQ_CTL = 0x10
        CMDQ_CTL_ST_DSQ_WE = 0x8000
        CMDQ_CTL_ST_DSQ_WE_OFFSET = 15
        CMDQ_CTL_ST_DSQ_WE_RESET = 0x0
        CMDQ_CTL_ST_DSQ = 0x4000
        CMDQ_CTL_ST_DSQ_OFFSET = 14
        CMDQ_CTL_ST_DSQ_RESET = 0x0
        CMDQ_CTL_ST_STP_WE = 0x2000
        CMDQ_CTL_ST_STP_WE_OFFSET = 13
        CMDQ_CTL_ST_STP_WE_RESET = 0x0
        CMDQ_CTL_ST_STP = 0x1000
        CMDQ_CTL_ST_STP_OFFSET = 12
        CMDQ_CTL_ST_STP_RESET = 0x0
        CMDQ_CTL_TMO_WE = 0x80
        CMDQ_CTL_TMO_WE_OFFSET = 7
        CMDQ_CTL_TMO_WE_RESET = 0x0
        CMDQ_CTL_TMO = 0x7f
        CMDQ_CTL_TMO_OFFSET = 0
        CMDQ_CTL_TMO_RESET = 0xa
        # Definitions for CPI_SegIF_Page0::CMDQ_STAT
        CMDQ_STAT = 0x14
        CMDQ_STAT_ECQ_G3Q = 0x800
        CMDQ_STAT_ECQ_G3Q_OFFSET = 11
        CMDQ_STAT_ECQ_G3Q_RESET = 0x0
        CMDQ_STAT_ECQ_L1Q = 0x400
        CMDQ_STAT_ECQ_L1Q_OFFSET = 10
        CMDQ_STAT_ECQ_L1Q_RESET = 0x0
        CMDQ_STAT_ICQ_G3Q = 0x200
        CMDQ_STAT_ICQ_G3Q_OFFSET = 9
        CMDQ_STAT_ICQ_G3Q_RESET = 0x0
        CMDQ_STAT_ICQ_L1Q = 0x100
        CMDQ_STAT_ICQ_L1Q_OFFSET = 8
        CMDQ_STAT_ICQ_L1Q_RESET = 0x0
        CMDQ_STAT_RD_TO = 0x40
        CMDQ_STAT_RD_TO_OFFSET = 6
        CMDQ_STAT_RD_TO_RESET = 0x0
        CMDQ_STAT_EACK_ERR = 0x20
        CMDQ_STAT_EACK_ERR_OFFSET = 5
        CMDQ_STAT_EACK_ERR_RESET = 0x0
        CMDQ_STAT_IACK_ERR = 0x10
        CMDQ_STAT_IACK_ERR_OFFSET = 4
        CMDQ_STAT_IACK_ERR_RESET = 0x0
        CMDQ_STAT_P01_TO = 0x8
        CMDQ_STAT_P01_TO_OFFSET = 3
        CMDQ_STAT_P01_TO_RESET = 0x0
        CMDQ_STAT_LFSR_ERR = 0x2
        CMDQ_STAT_LFSR_ERR_OFFSET = 1
        CMDQ_STAT_LFSR_ERR_RESET = 0x0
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
        # Definitions for CPI_SegIF_Page0::RA_CSR
        RA_CSR = 0x90
        RA_CSR_BSY = 0x80000000
        RA_CSR_BSY_OFFSET = 31
        RA_CSR_BSY_RESET = 0x0
        RA_CSR_SM = 0x7000000
        RA_CSR_SM_OFFSET = 24
        RA_CSR_SM_RESET = 0x0
        RA_CSR_WERR = 0x10000
        RA_CSR_WERR_OFFSET = 16
        RA_CSR_WERR_RESET = 0x0
        RA_CSR_EN_WE = 0x2
        RA_CSR_EN_WE_OFFSET = 1
        RA_CSR_EN_WE_RESET = 0x0
        RA_CSR_EN = 0x1
        RA_CSR_EN_OFFSET = 0
        RA_CSR_EN_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::RA_CPU
        RA_CPU = 0x94
        RA_CPU_ADR = 0xfffffffc
        RA_CPU_ADR_OFFSET = 2
        RA_CPU_ADR_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::RA_DIA
        RA_DIA = 0x98
        RA_DIA_ADR = 0xffffff
        RA_DIA_ADR_OFFSET = 0
        RA_DIA_ADR_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::RA_DATA
        RA_DATA = 0x9c
        RA_DATA_DAT = 0xffffffff
        RA_DATA_DAT_OFFSET = 0
        RA_DATA_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::EVTRG_DLY
        EVTRG_DLY = 0xcc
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
        # Definitions for CPI_SegIF_Page0::MOON_CTL
        MOON_CTL = 0xdc
        MOON_CTL_MSYNC_EN_WE = 0x80000000
        MOON_CTL_MSYNC_EN_WE_OFFSET = 31
        MOON_CTL_MSYNC_EN_WE_RESET = 0x0
        MOON_CTL_MSYNC_EN = 0x40000000
        MOON_CTL_MSYNC_EN_OFFSET = 30
        MOON_CTL_MSYNC_EN_RESET = 0x0
        MOON_CTL_CVAL_WE = 0x10000
        MOON_CTL_CVAL_WE_OFFSET = 16
        MOON_CTL_CVAL_WE_RESET = 0x0
        MOON_CTL_CVAL = 0xffff
        MOON_CTL_CVAL_OFFSET = 0
        MOON_CTL_CVAL_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::PAT_ST_PM
        PAT_ST_PM = 0xe0
        PAT_ST_PM_DLY = 0xffff
        PAT_ST_PM_DLY_OFFSET = 0
        PAT_ST_PM_DLY_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::PAT_ST_LAT
        PAT_ST_LAT = 0xe4
        PAT_ST_LAT_VAL = 0x7f
        PAT_ST_LAT_VAL_OFFSET = 0
        PAT_ST_LAT_VAL_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::PAT_ST_MCNT
        PAT_ST_MCNT = 0xe8
        PAT_ST_MCNT_MSYNC_EN_WE = 0x80000000
        PAT_ST_MCNT_MSYNC_EN_WE_OFFSET = 31
        PAT_ST_MCNT_MSYNC_EN_WE_RESET = 0x0
        PAT_ST_MCNT_MSYNC_EN = 0x40000000
        PAT_ST_MCNT_MSYNC_EN_OFFSET = 30
        PAT_ST_MCNT_MSYNC_EN_RESET = 0x0
        PAT_ST_MCNT_VAL = 0xfffff
        PAT_ST_MCNT_VAL_OFFSET = 0
        PAT_ST_MCNT_VAL_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::PAT_ST_CCNT
        PAT_ST_CCNT = 0xec
        PAT_ST_CCNT_VAL = 0xffff
        PAT_ST_CCNT_VAL_OFFSET = 0
        PAT_ST_CCNT_VAL_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::MSYNC_DLY
        MSYNC_DLY = 0xf4
        MSYNC_DLY_DLY = 0xffff
        MSYNC_DLY_DLY_OFFSET = 0
        MSYNC_DLY_DLY_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::PAT_ST_CSR
        PAT_ST_CSR = 0xf8
        PAT_ST_CSR_PSCTR = 0xf0
        PAT_ST_CSR_PSCTR_OFFSET = 4
        PAT_ST_CSR_MOON_WE = 0x2
        PAT_ST_CSR_MOON_WE_OFFSET = 1
        PAT_ST_CSR_MOON = 0x1
        PAT_ST_CSR_MOON_OFFSET = 0
        PAT_ST_CSR_MOON_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::RESUME_CSR
        RESUME_CSR = 0xfc
        RESUME_CSR_RESCTR = 0xf0
        RESUME_CSR_RESCTR_OFFSET = 4
        RESUME_CSR_MOON_WE = 0x2
        RESUME_CSR_MOON_WE_OFFSET = 1
        RESUME_CSR_MOON = 0x1
        RESUME_CSR_MOON_OFFSET = 0
        RESUME_CSR_MOON_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::SEGBAR
        SEGBAR = 0xf0
        SEGBAR_BAR = 0xfffffff0
        SEGBAR_BAR_OFFSET = 4
        SEGBAR_BAR_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::I2C_CSR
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
        # Definitions for CPI_SegIF_Page0::I2C_WR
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
        # Definitions for CPI_SegIF_Page0::I2C_RD
        I2C_RD = 0x78
        I2C_RD_DAT = 0xffffffff
        I2C_RD_DAT_OFFSET = 0
        I2C_RD_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::GPIO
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
        # Definitions for CPI_SegIF_Page0::SPI_CSR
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
        # Definitions for CPI_SegIF_Page0::SPI_WR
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
        # Definitions for CPI_SegIF_Page0::SPI_RD
        SPI_RD = 0x8c
        SPI_RD_DAT = 0xffffffff
        SPI_RD_DAT_OFFSET = 0
        SPI_RD_DAT_RESET = 0x0
        # Definitions for CPI_SegIF_Page0::SPI_RD_DMA
        SPI_RD_DMA = 0x88
        SPI_RD_DMA_DAT = 0xffffffff
        SPI_RD_DMA_DAT_OFFSET = 0
        SPI_RD_DMA_DAT_RESET = 0x0
 
        #class CPID : #CPI_Inst_Page1
        # Definitions for CPI_Inst_Page1::INST_CSR
        INST_CSR = 0x100
        INST_CSR_PROGB_WE = 0x8000
        INST_CSR_PROGB_WE_OFFSET = 15
        INST_CSR_PROGB_WE_RESET = 0x0
        INST_CSR_PROGB = 0x4000
        INST_CSR_PROGB_OFFSET = 14
        INST_CSR_PROGB_RESET = 0x0
        INST_CSR_PLL_RST_WE = 0x2000
        INST_CSR_PLL_RST_WE_OFFSET = 13
        INST_CSR_PLL_RST_WE_RESET = 0x0
        INST_CSR_PLL_RST = 0x1000
        INST_CSR_PLL_RST_OFFSET = 12
        INST_CSR_PLL_RST_RESET = 0x0
        INST_CSR_PLL_SYNC = 0x800
        INST_CSR_PLL_SYNC_OFFSET = 11
        INST_CSR_PLL_SYNC_RESET = 0x0
        INST_CSR_PLL_LOCK = 0x400
        INST_CSR_PLL_LOCK_OFFSET = 10
        INST_CSR_PLL_LOCK_RESET = 0x0
        INST_CSR_TMP_FLT = 0x200
        INST_CSR_TMP_FLT_OFFSET = 9
        INST_CSR_TMP_FLT_RESET = 0x0
        INST_CSR_PWR_FLT = 0x100
        INST_CSR_PWR_FLT_OFFSET = 8
        INST_CSR_PWR_FLT_RESET = 0x0
        INST_CSR_HVATHZD = 0x80
        INST_CSR_HVATHZD_OFFSET = 7
        INST_CSR_HVATHZD_RESET = 0x0
        INST_CSR_CLK_MUX_RB = 0x40
        INST_CSR_CLK_MUX_RB_OFFSET = 6
        INST_CSR_CLK_MUX_RB_RESET = 0x0
        INST_CSR_CLK_MUX_WE = 0x20
        INST_CSR_CLK_MUX_WE_OFFSET = 5
        INST_CSR_CLK_MUX_WE_RESET = 0x0
        INST_CSR_CLK_MUX = 0x10
        INST_CSR_CLK_MUX_OFFSET = 4
        INST_CSR_CLK_MUX_RESET = 0x1
        INST_CSR_PWR_DN_WE = 0x8
        INST_CSR_PWR_DN_WE_OFFSET = 3
        INST_CSR_PWR_DN_WE_RESET = 0x0
        INST_CSR_PWR_DN = 0x4
        INST_CSR_PWR_DN_OFFSET = 2
        INST_CSR_PWR_DN_RESET = 0x0
        INST_CSR_COVER_WE = 0x2
        INST_CSR_COVER_WE_OFFSET = 1
        INST_CSR_COVER_WE_RESET = 0x0
        INST_CSR_COVER = 0x1
        INST_CSR_COVER_OFFSET = 0
        INST_CSR_COVER_RESET = 0x0
        # Definitions for CPI_Inst_Page1::CAL_CSR
        CAL_CSR = 0x104
        CAL_CSR_RST = 0x800
        CAL_CSR_RST_OFFSET = 11
        CAL_CSR_BUSY = 0x400
        CAL_CSR_BUSY_OFFSET = 10
        CAL_CSR_BUSY_RESET = 0x0
        CAL_CSR_R_HG_WE = 0x200
        CAL_CSR_R_HG_WE_OFFSET = 9
        CAL_CSR_R_HG_WE_RESET = 0x0
        CAL_CSR_R_HG = 0x100
        CAL_CSR_R_HG_OFFSET = 8
        CAL_CSR_R_HG_RESET = 0x0
        CAL_CSR_R_LS_WE = 0x80
        CAL_CSR_R_LS_WE_OFFSET = 7
        CAL_CSR_R_LS_WE_RESET = 0x0
        CAL_CSR_R_LS = 0x40
        CAL_CSR_R_LS_OFFSET = 6
        CAL_CSR_R_LS_RESET = 0x0
        CAL_CSR_R_HS_WE = 0x20
        CAL_CSR_R_HS_WE_OFFSET = 5
        CAL_CSR_R_HS_WE_RESET = 0x0
        CAL_CSR_R_HS = 0x10
        CAL_CSR_R_HS_OFFSET = 4
        CAL_CSR_R_HS_RESET = 0x0
        CAL_CSR_R_LF_WE = 0x8
        CAL_CSR_R_LF_WE_OFFSET = 3
        CAL_CSR_R_LF_WE_RESET = 0x0
        CAL_CSR_R_LF = 0x4
        CAL_CSR_R_LF_OFFSET = 2
        CAL_CSR_R_LF_RESET = 0x0
        CAL_CSR_R_HF_WE = 0x2
        CAL_CSR_R_HF_WE_OFFSET = 1
        CAL_CSR_R_HF_WE_RESET = 0x0
        CAL_CSR_R_HF = 0x1
        CAL_CSR_R_HF_OFFSET = 0
        CAL_CSR_R_HF_RESET = 0x0
        # Definitions for CPI_Inst_Page1::CAL_TMR
        CAL_TMR = 0x108
        CAL_TMR_VAL = 0xfffff
        CAL_TMR_VAL_OFFSET = 0
        CAL_TMR_VAL_RESET = 0x1388
        # Definitions for CPI_Inst_Page1::CAL_STAT
        CAL_STAT = 0x10c
        CAL_STAT_TMR_RB = 0xfffff
        CAL_STAT_TMR_RB_OFFSET = 0
        CAL_STAT_TMR_RB_RESET = 0x0
        # Definitions for CPI_Inst_Page1::CLK_DCSYNC
        CLK_DCSYNC = 0x110
        CLK_DCSYNC_CNT = 0xffff
        CLK_DCSYNC_CNT_OFFSET = 0
        CLK_DCSYNC_CNT_RESET = 0x140
        # Definitions for CPI_Inst_Page1::JTAG2_CSR
        JTAG2_CSR = 0x160
        JTAG2_CSR_BUSY = 0x80000000
        JTAG2_CSR_BUSY_OFFSET = 31
        JTAG2_CSR_BUSY_RESET = 0x0
        JTAG2_CSR_SM = 0x7000000
        JTAG2_CSR_SM_OFFSET = 24
        JTAG2_CSR_SM_RESET = 0x0
        JTAG2_CSR_RD1_ERR = 0x40000
        JTAG2_CSR_RD1_ERR_OFFSET = 18
        JTAG2_CSR_RD1_ERR_RESET = 0x0
        JTAG2_CSR_RD0_ERR = 0x20000
        JTAG2_CSR_RD0_ERR_OFFSET = 17
        JTAG2_CSR_RD0_ERR_RESET = 0x0
        JTAG2_CSR_WR_ERR = 0x10000
        JTAG2_CSR_WR_ERR_OFFSET = 16
        JTAG2_CSR_WR_ERR_RESET = 0x0
        JTAG2_CSR_GLBL_WE = 0x200
        JTAG2_CSR_GLBL_WE_OFFSET = 9
        JTAG2_CSR_GLBL_WE_RESET = 0x0
        JTAG2_CSR_GLBL_OE1 = 0x100
        JTAG2_CSR_GLBL_OE1_OFFSET = 8
        JTAG2_CSR_GLBL_OE1_RESET = 0x0
        JTAG2_CSR_GLBL_OE0 = 0x80
        JTAG2_CSR_GLBL_OE0_OFFSET = 7
        JTAG2_CSR_GLBL_OE0_RESET = 0x0
        JTAG2_CSR_PORT_WE = 0x40
        JTAG2_CSR_PORT_WE_OFFSET = 6
        JTAG2_CSR_PORT_WE_RESET = 0x0
        JTAG2_CSR_PORT1_EN = 0x20
        JTAG2_CSR_PORT1_EN_OFFSET = 5
        JTAG2_CSR_PORT1_EN_RESET = 0x0
        JTAG2_CSR_PORT0_EN = 0x10
        JTAG2_CSR_PORT0_EN_OFFSET = 4
        JTAG2_CSR_PORT0_EN_RESET = 0x0
        JTAG2_CSR_SPEED_WE = 0x4
        JTAG2_CSR_SPEED_WE_OFFSET = 2
        JTAG2_CSR_SPEED_WE_RESET = 0x0
        JTAG2_CSR_SPEED = 0x3
        JTAG2_CSR_SPEED_OFFSET = 0
        JTAG2_CSR_SPEED_RESET = 0x0
        # Definitions for CPI_Inst_Page1::JTAG2_WR
        JTAG2_WR = 0x164
        JTAG2_WR_SHFT_CNT = 0x70000
        JTAG2_WR_SHFT_CNT_OFFSET = 16
        JTAG2_WR_SHFT_CNT_RESET = 0x0
        JTAG2_WR_TMS = 0xff00
        JTAG2_WR_TMS_OFFSET = 8
        JTAG2_WR_TMS_RESET = 0x0
        JTAG2_WR_TDI = 0xff
        JTAG2_WR_TDI_OFFSET = 0
        JTAG2_WR_TDI_RESET = 0x0
        # Definitions for CPI_Inst_Page1::JTAG2_RD0
        JTAG2_RD0 = 0x168
        JTAG2_RD0_DAT = 0xffffffff
        JTAG2_RD0_DAT_OFFSET = 0
        JTAG2_RD0_DAT_RESET = 0x0
        # Definitions for CPI_Inst_Page1::JTAG2_RD1
        JTAG2_RD1 = 0x16c
        JTAG2_RD1_DAT = 0xffffffff
        JTAG2_RD1_DAT_OFFSET = 0
        JTAG2_RD1_DAT_RESET = 0x0
        # Definitions for CPI_Inst_Page1::DIATRGDLY
        DIATRGDLY = 0x170
        DIATRGDLY_PTR_WE = 0x40000000
        DIATRGDLY_PTR_WE_OFFSET = 30
        DIATRGDLY_PTR = 0x30000000
        DIATRGDLY_PTR_OFFSET = 28
        DIATRGDLY_PTR_RESET = 0x0
        DIATRGDLY_PAT_SEL_WE = 0x4000000
        DIATRGDLY_PAT_SEL_WE_OFFSET = 26
        DIATRGDLY_PAT_SEL = 0x2000000
        DIATRGDLY_PAT_SEL_OFFSET = 25
        DIATRGDLY_PAT_SEL_RESET = 0x0
        DIATRGDLY_DAT_WE = 0x1000000
        DIATRGDLY_DAT_WE_OFFSET = 24
        DIATRGDLY_EN = 0x800000
        DIATRGDLY_EN_OFFSET = 23
        DIATRGDLY_EN_RESET = 0x0
        DIATRGDLY_OPC = 0xf0000
        DIATRGDLY_OPC_OFFSET = 16
        DIATRGDLY_OPC_RESET = 0x0
        DIATRGDLY_DLY = 0xffff
        DIATRGDLY_DLY_OFFSET = 0
        DIATRGDLY_DLY_RESET = 0x0
        # Definitions for CPI_Inst_Page1::DIATRGDBG
        DIATRGDBG = 0x174
        DIATRGDBG_FRC_WE = 0x800
        DIATRGDBG_FRC_WE_OFFSET = 11
        DIATRGDBG_FRC = 0x400
        DIATRGDBG_FRC_OFFSET = 10
        DIATRGDBG_FRC_RESET = 0x0
        DIATRGDBG_XDAT = 0x3ff
        DIATRGDBG_XDAT_OFFSET = 0
        # Definitions for CPI_Inst_Page1::DIATRGFRM
        DIATRGFRM = 0x178
        DIATRGFRM_EN_WE = 0x10
        DIATRGFRM_EN_WE_OFFSET = 4
        DIATRGFRM_EN = 0x8
        DIATRGFRM_EN_OFFSET = 3
        DIATRGFRM_EN_RESET = 0x1
        DIATRGFRM_SEL = 0x7
        DIATRGFRM_SEL_OFFSET = 0
        DIATRGFRM_SEL_RESET = 0x7
class DMD :
    class DPIN96_BI : #BI
        # Definitions for BI_BI::BI_REV
        BI_REV = 0x0
        BI_REV_BI_REV = 0xffffffff
        BI_REV_BI_REV_OFFSET = 0
        BI_REV_BI_REV_RESET = 0x0
        # Definitions for BI_BI::BI_RST
        BI_RST = 0x8
        BI_RST_BI_RST = 0x3fff
        BI_RST_BI_RST_OFFSET = 0
        BI_RST_BI_RST_RESET = 0x0
        # Definitions for BI_BI::BI_LB_CHK
        BI_LB_CHK = 0x38
        BI_LB_CHK_BI_LB_CHK = 0xffffffff
        BI_LB_CHK_BI_LB_CHK_OFFSET = 0
        BI_LB_CHK_BI_LB_CHK_RESET = 0x0
        # Definitions for BI_BI::BI_PAGE
        BI_PAGE = 0x10
        BI_PAGE_BI_PAGE = 0x1f
        BI_PAGE_BI_PAGE_OFFSET = 0
        BI_PAGE_BI_PAGE_RESET = 0x0
        # Definitions for BI_BI::BI_ALRM
        BI_ALRM = 0x98
        BI_ALRM_BI_ALRM = 0x7ffffff
        BI_ALRM_BI_ALRM_OFFSET = 0
        BI_ALRM_BI_ALRM_RESET = 0x0
        # Definitions for BI_BI::BI_T_ALRM_VAL
        BI_T_ALRM_VAL = 0x18
        BI_T_ALRM_VAL_BI_T_ALRM_VAL = 0x3fffff
        BI_T_ALRM_VAL_BI_T_ALRM_VAL_OFFSET = 0
        BI_T_ALRM_VAL_BI_T_ALRM_VAL_RESET = 0x0
        # Definitions for BI_BI::BI_MM_HST_D_BSE
        BI_MM_HST_D_BSE = 0x58
        BI_MM_HST_D_BSE_BI_MM_HST_D_BSE = 0xffff
        BI_MM_HST_D_BSE_BI_MM_HST_D_BSE_OFFSET = 0
        BI_MM_HST_D_BSE_BI_MM_HST_D_BSE_RESET = 0x0
        # Definitions for BI_BI::BI_MM_HST_D_SZ
        BI_MM_HST_D_SZ = 0x60
        BI_MM_HST_D_SZ_BI_MM_HST_D_SZ = 0x7fff
        BI_MM_HST_D_SZ_BI_MM_HST_D_SZ_OFFSET = 0
        BI_MM_HST_D_SZ_BI_MM_HST_D_SZ_RESET = 0x0
        # Definitions for BI_BI::BI_MM_HST_MSG_BSE
        BI_MM_HST_MSG_BSE = 0x68
        BI_MM_HST_MSG_BSE_BI_MM_HST_MSG_BSE = 0xffffffff
        BI_MM_HST_MSG_BSE_BI_MM_HST_MSG_BSE_OFFSET = 0
        BI_MM_HST_MSG_BSE_BI_MM_HST_MSG_BSE_RESET = 0x0
        # Definitions for BI_BI::BI_MM_MOD_CNTL
        BI_MM_MOD_CNTL = 0x78
        BI_MM_MOD_CNTL_BI_MM_MOD_CNTL = 0x3ffff
        BI_MM_MOD_CNTL_BI_MM_MOD_CNTL_OFFSET = 0
        BI_MM_MOD_CNTL_BI_MM_MOD_CNTL_RESET = 0x0
        # Definitions for BI_BI::BI_TRG_ARM
        BI_TRG_ARM = 0xa0
        BI_TRG_ARM_BI_TRG_ARM = 0xff
        BI_TRG_ARM_BI_TRG_ARM_OFFSET = 0
        BI_TRG_ARM_BI_TRG_ARM_RESET = 0x0
        # Definitions for BI_BI::BI_TRG_WR_DLY
        BI_TRG_WR_DLY = 0xe0
        BI_TRG_WR_DLY_BI_TRG_WR_DLY = 0xffff
        BI_TRG_WR_DLY_BI_TRG_WR_DLY_OFFSET = 0
        BI_TRG_WR_DLY_BI_TRG_WR_DLY_RESET = 0x0
        # Definitions for BI_BI::BI_TRG_RD_DLY
        BI_TRG_RD_DLY = 0xe8
        BI_TRG_RD_DLY_BI_TRG_RD_DLY = 0xffff
        BI_TRG_RD_DLY_BI_TRG_RD_DLY_OFFSET = 0
        BI_TRG_RD_DLY_BI_TRG_RD_DLY_RESET = 0x0
        # Definitions for BI_BI::BI_TRG_DLY
        BI_TRG_DLY = 0xf0
        BI_TRG_DLY_BI_TRG_DLY = 0xffff
        BI_TRG_DLY_BI_TRG_DLY_OFFSET = 0
        BI_TRG_DLY_BI_TRG_DLY_RESET = 0x0
        # Definitions for BI_BI::BI_TRG_RATE
        BI_TRG_RATE = 0xf8
        BI_TRG_RATE_BI_TRG_RATE = 0xff
        BI_TRG_RATE_BI_TRG_RATE_OFFSET = 0
        BI_TRG_RATE_BI_TRG_RATE_RESET = 0x0
        # Definitions for BI_BI::BI_TRG_DAT
        BI_TRG_DAT = 0x400
        BI_TRG_DAT_BI_TRG_DAT = 0xffffffff
        BI_TRG_DAT_BI_TRG_DAT_OFFSET = 0
        BI_TRG_DAT_BI_TRG_DAT_RESET = 0x0
        # Definitions for BI_BI::BI_TRG_ADD
        BI_TRG_ADD = 0x800
        BI_TRG_ADD_BI_TRG_ADD = 0xffffffff
        BI_TRG_ADD_BI_TRG_ADD_OFFSET = 0
        BI_TRG_ADD_BI_TRG_ADD_RESET = 0x0
        # Definitions for BI_BI::BI_FF_DPTH
        BI_FF_DPTH = 0x100
        BI_FF_DPTH_BI_FF_DPTH = 0x1ff
        BI_FF_DPTH_BI_FF_DPTH_OFFSET = 0
        BI_FF_DPTH_BI_FF_DPTH_RESET = 0x0
        # Definitions for BI_BI::BI_BRST_STRT
        BI_BRST_STRT = 0x108
        BI_BRST_STRT_BI_BRST_STRT = 0x7fffff
        BI_BRST_STRT_BI_BRST_STRT_OFFSET = 0
        BI_BRST_STRT_BI_BRST_STRT_RESET = 0x0
        # Definitions for BI_BI::BI_BRST_CNT_RQST
        BI_BRST_CNT_RQST = 0x110
        BI_BRST_CNT_RQST_BI_BRST_CNT_RQST = 0xfffff
        BI_BRST_CNT_RQST_BI_BRST_CNT_RQST_OFFSET = 0
        BI_BRST_CNT_RQST_BI_BRST_CNT_RQST_RESET = 0x0
        # Definitions for BI_BI::BI_BRST_CNT_CMPLT
        BI_BRST_CNT_CMPLT = 0x118
        BI_BRST_CNT_CMPLT_BI_BRST_CNT_CMPLT = 0x1
        BI_BRST_CNT_CMPLT_BI_BRST_CNT_CMPLT_OFFSET = 0
        BI_BRST_CNT_CMPLT_BI_BRST_CNT_CMPLT_RESET = 0x0
        # Definitions for BI_BI::BI_BRST_RD_MOD
        BI_BRST_RD_MOD = 0x120
        BI_BRST_RD_MOD_BI_BRST_RD_MOD = 0x3
        BI_BRST_RD_MOD_BI_BRST_RD_MOD_OFFSET = 0
        BI_BRST_RD_MOD_BI_BRST_RD_MOD_RESET = 0x0
        # Definitions for BI_BI::BI_PE_CNT_RD
        BI_PE_CNT_RD = 0x128
        BI_PE_CNT_RD_BI_PE_CNT_RD = 0xffffffff
        BI_PE_CNT_RD_BI_PE_CNT_RD_OFFSET = 0
        BI_PE_CNT_RD_BI_PE_CNT_RD_RESET = 0x0
        # Definitions for BI_BI::BI_CAL_BUS_RLY
        BI_CAL_BUS_RLY = 0x130
        BI_CAL_BUS_RLY_BI_CAL_BUS_RLY = 0x1
        BI_CAL_BUS_RLY_BI_CAL_BUS_RLY_OFFSET = 0
        BI_CAL_BUS_RLY_BI_CAL_BUS_RLY_RESET = 0x0
        # Definitions for BI_BI::BI_SCOP_MUX_A
        BI_SCOP_MUX_A = 0x138
        BI_SCOP_MUX_A_BI_SCOP_MUX_A = 0x3f
        BI_SCOP_MUX_A_BI_SCOP_MUX_A_OFFSET = 0
        BI_SCOP_MUX_A_BI_SCOP_MUX_A_RESET = 0x0
        # Definitions for BI_BI::BI_SCOP_MUX_B
        BI_SCOP_MUX_B = 0x140
        BI_SCOP_MUX_B_BI_SCOP_MUX_B = 0x3f
        BI_SCOP_MUX_B_BI_SCOP_MUX_B_OFFSET = 0
        BI_SCOP_MUX_B_BI_SCOP_MUX_B_RESET = 0x0
        # Definitions for BI_BI::BI_TRG_BKPL
        BI_TRG_BKPL = 0x148
        BI_TRG_BKPL_BI_TRG_BKPL = 0x1fffff
        BI_TRG_BKPL_BI_TRG_BKPL_OFFSET = 0
        BI_TRG_BKPL_BI_TRG_BKPL_RESET = 0x0
        # Definitions for BI_BI::BI_FF_BUF_DPTH
        BI_FF_BUF_DPTH = 0x150
        BI_FF_BUF_DPTH_BI_FF_BUF_DPTH = 0xffff
        BI_FF_BUF_DPTH_BI_FF_BUF_DPTH_OFFSET = 0
        BI_FF_BUF_DPTH_BI_FF_BUF_DPTH_RESET = 0x0
        # Definitions for BI_BI::BI_MOD_REV
        BI_MOD_REV = 0x158
        BI_MOD_REV_BI_MOD_REV = 0xffffffff
        BI_MOD_REV_BI_MOD_REV_OFFSET = 0
        BI_MOD_REV_BI_MOD_REV_RESET = 0x0
        # Definitions for BI_BI::BI_CUR_IFIFO_DTA
        BI_CUR_IFIFO_DTA = 0x160
        BI_CUR_IFIFO_DTA_BI_CUR_IFIFO_DTA = 0xffffffff
        BI_CUR_IFIFO_DTA_BI_CUR_IFIFO_DTA_OFFSET = 0
        BI_CUR_IFIFO_DTA_BI_CUR_IFIFO_DTA_RESET = 0x0
        # Definitions for BI_BI::BI_CUR_IFIFO_CNT
        BI_CUR_IFIFO_CNT = 0x168
        BI_CUR_IFIFO_CNT_BI_CUR_IFIFO_CNT = 0xffffffff
        BI_CUR_IFIFO_CNT_BI_CUR_IFIFO_CNT_OFFSET = 0
        BI_CUR_IFIFO_CNT_BI_CUR_IFIFO_CNT_RESET = 0x0
        # Definitions for BI_BI::BI_CUR_IFIFO_STAT
        BI_CUR_IFIFO_STAT = 0x170
        BI_CUR_IFIFO_STAT_BI_CUR_IFIFO_STAT = 0xffff
        BI_CUR_IFIFO_STAT_BI_CUR_IFIFO_STAT_OFFSET = 0
        BI_CUR_IFIFO_STAT_BI_CUR_IFIFO_STAT_RESET = 0x0
        # Definitions for BI_BI::BI_MM_RD_ST_ADD
        BI_MM_RD_ST_ADD = 0x178
        BI_MM_RD_ST_ADD_BI_MM_RD_ST_ADD = 0x3fffffff
        BI_MM_RD_ST_ADD_BI_MM_RD_ST_ADD_OFFSET = 0
        BI_MM_RD_ST_ADD_BI_MM_RD_ST_ADD_RESET = 0x0
        # Definitions for BI_BI::BI_MM_RD_SP_ADD
        BI_MM_RD_SP_ADD = 0x180
        BI_MM_RD_SP_ADD_BI_MM_RD_SP_ADD = 0x1fffff
        BI_MM_RD_SP_ADD_BI_MM_RD_SP_ADD_OFFSET = 0
        BI_MM_RD_SP_ADD_BI_MM_RD_SP_ADD_RESET = 0x0
        # Definitions for BI_BI::BI_MM_RD_ID
        BI_MM_RD_ID = 0x188
        BI_MM_RD_ID_BI_MM_RD_ID = 0xffffffff
        BI_MM_RD_ID_BI_MM_RD_ID_OFFSET = 0
        BI_MM_RD_ID_BI_MM_RD_ID_RESET = 0x0
        # Definitions for BI_BI::BI_DPIN96_ID
        BI_DPIN96_ID = 0x190
        BI_DPIN96_ID_BI_DPIN96_ID = 0xffffffff
        BI_DPIN96_ID_BI_DPIN96_ID_OFFSET = 0
        BI_DPIN96_ID_BI_DPIN96_ID_RESET = 0x0
        # Definitions for BI_BI::BI_DPIN96_FAIL_STAT
        BI_DPIN96_FAIL_STAT = 0x198
        BI_DPIN96_FAIL_STAT_BI_DPIN96_FAIL_STAT = 0x1ffff
        BI_DPIN96_FAIL_STAT_BI_DPIN96_FAIL_STAT_OFFSET = 0
        BI_DPIN96_FAIL_STAT_BI_DPIN96_FAIL_STAT_RESET = 0x0
        # Definitions for BI_BI::BI_FAIL_OUT_TMR
        BI_FAIL_OUT_TMR = 0x1a4
        BI_FAIL_OUT_TMR_BI_FAIL_OUT_TMR = 0xffff
        BI_FAIL_OUT_TMR_BI_FAIL_OUT_TMR_OFFSET = 0
        BI_FAIL_OUT_TMR_BI_FAIL_OUT_TMR_RESET = 0x0
        # Definitions for BI_BI::BI_FAIL_IN_TMR
        BI_FAIL_IN_TMR = 0x1a8
        BI_FAIL_IN_TMR_BI_FAIL_IN_TMR = 0xffff
        BI_FAIL_IN_TMR_BI_FAIL_IN_TMR_OFFSET = 0
        BI_FAIL_IN_TMR_BI_FAIL_IN_TMR_RESET = 0x0
        # Definitions for BI_BI::BI_LB_CHK_LTCH
        BI_LB_CHK_LTCH = 0x40
        BI_LB_CHK_LTCH_BI_LB_CHK_LTCH = 0x7fffff
        BI_LB_CHK_LTCH_BI_LB_CHK_LTCH_OFFSET = 0
        BI_LB_CHK_LTCH_BI_LB_CHK_LTCH_RESET = 0x0
        # Definitions for BI_BI::BI_PWR_CTRL
        BI_PWR_CTRL = 0x48
        BI_PWR_CTRL_BI_PWR_CTRL = 0x7ffffff
        BI_PWR_CTRL_BI_PWR_CTRL_OFFSET = 0
        BI_PWR_CTRL_BI_PWR_CTRL_RESET = 0x0
        # Definitions for BI_BI::BI_COMP_TRIG_ENA
        BI_COMP_TRIG_ENA = 0xc0
        BI_COMP_TRIG_ENA_BI_COMP_TRIG_ENA = 0xff
        BI_COMP_TRIG_ENA_BI_COMP_TRIG_ENA_OFFSET = 0
        BI_COMP_TRIG_ENA_BI_COMP_TRIG_ENA_RESET = 0x0
        # Definitions for BI_BI::BI_FW_REV
        BI_FW_REV = 0x4
        BI_FW_REV_BI_FW_REV = 0xffffff
        BI_FW_REV_BI_FW_REV_OFFSET = 0
        BI_FW_REV_BI_FW_REV_RESET = 0x0
        # Definitions for BI_BI::BI_MASTER_PHYS_ADDR
        BI_MASTER_PHYS_ADDR = 0x1c0
        BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR = 0xffffff80
        BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_OFFSET = 7
        BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_RESET = 0x0
        # Definitions for BI_BI::BI_MASTER_CURR_ADDR
        BI_MASTER_CURR_ADDR = 0x1c4
        BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR = 0xffffff80
        BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_OFFSET = 7
        BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_RESET = 0x0
        # Definitions for BI_BI::BI_MASTER_MODE_CSR0
        BI_MASTER_MODE_CSR0 = 0x1c8
        BI_MASTER_MODE_CSR0_BI_MASTER_MODE_CSR0 = 0x7ffff
        BI_MASTER_MODE_CSR0_BI_MASTER_MODE_CSR0_OFFSET = 0
        BI_MASTER_MODE_CSR0_BI_MASTER_MODE_CSR0_RESET = 0x0
        # Definitions for BI_BI::BI_MASTER_CRC32
        BI_MASTER_CRC32 = 0x1cc
        BI_MASTER_CRC32_BI_MASTER_CRC32 = 0xffffffff
        BI_MASTER_CRC32_BI_MASTER_CRC32_OFFSET = 0
        BI_MASTER_CRC32_BI_MASTER_CRC32_RESET = 0x0
        # Definitions for BI_BI::BI_DMA_BURST_COUNT
        BI_DMA_BURST_COUNT = 0x1f0
        BI_DMA_BURST_COUNT_BI_DMA_BURST_COUNT = 0xffffc
        BI_DMA_BURST_COUNT_BI_DMA_BURST_COUNT_OFFSET = 2
        BI_DMA_BURST_COUNT_BI_DMA_BURST_COUNT_RESET = 0x0
        # Definitions for BI_BI::BI_JTAG_CSR
        BI_JTAG_CSR = 0x1e0
        BI_JTAG_CSR_BI_JTAG_CSR = 0x1ff
        BI_JTAG_CSR_BI_JTAG_CSR_OFFSET = 0
        BI_JTAG_CSR_BI_JTAG_CSR_RESET = 0x0
        # Definitions for BI_BI::BI_COUNT_WRITE_CYCLE
        BI_COUNT_WRITE_CYCLE = 0x200
        BI_COUNT_WRITE_CYCLE_BI_COUNT_WRITE_CYCLE = 0xffffffff
        BI_COUNT_WRITE_CYCLE_BI_COUNT_WRITE_CYCLE_OFFSET = 0
        BI_COUNT_WRITE_CYCLE_BI_COUNT_WRITE_CYCLE_RESET = 0x0
        # Definitions for BI_BI::BI_COUNT_READ_CYCLE
        BI_COUNT_READ_CYCLE = 0x204
        BI_COUNT_READ_CYCLE_BI_COUNT_READ_CYCLE = 0xffffffff
        BI_COUNT_READ_CYCLE_BI_COUNT_READ_CYCLE_OFFSET = 0
        BI_COUNT_READ_CYCLE_BI_COUNT_READ_CYCLE_RESET = 0x0
        # Definitions for BI_BI::BI_COUNT_TIMEOUT_RD_ACC
        BI_COUNT_TIMEOUT_RD_ACC = 0x210
        BI_COUNT_TIMEOUT_RD_ACC_BI_COUNT_TIMEOUT_RD_ACC = 0xffff
        BI_COUNT_TIMEOUT_RD_ACC_BI_COUNT_TIMEOUT_RD_ACC_OFFSET = 0
        BI_COUNT_TIMEOUT_RD_ACC_BI_COUNT_TIMEOUT_RD_ACC_RESET = 0x0
        # Definitions for BI_BI::BI_COUNT_TIMEOUT_RD_VAL
        BI_COUNT_TIMEOUT_RD_VAL = 0x214
        BI_COUNT_TIMEOUT_RD_VAL_BI_COUNT_TIMEOUT_RD_VAL = 0xffff
        BI_COUNT_TIMEOUT_RD_VAL_BI_COUNT_TIMEOUT_RD_VAL_OFFSET = 0
        BI_COUNT_TIMEOUT_RD_VAL_BI_COUNT_TIMEOUT_RD_VAL_RESET = 0x0
        # Definitions for BI_BI::BI_COUNT_TIMEOUT_WR_RDY
        BI_COUNT_TIMEOUT_WR_RDY = 0x218
        BI_COUNT_TIMEOUT_WR_RDY_BI_COUNT_TIMEOUT_WR_RDY = 0xffff
        BI_COUNT_TIMEOUT_WR_RDY_BI_COUNT_TIMEOUT_WR_RDY_OFFSET = 0
        BI_COUNT_TIMEOUT_WR_RDY_BI_COUNT_TIMEOUT_WR_RDY_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE0
        BI_XLATE_BASE0 = 0x1000
        BI_XLATE_BASE0_BI_XLATE_BASE0 = 0xffffff
        BI_XLATE_BASE0_BI_XLATE_BASE0_OFFSET = 0
        BI_XLATE_BASE0_BI_XLATE_BASE0_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE1
        BI_XLATE_BASE1 = 0x1004
        BI_XLATE_BASE1_BI_XLATE_BASE1 = 0xffffff
        BI_XLATE_BASE1_BI_XLATE_BASE1_OFFSET = 0
        BI_XLATE_BASE1_BI_XLATE_BASE1_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE2
        BI_XLATE_BASE2 = 0x1008
        BI_XLATE_BASE2_BI_XLATE_BASE2 = 0xffffff
        BI_XLATE_BASE2_BI_XLATE_BASE2_OFFSET = 0
        BI_XLATE_BASE2_BI_XLATE_BASE2_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE3
        BI_XLATE_BASE3 = 0x100c
        BI_XLATE_BASE3_BI_XLATE_BASE3 = 0xffffff
        BI_XLATE_BASE3_BI_XLATE_BASE3_OFFSET = 0
        BI_XLATE_BASE3_BI_XLATE_BASE3_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE4
        BI_XLATE_BASE4 = 0x1010
        BI_XLATE_BASE4_BI_XLATE_BASE4 = 0xffffff
        BI_XLATE_BASE4_BI_XLATE_BASE4_OFFSET = 0
        BI_XLATE_BASE4_BI_XLATE_BASE4_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE5
        BI_XLATE_BASE5 = 0x1014
        BI_XLATE_BASE5_BI_XLATE_BASE5 = 0xffffff
        BI_XLATE_BASE5_BI_XLATE_BASE5_OFFSET = 0
        BI_XLATE_BASE5_BI_XLATE_BASE5_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE6
        BI_XLATE_BASE6 = 0x1018
        BI_XLATE_BASE6_BI_XLATE_BASE6 = 0xffffff
        BI_XLATE_BASE6_BI_XLATE_BASE6_OFFSET = 0
        BI_XLATE_BASE6_BI_XLATE_BASE6_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE7
        BI_XLATE_BASE7 = 0x101c
        BI_XLATE_BASE7_BI_XLATE_BASE7 = 0xffffff
        BI_XLATE_BASE7_BI_XLATE_BASE7_OFFSET = 0
        BI_XLATE_BASE7_BI_XLATE_BASE7_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE8
        BI_XLATE_BASE8 = 0x1020
        BI_XLATE_BASE8_BI_XLATE_BASE8 = 0xffffff
        BI_XLATE_BASE8_BI_XLATE_BASE8_OFFSET = 0
        BI_XLATE_BASE8_BI_XLATE_BASE8_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE9
        BI_XLATE_BASE9 = 0x1024
        BI_XLATE_BASE9_BI_XLATE_BASE9 = 0xffffff
        BI_XLATE_BASE9_BI_XLATE_BASE9_OFFSET = 0
        BI_XLATE_BASE9_BI_XLATE_BASE9_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE10
        BI_XLATE_BASE10 = 0x1028
        BI_XLATE_BASE10_BI_XLATE_BASE10 = 0xffffff
        BI_XLATE_BASE10_BI_XLATE_BASE10_OFFSET = 0
        BI_XLATE_BASE10_BI_XLATE_BASE10_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_BASE11
        BI_XLATE_BASE11 = 0x102c
        BI_XLATE_BASE11_BI_XLATE_BASE11 = 0xffffff
        BI_XLATE_BASE11_BI_XLATE_BASE11_OFFSET = 0
        BI_XLATE_BASE11_BI_XLATE_BASE11_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK0
        BI_XLATE_MASK0 = 0x1100
        BI_XLATE_MASK0_BI_XLATE_MASK0 = 0xffffff
        BI_XLATE_MASK0_BI_XLATE_MASK0_OFFSET = 0
        BI_XLATE_MASK0_BI_XLATE_MASK0_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK1
        BI_XLATE_MASK1 = 0x1104
        BI_XLATE_MASK1_BI_XLATE_MASK1 = 0xffffff
        BI_XLATE_MASK1_BI_XLATE_MASK1_OFFSET = 0
        BI_XLATE_MASK1_BI_XLATE_MASK1_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK2
        BI_XLATE_MASK2 = 0x1108
        BI_XLATE_MASK2_BI_XLATE_MASK2 = 0xffffff
        BI_XLATE_MASK2_BI_XLATE_MASK2_OFFSET = 0
        BI_XLATE_MASK2_BI_XLATE_MASK2_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK3
        BI_XLATE_MASK3 = 0x110c
        BI_XLATE_MASK3_BI_XLATE_MASK3 = 0xffffff
        BI_XLATE_MASK3_BI_XLATE_MASK3_OFFSET = 0
        BI_XLATE_MASK3_BI_XLATE_MASK3_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK4
        BI_XLATE_MASK4 = 0x1110
        BI_XLATE_MASK4_BI_XLATE_MASK4 = 0xffffff
        BI_XLATE_MASK4_BI_XLATE_MASK4_OFFSET = 0
        BI_XLATE_MASK4_BI_XLATE_MASK4_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK5
        BI_XLATE_MASK5 = 0x1114
        BI_XLATE_MASK5_BI_XLATE_MASK5 = 0xffffff
        BI_XLATE_MASK5_BI_XLATE_MASK5_OFFSET = 0
        BI_XLATE_MASK5_BI_XLATE_MASK5_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK6
        BI_XLATE_MASK6 = 0x1118
        BI_XLATE_MASK6_BI_XLATE_MASK6 = 0xffffff
        BI_XLATE_MASK6_BI_XLATE_MASK6_OFFSET = 0
        BI_XLATE_MASK6_BI_XLATE_MASK6_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK7
        BI_XLATE_MASK7 = 0x111c
        BI_XLATE_MASK7_BI_XLATE_MASK7 = 0xffffff
        BI_XLATE_MASK7_BI_XLATE_MASK7_OFFSET = 0
        BI_XLATE_MASK7_BI_XLATE_MASK7_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK8
        BI_XLATE_MASK8 = 0x1120
        BI_XLATE_MASK8_BI_XLATE_MASK8 = 0xffffff
        BI_XLATE_MASK8_BI_XLATE_MASK8_OFFSET = 0
        BI_XLATE_MASK8_BI_XLATE_MASK8_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK9
        BI_XLATE_MASK9 = 0x1124
        BI_XLATE_MASK9_BI_XLATE_MASK9 = 0xffffff
        BI_XLATE_MASK9_BI_XLATE_MASK9_OFFSET = 0
        BI_XLATE_MASK9_BI_XLATE_MASK9_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK10
        BI_XLATE_MASK10 = 0x1128
        BI_XLATE_MASK10_BI_XLATE_MASK10 = 0xffffff
        BI_XLATE_MASK10_BI_XLATE_MASK10_OFFSET = 0
        BI_XLATE_MASK10_BI_XLATE_MASK10_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_MASK11
        BI_XLATE_MASK11 = 0x112c
        BI_XLATE_MASK11_BI_XLATE_MASK11 = 0xffffff
        BI_XLATE_MASK11_BI_XLATE_MASK11_OFFSET = 0
        BI_XLATE_MASK11_BI_XLATE_MASK11_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST0
        BI_XLATE_DEST0 = 0x1200
        BI_XLATE_DEST0_BI_XLATE_DEST0 = 0x1fffffff
        BI_XLATE_DEST0_BI_XLATE_DEST0_OFFSET = 0
        BI_XLATE_DEST0_BI_XLATE_DEST0_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST1
        BI_XLATE_DEST1 = 0x1204
        BI_XLATE_DEST1_BI_XLATE_DEST1 = 0x1fffffff
        BI_XLATE_DEST1_BI_XLATE_DEST1_OFFSET = 0
        BI_XLATE_DEST1_BI_XLATE_DEST1_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST2
        BI_XLATE_DEST2 = 0x1208
        BI_XLATE_DEST2_BI_XLATE_DEST2 = 0x1fffffff
        BI_XLATE_DEST2_BI_XLATE_DEST2_OFFSET = 0
        BI_XLATE_DEST2_BI_XLATE_DEST2_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST3
        BI_XLATE_DEST3 = 0x120c
        BI_XLATE_DEST3_BI_XLATE_DEST3 = 0x1fffffff
        BI_XLATE_DEST3_BI_XLATE_DEST3_OFFSET = 0
        BI_XLATE_DEST3_BI_XLATE_DEST3_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST4
        BI_XLATE_DEST4 = 0x1210
        BI_XLATE_DEST4_BI_XLATE_DEST4 = 0x1fffffff
        BI_XLATE_DEST4_BI_XLATE_DEST4_OFFSET = 0
        BI_XLATE_DEST4_BI_XLATE_DEST4_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST5
        BI_XLATE_DEST5 = 0x1214
        BI_XLATE_DEST5_BI_XLATE_DEST5 = 0x1fffffff
        BI_XLATE_DEST5_BI_XLATE_DEST5_OFFSET = 0
        BI_XLATE_DEST5_BI_XLATE_DEST5_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST6
        BI_XLATE_DEST6 = 0x1218
        BI_XLATE_DEST6_BI_XLATE_DEST6 = 0x1fffffff
        BI_XLATE_DEST6_BI_XLATE_DEST6_OFFSET = 0
        BI_XLATE_DEST6_BI_XLATE_DEST6_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST7
        BI_XLATE_DEST7 = 0x121c
        BI_XLATE_DEST7_BI_XLATE_DEST7 = 0x1fffffff
        BI_XLATE_DEST7_BI_XLATE_DEST7_OFFSET = 0
        BI_XLATE_DEST7_BI_XLATE_DEST7_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST8
        BI_XLATE_DEST8 = 0x1220
        BI_XLATE_DEST8_BI_XLATE_DEST8 = 0x1fffffff
        BI_XLATE_DEST8_BI_XLATE_DEST8_OFFSET = 0
        BI_XLATE_DEST8_BI_XLATE_DEST8_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST9
        BI_XLATE_DEST9 = 0x1224
        BI_XLATE_DEST9_BI_XLATE_DEST9 = 0x1fffffff
        BI_XLATE_DEST9_BI_XLATE_DEST9_OFFSET = 0
        BI_XLATE_DEST9_BI_XLATE_DEST9_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST10
        BI_XLATE_DEST10 = 0x1228
        BI_XLATE_DEST10_BI_XLATE_DEST10 = 0x1fffffff
        BI_XLATE_DEST10_BI_XLATE_DEST10_OFFSET = 0
        BI_XLATE_DEST10_BI_XLATE_DEST10_RESET = 0x0
        # Definitions for BI_BI::BI_XLATE_DEST11
        BI_XLATE_DEST11 = 0x122c
        BI_XLATE_DEST11_BI_XLATE_DEST11 = 0x1fffffff
        BI_XLATE_DEST11_BI_XLATE_DEST11_OFFSET = 0
        BI_XLATE_DEST11_BI_XLATE_DEST11_RESET = 0x0
        # Definitions for BI_BI::BI_ADDR_PAGE_DBG
        BI_ADDR_PAGE_DBG = 0x21c
        BI_ADDR_PAGE_DBG_BI_ADDR_PAGE_DBG = 0xffffffff
        BI_ADDR_PAGE_DBG_BI_ADDR_PAGE_DBG_OFFSET = 0
        BI_ADDR_PAGE_DBG_BI_ADDR_PAGE_DBG_RESET = 0x0
        # Definitions for BI_BI::BI_EVENT_CSR
        BI_EVENT_CSR = 0xcc
        BI_EVENT_CSR_BI_EVENT_CSR = 0xffffffff
        BI_EVENT_CSR_BI_EVENT_CSR_OFFSET = 0
        BI_EVENT_CSR_BI_EVENT_CSR_RESET = 0x0
        # Definitions for BI_BI::BI_IC_EVENT_CTRL
        BI_IC_EVENT_CTRL = 0xd0
        BI_IC_EVENT_CTRL_BI_IC_EVENT_CTRL = 0xffffffff
        BI_IC_EVENT_CTRL_BI_IC_EVENT_CTRL_OFFSET = 0
        BI_IC_EVENT_CTRL_BI_IC_EVENT_CTRL_RESET = 0x0
        # Definitions for BI_BI::BI_BP_EVENT_CTRL
        BI_BP_EVENT_CTRL = 0xd4
        BI_BP_EVENT_CTRL_BI_BP_EVENT_CTRL = 0xffffffff
        BI_BP_EVENT_CTRL_BI_BP_EVENT_CTRL_OFFSET = 0
        BI_BP_EVENT_CTRL_BI_BP_EVENT_CTRL_RESET = 0x0
        # Definitions for BI_BI::BI_IC_EVENT_LPBK
        BI_IC_EVENT_LPBK = 0xd8
        BI_IC_EVENT_LPBK_BI_IC_EVENT_LPBK = 0xffffffff
        BI_IC_EVENT_LPBK_BI_IC_EVENT_LPBK_OFFSET = 0
        BI_IC_EVENT_LPBK_BI_IC_EVENT_LPBK_RESET = 0x0
        # Definitions for BI_BI::BI_BP_EVENT_LPBK
        BI_BP_EVENT_LPBK = 0xdc
        BI_BP_EVENT_LPBK_BI_BP_EVENT_LPBK = 0xffffffff
        BI_BP_EVENT_LPBK_BI_BP_EVENT_LPBK_OFFSET = 0
        BI_BP_EVENT_LPBK_BI_BP_EVENT_LPBK_RESET = 0x0
    class DPIN96_IC : #ICSys
        # Definitions for ICSys_ICSys::IC_RST
        IC_RST = 0x100000
        IC_RST_IC_RST_GLB = 0x1
        IC_RST_IC_RST_GLB_OFFSET = 0
        IC_RST_IC_RST_GLB_RESET = 0x0
        IC_RST_IC_RST_IC = 0x2
        IC_RST_IC_RST_IC_OFFSET = 1
        IC_RST_IC_RST_IC_RESET = 0x0
        IC_RST_IC_RST_PG = 0x4
        IC_RST_IC_RST_PG_OFFSET = 2
        IC_RST_IC_RST_PG_RESET = 0x0
        IC_RST_IC_RST_PE = 0x8
        IC_RST_IC_RST_PE_OFFSET = 3
        IC_RST_IC_RST_PE_RESET = 0x0
        IC_RST_IC_RST_ANLG = 0x10
        IC_RST_IC_RST_ANLG_OFFSET = 4
        IC_RST_IC_RST_ANLG_RESET = 0x0
        IC_RST_IC_RST_EEPROM = 0x20
        IC_RST_IC_RST_EEPROM_OFFSET = 5
        IC_RST_IC_RST_EEPROM_RESET = 0x0
        IC_RST_IC_DISABLE_PCLK = 0x10000
        IC_RST_IC_DISABLE_PCLK_OFFSET = 16
        IC_RST_IC_DISABLE_PCLK_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_CH_REG
        IC_CH_REG = 0x100004
        IC_CH_REG_IC_CH_REG = 0x1fff
        IC_CH_REG_IC_CH_REG_OFFSET = 0
        IC_CH_REG_IC_CH_REG_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_PG_STRT
        IC_PG_STRT = 0x100008
        IC_PG_STRT_IC_PG_STRT = 0x1
        IC_PG_STRT_IC_PG_STRT_OFFSET = 0
        IC_PG_STRT_IC_PG_STRT_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_PG_STOP
        IC_PG_STOP = 0x10000c
        IC_PG_STOP_IC_PG_STOP = 0x1
        IC_PG_STOP_IC_PG_STOP_OFFSET = 0
        IC_PG_STOP_IC_PG_STOP_RESET = 0x0
        # Definitions for ICSys_ICSys::ANS_ADC_DAT
        ANS_ADC_DAT = 0x100040
        ANS_ADC_DAT_ANS_ADC_DAT = 0xffff
        ANS_ADC_DAT_ANS_ADC_DAT_OFFSET = 0
        ANS_ADC_DAT_ANS_ADC_DAT_RESET = 0x0
        # Definitions for ICSys_ICSys::ANS_ADC_STRT
        ANS_ADC_STRT = 0x100044
        ANS_ADC_STRT_ANS_ADC_STRT = 0x1
        ANS_ADC_STRT_ANS_ADC_STRT_OFFSET = 0
        ANS_ADC_STRT_ANS_ADC_STRT_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_ADC_CSR
        IC_ADC_CSR = 0x100020
        IC_ADC_CSR_CNV_START_CAL_BUSY = 0x1
        IC_ADC_CSR_CNV_START_CAL_BUSY_OFFSET = 0
        IC_ADC_CSR_CNV_START_CAL_BUSY_RESET = 0x0
        IC_ADC_CSR_START_DMA_DMA_BUSY = 0x2
        IC_ADC_CSR_START_DMA_DMA_BUSY_OFFSET = 1
        IC_ADC_CSR_START_DMA_DMA_BUSY_RESET = 0x0
        IC_ADC_CSR_SELECT_DIAG_DATA = 0x4
        IC_ADC_CSR_SELECT_DIAG_DATA_OFFSET = 2
        IC_ADC_CSR_SELECT_DIAG_DATA_RESET = 0x0
        IC_ADC_CSR_RESET_CAL_OPERATION = 0x8
        IC_ADC_CSR_RESET_CAL_OPERATION_OFFSET = 3
        IC_ADC_CSR_RESET_CAL_OPERATION_RESET = 0x0
        IC_ADC_CSR_FIFO_STATUS = 0xff0
        IC_ADC_CSR_FIFO_STATUS_OFFSET = 4
        IC_ADC_CSR_FIFO_STATUS_RESET = 0x0
        IC_ADC_CSR_FIFO_FULL = 0x1000
        IC_ADC_CSR_FIFO_FULL_OFFSET = 12
        IC_ADC_CSR_FIFO_FULL_RESET = 0x0
        IC_ADC_CSR_FIFO_EMPTY = 0x2000
        IC_ADC_CSR_FIFO_EMPTY_OFFSET = 13
        IC_ADC_CSR_FIFO_EMPTY_RESET = 0x0
        IC_ADC_CSR_FIFO_OVERFLOW = 0x4000
        IC_ADC_CSR_FIFO_OVERFLOW_OFFSET = 14
        IC_ADC_CSR_FIFO_OVERFLOW_RESET = 0x0
        IC_ADC_CSR_FIFO_UNDERFLOW = 0x8000
        IC_ADC_CSR_FIFO_UNDERFLOW_OFFSET = 15
        IC_ADC_CSR_FIFO_UNDERFLOW_RESET = 0x0
        IC_ADC_CSR_CONV_SEQ_STATES = 0xf0000
        IC_ADC_CSR_CONV_SEQ_STATES_OFFSET = 16
        IC_ADC_CSR_CONV_SEQ_STATES_RESET = 0x0
        IC_ADC_CSR_DMA_SEQ_STATES = 0x1f00000
        IC_ADC_CSR_DMA_SEQ_STATES_OFFSET = 20
        IC_ADC_CSR_DMA_SEQ_STATES_RESET = 0x0
        IC_ADC_CSR_IC_ADC_CSR_27_25 = 0xe000000
        IC_ADC_CSR_IC_ADC_CSR_27_25_OFFSET = 25
        IC_ADC_CSR_IC_ADC_CSR_27_25_RESET = 0x0
        IC_ADC_CSR_ADC_BUSY_ERROR = 0x10000000
        IC_ADC_CSR_ADC_BUSY_ERROR_OFFSET = 28
        IC_ADC_CSR_ADC_BUSY_ERROR_RESET = 0x0
        IC_ADC_CSR_IC_ADC_CSR_31_29 = 0xe0000000
        IC_ADC_CSR_IC_ADC_CSR_31_29_OFFSET = 29
        IC_ADC_CSR_IC_ADC_CSR_31_29_RESET = 0x0
        # Definitions for ICSys_ICSys::ANS_ADC_IN_RLY_CNTL
        ANS_ADC_IN_RLY_CNTL = 0x100050
        ANS_ADC_IN_RLY_CNTL_ANS_ADC_IN_RLY_CNTL = 0xffffff
        ANS_ADC_IN_RLY_CNTL_ANS_ADC_IN_RLY_CNTL_OFFSET = 0
        ANS_ADC_IN_RLY_CNTL_ANS_ADC_IN_RLY_CNTL_RESET = 0x0
        # Definitions for ICSys_ICSys::ANS_ADC_CAL_RLY_CNTL
        ANS_ADC_CAL_RLY_CNTL = 0x100054
        ANS_ADC_CAL_RLY_CNTL_ANS_ADC_CAL_RLY_CNTL = 0xffff
        ANS_ADC_CAL_RLY_CNTL_ANS_ADC_CAL_RLY_CNTL_OFFSET = 0
        ANS_ADC_CAL_RLY_CNTL_ANS_ADC_CAL_RLY_CNTL_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_SRDS_BSY
        IC_SRDS_BSY = 0x10008c
        IC_SRDS_BSY_IC_SRDS_BSY = 0x3f
        IC_SRDS_BSY_IC_SRDS_BSY_OFFSET = 0
        IC_SRDS_BSY_IC_SRDS_BSY_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_INV
        IC_INV = 0x100090
        IC_INV_IC_INV = 0x1
        IC_INV_IC_INV_OFFSET = 0
        IC_INV_IC_INV_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_PE_GRP_SEL
        IC_PE_GRP_SEL = 0x100094
        IC_PE_GRP_SEL_IC_PE_GRP_SEL = 0xf
        IC_PE_GRP_SEL_IC_PE_GRP_SEL_OFFSET = 0
        IC_PE_GRP_SEL_IC_PE_GRP_SEL_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_SF_PIPE_DPTH
        IC_SF_PIPE_DPTH = 0x100084
        IC_SF_PIPE_DPTH_IC_SF_PIPE_DPTH = 0x1ffffff
        IC_SF_PIPE_DPTH_IC_SF_PIPE_DPTH_OFFSET = 0
        IC_SF_PIPE_DPTH_IC_SF_PIPE_DPTH_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_SF_BRD_LOOP_EN
        IC_SF_BRD_LOOP_EN = 0x100088
        IC_SF_BRD_LOOP_EN_IC_SF_BRD_LOOP_EN = 0x3f
        IC_SF_BRD_LOOP_EN_IC_SF_BRD_LOOP_EN_OFFSET = 0
        IC_SF_BRD_LOOP_EN_IC_SF_BRD_LOOP_EN_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TIMER1
        IC_TIMER1 = 0x1004a0
        IC_TIMER1_IC_TIMER1 = 0xffffffff
        IC_TIMER1_IC_TIMER1_OFFSET = 0
        IC_TIMER1_IC_TIMER1_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TIMER2
        IC_TIMER2 = 0x1004a4
        IC_TIMER2_IC_TIMER2 = 0xffffffff
        IC_TIMER2_IC_TIMER2_OFFSET = 0
        IC_TIMER2_IC_TIMER2_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TIMER3
        IC_TIMER3 = 0x1004a8
        IC_TIMER3_IC_TIMER3 = 0xffffffff
        IC_TIMER3_IC_TIMER3_OFFSET = 0
        IC_TIMER3_IC_TIMER3_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TIMER3_RST
        IC_TIMER3_RST = 0x1004b8
        IC_TIMER3_RST_IC_TIMER3_RST = 0x1
        IC_TIMER3_RST_IC_TIMER3_RST_OFFSET = 0
        IC_TIMER3_RST_IC_TIMER3_RST_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_SEL_A
        IC_TMU_SEL_A = 0x100100
        IC_TMU_SEL_A_IC_TMU_SEL_A = 0xffffffff
        IC_TMU_SEL_A_IC_TMU_SEL_A_OFFSET = 0
        IC_TMU_SEL_A_IC_TMU_SEL_A_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_SEL_B
        IC_TMU_SEL_B = 0x100104
        IC_TMU_SEL_B_IC_TMU_SEL_B = 0xffffffff
        IC_TMU_SEL_B_IC_TMU_SEL_B_OFFSET = 0
        IC_TMU_SEL_B_IC_TMU_SEL_B_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_FC_VALUE
        IC_TMU_FC_VALUE = 0x100108
        IC_TMU_FC_VALUE_IC_TMU_FC_VALUE = 0xffffffff
        IC_TMU_FC_VALUE_IC_TMU_FC_VALUE_OFFSET = 0
        IC_TMU_FC_VALUE_IC_TMU_FC_VALUE_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_FC_RANGE
        IC_TMU_FC_RANGE = 0x10010c
        IC_TMU_FC_RANGE_IC_TMU_FC_RANGE = 0xffffffff
        IC_TMU_FC_RANGE_IC_TMU_FC_RANGE_OFFSET = 0
        IC_TMU_FC_RANGE_IC_TMU_FC_RANGE_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_FC_STATUS
        IC_TMU_FC_STATUS = 0x100110
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY = 0x1
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY_OFFSET = 0
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY_RESET = 0x0
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW = 0x2
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW_OFFSET = 1
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW_RESET = 0x0
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE = 0x4
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE_OFFSET = 2
        IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_FC_START
        IC_TMU_FC_START = 0x100114
        IC_TMU_FC_START_IC_TMU_FC_START_START = 0x1
        IC_TMU_FC_START_IC_TMU_FC_START_START_OFFSET = 0
        IC_TMU_FC_START_IC_TMU_FC_START_START_RESET = 0x0
        IC_TMU_FC_START_IC_TMU_FC_START_TRIG_DETERMINE = 0x6
        IC_TMU_FC_START_IC_TMU_FC_START_TRIG_DETERMINE_OFFSET = 1
        IC_TMU_FC_START_IC_TMU_FC_START_TRIG_DETERMINE_RESET = 0x0
        IC_TMU_FC_START_IC_TMU_FC_START_TRIGGER = 0x8
        IC_TMU_FC_START_IC_TMU_FC_START_TRIGGER_OFFSET = 3
        IC_TMU_FC_START_IC_TMU_FC_START_TRIGGER_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_INTC_STATUS
        IC_TMU_INTC_STATUS = 0x100118
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY = 0x1
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY_OFFSET = 0
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY_RESET = 0x0
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW = 0x2
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW_OFFSET = 1
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW_RESET = 0x0
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE = 0x4
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE_OFFSET = 2
        IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_INTC_START
        IC_TMU_INTC_START = 0x10011c
        IC_TMU_INTC_START_IC_TMU_INTC_START_START = 0x1
        IC_TMU_INTC_START_IC_TMU_INTC_START_START_OFFSET = 0
        IC_TMU_INTC_START_IC_TMU_INTC_START_START_RESET = 0x0
        IC_TMU_INTC_START_IC_TMU_INTC_START_TRIG_DETERMINE = 0x6
        IC_TMU_INTC_START_IC_TMU_INTC_START_TRIG_DETERMINE_OFFSET = 1
        IC_TMU_INTC_START_IC_TMU_INTC_START_TRIG_DETERMINE_RESET = 0x0
        IC_TMU_INTC_START_IC_TMU_INTC_START_TRIGGER = 0x8
        IC_TMU_INTC_START_IC_TMU_INTC_START_TRIGGER_OFFSET = 3
        IC_TMU_INTC_START_IC_TMU_INTC_START_TRIGGER_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_TMU_INTC_VALUE
        IC_TMU_INTC_VALUE = 0x100120
        IC_TMU_INTC_VALUE_IC_TMU_INTC_VALUE = 0xffffffff
        IC_TMU_INTC_VALUE_IC_TMU_INTC_VALUE_OFFSET = 0
        IC_TMU_INTC_VALUE_IC_TMU_INTC_VALUE_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_GSF_COLLECTOR_CSR
        IC_GSF_COLLECTOR_CSR = 0x100080
        IC_GSF_COLLECTOR_CSR_IC_GSF_COLLECTOR_CSR = 0x3f
        IC_GSF_COLLECTOR_CSR_IC_GSF_COLLECTOR_CSR_OFFSET = 0
        IC_GSF_COLLECTOR_CSR_IC_GSF_COLLECTOR_CSR_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_OMNI_URAM_INIT_CSR
        IC_OMNI_URAM_INIT_CSR = 0x100500
        IC_OMNI_URAM_INIT_CSR_IC_OMNI_URAM_INIT_CSR = 0x3ff
        IC_OMNI_URAM_INIT_CSR_IC_OMNI_URAM_INIT_CSR_OFFSET = 0
        IC_OMNI_URAM_INIT_CSR_IC_OMNI_URAM_INIT_CSR_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_COUNT_LOCAL_SF_OMNI0
        IC_COUNT_LOCAL_SF_OMNI0 = 0x100070
        IC_COUNT_LOCAL_SF_OMNI0_IC_COUNT_LOCAL_SF_OMNI0 = 0xffffffff
        IC_COUNT_LOCAL_SF_OMNI0_IC_COUNT_LOCAL_SF_OMNI0_OFFSET = 0
        IC_COUNT_LOCAL_SF_OMNI0_IC_COUNT_LOCAL_SF_OMNI0_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_COUNT_LOCAL_SF_OMNI1
        IC_COUNT_LOCAL_SF_OMNI1 = 0x100074
        IC_COUNT_LOCAL_SF_OMNI1_IC_COUNT_LOCAL_SF_OMNI1 = 0xffffffff
        IC_COUNT_LOCAL_SF_OMNI1_IC_COUNT_LOCAL_SF_OMNI1_OFFSET = 0
        IC_COUNT_LOCAL_SF_OMNI1_IC_COUNT_LOCAL_SF_OMNI1_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_COUNT_LOCAL_SF
        IC_COUNT_LOCAL_SF = 0x100078
        IC_COUNT_LOCAL_SF_IC_COUNT_LOCAL_SF = 0xffffffff
        IC_COUNT_LOCAL_SF_IC_COUNT_LOCAL_SF_OFFSET = 0
        IC_COUNT_LOCAL_SF_IC_COUNT_LOCAL_SF_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_COUNT_GLOBAL_SF
        IC_COUNT_GLOBAL_SF = 0x10007c
        IC_COUNT_GLOBAL_SF_IC_COUNT_GLOBAL_SF = 0xffffffff
        IC_COUNT_GLOBAL_SF_IC_COUNT_GLOBAL_SF_OFFSET = 0
        IC_COUNT_GLOBAL_SF_IC_COUNT_GLOBAL_SF_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_DELAY_EN
        IC_DELAY_EN = 0x100130
        IC_DELAY_EN_IC_DELAY_EN = 0x7ff
        IC_DELAY_EN_IC_DELAY_EN_OFFSET = 0
        IC_DELAY_EN_IC_DELAY_EN_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_EVENT_GLOBAL_CSR
        IC_EVENT_GLOBAL_CSR = 0x100200
        IC_EVENT_GLOBAL_CSR_IC_EVENT_GLOBAL_CSR = 0xffffffff
        IC_EVENT_GLOBAL_CSR_IC_EVENT_GLOBAL_CSR_OFFSET = 0
        IC_EVENT_GLOBAL_CSR_IC_EVENT_GLOBAL_CSR_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_EVENT_GLOBAL_STAT
        IC_EVENT_GLOBAL_STAT = 0x100204
        IC_EVENT_GLOBAL_STAT_IC_EVENT_GLOBAL_STAT = 0xffffffff
        IC_EVENT_GLOBAL_STAT_IC_EVENT_GLOBAL_STAT_OFFSET = 0
        IC_EVENT_GLOBAL_STAT_IC_EVENT_GLOBAL_STAT_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_EVENT_GLOBAL_STAT_1
        IC_EVENT_GLOBAL_STAT_1 = 0x100220
        IC_EVENT_GLOBAL_STAT_1_IC_EVENT_GLOBAL_STAT_1 = 0xffffffff
        IC_EVENT_GLOBAL_STAT_1_IC_EVENT_GLOBAL_STAT_1_OFFSET = 0
        IC_EVENT_GLOBAL_STAT_1_IC_EVENT_GLOBAL_STAT_1_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_BI_EVENT_IN_CTRL
        IC_BI_EVENT_IN_CTRL = 0x100208
        IC_BI_EVENT_IN_CTRL_IC_BI_EVENT_IN_CTRL = 0xffffffff
        IC_BI_EVENT_IN_CTRL_IC_BI_EVENT_IN_CTRL_OFFSET = 0
        IC_BI_EVENT_IN_CTRL_IC_BI_EVENT_IN_CTRL_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_BI_EVENT_OUT_CTRL
        IC_BI_EVENT_OUT_CTRL = 0x10020c
        IC_BI_EVENT_OUT_CTRL_IC_BI_EVENT_OUT_CTRL = 0xffffffff
        IC_BI_EVENT_OUT_CTRL_IC_BI_EVENT_OUT_CTRL_OFFSET = 0
        IC_BI_EVENT_OUT_CTRL_IC_BI_EVENT_OUT_CTRL_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_VMC0_EVENT_IO_CTRL
        IC_VMC0_EVENT_IO_CTRL = 0x100210
        IC_VMC0_EVENT_IO_CTRL_IC_VMC0_EVENT_IO_CTRL = 0xffffffff
        IC_VMC0_EVENT_IO_CTRL_IC_VMC0_EVENT_IO_CTRL_OFFSET = 0
        IC_VMC0_EVENT_IO_CTRL_IC_VMC0_EVENT_IO_CTRL_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_VMC0_EVENT_IO_CTRL_1
        IC_VMC0_EVENT_IO_CTRL_1 = 0x100214
        IC_VMC0_EVENT_IO_CTRL_1_IC_VMC0_EVENT_IO_CTRL_1 = 0xffffffff
        IC_VMC0_EVENT_IO_CTRL_1_IC_VMC0_EVENT_IO_CTRL_1_OFFSET = 0
        IC_VMC0_EVENT_IO_CTRL_1_IC_VMC0_EVENT_IO_CTRL_1_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_VMC1_EVENT_IO_CTRL
        IC_VMC1_EVENT_IO_CTRL = 0x100218
        IC_VMC1_EVENT_IO_CTRL_IC_VMC1_EVENT_IO_CTRL = 0xffffffff
        IC_VMC1_EVENT_IO_CTRL_IC_VMC1_EVENT_IO_CTRL_OFFSET = 0
        IC_VMC1_EVENT_IO_CTRL_IC_VMC1_EVENT_IO_CTRL_RESET = 0x0
        # Definitions for ICSys_ICSys::IC_VMC1_EVENT_IO_CTRL_1
        IC_VMC1_EVENT_IO_CTRL_1 = 0x10021c
        IC_VMC1_EVENT_IO_CTRL_1_IC_VMC1_EVENT_IO_CTRL_1 = 0xffffffff
        IC_VMC1_EVENT_IO_CTRL_1_IC_VMC1_EVENT_IO_CTRL_1_OFFSET = 0
        IC_VMC1_EVENT_IO_CTRL_1_IC_VMC1_EVENT_IO_CTRL_1_RESET = 0x0
 
        #class DPIN96_IC : #ICVPM
        # Definitions for ICVPM_ICVPM::IC_VP_MAP_RAM
        IC_VP_MAP_RAM = 0x120000
        IC_VP_MAP_RAM_IC_VP_MAP_RAM = 0xffffff
        IC_VP_MAP_RAM_IC_VP_MAP_RAM_OFFSET = 0
        IC_VP_MAP_RAM_IC_VP_MAP_RAM_RESET = 0x0
        # Definitions for ICVPM_ICVPM::IC_VP_MAP_RAM1
        IC_VP_MAP_RAM1 = 0x128000
        IC_VP_MAP_RAM1_IC_VP_MAP_RAM1 = 0xffffff
        IC_VP_MAP_RAM1_IC_VP_MAP_RAM1_OFFSET = 0
        IC_VP_MAP_RAM1_IC_VP_MAP_RAM1_RESET = 0x0
        # Definitions for ICVPM_ICVPM::IC_VP_MAP_RAM2
        IC_VP_MAP_RAM2 = 0x130000
        IC_VP_MAP_RAM2_IC_VP_MAP_RAM2 = 0xffffff
        IC_VP_MAP_RAM2_IC_VP_MAP_RAM2_OFFSET = 0
        IC_VP_MAP_RAM2_IC_VP_MAP_RAM2_RESET = 0x0
        # Definitions for ICVPM_ICVPM::IC_VP_MAP_RAM3
        IC_VP_MAP_RAM3 = 0x138000
        IC_VP_MAP_RAM3_IC_VP_MAP_RAM3 = 0xffffff
        IC_VP_MAP_RAM3_IC_VP_MAP_RAM3_OFFSET = 0
        IC_VP_MAP_RAM3_IC_VP_MAP_RAM3_RESET = 0x0
 
        #class DPIN96_IC : #ICEPP
        # Definitions for ICEPP_ICEPP::IC_EE_RD_DATA
        IC_EE_RD_DATA = 0x140000
        IC_EE_RD_DATA_IC_EE_RD_DATA = 0xffff
        IC_EE_RD_DATA_IC_EE_RD_DATA_OFFSET = 0
        IC_EE_RD_DATA_IC_EE_RD_DATA_RESET = 0x0
 
        #class DPIN96_IC : #ICHA
        # Definitions for ICHA_ICHA::IC_EE_ADDR
        IC_EE_ADDR = 0x150008
        IC_EE_ADDR_IC_EE_ADDR = 0x3fffff
        IC_EE_ADDR_IC_EE_ADDR_OFFSET = 0
        IC_EE_ADDR_IC_EE_ADDR_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_EE_DATA
        IC_EE_DATA = 0x150010
        IC_EE_DATA_IC_EE_DATA = 0xffff
        IC_EE_DATA_IC_EE_DATA_OFFSET = 0
        IC_EE_DATA_IC_EE_DATA_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_PE_CNT
        IC_PE_CNT = 0x150018
        IC_PE_CNT_IC_PE_CNT = 0xffffffff
        IC_PE_CNT_IC_PE_CNT_OFFSET = 0
        IC_PE_CNT_IC_PE_CNT_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_PMU_I_RNG
        IC_PMU_I_RNG = 0x150040
        IC_PMU_I_RNG_IC_PMU_I_RNG = 0xff
        IC_PMU_I_RNG_IC_PMU_I_RNG_OFFSET = 0
        IC_PMU_I_RNG_IC_PMU_I_RNG_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_PMU_V_RNG
        IC_PMU_V_RNG = 0x150048
        IC_PMU_V_RNG_IC_PMU_V_RNG = 0xfff
        IC_PMU_V_RNG_IC_PMU_V_RNG_OFFSET = 0
        IC_PMU_V_RNG_IC_PMU_V_RNG_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_PMU_CFG
        IC_PMU_CFG = 0x150050
        IC_PMU_CFG_IC_PMU_CFG = 0x1fff
        IC_PMU_CFG_IC_PMU_CFG_OFFSET = 0
        IC_PMU_CFG_IC_PMU_CFG_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_PMU_SEL
        IC_PMU_SEL = 0x150058
        IC_PMU_SEL_IC_PMU_SEL = 0x7f
        IC_PMU_SEL_IC_PMU_SEL_OFFSET = 0
        IC_PMU_SEL_IC_PMU_SEL_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_SCOP_TP1
        IC_SCOP_TP1 = 0x150070
        IC_SCOP_TP1_IC_SCOP_TP1 = 0xffffffff
        IC_SCOP_TP1_IC_SCOP_TP1_OFFSET = 0
        IC_SCOP_TP1_IC_SCOP_TP1_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_SCOP_TP2
        IC_SCOP_TP2 = 0x150078
        IC_SCOP_TP2_IC_SCOP_TP2 = 0xffffffff
        IC_SCOP_TP2_IC_SCOP_TP2_OFFSET = 0
        IC_SCOP_TP2_IC_SCOP_TP2_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_BUS_CFG
        IC_BUS_CFG = 0x150000
        IC_BUS_CFG_IC_BUS_CFG = 0x3ff
        IC_BUS_CFG_IC_BUS_CFG_OFFSET = 0
        IC_BUS_CFG_IC_BUS_CFG_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_EE_SEC
        IC_EE_SEC = 0x150080
        IC_EE_SEC_IC_EE_SEC = 0xffffffff
        IC_EE_SEC_IC_EE_SEC_OFFSET = 0
        IC_EE_SEC_IC_EE_SEC_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_EE_SEC_STRT
        IC_EE_SEC_STRT = 0x150088
        IC_EE_SEC_STRT_IC_EE_SEC_STRT = 0x3fffff
        IC_EE_SEC_STRT_IC_EE_SEC_STRT_OFFSET = 0
        IC_EE_SEC_STRT_IC_EE_SEC_STRT_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_EE_SEC_SZ
        IC_EE_SEC_SZ = 0x150090
        IC_EE_SEC_SZ_IC_EE_SEC_SZ = 0x3fffff
        IC_EE_SEC_SZ_IC_EE_SEC_SZ_OFFSET = 0
        IC_EE_SEC_SZ_IC_EE_SEC_SZ_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_REV
        IC_REV = 0x150020
        IC_REV_IC_REV = 0xffffffff
        IC_REV_IC_REV_OFFSET = 0
        IC_REV_IC_REV_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_FW_REV
        IC_FW_REV = 0x150024
        IC_FW_REV_IC_FW_REV = 0xffffff
        IC_FW_REV_IC_FW_REV_OFFSET = 0
        IC_FW_REV_IC_FW_REV_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_SCRAM_REMAP_VALUE
        IC_DCM_SCRAM_REMAP_VALUE = 0x150100
        IC_DCM_SCRAM_REMAP_VALUE_IC_DCM_SCRAM_REMAP_VALUE = 0x3f
        IC_DCM_SCRAM_REMAP_VALUE_IC_DCM_SCRAM_REMAP_VALUE_OFFSET = 0
        IC_DCM_SCRAM_REMAP_VALUE_IC_DCM_SCRAM_REMAP_VALUE_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_SCRAM_REMAP_VALUE2
        IC_DCM_SCRAM_REMAP_VALUE2 = 0x150800
        IC_DCM_SCRAM_REMAP_VALUE2_IC_DCM_SCRAM_REMAP_VALUE2 = 0x3f
        IC_DCM_SCRAM_REMAP_VALUE2_IC_DCM_SCRAM_REMAP_VALUE2_OFFSET = 0
        IC_DCM_SCRAM_REMAP_VALUE2_IC_DCM_SCRAM_REMAP_VALUE2_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_TRANSFER_CSR0
        IC_DCM_TRANSFER_CSR0 = 0x1501a0
        IC_DCM_TRANSFER_CSR0_IC_DCM_TRANSFER_CSR0 = 0xffffffff
        IC_DCM_TRANSFER_CSR0_IC_DCM_TRANSFER_CSR0_OFFSET = 0
        IC_DCM_TRANSFER_CSR0_IC_DCM_TRANSFER_CSR0_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_SCRAM_CSR0
        IC_DCM_SCRAM_CSR0 = 0x150180
        IC_DCM_SCRAM_CSR0_IC_DCM_SCRAM_CSR0 = 0x3fff
        IC_DCM_SCRAM_CSR0_IC_DCM_SCRAM_CSR0_OFFSET = 0
        IC_DCM_SCRAM_CSR0_IC_DCM_SCRAM_CSR0_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_SCRAM_CSR1
        IC_DCM_SCRAM_CSR1 = 0x150184
        IC_DCM_SCRAM_CSR1_IC_DCM_SCRAM_CSR1 = 0x3ff
        IC_DCM_SCRAM_CSR1_IC_DCM_SCRAM_CSR1_OFFSET = 0
        IC_DCM_SCRAM_CSR1_IC_DCM_SCRAM_CSR1_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_SCRAM_PSB_ENABLE
        IC_DCM_SCRAM_PSB_ENABLE = 0x150188
        IC_DCM_SCRAM_PSB_ENABLE_IC_DCM_SCRAM_PSB_ENABLE = 0xffffffff
        IC_DCM_SCRAM_PSB_ENABLE_IC_DCM_SCRAM_PSB_ENABLE_OFFSET = 0
        IC_DCM_SCRAM_PSB_ENABLE_IC_DCM_SCRAM_PSB_ENABLE_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_SCRAM_PSB_ENABLE2
        IC_DCM_SCRAM_PSB_ENABLE2 = 0x15018c
        IC_DCM_SCRAM_PSB_ENABLE2_IC_DCM_SCRAM_PSB_ENABLE2 = 0xffffffff
        IC_DCM_SCRAM_PSB_ENABLE2_IC_DCM_SCRAM_PSB_ENABLE2_OFFSET = 0
        IC_DCM_SCRAM_PSB_ENABLE2_IC_DCM_SCRAM_PSB_ENABLE2_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_SCRAM_XFER_LENGTH
        IC_DCM_SCRAM_XFER_LENGTH = 0x150190
        IC_DCM_SCRAM_XFER_LENGTH_IC_DCM_SCRAM_XFER_LENGTH = 0xfff80
        IC_DCM_SCRAM_XFER_LENGTH_IC_DCM_SCRAM_XFER_LENGTH_OFFSET = 7
        IC_DCM_SCRAM_XFER_LENGTH_IC_DCM_SCRAM_XFER_LENGTH_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_DCM_SCRAM_CURR_LENGTH
        IC_DCM_SCRAM_CURR_LENGTH = 0x150194
        IC_DCM_SCRAM_CURR_LENGTH_IC_DCM_SCRAM_CURR_LENGTH = 0xfff80
        IC_DCM_SCRAM_CURR_LENGTH_IC_DCM_SCRAM_CURR_LENGTH_OFFSET = 7
        IC_DCM_SCRAM_CURR_LENGTH_IC_DCM_SCRAM_CURR_LENGTH_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_MASTER_CRC32
        IC_MASTER_CRC32 = 0x150198
        IC_MASTER_CRC32_IC_MASTER_CRC32 = 0xffffffff
        IC_MASTER_CRC32_IC_MASTER_CRC32_OFFSET = 0
        IC_MASTER_CRC32_IC_MASTER_CRC32_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_SIGNAL_ID
        IC_SIGNAL_ID = 0x150200
        IC_SIGNAL_ID_IC_SIGNAL_ID_VALUE = 0xfff
        IC_SIGNAL_ID_IC_SIGNAL_ID_VALUE_OFFSET = 0
        IC_SIGNAL_ID_IC_SIGNAL_ID_VALUE_RESET = 0x0
        IC_SIGNAL_ID_IC_SIGNAL_ID_NONE = 0x1000
        IC_SIGNAL_ID_IC_SIGNAL_ID_NONE_OFFSET = 12
        IC_SIGNAL_ID_IC_SIGNAL_ID_NONE_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_SITE_ID
        IC_SITE_ID = 0x150400
        IC_SITE_ID_IC_SITE_ID_VALUE = 0xff
        IC_SITE_ID_IC_SITE_ID_VALUE_OFFSET = 0
        IC_SITE_ID_IC_SITE_ID_VALUE_RESET = 0x0
        IC_SITE_ID_IC_SITE_ID_NONE = 0x100
        IC_SITE_ID_IC_SITE_ID_NONE_OFFSET = 8
        IC_SITE_ID_IC_SITE_ID_NONE_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_SITE_QUAL
        IC_SITE_QUAL = 0x150600
        IC_SITE_QUAL_IC_SITE_QUAL = 0xffffffff
        IC_SITE_QUAL_IC_SITE_QUAL_OFFSET = 0
        IC_SITE_QUAL_IC_SITE_QUAL_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_CH_ACTIVE
        IC_CH_ACTIVE = 0x150620
        IC_CH_ACTIVE_IC_CH_ACTIVE = 0xffffffff
        IC_CH_ACTIVE_IC_CH_ACTIVE_OFFSET = 0
        IC_CH_ACTIVE_IC_CH_ACTIVE_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_VPM_XFER_CONTROL
        IC_VPM_XFER_CONTROL = 0x150630
        IC_VPM_XFER_CONTROL_IC_VPM_XFER_CONTROL = 0x1
        IC_VPM_XFER_CONTROL_IC_VPM_XFER_CONTROL_OFFSET = 0
        IC_VPM_XFER_CONTROL_IC_VPM_XFER_CONTROL_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_VPM_XFER_DEST0
        IC_VPM_XFER_DEST0 = 0x150634
        IC_VPM_XFER_DEST0_IC_VPM_XFER_DEST0 = 0x7ffffc
        IC_VPM_XFER_DEST0_IC_VPM_XFER_DEST0_OFFSET = 2
        IC_VPM_XFER_DEST0_IC_VPM_XFER_DEST0_RESET = 0x0
        # Definitions for ICHA_ICHA::IC_VPM_XFER_DEST1
        IC_VPM_XFER_DEST1 = 0x150638
        IC_VPM_XFER_DEST1_IC_VPM_XFER_DEST1 = 0x7ffffc
        IC_VPM_XFER_DEST1_IC_VPM_XFER_DEST1_OFFSET = 2
        IC_VPM_XFER_DEST1_IC_VPM_XFER_DEST1_RESET = 0x0
 
        #class DPIN96_IC : #ICHB
        # Definitions for ICHB_ICHB::PE_LVL_DVH
        PE_LVL_DVH = 0x160000
        PE_LVL_DVH_PE_LVL_DVH = 0xffff
        PE_LVL_DVH_PE_LVL_DVH_OFFSET = 0
        PE_LVL_DVH_PE_LVL_DVH_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_DVL
        PE_LVL_DVL = 0x160004
        PE_LVL_DVL_PE_LVL_DVL = 0xffff
        PE_LVL_DVL_PE_LVL_DVL_OFFSET = 0
        PE_LVL_DVL_PE_LVL_DVL_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_VTT
        PE_LVL_VTT = 0x160008
        PE_LVL_VTT_PE_LVL_VTT = 0xffff
        PE_LVL_VTT_PE_LVL_VTT_OFFSET = 0
        PE_LVL_VTT_PE_LVL_VTT_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_CVA
        PE_LVL_CVA = 0x16000c
        PE_LVL_CVA_PE_LVL_CVA = 0xffff
        PE_LVL_CVA_PE_LVL_CVA_OFFSET = 0
        PE_LVL_CVA_PE_LVL_CVA_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_CVB
        PE_LVL_CVB = 0x160010
        PE_LVL_CVB_PE_LVL_CVB = 0xffff
        PE_LVL_CVB_PE_LVL_CVB_OFFSET = 0
        PE_LVL_CVB_PE_LVL_CVB_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_CVA_PPMU
        PE_LVL_CVA_PPMU = 0x160014
        PE_LVL_CVA_PPMU_PE_LVL_CVA_PPMU = 0xffff
        PE_LVL_CVA_PPMU_PE_LVL_CVA_PPMU_OFFSET = 0
        PE_LVL_CVA_PPMU_PE_LVL_CVA_PPMU_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_CVB_PPMU
        PE_LVL_CVB_PPMU = 0x160018
        PE_LVL_CVB_PPMU_PE_LVL_CVB_PPMU = 0xffff
        PE_LVL_CVB_PPMU_PE_LVL_CVB_PPMU_OFFSET = 0
        PE_LVL_CVB_PPMU_PE_LVL_CVB_PPMU_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_V_FV
        PE_LVL_V_FV = 0x16001c
        PE_LVL_V_FV_PE_LVL_V_FV = 0xffff
        PE_LVL_V_FV_PE_LVL_V_FV_OFFSET = 0
        PE_LVL_V_FV_PE_LVL_V_FV_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_V_FI
        PE_LVL_V_FI = 0x160020
        PE_LVL_V_FI_PE_LVL_V_FI = 0xffff
        PE_LVL_V_FI_PE_LVL_V_FI_OFFSET = 0
        PE_LVL_V_FI_PE_LVL_V_FI_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_V_CL_HI
        PE_LVL_V_CL_HI = 0x160024
        PE_LVL_V_CL_HI_PE_LVL_V_CL_HI = 0xffff
        PE_LVL_V_CL_HI_PE_LVL_V_CL_HI_OFFSET = 0
        PE_LVL_V_CL_HI_PE_LVL_V_CL_HI_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_V_CL_LO
        PE_LVL_V_CL_LO = 0x160028
        PE_LVL_V_CL_LO_PE_LVL_V_CL_LO = 0xffff
        PE_LVL_V_CL_LO_PE_LVL_V_CL_LO_OFFSET = 0
        PE_LVL_V_CL_LO_PE_LVL_V_CL_LO_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_DAC_CFG0
        PE_LVL_DAC_CFG0 = 0x16002c
        PE_LVL_DAC_CFG0_PE_LVL_DAC_CFG0 = 0xffff
        PE_LVL_DAC_CFG0_PE_LVL_DAC_CFG0_OFFSET = 0
        PE_LVL_DAC_CFG0_PE_LVL_DAC_CFG0_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LVL_DAC_CFG1
        PE_LVL_DAC_CFG1 = 0x160030
        PE_LVL_DAC_CFG1_PE_LVL_DAC_CFG1 = 0xffff
        PE_LVL_DAC_CFG1_PE_LVL_DAC_CFG1_OFFSET = 0
        PE_LVL_DAC_CFG1_PE_LVL_DAC_CFG1_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_DVH
        PE_OFS_DVH = 0x160040
        PE_OFS_DVH_PE_OFS_DVH = 0xffff
        PE_OFS_DVH_PE_OFS_DVH_OFFSET = 0
        PE_OFS_DVH_PE_OFS_DVH_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_DVL
        PE_OFS_DVL = 0x160044
        PE_OFS_DVL_PE_OFS_DVL = 0xffff
        PE_OFS_DVL_PE_OFS_DVL_OFFSET = 0
        PE_OFS_DVL_PE_OFS_DVL_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_VTT
        PE_OFS_VTT = 0x160048
        PE_OFS_VTT_PE_OFS_VTT = 0xffff
        PE_OFS_VTT_PE_OFS_VTT_OFFSET = 0
        PE_OFS_VTT_PE_OFS_VTT_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_CVA
        PE_OFS_CVA = 0x16004c
        PE_OFS_CVA_PE_OFS_CVA = 0xffff
        PE_OFS_CVA_PE_OFS_CVA_OFFSET = 0
        PE_OFS_CVA_PE_OFS_CVA_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_CVB
        PE_OFS_CVB = 0x160050
        PE_OFS_CVB_PE_OFS_CVB = 0xffff
        PE_OFS_CVB_PE_OFS_CVB_OFFSET = 0
        PE_OFS_CVB_PE_OFS_CVB_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_CVA_PPMU
        PE_OFS_CVA_PPMU = 0x160054
        PE_OFS_CVA_PPMU_PE_OFS_CVA_PPMU = 0xffff
        PE_OFS_CVA_PPMU_PE_OFS_CVA_PPMU_OFFSET = 0
        PE_OFS_CVA_PPMU_PE_OFS_CVA_PPMU_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_CVB_PPMU
        PE_OFS_CVB_PPMU = 0x160058
        PE_OFS_CVB_PPMU_PE_OFS_CVB_PPMU = 0xffff
        PE_OFS_CVB_PPMU_PE_OFS_CVB_PPMU_OFFSET = 0
        PE_OFS_CVB_PPMU_PE_OFS_CVB_PPMU_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_V_FV
        PE_OFS_V_FV = 0x16005c
        PE_OFS_V_FV_PE_OFS_V_FV = 0xffff
        PE_OFS_V_FV_PE_OFS_V_FV_OFFSET = 0
        PE_OFS_V_FV_PE_OFS_V_FV_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_V_FI
        PE_OFS_V_FI = 0x160060
        PE_OFS_V_FI_PE_OFS_V_FI = 0xffff
        PE_OFS_V_FI_PE_OFS_V_FI_OFFSET = 0
        PE_OFS_V_FI_PE_OFS_V_FI_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_V_CL_HI
        PE_OFS_V_CL_HI = 0x160064
        PE_OFS_V_CL_HI_PE_OFS_V_CL_HI = 0xffff
        PE_OFS_V_CL_HI_PE_OFS_V_CL_HI_OFFSET = 0
        PE_OFS_V_CL_HI_PE_OFS_V_CL_HI_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_V_CL_LO
        PE_OFS_V_CL_LO = 0x160068
        PE_OFS_V_CL_LO_PE_OFS_V_CL_LO = 0xffff
        PE_OFS_V_CL_LO_PE_OFS_V_CL_LO_OFFSET = 0
        PE_OFS_V_CL_LO_PE_OFS_V_CL_LO_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_DAC_CFG0
        PE_OFS_DAC_CFG0 = 0x16006c
        PE_OFS_DAC_CFG0_PE_OFS_DAC_CFG0 = 0xffff
        PE_OFS_DAC_CFG0_PE_OFS_DAC_CFG0_OFFSET = 0
        PE_OFS_DAC_CFG0_PE_OFS_DAC_CFG0_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_OFS_DAC_CFG1
        PE_OFS_DAC_CFG1 = 0x160070
        PE_OFS_DAC_CFG1_PE_OFS_DAC_CFG1 = 0xffff
        PE_OFS_DAC_CFG1_PE_OFS_DAC_CFG1_OFFSET = 0
        PE_OFS_DAC_CFG1_PE_OFS_DAC_CFG1_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_DVH
        PE_GN_DVH = 0x160080
        PE_GN_DVH_PE_GN_DVH = 0xffff
        PE_GN_DVH_PE_GN_DVH_OFFSET = 0
        PE_GN_DVH_PE_GN_DVH_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_DVL
        PE_GN_DVL = 0x160084
        PE_GN_DVL_PE_GN_DVL = 0xffff
        PE_GN_DVL_PE_GN_DVL_OFFSET = 0
        PE_GN_DVL_PE_GN_DVL_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_VTT
        PE_GN_VTT = 0x160088
        PE_GN_VTT_PE_GN_VTT = 0xffff
        PE_GN_VTT_PE_GN_VTT_OFFSET = 0
        PE_GN_VTT_PE_GN_VTT_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_CVA
        PE_GN_CVA = 0x16008c
        PE_GN_CVA_PE_GN_CVA = 0xffff
        PE_GN_CVA_PE_GN_CVA_OFFSET = 0
        PE_GN_CVA_PE_GN_CVA_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_CVB
        PE_GN_CVB = 0x160090
        PE_GN_CVB_PE_GN_CVB = 0xffff
        PE_GN_CVB_PE_GN_CVB_OFFSET = 0
        PE_GN_CVB_PE_GN_CVB_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_CVA_PPMU
        PE_GN_CVA_PPMU = 0x160094
        PE_GN_CVA_PPMU_PE_GN_CVA_PPMU = 0xffff
        PE_GN_CVA_PPMU_PE_GN_CVA_PPMU_OFFSET = 0
        PE_GN_CVA_PPMU_PE_GN_CVA_PPMU_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_CVB_PPMU
        PE_GN_CVB_PPMU = 0x160098
        PE_GN_CVB_PPMU_PE_GN_CVB_PPMU = 0xffff
        PE_GN_CVB_PPMU_PE_GN_CVB_PPMU_OFFSET = 0
        PE_GN_CVB_PPMU_PE_GN_CVB_PPMU_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_V_FV
        PE_GN_V_FV = 0x16009c
        PE_GN_V_FV_PE_GN_V_FV = 0xffff
        PE_GN_V_FV_PE_GN_V_FV_OFFSET = 0
        PE_GN_V_FV_PE_GN_V_FV_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_V_FI
        PE_GN_V_FI = 0x1600a0
        PE_GN_V_FI_PE_GN_V_FI = 0xffff
        PE_GN_V_FI_PE_GN_V_FI_OFFSET = 0
        PE_GN_V_FI_PE_GN_V_FI_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_V_CL_HI
        PE_GN_V_CL_HI = 0x1600a4
        PE_GN_V_CL_HI_PE_GN_V_CL_HI = 0xffff
        PE_GN_V_CL_HI_PE_GN_V_CL_HI_OFFSET = 0
        PE_GN_V_CL_HI_PE_GN_V_CL_HI_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_V_CL_LO
        PE_GN_V_CL_LO = 0x1600a8
        PE_GN_V_CL_LO_PE_GN_V_CL_LO = 0xffff
        PE_GN_V_CL_LO_PE_GN_V_CL_LO_OFFSET = 0
        PE_GN_V_CL_LO_PE_GN_V_CL_LO_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_DAC_CFG0
        PE_GN_DAC_CFG0 = 0x1600ac
        PE_GN_DAC_CFG0_PE_GN_DAC_CFG0 = 0xffff
        PE_GN_DAC_CFG0_PE_GN_DAC_CFG0_OFFSET = 0
        PE_GN_DAC_CFG0_PE_GN_DAC_CFG0_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_GN_DAC_CFG1
        PE_GN_DAC_CFG1 = 0x1600b0
        PE_GN_DAC_CFG1_PE_GN_DAC_CFG1 = 0xffff
        PE_GN_DAC_CFG1_PE_GN_DAC_CFG1_OFFSET = 0
        PE_GN_DAC_CFG1_PE_GN_DAC_CFG1_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_DRV_DIN_T
        PE_DRV_DIN_T = 0x160100
        PE_DRV_DIN_T_PE_D_Z = 0x7
        PE_DRV_DIN_T_PE_D_Z_OFFSET = 0
        PE_DRV_DIN_T_PE_D_Z_RESET = 0x0
        PE_DRV_DIN_T_PE_EN_Z = 0x38
        PE_DRV_DIN_T_PE_EN_Z_OFFSET = 3
        PE_DRV_DIN_T_PE_EN_Z_RESET = 0x0
        PE_DRV_DIN_T_SEL_D_BP = 0xc0
        PE_DRV_DIN_T_SEL_D_BP_OFFSET = 6
        PE_DRV_DIN_T_SEL_D_BP_RESET = 0x0
        PE_DRV_DIN_T_SEL_EN_BP = 0x300
        PE_DRV_DIN_T_SEL_EN_BP_OFFSET = 8
        PE_DRV_DIN_T_SEL_EN_BP_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_DRV_CFG
        PE_DRV_CFG = 0x160104
        PE_DRV_CFG_PE_SEL_D = 0xf
        PE_DRV_CFG_PE_SEL_D_OFFSET = 0
        PE_DRV_CFG_PE_SEL_D_RESET = 0x0
        PE_DRV_CFG_PE_SEL_SV_EN = 0x30
        PE_DRV_CFG_PE_SEL_SV_EN_OFFSET = 4
        PE_DRV_CFG_PE_SEL_SV_EN_RESET = 0x0
        PE_DRV_CFG_PE_FAST_HIZ_EN = 0xc0
        PE_DRV_CFG_PE_FAST_HIZ_EN_OFFSET = 6
        PE_DRV_CFG_PE_FAST_HIZ_EN_RESET = 0x0
        PE_DRV_CFG_PE_HIZ_OVRD = 0x300
        PE_DRV_CFG_PE_HIZ_OVRD_OFFSET = 8
        PE_DRV_CFG_PE_HIZ_OVRD_RESET = 0x0
        PE_DRV_CFG_PE_SEL_EN_OR = 0xc00
        PE_DRV_CFG_PE_SEL_EN_OR_OFFSET = 10
        PE_DRV_CFG_PE_SEL_EN_OR_RESET = 0x0
        PE_DRV_CFG_PE_XOR = 0xe000
        PE_DRV_CFG_PE_XOR_OFFSET = 13
        PE_DRV_CFG_PE_XOR_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_DRV_CNTL
        PE_DRV_CNTL = 0x160108
        PE_DRV_CNTL_PE_SEL_RT_D_CPU = 0x3
        PE_DRV_CNTL_PE_SEL_RT_D_CPU_OFFSET = 0
        PE_DRV_CNTL_PE_SEL_RT_D_CPU_RESET = 0x0
        PE_DRV_CNTL_PE_SEL_RT_EN_CPU = 0xc
        PE_DRV_CNTL_PE_SEL_RT_EN_CPU_OFFSET = 2
        PE_DRV_CNTL_PE_SEL_RT_EN_CPU_RESET = 0x0
        PE_DRV_CNTL_PE_SEL_RT_SV_CPU = 0x30
        PE_DRV_CNTL_PE_SEL_RT_SV_CPU_OFFSET = 4
        PE_DRV_CNTL_PE_SEL_RT_SV_CPU_RESET = 0x0
        PE_DRV_CNTL_PE_DR_MOD = 0xc0
        PE_DRV_CNTL_PE_DR_MOD_OFFSET = 6
        PE_DRV_CNTL_PE_DR_MOD_RESET = 0x0
        PE_DRV_CNTL_PE_HLD_D = 0xc00
        PE_DRV_CNTL_PE_HLD_D_OFFSET = 10
        PE_DRV_CNTL_PE_HLD_D_RESET = 0x0
        PE_DRV_CNTL_PE_HLD_EN = 0x3000
        PE_DRV_CNTL_PE_HLD_EN_OFFSET = 12
        PE_DRV_CNTL_PE_HLD_EN_RESET = 0x0
        PE_DRV_CNTL_PE_HLD_SV = 0xc000
        PE_DRV_CNTL_PE_HLD_SV_OFFSET = 14
        PE_DRV_CNTL_PE_HLD_SV_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_D_DSK
        PE_D_DSK = 0x16010c
        PE_D_DSK_PE_D_FD = 0x1f
        PE_D_DSK_PE_D_FD_OFFSET = 0
        PE_D_DSK_PE_D_FD_RESET = 0x0
        PE_D_DSK_PE_SEL_D_FD = 0xc0
        PE_D_DSK_PE_SEL_D_FD_OFFSET = 6
        PE_D_DSK_PE_SEL_D_FD_RESET = 0x0
        PE_D_DSK_PE_D_CD = 0x3f00
        PE_D_DSK_PE_D_CD_OFFSET = 8
        PE_D_DSK_PE_D_CD_RESET = 0x0
        PE_D_DSK_PE_SEL_D_CD = 0xc000
        PE_D_DSK_PE_SEL_D_CD_OFFSET = 14
        PE_D_DSK_PE_SEL_D_CD_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_D_FEAD
        PE_D_FEAD = 0x160110
        PE_D_FEAD_PE_D_FFEA = 0x1f
        PE_D_FEAD_PE_D_FFEA_OFFSET = 0
        PE_D_FEAD_PE_D_FFEA_RESET = 0x0
        PE_D_FEAD_PE_SEL_D_FFEA = 0xc0
        PE_D_FEAD_PE_SEL_D_FFEA_OFFSET = 6
        PE_D_FEAD_PE_SEL_D_FFEA_RESET = 0x0
        PE_D_FEAD_PE_D_CFEA = 0x3f00
        PE_D_FEAD_PE_D_CFEA_OFFSET = 8
        PE_D_FEAD_PE_D_CFEA_RESET = 0x0
        PE_D_FEAD_PE_SEL_D_CFEA = 0xc000
        PE_D_FEAD_PE_SEL_D_CFEA_OFFSET = 14
        PE_D_FEAD_PE_SEL_D_CFEA_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_EN_DSK
        PE_EN_DSK = 0x160114
        PE_EN_DSK_PE_EN_FD = 0x1f
        PE_EN_DSK_PE_EN_FD_OFFSET = 0
        PE_EN_DSK_PE_EN_FD_RESET = 0x0
        PE_EN_DSK_PE_SEL_EN_FD = 0xc0
        PE_EN_DSK_PE_SEL_EN_FD_OFFSET = 6
        PE_EN_DSK_PE_SEL_EN_FD_RESET = 0x0
        PE_EN_DSK_PE_EN_CD = 0x3f00
        PE_EN_DSK_PE_EN_CD_OFFSET = 8
        PE_EN_DSK_PE_EN_CD_RESET = 0x0
        PE_EN_DSK_PE_SEL_EN_CD = 0xc000
        PE_EN_DSK_PE_SEL_EN_CD_OFFSET = 14
        PE_EN_DSK_PE_SEL_EN_CD_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_EN_FEAD
        PE_EN_FEAD = 0x160118
        PE_EN_FEAD_PE_EN_FFEA = 0x1f
        PE_EN_FEAD_PE_EN_FFEA_OFFSET = 0
        PE_EN_FEAD_PE_EN_FFEA_RESET = 0x0
        PE_EN_FEAD_PE_SEL_EN_FFEA = 0xc0
        PE_EN_FEAD_PE_SEL_EN_FFEA_OFFSET = 6
        PE_EN_FEAD_PE_SEL_EN_FFEA_RESET = 0x0
        PE_EN_FEAD_PE_EN_CFEA = 0x3f00
        PE_EN_FEAD_PE_EN_CFEA_OFFSET = 8
        PE_EN_FEAD_PE_EN_CFEA_RESET = 0x0
        PE_EN_FEAD_PE_SEL_EN_CFEA = 0xc000
        PE_EN_FEAD_PE_SEL_EN_CFEA_OFFSET = 14
        PE_EN_FEAD_PE_SEL_EN_CFEA_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_DRV_DOUT_T
        PE_DRV_DOUT_T = 0x16011c
        PE_DRV_DOUT_T_PE_RO_DVL = 0x1f
        PE_DRV_DOUT_T_PE_RO_DVL_OFFSET = 0
        PE_DRV_DOUT_T_PE_RO_DVL_RESET = 0x0
        PE_DRV_DOUT_T_PE_RO_DVH = 0x3e0
        PE_DRV_DOUT_T_PE_RO_DVH_OFFSET = 5
        PE_DRV_DOUT_T_PE_RO_DVH_RESET = 0x0
        PE_DRV_DOUT_T_PE_RO_VTT = 0x7c00
        PE_DRV_DOUT_T_PE_RO_VTT_OFFSET = 10
        PE_DRV_DOUT_T_PE_RO_VTT_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_COMP_CFG
        PE_COMP_CFG = 0x160140
        PE_COMP_CFG_PE_COMP_SEL_MU = 0x7
        PE_COMP_CFG_PE_COMP_SEL_MU_OFFSET = 0
        PE_COMP_CFG_PE_COMP_SEL_MU_RESET = 0x0
        PE_COMP_CFG_PE_COMP_SEL_CH_MUX = 0x30
        PE_COMP_CFG_PE_COMP_SEL_CH_MUX_OFFSET = 4
        PE_COMP_CFG_PE_COMP_SEL_CH_MUX_RESET = 0x0
        PE_COMP_CFG_PE_SEL_CPU_COMP = 0xc0
        PE_COMP_CFG_PE_SEL_CPU_COMP_OFFSET = 6
        PE_COMP_CFG_PE_SEL_CPU_COMP_RESET = 0x0
        PE_COMP_CFG_PE_CPU_COMP = 0x700
        PE_COMP_CFG_PE_CPU_COMP_OFFSET = 8
        PE_COMP_CFG_PE_CPU_COMP_RESET = 0x0
        PE_COMP_CFG_PE_COMP_BP = 0x1800
        PE_COMP_CFG_PE_COMP_BP_OFFSET = 11
        PE_COMP_CFG_PE_COMP_BP_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_COMP_A_DSK
        PE_COMP_A_DSK = 0x160144
        PE_COMP_A_DSK_PE_COMP_A_FD = 0x1f
        PE_COMP_A_DSK_PE_COMP_A_FD_OFFSET = 0
        PE_COMP_A_DSK_PE_COMP_A_FD_RESET = 0x0
        PE_COMP_A_DSK_PE_SEL_COMP_A_FD = 0xc0
        PE_COMP_A_DSK_PE_SEL_COMP_A_FD_OFFSET = 6
        PE_COMP_A_DSK_PE_SEL_COMP_A_FD_RESET = 0x0
        PE_COMP_A_DSK_PE_COMP_A_CD = 0x3f00
        PE_COMP_A_DSK_PE_COMP_A_CD_OFFSET = 8
        PE_COMP_A_DSK_PE_COMP_A_CD_RESET = 0x0
        PE_COMP_A_DSK_PE_SEL_COMP_A_CD = 0xc000
        PE_COMP_A_DSK_PE_SEL_COMP_A_CD_OFFSET = 14
        PE_COMP_A_DSK_PE_SEL_COMP_A_CD_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_COMP_A_FEAD
        PE_COMP_A_FEAD = 0x160148
        PE_COMP_A_FEAD_PE_COMP_A_FFEA = 0x3f
        PE_COMP_A_FEAD_PE_COMP_A_FFEA_OFFSET = 0
        PE_COMP_A_FEAD_PE_COMP_A_FFEA_RESET = 0x0
        PE_COMP_A_FEAD_PE_SEL_COMP_A_FFEA = 0x180
        PE_COMP_A_FEAD_PE_SEL_COMP_A_FFEA_OFFSET = 7
        PE_COMP_A_FEAD_PE_SEL_COMP_A_FFEA_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_COMP_B_DSK
        PE_COMP_B_DSK = 0x16014c
        PE_COMP_B_DSK_PE_COMP_B_FD = 0x1f
        PE_COMP_B_DSK_PE_COMP_B_FD_OFFSET = 0
        PE_COMP_B_DSK_PE_COMP_B_FD_RESET = 0x0
        PE_COMP_B_DSK_PE_SEL_COMP_B_FD = 0xc0
        PE_COMP_B_DSK_PE_SEL_COMP_B_FD_OFFSET = 6
        PE_COMP_B_DSK_PE_SEL_COMP_B_FD_RESET = 0x0
        PE_COMP_B_DSK_PE_COMP_B_CD = 0x3f00
        PE_COMP_B_DSK_PE_COMP_B_CD_OFFSET = 8
        PE_COMP_B_DSK_PE_COMP_B_CD_RESET = 0x0
        PE_COMP_B_DSK_PE_SEL_COMP_B_CD = 0xc000
        PE_COMP_B_DSK_PE_SEL_COMP_B_CD_OFFSET = 14
        PE_COMP_B_DSK_PE_SEL_COMP_B_CD_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_COMP_B_FEAD
        PE_COMP_B_FEAD = 0x160150
        PE_COMP_B_FEAD_PE_COMP_B_FFEA = 0x3f
        PE_COMP_B_FEAD_PE_COMP_B_FFEA_OFFSET = 0
        PE_COMP_B_FEAD_PE_COMP_B_FFEA_RESET = 0x0
        PE_COMP_B_FEAD_PE_SEL_COMP_B_FFEA = 0x180
        PE_COMP_B_FEAD_PE_SEL_COMP_B_FFEA_OFFSET = 7
        PE_COMP_B_FEAD_PE_SEL_COMP_B_FFEA_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_COMP_DIAG
        PE_COMP_DIAG = 0x160154
        PE_COMP_DIAG_PE_RING_OSC = 0x7f
        PE_COMP_DIAG_PE_RING_OSC_OFFSET = 0
        PE_COMP_DIAG_PE_RING_OSC_RESET = 0x0
        PE_COMP_DIAG_PE_CPU_PULSE = 0x180
        PE_COMP_DIAG_PE_CPU_PULSE_OFFSET = 7
        PE_COMP_DIAG_PE_CPU_PULSE_RESET = 0x0
        PE_COMP_DIAG_PE_SEL_MU_RT = 0xf000
        PE_COMP_DIAG_PE_SEL_MU_RT_OFFSET = 12
        PE_COMP_DIAG_PE_SEL_MU_RT_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_PPMU_CFG
        PE_PPMU_CFG = 0x160180
        PE_PPMU_CFG_PE_FI_FV = 0x3
        PE_PPMU_CFG_PE_FI_FV_OFFSET = 0
        PE_PPMU_CFG_PE_FI_FV_RESET = 0x0
        PE_PPMU_CFG_PE_MI_MV = 0xc
        PE_PPMU_CFG_PE_MI_MV_OFFSET = 2
        PE_PPMU_CFG_PE_MI_MV_RESET = 0x0
        PE_PPMU_CFG_PE_PPMU_LOOP = 0x30
        PE_PPMU_CFG_PE_PPMU_LOOP_OFFSET = 4
        PE_PPMU_CFG_PE_PPMU_LOOP_RESET = 0x0
        PE_PPMU_CFG_PE_PPMU_SEL_MU = 0xc0
        PE_PPMU_CFG_PE_PPMU_SEL_MU_OFFSET = 6
        PE_PPMU_CFG_PE_PPMU_SEL_MU_RESET = 0x0
        PE_PPMU_CFG_PE_PPMU_SEL_MV = 0x300
        PE_PPMU_CFG_PE_PPMU_SEL_MV_OFFSET = 8
        PE_PPMU_CFG_PE_PPMU_SEL_MV_RESET = 0x0
        PE_PPMU_CFG_PE_CL_EN = 0xc00
        PE_PPMU_CFG_PE_CL_EN_OFFSET = 10
        PE_PPMU_CFG_PE_CL_EN_RESET = 0x0
        PE_PPMU_CFG_PE_PPMU_EN = 0x3000
        PE_PPMU_CFG_PE_PPMU_EN_OFFSET = 12
        PE_PPMU_CFG_PE_PPMU_EN_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_PPMU_IR
        PE_PPMU_IR = 0x160184
        PE_PPMU_IR_PE_PPMU_IR = 0x1ff
        PE_PPMU_IR_PE_PPMU_IR_OFFSET = 0
        PE_PPMU_IR_PE_PPMU_IR_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_PPMU_EXT_F_S
        PE_PPMU_EXT_F_S = 0x160188
        PE_PPMU_EXT_F_S_EN_EXT_F = 0x3
        PE_PPMU_EXT_F_S_EN_EXT_F_OFFSET = 0
        PE_PPMU_EXT_F_S_EN_EXT_F_RESET = 0x0
        PE_PPMU_EXT_F_S_EN_EXT_SENSE = 0xc
        PE_PPMU_EXT_F_S_EN_EXT_SENSE_OFFSET = 2
        PE_PPMU_EXT_F_S_EN_EXT_SENSE_RESET = 0x0
        PE_PPMU_EXT_F_S_SEL_EXT_SENSE = 0x30
        PE_PPMU_EXT_F_S_SEL_EXT_SENSE_OFFSET = 4
        PE_PPMU_EXT_F_S_SEL_EXT_SENSE_RESET = 0x0
        PE_PPMU_EXT_F_S_SEL_EXT_DAC = 0xc0
        PE_PPMU_EXT_F_S_SEL_EXT_DAC_OFFSET = 6
        PE_PPMU_EXT_F_S_SEL_EXT_DAC_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_PPMU_DIAG
        PE_PPMU_DIAG = 0x16018c
        PE_PPMU_DIAG_MU_DIAG = 0x1f
        PE_PPMU_DIAG_MU_DIAG_OFFSET = 0
        PE_PPMU_DIAG_MU_DIAG_RESET = 0x0
        PE_PPMU_DIAG_SEL_MU_DIAG = 0xc0
        PE_PPMU_DIAG_SEL_MU_DIAG_OFFSET = 6
        PE_PPMU_DIAG_SEL_MU_DIAG_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_PPMU_VR
        PE_PPMU_VR = 0x160190
        PE_PPMU_VR_VR_DRV = 0x7
        PE_PPMU_VR_VR_DRV_OFFSET = 0
        PE_PPMU_VR_VR_DRV_RESET = 0x0
        PE_PPMU_VR_VR_COMP = 0x38
        PE_PPMU_VR_VR_COMP_OFFSET = 3
        PE_PPMU_VR_VR_COMP_RESET = 0x0
        PE_PPMU_VR_VR_FV = 0x1c0
        PE_PPMU_VR_VR_FV_OFFSET = 6
        PE_PPMU_VR_VR_FV_RESET = 0x0
        PE_PPMU_VR_VR_PPMU = 0xe00
        PE_PPMU_VR_VR_PPMU_OFFSET = 9
        PE_PPMU_VR_VR_PPMU_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_CENT_MNTR
        PE_CENT_MNTR = 0x1601c0
        PE_CENT_MNTR_PE_MON_OE = 0x3
        PE_CENT_MNTR_PE_MON_OE_OFFSET = 0
        PE_CENT_MNTR_PE_MON_OE_RESET = 0x0
        PE_CENT_MNTR_PE_SEL_MON = 0xc
        PE_CENT_MNTR_PE_SEL_MON_OFFSET = 2
        PE_CENT_MNTR_PE_SEL_MON_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_CPU_FORCE
        PE_CPU_FORCE = 0x1601c4
        PE_CPU_FORCE_PE_CPU_D = 0x3
        PE_CPU_FORCE_PE_CPU_D_OFFSET = 0
        PE_CPU_FORCE_PE_CPU_D_RESET = 0x0
        PE_CPU_FORCE_PE_CPU_EN = 0xc
        PE_CPU_FORCE_PE_CPU_EN_OFFSET = 2
        PE_CPU_FORCE_PE_CPU_EN_RESET = 0x0
        PE_CPU_FORCE_PE_CPU_SV = 0x30
        PE_CPU_FORCE_PE_CPU_SV_OFFSET = 4
        PE_CPU_FORCE_PE_CPU_SV_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_PLL
        PE_PLL = 0x1601c8
        PE_PLL_PE_PLL_Z = 0x7
        PE_PLL_PE_PLL_Z_OFFSET = 0
        PE_PLL_PE_PLL_Z_RESET = 0x0
        PE_PLL_PE_V_SWNG = 0x38
        PE_PLL_PE_V_SWNG_OFFSET = 3
        PE_PLL_PE_V_SWNG_RESET = 0x0
        PE_PLL_PE_F_CLMP = 0x1c0
        PE_PLL_PE_F_CLMP_OFFSET = 6
        PE_PLL_PE_F_CLMP_RESET = 0x0
        PE_PLL_PE_PLL_DIS = 0x600
        PE_PLL_PE_PLL_DIS_OFFSET = 9
        PE_PLL_PE_PLL_DIS_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_RST
        PE_RST = 0x1601cc
        PE_RST_PE_RST = 0xffff
        PE_RST_PE_RST_OFFSET = 0
        PE_RST_PE_RST_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_DIE_ID
        PE_DIE_ID = 0x1601fc
        PE_DIE_ID_PE_DIE_ID = 0xffff
        PE_DIE_ID_PE_DIE_ID_OFFSET = 0
        PE_DIE_ID_PE_DIE_ID_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_LOOP_EN
        PE_LOOP_EN = 0x1601d0
        PE_LOOP_EN_PE_LOOP_EN = 0x1
        PE_LOOP_EN_PE_LOOP_EN_OFFSET = 0
        PE_LOOP_EN_PE_LOOP_EN_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_UPPER_DAC_CAL
        PE_UPPER_DAC_CAL = 0x160358
        PE_UPPER_DAC_CAL_PE_UPPER_DAC_CAL = 0xffff
        PE_UPPER_DAC_CAL_PE_UPPER_DAC_CAL_OFFSET = 0
        PE_UPPER_DAC_CAL_PE_UPPER_DAC_CAL_RESET = 0x0
        # Definitions for ICHB_ICHB::PE_MID_DAC_CAL
        PE_MID_DAC_CAL = 0x16035c
        PE_MID_DAC_CAL_PE_MID_DAC_CAL = 0xffff
        PE_MID_DAC_CAL_PE_MID_DAC_CAL_OFFSET = 0
        PE_MID_DAC_CAL_PE_MID_DAC_CAL_RESET = 0x0
 
        #class DPIN96_IC : #ICHC
        # Definitions for ICHC_ICHC::IC_PE_PMU_RNG_CTL
        IC_PE_PMU_RNG_CTL = 0x170400
        IC_PE_PMU_RNG_CTL_IC_PE_PMU_RNG_CTL = 0xf
        IC_PE_PMU_RNG_CTL_IC_PE_PMU_RNG_CTL_OFFSET = 0
        IC_PE_PMU_RNG_CTL_IC_PE_PMU_RNG_CTL_RESET = 0x0
        # Definitions for ICHC_ICHC::IC_PE_OFS_CVA_PPMU_RNGD
        IC_PE_OFS_CVA_PPMU_RNGD = 0x170000
        IC_PE_OFS_CVA_PPMU_RNGD_IC_PE_OFS_CVA_PPMU_RNGD = 0xffff
        IC_PE_OFS_CVA_PPMU_RNGD_IC_PE_OFS_CVA_PPMU_RNGD_OFFSET = 0
        IC_PE_OFS_CVA_PPMU_RNGD_IC_PE_OFS_CVA_PPMU_RNGD_RESET = 0x0
        # Definitions for ICHC_ICHC::IC_PE_OFS_CVB_PPMU_RNGD
        IC_PE_OFS_CVB_PPMU_RNGD = 0x170080
        IC_PE_OFS_CVB_PPMU_RNGD_IC_PE_OFS_CVB_PPMU_RNGD = 0xffff
        IC_PE_OFS_CVB_PPMU_RNGD_IC_PE_OFS_CVB_PPMU_RNGD_OFFSET = 0
        IC_PE_OFS_CVB_PPMU_RNGD_IC_PE_OFS_CVB_PPMU_RNGD_RESET = 0x0
        # Definitions for ICHC_ICHC::IC_PE_OFS_V_FV_RNGD
        IC_PE_OFS_V_FV_RNGD = 0x170100
        IC_PE_OFS_V_FV_RNGD_IC_PE_OFS_V_FV_RNGD = 0xffff
        IC_PE_OFS_V_FV_RNGD_IC_PE_OFS_V_FV_RNGD_OFFSET = 0
        IC_PE_OFS_V_FV_RNGD_IC_PE_OFS_V_FV_RNGD_RESET = 0x0
        # Definitions for ICHC_ICHC::IC_PE_OFS_V_FI_RNGD
        IC_PE_OFS_V_FI_RNGD = 0x170180
        IC_PE_OFS_V_FI_RNGD_IC_PE_OFS_V_FI_RNGD = 0xffff
        IC_PE_OFS_V_FI_RNGD_IC_PE_OFS_V_FI_RNGD_OFFSET = 0
        IC_PE_OFS_V_FI_RNGD_IC_PE_OFS_V_FI_RNGD_RESET = 0x0
        # Definitions for ICHC_ICHC::IC_PE_GN_CVA_PPMU_RNGD
        IC_PE_GN_CVA_PPMU_RNGD = 0x170200
        IC_PE_GN_CVA_PPMU_RNGD_IC_PE_GN_CVA_PPMU_RNGD = 0xffff
        IC_PE_GN_CVA_PPMU_RNGD_IC_PE_GN_CVA_PPMU_RNGD_OFFSET = 0
        IC_PE_GN_CVA_PPMU_RNGD_IC_PE_GN_CVA_PPMU_RNGD_RESET = 0x0
        # Definitions for ICHC_ICHC::IC_PE_GN_CVB_PPMU_RNGD
        IC_PE_GN_CVB_PPMU_RNGD = 0x170280
        IC_PE_GN_CVB_PPMU_RNGD_IC_PE_GN_CVB_PPMU_RNGD = 0xffff
        IC_PE_GN_CVB_PPMU_RNGD_IC_PE_GN_CVB_PPMU_RNGD_OFFSET = 0
        IC_PE_GN_CVB_PPMU_RNGD_IC_PE_GN_CVB_PPMU_RNGD_RESET = 0x0
        # Definitions for ICHC_ICHC::IC_PE_GN_V_FV_RNGD
        IC_PE_GN_V_FV_RNGD = 0x170300
        IC_PE_GN_V_FV_RNGD_IC_PE_GN_V_FV_RNGD = 0xffff
        IC_PE_GN_V_FV_RNGD_IC_PE_GN_V_FV_RNGD_OFFSET = 0
        IC_PE_GN_V_FV_RNGD_IC_PE_GN_V_FV_RNGD_RESET = 0x0
        # Definitions for ICHC_ICHC::IC_PE_GN_V_FI_RNGD
        IC_PE_GN_V_FI_RNGD = 0x170380
        IC_PE_GN_V_FI_RNGD_IC_PE_GN_V_FI_RNGD = 0xffff
        IC_PE_GN_V_FI_RNGD_IC_PE_GN_V_FI_RNGD_OFFSET = 0
        IC_PE_GN_V_FI_RNGD_IC_PE_GN_V_FI_RNGD_RESET = 0x0
    class DPIN96_IC_32MEG : #ICHA_32meg
        # Definitions for ICHA_32meg_ICHA_32meg::IC_FIFO_STATUS
        IC_FIFO_STATUS = 0x15007c
        IC_FIFO_STATUS_IC_FIFO_STATUS = 0xffff
        IC_FIFO_STATUS_IC_FIFO_STATUS_OFFSET = 0
        IC_FIFO_STATUS_IC_FIFO_STATUS_RESET = 0x0
        # Definitions for ICHA_32meg_ICHA_32meg::IC_FIFO_DEPTH
        IC_FIFO_DEPTH = 0x150074
        IC_FIFO_DEPTH_IC_FIFO_DEPTH = 0xff
        IC_FIFO_DEPTH_IC_FIFO_DEPTH_OFFSET = 0
        IC_FIFO_DEPTH_IC_FIFO_DEPTH_RESET = 0x0
        # Definitions for ICHA_32meg_ICHA_32meg::IC_MEAS_CSR
        IC_MEAS_CSR = 0x150028
        IC_MEAS_CSR_IC_MEAS_CSR = 0xfff
        IC_MEAS_CSR_IC_MEAS_CSR_OFFSET = 0
        IC_MEAS_CSR_IC_MEAS_CSR_RESET = 0x0
        # Definitions for ICHA_32meg_ICHA_32meg::IC_MEAS_DLY
        IC_MEAS_DLY = 0x150030
        IC_MEAS_DLY_IC_MEAS_DLY = 0xfffff
        IC_MEAS_DLY_IC_MEAS_DLY_OFFSET = 0
        IC_MEAS_DLY_IC_MEAS_DLY_RESET = 0x0
        # Definitions for ICHA_32meg_ICHA_32meg::IC_MEAS_CH_MAP
        IC_MEAS_CH_MAP = 0x150034
        IC_MEAS_CH_MAP_IC_MEAS_CH_MAP = 0xffffffff
        IC_MEAS_CH_MAP_IC_MEAS_CH_MAP_OFFSET = 0
        IC_MEAS_CH_MAP_IC_MEAS_CH_MAP_RESET = 0x0
 
        #class DPIN96_IC_32MEG : #ICSys_32meg
        # Definitions for ICSys_32meg_ICSys_32meg::IC_TSSR_CSR
        IC_TSSR_CSR = 0x100134
        IC_TSSR_CSR_IC_TSSR_CSR = 0xffffffff
        IC_TSSR_CSR_IC_TSSR_CSR_OFFSET = 0
        IC_TSSR_CSR_IC_TSSR_CSR_RESET = 0x0
        # Definitions for ICSys_32meg_ICSys_32meg::IC_TSSR_MEMORY_SIZE
        IC_TSSR_MEMORY_SIZE = 0x100138
        IC_TSSR_MEMORY_SIZE_IC_TSSR_MEMORY_SIZE = 0xffffffff
        IC_TSSR_MEMORY_SIZE_IC_TSSR_MEMORY_SIZE_OFFSET = 0
        IC_TSSR_MEMORY_SIZE_IC_TSSR_MEMORY_SIZE_RESET = 0x0
        # Definitions for ICSys_32meg_ICSys_32meg::IC_TSSR_FSET_MAP
        IC_TSSR_FSET_MAP = 0x100140
        IC_TSSR_FSET_MAP_IC_TSSR_FSET_MAP = 0xffffffff
        IC_TSSR_FSET_MAP_IC_TSSR_FSET_MAP_OFFSET = 0
        IC_TSSR_FSET_MAP_IC_TSSR_FSET_MAP_RESET = 0x0
        # Definitions for ICSys_32meg_ICSys_32meg::IC_TSSR_TSET_MAP
        IC_TSSR_TSET_MAP = 0x100160
        IC_TSSR_TSET_MAP_IC_TSSR_TSET_MAP = 0xffffffff
        IC_TSSR_TSET_MAP_IC_TSSR_TSET_MAP_OFFSET = 0
        IC_TSSR_TSET_MAP_IC_TSSR_TSET_MAP_RESET = 0x0
    class DPIN96_VMC : #VMC
        # Definitions for VMC_VMC::VMC_RST_0
        VMC_RST_0 = 0x80000
        VMC_RST_0_VMC_RST = 0x7
        VMC_RST_0_VMC_RST_OFFSET = 0
        VMC_RST_0_VMC_RST_RESET = 0x0
        # Definitions for VMC_VMC::VMC_FW_REV_0
        VMC_FW_REV_0 = 0x80004
        VMC_FW_REV_0_VMC_FW_REV = 0xffffff
        VMC_FW_REV_0_VMC_FW_REV_OFFSET = 0
        VMC_FW_REV_0_VMC_FW_REV_RESET = 0x0
        # Definitions for VMC_VMC::VMC_TEST_REG_0
        VMC_TEST_REG_0 = 0x80008
        VMC_TEST_REG_0_VMC_TEST_REG = 0xffffffff
        VMC_TEST_REG_0_VMC_TEST_REG_OFFSET = 0
        VMC_TEST_REG_0_VMC_TEST_REG_RESET = 0x0
        # Definitions for VMC_VMC::VMC_TEST_POINT_REG_0
        VMC_TEST_POINT_REG_0 = 0x8000c
        VMC_TEST_POINT_REG_0_VMC_TEST_POINT_REG = 0x1
        VMC_TEST_POINT_REG_0_VMC_TEST_POINT_REG_OFFSET = 0
        VMC_TEST_POINT_REG_0_VMC_TEST_POINT_REG_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SIGNAL_ID_0
        VMC_SIGNAL_ID_0 = 0x81000
        VMC_SIGNAL_ID_0_VMC_SIGNAL_ID = 0x1fff
        VMC_SIGNAL_ID_0_VMC_SIGNAL_ID_OFFSET = 0
        VMC_SIGNAL_ID_0_VMC_SIGNAL_ID_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SITE_ID_0
        VMC_SITE_ID_0 = 0x81100
        VMC_SITE_ID_0_VMC_SITE_ID = 0x1ff
        VMC_SITE_ID_0_VMC_SITE_ID_OFFSET = 0
        VMC_SITE_ID_0_VMC_SITE_ID_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_CFG_BUS_0
        VMC_SCAN_CFG_BUS_0 = 0x81800
        VMC_SCAN_CFG_BUS_0_VMC_SCAN_CFG_BUS = 0xffff
        VMC_SCAN_CFG_BUS_0_VMC_SCAN_CFG_BUS_OFFSET = 0
        VMC_SCAN_CFG_BUS_0_VMC_SCAN_CFG_BUS_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CSR_0
        VMC_VGEN_CSR_0 = 0x82000
        VMC_VGEN_CSR_0_VMC_VGEN_CSR = 0xffffffff
        VMC_VGEN_CSR_0_VMC_VGEN_CSR_OFFSET = 0
        VMC_VGEN_CSR_0_VMC_VGEN_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CACHE_STATUS_0
        VMC_VGEN_CACHE_STATUS_0 = 0x82004
        VMC_VGEN_CACHE_STATUS_0_VMC_VGEN_CACHE_STATUS = 0xffffffff
        VMC_VGEN_CACHE_STATUS_0_VMC_VGEN_CACHE_STATUS_OFFSET = 0
        VMC_VGEN_CACHE_STATUS_0_VMC_VGEN_CACHE_STATUS_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CSR2_0
        VMC_VGEN_CSR2_0 = 0x82008
        VMC_VGEN_CSR2_0_VMC_VGEN_CSR2 = 0xffffffff
        VMC_VGEN_CSR2_0_VMC_VGEN_CSR2_OFFSET = 0
        VMC_VGEN_CSR2_0_VMC_VGEN_CSR2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_STAT_0
        VMC_VGEN_STAT_0 = 0x8200c
        VMC_VGEN_STAT_0_VMC_VGEN_STAT = 0xffffffff
        VMC_VGEN_STAT_0_VMC_VGEN_STAT_OFFSET = 0
        VMC_VGEN_STAT_0_VMC_VGEN_STAT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_PVC_RUN_PTR_0
        VMC_PVC_RUN_PTR_0 = 0x82010
        VMC_PVC_RUN_PTR_0_VMC_PVC_RUN_PTR = 0x1ffffff
        VMC_PVC_RUN_PTR_0_VMC_PVC_RUN_PTR_OFFSET = 0
        VMC_PVC_RUN_PTR_0_VMC_PVC_RUN_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_PVC_RUN_BASE_0
        VMC_PVC_RUN_BASE_0 = 0x82014
        VMC_PVC_RUN_BASE_0_VMC_PVC_RUN_BASE = 0x1ffffc0
        VMC_PVC_RUN_BASE_0_VMC_PVC_RUN_BASE_OFFSET = 6
        VMC_PVC_RUN_BASE_0_VMC_PVC_RUN_BASE_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_IPTR_CHKSUM_0
        VMC_SEQ_IPTR_CHKSUM_0 = 0x82018
        VMC_SEQ_IPTR_CHKSUM_0_VMC_SEQ_IPTR_CHKSUM = 0xffffffff
        VMC_SEQ_IPTR_CHKSUM_0_VMC_SEQ_IPTR_CHKSUM_OFFSET = 0
        VMC_SEQ_IPTR_CHKSUM_0_VMC_SEQ_IPTR_CHKSUM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_CURR_IPTR_0
        VMC_SEQ_CURR_IPTR_0 = 0x8201c
        VMC_SEQ_CURR_IPTR_0_VMC_SEQ_CURR_IPTR = 0xffffffff
        VMC_SEQ_CURR_IPTR_0_VMC_SEQ_CURR_IPTR_OFFSET = 0
        VMC_SEQ_CURR_IPTR_0_VMC_SEQ_CURR_IPTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_4_0
        VMC_SEQ_GOTO_PTR_4_0 = 0x82050
        VMC_SEQ_GOTO_PTR_4_0_VMC_SEQ_GOTO_PTR_4 = 0x1ffffff
        VMC_SEQ_GOTO_PTR_4_0_VMC_SEQ_GOTO_PTR_4_OFFSET = 0
        VMC_SEQ_GOTO_PTR_4_0_VMC_SEQ_GOTO_PTR_4_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_5_0
        VMC_SEQ_GOTO_PTR_5_0 = 0x82054
        VMC_SEQ_GOTO_PTR_5_0_VMC_SEQ_GOTO_PTR_5 = 0x1ffffff
        VMC_SEQ_GOTO_PTR_5_0_VMC_SEQ_GOTO_PTR_5_OFFSET = 0
        VMC_SEQ_GOTO_PTR_5_0_VMC_SEQ_GOTO_PTR_5_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_6_0
        VMC_SEQ_GOTO_PTR_6_0 = 0x82058
        VMC_SEQ_GOTO_PTR_6_0_VMC_SEQ_GOTO_PTR_6 = 0x1ffffff
        VMC_SEQ_GOTO_PTR_6_0_VMC_SEQ_GOTO_PTR_6_OFFSET = 0
        VMC_SEQ_GOTO_PTR_6_0_VMC_SEQ_GOTO_PTR_6_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_7_0
        VMC_SEQ_GOTO_PTR_7_0 = 0x8205c
        VMC_SEQ_GOTO_PTR_7_0_VMC_SEQ_GOTO_PTR_7 = 0x1ffffff
        VMC_SEQ_GOTO_PTR_7_0_VMC_SEQ_GOTO_PTR_7_OFFSET = 0
        VMC_SEQ_GOTO_PTR_7_0_VMC_SEQ_GOTO_PTR_7_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_ID_0
        VMC_SCAN_ID_0 = 0x82200
        VMC_SCAN_ID_0_VMC_SCAN_ID = 0x3f
        VMC_SCAN_ID_0_VMC_SCAN_ID_OFFSET = 0
        VMC_SCAN_ID_0_VMC_SCAN_ID_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_CSR_0
        VMC_SCAN_CSR_0 = 0x83100
        VMC_SCAN_CSR_0_VMC_SCAN_CSR = 0x3ffff
        VMC_SCAN_CSR_0_VMC_SCAN_CSR_OFFSET = 0
        VMC_SCAN_CSR_0_VMC_SCAN_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_RUN_PTR_0
        VMC_SCAN_RUN_PTR_0 = 0x83110
        VMC_SCAN_RUN_PTR_0_VMC_SCAN_RUN_PTR = 0x1ffffff
        VMC_SCAN_RUN_PTR_0_VMC_SCAN_RUN_PTR_OFFSET = 0
        VMC_SCAN_RUN_PTR_0_VMC_SCAN_RUN_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_RUN_OFFSET_0
        VMC_SCAN_RUN_OFFSET_0 = 0x83114
        VMC_SCAN_RUN_OFFSET_0_VMC_SCAN_RUN_OFFSET = 0x7f
        VMC_SCAN_RUN_OFFSET_0_VMC_SCAN_RUN_OFFSET_OFFSET = 0
        VMC_SCAN_RUN_OFFSET_0_VMC_SCAN_RUN_OFFSET_RESET = 0x0
        # Definitions for VMC_VMC::VMC_PVL_STREAM_0
        VMC_PVL_STREAM_0 = 0x84000
        VMC_PVL_STREAM_0_VMC_PVL_STREAM = 0xffffffff
        VMC_PVL_STREAM_0_VMC_PVL_STREAM_OFFSET = 0
        VMC_PVL_STREAM_0_VMC_PVL_STREAM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SVL_STREAM_0
        VMC_SVL_STREAM_0 = 0x84004
        VMC_SVL_STREAM_0_VMC_SVL_STREAM = 0xffffffff
        VMC_SVL_STREAM_0_VMC_SVL_STREAM_OFFSET = 0
        VMC_SVL_STREAM_0_VMC_SVL_STREAM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_PTR_0
        VMC_VLD_PTR_0 = 0x84010
        VMC_VLD_PTR_0_VMC_VLD_PTR = 0x1ffffff
        VMC_VLD_PTR_0_VMC_VLD_PTR_OFFSET = 0
        VMC_VLD_PTR_0_VMC_VLD_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_CSR_0
        VMC_VLD_CSR_0 = 0x84014
        VMC_VLD_CSR_0_VMC_VLD_CSR = 0x1fffffff
        VMC_VLD_CSR_0_VMC_VLD_CSR_OFFSET = 0
        VMC_VLD_CSR_0_VMC_VLD_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_COUNT_EXPECT_0
        VMC_VLD_COUNT_EXPECT_0 = 0x84018
        VMC_VLD_COUNT_EXPECT_0_VMC_VLD_COUNT_EXPECT = 0x1ffffff
        VMC_VLD_COUNT_EXPECT_0_VMC_VLD_COUNT_EXPECT_OFFSET = 0
        VMC_VLD_COUNT_EXPECT_0_VMC_VLD_COUNT_EXPECT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_COUNT_ACTUAL_0
        VMC_VLD_COUNT_ACTUAL_0 = 0x8401c
        VMC_VLD_COUNT_ACTUAL_0_VMC_VLD_COUNT_ACTUAL = 0x1ffffff
        VMC_VLD_COUNT_ACTUAL_0_VMC_VLD_COUNT_ACTUAL_OFFSET = 0
        VMC_VLD_COUNT_ACTUAL_0_VMC_VLD_COUNT_ACTUAL_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_BAD_HDR_COUNT_0
        VMC_VLD_BAD_HDR_COUNT_0 = 0x84020
        VMC_VLD_BAD_HDR_COUNT_0_VMC_VLD_BAD_HDR_COUNT = 0x1ffffff
        VMC_VLD_BAD_HDR_COUNT_0_VMC_VLD_BAD_HDR_COUNT_OFFSET = 0
        VMC_VLD_BAD_HDR_COUNT_0_VMC_VLD_BAD_HDR_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_BAD_HDR_1ST_ERR_0
        VMC_VLD_BAD_HDR_1ST_ERR_0 = 0x84028
        VMC_VLD_BAD_HDR_1ST_ERR_0_VMC_VLD_BAD_HDR_1ST_ERR = 0x1ffffff
        VMC_VLD_BAD_HDR_1ST_ERR_0_VMC_VLD_BAD_HDR_1ST_ERR_OFFSET = 0
        VMC_VLD_BAD_HDR_1ST_ERR_0_VMC_VLD_BAD_HDR_1ST_ERR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_BAD_CRC16_COUNT_0
        VMC_VLD_BAD_CRC16_COUNT_0 = 0x84024
        VMC_VLD_BAD_CRC16_COUNT_0_VMC_VLD_BAD_CRC16_COUNT = 0x1ffffff
        VMC_VLD_BAD_CRC16_COUNT_0_VMC_VLD_BAD_CRC16_COUNT_OFFSET = 0
        VMC_VLD_BAD_CRC16_COUNT_0_VMC_VLD_BAD_CRC16_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_BAD_CRC16_1ST_ERR_0
        VMC_VLD_BAD_CRC16_1ST_ERR_0 = 0x8402c
        VMC_VLD_BAD_CRC16_1ST_ERR_0_VMC_VLD_BAD_CRC16_1ST_ERR = 0x1ffffff
        VMC_VLD_BAD_CRC16_1ST_ERR_0_VMC_VLD_BAD_CRC16_1ST_ERR_OFFSET = 0
        VMC_VLD_BAD_CRC16_1ST_ERR_0_VMC_VLD_BAD_CRC16_1ST_ERR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_FINAL_CRC16_0
        VMC_VLD_FINAL_CRC16_0 = 0x84030
        VMC_VLD_FINAL_CRC16_0_VMC_VLD_FINAL_CRC16 = 0xffff
        VMC_VLD_FINAL_CRC16_0_VMC_VLD_FINAL_CRC16_OFFSET = 0
        VMC_VLD_FINAL_CRC16_0_VMC_VLD_FINAL_CRC16_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_FINAL_CRC32_0
        VMC_VLD_FINAL_CRC32_0 = 0x84034
        VMC_VLD_FINAL_CRC32_0_VMC_VLD_FINAL_CRC32 = 0xffffffff
        VMC_VLD_FINAL_CRC32_0_VMC_VLD_FINAL_CRC32_OFFSET = 0
        VMC_VLD_FINAL_CRC32_0_VMC_VLD_FINAL_CRC32_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DA_MASK_0
        VMC_VLC_DA_MASK_0 = 0x8403c
        VMC_VLC_DA_MASK_0_VMC_VLC_DA_MASK = 0xffffffff
        VMC_VLC_DA_MASK_0_VMC_VLC_DA_MASK_OFFSET = 0
        VMC_VLC_DA_MASK_0_VMC_VLC_DA_MASK_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_0
        VMC_VLC_DIRECT_ACCESS_0 = 0x84040
        VMC_VLC_DIRECT_ACCESS_0_VMC_VLC_DIRECT_ACCESS = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_0_VMC_VLC_DIRECT_ACCESS_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_0_VMC_VLC_DIRECT_ACCESS_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_0_0
        VMC_VLC_DIRECT_ACCESS_0_0 = 0x840c0
        VMC_VLC_DIRECT_ACCESS_0_0_VMC_VLC_DIRECT_ACCESS_0 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_0_0_VMC_VLC_DIRECT_ACCESS_0_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_0_0_VMC_VLC_DIRECT_ACCESS_0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_1_0
        VMC_VLC_DIRECT_ACCESS_1_0 = 0x840c8
        VMC_VLC_DIRECT_ACCESS_1_0_VMC_VLC_DIRECT_ACCESS_1 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_1_0_VMC_VLC_DIRECT_ACCESS_1_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_1_0_VMC_VLC_DIRECT_ACCESS_1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_2_0
        VMC_VLC_DIRECT_ACCESS_2_0 = 0x840d0
        VMC_VLC_DIRECT_ACCESS_2_0_VMC_VLC_DIRECT_ACCESS_2 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_2_0_VMC_VLC_DIRECT_ACCESS_2_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_2_0_VMC_VLC_DIRECT_ACCESS_2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_3_0
        VMC_VLC_DIRECT_ACCESS_3_0 = 0x840d8
        VMC_VLC_DIRECT_ACCESS_3_0_VMC_VLC_DIRECT_ACCESS_3 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_3_0_VMC_VLC_DIRECT_ACCESS_3_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_3_0_VMC_VLC_DIRECT_ACCESS_3_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_4_0
        VMC_VLC_DIRECT_ACCESS_4_0 = 0x840e0
        VMC_VLC_DIRECT_ACCESS_4_0_VMC_VLC_DIRECT_ACCESS_4 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_4_0_VMC_VLC_DIRECT_ACCESS_4_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_4_0_VMC_VLC_DIRECT_ACCESS_4_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_5_0
        VMC_VLC_DIRECT_ACCESS_5_0 = 0x840e8
        VMC_VLC_DIRECT_ACCESS_5_0_VMC_VLC_DIRECT_ACCESS_5 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_5_0_VMC_VLC_DIRECT_ACCESS_5_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_5_0_VMC_VLC_DIRECT_ACCESS_5_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_6_0
        VMC_VLC_DIRECT_ACCESS_6_0 = 0x840f0
        VMC_VLC_DIRECT_ACCESS_6_0_VMC_VLC_DIRECT_ACCESS_6 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_6_0_VMC_VLC_DIRECT_ACCESS_6_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_6_0_VMC_VLC_DIRECT_ACCESS_6_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_0_0
        VMC_VLC_STOP_VECTOR_0_0 = 0x84060
        VMC_VLC_STOP_VECTOR_0_0_VMC_VLC_STOP_VECTOR_0 = 0xffffffff
        VMC_VLC_STOP_VECTOR_0_0_VMC_VLC_STOP_VECTOR_0_OFFSET = 0
        VMC_VLC_STOP_VECTOR_0_0_VMC_VLC_STOP_VECTOR_0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_1_0
        VMC_VLC_STOP_VECTOR_1_0 = 0x84064
        VMC_VLC_STOP_VECTOR_1_0_VMC_VLC_STOP_VECTOR_1 = 0xffffffff
        VMC_VLC_STOP_VECTOR_1_0_VMC_VLC_STOP_VECTOR_1_OFFSET = 0
        VMC_VLC_STOP_VECTOR_1_0_VMC_VLC_STOP_VECTOR_1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_2_0
        VMC_VLC_STOP_VECTOR_2_0 = 0x84068
        VMC_VLC_STOP_VECTOR_2_0_VMC_VLC_STOP_VECTOR_2 = 0xffffffff
        VMC_VLC_STOP_VECTOR_2_0_VMC_VLC_STOP_VECTOR_2_OFFSET = 0
        VMC_VLC_STOP_VECTOR_2_0_VMC_VLC_STOP_VECTOR_2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_3_0
        VMC_VLC_STOP_VECTOR_3_0 = 0x8406c
        VMC_VLC_STOP_VECTOR_3_0_VMC_VLC_STOP_VECTOR_3 = 0xffffffff
        VMC_VLC_STOP_VECTOR_3_0_VMC_VLC_STOP_VECTOR_3_OFFSET = 0
        VMC_VLC_STOP_VECTOR_3_0_VMC_VLC_STOP_VECTOR_3_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_4_0
        VMC_VLC_STOP_VECTOR_4_0 = 0x84070
        VMC_VLC_STOP_VECTOR_4_0_VMC_VLC_STOP_VECTOR_4 = 0xffffffff
        VMC_VLC_STOP_VECTOR_4_0_VMC_VLC_STOP_VECTOR_4_OFFSET = 0
        VMC_VLC_STOP_VECTOR_4_0_VMC_VLC_STOP_VECTOR_4_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_5_0
        VMC_VLC_STOP_VECTOR_5_0 = 0x84074
        VMC_VLC_STOP_VECTOR_5_0_VMC_VLC_STOP_VECTOR_5 = 0xffffffff
        VMC_VLC_STOP_VECTOR_5_0_VMC_VLC_STOP_VECTOR_5_OFFSET = 0
        VMC_VLC_STOP_VECTOR_5_0_VMC_VLC_STOP_VECTOR_5_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_6_0
        VMC_VLC_STOP_VECTOR_6_0 = 0x84078
        VMC_VLC_STOP_VECTOR_6_0_VMC_VLC_STOP_VECTOR_6 = 0xffffffff
        VMC_VLC_STOP_VECTOR_6_0_VMC_VLC_STOP_VECTOR_6_OFFSET = 0
        VMC_VLC_STOP_VECTOR_6_0_VMC_VLC_STOP_VECTOR_6_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_CSR_0
        VMC_VLC_CSR_0 = 0x84080
        VMC_VLC_CSR_0_VMC_VLC_CSR = 0x1fffffff
        VMC_VLC_CSR_0_VMC_VLC_CSR_OFFSET = 0
        VMC_VLC_CSR_0_VMC_VLC_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_0
        VMC_CLC_DIRECT_ACCESS_0 = 0x85040
        VMC_CLC_DIRECT_ACCESS_0_VMC_CLC_DIRECT_ACCESS = 0xffffffff
        VMC_CLC_DIRECT_ACCESS_0_VMC_CLC_DIRECT_ACCESS_OFFSET = 0
        VMC_CLC_DIRECT_ACCESS_0_VMC_CLC_DIRECT_ACCESS_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_0_0
        VMC_CLC_DIRECT_ACCESS_0_0 = 0x850c0
        VMC_CLC_DIRECT_ACCESS_0_0_VMC_CLC_DIRECT_ACCESS_0 = 0xffffffff
        VMC_CLC_DIRECT_ACCESS_0_0_VMC_CLC_DIRECT_ACCESS_0_OFFSET = 0
        VMC_CLC_DIRECT_ACCESS_0_0_VMC_CLC_DIRECT_ACCESS_0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_1_0
        VMC_CLC_DIRECT_ACCESS_1_0 = 0x850c8
        VMC_CLC_DIRECT_ACCESS_1_0_VMC_CLC_DIRECT_ACCESS_1 = 0xffffffff
        VMC_CLC_DIRECT_ACCESS_1_0_VMC_CLC_DIRECT_ACCESS_1_OFFSET = 0
        VMC_CLC_DIRECT_ACCESS_1_0_VMC_CLC_DIRECT_ACCESS_1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_2_0
        VMC_CLC_DIRECT_ACCESS_2_0 = 0x850d0
        VMC_CLC_DIRECT_ACCESS_2_0_VMC_CLC_DIRECT_ACCESS_2 = 0xffffffff
        VMC_CLC_DIRECT_ACCESS_2_0_VMC_CLC_DIRECT_ACCESS_2_OFFSET = 0
        VMC_CLC_DIRECT_ACCESS_2_0_VMC_CLC_DIRECT_ACCESS_2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_CSR_0
        VMC_CLC_CSR_0 = 0x85020
        VMC_CLC_CSR_0_VMC_CLC_CSR = 0x1fffffff
        VMC_CLC_CSR_0_VMC_CLC_CSR_OFFSET = 0
        VMC_CLC_CSR_0_VMC_CLC_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_PTR_0
        VMC_CLC_PTR_0 = 0x85000
        VMC_CLC_PTR_0_VMC_CLC_PTR = 0x1ffffff
        VMC_CLC_PTR_0_VMC_CLC_PTR_OFFSET = 0
        VMC_CLC_PTR_0_VMC_CLC_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CSC_CSR_0
        VMC_CSC_CSR_0 = 0x85104
        VMC_CSC_CSR_0_VMC_CSC_CSR = 0x3ffffff
        VMC_CSC_CSR_0_VMC_CSC_CSR_OFFSET = 0
        VMC_CSC_CSR_0_VMC_CSC_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CSC_PTR_0
        VMC_CSC_PTR_0 = 0x85100
        VMC_CSC_PTR_0_VMC_CSC_PTR = 0x1ffffff
        VMC_CSC_PTR_0_VMC_CSC_PTR_OFFSET = 0
        VMC_CSC_PTR_0_VMC_CSC_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_CSR_0
        VMC_CGEN_CSR_0 = 0x85200
        VMC_CGEN_CSR_0_VMC_CGEN_CSR = 0xfffff
        VMC_CGEN_CSR_0_VMC_CGEN_CSR_OFFSET = 0
        VMC_CGEN_CSR_0_VMC_CGEN_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CAPTURE_COUNT_0
        VMC_CAPTURE_COUNT_0 = 0x85204
        VMC_CAPTURE_COUNT_0_VMC_CAPTURE_COUNT = 0x1ffffff
        VMC_CAPTURE_COUNT_0_VMC_CAPTURE_COUNT_OFFSET = 0
        VMC_CAPTURE_COUNT_0_VMC_CAPTURE_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CAPTURE_COUNT_DC_0
        VMC_CAPTURE_COUNT_DC_0 = 0x85208
        VMC_CAPTURE_COUNT_DC_0_VMC_CAPTURE_COUNT_DC = 0x1ffffff
        VMC_CAPTURE_COUNT_DC_0_VMC_CAPTURE_COUNT_DC_OFFSET = 0
        VMC_CAPTURE_COUNT_DC_0_VMC_CAPTURE_COUNT_DC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CAPTURE_COUNT_FC_0
        VMC_CAPTURE_COUNT_FC_0 = 0x8520c
        VMC_CAPTURE_COUNT_FC_0_VMC_CAPTURE_COUNT_FC = 0x1ffffff
        VMC_CAPTURE_COUNT_FC_0_VMC_CAPTURE_COUNT_FC_OFFSET = 0
        VMC_CAPTURE_COUNT_FC_0_VMC_CAPTURE_COUNT_FC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_CSR_0
        VMC_DCM_CSR_0 = 0x85300
        VMC_DCM_CSR_0_VMC_DCM_CSR = 0x7fffffff
        VMC_DCM_CSR_0_VMC_DCM_CSR_OFFSET = 0
        VMC_DCM_CSR_0_VMC_DCM_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_RANGE_START_0
        VMC_DCM_RANGE_START_0 = 0x85304
        VMC_DCM_RANGE_START_0_VMC_DCM_RANGE_START = 0x1ffffff
        VMC_DCM_RANGE_START_0_VMC_DCM_RANGE_START_OFFSET = 0
        VMC_DCM_RANGE_START_0_VMC_DCM_RANGE_START_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_RANGE_STOP_0
        VMC_DCM_RANGE_STOP_0 = 0x85308
        VMC_DCM_RANGE_STOP_0_VMC_DCM_RANGE_STOP = 0x1ffffff
        VMC_DCM_RANGE_STOP_0_VMC_DCM_RANGE_STOP_OFFSET = 0
        VMC_DCM_RANGE_STOP_0_VMC_DCM_RANGE_STOP_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_HIT_COUNT_0
        VMC_DCM_HIT_COUNT_0 = 0x8530c
        VMC_DCM_HIT_COUNT_0_VMC_DCM_HIT_COUNT = 0x1ffffff
        VMC_DCM_HIT_COUNT_0_VMC_DCM_HIT_COUNT_OFFSET = 0
        VMC_DCM_HIT_COUNT_0_VMC_DCM_HIT_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_STAT_FLG_0
        VMC_STAT_FLG_0 = 0x85400
        VMC_STAT_FLG_0_VMC_STAT_FLG = 0xff
        VMC_STAT_FLG_0_VMC_STAT_FLG_OFFSET = 0
        VMC_STAT_FLG_0_VMC_STAT_FLG_RESET = 0x0
        # Definitions for VMC_VMC::VMC_STAT_FLG_SET_0
        VMC_STAT_FLG_SET_0 = 0x85404
        VMC_STAT_FLG_SET_0_VMC_STAT_FLG_SET = 0xff
        VMC_STAT_FLG_SET_0_VMC_STAT_FLG_SET_OFFSET = 0
        VMC_STAT_FLG_SET_0_VMC_STAT_FLG_SET_RESET = 0x0
        # Definitions for VMC_VMC::VMC_STAT_FLG_CLR_0
        VMC_STAT_FLG_CLR_0 = 0x85408
        VMC_STAT_FLG_CLR_0_VMC_STAT_FLG_CLR = 0xff
        VMC_STAT_FLG_CLR_0_VMC_STAT_FLG_CLR_OFFSET = 0
        VMC_STAT_FLG_CLR_0_VMC_STAT_FLG_CLR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_TRIG_FLG_EN_0
        VMC_TRIG_FLG_EN_0 = 0x85420
        VMC_TRIG_FLG_EN_0_VMC_TRIG_FLG_EN = 0xff
        VMC_TRIG_FLG_EN_0_VMC_TRIG_FLG_EN_OFFSET = 0
        VMC_TRIG_FLG_EN_0_VMC_TRIG_FLG_EN_RESET = 0x0
        # Definitions for VMC_VMC::VMC_TRIG_FLG_GEN_0
        VMC_TRIG_FLG_GEN_0 = 0x85424
        VMC_TRIG_FLG_GEN_0_VMC_TRIG_FLG_GEN = 0xff
        VMC_TRIG_FLG_GEN_0_VMC_TRIG_FLG_GEN_OFFSET = 0
        VMC_TRIG_FLG_GEN_0_VMC_TRIG_FLG_GEN_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_AUTO_INC_0
        VMC_VLC_AUTO_INC_0 = 0x84084
        VMC_VLC_AUTO_INC_0_VMC_VLC_AUTO_INC = 0x7fff
        VMC_VLC_AUTO_INC_0_VMC_VLC_AUTO_INC_OFFSET = 0
        VMC_VLC_AUTO_INC_0_VMC_VLC_AUTO_INC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_AUTO_INC_0
        VMC_CLC_AUTO_INC_0 = 0x85024
        VMC_CLC_AUTO_INC_0_VMC_CLC_AUTO_INC = 0x7f
        VMC_CLC_AUTO_INC_0_VMC_CLC_AUTO_INC_OFFSET = 0
        VMC_CLC_AUTO_INC_0_VMC_CLC_AUTO_INC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_LOCAL_CTRLR_0
        VMC_VGEN_LOCAL_CTRLR_0 = 0x82020
        VMC_VGEN_LOCAL_CTRLR_0_VMC_VGEN_LOCAL_CTRLR = 0xffffffff
        VMC_VGEN_LOCAL_CTRLR_0_VMC_VGEN_LOCAL_CTRLR_OFFSET = 0
        VMC_VGEN_LOCAL_CTRLR_0_VMC_VGEN_LOCAL_CTRLR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_DBG_EMU_ADDR_0
        VMC_VGEN_DBG_EMU_ADDR_0 = 0x82024
        VMC_VGEN_DBG_EMU_ADDR_0_VMC_VGEN_DBG_EMU_ADDR = 0xffffffff
        VMC_VGEN_DBG_EMU_ADDR_0_VMC_VGEN_DBG_EMU_ADDR_OFFSET = 0
        VMC_VGEN_DBG_EMU_ADDR_0_VMC_VGEN_DBG_EMU_ADDR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_TAGGED_COUNT_OMNI_0
        VMC_VGEN_TAGGED_COUNT_OMNI_0 = 0x82030
        VMC_VGEN_TAGGED_COUNT_OMNI_0_VMC_VGEN_TAGGED_COUNT_OMNI = 0xffffffff
        VMC_VGEN_TAGGED_COUNT_OMNI_0_VMC_VGEN_TAGGED_COUNT_OMNI_OFFSET = 0
        VMC_VGEN_TAGGED_COUNT_OMNI_0_VMC_VGEN_TAGGED_COUNT_OMNI_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_TAGGED_COUNT_VMC_0
        VMC_VGEN_TAGGED_COUNT_VMC_0 = 0x82034
        VMC_VGEN_TAGGED_COUNT_VMC_0_VMC_VGEN_TAGGED_COUNT_VMC = 0xffffffff
        VMC_VGEN_TAGGED_COUNT_VMC_0_VMC_VGEN_TAGGED_COUNT_VMC_OFFSET = 0
        VMC_VGEN_TAGGED_COUNT_VMC_0_VMC_VGEN_TAGGED_COUNT_VMC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CONCURRENT_COUNT_0
        VMC_VGEN_CONCURRENT_COUNT_0 = 0x82038
        VMC_VGEN_CONCURRENT_COUNT_0_VMC_VGEN_CONCURRENT_COUNT = 0xffffffff
        VMC_VGEN_CONCURRENT_COUNT_0_VMC_VGEN_CONCURRENT_COUNT_OFFSET = 0
        VMC_VGEN_CONCURRENT_COUNT_0_VMC_VGEN_CONCURRENT_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CONCURRENT_ERR_VAL_0
        VMC_VGEN_CONCURRENT_ERR_VAL_0 = 0x8203c
        VMC_VGEN_CONCURRENT_ERR_VAL_0_VMC_VGEN_CONCURRENT_ERR_VAL = 0xffffffff
        VMC_VGEN_CONCURRENT_ERR_VAL_0_VMC_VGEN_CONCURRENT_ERR_VAL_OFFSET = 0
        VMC_VGEN_CONCURRENT_ERR_VAL_0_VMC_VGEN_CONCURRENT_ERR_VAL_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_CYCLE_COUNT_0
        VMC_CGEN_CYCLE_COUNT_0 = 0x85210
        VMC_CGEN_CYCLE_COUNT_0_VMC_CGEN_CYCLE_COUNT = 0xffffffff
        VMC_CGEN_CYCLE_COUNT_0_VMC_CGEN_CYCLE_COUNT_OFFSET = 0
        VMC_CGEN_CYCLE_COUNT_0_VMC_CGEN_CYCLE_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_TRIGGER_COUNT_0
        VMC_CGEN_TRIGGER_COUNT_0 = 0x85218
        VMC_CGEN_TRIGGER_COUNT_0_VMC_CGEN_TRIGGER_COUNT = 0xffffffff
        VMC_CGEN_TRIGGER_COUNT_0_VMC_CGEN_TRIGGER_COUNT_OFFSET = 0
        VMC_CGEN_TRIGGER_COUNT_0_VMC_CGEN_TRIGGER_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_CAPTURE_LENGTH_0
        VMC_CGEN_CAPTURE_LENGTH_0 = 0x85220
        VMC_CGEN_CAPTURE_LENGTH_0_VMC_CGEN_CAPTURE_LENGTH = 0x1ffffff
        VMC_CGEN_CAPTURE_LENGTH_0_VMC_CGEN_CAPTURE_LENGTH_OFFSET = 0
        VMC_CGEN_CAPTURE_LENGTH_0_VMC_CGEN_CAPTURE_LENGTH_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_INPUT_FILTER_CSR_0
        VMC_CGEN_INPUT_FILTER_CSR_0 = 0x85230
        VMC_CGEN_INPUT_FILTER_CSR_0_VMC_CGEN_INPUT_FILTER_CSR = 0x7ffffff
        VMC_CGEN_INPUT_FILTER_CSR_0_VMC_CGEN_INPUT_FILTER_CSR_OFFSET = 0
        VMC_CGEN_INPUT_FILTER_CSR_0_VMC_CGEN_INPUT_FILTER_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_ARM_ADDR_0
        VMC_CGEN_ARM_ADDR_0 = 0x85234
        VMC_CGEN_ARM_ADDR_0_VMC_CGEN_ARM_ADDR = 0x1ffffff
        VMC_CGEN_ARM_ADDR_0_VMC_CGEN_ARM_ADDR_OFFSET = 0
        VMC_CGEN_ARM_ADDR_0_VMC_CGEN_ARM_ADDR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_DATA0_0
        VMC_CGEN_DBG_CAPTURE_DATA0_0 = 0x852a0
        VMC_CGEN_DBG_CAPTURE_DATA0_0_VMC_CGEN_DBG_CAPTURE_DATA0 = 0xffffffff
        VMC_CGEN_DBG_CAPTURE_DATA0_0_VMC_CGEN_DBG_CAPTURE_DATA0_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_DATA0_0_VMC_CGEN_DBG_CAPTURE_DATA0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_DATA1_0
        VMC_CGEN_DBG_CAPTURE_DATA1_0 = 0x852a4
        VMC_CGEN_DBG_CAPTURE_DATA1_0_VMC_CGEN_DBG_CAPTURE_DATA1 = 0xffff
        VMC_CGEN_DBG_CAPTURE_DATA1_0_VMC_CGEN_DBG_CAPTURE_DATA1_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_DATA1_0_VMC_CGEN_DBG_CAPTURE_DATA1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_ADDR_0
        VMC_CGEN_DBG_CAPTURE_ADDR_0 = 0x852a8
        VMC_CGEN_DBG_CAPTURE_ADDR_0_VMC_CGEN_DBG_CAPTURE_ADDR = 0xffffffff
        VMC_CGEN_DBG_CAPTURE_ADDR_0_VMC_CGEN_DBG_CAPTURE_ADDR_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_ADDR_0_VMC_CGEN_DBG_CAPTURE_ADDR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CONTEXT_DATA0_0
        VMC_CGEN_DBG_CONTEXT_DATA0_0 = 0x852b0
        VMC_CGEN_DBG_CONTEXT_DATA0_0_VMC_CGEN_DBG_CONTEXT_DATA0 = 0xffffffff
        VMC_CGEN_DBG_CONTEXT_DATA0_0_VMC_CGEN_DBG_CONTEXT_DATA0_OFFSET = 0
        VMC_CGEN_DBG_CONTEXT_DATA0_0_VMC_CGEN_DBG_CONTEXT_DATA0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CONTEXT_DATA1_0
        VMC_CGEN_DBG_CONTEXT_DATA1_0 = 0x852b4
        VMC_CGEN_DBG_CONTEXT_DATA1_0_VMC_CGEN_DBG_CONTEXT_DATA1 = 0xffff
        VMC_CGEN_DBG_CONTEXT_DATA1_0_VMC_CGEN_DBG_CONTEXT_DATA1_OFFSET = 0
        VMC_CGEN_DBG_CONTEXT_DATA1_0_VMC_CGEN_DBG_CONTEXT_DATA1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA0_0
        VMC_CGEN_DBG_STORE_DATA0_0 = 0x852c0
        VMC_CGEN_DBG_STORE_DATA0_0_VMC_CGEN_DBG_STORE_DATA0 = 0xffffffff
        VMC_CGEN_DBG_STORE_DATA0_0_VMC_CGEN_DBG_STORE_DATA0_OFFSET = 0
        VMC_CGEN_DBG_STORE_DATA0_0_VMC_CGEN_DBG_STORE_DATA0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA1_0
        VMC_CGEN_DBG_STORE_DATA1_0 = 0x852c4
        VMC_CGEN_DBG_STORE_DATA1_0_VMC_CGEN_DBG_STORE_DATA1 = 0xffffffff
        VMC_CGEN_DBG_STORE_DATA1_0_VMC_CGEN_DBG_STORE_DATA1_OFFSET = 0
        VMC_CGEN_DBG_STORE_DATA1_0_VMC_CGEN_DBG_STORE_DATA1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA2_0
        VMC_CGEN_DBG_STORE_DATA2_0 = 0x852c8
        VMC_CGEN_DBG_STORE_DATA2_0_VMC_CGEN_DBG_STORE_DATA2 = 0xffffffff
        VMC_CGEN_DBG_STORE_DATA2_0_VMC_CGEN_DBG_STORE_DATA2_OFFSET = 0
        VMC_CGEN_DBG_STORE_DATA2_0_VMC_CGEN_DBG_STORE_DATA2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_CRC32_LO_0
        VMC_CGEN_DBG_CAPTURE_CRC32_LO_0 = 0x852d0
        VMC_CGEN_DBG_CAPTURE_CRC32_LO_0_VMC_CGEN_DBG_CAPTURE_CRC32_LO = 0xffffffff
        VMC_CGEN_DBG_CAPTURE_CRC32_LO_0_VMC_CGEN_DBG_CAPTURE_CRC32_LO_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_CRC32_LO_0_VMC_CGEN_DBG_CAPTURE_CRC32_LO_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_CRC32_HI_0
        VMC_CGEN_DBG_CAPTURE_CRC32_HI_0 = 0x852d4
        VMC_CGEN_DBG_CAPTURE_CRC32_HI_0_VMC_CGEN_DBG_CAPTURE_CRC32_HI = 0xffffffff
        VMC_CGEN_DBG_CAPTURE_CRC32_HI_0_VMC_CGEN_DBG_CAPTURE_CRC32_HI_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_CRC32_HI_0_VMC_CGEN_DBG_CAPTURE_CRC32_HI_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES_CSR_0
        VMC_CGEN_DES_CSR_0 = 0x85240
        VMC_CGEN_DES_CSR_0_VMC_CGEN_DES_CSR = 0xffffffff
        VMC_CGEN_DES_CSR_0_VMC_CGEN_DES_CSR_OFFSET = 0
        VMC_CGEN_DES_CSR_0_VMC_CGEN_DES_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES_SEQNUM_0
        VMC_CGEN_DES_SEQNUM_0 = 0x85244
        VMC_CGEN_DES_SEQNUM_0_VMC_CGEN_DES_SEQNUM = 0xffffffff
        VMC_CGEN_DES_SEQNUM_0_VMC_CGEN_DES_SEQNUM_OFFSET = 0
        VMC_CGEN_DES_SEQNUM_0_VMC_CGEN_DES_SEQNUM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES_COUNT_0
        VMC_CGEN_DES_COUNT_0 = 0x85248
        VMC_CGEN_DES_COUNT_0_VMC_CGEN_DES_COUNT = 0xffffffff
        VMC_CGEN_DES_COUNT_0_VMC_CGEN_DES_COUNT_OFFSET = 0
        VMC_CGEN_DES_COUNT_0_VMC_CGEN_DES_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES0_0
        VMC_CGEN_DES0_0 = 0x85250
        VMC_CGEN_DES0_0_VMC_CGEN_DES0 = 0xffffffff
        VMC_CGEN_DES0_0_VMC_CGEN_DES0_OFFSET = 0
        VMC_CGEN_DES0_0_VMC_CGEN_DES0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES1_0
        VMC_CGEN_DES1_0 = 0x85258
        VMC_CGEN_DES1_0_VMC_CGEN_DES1 = 0xffffffff
        VMC_CGEN_DES1_0_VMC_CGEN_DES1_OFFSET = 0
        VMC_CGEN_DES1_0_VMC_CGEN_DES1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES2_0
        VMC_CGEN_DES2_0 = 0x85260
        VMC_CGEN_DES2_0_VMC_CGEN_DES2 = 0xffffffff
        VMC_CGEN_DES2_0_VMC_CGEN_DES2_OFFSET = 0
        VMC_CGEN_DES2_0_VMC_CGEN_DES2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES3_0
        VMC_CGEN_DES3_0 = 0x85268
        VMC_CGEN_DES3_0_VMC_CGEN_DES3 = 0xffffffff
        VMC_CGEN_DES3_0_VMC_CGEN_DES3_OFFSET = 0
        VMC_CGEN_DES3_0_VMC_CGEN_DES3_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES0_COUNT_0
        VMC_CGEN_DES0_COUNT_0 = 0x85254
        VMC_CGEN_DES0_COUNT_0_VMC_CGEN_DES0_COUNT = 0xffffffff
        VMC_CGEN_DES0_COUNT_0_VMC_CGEN_DES0_COUNT_OFFSET = 0
        VMC_CGEN_DES0_COUNT_0_VMC_CGEN_DES0_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES1_COUNT_0
        VMC_CGEN_DES1_COUNT_0 = 0x8525c
        VMC_CGEN_DES1_COUNT_0_VMC_CGEN_DES1_COUNT = 0xffffffff
        VMC_CGEN_DES1_COUNT_0_VMC_CGEN_DES1_COUNT_OFFSET = 0
        VMC_CGEN_DES1_COUNT_0_VMC_CGEN_DES1_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES2_COUNT_0
        VMC_CGEN_DES2_COUNT_0 = 0x85264
        VMC_CGEN_DES2_COUNT_0_VMC_CGEN_DES2_COUNT = 0xffffffff
        VMC_CGEN_DES2_COUNT_0_VMC_CGEN_DES2_COUNT_OFFSET = 0
        VMC_CGEN_DES2_COUNT_0_VMC_CGEN_DES2_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES3_COUNT_0
        VMC_CGEN_DES3_COUNT_0 = 0x8526c
        VMC_CGEN_DES3_COUNT_0_VMC_CGEN_DES3_COUNT = 0xffffffff
        VMC_CGEN_DES3_COUNT_0_VMC_CGEN_DES3_COUNT_OFFSET = 0
        VMC_CGEN_DES3_COUNT_0_VMC_CGEN_DES3_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_DES_FILTER_0
        VMC_DCM_DES_FILTER_0 = 0x85310
        VMC_DCM_DES_FILTER_0_VMC_DCM_DES_FILTER = 0xffffffff
        VMC_DCM_DES_FILTER_0_VMC_DCM_DES_FILTER_OFFSET = 0
        VMC_DCM_DES_FILTER_0_VMC_DCM_DES_FILTER_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_DES_SEQNUM_0
        VMC_DCM_DES_SEQNUM_0 = 0x85314
        VMC_DCM_DES_SEQNUM_0_VMC_DCM_DES_SEQNUM = 0xffffffff
        VMC_DCM_DES_SEQNUM_0_VMC_DCM_DES_SEQNUM_OFFSET = 0
        VMC_DCM_DES_SEQNUM_0_VMC_DCM_DES_SEQNUM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_RTE_IO_CTRL_0
        VMC_RTE_IO_CTRL_0 = 0x85430
        VMC_RTE_IO_CTRL_0_VMC_RTE_IO_CTRL = 0xffffffff
        VMC_RTE_IO_CTRL_0_VMC_RTE_IO_CTRL_OFFSET = 0
        VMC_RTE_IO_CTRL_0_VMC_RTE_IO_CTRL_RESET = 0x0
        # Definitions for VMC_VMC::VMC_RTE_IN_CSR0_0
        VMC_RTE_IN_CSR0_0 = 0x85434
        VMC_RTE_IN_CSR0_0_VMC_RTE_IN_CSR0 = 0xffffffff
        VMC_RTE_IN_CSR0_0_VMC_RTE_IN_CSR0_OFFSET = 0
        VMC_RTE_IN_CSR0_0_VMC_RTE_IN_CSR0_RESET = 0x0
 
        #class DPIN96_VMC : #VMC
        # Definitions for VMC_VMC::VMC_RST_1
        VMC_RST_1 = 0x480000
        VMC_RST_1_VMC_RST = 0x7
        VMC_RST_1_VMC_RST_OFFSET = 0
        VMC_RST_1_VMC_RST_RESET = 0x0
        # Definitions for VMC_VMC::VMC_FW_REV_1
        VMC_FW_REV_1 = 0x480004
        VMC_FW_REV_1_VMC_FW_REV = 0xffffff
        VMC_FW_REV_1_VMC_FW_REV_OFFSET = 0
        VMC_FW_REV_1_VMC_FW_REV_RESET = 0x0
        # Definitions for VMC_VMC::VMC_TEST_REG_1
        VMC_TEST_REG_1 = 0x480008
        VMC_TEST_REG_1_VMC_TEST_REG = 0xffffffff
        VMC_TEST_REG_1_VMC_TEST_REG_OFFSET = 0
        VMC_TEST_REG_1_VMC_TEST_REG_RESET = 0x0
        # Definitions for VMC_VMC::VMC_TEST_POINT_REG_1
        VMC_TEST_POINT_REG_1 = 0x48000c
        VMC_TEST_POINT_REG_1_VMC_TEST_POINT_REG = 0x1
        VMC_TEST_POINT_REG_1_VMC_TEST_POINT_REG_OFFSET = 0
        VMC_TEST_POINT_REG_1_VMC_TEST_POINT_REG_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SIGNAL_ID_1
        VMC_SIGNAL_ID_1 = 0x481000
        VMC_SIGNAL_ID_1_VMC_SIGNAL_ID = 0x1fff
        VMC_SIGNAL_ID_1_VMC_SIGNAL_ID_OFFSET = 0
        VMC_SIGNAL_ID_1_VMC_SIGNAL_ID_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SITE_ID_1
        VMC_SITE_ID_1 = 0x481100
        VMC_SITE_ID_1_VMC_SITE_ID = 0x1ff
        VMC_SITE_ID_1_VMC_SITE_ID_OFFSET = 0
        VMC_SITE_ID_1_VMC_SITE_ID_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_CFG_BUS_1
        VMC_SCAN_CFG_BUS_1 = 0x481800
        VMC_SCAN_CFG_BUS_1_VMC_SCAN_CFG_BUS = 0xffff
        VMC_SCAN_CFG_BUS_1_VMC_SCAN_CFG_BUS_OFFSET = 0
        VMC_SCAN_CFG_BUS_1_VMC_SCAN_CFG_BUS_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CSR_1
        VMC_VGEN_CSR_1 = 0x482000
        VMC_VGEN_CSR_1_VMC_VGEN_CSR = 0xffffffff
        VMC_VGEN_CSR_1_VMC_VGEN_CSR_OFFSET = 0
        VMC_VGEN_CSR_1_VMC_VGEN_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CACHE_STATUS_1
        VMC_VGEN_CACHE_STATUS_1 = 0x482004
        VMC_VGEN_CACHE_STATUS_1_VMC_VGEN_CACHE_STATUS = 0xffffffff
        VMC_VGEN_CACHE_STATUS_1_VMC_VGEN_CACHE_STATUS_OFFSET = 0
        VMC_VGEN_CACHE_STATUS_1_VMC_VGEN_CACHE_STATUS_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CSR2_1
        VMC_VGEN_CSR2_1 = 0x482008
        VMC_VGEN_CSR2_1_VMC_VGEN_CSR2 = 0xffffffff
        VMC_VGEN_CSR2_1_VMC_VGEN_CSR2_OFFSET = 0
        VMC_VGEN_CSR2_1_VMC_VGEN_CSR2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_STAT_1
        VMC_VGEN_STAT_1 = 0x48200c
        VMC_VGEN_STAT_1_VMC_VGEN_STAT = 0xffffffff
        VMC_VGEN_STAT_1_VMC_VGEN_STAT_OFFSET = 0
        VMC_VGEN_STAT_1_VMC_VGEN_STAT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_PVC_RUN_PTR_1
        VMC_PVC_RUN_PTR_1 = 0x482010
        VMC_PVC_RUN_PTR_1_VMC_PVC_RUN_PTR = 0x1ffffff
        VMC_PVC_RUN_PTR_1_VMC_PVC_RUN_PTR_OFFSET = 0
        VMC_PVC_RUN_PTR_1_VMC_PVC_RUN_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_PVC_RUN_BASE_1
        VMC_PVC_RUN_BASE_1 = 0x482014
        VMC_PVC_RUN_BASE_1_VMC_PVC_RUN_BASE = 0x1ffffc0
        VMC_PVC_RUN_BASE_1_VMC_PVC_RUN_BASE_OFFSET = 6
        VMC_PVC_RUN_BASE_1_VMC_PVC_RUN_BASE_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_IPTR_CHKSUM_1
        VMC_SEQ_IPTR_CHKSUM_1 = 0x482018
        VMC_SEQ_IPTR_CHKSUM_1_VMC_SEQ_IPTR_CHKSUM = 0xffffffff
        VMC_SEQ_IPTR_CHKSUM_1_VMC_SEQ_IPTR_CHKSUM_OFFSET = 0
        VMC_SEQ_IPTR_CHKSUM_1_VMC_SEQ_IPTR_CHKSUM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_CURR_IPTR_1
        VMC_SEQ_CURR_IPTR_1 = 0x48201c
        VMC_SEQ_CURR_IPTR_1_VMC_SEQ_CURR_IPTR = 0xffffffff
        VMC_SEQ_CURR_IPTR_1_VMC_SEQ_CURR_IPTR_OFFSET = 0
        VMC_SEQ_CURR_IPTR_1_VMC_SEQ_CURR_IPTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_4_1
        VMC_SEQ_GOTO_PTR_4_1 = 0x482050
        VMC_SEQ_GOTO_PTR_4_1_VMC_SEQ_GOTO_PTR_4 = 0x1ffffff
        VMC_SEQ_GOTO_PTR_4_1_VMC_SEQ_GOTO_PTR_4_OFFSET = 0
        VMC_SEQ_GOTO_PTR_4_1_VMC_SEQ_GOTO_PTR_4_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_5_1
        VMC_SEQ_GOTO_PTR_5_1 = 0x482054
        VMC_SEQ_GOTO_PTR_5_1_VMC_SEQ_GOTO_PTR_5 = 0x1ffffff
        VMC_SEQ_GOTO_PTR_5_1_VMC_SEQ_GOTO_PTR_5_OFFSET = 0
        VMC_SEQ_GOTO_PTR_5_1_VMC_SEQ_GOTO_PTR_5_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_6_1
        VMC_SEQ_GOTO_PTR_6_1 = 0x482058
        VMC_SEQ_GOTO_PTR_6_1_VMC_SEQ_GOTO_PTR_6 = 0x1ffffff
        VMC_SEQ_GOTO_PTR_6_1_VMC_SEQ_GOTO_PTR_6_OFFSET = 0
        VMC_SEQ_GOTO_PTR_6_1_VMC_SEQ_GOTO_PTR_6_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_7_1
        VMC_SEQ_GOTO_PTR_7_1 = 0x48205c
        VMC_SEQ_GOTO_PTR_7_1_VMC_SEQ_GOTO_PTR_7 = 0x1ffffff
        VMC_SEQ_GOTO_PTR_7_1_VMC_SEQ_GOTO_PTR_7_OFFSET = 0
        VMC_SEQ_GOTO_PTR_7_1_VMC_SEQ_GOTO_PTR_7_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_ID_1
        VMC_SCAN_ID_1 = 0x482200
        VMC_SCAN_ID_1_VMC_SCAN_ID = 0x3f
        VMC_SCAN_ID_1_VMC_SCAN_ID_OFFSET = 0
        VMC_SCAN_ID_1_VMC_SCAN_ID_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_CSR_1
        VMC_SCAN_CSR_1 = 0x483100
        VMC_SCAN_CSR_1_VMC_SCAN_CSR = 0x3ffff
        VMC_SCAN_CSR_1_VMC_SCAN_CSR_OFFSET = 0
        VMC_SCAN_CSR_1_VMC_SCAN_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_RUN_PTR_1
        VMC_SCAN_RUN_PTR_1 = 0x483110
        VMC_SCAN_RUN_PTR_1_VMC_SCAN_RUN_PTR = 0x1ffffff
        VMC_SCAN_RUN_PTR_1_VMC_SCAN_RUN_PTR_OFFSET = 0
        VMC_SCAN_RUN_PTR_1_VMC_SCAN_RUN_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SCAN_RUN_OFFSET_1
        VMC_SCAN_RUN_OFFSET_1 = 0x483114
        VMC_SCAN_RUN_OFFSET_1_VMC_SCAN_RUN_OFFSET = 0x7f
        VMC_SCAN_RUN_OFFSET_1_VMC_SCAN_RUN_OFFSET_OFFSET = 0
        VMC_SCAN_RUN_OFFSET_1_VMC_SCAN_RUN_OFFSET_RESET = 0x0
        # Definitions for VMC_VMC::VMC_PVL_STREAM_1
        VMC_PVL_STREAM_1 = 0x484000
        VMC_PVL_STREAM_1_VMC_PVL_STREAM = 0xffffffff
        VMC_PVL_STREAM_1_VMC_PVL_STREAM_OFFSET = 0
        VMC_PVL_STREAM_1_VMC_PVL_STREAM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_SVL_STREAM_1
        VMC_SVL_STREAM_1 = 0x484004
        VMC_SVL_STREAM_1_VMC_SVL_STREAM = 0xffffffff
        VMC_SVL_STREAM_1_VMC_SVL_STREAM_OFFSET = 0
        VMC_SVL_STREAM_1_VMC_SVL_STREAM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_PTR_1
        VMC_VLD_PTR_1 = 0x484010
        VMC_VLD_PTR_1_VMC_VLD_PTR = 0x1ffffff
        VMC_VLD_PTR_1_VMC_VLD_PTR_OFFSET = 0
        VMC_VLD_PTR_1_VMC_VLD_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_CSR_1
        VMC_VLD_CSR_1 = 0x484014
        VMC_VLD_CSR_1_VMC_VLD_CSR = 0x1fffffff
        VMC_VLD_CSR_1_VMC_VLD_CSR_OFFSET = 0
        VMC_VLD_CSR_1_VMC_VLD_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_COUNT_EXPECT_1
        VMC_VLD_COUNT_EXPECT_1 = 0x484018
        VMC_VLD_COUNT_EXPECT_1_VMC_VLD_COUNT_EXPECT = 0x1ffffff
        VMC_VLD_COUNT_EXPECT_1_VMC_VLD_COUNT_EXPECT_OFFSET = 0
        VMC_VLD_COUNT_EXPECT_1_VMC_VLD_COUNT_EXPECT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_COUNT_ACTUAL_1
        VMC_VLD_COUNT_ACTUAL_1 = 0x48401c
        VMC_VLD_COUNT_ACTUAL_1_VMC_VLD_COUNT_ACTUAL = 0x1ffffff
        VMC_VLD_COUNT_ACTUAL_1_VMC_VLD_COUNT_ACTUAL_OFFSET = 0
        VMC_VLD_COUNT_ACTUAL_1_VMC_VLD_COUNT_ACTUAL_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_BAD_HDR_COUNT_1
        VMC_VLD_BAD_HDR_COUNT_1 = 0x484020
        VMC_VLD_BAD_HDR_COUNT_1_VMC_VLD_BAD_HDR_COUNT = 0x1ffffff
        VMC_VLD_BAD_HDR_COUNT_1_VMC_VLD_BAD_HDR_COUNT_OFFSET = 0
        VMC_VLD_BAD_HDR_COUNT_1_VMC_VLD_BAD_HDR_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_BAD_HDR_1ST_ERR_1
        VMC_VLD_BAD_HDR_1ST_ERR_1 = 0x484028
        VMC_VLD_BAD_HDR_1ST_ERR_1_VMC_VLD_BAD_HDR_1ST_ERR = 0x1ffffff
        VMC_VLD_BAD_HDR_1ST_ERR_1_VMC_VLD_BAD_HDR_1ST_ERR_OFFSET = 0
        VMC_VLD_BAD_HDR_1ST_ERR_1_VMC_VLD_BAD_HDR_1ST_ERR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_BAD_CRC16_COUNT_1
        VMC_VLD_BAD_CRC16_COUNT_1 = 0x484024
        VMC_VLD_BAD_CRC16_COUNT_1_VMC_VLD_BAD_CRC16_COUNT = 0x1ffffff
        VMC_VLD_BAD_CRC16_COUNT_1_VMC_VLD_BAD_CRC16_COUNT_OFFSET = 0
        VMC_VLD_BAD_CRC16_COUNT_1_VMC_VLD_BAD_CRC16_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_BAD_CRC16_1ST_ERR_1
        VMC_VLD_BAD_CRC16_1ST_ERR_1 = 0x48402c
        VMC_VLD_BAD_CRC16_1ST_ERR_1_VMC_VLD_BAD_CRC16_1ST_ERR = 0x1ffffff
        VMC_VLD_BAD_CRC16_1ST_ERR_1_VMC_VLD_BAD_CRC16_1ST_ERR_OFFSET = 0
        VMC_VLD_BAD_CRC16_1ST_ERR_1_VMC_VLD_BAD_CRC16_1ST_ERR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_FINAL_CRC16_1
        VMC_VLD_FINAL_CRC16_1 = 0x484030
        VMC_VLD_FINAL_CRC16_1_VMC_VLD_FINAL_CRC16 = 0xffff
        VMC_VLD_FINAL_CRC16_1_VMC_VLD_FINAL_CRC16_OFFSET = 0
        VMC_VLD_FINAL_CRC16_1_VMC_VLD_FINAL_CRC16_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLD_FINAL_CRC32_1
        VMC_VLD_FINAL_CRC32_1 = 0x484034
        VMC_VLD_FINAL_CRC32_1_VMC_VLD_FINAL_CRC32 = 0xffffffff
        VMC_VLD_FINAL_CRC32_1_VMC_VLD_FINAL_CRC32_OFFSET = 0
        VMC_VLD_FINAL_CRC32_1_VMC_VLD_FINAL_CRC32_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DA_MASK_1
        VMC_VLC_DA_MASK_1 = 0x48403c
        VMC_VLC_DA_MASK_1_VMC_VLC_DA_MASK = 0xffffffff
        VMC_VLC_DA_MASK_1_VMC_VLC_DA_MASK_OFFSET = 0
        VMC_VLC_DA_MASK_1_VMC_VLC_DA_MASK_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_1
        VMC_VLC_DIRECT_ACCESS_1 = 0x484040
        VMC_VLC_DIRECT_ACCESS_1_VMC_VLC_DIRECT_ACCESS = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_1_VMC_VLC_DIRECT_ACCESS_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_1_VMC_VLC_DIRECT_ACCESS_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_0_1
        VMC_VLC_DIRECT_ACCESS_0_1 = 0x4840c0
        VMC_VLC_DIRECT_ACCESS_0_1_VMC_VLC_DIRECT_ACCESS_0 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_0_1_VMC_VLC_DIRECT_ACCESS_0_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_0_1_VMC_VLC_DIRECT_ACCESS_0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_1_1
        VMC_VLC_DIRECT_ACCESS_1_1 = 0x4840c8
        VMC_VLC_DIRECT_ACCESS_1_1_VMC_VLC_DIRECT_ACCESS_1 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_1_1_VMC_VLC_DIRECT_ACCESS_1_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_1_1_VMC_VLC_DIRECT_ACCESS_1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_2_1
        VMC_VLC_DIRECT_ACCESS_2_1 = 0x4840d0
        VMC_VLC_DIRECT_ACCESS_2_1_VMC_VLC_DIRECT_ACCESS_2 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_2_1_VMC_VLC_DIRECT_ACCESS_2_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_2_1_VMC_VLC_DIRECT_ACCESS_2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_3_1
        VMC_VLC_DIRECT_ACCESS_3_1 = 0x4840d8
        VMC_VLC_DIRECT_ACCESS_3_1_VMC_VLC_DIRECT_ACCESS_3 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_3_1_VMC_VLC_DIRECT_ACCESS_3_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_3_1_VMC_VLC_DIRECT_ACCESS_3_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_4_1
        VMC_VLC_DIRECT_ACCESS_4_1 = 0x4840e0
        VMC_VLC_DIRECT_ACCESS_4_1_VMC_VLC_DIRECT_ACCESS_4 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_4_1_VMC_VLC_DIRECT_ACCESS_4_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_4_1_VMC_VLC_DIRECT_ACCESS_4_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_5_1
        VMC_VLC_DIRECT_ACCESS_5_1 = 0x4840e8
        VMC_VLC_DIRECT_ACCESS_5_1_VMC_VLC_DIRECT_ACCESS_5 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_5_1_VMC_VLC_DIRECT_ACCESS_5_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_5_1_VMC_VLC_DIRECT_ACCESS_5_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_6_1
        VMC_VLC_DIRECT_ACCESS_6_1 = 0x4840f0
        VMC_VLC_DIRECT_ACCESS_6_1_VMC_VLC_DIRECT_ACCESS_6 = 0xffffffff
        VMC_VLC_DIRECT_ACCESS_6_1_VMC_VLC_DIRECT_ACCESS_6_OFFSET = 0
        VMC_VLC_DIRECT_ACCESS_6_1_VMC_VLC_DIRECT_ACCESS_6_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_0_1
        VMC_VLC_STOP_VECTOR_0_1 = 0x484060
        VMC_VLC_STOP_VECTOR_0_1_VMC_VLC_STOP_VECTOR_0 = 0xffffffff
        VMC_VLC_STOP_VECTOR_0_1_VMC_VLC_STOP_VECTOR_0_OFFSET = 0
        VMC_VLC_STOP_VECTOR_0_1_VMC_VLC_STOP_VECTOR_0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_1_1
        VMC_VLC_STOP_VECTOR_1_1 = 0x484064
        VMC_VLC_STOP_VECTOR_1_1_VMC_VLC_STOP_VECTOR_1 = 0xffffffff
        VMC_VLC_STOP_VECTOR_1_1_VMC_VLC_STOP_VECTOR_1_OFFSET = 0
        VMC_VLC_STOP_VECTOR_1_1_VMC_VLC_STOP_VECTOR_1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_2_1
        VMC_VLC_STOP_VECTOR_2_1 = 0x484068
        VMC_VLC_STOP_VECTOR_2_1_VMC_VLC_STOP_VECTOR_2 = 0xffffffff
        VMC_VLC_STOP_VECTOR_2_1_VMC_VLC_STOP_VECTOR_2_OFFSET = 0
        VMC_VLC_STOP_VECTOR_2_1_VMC_VLC_STOP_VECTOR_2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_3_1
        VMC_VLC_STOP_VECTOR_3_1 = 0x48406c
        VMC_VLC_STOP_VECTOR_3_1_VMC_VLC_STOP_VECTOR_3 = 0xffffffff
        VMC_VLC_STOP_VECTOR_3_1_VMC_VLC_STOP_VECTOR_3_OFFSET = 0
        VMC_VLC_STOP_VECTOR_3_1_VMC_VLC_STOP_VECTOR_3_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_4_1
        VMC_VLC_STOP_VECTOR_4_1 = 0x484070
        VMC_VLC_STOP_VECTOR_4_1_VMC_VLC_STOP_VECTOR_4 = 0xffffffff
        VMC_VLC_STOP_VECTOR_4_1_VMC_VLC_STOP_VECTOR_4_OFFSET = 0
        VMC_VLC_STOP_VECTOR_4_1_VMC_VLC_STOP_VECTOR_4_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_5_1
        VMC_VLC_STOP_VECTOR_5_1 = 0x484074
        VMC_VLC_STOP_VECTOR_5_1_VMC_VLC_STOP_VECTOR_5 = 0xffffffff
        VMC_VLC_STOP_VECTOR_5_1_VMC_VLC_STOP_VECTOR_5_OFFSET = 0
        VMC_VLC_STOP_VECTOR_5_1_VMC_VLC_STOP_VECTOR_5_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_6_1
        VMC_VLC_STOP_VECTOR_6_1 = 0x484078
        VMC_VLC_STOP_VECTOR_6_1_VMC_VLC_STOP_VECTOR_6 = 0xffffffff
        VMC_VLC_STOP_VECTOR_6_1_VMC_VLC_STOP_VECTOR_6_OFFSET = 0
        VMC_VLC_STOP_VECTOR_6_1_VMC_VLC_STOP_VECTOR_6_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_CSR_1
        VMC_VLC_CSR_1 = 0x484080
        VMC_VLC_CSR_1_VMC_VLC_CSR = 0x1fffffff
        VMC_VLC_CSR_1_VMC_VLC_CSR_OFFSET = 0
        VMC_VLC_CSR_1_VMC_VLC_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_1
        VMC_CLC_DIRECT_ACCESS_1 = 0x485040
        VMC_CLC_DIRECT_ACCESS_1_VMC_CLC_DIRECT_ACCESS = 0xffffffff
        VMC_CLC_DIRECT_ACCESS_1_VMC_CLC_DIRECT_ACCESS_OFFSET = 0
        VMC_CLC_DIRECT_ACCESS_1_VMC_CLC_DIRECT_ACCESS_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_0_1
        VMC_CLC_DIRECT_ACCESS_0_1 = 0x4850c0
        VMC_CLC_DIRECT_ACCESS_0_1_VMC_CLC_DIRECT_ACCESS_0 = 0xffffffff
        VMC_CLC_DIRECT_ACCESS_0_1_VMC_CLC_DIRECT_ACCESS_0_OFFSET = 0
        VMC_CLC_DIRECT_ACCESS_0_1_VMC_CLC_DIRECT_ACCESS_0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_1_1
        VMC_CLC_DIRECT_ACCESS_1_1 = 0x4850c8
        VMC_CLC_DIRECT_ACCESS_1_1_VMC_CLC_DIRECT_ACCESS_1 = 0xffffffff
        VMC_CLC_DIRECT_ACCESS_1_1_VMC_CLC_DIRECT_ACCESS_1_OFFSET = 0
        VMC_CLC_DIRECT_ACCESS_1_1_VMC_CLC_DIRECT_ACCESS_1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_2_1
        VMC_CLC_DIRECT_ACCESS_2_1 = 0x4850d0
        VMC_CLC_DIRECT_ACCESS_2_1_VMC_CLC_DIRECT_ACCESS_2 = 0xffffffff
        VMC_CLC_DIRECT_ACCESS_2_1_VMC_CLC_DIRECT_ACCESS_2_OFFSET = 0
        VMC_CLC_DIRECT_ACCESS_2_1_VMC_CLC_DIRECT_ACCESS_2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_CSR_1
        VMC_CLC_CSR_1 = 0x485020
        VMC_CLC_CSR_1_VMC_CLC_CSR = 0x1fffffff
        VMC_CLC_CSR_1_VMC_CLC_CSR_OFFSET = 0
        VMC_CLC_CSR_1_VMC_CLC_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_PTR_1
        VMC_CLC_PTR_1 = 0x485000
        VMC_CLC_PTR_1_VMC_CLC_PTR = 0x1ffffff
        VMC_CLC_PTR_1_VMC_CLC_PTR_OFFSET = 0
        VMC_CLC_PTR_1_VMC_CLC_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CSC_CSR_1
        VMC_CSC_CSR_1 = 0x485104
        VMC_CSC_CSR_1_VMC_CSC_CSR = 0x3ffffff
        VMC_CSC_CSR_1_VMC_CSC_CSR_OFFSET = 0
        VMC_CSC_CSR_1_VMC_CSC_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CSC_PTR_1
        VMC_CSC_PTR_1 = 0x485100
        VMC_CSC_PTR_1_VMC_CSC_PTR = 0x1ffffff
        VMC_CSC_PTR_1_VMC_CSC_PTR_OFFSET = 0
        VMC_CSC_PTR_1_VMC_CSC_PTR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_CSR_1
        VMC_CGEN_CSR_1 = 0x485200
        VMC_CGEN_CSR_1_VMC_CGEN_CSR = 0xfffff
        VMC_CGEN_CSR_1_VMC_CGEN_CSR_OFFSET = 0
        VMC_CGEN_CSR_1_VMC_CGEN_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CAPTURE_COUNT_1
        VMC_CAPTURE_COUNT_1 = 0x485204
        VMC_CAPTURE_COUNT_1_VMC_CAPTURE_COUNT = 0x1ffffff
        VMC_CAPTURE_COUNT_1_VMC_CAPTURE_COUNT_OFFSET = 0
        VMC_CAPTURE_COUNT_1_VMC_CAPTURE_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CAPTURE_COUNT_DC_1
        VMC_CAPTURE_COUNT_DC_1 = 0x485208
        VMC_CAPTURE_COUNT_DC_1_VMC_CAPTURE_COUNT_DC = 0x1ffffff
        VMC_CAPTURE_COUNT_DC_1_VMC_CAPTURE_COUNT_DC_OFFSET = 0
        VMC_CAPTURE_COUNT_DC_1_VMC_CAPTURE_COUNT_DC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CAPTURE_COUNT_FC_1
        VMC_CAPTURE_COUNT_FC_1 = 0x48520c
        VMC_CAPTURE_COUNT_FC_1_VMC_CAPTURE_COUNT_FC = 0x1ffffff
        VMC_CAPTURE_COUNT_FC_1_VMC_CAPTURE_COUNT_FC_OFFSET = 0
        VMC_CAPTURE_COUNT_FC_1_VMC_CAPTURE_COUNT_FC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_CSR_1
        VMC_DCM_CSR_1 = 0x485300
        VMC_DCM_CSR_1_VMC_DCM_CSR = 0x7fffffff
        VMC_DCM_CSR_1_VMC_DCM_CSR_OFFSET = 0
        VMC_DCM_CSR_1_VMC_DCM_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_RANGE_START_1
        VMC_DCM_RANGE_START_1 = 0x485304
        VMC_DCM_RANGE_START_1_VMC_DCM_RANGE_START = 0x1ffffff
        VMC_DCM_RANGE_START_1_VMC_DCM_RANGE_START_OFFSET = 0
        VMC_DCM_RANGE_START_1_VMC_DCM_RANGE_START_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_RANGE_STOP_1
        VMC_DCM_RANGE_STOP_1 = 0x485308
        VMC_DCM_RANGE_STOP_1_VMC_DCM_RANGE_STOP = 0x1ffffff
        VMC_DCM_RANGE_STOP_1_VMC_DCM_RANGE_STOP_OFFSET = 0
        VMC_DCM_RANGE_STOP_1_VMC_DCM_RANGE_STOP_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_HIT_COUNT_1
        VMC_DCM_HIT_COUNT_1 = 0x48530c
        VMC_DCM_HIT_COUNT_1_VMC_DCM_HIT_COUNT = 0x1ffffff
        VMC_DCM_HIT_COUNT_1_VMC_DCM_HIT_COUNT_OFFSET = 0
        VMC_DCM_HIT_COUNT_1_VMC_DCM_HIT_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_STAT_FLG_1
        VMC_STAT_FLG_1 = 0x485400
        VMC_STAT_FLG_1_VMC_STAT_FLG = 0xff
        VMC_STAT_FLG_1_VMC_STAT_FLG_OFFSET = 0
        VMC_STAT_FLG_1_VMC_STAT_FLG_RESET = 0x0
        # Definitions for VMC_VMC::VMC_STAT_FLG_SET_1
        VMC_STAT_FLG_SET_1 = 0x485404
        VMC_STAT_FLG_SET_1_VMC_STAT_FLG_SET = 0xff
        VMC_STAT_FLG_SET_1_VMC_STAT_FLG_SET_OFFSET = 0
        VMC_STAT_FLG_SET_1_VMC_STAT_FLG_SET_RESET = 0x0
        # Definitions for VMC_VMC::VMC_STAT_FLG_CLR_1
        VMC_STAT_FLG_CLR_1 = 0x485408
        VMC_STAT_FLG_CLR_1_VMC_STAT_FLG_CLR = 0xff
        VMC_STAT_FLG_CLR_1_VMC_STAT_FLG_CLR_OFFSET = 0
        VMC_STAT_FLG_CLR_1_VMC_STAT_FLG_CLR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_TRIG_FLG_EN_1
        VMC_TRIG_FLG_EN_1 = 0x485420
        VMC_TRIG_FLG_EN_1_VMC_TRIG_FLG_EN = 0xff
        VMC_TRIG_FLG_EN_1_VMC_TRIG_FLG_EN_OFFSET = 0
        VMC_TRIG_FLG_EN_1_VMC_TRIG_FLG_EN_RESET = 0x0
        # Definitions for VMC_VMC::VMC_TRIG_FLG_GEN_1
        VMC_TRIG_FLG_GEN_1 = 0x485424
        VMC_TRIG_FLG_GEN_1_VMC_TRIG_FLG_GEN = 0xff
        VMC_TRIG_FLG_GEN_1_VMC_TRIG_FLG_GEN_OFFSET = 0
        VMC_TRIG_FLG_GEN_1_VMC_TRIG_FLG_GEN_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VLC_AUTO_INC_1
        VMC_VLC_AUTO_INC_1 = 0x484084
        VMC_VLC_AUTO_INC_1_VMC_VLC_AUTO_INC = 0x7fff
        VMC_VLC_AUTO_INC_1_VMC_VLC_AUTO_INC_OFFSET = 0
        VMC_VLC_AUTO_INC_1_VMC_VLC_AUTO_INC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CLC_AUTO_INC_1
        VMC_CLC_AUTO_INC_1 = 0x485024
        VMC_CLC_AUTO_INC_1_VMC_CLC_AUTO_INC = 0x7f
        VMC_CLC_AUTO_INC_1_VMC_CLC_AUTO_INC_OFFSET = 0
        VMC_CLC_AUTO_INC_1_VMC_CLC_AUTO_INC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_LOCAL_CTRLR_1
        VMC_VGEN_LOCAL_CTRLR_1 = 0x482020
        VMC_VGEN_LOCAL_CTRLR_1_VMC_VGEN_LOCAL_CTRLR = 0xffffffff
        VMC_VGEN_LOCAL_CTRLR_1_VMC_VGEN_LOCAL_CTRLR_OFFSET = 0
        VMC_VGEN_LOCAL_CTRLR_1_VMC_VGEN_LOCAL_CTRLR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_DBG_EMU_ADDR_1
        VMC_VGEN_DBG_EMU_ADDR_1 = 0x482024
        VMC_VGEN_DBG_EMU_ADDR_1_VMC_VGEN_DBG_EMU_ADDR = 0xffffffff
        VMC_VGEN_DBG_EMU_ADDR_1_VMC_VGEN_DBG_EMU_ADDR_OFFSET = 0
        VMC_VGEN_DBG_EMU_ADDR_1_VMC_VGEN_DBG_EMU_ADDR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_TAGGED_COUNT_OMNI_1
        VMC_VGEN_TAGGED_COUNT_OMNI_1 = 0x482030
        VMC_VGEN_TAGGED_COUNT_OMNI_1_VMC_VGEN_TAGGED_COUNT_OMNI = 0xffffffff
        VMC_VGEN_TAGGED_COUNT_OMNI_1_VMC_VGEN_TAGGED_COUNT_OMNI_OFFSET = 0
        VMC_VGEN_TAGGED_COUNT_OMNI_1_VMC_VGEN_TAGGED_COUNT_OMNI_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_TAGGED_COUNT_VMC_1
        VMC_VGEN_TAGGED_COUNT_VMC_1 = 0x482034
        VMC_VGEN_TAGGED_COUNT_VMC_1_VMC_VGEN_TAGGED_COUNT_VMC = 0xffffffff
        VMC_VGEN_TAGGED_COUNT_VMC_1_VMC_VGEN_TAGGED_COUNT_VMC_OFFSET = 0
        VMC_VGEN_TAGGED_COUNT_VMC_1_VMC_VGEN_TAGGED_COUNT_VMC_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CONCURRENT_COUNT_1
        VMC_VGEN_CONCURRENT_COUNT_1 = 0x482038
        VMC_VGEN_CONCURRENT_COUNT_1_VMC_VGEN_CONCURRENT_COUNT = 0xffffffff
        VMC_VGEN_CONCURRENT_COUNT_1_VMC_VGEN_CONCURRENT_COUNT_OFFSET = 0
        VMC_VGEN_CONCURRENT_COUNT_1_VMC_VGEN_CONCURRENT_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_VGEN_CONCURRENT_ERR_VAL_1
        VMC_VGEN_CONCURRENT_ERR_VAL_1 = 0x48203c
        VMC_VGEN_CONCURRENT_ERR_VAL_1_VMC_VGEN_CONCURRENT_ERR_VAL = 0xffffffff
        VMC_VGEN_CONCURRENT_ERR_VAL_1_VMC_VGEN_CONCURRENT_ERR_VAL_OFFSET = 0
        VMC_VGEN_CONCURRENT_ERR_VAL_1_VMC_VGEN_CONCURRENT_ERR_VAL_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_CYCLE_COUNT_1
        VMC_CGEN_CYCLE_COUNT_1 = 0x485210
        VMC_CGEN_CYCLE_COUNT_1_VMC_CGEN_CYCLE_COUNT = 0xffffffff
        VMC_CGEN_CYCLE_COUNT_1_VMC_CGEN_CYCLE_COUNT_OFFSET = 0
        VMC_CGEN_CYCLE_COUNT_1_VMC_CGEN_CYCLE_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_TRIGGER_COUNT_1
        VMC_CGEN_TRIGGER_COUNT_1 = 0x485218
        VMC_CGEN_TRIGGER_COUNT_1_VMC_CGEN_TRIGGER_COUNT = 0xffffffff
        VMC_CGEN_TRIGGER_COUNT_1_VMC_CGEN_TRIGGER_COUNT_OFFSET = 0
        VMC_CGEN_TRIGGER_COUNT_1_VMC_CGEN_TRIGGER_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_CAPTURE_LENGTH_1
        VMC_CGEN_CAPTURE_LENGTH_1 = 0x485220
        VMC_CGEN_CAPTURE_LENGTH_1_VMC_CGEN_CAPTURE_LENGTH = 0x1ffffff
        VMC_CGEN_CAPTURE_LENGTH_1_VMC_CGEN_CAPTURE_LENGTH_OFFSET = 0
        VMC_CGEN_CAPTURE_LENGTH_1_VMC_CGEN_CAPTURE_LENGTH_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_INPUT_FILTER_CSR_1
        VMC_CGEN_INPUT_FILTER_CSR_1 = 0x485230
        VMC_CGEN_INPUT_FILTER_CSR_1_VMC_CGEN_INPUT_FILTER_CSR = 0x7ffffff
        VMC_CGEN_INPUT_FILTER_CSR_1_VMC_CGEN_INPUT_FILTER_CSR_OFFSET = 0
        VMC_CGEN_INPUT_FILTER_CSR_1_VMC_CGEN_INPUT_FILTER_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_ARM_ADDR_1
        VMC_CGEN_ARM_ADDR_1 = 0x485234
        VMC_CGEN_ARM_ADDR_1_VMC_CGEN_ARM_ADDR = 0x1ffffff
        VMC_CGEN_ARM_ADDR_1_VMC_CGEN_ARM_ADDR_OFFSET = 0
        VMC_CGEN_ARM_ADDR_1_VMC_CGEN_ARM_ADDR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_DATA0_1
        VMC_CGEN_DBG_CAPTURE_DATA0_1 = 0x4852a0
        VMC_CGEN_DBG_CAPTURE_DATA0_1_VMC_CGEN_DBG_CAPTURE_DATA0 = 0xffffffff
        VMC_CGEN_DBG_CAPTURE_DATA0_1_VMC_CGEN_DBG_CAPTURE_DATA0_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_DATA0_1_VMC_CGEN_DBG_CAPTURE_DATA0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_DATA1_1
        VMC_CGEN_DBG_CAPTURE_DATA1_1 = 0x4852a4
        VMC_CGEN_DBG_CAPTURE_DATA1_1_VMC_CGEN_DBG_CAPTURE_DATA1 = 0xffff
        VMC_CGEN_DBG_CAPTURE_DATA1_1_VMC_CGEN_DBG_CAPTURE_DATA1_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_DATA1_1_VMC_CGEN_DBG_CAPTURE_DATA1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_ADDR_1
        VMC_CGEN_DBG_CAPTURE_ADDR_1 = 0x4852a8
        VMC_CGEN_DBG_CAPTURE_ADDR_1_VMC_CGEN_DBG_CAPTURE_ADDR = 0xffffffff
        VMC_CGEN_DBG_CAPTURE_ADDR_1_VMC_CGEN_DBG_CAPTURE_ADDR_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_ADDR_1_VMC_CGEN_DBG_CAPTURE_ADDR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CONTEXT_DATA0_1
        VMC_CGEN_DBG_CONTEXT_DATA0_1 = 0x4852b0
        VMC_CGEN_DBG_CONTEXT_DATA0_1_VMC_CGEN_DBG_CONTEXT_DATA0 = 0xffffffff
        VMC_CGEN_DBG_CONTEXT_DATA0_1_VMC_CGEN_DBG_CONTEXT_DATA0_OFFSET = 0
        VMC_CGEN_DBG_CONTEXT_DATA0_1_VMC_CGEN_DBG_CONTEXT_DATA0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CONTEXT_DATA1_1
        VMC_CGEN_DBG_CONTEXT_DATA1_1 = 0x4852b4
        VMC_CGEN_DBG_CONTEXT_DATA1_1_VMC_CGEN_DBG_CONTEXT_DATA1 = 0xffff
        VMC_CGEN_DBG_CONTEXT_DATA1_1_VMC_CGEN_DBG_CONTEXT_DATA1_OFFSET = 0
        VMC_CGEN_DBG_CONTEXT_DATA1_1_VMC_CGEN_DBG_CONTEXT_DATA1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA0_1
        VMC_CGEN_DBG_STORE_DATA0_1 = 0x4852c0
        VMC_CGEN_DBG_STORE_DATA0_1_VMC_CGEN_DBG_STORE_DATA0 = 0xffffffff
        VMC_CGEN_DBG_STORE_DATA0_1_VMC_CGEN_DBG_STORE_DATA0_OFFSET = 0
        VMC_CGEN_DBG_STORE_DATA0_1_VMC_CGEN_DBG_STORE_DATA0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA1_1
        VMC_CGEN_DBG_STORE_DATA1_1 = 0x4852c4
        VMC_CGEN_DBG_STORE_DATA1_1_VMC_CGEN_DBG_STORE_DATA1 = 0xffffffff
        VMC_CGEN_DBG_STORE_DATA1_1_VMC_CGEN_DBG_STORE_DATA1_OFFSET = 0
        VMC_CGEN_DBG_STORE_DATA1_1_VMC_CGEN_DBG_STORE_DATA1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA2_1
        VMC_CGEN_DBG_STORE_DATA2_1 = 0x4852c8
        VMC_CGEN_DBG_STORE_DATA2_1_VMC_CGEN_DBG_STORE_DATA2 = 0xffffffff
        VMC_CGEN_DBG_STORE_DATA2_1_VMC_CGEN_DBG_STORE_DATA2_OFFSET = 0
        VMC_CGEN_DBG_STORE_DATA2_1_VMC_CGEN_DBG_STORE_DATA2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_CRC32_LO_1
        VMC_CGEN_DBG_CAPTURE_CRC32_LO_1 = 0x4852d0
        VMC_CGEN_DBG_CAPTURE_CRC32_LO_1_VMC_CGEN_DBG_CAPTURE_CRC32_LO = 0xffffffff
        VMC_CGEN_DBG_CAPTURE_CRC32_LO_1_VMC_CGEN_DBG_CAPTURE_CRC32_LO_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_CRC32_LO_1_VMC_CGEN_DBG_CAPTURE_CRC32_LO_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_CRC32_HI_1
        VMC_CGEN_DBG_CAPTURE_CRC32_HI_1 = 0x4852d4
        VMC_CGEN_DBG_CAPTURE_CRC32_HI_1_VMC_CGEN_DBG_CAPTURE_CRC32_HI = 0xffffffff
        VMC_CGEN_DBG_CAPTURE_CRC32_HI_1_VMC_CGEN_DBG_CAPTURE_CRC32_HI_OFFSET = 0
        VMC_CGEN_DBG_CAPTURE_CRC32_HI_1_VMC_CGEN_DBG_CAPTURE_CRC32_HI_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES_CSR_1
        VMC_CGEN_DES_CSR_1 = 0x485240
        VMC_CGEN_DES_CSR_1_VMC_CGEN_DES_CSR = 0xffffffff
        VMC_CGEN_DES_CSR_1_VMC_CGEN_DES_CSR_OFFSET = 0
        VMC_CGEN_DES_CSR_1_VMC_CGEN_DES_CSR_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES_SEQNUM_1
        VMC_CGEN_DES_SEQNUM_1 = 0x485244
        VMC_CGEN_DES_SEQNUM_1_VMC_CGEN_DES_SEQNUM = 0xffffffff
        VMC_CGEN_DES_SEQNUM_1_VMC_CGEN_DES_SEQNUM_OFFSET = 0
        VMC_CGEN_DES_SEQNUM_1_VMC_CGEN_DES_SEQNUM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES_COUNT_1
        VMC_CGEN_DES_COUNT_1 = 0x485248
        VMC_CGEN_DES_COUNT_1_VMC_CGEN_DES_COUNT = 0xffffffff
        VMC_CGEN_DES_COUNT_1_VMC_CGEN_DES_COUNT_OFFSET = 0
        VMC_CGEN_DES_COUNT_1_VMC_CGEN_DES_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES0_1
        VMC_CGEN_DES0_1 = 0x485250
        VMC_CGEN_DES0_1_VMC_CGEN_DES0 = 0xffffffff
        VMC_CGEN_DES0_1_VMC_CGEN_DES0_OFFSET = 0
        VMC_CGEN_DES0_1_VMC_CGEN_DES0_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES1_1
        VMC_CGEN_DES1_1 = 0x485258
        VMC_CGEN_DES1_1_VMC_CGEN_DES1 = 0xffffffff
        VMC_CGEN_DES1_1_VMC_CGEN_DES1_OFFSET = 0
        VMC_CGEN_DES1_1_VMC_CGEN_DES1_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES2_1
        VMC_CGEN_DES2_1 = 0x485260
        VMC_CGEN_DES2_1_VMC_CGEN_DES2 = 0xffffffff
        VMC_CGEN_DES2_1_VMC_CGEN_DES2_OFFSET = 0
        VMC_CGEN_DES2_1_VMC_CGEN_DES2_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES3_1
        VMC_CGEN_DES3_1 = 0x485268
        VMC_CGEN_DES3_1_VMC_CGEN_DES3 = 0xffffffff
        VMC_CGEN_DES3_1_VMC_CGEN_DES3_OFFSET = 0
        VMC_CGEN_DES3_1_VMC_CGEN_DES3_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES0_COUNT_1
        VMC_CGEN_DES0_COUNT_1 = 0x485254
        VMC_CGEN_DES0_COUNT_1_VMC_CGEN_DES0_COUNT = 0xffffffff
        VMC_CGEN_DES0_COUNT_1_VMC_CGEN_DES0_COUNT_OFFSET = 0
        VMC_CGEN_DES0_COUNT_1_VMC_CGEN_DES0_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES1_COUNT_1
        VMC_CGEN_DES1_COUNT_1 = 0x48525c
        VMC_CGEN_DES1_COUNT_1_VMC_CGEN_DES1_COUNT = 0xffffffff
        VMC_CGEN_DES1_COUNT_1_VMC_CGEN_DES1_COUNT_OFFSET = 0
        VMC_CGEN_DES1_COUNT_1_VMC_CGEN_DES1_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES2_COUNT_1
        VMC_CGEN_DES2_COUNT_1 = 0x485264
        VMC_CGEN_DES2_COUNT_1_VMC_CGEN_DES2_COUNT = 0xffffffff
        VMC_CGEN_DES2_COUNT_1_VMC_CGEN_DES2_COUNT_OFFSET = 0
        VMC_CGEN_DES2_COUNT_1_VMC_CGEN_DES2_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_CGEN_DES3_COUNT_1
        VMC_CGEN_DES3_COUNT_1 = 0x48526c
        VMC_CGEN_DES3_COUNT_1_VMC_CGEN_DES3_COUNT = 0xffffffff
        VMC_CGEN_DES3_COUNT_1_VMC_CGEN_DES3_COUNT_OFFSET = 0
        VMC_CGEN_DES3_COUNT_1_VMC_CGEN_DES3_COUNT_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_DES_FILTER_1
        VMC_DCM_DES_FILTER_1 = 0x485310
        VMC_DCM_DES_FILTER_1_VMC_DCM_DES_FILTER = 0xffffffff
        VMC_DCM_DES_FILTER_1_VMC_DCM_DES_FILTER_OFFSET = 0
        VMC_DCM_DES_FILTER_1_VMC_DCM_DES_FILTER_RESET = 0x0
        # Definitions for VMC_VMC::VMC_DCM_DES_SEQNUM_1
        VMC_DCM_DES_SEQNUM_1 = 0x485314
        VMC_DCM_DES_SEQNUM_1_VMC_DCM_DES_SEQNUM = 0xffffffff
        VMC_DCM_DES_SEQNUM_1_VMC_DCM_DES_SEQNUM_OFFSET = 0
        VMC_DCM_DES_SEQNUM_1_VMC_DCM_DES_SEQNUM_RESET = 0x0
        # Definitions for VMC_VMC::VMC_RTE_IO_CTRL_1
        VMC_RTE_IO_CTRL_1 = 0x485430
        VMC_RTE_IO_CTRL_1_VMC_RTE_IO_CTRL = 0xffffffff
        VMC_RTE_IO_CTRL_1_VMC_RTE_IO_CTRL_OFFSET = 0
        VMC_RTE_IO_CTRL_1_VMC_RTE_IO_CTRL_RESET = 0x0
        # Definitions for VMC_VMC::VMC_RTE_IN_CSR0_1
        VMC_RTE_IN_CSR0_1 = 0x485434
        VMC_RTE_IN_CSR0_1_VMC_RTE_IN_CSR0 = 0xffffffff
        VMC_RTE_IN_CSR0_1_VMC_RTE_IN_CSR0_OFFSET = 0
        VMC_RTE_IN_CSR0_1_VMC_RTE_IN_CSR0_RESET = 0x0
    class DPIN96_VMC_32MEG : #VMC_32meg
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA0_0
        VMC_VMM_DA0_0 = 0x84f00
        VMC_VMM_DA0_0_VMC_VMM_DA0 = 0xffffffff
        VMC_VMM_DA0_0_VMC_VMM_DA0_OFFSET = 0
        VMC_VMM_DA0_0_VMC_VMM_DA0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA1_0
        VMC_VMM_DA1_0 = 0x84f04
        VMC_VMM_DA1_0_VMC_VMM_DA1 = 0xffffffff
        VMC_VMM_DA1_0_VMC_VMM_DA1_OFFSET = 0
        VMC_VMM_DA1_0_VMC_VMM_DA1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA2_0
        VMC_VMM_DA2_0 = 0x84f08
        VMC_VMM_DA2_0_VMC_VMM_DA2 = 0xffffffff
        VMC_VMM_DA2_0_VMC_VMM_DA2_OFFSET = 0
        VMC_VMM_DA2_0_VMC_VMM_DA2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA3_0
        VMC_VMM_DA3_0 = 0x84f0c
        VMC_VMM_DA3_0_VMC_VMM_DA3 = 0xffffffff
        VMC_VMM_DA3_0_VMC_VMM_DA3_OFFSET = 0
        VMC_VMM_DA3_0_VMC_VMM_DA3_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA4_0
        VMC_VMM_DA4_0 = 0x84f10
        VMC_VMM_DA4_0_VMC_VMM_DA4 = 0xffffffff
        VMC_VMM_DA4_0_VMC_VMM_DA4_OFFSET = 0
        VMC_VMM_DA4_0_VMC_VMM_DA4_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA5_0
        VMC_VMM_DA5_0 = 0x84f14
        VMC_VMM_DA5_0_VMC_VMM_DA5 = 0xffffffff
        VMC_VMM_DA5_0_VMC_VMM_DA5_OFFSET = 0
        VMC_VMM_DA5_0_VMC_VMM_DA5_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA6_0
        VMC_VMM_DA6_0 = 0x84f18
        VMC_VMM_DA6_0_VMC_VMM_DA6 = 0xffffffff
        VMC_VMM_DA6_0_VMC_VMM_DA6_OFFSET = 0
        VMC_VMM_DA6_0_VMC_VMM_DA6_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK0_0
        VMC_VMM_MSK0_0 = 0x84f1c
        VMC_VMM_MSK0_0_VMC_VMM_MSK0 = 0xffffffff
        VMC_VMM_MSK0_0_VMC_VMM_MSK0_OFFSET = 0
        VMC_VMM_MSK0_0_VMC_VMM_MSK0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK1_0
        VMC_VMM_MSK1_0 = 0x84f20
        VMC_VMM_MSK1_0_VMC_VMM_MSK1 = 0xffffffff
        VMC_VMM_MSK1_0_VMC_VMM_MSK1_OFFSET = 0
        VMC_VMM_MSK1_0_VMC_VMM_MSK1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK2_0
        VMC_VMM_MSK2_0 = 0x84f24
        VMC_VMM_MSK2_0_VMC_VMM_MSK2 = 0xffffffff
        VMC_VMM_MSK2_0_VMC_VMM_MSK2_OFFSET = 0
        VMC_VMM_MSK2_0_VMC_VMM_MSK2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK3_0
        VMC_VMM_MSK3_0 = 0x84f28
        VMC_VMM_MSK3_0_VMC_VMM_MSK3 = 0xffffffff
        VMC_VMM_MSK3_0_VMC_VMM_MSK3_OFFSET = 0
        VMC_VMM_MSK3_0_VMC_VMM_MSK3_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK4_0
        VMC_VMM_MSK4_0 = 0x84f2c
        VMC_VMM_MSK4_0_VMC_VMM_MSK4 = 0xffffffff
        VMC_VMM_MSK4_0_VMC_VMM_MSK4_OFFSET = 0
        VMC_VMM_MSK4_0_VMC_VMM_MSK4_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK5_0
        VMC_VMM_MSK5_0 = 0x84f30
        VMC_VMM_MSK5_0_VMC_VMM_MSK5 = 0xffffffff
        VMC_VMM_MSK5_0_VMC_VMM_MSK5_OFFSET = 0
        VMC_VMM_MSK5_0_VMC_VMM_MSK5_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK6_0
        VMC_VMM_MSK6_0 = 0x84f34
        VMC_VMM_MSK6_0_VMC_VMM_MSK6 = 0xffffffff
        VMC_VMM_MSK6_0_VMC_VMM_MSK6_OFFSET = 0
        VMC_VMM_MSK6_0_VMC_VMM_MSK6_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP0_0
        VMC_VMM_EXP0_0 = 0x84f38
        VMC_VMM_EXP0_0_VMC_VMM_EXP0 = 0xffffffff
        VMC_VMM_EXP0_0_VMC_VMM_EXP0_OFFSET = 0
        VMC_VMM_EXP0_0_VMC_VMM_EXP0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP1_0
        VMC_VMM_EXP1_0 = 0x84f3c
        VMC_VMM_EXP1_0_VMC_VMM_EXP1 = 0xffffffff
        VMC_VMM_EXP1_0_VMC_VMM_EXP1_OFFSET = 0
        VMC_VMM_EXP1_0_VMC_VMM_EXP1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP2_0
        VMC_VMM_EXP2_0 = 0x84f40
        VMC_VMM_EXP2_0_VMC_VMM_EXP2 = 0xffffffff
        VMC_VMM_EXP2_0_VMC_VMM_EXP2_OFFSET = 0
        VMC_VMM_EXP2_0_VMC_VMM_EXP2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP3_0
        VMC_VMM_EXP3_0 = 0x84f44
        VMC_VMM_EXP3_0_VMC_VMM_EXP3 = 0xffffffff
        VMC_VMM_EXP3_0_VMC_VMM_EXP3_OFFSET = 0
        VMC_VMM_EXP3_0_VMC_VMM_EXP3_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP4_0
        VMC_VMM_EXP4_0 = 0x84f48
        VMC_VMM_EXP4_0_VMC_VMM_EXP4 = 0xffffffff
        VMC_VMM_EXP4_0_VMC_VMM_EXP4_OFFSET = 0
        VMC_VMM_EXP4_0_VMC_VMM_EXP4_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP5_0
        VMC_VMM_EXP5_0 = 0x84f4c
        VMC_VMM_EXP5_0_VMC_VMM_EXP5 = 0xffffffff
        VMC_VMM_EXP5_0_VMC_VMM_EXP5_OFFSET = 0
        VMC_VMM_EXP5_0_VMC_VMM_EXP5_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP6_0
        VMC_VMM_EXP6_0 = 0x84f50
        VMC_VMM_EXP6_0_VMC_VMM_EXP6 = 0xffffffff
        VMC_VMM_EXP6_0_VMC_VMM_EXP6_OFFSET = 0
        VMC_VMM_EXP6_0_VMC_VMM_EXP6_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_START_PTR_0
        VMC_VMM_START_PTR_0 = 0x84f54
        VMC_VMM_START_PTR_0_VMC_VMM_START_PTR = 0x1ffffff
        VMC_VMM_START_PTR_0_VMC_VMM_START_PTR_OFFSET = 0
        VMC_VMM_START_PTR_0_VMC_VMM_START_PTR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_STOP_PTR_0
        VMC_VMM_STOP_PTR_0 = 0x84f58
        VMC_VMM_STOP_PTR_0_VMC_VMM_STOP_PTR = 0x1ffffff
        VMC_VMM_STOP_PTR_0_VMC_VMM_STOP_PTR_OFFSET = 0
        VMC_VMM_STOP_PTR_0_VMC_VMM_STOP_PTR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_CSR_0
        VMC_VMM_CSR_0 = 0x84f5c
        VMC_VMM_CSR_0_VMC_VMM_CSR = 0xffffffff
        VMC_VMM_CSR_0_VMC_VMM_CSR_OFFSET = 0
        VMC_VMM_CSR_0_VMC_VMM_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MEM_ERR_CNT_0
        VMC_VMM_MEM_ERR_CNT_0 = 0x84f60
        VMC_VMM_MEM_ERR_CNT_0_VMC_VMM_MEM_ERR_CNT = 0x1ffffff
        VMC_VMM_MEM_ERR_CNT_0_VMC_VMM_MEM_ERR_CNT_OFFSET = 0
        VMC_VMM_MEM_ERR_CNT_0_VMC_VMM_MEM_ERR_CNT_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_ERR_ADDR_0
        VMC_VMM_ERR_ADDR_0 = 0x84f64
        VMC_VMM_ERR_ADDR_0_VMC_VMM_ERR_ADDR = 0x1ffffff
        VMC_VMM_ERR_ADDR_0_VMC_VMM_ERR_ADDR_OFFSET = 0
        VMC_VMM_ERR_ADDR_0_VMC_VMM_ERR_ADDR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA0_0
        VMC_CMM_DA0_0 = 0x85f80
        VMC_CMM_DA0_0_VMC_CMM_DA0 = 0xffffffff
        VMC_CMM_DA0_0_VMC_CMM_DA0_OFFSET = 0
        VMC_CMM_DA0_0_VMC_CMM_DA0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA1_0
        VMC_CMM_DA1_0 = 0x85f84
        VMC_CMM_DA1_0_VMC_CMM_DA1 = 0xffffffff
        VMC_CMM_DA1_0_VMC_CMM_DA1_OFFSET = 0
        VMC_CMM_DA1_0_VMC_CMM_DA1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA2_0
        VMC_CMM_DA2_0 = 0x85f88
        VMC_CMM_DA2_0_VMC_CMM_DA2 = 0xffffffff
        VMC_CMM_DA2_0_VMC_CMM_DA2_OFFSET = 0
        VMC_CMM_DA2_0_VMC_CMM_DA2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK0_0
        VMC_CMM_MSK0_0 = 0x85f8c
        VMC_CMM_MSK0_0_VMC_CMM_MSK0 = 0xffffffff
        VMC_CMM_MSK0_0_VMC_CMM_MSK0_OFFSET = 0
        VMC_CMM_MSK0_0_VMC_CMM_MSK0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK1_0
        VMC_CMM_MSK1_0 = 0x85f90
        VMC_CMM_MSK1_0_VMC_CMM_MSK1 = 0xffffffff
        VMC_CMM_MSK1_0_VMC_CMM_MSK1_OFFSET = 0
        VMC_CMM_MSK1_0_VMC_CMM_MSK1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK2_0
        VMC_CMM_MSK2_0 = 0x85f94
        VMC_CMM_MSK2_0_VMC_CMM_MSK2 = 0xffffffff
        VMC_CMM_MSK2_0_VMC_CMM_MSK2_OFFSET = 0
        VMC_CMM_MSK2_0_VMC_CMM_MSK2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP0_0
        VMC_CMM_EXP0_0 = 0x85f98
        VMC_CMM_EXP0_0_VMC_CMM_EXP0 = 0xffffffff
        VMC_CMM_EXP0_0_VMC_CMM_EXP0_OFFSET = 0
        VMC_CMM_EXP0_0_VMC_CMM_EXP0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP1_0
        VMC_CMM_EXP1_0 = 0x85f9c
        VMC_CMM_EXP1_0_VMC_CMM_EXP1 = 0xffffffff
        VMC_CMM_EXP1_0_VMC_CMM_EXP1_OFFSET = 0
        VMC_CMM_EXP1_0_VMC_CMM_EXP1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP2_0
        VMC_CMM_EXP2_0 = 0x85fa0
        VMC_CMM_EXP2_0_VMC_CMM_EXP2 = 0xffffffff
        VMC_CMM_EXP2_0_VMC_CMM_EXP2_OFFSET = 0
        VMC_CMM_EXP2_0_VMC_CMM_EXP2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_START_PTR_0
        VMC_CMM_START_PTR_0 = 0x85fa4
        VMC_CMM_START_PTR_0_VMC_CMM_START_PTR = 0x1ffffff
        VMC_CMM_START_PTR_0_VMC_CMM_START_PTR_OFFSET = 0
        VMC_CMM_START_PTR_0_VMC_CMM_START_PTR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_STOP_PTR_0
        VMC_CMM_STOP_PTR_0 = 0x85fa8
        VMC_CMM_STOP_PTR_0_VMC_CMM_STOP_PTR = 0x1ffffff
        VMC_CMM_STOP_PTR_0_VMC_CMM_STOP_PTR_OFFSET = 0
        VMC_CMM_STOP_PTR_0_VMC_CMM_STOP_PTR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_CSR_0
        VMC_CMM_CSR_0 = 0x85fac
        VMC_CMM_CSR_0_VMC_CMM_CSR = 0xffffffff
        VMC_CMM_CSR_0_VMC_CMM_CSR_OFFSET = 0
        VMC_CMM_CSR_0_VMC_CMM_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MEM_ERR_CNT_0
        VMC_CMM_MEM_ERR_CNT_0 = 0x85fb0
        VMC_CMM_MEM_ERR_CNT_0_VMC_CMM_MEM_ERR_CNT = 0x1ffffff
        VMC_CMM_MEM_ERR_CNT_0_VMC_CMM_MEM_ERR_CNT_OFFSET = 0
        VMC_CMM_MEM_ERR_CNT_0_VMC_CMM_MEM_ERR_CNT_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_ERR_ADDR_0
        VMC_CMM_ERR_ADDR_0 = 0x85fb4
        VMC_CMM_ERR_ADDR_0_VMC_CMM_ERR_ADDR = 0x1ffffff
        VMC_CMM_ERR_ADDR_0_VMC_CMM_ERR_ADDR_OFFSET = 0
        VMC_CMM_ERR_ADDR_0_VMC_CMM_ERR_ADDR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TSTCA_0
        VMC_FCC_TSTCA_0 = 0x82110
        VMC_FCC_TSTCA_0_VMC_FCC_TSTCA = 0xffffffff
        VMC_FCC_TSTCA_0_VMC_FCC_TSTCA_OFFSET = 0
        VMC_FCC_TSTCA_0_VMC_FCC_TSTCA_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TSTCB_0
        VMC_FCC_TSTCB_0 = 0x82114
        VMC_FCC_TSTCB_0_VMC_FCC_TSTCB = 0xffffffff
        VMC_FCC_TSTCB_0_VMC_FCC_TSTCB_OFFSET = 0
        VMC_FCC_TSTCB_0_VMC_FCC_TSTCB_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_CSR_0
        VMC_FCC_CSR_0 = 0x82104
        VMC_FCC_CSR_0_VMC_FCC_CSR = 0x3ff
        VMC_FCC_CSR_0_VMC_FCC_CSR_OFFSET = 0
        VMC_FCC_CSR_0_VMC_FCC_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FUNC_CSR_0
        VMC_FUNC_CSR_0 = 0x82100
        VMC_FUNC_CSR_0_VMC_FUNC_CSR = 0x1f
        VMC_FUNC_CSR_0_VMC_FUNC_CSR_OFFSET = 0
        VMC_FUNC_CSR_0_VMC_FUNC_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_IFC_0
        VMC_FCC_IFC_0 = 0x82108
        VMC_FCC_IFC_0_VMC_FCC_IFC = 0xffffffff
        VMC_FCC_IFC_0_VMC_FCC_IFC_OFFSET = 0
        VMC_FCC_IFC_0_VMC_FCC_IFC_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TRC_0
        VMC_FCC_TRC_0 = 0x8210c
        VMC_FCC_TRC_0_VMC_FCC_TRC = 0xffffffff
        VMC_FCC_TRC_0_VMC_FCC_TRC_OFFSET = 0
        VMC_FCC_TRC_0_VMC_FCC_TRC_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_PFC_FAIL_COUNT_0
        VMC_PFC_FAIL_COUNT_0 = 0x86000
        VMC_PFC_FAIL_COUNT_0_VMC_PFC_FAIL_COUNT = 0xffffffff
        VMC_PFC_FAIL_COUNT_0_VMC_PFC_FAIL_COUNT_OFFSET = 0
        VMC_PFC_FAIL_COUNT_0_VMC_PFC_FAIL_COUNT_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_PFC_FAIL_FLAG_0
        VMC_PFC_FAIL_FLAG_0 = 0x86100
        VMC_PFC_FAIL_FLAG_0_VMC_PFC_FAIL_FLAG = 0xffffff
        VMC_PFC_FAIL_FLAG_0_VMC_PFC_FAIL_FLAG_OFFSET = 0
        VMC_PFC_FAIL_FLAG_0_VMC_PFC_FAIL_FLAG_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_RTE_IO_CTRL_1_0
        VMC_RTE_IO_CTRL_1_0 = 0x85438
        VMC_RTE_IO_CTRL_1_0_VMC_RTE_IO_CTRL_1 = 0xffffffff
        VMC_RTE_IO_CTRL_1_0_VMC_RTE_IO_CTRL_1_OFFSET = 0
        VMC_RTE_IO_CTRL_1_0_VMC_RTE_IO_CTRL_1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VLC_LFSR_0
        VMC_VLC_LFSR_0 = 0x84088
        VMC_VLC_LFSR_0_VMC_VLC_LFSR = 0xffffffff
        VMC_VLC_LFSR_0_VMC_VLC_LFSR_OFFSET = 0
        VMC_VLC_LFSR_0_VMC_VLC_LFSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_PAT_START_CSR_0
        VMC_PAT_START_CSR_0 = 0x82118
        VMC_PAT_START_CSR_0_VMC_PAT_START_CSR = 0xff
        VMC_PAT_START_CSR_0_VMC_PAT_START_CSR_OFFSET = 0
        VMC_PAT_START_CSR_0_VMC_PAT_START_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_CSR_0
        VMC_RESUME_CSR_0 = 0x8211c
        VMC_RESUME_CSR_0_VMC_RESUME_CSR = 0xff
        VMC_RESUME_CSR_0_VMC_RESUME_CSR_OFFSET = 0
        VMC_RESUME_CSR_0_VMC_RESUME_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_LATENCY_CNT_0
        VMC_RESUME_LATENCY_CNT_0 = 0x82120
        VMC_RESUME_LATENCY_CNT_0_VMC_RESUME_LATENCY_CNT = 0x1ffffff
        VMC_RESUME_LATENCY_CNT_0_VMC_RESUME_LATENCY_CNT_OFFSET = 0
        VMC_RESUME_LATENCY_CNT_0_VMC_RESUME_LATENCY_CNT_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_LATENCY_MEAS_0
        VMC_RESUME_LATENCY_MEAS_0 = 0x82124
        VMC_RESUME_LATENCY_MEAS_0_VMC_RESUME_LATENCY_MEAS = 0xffffff
        VMC_RESUME_LATENCY_MEAS_0_VMC_RESUME_LATENCY_MEAS_OFFSET = 0
        VMC_RESUME_LATENCY_MEAS_0_VMC_RESUME_LATENCY_MEAS_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VGEN_FRAME_0
        VGEN_FRAME_0 = 0x82128
        VGEN_FRAME_0_VGEN_FRAME = 0xffff
        VGEN_FRAME_0_VGEN_FRAME_OFFSET = 0
        VGEN_FRAME_0_VGEN_FRAME_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::PAT_TRG_DLY_0
        PAT_TRG_DLY_0 = 0x8212c
        PAT_TRG_DLY_0_PAT_TRG_DLY = 0x3f
        PAT_TRG_DLY_0_PAT_TRG_DLY_OFFSET = 0
        PAT_TRG_DLY_0_PAT_TRG_DLY_RESET = 0x0
 
        #class DPIN96_VMC_32MEG : #VMC_32meg
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA0_1
        VMC_VMM_DA0_1 = 0x484f00
        VMC_VMM_DA0_1_VMC_VMM_DA0 = 0xffffffff
        VMC_VMM_DA0_1_VMC_VMM_DA0_OFFSET = 0
        VMC_VMM_DA0_1_VMC_VMM_DA0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA1_1
        VMC_VMM_DA1_1 = 0x484f04
        VMC_VMM_DA1_1_VMC_VMM_DA1 = 0xffffffff
        VMC_VMM_DA1_1_VMC_VMM_DA1_OFFSET = 0
        VMC_VMM_DA1_1_VMC_VMM_DA1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA2_1
        VMC_VMM_DA2_1 = 0x484f08
        VMC_VMM_DA2_1_VMC_VMM_DA2 = 0xffffffff
        VMC_VMM_DA2_1_VMC_VMM_DA2_OFFSET = 0
        VMC_VMM_DA2_1_VMC_VMM_DA2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA3_1
        VMC_VMM_DA3_1 = 0x484f0c
        VMC_VMM_DA3_1_VMC_VMM_DA3 = 0xffffffff
        VMC_VMM_DA3_1_VMC_VMM_DA3_OFFSET = 0
        VMC_VMM_DA3_1_VMC_VMM_DA3_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA4_1
        VMC_VMM_DA4_1 = 0x484f10
        VMC_VMM_DA4_1_VMC_VMM_DA4 = 0xffffffff
        VMC_VMM_DA4_1_VMC_VMM_DA4_OFFSET = 0
        VMC_VMM_DA4_1_VMC_VMM_DA4_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA5_1
        VMC_VMM_DA5_1 = 0x484f14
        VMC_VMM_DA5_1_VMC_VMM_DA5 = 0xffffffff
        VMC_VMM_DA5_1_VMC_VMM_DA5_OFFSET = 0
        VMC_VMM_DA5_1_VMC_VMM_DA5_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA6_1
        VMC_VMM_DA6_1 = 0x484f18
        VMC_VMM_DA6_1_VMC_VMM_DA6 = 0xffffffff
        VMC_VMM_DA6_1_VMC_VMM_DA6_OFFSET = 0
        VMC_VMM_DA6_1_VMC_VMM_DA6_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK0_1
        VMC_VMM_MSK0_1 = 0x484f1c
        VMC_VMM_MSK0_1_VMC_VMM_MSK0 = 0xffffffff
        VMC_VMM_MSK0_1_VMC_VMM_MSK0_OFFSET = 0
        VMC_VMM_MSK0_1_VMC_VMM_MSK0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK1_1
        VMC_VMM_MSK1_1 = 0x484f20
        VMC_VMM_MSK1_1_VMC_VMM_MSK1 = 0xffffffff
        VMC_VMM_MSK1_1_VMC_VMM_MSK1_OFFSET = 0
        VMC_VMM_MSK1_1_VMC_VMM_MSK1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK2_1
        VMC_VMM_MSK2_1 = 0x484f24
        VMC_VMM_MSK2_1_VMC_VMM_MSK2 = 0xffffffff
        VMC_VMM_MSK2_1_VMC_VMM_MSK2_OFFSET = 0
        VMC_VMM_MSK2_1_VMC_VMM_MSK2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK3_1
        VMC_VMM_MSK3_1 = 0x484f28
        VMC_VMM_MSK3_1_VMC_VMM_MSK3 = 0xffffffff
        VMC_VMM_MSK3_1_VMC_VMM_MSK3_OFFSET = 0
        VMC_VMM_MSK3_1_VMC_VMM_MSK3_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK4_1
        VMC_VMM_MSK4_1 = 0x484f2c
        VMC_VMM_MSK4_1_VMC_VMM_MSK4 = 0xffffffff
        VMC_VMM_MSK4_1_VMC_VMM_MSK4_OFFSET = 0
        VMC_VMM_MSK4_1_VMC_VMM_MSK4_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK5_1
        VMC_VMM_MSK5_1 = 0x484f30
        VMC_VMM_MSK5_1_VMC_VMM_MSK5 = 0xffffffff
        VMC_VMM_MSK5_1_VMC_VMM_MSK5_OFFSET = 0
        VMC_VMM_MSK5_1_VMC_VMM_MSK5_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK6_1
        VMC_VMM_MSK6_1 = 0x484f34
        VMC_VMM_MSK6_1_VMC_VMM_MSK6 = 0xffffffff
        VMC_VMM_MSK6_1_VMC_VMM_MSK6_OFFSET = 0
        VMC_VMM_MSK6_1_VMC_VMM_MSK6_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP0_1
        VMC_VMM_EXP0_1 = 0x484f38
        VMC_VMM_EXP0_1_VMC_VMM_EXP0 = 0xffffffff
        VMC_VMM_EXP0_1_VMC_VMM_EXP0_OFFSET = 0
        VMC_VMM_EXP0_1_VMC_VMM_EXP0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP1_1
        VMC_VMM_EXP1_1 = 0x484f3c
        VMC_VMM_EXP1_1_VMC_VMM_EXP1 = 0xffffffff
        VMC_VMM_EXP1_1_VMC_VMM_EXP1_OFFSET = 0
        VMC_VMM_EXP1_1_VMC_VMM_EXP1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP2_1
        VMC_VMM_EXP2_1 = 0x484f40
        VMC_VMM_EXP2_1_VMC_VMM_EXP2 = 0xffffffff
        VMC_VMM_EXP2_1_VMC_VMM_EXP2_OFFSET = 0
        VMC_VMM_EXP2_1_VMC_VMM_EXP2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP3_1
        VMC_VMM_EXP3_1 = 0x484f44
        VMC_VMM_EXP3_1_VMC_VMM_EXP3 = 0xffffffff
        VMC_VMM_EXP3_1_VMC_VMM_EXP3_OFFSET = 0
        VMC_VMM_EXP3_1_VMC_VMM_EXP3_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP4_1
        VMC_VMM_EXP4_1 = 0x484f48
        VMC_VMM_EXP4_1_VMC_VMM_EXP4 = 0xffffffff
        VMC_VMM_EXP4_1_VMC_VMM_EXP4_OFFSET = 0
        VMC_VMM_EXP4_1_VMC_VMM_EXP4_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP5_1
        VMC_VMM_EXP5_1 = 0x484f4c
        VMC_VMM_EXP5_1_VMC_VMM_EXP5 = 0xffffffff
        VMC_VMM_EXP5_1_VMC_VMM_EXP5_OFFSET = 0
        VMC_VMM_EXP5_1_VMC_VMM_EXP5_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP6_1
        VMC_VMM_EXP6_1 = 0x484f50
        VMC_VMM_EXP6_1_VMC_VMM_EXP6 = 0xffffffff
        VMC_VMM_EXP6_1_VMC_VMM_EXP6_OFFSET = 0
        VMC_VMM_EXP6_1_VMC_VMM_EXP6_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_START_PTR_1
        VMC_VMM_START_PTR_1 = 0x484f54
        VMC_VMM_START_PTR_1_VMC_VMM_START_PTR = 0x1ffffff
        VMC_VMM_START_PTR_1_VMC_VMM_START_PTR_OFFSET = 0
        VMC_VMM_START_PTR_1_VMC_VMM_START_PTR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_STOP_PTR_1
        VMC_VMM_STOP_PTR_1 = 0x484f58
        VMC_VMM_STOP_PTR_1_VMC_VMM_STOP_PTR = 0x1ffffff
        VMC_VMM_STOP_PTR_1_VMC_VMM_STOP_PTR_OFFSET = 0
        VMC_VMM_STOP_PTR_1_VMC_VMM_STOP_PTR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_CSR_1
        VMC_VMM_CSR_1 = 0x484f5c
        VMC_VMM_CSR_1_VMC_VMM_CSR = 0xffffffff
        VMC_VMM_CSR_1_VMC_VMM_CSR_OFFSET = 0
        VMC_VMM_CSR_1_VMC_VMM_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MEM_ERR_CNT_1
        VMC_VMM_MEM_ERR_CNT_1 = 0x484f60
        VMC_VMM_MEM_ERR_CNT_1_VMC_VMM_MEM_ERR_CNT = 0x1ffffff
        VMC_VMM_MEM_ERR_CNT_1_VMC_VMM_MEM_ERR_CNT_OFFSET = 0
        VMC_VMM_MEM_ERR_CNT_1_VMC_VMM_MEM_ERR_CNT_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VMM_ERR_ADDR_1
        VMC_VMM_ERR_ADDR_1 = 0x484f64
        VMC_VMM_ERR_ADDR_1_VMC_VMM_ERR_ADDR = 0x1ffffff
        VMC_VMM_ERR_ADDR_1_VMC_VMM_ERR_ADDR_OFFSET = 0
        VMC_VMM_ERR_ADDR_1_VMC_VMM_ERR_ADDR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA0_1
        VMC_CMM_DA0_1 = 0x485f80
        VMC_CMM_DA0_1_VMC_CMM_DA0 = 0xffffffff
        VMC_CMM_DA0_1_VMC_CMM_DA0_OFFSET = 0
        VMC_CMM_DA0_1_VMC_CMM_DA0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA1_1
        VMC_CMM_DA1_1 = 0x485f84
        VMC_CMM_DA1_1_VMC_CMM_DA1 = 0xffffffff
        VMC_CMM_DA1_1_VMC_CMM_DA1_OFFSET = 0
        VMC_CMM_DA1_1_VMC_CMM_DA1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA2_1
        VMC_CMM_DA2_1 = 0x485f88
        VMC_CMM_DA2_1_VMC_CMM_DA2 = 0xffffffff
        VMC_CMM_DA2_1_VMC_CMM_DA2_OFFSET = 0
        VMC_CMM_DA2_1_VMC_CMM_DA2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK0_1
        VMC_CMM_MSK0_1 = 0x485f8c
        VMC_CMM_MSK0_1_VMC_CMM_MSK0 = 0xffffffff
        VMC_CMM_MSK0_1_VMC_CMM_MSK0_OFFSET = 0
        VMC_CMM_MSK0_1_VMC_CMM_MSK0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK1_1
        VMC_CMM_MSK1_1 = 0x485f90
        VMC_CMM_MSK1_1_VMC_CMM_MSK1 = 0xffffffff
        VMC_CMM_MSK1_1_VMC_CMM_MSK1_OFFSET = 0
        VMC_CMM_MSK1_1_VMC_CMM_MSK1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK2_1
        VMC_CMM_MSK2_1 = 0x485f94
        VMC_CMM_MSK2_1_VMC_CMM_MSK2 = 0xffffffff
        VMC_CMM_MSK2_1_VMC_CMM_MSK2_OFFSET = 0
        VMC_CMM_MSK2_1_VMC_CMM_MSK2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP0_1
        VMC_CMM_EXP0_1 = 0x485f98
        VMC_CMM_EXP0_1_VMC_CMM_EXP0 = 0xffffffff
        VMC_CMM_EXP0_1_VMC_CMM_EXP0_OFFSET = 0
        VMC_CMM_EXP0_1_VMC_CMM_EXP0_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP1_1
        VMC_CMM_EXP1_1 = 0x485f9c
        VMC_CMM_EXP1_1_VMC_CMM_EXP1 = 0xffffffff
        VMC_CMM_EXP1_1_VMC_CMM_EXP1_OFFSET = 0
        VMC_CMM_EXP1_1_VMC_CMM_EXP1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP2_1
        VMC_CMM_EXP2_1 = 0x485fa0
        VMC_CMM_EXP2_1_VMC_CMM_EXP2 = 0xffffffff
        VMC_CMM_EXP2_1_VMC_CMM_EXP2_OFFSET = 0
        VMC_CMM_EXP2_1_VMC_CMM_EXP2_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_START_PTR_1
        VMC_CMM_START_PTR_1 = 0x485fa4
        VMC_CMM_START_PTR_1_VMC_CMM_START_PTR = 0x1ffffff
        VMC_CMM_START_PTR_1_VMC_CMM_START_PTR_OFFSET = 0
        VMC_CMM_START_PTR_1_VMC_CMM_START_PTR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_STOP_PTR_1
        VMC_CMM_STOP_PTR_1 = 0x485fa8
        VMC_CMM_STOP_PTR_1_VMC_CMM_STOP_PTR = 0x1ffffff
        VMC_CMM_STOP_PTR_1_VMC_CMM_STOP_PTR_OFFSET = 0
        VMC_CMM_STOP_PTR_1_VMC_CMM_STOP_PTR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_CSR_1
        VMC_CMM_CSR_1 = 0x485fac
        VMC_CMM_CSR_1_VMC_CMM_CSR = 0xffffffff
        VMC_CMM_CSR_1_VMC_CMM_CSR_OFFSET = 0
        VMC_CMM_CSR_1_VMC_CMM_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MEM_ERR_CNT_1
        VMC_CMM_MEM_ERR_CNT_1 = 0x485fb0
        VMC_CMM_MEM_ERR_CNT_1_VMC_CMM_MEM_ERR_CNT = 0x1ffffff
        VMC_CMM_MEM_ERR_CNT_1_VMC_CMM_MEM_ERR_CNT_OFFSET = 0
        VMC_CMM_MEM_ERR_CNT_1_VMC_CMM_MEM_ERR_CNT_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_CMM_ERR_ADDR_1
        VMC_CMM_ERR_ADDR_1 = 0x485fb4
        VMC_CMM_ERR_ADDR_1_VMC_CMM_ERR_ADDR = 0x1ffffff
        VMC_CMM_ERR_ADDR_1_VMC_CMM_ERR_ADDR_OFFSET = 0
        VMC_CMM_ERR_ADDR_1_VMC_CMM_ERR_ADDR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TSTCA_1
        VMC_FCC_TSTCA_1 = 0x482110
        VMC_FCC_TSTCA_1_VMC_FCC_TSTCA = 0xffffffff
        VMC_FCC_TSTCA_1_VMC_FCC_TSTCA_OFFSET = 0
        VMC_FCC_TSTCA_1_VMC_FCC_TSTCA_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TSTCB_1
        VMC_FCC_TSTCB_1 = 0x482114
        VMC_FCC_TSTCB_1_VMC_FCC_TSTCB = 0xffffffff
        VMC_FCC_TSTCB_1_VMC_FCC_TSTCB_OFFSET = 0
        VMC_FCC_TSTCB_1_VMC_FCC_TSTCB_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_CSR_1
        VMC_FCC_CSR_1 = 0x482104
        VMC_FCC_CSR_1_VMC_FCC_CSR = 0x3ff
        VMC_FCC_CSR_1_VMC_FCC_CSR_OFFSET = 0
        VMC_FCC_CSR_1_VMC_FCC_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FUNC_CSR_1
        VMC_FUNC_CSR_1 = 0x482100
        VMC_FUNC_CSR_1_VMC_FUNC_CSR = 0x1f
        VMC_FUNC_CSR_1_VMC_FUNC_CSR_OFFSET = 0
        VMC_FUNC_CSR_1_VMC_FUNC_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_IFC_1
        VMC_FCC_IFC_1 = 0x482108
        VMC_FCC_IFC_1_VMC_FCC_IFC = 0xffffffff
        VMC_FCC_IFC_1_VMC_FCC_IFC_OFFSET = 0
        VMC_FCC_IFC_1_VMC_FCC_IFC_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TRC_1
        VMC_FCC_TRC_1 = 0x48210c
        VMC_FCC_TRC_1_VMC_FCC_TRC = 0xffffffff
        VMC_FCC_TRC_1_VMC_FCC_TRC_OFFSET = 0
        VMC_FCC_TRC_1_VMC_FCC_TRC_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_PFC_FAIL_COUNT_1
        VMC_PFC_FAIL_COUNT_1 = 0x486000
        VMC_PFC_FAIL_COUNT_1_VMC_PFC_FAIL_COUNT = 0xffffffff
        VMC_PFC_FAIL_COUNT_1_VMC_PFC_FAIL_COUNT_OFFSET = 0
        VMC_PFC_FAIL_COUNT_1_VMC_PFC_FAIL_COUNT_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_PFC_FAIL_FLAG_1
        VMC_PFC_FAIL_FLAG_1 = 0x486100
        VMC_PFC_FAIL_FLAG_1_VMC_PFC_FAIL_FLAG = 0xffffff
        VMC_PFC_FAIL_FLAG_1_VMC_PFC_FAIL_FLAG_OFFSET = 0
        VMC_PFC_FAIL_FLAG_1_VMC_PFC_FAIL_FLAG_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_RTE_IO_CTRL_1_1
        VMC_RTE_IO_CTRL_1_1 = 0x485438
        VMC_RTE_IO_CTRL_1_1_VMC_RTE_IO_CTRL_1 = 0xffffffff
        VMC_RTE_IO_CTRL_1_1_VMC_RTE_IO_CTRL_1_OFFSET = 0
        VMC_RTE_IO_CTRL_1_1_VMC_RTE_IO_CTRL_1_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_VLC_LFSR_1
        VMC_VLC_LFSR_1 = 0x484088
        VMC_VLC_LFSR_1_VMC_VLC_LFSR = 0xffffffff
        VMC_VLC_LFSR_1_VMC_VLC_LFSR_OFFSET = 0
        VMC_VLC_LFSR_1_VMC_VLC_LFSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_PAT_START_CSR_1
        VMC_PAT_START_CSR_1 = 0x482118
        VMC_PAT_START_CSR_1_VMC_PAT_START_CSR = 0xff
        VMC_PAT_START_CSR_1_VMC_PAT_START_CSR_OFFSET = 0
        VMC_PAT_START_CSR_1_VMC_PAT_START_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_CSR_1
        VMC_RESUME_CSR_1 = 0x48211c
        VMC_RESUME_CSR_1_VMC_RESUME_CSR = 0xff
        VMC_RESUME_CSR_1_VMC_RESUME_CSR_OFFSET = 0
        VMC_RESUME_CSR_1_VMC_RESUME_CSR_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_LATENCY_CNT_1
        VMC_RESUME_LATENCY_CNT_1 = 0x482120
        VMC_RESUME_LATENCY_CNT_1_VMC_RESUME_LATENCY_CNT = 0x1ffffff
        VMC_RESUME_LATENCY_CNT_1_VMC_RESUME_LATENCY_CNT_OFFSET = 0
        VMC_RESUME_LATENCY_CNT_1_VMC_RESUME_LATENCY_CNT_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_LATENCY_MEAS_1
        VMC_RESUME_LATENCY_MEAS_1 = 0x482124
        VMC_RESUME_LATENCY_MEAS_1_VMC_RESUME_LATENCY_MEAS = 0xffffff
        VMC_RESUME_LATENCY_MEAS_1_VMC_RESUME_LATENCY_MEAS_OFFSET = 0
        VMC_RESUME_LATENCY_MEAS_1_VMC_RESUME_LATENCY_MEAS_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::VGEN_FRAME_1
        VGEN_FRAME_1 = 0x482128
        VGEN_FRAME_1_VGEN_FRAME = 0xffff
        VGEN_FRAME_1_VGEN_FRAME_OFFSET = 0
        VGEN_FRAME_1_VGEN_FRAME_RESET = 0x0
        # Definitions for VMC_32meg_VMC_32meg::PAT_TRG_DLY_1
        PAT_TRG_DLY_1 = 0x48212c
        PAT_TRG_DLY_1_PAT_TRG_DLY = 0x3f
        PAT_TRG_DLY_1_PAT_TRG_DLY_OFFSET = 0
        PAT_TRG_DLY_1_PAT_TRG_DLY_RESET = 0x0
    class DPIN96_OMNI : #OMNIL
        # Definitions for OMNIL_OMNIL::OM_CH_REG_0
        OM_CH_REG_0 = 0x200004
        OM_CH_REG_0_OM_CH_REG = 0x1fff
        OM_CH_REG_0_OM_CH_REG_OFFSET = 0
        OM_CH_REG_0_OM_CH_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_PG_STRT_0
        OM_PG_STRT_0 = 0x200008
        OM_PG_STRT_0_OM_PG_STRT = 0x1
        OM_PG_STRT_0_OM_PG_STRT_OFFSET = 0
        OM_PG_STRT_0_OM_PG_STRT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_PG_STOP_0
        OM_PG_STOP_0 = 0x20000c
        OM_PG_STOP_0_OM_PG_STOP = 0x1
        OM_PG_STOP_0_OM_PG_STOP_OFFSET = 0
        OM_PG_STOP_0_OM_PG_STOP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_DUM_0
        OM_DUM_0 = 0x200010
        OM_DUM_0_OM_DUM = 0xffffffff
        OM_DUM_0_OM_DUM_OFFSET = 0
        OM_DUM_0_OM_DUM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_INV_RD_0
        OM_INV_RD_0 = 0x200014
        OM_INV_RD_0_OM_INV_RD = 0x1
        OM_INV_RD_0_OM_INV_RD_OFFSET = 0
        OM_INV_RD_0_OM_INV_RD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CYC_CMP_0
        PG_CYC_CMP_0 = 0x200040
        PG_CYC_CMP_0_PG_CYC_CMP = 0xffffffff
        PG_CYC_CMP_0_PG_CYC_CMP_OFFSET = 0
        PG_CYC_CMP_0_PG_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CYC_CNTR_0
        PG_CYC_CNTR_0 = 0x200044
        PG_CYC_CNTR_0_PG_CYC_CNTR = 0xffffffff
        PG_CYC_CNTR_0_PG_CYC_CNTR_OFFSET = 0
        PG_CYC_CNTR_0_PG_CYC_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG_EN0_0
        PG_FLG_EN0_0 = 0x200048
        PG_FLG_EN0_0_PG_FLG_EN0 = 0xffffffff
        PG_FLG_EN0_0_PG_FLG_EN0_OFFSET = 0
        PG_FLG_EN0_0_PG_FLG_EN0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG_EN1_0
        PG_FLG_EN1_0 = 0x20004c
        PG_FLG_EN1_0_PG_FLG_EN1 = 0xff
        PG_FLG_EN1_0_PG_FLG_EN1_OFFSET = 0
        PG_FLG_EN1_0_PG_FLG_EN1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG0_0
        PG_FLG0_0 = 0x200050
        PG_FLG0_0_PG_FLG0 = 0xffffffff
        PG_FLG0_0_PG_FLG0_OFFSET = 0
        PG_FLG0_0_PG_FLG0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG1_0
        PG_FLG1_0 = 0x200054
        PG_FLG1_0_PG_FLG1 = 0xff
        PG_FLG1_0_PG_FLG1_OFFSET = 0
        PG_FLG1_0_PG_FLG1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LC0_0
        PG_LC0_0 = 0x200060
        PG_LC0_0_PG_LC0 = 0xffffffff
        PG_LC0_0_PG_LC0_OFFSET = 0
        PG_LC0_0_PG_LC0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LC1_0
        PG_LC1_0 = 0x200064
        PG_LC1_0_PG_LC1 = 0xffffffff
        PG_LC1_0_PG_LC1_OFFSET = 0
        PG_LC1_0_PG_LC1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LC2_0
        PG_LC2_0 = 0x200068
        PG_LC2_0_PG_LC2 = 0xffffffff
        PG_LC2_0_PG_LC2_OFFSET = 0
        PG_LC2_0_PG_LC2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LC3_0
        PG_LC3_0 = 0x20006c
        PG_LC3_0_PG_LC3 = 0xffffffff
        PG_LC3_0_PG_LC3_OFFSET = 0
        PG_LC3_0_PG_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_REF_ADD_0
        PG_REF_ADD_0 = 0x200070
        PG_REF_ADD_0_PG_REF_ADD = 0x7ff
        PG_REF_ADD_0_PG_REF_ADD_OFFSET = 0
        PG_REF_ADD_0_PG_REF_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_REF_PRE_0
        PG_REF_PRE_0 = 0x200074
        PG_REF_PRE_0_PG_REF_PRE = 0xffffffff
        PG_REF_PRE_0_PG_REF_PRE_OFFSET = 0
        PG_REF_PRE_0_PG_REF_PRE_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_RPT_0
        PG_RPT_0 = 0x200078
        PG_RPT_0_PG_RPT = 0xffffffff
        PG_RPT_0_PG_RPT_OFFSET = 0
        PG_RPT_0_PG_RPT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM_ADD_0
        PG_URAM_ADD_0 = 0x20007c
        PG_URAM_ADD_0_PG_URAM_ADD = 0x7ff
        PG_URAM_ADD_0_PG_URAM_ADD_OFFSET = 0
        PG_URAM_ADD_0_PG_URAM_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CYC_MOD_0
        PG_CYC_MOD_0 = 0x200080
        PG_CYC_MOD_0_PG_CYC_MOD = 0x1
        PG_CYC_MOD_0_PG_CYC_MOD_OFFSET = 0
        PG_CYC_MOD_0_PG_CYC_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_REF_MOD_0
        PG_REF_MOD_0 = 0x200084
        PG_REF_MOD_0_PG_REF_MOD = 0x1
        PG_REF_MOD_0_PG_REF_MOD_OFFSET = 0
        PG_REF_MOD_0_PG_REF_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CYC_CMP_STOP_EN_0
        PG_CYC_CMP_STOP_EN_0 = 0x200088
        PG_CYC_CMP_STOP_EN_0_PG_CYC_CMP_STOP_EN = 0x1
        PG_CYC_CMP_STOP_EN_0_PG_CYC_CMP_STOP_EN_OFFSET = 0
        PG_CYC_CMP_STOP_EN_0_PG_CYC_CMP_STOP_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_STRT_PER_0
        TG_STRT_PER_0 = 0x20008c
        TG_STRT_PER_0_TG_STRT_PER = 0x1
        TG_STRT_PER_0_TG_STRT_PER_OFFSET = 0
        TG_STRT_PER_0_TG_STRT_PER_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_FRC_DFLT_PER_0
        TG_FRC_DFLT_PER_0 = 0x200090
        TG_FRC_DFLT_PER_0_TG_FRC_DFLT_PER = 0x1
        TG_FRC_DFLT_PER_0_TG_FRC_DFLT_PER_OFFSET = 0
        TG_FRC_DFLT_PER_0_TG_FRC_DFLT_PER_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_DFLT_PER_VAL_0
        TG_DFLT_PER_VAL_0 = 0x200094
        TG_DFLT_PER_VAL_0_TG_DFLT_PER_VAL = 0xffffff
        TG_DFLT_PER_VAL_0_TG_DFLT_PER_VAL_OFFSET = 0
        TG_DFLT_PER_VAL_0_TG_DFLT_PER_VAL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_SCF_CMP_0
        TG_SCF_CMP_0 = 0x200098
        TG_SCF_CMP_0_TG_SCF_CMP = 0x7fff
        TG_SCF_CMP_0_TG_SCF_CMP_OFFSET = 0
        TG_SCF_CMP_0_TG_SCF_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_AX_0
        PG_CG_CMP_AX_0 = 0x200100
        PG_CG_CMP_AX_0_PG_CG_CMP_AX = 0xffff
        PG_CG_CMP_AX_0_PG_CG_CMP_AX_OFFSET = 0
        PG_CG_CMP_AX_0_PG_CG_CMP_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_AY_0
        PG_CG_CMP_AY_0 = 0x200104
        PG_CG_CMP_AY_0_PG_CG_CMP_AY = 0xffff
        PG_CG_CMP_AY_0_PG_CG_CMP_AY_OFFSET = 0
        PG_CG_CMP_AY_0_PG_CG_CMP_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_AZ_0
        PG_CG_CMP_AZ_0 = 0x200108
        PG_CG_CMP_AZ_0_PG_CG_CMP_AZ = 0xff
        PG_CG_CMP_AZ_0_PG_CG_CMP_AZ_OFFSET = 0
        PG_CG_CMP_AZ_0_PG_CG_CMP_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_BX_0
        PG_CG_CMP_BX_0 = 0x20010c
        PG_CG_CMP_BX_0_PG_CG_CMP_BX = 0xffff
        PG_CG_CMP_BX_0_PG_CG_CMP_BX_OFFSET = 0
        PG_CG_CMP_BX_0_PG_CG_CMP_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_BY_0
        PG_CG_CMP_BY_0 = 0x200110
        PG_CG_CMP_BY_0_PG_CG_CMP_BY = 0xffff
        PG_CG_CMP_BY_0_PG_CG_CMP_BY_OFFSET = 0
        PG_CG_CMP_BY_0_PG_CG_CMP_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_BZ_0
        PG_CG_CMP_BZ_0 = 0x200114
        PG_CG_CMP_BZ_0_PG_CG_CMP_BZ = 0xff
        PG_CG_CMP_BZ_0_PG_CG_CMP_BZ_OFFSET = 0
        PG_CG_CMP_BZ_0_PG_CG_CMP_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_CX_0
        PG_CG_CMP_CX_0 = 0x200118
        PG_CG_CMP_CX_0_PG_CG_CMP_CX = 0xffff
        PG_CG_CMP_CX_0_PG_CG_CMP_CX_OFFSET = 0
        PG_CG_CMP_CX_0_PG_CG_CMP_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_CY_0
        PG_CG_CMP_CY_0 = 0x20011c
        PG_CG_CMP_CY_0_PG_CG_CMP_CY = 0xffff
        PG_CG_CMP_CY_0_PG_CG_CMP_CY_OFFSET = 0
        PG_CG_CMP_CY_0_PG_CG_CMP_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_CZ_0
        PG_CG_CMP_CZ_0 = 0x200120
        PG_CG_CMP_CZ_0_PG_CG_CMP_CZ = 0xff
        PG_CG_CMP_CZ_0_PG_CG_CMP_CZ_OFFSET = 0
        PG_CG_CMP_CZ_0_PG_CG_CMP_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_DX_0
        PG_CG_CMP_DX_0 = 0x200124
        PG_CG_CMP_DX_0_PG_CG_CMP_DX = 0xffff
        PG_CG_CMP_DX_0_PG_CG_CMP_DX_OFFSET = 0
        PG_CG_CMP_DX_0_PG_CG_CMP_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_DY_0
        PG_CG_CMP_DY_0 = 0x200128
        PG_CG_CMP_DY_0_PG_CG_CMP_DY = 0xffff
        PG_CG_CMP_DY_0_PG_CG_CMP_DY_OFFSET = 0
        PG_CG_CMP_DY_0_PG_CG_CMP_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_DZ_0
        PG_CG_CMP_DZ_0 = 0x20012c
        PG_CG_CMP_DZ_0_PG_CG_CMP_DZ = 0xff
        PG_CG_CMP_DZ_0_PG_CG_CMP_DZ_OFFSET = 0
        PG_CG_CMP_DZ_0_PG_CG_CMP_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_EX_0
        PG_CG_CMP_EX_0 = 0x200130
        PG_CG_CMP_EX_0_PG_CG_CMP_EX = 0xffff
        PG_CG_CMP_EX_0_PG_CG_CMP_EX_OFFSET = 0
        PG_CG_CMP_EX_0_PG_CG_CMP_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_EY_0
        PG_CG_CMP_EY_0 = 0x200134
        PG_CG_CMP_EY_0_PG_CG_CMP_EY = 0xffff
        PG_CG_CMP_EY_0_PG_CG_CMP_EY_OFFSET = 0
        PG_CG_CMP_EY_0_PG_CG_CMP_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_EZ_0
        PG_CG_CMP_EZ_0 = 0x200138
        PG_CG_CMP_EZ_0_PG_CG_CMP_EZ = 0xff
        PG_CG_CMP_EZ_0_PG_CG_CMP_EZ_OFFSET = 0
        PG_CG_CMP_EZ_0_PG_CG_CMP_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_FX_0
        PG_CG_CMP_FX_0 = 0x20013c
        PG_CG_CMP_FX_0_PG_CG_CMP_FX = 0xffff
        PG_CG_CMP_FX_0_PG_CG_CMP_FX_OFFSET = 0
        PG_CG_CMP_FX_0_PG_CG_CMP_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_FY_0
        PG_CG_CMP_FY_0 = 0x200140
        PG_CG_CMP_FY_0_PG_CG_CMP_FY = 0xffff
        PG_CG_CMP_FY_0_PG_CG_CMP_FY_OFFSET = 0
        PG_CG_CMP_FY_0_PG_CG_CMP_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_FZ_0
        PG_CG_CMP_FZ_0 = 0x200144
        PG_CG_CMP_FZ_0_PG_CG_CMP_FZ = 0xff
        PG_CG_CMP_FZ_0_PG_CG_CMP_FZ_OFFSET = 0
        PG_CG_CMP_FZ_0_PG_CG_CMP_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_AX_0
        PG_CG_EN_AX_0 = 0x200180
        PG_CG_EN_AX_0_PG_CG_EN_AX = 0xffff
        PG_CG_EN_AX_0_PG_CG_EN_AX_OFFSET = 0
        PG_CG_EN_AX_0_PG_CG_EN_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_AY_0
        PG_CG_EN_AY_0 = 0x200184
        PG_CG_EN_AY_0_PG_CG_EN_AY = 0xffff
        PG_CG_EN_AY_0_PG_CG_EN_AY_OFFSET = 0
        PG_CG_EN_AY_0_PG_CG_EN_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_AZ_0
        PG_CG_EN_AZ_0 = 0x200188
        PG_CG_EN_AZ_0_PG_CG_EN_AZ = 0xff
        PG_CG_EN_AZ_0_PG_CG_EN_AZ_OFFSET = 0
        PG_CG_EN_AZ_0_PG_CG_EN_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_BX_0
        PG_CG_EN_BX_0 = 0x20018c
        PG_CG_EN_BX_0_PG_CG_EN_BX = 0xffff
        PG_CG_EN_BX_0_PG_CG_EN_BX_OFFSET = 0
        PG_CG_EN_BX_0_PG_CG_EN_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_BY_0
        PG_CG_EN_BY_0 = 0x200190
        PG_CG_EN_BY_0_PG_CG_EN_BY = 0xffff
        PG_CG_EN_BY_0_PG_CG_EN_BY_OFFSET = 0
        PG_CG_EN_BY_0_PG_CG_EN_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_BZ_0
        PG_CG_EN_BZ_0 = 0x200194
        PG_CG_EN_BZ_0_PG_CG_EN_BZ = 0xff
        PG_CG_EN_BZ_0_PG_CG_EN_BZ_OFFSET = 0
        PG_CG_EN_BZ_0_PG_CG_EN_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_CX_0
        PG_CG_EN_CX_0 = 0x200198
        PG_CG_EN_CX_0_PG_CG_EN_CX = 0xffff
        PG_CG_EN_CX_0_PG_CG_EN_CX_OFFSET = 0
        PG_CG_EN_CX_0_PG_CG_EN_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_CY_0
        PG_CG_EN_CY_0 = 0x20019c
        PG_CG_EN_CY_0_PG_CG_EN_CY = 0xffff
        PG_CG_EN_CY_0_PG_CG_EN_CY_OFFSET = 0
        PG_CG_EN_CY_0_PG_CG_EN_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_CZ_0
        PG_CG_EN_CZ_0 = 0x2001a0
        PG_CG_EN_CZ_0_PG_CG_EN_CZ = 0xff
        PG_CG_EN_CZ_0_PG_CG_EN_CZ_OFFSET = 0
        PG_CG_EN_CZ_0_PG_CG_EN_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_DX_0
        PG_CG_EN_DX_0 = 0x2001a4
        PG_CG_EN_DX_0_PG_CG_EN_DX = 0xffff
        PG_CG_EN_DX_0_PG_CG_EN_DX_OFFSET = 0
        PG_CG_EN_DX_0_PG_CG_EN_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_DY_0
        PG_CG_EN_DY_0 = 0x2001a8
        PG_CG_EN_DY_0_PG_CG_EN_DY = 0xffff
        PG_CG_EN_DY_0_PG_CG_EN_DY_OFFSET = 0
        PG_CG_EN_DY_0_PG_CG_EN_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_DZ_0
        PG_CG_EN_DZ_0 = 0x2001ac
        PG_CG_EN_DZ_0_PG_CG_EN_DZ = 0xff
        PG_CG_EN_DZ_0_PG_CG_EN_DZ_OFFSET = 0
        PG_CG_EN_DZ_0_PG_CG_EN_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_EX_0
        PG_CG_EN_EX_0 = 0x2001b0
        PG_CG_EN_EX_0_PG_CG_EN_EX = 0xffff
        PG_CG_EN_EX_0_PG_CG_EN_EX_OFFSET = 0
        PG_CG_EN_EX_0_PG_CG_EN_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_EY_0
        PG_CG_EN_EY_0 = 0x2001b4
        PG_CG_EN_EY_0_PG_CG_EN_EY = 0xffff
        PG_CG_EN_EY_0_PG_CG_EN_EY_OFFSET = 0
        PG_CG_EN_EY_0_PG_CG_EN_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_EZ_0
        PG_CG_EN_EZ_0 = 0x2001b8
        PG_CG_EN_EZ_0_PG_CG_EN_EZ = 0xff
        PG_CG_EN_EZ_0_PG_CG_EN_EZ_OFFSET = 0
        PG_CG_EN_EZ_0_PG_CG_EN_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_FX_0
        PG_CG_EN_FX_0 = 0x2001bc
        PG_CG_EN_FX_0_PG_CG_EN_FX = 0xffff
        PG_CG_EN_FX_0_PG_CG_EN_FX_OFFSET = 0
        PG_CG_EN_FX_0_PG_CG_EN_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_FY_0
        PG_CG_EN_FY_0 = 0x2001c0
        PG_CG_EN_FY_0_PG_CG_EN_FY = 0xffff
        PG_CG_EN_FY_0_PG_CG_EN_FY_OFFSET = 0
        PG_CG_EN_FY_0_PG_CG_EN_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_FZ_0
        PG_CG_EN_FZ_0 = 0x2001c4
        PG_CG_EN_FZ_0_PG_CG_EN_FZ = 0xff
        PG_CG_EN_FZ_0_PG_CG_EN_FZ_OFFSET = 0
        PG_CG_EN_FZ_0_PG_CG_EN_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_AX_0
        PG_CG_IDX_AX_0 = 0x200200
        PG_CG_IDX_AX_0_PG_CG_IDX_AX = 0xf
        PG_CG_IDX_AX_0_PG_CG_IDX_AX_OFFSET = 0
        PG_CG_IDX_AX_0_PG_CG_IDX_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_AY_0
        PG_CG_IDX_AY_0 = 0x200204
        PG_CG_IDX_AY_0_PG_CG_IDX_AY = 0xf
        PG_CG_IDX_AY_0_PG_CG_IDX_AY_OFFSET = 0
        PG_CG_IDX_AY_0_PG_CG_IDX_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_AZ_0
        PG_CG_IDX_AZ_0 = 0x200208
        PG_CG_IDX_AZ_0_PG_CG_IDX_AZ = 0xf
        PG_CG_IDX_AZ_0_PG_CG_IDX_AZ_OFFSET = 0
        PG_CG_IDX_AZ_0_PG_CG_IDX_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_BX_0
        PG_CG_IDX_BX_0 = 0x20020c
        PG_CG_IDX_BX_0_PG_CG_IDX_BX = 0xf
        PG_CG_IDX_BX_0_PG_CG_IDX_BX_OFFSET = 0
        PG_CG_IDX_BX_0_PG_CG_IDX_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_BY_0
        PG_CG_IDX_BY_0 = 0x200210
        PG_CG_IDX_BY_0_PG_CG_IDX_BY = 0xf
        PG_CG_IDX_BY_0_PG_CG_IDX_BY_OFFSET = 0
        PG_CG_IDX_BY_0_PG_CG_IDX_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_BZ_0
        PG_CG_IDX_BZ_0 = 0x200214
        PG_CG_IDX_BZ_0_PG_CG_IDX_BZ = 0xf
        PG_CG_IDX_BZ_0_PG_CG_IDX_BZ_OFFSET = 0
        PG_CG_IDX_BZ_0_PG_CG_IDX_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_CX_0
        PG_CG_IDX_CX_0 = 0x200218
        PG_CG_IDX_CX_0_PG_CG_IDX_CX = 0xf
        PG_CG_IDX_CX_0_PG_CG_IDX_CX_OFFSET = 0
        PG_CG_IDX_CX_0_PG_CG_IDX_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_CY_0
        PG_CG_IDX_CY_0 = 0x20021c
        PG_CG_IDX_CY_0_PG_CG_IDX_CY = 0xf
        PG_CG_IDX_CY_0_PG_CG_IDX_CY_OFFSET = 0
        PG_CG_IDX_CY_0_PG_CG_IDX_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_CZ_0
        PG_CG_IDX_CZ_0 = 0x200220
        PG_CG_IDX_CZ_0_PG_CG_IDX_CZ = 0xf
        PG_CG_IDX_CZ_0_PG_CG_IDX_CZ_OFFSET = 0
        PG_CG_IDX_CZ_0_PG_CG_IDX_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_DX_0
        PG_CG_IDX_DX_0 = 0x200224
        PG_CG_IDX_DX_0_PG_CG_IDX_DX = 0xf
        PG_CG_IDX_DX_0_PG_CG_IDX_DX_OFFSET = 0
        PG_CG_IDX_DX_0_PG_CG_IDX_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_DY_0
        PG_CG_IDX_DY_0 = 0x200228
        PG_CG_IDX_DY_0_PG_CG_IDX_DY = 0xf
        PG_CG_IDX_DY_0_PG_CG_IDX_DY_OFFSET = 0
        PG_CG_IDX_DY_0_PG_CG_IDX_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_DZ_0
        PG_CG_IDX_DZ_0 = 0x20022c
        PG_CG_IDX_DZ_0_PG_CG_IDX_DZ = 0xf
        PG_CG_IDX_DZ_0_PG_CG_IDX_DZ_OFFSET = 0
        PG_CG_IDX_DZ_0_PG_CG_IDX_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_EX_0
        PG_CG_IDX_EX_0 = 0x200230
        PG_CG_IDX_EX_0_PG_CG_IDX_EX = 0xf
        PG_CG_IDX_EX_0_PG_CG_IDX_EX_OFFSET = 0
        PG_CG_IDX_EX_0_PG_CG_IDX_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_EY_0
        PG_CG_IDX_EY_0 = 0x200234
        PG_CG_IDX_EY_0_PG_CG_IDX_EY = 0xf
        PG_CG_IDX_EY_0_PG_CG_IDX_EY_OFFSET = 0
        PG_CG_IDX_EY_0_PG_CG_IDX_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_EZ_0
        PG_CG_IDX_EZ_0 = 0x200238
        PG_CG_IDX_EZ_0_PG_CG_IDX_EZ = 0xf
        PG_CG_IDX_EZ_0_PG_CG_IDX_EZ_OFFSET = 0
        PG_CG_IDX_EZ_0_PG_CG_IDX_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_FX_0
        PG_CG_IDX_FX_0 = 0x20023c
        PG_CG_IDX_FX_0_PG_CG_IDX_FX = 0xf
        PG_CG_IDX_FX_0_PG_CG_IDX_FX_OFFSET = 0
        PG_CG_IDX_FX_0_PG_CG_IDX_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_FY_0
        PG_CG_IDX_FY_0 = 0x200240
        PG_CG_IDX_FY_0_PG_CG_IDX_FY = 0xf
        PG_CG_IDX_FY_0_PG_CG_IDX_FY_OFFSET = 0
        PG_CG_IDX_FY_0_PG_CG_IDX_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_FZ_0
        PG_CG_IDX_FZ_0 = 0x200244
        PG_CG_IDX_FZ_0_PG_CG_IDX_FZ = 0xf
        PG_CG_IDX_FZ_0_PG_CG_IDX_FZ_OFFSET = 0
        PG_CG_IDX_FZ_0_PG_CG_IDX_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_AX_0
        PG_CG_PRE_AX_0 = 0x200280
        PG_CG_PRE_AX_0_PG_CG_PRE_AX = 0xffff
        PG_CG_PRE_AX_0_PG_CG_PRE_AX_OFFSET = 0
        PG_CG_PRE_AX_0_PG_CG_PRE_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_AY_0
        PG_CG_PRE_AY_0 = 0x200284
        PG_CG_PRE_AY_0_PG_CG_PRE_AY = 0xffff
        PG_CG_PRE_AY_0_PG_CG_PRE_AY_OFFSET = 0
        PG_CG_PRE_AY_0_PG_CG_PRE_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_AZ_0
        PG_CG_PRE_AZ_0 = 0x200288
        PG_CG_PRE_AZ_0_PG_CG_PRE_AZ = 0xff
        PG_CG_PRE_AZ_0_PG_CG_PRE_AZ_OFFSET = 0
        PG_CG_PRE_AZ_0_PG_CG_PRE_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_BX_0
        PG_CG_PRE_BX_0 = 0x20028c
        PG_CG_PRE_BX_0_PG_CG_PRE_BX = 0xffff
        PG_CG_PRE_BX_0_PG_CG_PRE_BX_OFFSET = 0
        PG_CG_PRE_BX_0_PG_CG_PRE_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_BY_0
        PG_CG_PRE_BY_0 = 0x200290
        PG_CG_PRE_BY_0_PG_CG_PRE_BY = 0xffff
        PG_CG_PRE_BY_0_PG_CG_PRE_BY_OFFSET = 0
        PG_CG_PRE_BY_0_PG_CG_PRE_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_BZ_0
        PG_CG_PRE_BZ_0 = 0x200294
        PG_CG_PRE_BZ_0_PG_CG_PRE_BZ = 0xff
        PG_CG_PRE_BZ_0_PG_CG_PRE_BZ_OFFSET = 0
        PG_CG_PRE_BZ_0_PG_CG_PRE_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_CX_0
        PG_CG_PRE_CX_0 = 0x200298
        PG_CG_PRE_CX_0_PG_CG_PRE_CX = 0xffff
        PG_CG_PRE_CX_0_PG_CG_PRE_CX_OFFSET = 0
        PG_CG_PRE_CX_0_PG_CG_PRE_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_CY_0
        PG_CG_PRE_CY_0 = 0x20029c
        PG_CG_PRE_CY_0_PG_CG_PRE_CY = 0xffff
        PG_CG_PRE_CY_0_PG_CG_PRE_CY_OFFSET = 0
        PG_CG_PRE_CY_0_PG_CG_PRE_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_CZ_0
        PG_CG_PRE_CZ_0 = 0x2002a0
        PG_CG_PRE_CZ_0_PG_CG_PRE_CZ = 0xff
        PG_CG_PRE_CZ_0_PG_CG_PRE_CZ_OFFSET = 0
        PG_CG_PRE_CZ_0_PG_CG_PRE_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_DX_0
        PG_CG_PRE_DX_0 = 0x2002a4
        PG_CG_PRE_DX_0_PG_CG_PRE_DX = 0xffff
        PG_CG_PRE_DX_0_PG_CG_PRE_DX_OFFSET = 0
        PG_CG_PRE_DX_0_PG_CG_PRE_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_DY_0
        PG_CG_PRE_DY_0 = 0x2002a8
        PG_CG_PRE_DY_0_PG_CG_PRE_DY = 0xffff
        PG_CG_PRE_DY_0_PG_CG_PRE_DY_OFFSET = 0
        PG_CG_PRE_DY_0_PG_CG_PRE_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_DZ_0
        PG_CG_PRE_DZ_0 = 0x2002ac
        PG_CG_PRE_DZ_0_PG_CG_PRE_DZ = 0xff
        PG_CG_PRE_DZ_0_PG_CG_PRE_DZ_OFFSET = 0
        PG_CG_PRE_DZ_0_PG_CG_PRE_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_EX_0
        PG_CG_PRE_EX_0 = 0x2002b0
        PG_CG_PRE_EX_0_PG_CG_PRE_EX = 0xffff
        PG_CG_PRE_EX_0_PG_CG_PRE_EX_OFFSET = 0
        PG_CG_PRE_EX_0_PG_CG_PRE_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_EY_0
        PG_CG_PRE_EY_0 = 0x2002b4
        PG_CG_PRE_EY_0_PG_CG_PRE_EY = 0xffff
        PG_CG_PRE_EY_0_PG_CG_PRE_EY_OFFSET = 0
        PG_CG_PRE_EY_0_PG_CG_PRE_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_EZ_0
        PG_CG_PRE_EZ_0 = 0x2002b8
        PG_CG_PRE_EZ_0_PG_CG_PRE_EZ = 0xff
        PG_CG_PRE_EZ_0_PG_CG_PRE_EZ_OFFSET = 0
        PG_CG_PRE_EZ_0_PG_CG_PRE_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_FX_0
        PG_CG_PRE_FX_0 = 0x2002bc
        PG_CG_PRE_FX_0_PG_CG_PRE_FX = 0xffff
        PG_CG_PRE_FX_0_PG_CG_PRE_FX_OFFSET = 0
        PG_CG_PRE_FX_0_PG_CG_PRE_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_FY_0
        PG_CG_PRE_FY_0 = 0x2002c0
        PG_CG_PRE_FY_0_PG_CG_PRE_FY = 0xffff
        PG_CG_PRE_FY_0_PG_CG_PRE_FY_OFFSET = 0
        PG_CG_PRE_FY_0_PG_CG_PRE_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_FZ_0
        PG_CG_PRE_FZ_0 = 0x2002c4
        PG_CG_PRE_FZ_0_PG_CG_PRE_FZ = 0xff
        PG_CG_PRE_FZ_0_PG_CG_PRE_FZ_OFFSET = 0
        PG_CG_PRE_FZ_0_PG_CG_PRE_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_AX_0
        PG_CG_AX_0 = 0x200300
        PG_CG_AX_0_PG_CG_AX = 0xffff
        PG_CG_AX_0_PG_CG_AX_OFFSET = 0
        PG_CG_AX_0_PG_CG_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_AY_0
        PG_CG_AY_0 = 0x200304
        PG_CG_AY_0_PG_CG_AY = 0xffff
        PG_CG_AY_0_PG_CG_AY_OFFSET = 0
        PG_CG_AY_0_PG_CG_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_AZ_0
        PG_CG_AZ_0 = 0x200308
        PG_CG_AZ_0_PG_CG_AZ = 0xff
        PG_CG_AZ_0_PG_CG_AZ_OFFSET = 0
        PG_CG_AZ_0_PG_CG_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_BX_0
        PG_CG_BX_0 = 0x20030c
        PG_CG_BX_0_PG_CG_BX = 0xffff
        PG_CG_BX_0_PG_CG_BX_OFFSET = 0
        PG_CG_BX_0_PG_CG_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_BY_0
        PG_CG_BY_0 = 0x200310
        PG_CG_BY_0_PG_CG_BY = 0xffff
        PG_CG_BY_0_PG_CG_BY_OFFSET = 0
        PG_CG_BY_0_PG_CG_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_BZ_0
        PG_CG_BZ_0 = 0x200314
        PG_CG_BZ_0_PG_CG_BZ = 0xff
        PG_CG_BZ_0_PG_CG_BZ_OFFSET = 0
        PG_CG_BZ_0_PG_CG_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CX_0
        PG_CG_CX_0 = 0x200318
        PG_CG_CX_0_PG_CG_CX = 0xffff
        PG_CG_CX_0_PG_CG_CX_OFFSET = 0
        PG_CG_CX_0_PG_CG_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CY_0
        PG_CG_CY_0 = 0x20031c
        PG_CG_CY_0_PG_CG_CY = 0xffff
        PG_CG_CY_0_PG_CG_CY_OFFSET = 0
        PG_CG_CY_0_PG_CG_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CZ_0
        PG_CG_CZ_0 = 0x200320
        PG_CG_CZ_0_PG_CG_CZ = 0xff
        PG_CG_CZ_0_PG_CG_CZ_OFFSET = 0
        PG_CG_CZ_0_PG_CG_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_DX_0
        PG_CG_DX_0 = 0x200324
        PG_CG_DX_0_PG_CG_DX = 0xffff
        PG_CG_DX_0_PG_CG_DX_OFFSET = 0
        PG_CG_DX_0_PG_CG_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_DY_0
        PG_CG_DY_0 = 0x200328
        PG_CG_DY_0_PG_CG_DY = 0xffff
        PG_CG_DY_0_PG_CG_DY_OFFSET = 0
        PG_CG_DY_0_PG_CG_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_DZ_0
        PG_CG_DZ_0 = 0x20032c
        PG_CG_DZ_0_PG_CG_DZ = 0xff
        PG_CG_DZ_0_PG_CG_DZ_OFFSET = 0
        PG_CG_DZ_0_PG_CG_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EX_0
        PG_CG_EX_0 = 0x200330
        PG_CG_EX_0_PG_CG_EX = 0xffff
        PG_CG_EX_0_PG_CG_EX_OFFSET = 0
        PG_CG_EX_0_PG_CG_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EY_0
        PG_CG_EY_0 = 0x200334
        PG_CG_EY_0_PG_CG_EY = 0xffff
        PG_CG_EY_0_PG_CG_EY_OFFSET = 0
        PG_CG_EY_0_PG_CG_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EZ_0
        PG_CG_EZ_0 = 0x200338
        PG_CG_EZ_0_PG_CG_EZ = 0xff
        PG_CG_EZ_0_PG_CG_EZ_OFFSET = 0
        PG_CG_EZ_0_PG_CG_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_FX_0
        PG_CG_FX_0 = 0x20033c
        PG_CG_FX_0_PG_CG_FX = 0xffff
        PG_CG_FX_0_PG_CG_FX_OFFSET = 0
        PG_CG_FX_0_PG_CG_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_FY_0
        PG_CG_FY_0 = 0x200340
        PG_CG_FY_0_PG_CG_FY = 0xffff
        PG_CG_FY_0_PG_CG_FY_OFFSET = 0
        PG_CG_FY_0_PG_CG_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_FZ_0
        PG_CG_FZ_0 = 0x200344
        PG_CG_FZ_0_PG_CG_FZ = 0xff
        PG_CG_FZ_0_PG_CG_FZ_OFFSET = 0
        PG_CG_FZ_0_PG_CG_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_MA_0
        PG_SCR_MX_MA_0 = 0x200400
        PG_SCR_MX_MA_0_PG_SCR_MX_MA = 0x3f
        PG_SCR_MX_MA_0_PG_SCR_MX_MA_OFFSET = 0
        PG_SCR_MX_MA_0_PG_SCR_MX_MA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_MB_0
        PG_SCR_MX_MB_0 = 0x200440
        PG_SCR_MX_MB_0_PG_SCR_MX_MB = 0x3f
        PG_SCR_MX_MB_0_PG_SCR_MX_MB_OFFSET = 0
        PG_SCR_MX_MB_0_PG_SCR_MX_MB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_MC_0
        PG_SCR_MX_MC_0 = 0x200480
        PG_SCR_MX_MC_0_PG_SCR_MX_MC = 0x3f
        PG_SCR_MX_MC_0_PG_SCR_MX_MC_OFFSET = 0
        PG_SCR_MX_MC_0_PG_SCR_MX_MC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_EN_M_0
        PG_SCR_DB_MX_EN_M_0 = 0x2004c0
        PG_SCR_DB_MX_EN_M_0_PG_SCR_DB_MX_EN_M = 0x1
        PG_SCR_DB_MX_EN_M_0_PG_SCR_DB_MX_EN_M_OFFSET = 0
        PG_SCR_DB_MX_EN_M_0_PG_SCR_DB_MX_EN_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MX_0
        PG_SCR_DB_MX_DAT_MX_0 = 0x2004c4
        PG_SCR_DB_MX_DAT_MX_0_PG_SCR_DB_MX_DAT_MX = 0xffff
        PG_SCR_DB_MX_DAT_MX_0_PG_SCR_DB_MX_DAT_MX_OFFSET = 0
        PG_SCR_DB_MX_DAT_MX_0_PG_SCR_DB_MX_DAT_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MY_0
        PG_SCR_DB_MX_DAT_MY_0 = 0x2004c8
        PG_SCR_DB_MX_DAT_MY_0_PG_SCR_DB_MX_DAT_MY = 0xffff
        PG_SCR_DB_MX_DAT_MY_0_PG_SCR_DB_MX_DAT_MY_OFFSET = 0
        PG_SCR_DB_MX_DAT_MY_0_PG_SCR_DB_MX_DAT_MY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MZ_0
        PG_SCR_DB_MX_DAT_MZ_0 = 0x2004cc
        PG_SCR_DB_MX_DAT_MZ_0_PG_SCR_DB_MX_DAT_MZ = 0xff
        PG_SCR_DB_MX_DAT_MZ_0_PG_SCR_DB_MX_DAT_MZ_OFFSET = 0
        PG_SCR_DB_MX_DAT_MZ_0_PG_SCR_DB_MX_DAT_MZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_NA_0
        PG_SCR_MX_NA_0 = 0x200500
        PG_SCR_MX_NA_0_PG_SCR_MX_NA = 0x3f
        PG_SCR_MX_NA_0_PG_SCR_MX_NA_OFFSET = 0
        PG_SCR_MX_NA_0_PG_SCR_MX_NA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_NB_0
        PG_SCR_MX_NB_0 = 0x200540
        PG_SCR_MX_NB_0_PG_SCR_MX_NB = 0x3f
        PG_SCR_MX_NB_0_PG_SCR_MX_NB_OFFSET = 0
        PG_SCR_MX_NB_0_PG_SCR_MX_NB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_NC_0
        PG_SCR_MX_NC_0 = 0x200580
        PG_SCR_MX_NC_0_PG_SCR_MX_NC = 0x3f
        PG_SCR_MX_NC_0_PG_SCR_MX_NC_OFFSET = 0
        PG_SCR_MX_NC_0_PG_SCR_MX_NC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_EN_N_0
        PG_SCR_DB_MX_EN_N_0 = 0x2005c0
        PG_SCR_DB_MX_EN_N_0_PG_SCR_DB_MX_EN_N = 0x1
        PG_SCR_DB_MX_EN_N_0_PG_SCR_DB_MX_EN_N_OFFSET = 0
        PG_SCR_DB_MX_EN_N_0_PG_SCR_DB_MX_EN_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NX_0
        PG_SCR_DB_MX_DAT_NX_0 = 0x2005c4
        PG_SCR_DB_MX_DAT_NX_0_PG_SCR_DB_MX_DAT_NX = 0xffff
        PG_SCR_DB_MX_DAT_NX_0_PG_SCR_DB_MX_DAT_NX_OFFSET = 0
        PG_SCR_DB_MX_DAT_NX_0_PG_SCR_DB_MX_DAT_NX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NY_0
        PG_SCR_DB_MX_DAT_NY_0 = 0x2005c8
        PG_SCR_DB_MX_DAT_NY_0_PG_SCR_DB_MX_DAT_NY = 0xffff
        PG_SCR_DB_MX_DAT_NY_0_PG_SCR_DB_MX_DAT_NY_OFFSET = 0
        PG_SCR_DB_MX_DAT_NY_0_PG_SCR_DB_MX_DAT_NY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NZ_0
        PG_SCR_DB_MX_DAT_NZ_0 = 0x2005cc
        PG_SCR_DB_MX_DAT_NZ_0_PG_SCR_DB_MX_DAT_NZ = 0xff
        PG_SCR_DB_MX_DAT_NZ_0_PG_SCR_DB_MX_DAT_NZ_OFFSET = 0
        PG_SCR_DB_MX_DAT_NZ_0_PG_SCR_DB_MX_DAT_NZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_OUT_M0_0
        PG_SCR_OUT_M0_0 = 0x2005d0
        PG_SCR_OUT_M0_0_PG_SCR_OUT_M0 = 0xffffffff
        PG_SCR_OUT_M0_0_PG_SCR_OUT_M0_OFFSET = 0
        PG_SCR_OUT_M0_0_PG_SCR_OUT_M0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_OUT_M1_0
        PG_SCR_OUT_M1_0 = 0x2005d4
        PG_SCR_OUT_M1_0_PG_SCR_OUT_M1 = 0xffff
        PG_SCR_OUT_M1_0_PG_SCR_OUT_M1_OFFSET = 0
        PG_SCR_OUT_M1_0_PG_SCR_OUT_M1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_OUT_N0_0
        PG_SCR_OUT_N0_0 = 0x2005d8
        PG_SCR_OUT_N0_0_PG_SCR_OUT_N0 = 0xffffffff
        PG_SCR_OUT_N0_0_PG_SCR_OUT_N0_OFFSET = 0
        PG_SCR_OUT_N0_0_PG_SCR_OUT_N0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_OUT_N1_0
        PG_SCR_OUT_N1_0 = 0x2005dc
        PG_SCR_OUT_N1_0_PG_SCR_OUT_N1 = 0xffff
        PG_SCR_OUT_N1_0_PG_SCR_OUT_N1_OFFSET = 0
        PG_SCR_OUT_N1_0_PG_SCR_OUT_N1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_ADD_0
        PG_HST_ADD_0 = 0x200600
        PG_HST_ADD_0_PG_HST_ADD = 0x3f
        PG_HST_ADD_0_PG_HST_ADD_OFFSET = 0
        PG_HST_ADD_0_PG_HST_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_OVER_0
        PG_HST_OVER_0 = 0x200604
        PG_HST_OVER_0_PG_HST_OVER = 0x1
        PG_HST_OVER_0_PG_HST_OVER_OFFSET = 0
        PG_HST_OVER_0_PG_HST_OVER_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC0_CMP_0
        PG_ARM_LC0_CMP_0 = 0x200610
        PG_ARM_LC0_CMP_0_PG_ARM_LC0_CMP = 0xffffffff
        PG_ARM_LC0_CMP_0_PG_ARM_LC0_CMP_OFFSET = 0
        PG_ARM_LC0_CMP_0_PG_ARM_LC0_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC1_CMP_0
        PG_ARM_LC1_CMP_0 = 0x200614
        PG_ARM_LC1_CMP_0_PG_ARM_LC1_CMP = 0xffffffff
        PG_ARM_LC1_CMP_0_PG_ARM_LC1_CMP_OFFSET = 0
        PG_ARM_LC1_CMP_0_PG_ARM_LC1_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC2_CMP_0
        PG_ARM_LC2_CMP_0 = 0x200618
        PG_ARM_LC2_CMP_0_PG_ARM_LC2_CMP = 0xffffffff
        PG_ARM_LC2_CMP_0_PG_ARM_LC2_CMP_OFFSET = 0
        PG_ARM_LC2_CMP_0_PG_ARM_LC2_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC3_CMP_0
        PG_ARM_LC3_CMP_0 = 0x20061c
        PG_ARM_LC3_CMP_0_PG_ARM_LC3_CMP = 0xffffffff
        PG_ARM_LC3_CMP_0_PG_ARM_LC3_CMP_OFFSET = 0
        PG_ARM_LC3_CMP_0_PG_ARM_LC3_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_URAM_CMP_0
        PG_ARM_URAM_CMP_0 = 0x200620
        PG_ARM_URAM_CMP_0_PG_ARM_URAM_CMP = 0x7ff
        PG_ARM_URAM_CMP_0_PG_ARM_URAM_CMP_OFFSET = 0
        PG_ARM_URAM_CMP_0_PG_ARM_URAM_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_RPT_CMP_0
        PG_ARM_RPT_CMP_0 = 0x200624
        PG_ARM_RPT_CMP_0_PG_ARM_RPT_CMP = 0xffffffff
        PG_ARM_RPT_CMP_0_PG_ARM_RPT_CMP_OFFSET = 0
        PG_ARM_RPT_CMP_0_PG_ARM_RPT_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_CYC_CMP_0
        PG_ARM_CYC_CMP_0 = 0x200628
        PG_ARM_CYC_CMP_0_PG_ARM_CYC_CMP = 0xffffffff
        PG_ARM_CYC_CMP_0_PG_ARM_CYC_CMP_OFFSET = 0
        PG_ARM_CYC_CMP_0_PG_ARM_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_REF_CMP_0
        PG_ARM_REF_CMP_0 = 0x20062c
        PG_ARM_REF_CMP_0_PG_ARM_REF_CMP = 0xffffffff
        PG_ARM_REF_CMP_0_PG_ARM_REF_CMP_OFFSET = 0
        PG_ARM_REF_CMP_0_PG_ARM_REF_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_STK_CMP_0
        PG_ARM_STK_CMP_0 = 0x200630
        PG_ARM_STK_CMP_0_PG_ARM_STK_CMP = 0xf
        PG_ARM_STK_CMP_0_PG_ARM_STK_CMP_OFFSET = 0
        PG_ARM_STK_CMP_0_PG_ARM_STK_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LVM_ADD_CMP_0
        PG_ARM_LVM_ADD_CMP_0 = 0x200634
        PG_ARM_LVM_ADD_CMP_0_PG_ARM_LVM_ADD_CMP = 0xffffffff
        PG_ARM_LVM_ADD_CMP_0_PG_ARM_LVM_ADD_CMP_OFFSET = 0
        PG_ARM_LVM_ADD_CMP_0_PG_ARM_LVM_ADD_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_MAT_CMP_0
        PG_ARM_MAT_CMP_0 = 0x200638
        PG_ARM_MAT_CMP_0_PG_ARM_MAT_CMP = 0xffff
        PG_ARM_MAT_CMP_0_PG_ARM_MAT_CMP_OFFSET = 0
        PG_ARM_MAT_CMP_0_PG_ARM_MAT_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LVM_CYC_CMP_0
        PG_ARM_LVM_CYC_CMP_0 = 0x20063c
        PG_ARM_LVM_CYC_CMP_0_PG_ARM_LVM_CYC_CMP = 0xffffffff
        PG_ARM_LVM_CYC_CMP_0_PG_ARM_LVM_CYC_CMP_OFFSET = 0
        PG_ARM_LVM_CYC_CMP_0_PG_ARM_LVM_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_CMP0_0
        PG_ARM_ADD_M_CMP0_0 = 0x200640
        PG_ARM_ADD_M_CMP0_0_PG_ARM_ADD_M_CMP0 = 0xffffffff
        PG_ARM_ADD_M_CMP0_0_PG_ARM_ADD_M_CMP0_OFFSET = 0
        PG_ARM_ADD_M_CMP0_0_PG_ARM_ADD_M_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_CMP1_0
        PG_ARM_ADD_M_CMP1_0 = 0x200644
        PG_ARM_ADD_M_CMP1_0_PG_ARM_ADD_M_CMP1 = 0xff
        PG_ARM_ADD_M_CMP1_0_PG_ARM_ADD_M_CMP1_OFFSET = 0
        PG_ARM_ADD_M_CMP1_0_PG_ARM_ADD_M_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_CMP0_0
        PG_ARM_ADD_N_CMP0_0 = 0x200648
        PG_ARM_ADD_N_CMP0_0_PG_ARM_ADD_N_CMP0 = 0xffffffff
        PG_ARM_ADD_N_CMP0_0_PG_ARM_ADD_N_CMP0_OFFSET = 0
        PG_ARM_ADD_N_CMP0_0_PG_ARM_ADD_N_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_CMP1_0
        PG_ARM_ADD_N_CMP1_0 = 0x20064c
        PG_ARM_ADD_N_CMP1_0_PG_ARM_ADD_N_CMP1 = 0xff
        PG_ARM_ADD_N_CMP1_0_PG_ARM_ADD_N_CMP1_OFFSET = 0
        PG_ARM_ADD_N_CMP1_0_PG_ARM_ADD_N_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_CMP0_0
        PG_ARM_DAT_M_CMP0_0 = 0x200650
        PG_ARM_DAT_M_CMP0_0_PG_ARM_DAT_M_CMP0 = 0xffffffff
        PG_ARM_DAT_M_CMP0_0_PG_ARM_DAT_M_CMP0_OFFSET = 0
        PG_ARM_DAT_M_CMP0_0_PG_ARM_DAT_M_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_CMP1_0
        PG_ARM_DAT_M_CMP1_0 = 0x200654
        PG_ARM_DAT_M_CMP1_0_PG_ARM_DAT_M_CMP1 = 0xf
        PG_ARM_DAT_M_CMP1_0_PG_ARM_DAT_M_CMP1_OFFSET = 0
        PG_ARM_DAT_M_CMP1_0_PG_ARM_DAT_M_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_CMP0_0
        PG_ARM_DAT_N_CMP0_0 = 0x200658
        PG_ARM_DAT_N_CMP0_0_PG_ARM_DAT_N_CMP0 = 0xffffffff
        PG_ARM_DAT_N_CMP0_0_PG_ARM_DAT_N_CMP0_OFFSET = 0
        PG_ARM_DAT_N_CMP0_0_PG_ARM_DAT_N_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_CMP1_0
        PG_ARM_DAT_N_CMP1_0 = 0x20065c
        PG_ARM_DAT_N_CMP1_0_PG_ARM_DAT_N_CMP1 = 0xf
        PG_ARM_DAT_N_CMP1_0_PG_ARM_DAT_N_CMP1_OFFSET = 0
        PG_ARM_DAT_N_CMP1_0_PG_ARM_DAT_N_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC0_CMP_0
        PG_TRIG_LC0_CMP_0 = 0x200660
        PG_TRIG_LC0_CMP_0_PG_TRIG_LC0_CMP = 0xffffffff
        PG_TRIG_LC0_CMP_0_PG_TRIG_LC0_CMP_OFFSET = 0
        PG_TRIG_LC0_CMP_0_PG_TRIG_LC0_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC1_CMP_0
        PG_TRIG_LC1_CMP_0 = 0x200664
        PG_TRIG_LC1_CMP_0_PG_TRIG_LC1_CMP = 0xffffffff
        PG_TRIG_LC1_CMP_0_PG_TRIG_LC1_CMP_OFFSET = 0
        PG_TRIG_LC1_CMP_0_PG_TRIG_LC1_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC2_CMP_0
        PG_TRIG_LC2_CMP_0 = 0x200668
        PG_TRIG_LC2_CMP_0_PG_TRIG_LC2_CMP = 0xffffffff
        PG_TRIG_LC2_CMP_0_PG_TRIG_LC2_CMP_OFFSET = 0
        PG_TRIG_LC2_CMP_0_PG_TRIG_LC2_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC3_CMP_0
        PG_TRIG_LC3_CMP_0 = 0x20066c
        PG_TRIG_LC3_CMP_0_PG_TRIG_LC3_CMP = 0xffffffff
        PG_TRIG_LC3_CMP_0_PG_TRIG_LC3_CMP_OFFSET = 0
        PG_TRIG_LC3_CMP_0_PG_TRIG_LC3_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_URAM_CMP_0
        PG_TRIG_URAM_CMP_0 = 0x200670
        PG_TRIG_URAM_CMP_0_PG_TRIG_URAM_CMP = 0x7ff
        PG_TRIG_URAM_CMP_0_PG_TRIG_URAM_CMP_OFFSET = 0
        PG_TRIG_URAM_CMP_0_PG_TRIG_URAM_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_RPT_CMP_0
        PG_TRIG_RPT_CMP_0 = 0x200674
        PG_TRIG_RPT_CMP_0_PG_TRIG_RPT_CMP = 0xffffffff
        PG_TRIG_RPT_CMP_0_PG_TRIG_RPT_CMP_OFFSET = 0
        PG_TRIG_RPT_CMP_0_PG_TRIG_RPT_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_CYC_CMP_0
        PG_TRIG_CYC_CMP_0 = 0x200678
        PG_TRIG_CYC_CMP_0_PG_TRIG_CYC_CMP = 0xffffffff
        PG_TRIG_CYC_CMP_0_PG_TRIG_CYC_CMP_OFFSET = 0
        PG_TRIG_CYC_CMP_0_PG_TRIG_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_REF_CMP_0
        PG_TRIG_REF_CMP_0 = 0x20067c
        PG_TRIG_REF_CMP_0_PG_TRIG_REF_CMP = 0xffffffff
        PG_TRIG_REF_CMP_0_PG_TRIG_REF_CMP_OFFSET = 0
        PG_TRIG_REF_CMP_0_PG_TRIG_REF_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_STK_CMP_0
        PG_TRIG_STK_CMP_0 = 0x200680
        PG_TRIG_STK_CMP_0_PG_TRIG_STK_CMP = 0xf
        PG_TRIG_STK_CMP_0_PG_TRIG_STK_CMP_OFFSET = 0
        PG_TRIG_STK_CMP_0_PG_TRIG_STK_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LVM_ADD_CMP_0
        PG_TRIG_LVM_ADD_CMP_0 = 0x200684
        PG_TRIG_LVM_ADD_CMP_0_PG_TRIG_LVM_ADD_CMP = 0xffffffff
        PG_TRIG_LVM_ADD_CMP_0_PG_TRIG_LVM_ADD_CMP_OFFSET = 0
        PG_TRIG_LVM_ADD_CMP_0_PG_TRIG_LVM_ADD_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_MAT_CMP_0
        PG_TRIG_MAT_CMP_0 = 0x200688
        PG_TRIG_MAT_CMP_0_PG_TRIG_MAT_CMP = 0xffff
        PG_TRIG_MAT_CMP_0_PG_TRIG_MAT_CMP_OFFSET = 0
        PG_TRIG_MAT_CMP_0_PG_TRIG_MAT_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LVM_CYC_CMP_0
        PG_TRIG_LVM_CYC_CMP_0 = 0x20068c
        PG_TRIG_LVM_CYC_CMP_0_PG_TRIG_LVM_CYC_CMP = 0xffffffff
        PG_TRIG_LVM_CYC_CMP_0_PG_TRIG_LVM_CYC_CMP_OFFSET = 0
        PG_TRIG_LVM_CYC_CMP_0_PG_TRIG_LVM_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_CMP0_0
        PG_TRIG_ADD_M_CMP0_0 = 0x200690
        PG_TRIG_ADD_M_CMP0_0_PG_TRIG_ADD_M_CMP0 = 0xffffffff
        PG_TRIG_ADD_M_CMP0_0_PG_TRIG_ADD_M_CMP0_OFFSET = 0
        PG_TRIG_ADD_M_CMP0_0_PG_TRIG_ADD_M_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_CMP1_0
        PG_TRIG_ADD_M_CMP1_0 = 0x200694
        PG_TRIG_ADD_M_CMP1_0_PG_TRIG_ADD_M_CMP1 = 0xff
        PG_TRIG_ADD_M_CMP1_0_PG_TRIG_ADD_M_CMP1_OFFSET = 0
        PG_TRIG_ADD_M_CMP1_0_PG_TRIG_ADD_M_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_CMP0_0
        PG_TRIG_ADD_N_CMP0_0 = 0x200698
        PG_TRIG_ADD_N_CMP0_0_PG_TRIG_ADD_N_CMP0 = 0xffffffff
        PG_TRIG_ADD_N_CMP0_0_PG_TRIG_ADD_N_CMP0_OFFSET = 0
        PG_TRIG_ADD_N_CMP0_0_PG_TRIG_ADD_N_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_CMP1_0
        PG_TRIG_ADD_N_CMP1_0 = 0x20069c
        PG_TRIG_ADD_N_CMP1_0_PG_TRIG_ADD_N_CMP1 = 0xff
        PG_TRIG_ADD_N_CMP1_0_PG_TRIG_ADD_N_CMP1_OFFSET = 0
        PG_TRIG_ADD_N_CMP1_0_PG_TRIG_ADD_N_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_CMP0_0
        PG_TRIG_DAT_M_CMP0_0 = 0x2006a0
        PG_TRIG_DAT_M_CMP0_0_PG_TRIG_DAT_M_CMP0 = 0xffffffff
        PG_TRIG_DAT_M_CMP0_0_PG_TRIG_DAT_M_CMP0_OFFSET = 0
        PG_TRIG_DAT_M_CMP0_0_PG_TRIG_DAT_M_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_CMP1_0
        PG_TRIG_DAT_M_CMP1_0 = 0x2006a4
        PG_TRIG_DAT_M_CMP1_0_PG_TRIG_DAT_M_CMP1 = 0xf
        PG_TRIG_DAT_M_CMP1_0_PG_TRIG_DAT_M_CMP1_OFFSET = 0
        PG_TRIG_DAT_M_CMP1_0_PG_TRIG_DAT_M_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_CMP0_0
        PG_TRIG_DAT_N_CMP0_0 = 0x2006a8
        PG_TRIG_DAT_N_CMP0_0_PG_TRIG_DAT_N_CMP0 = 0xffffffff
        PG_TRIG_DAT_N_CMP0_0_PG_TRIG_DAT_N_CMP0_OFFSET = 0
        PG_TRIG_DAT_N_CMP0_0_PG_TRIG_DAT_N_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_CMP1_0
        PG_TRIG_DAT_N_CMP1_0 = 0x2006ac
        PG_TRIG_DAT_N_CMP1_0_PG_TRIG_DAT_N_CMP1 = 0xf
        PG_TRIG_DAT_N_CMP1_0_PG_TRIG_DAT_N_CMP1_OFFSET = 0
        PG_TRIG_DAT_N_CMP1_0_PG_TRIG_DAT_N_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC0_EN_0
        PG_ARM_LC0_EN_0 = 0x2006b0
        PG_ARM_LC0_EN_0_PG_ARM_LC0_EN = 0x1
        PG_ARM_LC0_EN_0_PG_ARM_LC0_EN_OFFSET = 0
        PG_ARM_LC0_EN_0_PG_ARM_LC0_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC1_EN_0
        PG_ARM_LC1_EN_0 = 0x2006b4
        PG_ARM_LC1_EN_0_PG_ARM_LC1_EN = 0x1
        PG_ARM_LC1_EN_0_PG_ARM_LC1_EN_OFFSET = 0
        PG_ARM_LC1_EN_0_PG_ARM_LC1_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC2_EN_0
        PG_ARM_LC2_EN_0 = 0x2006b8
        PG_ARM_LC2_EN_0_PG_ARM_LC2_EN = 0x1
        PG_ARM_LC2_EN_0_PG_ARM_LC2_EN_OFFSET = 0
        PG_ARM_LC2_EN_0_PG_ARM_LC2_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC3_EN_0
        PG_ARM_LC3_EN_0 = 0x2006bc
        PG_ARM_LC3_EN_0_PG_ARM_LC3_EN = 0x1
        PG_ARM_LC3_EN_0_PG_ARM_LC3_EN_OFFSET = 0
        PG_ARM_LC3_EN_0_PG_ARM_LC3_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_URAM_EN_0
        PG_ARM_URAM_EN_0 = 0x2006c0
        PG_ARM_URAM_EN_0_PG_ARM_URAM_EN = 0x1
        PG_ARM_URAM_EN_0_PG_ARM_URAM_EN_OFFSET = 0
        PG_ARM_URAM_EN_0_PG_ARM_URAM_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_RPT_EN_0
        PG_ARM_RPT_EN_0 = 0x2006c4
        PG_ARM_RPT_EN_0_PG_ARM_RPT_EN = 0x1
        PG_ARM_RPT_EN_0_PG_ARM_RPT_EN_OFFSET = 0
        PG_ARM_RPT_EN_0_PG_ARM_RPT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_CYC_EN_0
        PG_ARM_CYC_EN_0 = 0x2006c8
        PG_ARM_CYC_EN_0_PG_ARM_CYC_EN = 0x1
        PG_ARM_CYC_EN_0_PG_ARM_CYC_EN_OFFSET = 0
        PG_ARM_CYC_EN_0_PG_ARM_CYC_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_REF_EN_0
        PG_ARM_REF_EN_0 = 0x2006cc
        PG_ARM_REF_EN_0_PG_ARM_REF_EN = 0x1
        PG_ARM_REF_EN_0_PG_ARM_REF_EN_OFFSET = 0
        PG_ARM_REF_EN_0_PG_ARM_REF_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_STK_EN_0
        PG_ARM_STK_EN_0 = 0x2006d0
        PG_ARM_STK_EN_0_PG_ARM_STK_EN = 0x1
        PG_ARM_STK_EN_0_PG_ARM_STK_EN_OFFSET = 0
        PG_ARM_STK_EN_0_PG_ARM_STK_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LVM_ADD_EN_0
        PG_ARM_LVM_ADD_EN_0 = 0x2006d4
        PG_ARM_LVM_ADD_EN_0_PG_ARM_LVM_ADD_EN = 0x1
        PG_ARM_LVM_ADD_EN_0_PG_ARM_LVM_ADD_EN_OFFSET = 0
        PG_ARM_LVM_ADD_EN_0_PG_ARM_LVM_ADD_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_MAT_EN_0
        PG_ARM_MAT_EN_0 = 0x2006d8
        PG_ARM_MAT_EN_0_PG_ARM_MAT_EN = 0x1
        PG_ARM_MAT_EN_0_PG_ARM_MAT_EN_OFFSET = 0
        PG_ARM_MAT_EN_0_PG_ARM_MAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LVM_CYC_EN_0
        PG_ARM_LVM_CYC_EN_0 = 0x2006dc
        PG_ARM_LVM_CYC_EN_0_PG_ARM_LVM_CYC_EN = 0x1
        PG_ARM_LVM_CYC_EN_0_PG_ARM_LVM_CYC_EN_OFFSET = 0
        PG_ARM_LVM_CYC_EN_0_PG_ARM_LVM_CYC_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_EN_0
        PG_ARM_ADD_M_EN_0 = 0x2006e0
        PG_ARM_ADD_M_EN_0_PG_ARM_ADD_M_EN = 0x1
        PG_ARM_ADD_M_EN_0_PG_ARM_ADD_M_EN_OFFSET = 0
        PG_ARM_ADD_M_EN_0_PG_ARM_ADD_M_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_EN_0
        PG_ARM_ADD_N_EN_0 = 0x2006e4
        PG_ARM_ADD_N_EN_0_PG_ARM_ADD_N_EN = 0x1
        PG_ARM_ADD_N_EN_0_PG_ARM_ADD_N_EN_OFFSET = 0
        PG_ARM_ADD_N_EN_0_PG_ARM_ADD_N_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_EN_0
        PG_ARM_DAT_M_EN_0 = 0x2006e8
        PG_ARM_DAT_M_EN_0_PG_ARM_DAT_M_EN = 0x1
        PG_ARM_DAT_M_EN_0_PG_ARM_DAT_M_EN_OFFSET = 0
        PG_ARM_DAT_M_EN_0_PG_ARM_DAT_M_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_EN_0
        PG_ARM_DAT_N_EN_0 = 0x2006ec
        PG_ARM_DAT_N_EN_0_PG_ARM_DAT_N_EN = 0x1
        PG_ARM_DAT_N_EN_0_PG_ARM_DAT_N_EN_OFFSET = 0
        PG_ARM_DAT_N_EN_0_PG_ARM_DAT_N_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC0_EN_0
        PG_TRIG_LC0_EN_0 = 0x2006f0
        PG_TRIG_LC0_EN_0_PG_TRIG_LC0_EN = 0x1
        PG_TRIG_LC0_EN_0_PG_TRIG_LC0_EN_OFFSET = 0
        PG_TRIG_LC0_EN_0_PG_TRIG_LC0_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC1_EN_0
        PG_TRIG_LC1_EN_0 = 0x2006f4
        PG_TRIG_LC1_EN_0_PG_TRIG_LC1_EN = 0x1
        PG_TRIG_LC1_EN_0_PG_TRIG_LC1_EN_OFFSET = 0
        PG_TRIG_LC1_EN_0_PG_TRIG_LC1_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC2_EN_0
        PG_TRIG_LC2_EN_0 = 0x2006f8
        PG_TRIG_LC2_EN_0_PG_TRIG_LC2_EN = 0x1
        PG_TRIG_LC2_EN_0_PG_TRIG_LC2_EN_OFFSET = 0
        PG_TRIG_LC2_EN_0_PG_TRIG_LC2_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC3_EN_0
        PG_TRIG_LC3_EN_0 = 0x2006fc
        PG_TRIG_LC3_EN_0_PG_TRIG_LC3_EN = 0x1
        PG_TRIG_LC3_EN_0_PG_TRIG_LC3_EN_OFFSET = 0
        PG_TRIG_LC3_EN_0_PG_TRIG_LC3_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_URAM_EN_0
        PG_TRIG_URAM_EN_0 = 0x200700
        PG_TRIG_URAM_EN_0_PG_TRIG_URAM_EN = 0x1
        PG_TRIG_URAM_EN_0_PG_TRIG_URAM_EN_OFFSET = 0
        PG_TRIG_URAM_EN_0_PG_TRIG_URAM_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_RPT_EN_0
        PG_TRIG_RPT_EN_0 = 0x200704
        PG_TRIG_RPT_EN_0_PG_TRIG_RPT_EN = 0x1
        PG_TRIG_RPT_EN_0_PG_TRIG_RPT_EN_OFFSET = 0
        PG_TRIG_RPT_EN_0_PG_TRIG_RPT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_CYC_EN_0
        PG_TRIG_CYC_EN_0 = 0x200708
        PG_TRIG_CYC_EN_0_PG_TRIG_CYC_EN = 0x1
        PG_TRIG_CYC_EN_0_PG_TRIG_CYC_EN_OFFSET = 0
        PG_TRIG_CYC_EN_0_PG_TRIG_CYC_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_REF_EN_0
        PG_TRIG_REF_EN_0 = 0x20070c
        PG_TRIG_REF_EN_0_PG_TRIG_REF_EN = 0x1
        PG_TRIG_REF_EN_0_PG_TRIG_REF_EN_OFFSET = 0
        PG_TRIG_REF_EN_0_PG_TRIG_REF_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_STK_EN_0
        PG_TRIG_STK_EN_0 = 0x200710
        PG_TRIG_STK_EN_0_PG_TRIG_STK_EN = 0x1
        PG_TRIG_STK_EN_0_PG_TRIG_STK_EN_OFFSET = 0
        PG_TRIG_STK_EN_0_PG_TRIG_STK_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LVM_ADD_EN_0
        PG_TRIG_LVM_ADD_EN_0 = 0x200714
        PG_TRIG_LVM_ADD_EN_0_PG_TRIG_LVM_ADD_EN = 0x1
        PG_TRIG_LVM_ADD_EN_0_PG_TRIG_LVM_ADD_EN_OFFSET = 0
        PG_TRIG_LVM_ADD_EN_0_PG_TRIG_LVM_ADD_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_MAT_EN_0
        PG_TRIG_MAT_EN_0 = 0x200718
        PG_TRIG_MAT_EN_0_PG_TRIG_MAT_EN = 0x1
        PG_TRIG_MAT_EN_0_PG_TRIG_MAT_EN_OFFSET = 0
        PG_TRIG_MAT_EN_0_PG_TRIG_MAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LVM_CYC_EN_0
        PG_TRIG_LVM_CYC_EN_0 = 0x20071c
        PG_TRIG_LVM_CYC_EN_0_PG_TRIG_LVM_CYC_EN = 0x1
        PG_TRIG_LVM_CYC_EN_0_PG_TRIG_LVM_CYC_EN_OFFSET = 0
        PG_TRIG_LVM_CYC_EN_0_PG_TRIG_LVM_CYC_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_EN_0
        PG_TRIG_ADD_M_EN_0 = 0x200720
        PG_TRIG_ADD_M_EN_0_PG_TRIG_ADD_M_EN = 0x1
        PG_TRIG_ADD_M_EN_0_PG_TRIG_ADD_M_EN_OFFSET = 0
        PG_TRIG_ADD_M_EN_0_PG_TRIG_ADD_M_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_EN_0
        PG_TRIG_ADD_N_EN_0 = 0x200724
        PG_TRIG_ADD_N_EN_0_PG_TRIG_ADD_N_EN = 0x1
        PG_TRIG_ADD_N_EN_0_PG_TRIG_ADD_N_EN_OFFSET = 0
        PG_TRIG_ADD_N_EN_0_PG_TRIG_ADD_N_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_EN_0
        PG_TRIG_DAT_M_EN_0 = 0x200728
        PG_TRIG_DAT_M_EN_0_PG_TRIG_DAT_M_EN = 0x1
        PG_TRIG_DAT_M_EN_0_PG_TRIG_DAT_M_EN_OFFSET = 0
        PG_TRIG_DAT_M_EN_0_PG_TRIG_DAT_M_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_EN_0
        PG_TRIG_DAT_N_EN_0 = 0x20072c
        PG_TRIG_DAT_N_EN_0_PG_TRIG_DAT_N_EN = 0x1
        PG_TRIG_DAT_N_EN_0_PG_TRIG_DAT_N_EN_OFFSET = 0
        PG_TRIG_DAT_N_EN_0_PG_TRIG_DAT_N_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_MOD_STV_0
        PG_HST_MOD_STV_0 = 0x200730
        PG_HST_MOD_STV_0_PG_HST_MOD_STV = 0x1
        PG_HST_MOD_STV_0_PG_HST_MOD_STV_OFFSET = 0
        PG_HST_MOD_STV_0_PG_HST_MOD_STV_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_MOD_SOF_0
        PG_HST_MOD_SOF_0 = 0x200734
        PG_HST_MOD_SOF_0_PG_HST_MOD_SOF = 0x1
        PG_HST_MOD_SOF_0_PG_HST_MOD_SOF_OFFSET = 0
        PG_HST_MOD_SOF_0_PG_HST_MOD_SOF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_MOD_0
        PG_ARM_MOD_0 = 0x200738
        PG_ARM_MOD_0_PG_ARM_MOD = 0x1
        PG_ARM_MOD_0_PG_ARM_MOD_OFFSET = 0
        PG_ARM_MOD_0_PG_ARM_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_MOD_0
        PG_TRIG_MOD_0 = 0x20073c
        PG_TRIG_MOD_0_PG_TRIG_MOD = 0x1
        PG_TRIG_MOD_0_PG_TRIG_MOD_OFFSET = 0
        PG_TRIG_MOD_0_PG_TRIG_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_STOP_CNTR_0
        PG_HST_STOP_CNTR_0 = 0x200740
        PG_HST_STOP_CNTR_0_PG_HST_STOP_CNTR = 0x3f
        PG_HST_STOP_CNTR_0_PG_HST_STOP_CNTR_OFFSET = 0
        PG_HST_STOP_CNTR_0_PG_HST_STOP_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_SF_EN_0
        PG_TRIG_SF_EN_0 = 0x200744
        PG_TRIG_SF_EN_0_PG_TRIG_SF_EN = 0x1
        PG_TRIG_SF_EN_0_PG_TRIG_SF_EN_OFFSET = 0
        PG_TRIG_SF_EN_0_PG_TRIG_SF_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBG_CMP_0
        PG_DBG_CMP_0 = 0x200748
        PG_DBG_CMP_0_PG_DBG_CMP = 0xffffffff
        PG_DBG_CMP_0_PG_DBG_CMP_OFFSET = 0
        PG_DBG_CMP_0_PG_DBG_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBG_MOD_0
        PG_DBG_MOD_0 = 0x20074c
        PG_DBG_MOD_0_PG_DBG_LC0 = 0x1
        PG_DBG_MOD_0_PG_DBG_LC0_OFFSET = 0
        PG_DBG_MOD_0_PG_DBG_LC0_RESET = 0x0
        PG_DBG_MOD_0_PG_DBG_LC1 = 0x2
        PG_DBG_MOD_0_PG_DBG_LC1_OFFSET = 1
        PG_DBG_MOD_0_PG_DBG_LC1_RESET = 0x0
        PG_DBG_MOD_0_PG_DBG_LC2 = 0x4
        PG_DBG_MOD_0_PG_DBG_LC2_OFFSET = 2
        PG_DBG_MOD_0_PG_DBG_LC2_RESET = 0x0
        PG_DBG_MOD_0_PG_DBG_LC3 = 0x8
        PG_DBG_MOD_0_PG_DBG_LC3_OFFSET = 3
        PG_DBG_MOD_0_PG_DBG_LC3_RESET = 0x0
        PG_DBG_MOD_0_PG_DBG_RPT = 0x10
        PG_DBG_MOD_0_PG_DBG_RPT_OFFSET = 4
        PG_DBG_MOD_0_PG_DBG_RPT_RESET = 0x0
        PG_DBG_MOD_0_PG_DBG_MAT = 0x20
        PG_DBG_MOD_0_PG_DBG_MAT_OFFSET = 5
        PG_DBG_MOD_0_PG_DBG_MAT_RESET = 0x0
        PG_DBG_MOD_0_PG_DBG_REF = 0x40
        PG_DBG_MOD_0_PG_DBG_REF_OFFSET = 6
        PG_DBG_MOD_0_PG_DBG_REF_RESET = 0x0
        PG_DBG_MOD_0_PG_DBG_LVM_CYC = 0x80
        PG_DBG_MOD_0_PG_DBG_LVM_CYC_OFFSET = 7
        PG_DBG_MOD_0_PG_DBG_LVM_CYC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_X_M_0
        PG_DG_MX_COIN_IN_X_M_0 = 0x200a00
        PG_DG_MX_COIN_IN_X_M_0_PG_DG_MX_COIN_IN_X_M = 0x3f
        PG_DG_MX_COIN_IN_X_M_0_PG_DG_MX_COIN_IN_X_M_OFFSET = 0
        PG_DG_MX_COIN_IN_X_M_0_PG_DG_MX_COIN_IN_X_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_Y_M_0
        PG_DG_MX_COIN_IN_Y_M_0 = 0x200a40
        PG_DG_MX_COIN_IN_Y_M_0_PG_DG_MX_COIN_IN_Y_M = 0x3f
        PG_DG_MX_COIN_IN_Y_M_0_PG_DG_MX_COIN_IN_Y_M_OFFSET = 0
        PG_DG_MX_COIN_IN_Y_M_0_PG_DG_MX_COIN_IN_Y_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_IN_J_M_0
        PG_DG_MX_IN_J_M_0 = 0x200b00
        PG_DG_MX_IN_J_M_0_PG_DG_MX_IN_J_M = 0x3f
        PG_DG_MX_IN_J_M_0_PG_DG_MX_IN_J_M_OFFSET = 0
        PG_DG_MX_IN_J_M_0_PG_DG_MX_IN_J_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_IN_K_M_0
        PG_DG_MX_IN_K_M_0 = 0x200c00
        PG_DG_MX_IN_K_M_0_PG_DG_MX_IN_K_M = 0x3f
        PG_DG_MX_IN_K_M_0_PG_DG_MX_IN_K_M_OFFSET = 0
        PG_DG_MX_IN_K_M_0_PG_DG_MX_IN_K_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_MX_M_0
        PG_TP_MX_M_0 = 0x200d00
        PG_TP_MX_M_0_PG_TP_MX_M = 0x3f
        PG_TP_MX_M_0_PG_TP_MX_M_OFFSET = 0
        PG_TP_MX_M_0_PG_TP_MX_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_X_N_0
        PG_DG_MX_COIN_IN_X_N_0 = 0x200d40
        PG_DG_MX_COIN_IN_X_N_0_PG_DG_MX_COIN_IN_X_N = 0x3f
        PG_DG_MX_COIN_IN_X_N_0_PG_DG_MX_COIN_IN_X_N_OFFSET = 0
        PG_DG_MX_COIN_IN_X_N_0_PG_DG_MX_COIN_IN_X_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_Y_N_0
        PG_DG_MX_COIN_IN_Y_N_0 = 0x200d80
        PG_DG_MX_COIN_IN_Y_N_0_PG_DG_MX_COIN_IN_Y_N = 0x3f
        PG_DG_MX_COIN_IN_Y_N_0_PG_DG_MX_COIN_IN_Y_N_OFFSET = 0
        PG_DG_MX_COIN_IN_Y_N_0_PG_DG_MX_COIN_IN_Y_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_IN_J_N_0
        PG_DG_MX_IN_J_N_0 = 0x200e00
        PG_DG_MX_IN_J_N_0_PG_DG_MX_IN_J_N = 0x3f
        PG_DG_MX_IN_J_N_0_PG_DG_MX_IN_J_N_OFFSET = 0
        PG_DG_MX_IN_J_N_0_PG_DG_MX_IN_J_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_IN_K_N_0
        PG_DG_MX_IN_K_N_0 = 0x201000
        PG_DG_MX_IN_K_N_0_PG_DG_MX_IN_K_N = 0x3f
        PG_DG_MX_IN_K_N_0_PG_DG_MX_IN_K_N_OFFSET = 0
        PG_DG_MX_IN_K_N_0_PG_DG_MX_IN_K_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_MX_N_0
        PG_TP_MX_N_0 = 0x201200
        PG_TP_MX_N_0_PG_TP_MX_N = 0x3f
        PG_TP_MX_N_0_PG_TP_MX_N_OFFSET = 0
        PG_TP_MX_N_0_PG_TP_MX_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBM_ADD_MX_0
        PG_DBM_ADD_MX_0 = 0x201300
        PG_DBM_ADD_MX_0_PG_DBM_ADD_MX = 0x3f
        PG_DBM_ADD_MX_0_PG_DBM_ADD_MX_OFFSET = 0
        PG_DBM_ADD_MX_0_PG_DBM_ADD_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBM_ADD_SRC_0
        PG_DBM_ADD_SRC_0 = 0x201400
        PG_DBM_ADD_SRC_0_PG_DBM_ADD_SRC = 0x3
        PG_DBM_ADD_SRC_0_PG_DBM_ADD_SRC_OFFSET = 0
        PG_DBM_ADD_SRC_0_PG_DBM_ADD_SRC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBM_ADD_MIN_0
        PG_DBM_ADD_MIN_0 = 0x201404
        PG_DBM_ADD_MIN_0_PG_DBM_ADD_MIN = 0xffffffff
        PG_DBM_ADD_MIN_0_PG_DBM_ADD_MIN_OFFSET = 0
        PG_DBM_ADD_MIN_0_PG_DBM_ADD_MIN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBM_ADD_MAX_0
        PG_DBM_ADD_MAX_0 = 0x201408
        PG_DBM_ADD_MAX_0_PG_DBM_ADD_MAX = 0xffffffff
        PG_DBM_ADD_MAX_0_PG_DBM_ADD_MAX_OFFSET = 0
        PG_DBM_ADD_MAX_0_PG_DBM_ADD_MAX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCOP_MX_0
        PG_SCOP_MX_0 = 0x20140c
        PG_SCOP_MX_0_PG_SCOP_MX = 0xf
        PG_SCOP_MX_0_PG_SCOP_MX_OFFSET = 0
        PG_SCOP_MX_0_PG_SCOP_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_DBG_SW_CFG_0
        TG_DBG_SW_CFG_0 = 0x201410
        TG_DBG_SW_CFG_0_TG_SW_TIM = 0xf
        TG_DBG_SW_CFG_0_TG_SW_TIM_OFFSET = 0
        TG_DBG_SW_CFG_0_TG_SW_TIM_RESET = 0x0
        TG_DBG_SW_CFG_0_TG_SW_PW = 0xf0
        TG_DBG_SW_CFG_0_TG_SW_PW_OFFSET = 4
        TG_DBG_SW_CFG_0_TG_SW_PW_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_COM_RAM_ADD_CNTR_0
        PG_COM_RAM_ADD_CNTR_0 = 0x201418
        PG_COM_RAM_ADD_CNTR_0_PG_COM_RAM_ADD_CNTR = 0x3ff
        PG_COM_RAM_ADD_CNTR_0_PG_COM_RAM_ADD_CNTR_OFFSET = 0
        PG_COM_RAM_ADD_CNTR_0_PG_COM_RAM_ADD_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_STAT_0
        PG_STAT_0 = 0x201424
        PG_STAT_0_PG_BUSY = 0x1
        PG_STAT_0_PG_BUSY_OFFSET = 0
        PG_STAT_0_PG_BUSY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SET_FLG0_0
        PG_SET_FLG0_0 = 0x201428
        PG_SET_FLG0_0_PG_SET_FLG0 = 0xffffffff
        PG_SET_FLG0_0_PG_SET_FLG0_OFFSET = 0
        PG_SET_FLG0_0_PG_SET_FLG0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SET_FLG1_0
        PG_SET_FLG1_0 = 0x20142c
        PG_SET_FLG1_0_PG_SET_FLG1 = 0xff
        PG_SET_FLG1_0_PG_SET_FLG1_OFFSET = 0
        PG_SET_FLG1_0_PG_SET_FLG1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CLR_FLG0_0
        PG_CLR_FLG0_0 = 0x201430
        PG_CLR_FLG0_0_PG_CLR_FLG0 = 0xffffffff
        PG_CLR_FLG0_0_PG_CLR_FLG0_OFFSET = 0
        PG_CLR_FLG0_0_PG_CLR_FLG0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CLR_FLG1_0
        PG_CLR_FLG1_0 = 0x201434
        PG_CLR_FLG1_0_PG_CLR_FLG1 = 0xff
        PG_CLR_FLG1_0_PG_CLR_FLG1_OFFSET = 0
        PG_CLR_FLG1_0_PG_CLR_FLG1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX0_0
        PG_EM_FF_DAT_MX0_0 = 0x201490
        PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM0_MX0 = 0x3
        PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM0_MX0_OFFSET = 0
        PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM0_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM0_MX0 = 0xc
        PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM0_MX0_OFFSET = 2
        PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM0_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM1_MX0 = 0x30
        PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM1_MX0_OFFSET = 4
        PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM1_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM1_MX0 = 0xc0
        PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM1_MX0_OFFSET = 6
        PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM1_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_M_MX0 = 0x300
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_M_MX0_OFFSET = 8
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_M_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_N_MX0 = 0xc00
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_N_MX0_OFFSET = 10
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_N_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_O_MX0 = 0x3000
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_O_MX0_OFFSET = 12
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_O_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_P_MX0 = 0xc000
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_P_MX0_OFFSET = 14
        PG_EM_FF_DAT_MX0_0_PG_EM_LVM_P_MX0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX1_0
        PG_EM_FF_DAT_MX1_0 = 0x201494
        PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM0_MX1 = 0x3
        PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM0_MX1_OFFSET = 0
        PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM0_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM0_MX1 = 0xc
        PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM0_MX1_OFFSET = 2
        PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM0_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM1_MX1 = 0x30
        PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM1_MX1_OFFSET = 4
        PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM1_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM1_MX1 = 0xc0
        PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM1_MX1_OFFSET = 6
        PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM1_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_M_MX1 = 0x300
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_M_MX1_OFFSET = 8
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_M_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_N_MX1 = 0xc00
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_N_MX1_OFFSET = 10
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_N_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_O_MX1 = 0x3000
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_O_MX1_OFFSET = 12
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_O_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_P_MX1 = 0xc000
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_P_MX1_OFFSET = 14
        PG_EM_FF_DAT_MX1_0_PG_EM_LVM_P_MX1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX2_0
        PG_EM_FF_DAT_MX2_0 = 0x201498
        PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM0_MX2 = 0x3
        PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM0_MX2_OFFSET = 0
        PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM0_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM0_MX2 = 0xc
        PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM0_MX2_OFFSET = 2
        PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM0_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM1_MX2 = 0x30
        PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM1_MX2_OFFSET = 4
        PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM1_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM1_MX2 = 0xc0
        PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM1_MX2_OFFSET = 6
        PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM1_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_M_MX2 = 0x300
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_M_MX2_OFFSET = 8
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_M_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_N_MX2 = 0xc00
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_N_MX2_OFFSET = 10
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_N_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_O_MX2 = 0x3000
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_O_MX2_OFFSET = 12
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_O_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_P_MX2 = 0xc000
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_P_MX2_OFFSET = 14
        PG_EM_FF_DAT_MX2_0_PG_EM_LVM_P_MX2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX3_0
        PG_EM_FF_DAT_MX3_0 = 0x20149c
        PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM0_MX3 = 0x3
        PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM0_MX3_OFFSET = 0
        PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM0_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM0_MX3 = 0xc
        PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM0_MX3_OFFSET = 2
        PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM0_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM1_MX3 = 0x30
        PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM1_MX3_OFFSET = 4
        PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM1_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM1_MX3 = 0xc0
        PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM1_MX3_OFFSET = 6
        PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM1_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_M_MX3 = 0x300
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_M_MX3_OFFSET = 8
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_M_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_N_MX3 = 0xc00
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_N_MX3_OFFSET = 10
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_N_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_O_MX3 = 0x3000
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_O_MX3_OFFSET = 12
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_O_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_P_MX3 = 0xc000
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_P_MX3_OFFSET = 14
        PG_EM_FF_DAT_MX3_0_PG_EM_LVM_P_MX3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX0_0
        PG_EM_FF_ES_MX0_0 = 0x2014a0
        PG_EM_FF_ES_MX0_0_PG_EM_FF_ES_MX0 = 0x1
        PG_EM_FF_ES_MX0_0_PG_EM_FF_ES_MX0_OFFSET = 0
        PG_EM_FF_ES_MX0_0_PG_EM_FF_ES_MX0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX1_0
        PG_EM_FF_ES_MX1_0 = 0x2014a4
        PG_EM_FF_ES_MX1_0_PG_EM_FF_ES_MX1 = 0x1
        PG_EM_FF_ES_MX1_0_PG_EM_FF_ES_MX1_OFFSET = 0
        PG_EM_FF_ES_MX1_0_PG_EM_FF_ES_MX1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX2_0
        PG_EM_FF_ES_MX2_0 = 0x2014a8
        PG_EM_FF_ES_MX2_0_PG_EM_FF_ES_MX2 = 0x1
        PG_EM_FF_ES_MX2_0_PG_EM_FF_ES_MX2_OFFSET = 0
        PG_EM_FF_ES_MX2_0_PG_EM_FF_ES_MX2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX3_0
        PG_EM_FF_ES_MX3_0 = 0x2014ac
        PG_EM_FF_ES_MX3_0_PG_EM_FF_ES_MX3 = 0x1
        PG_EM_FF_ES_MX3_0_PG_EM_FF_ES_MX3_OFFSET = 0
        PG_EM_FF_ES_MX3_0_PG_EM_FF_ES_MX3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_MAIN_DAT_MOD_0
        PG_EM0_MAIN_DAT_MOD_0 = 0x201480
        PG_EM0_MAIN_DAT_MOD_0_PG_EM0_MAIN_DAT_MOD = 0x7
        PG_EM0_MAIN_DAT_MOD_0_PG_EM0_MAIN_DAT_MOD_OFFSET = 0
        PG_EM0_MAIN_DAT_MOD_0_PG_EM0_MAIN_DAT_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_ALT_DAT_MOD_0
        PG_EM0_ALT_DAT_MOD_0 = 0x201484
        PG_EM0_ALT_DAT_MOD_0_PG_EM0_ALT_DAT_MOD = 0x7
        PG_EM0_ALT_DAT_MOD_0_PG_EM0_ALT_DAT_MOD_OFFSET = 0
        PG_EM0_ALT_DAT_MOD_0_PG_EM0_ALT_DAT_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_MAIN_DAT_MOD_0
        PG_EM1_MAIN_DAT_MOD_0 = 0x201488
        PG_EM1_MAIN_DAT_MOD_0_PG_EM1_MAIN_DAT_MOD = 0x7
        PG_EM1_MAIN_DAT_MOD_0_PG_EM1_MAIN_DAT_MOD_OFFSET = 0
        PG_EM1_MAIN_DAT_MOD_0_PG_EM1_MAIN_DAT_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_ALT_DAT_MOD_0
        PG_EM1_ALT_DAT_MOD_0 = 0x20148c
        PG_EM1_ALT_DAT_MOD_0_PG_EM1_ALT_DAT_MOD = 0x7
        PG_EM1_ALT_DAT_MOD_0_PG_EM1_ALT_DAT_MOD_OFFSET = 0
        PG_EM1_ALT_DAT_MOD_0_PG_EM1_ALT_DAT_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_MAIN_ADD_MOD_0
        PG_EM_MAIN_ADD_MOD_0 = 0x2014b8
        PG_EM_MAIN_ADD_MOD_0_PG_EM_MAIN_ADD_MOD = 0x7
        PG_EM_MAIN_ADD_MOD_0_PG_EM_MAIN_ADD_MOD_OFFSET = 0
        PG_EM_MAIN_ADD_MOD_0_PG_EM_MAIN_ADD_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ALT_ADD_MOD_0
        PG_EM_ALT_ADD_MOD_0 = 0x2014bc
        PG_EM_ALT_ADD_MOD_0_PG_EM_ALT_ADD_MOD = 0x7
        PG_EM_ALT_ADD_MOD_0_PG_EM_ALT_ADD_MOD_OFFSET = 0
        PG_EM_ALT_ADD_MOD_0_PG_EM_ALT_ADD_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_OUT_MX_A_0
        TG_OUT_MX_A_0 = 0x2014c0
        TG_OUT_MX_A_0_TG_OUT_MX_A = 0x7
        TG_OUT_MX_A_0_TG_OUT_MX_A_OFFSET = 0
        TG_OUT_MX_A_0_TG_OUT_MX_A_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_OUT_MX_B_0
        TG_OUT_MX_B_0 = 0x2014c4
        TG_OUT_MX_B_0_TG_OUT_MX_B = 0x7
        TG_OUT_MX_B_0_TG_OUT_MX_B_OFFSET = 0
        TG_OUT_MX_B_0_TG_OUT_MX_B_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_OUT_MX_C_0
        TG_OUT_MX_C_0 = 0x2014c8
        TG_OUT_MX_C_0_TG_OUT_MX_C = 0x7
        TG_OUT_MX_C_0_TG_OUT_MX_C_OFFSET = 0
        TG_OUT_MX_C_0_TG_OUT_MX_C_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_OUT_MX_D_0
        TG_OUT_MX_D_0 = 0x2014cc
        TG_OUT_MX_D_0_TG_OUT_MX_D = 0x7
        TG_OUT_MX_D_0_TG_OUT_MX_D_OFFSET = 0
        TG_OUT_MX_D_0_TG_OUT_MX_D_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_SW_M_0
        PG_TP_SW_M_0 = 0x2014dc
        PG_TP_SW_M_0_PG_TP_SW_M = 0x1
        PG_TP_SW_M_0_PG_TP_SW_M_OFFSET = 0
        PG_TP_SW_M_0_PG_TP_SW_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_SW_O_0
        PG_TP_SW_O_0 = 0x2014e0
        PG_TP_SW_O_0_PG_TP_SW_O = 0x1
        PG_TP_SW_O_0_PG_TP_SW_O_OFFSET = 0
        PG_TP_SW_O_0_PG_TP_SW_O_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_SW_N_0
        PG_TP_SW_N_0 = 0x2014e4
        PG_TP_SW_N_0_PG_TP_SW_N = 0x1
        PG_TP_SW_N_0_PG_TP_SW_N_OFFSET = 0
        PG_TP_SW_N_0_PG_TP_SW_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_SW_P_0
        PG_TP_SW_P_0 = 0x2014e8
        PG_TP_SW_P_0_PG_TP_SW_P = 0x1
        PG_TP_SW_P_0_PG_TP_SW_P_OFFSET = 0
        PG_TP_SW_P_0_PG_TP_SW_P_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DEL_MX_0
        PG_DEL_MX_0 = 0x2014ec
        PG_DEL_MX_0_PG_DEL_MX = 0xf
        PG_DEL_MX_0_PG_DEL_MX_OFFSET = 0
        PG_DEL_MX_0_PG_DEL_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_SRC_0
        PG_ECR_ADD_SRC_0 = 0x2014f8
        PG_ECR_ADD_SRC_0_PG_ECR_ADD_SRC = 0x1
        PG_ECR_ADD_SRC_0_PG_ECR_ADD_SRC_OFFSET = 0
        PG_ECR_ADD_SRC_0_PG_ECR_ADD_SRC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_FF_0
        PG_ECR_ADD_FF_0 = 0x201c00
        PG_ECR_ADD_FF_0_PG_ECR_ADD_FF = 0xffffffff
        PG_ECR_ADD_FF_0_PG_ECR_ADD_FF_OFFSET = 0
        PG_ECR_ADD_FF_0_PG_ECR_ADD_FF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MAT_FF_EARLY_0
        PG_MAT_FF_EARLY_0 = 0x218400
        PG_MAT_FF_EARLY_0_PG_MAT_FF_EARLY = 0xffff
        PG_MAT_FF_EARLY_0_PG_MAT_FF_EARLY_OFFSET = 0
        PG_MAT_FF_EARLY_0_PG_MAT_FF_EARLY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MAT_FF_LATE_0
        PG_MAT_FF_LATE_0 = 0x218480
        PG_MAT_FF_LATE_0_PG_MAT_FF_LATE = 0xffff
        PG_MAT_FF_LATE_0_PG_MAT_FF_LATE_OFFSET = 0
        PG_MAT_FF_LATE_0_PG_MAT_FF_LATE_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_A_0
        PG_EM0_DB_FF_A_0 = 0x218800
        PG_EM0_DB_FF_A_0_PG_EM0_DB_FF_A = 0xffffffff
        PG_EM0_DB_FF_A_0_PG_EM0_DB_FF_A_OFFSET = 0
        PG_EM0_DB_FF_A_0_PG_EM0_DB_FF_A_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_AM_0
        PG_EM0_DB_FF_AM_0 = 0x218840
        PG_EM0_DB_FF_AM_0_PG_EM0_DB_FF_AM = 0xffff
        PG_EM0_DB_FF_AM_0_PG_EM0_DB_FF_AM_OFFSET = 0
        PG_EM0_DB_FF_AM_0_PG_EM0_DB_FF_AM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_B_0
        PG_EM0_DB_FF_B_0 = 0x218880
        PG_EM0_DB_FF_B_0_PG_EM0_DB_FF_B = 0xffffffff
        PG_EM0_DB_FF_B_0_PG_EM0_DB_FF_B_OFFSET = 0
        PG_EM0_DB_FF_B_0_PG_EM0_DB_FF_B_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_BM_0
        PG_EM0_DB_FF_BM_0 = 0x2188c0
        PG_EM0_DB_FF_BM_0_PG_EM0_DB_FF_BM = 0xffff
        PG_EM0_DB_FF_BM_0_PG_EM0_DB_FF_BM_OFFSET = 0
        PG_EM0_DB_FF_BM_0_PG_EM0_DB_FF_BM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_C_0
        PG_EM1_DB_FF_C_0 = 0x218900
        PG_EM1_DB_FF_C_0_PG_EM1_DB_FF_C = 0xffffffff
        PG_EM1_DB_FF_C_0_PG_EM1_DB_FF_C_OFFSET = 0
        PG_EM1_DB_FF_C_0_PG_EM1_DB_FF_C_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_CM_0
        PG_EM1_DB_FF_CM_0 = 0x218940
        PG_EM1_DB_FF_CM_0_PG_EM1_DB_FF_CM = 0xffff
        PG_EM1_DB_FF_CM_0_PG_EM1_DB_FF_CM_OFFSET = 0
        PG_EM1_DB_FF_CM_0_PG_EM1_DB_FF_CM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_D_0
        PG_EM1_DB_FF_D_0 = 0x218980
        PG_EM1_DB_FF_D_0_PG_EM1_DB_FF_D = 0xffffffff
        PG_EM1_DB_FF_D_0_PG_EM1_DB_FF_D_OFFSET = 0
        PG_EM1_DB_FF_D_0_PG_EM1_DB_FF_D_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_DM_0
        PG_EM1_DB_FF_DM_0 = 0x2189c0
        PG_EM1_DB_FF_DM_0_PG_EM1_DB_FF_DM = 0xffff
        PG_EM1_DB_FF_DM_0_PG_EM1_DB_FF_DM_OFFSET = 0
        PG_EM1_DB_FF_DM_0_PG_EM1_DB_FF_DM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_ES_0
        PG_EM0_DB_FF_ES_0 = 0x218a00
        PG_EM0_DB_FF_ES_0_PG_EM0_TS = 0xff
        PG_EM0_DB_FF_ES_0_PG_EM0_TS_OFFSET = 0
        PG_EM0_DB_FF_ES_0_PG_EM0_TS_RESET = 0x0
        PG_EM0_DB_FF_ES_0_PG_EM0_FS = 0xff00
        PG_EM0_DB_FF_ES_0_PG_EM0_FS_OFFSET = 8
        PG_EM0_DB_FF_ES_0_PG_EM0_FS_RESET = 0x0
        PG_EM0_DB_FF_ES_0_PG_EM0_STV = 0x10000
        PG_EM0_DB_FF_ES_0_PG_EM0_STV_OFFSET = 16
        PG_EM0_DB_FF_ES_0_PG_EM0_STV_RESET = 0x0
        PG_EM0_DB_FF_ES_0_PG_EM0_IGNF = 0x20000
        PG_EM0_DB_FF_ES_0_PG_EM0_IGNF_OFFSET = 17
        PG_EM0_DB_FF_ES_0_PG_EM0_IGNF_RESET = 0x0
        PG_EM0_DB_FF_ES_0_PG_EM0_SCOP = 0x40000
        PG_EM0_DB_FF_ES_0_PG_EM0_SCOP_OFFSET = 18
        PG_EM0_DB_FF_ES_0_PG_EM0_SCOP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_ES_0
        PG_EM1_DB_FF_ES_0 = 0x218a40
        PG_EM1_DB_FF_ES_0_PG_EM1_TS = 0xff
        PG_EM1_DB_FF_ES_0_PG_EM1_TS_OFFSET = 0
        PG_EM1_DB_FF_ES_0_PG_EM1_TS_RESET = 0x0
        PG_EM1_DB_FF_ES_0_PG_EM1_FS = 0xff00
        PG_EM1_DB_FF_ES_0_PG_EM1_FS_OFFSET = 8
        PG_EM1_DB_FF_ES_0_PG_EM1_FS_RESET = 0x0
        PG_EM1_DB_FF_ES_0_PG_EM1_STV = 0x10000
        PG_EM1_DB_FF_ES_0_PG_EM1_STV_OFFSET = 16
        PG_EM1_DB_FF_ES_0_PG_EM1_STV_RESET = 0x0
        PG_EM1_DB_FF_ES_0_PG_EM1_IGNF = 0x20000
        PG_EM1_DB_FF_ES_0_PG_EM1_IGNF_OFFSET = 17
        PG_EM1_DB_FF_ES_0_PG_EM1_IGNF_RESET = 0x0
        PG_EM1_DB_FF_ES_0_PG_EM1_SCOP = 0x40000
        PG_EM1_DB_FF_ES_0_PG_EM1_SCOP_OFFSET = 18
        PG_EM1_DB_FF_ES_0_PG_EM1_SCOP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_STOP_COND_0
        PG_STOP_COND_0 = 0x2014d0
        PG_STOP_COND_0_PG_STOP_URAM = 0x1
        PG_STOP_COND_0_PG_STOP_URAM_OFFSET = 0
        PG_STOP_COND_0_PG_STOP_URAM_RESET = 0x0
        PG_STOP_COND_0_PG_STOP_BRA = 0x2
        PG_STOP_COND_0_PG_STOP_BRA_OFFSET = 1
        PG_STOP_COND_0_PG_STOP_BRA_RESET = 0x0
        PG_STOP_COND_0_PG_STOP_NO_BRA = 0x4
        PG_STOP_COND_0_PG_STOP_NO_BRA_OFFSET = 2
        PG_STOP_COND_0_PG_STOP_NO_BRA_RESET = 0x0
        PG_STOP_COND_0_PG_STOP_CYC = 0x8
        PG_STOP_COND_0_PG_STOP_CYC_OFFSET = 3
        PG_STOP_COND_0_PG_STOP_CYC_RESET = 0x0
        PG_STOP_COND_0_PG_STOP_FAIL = 0x10
        PG_STOP_COND_0_PG_STOP_FAIL_OFFSET = 4
        PG_STOP_COND_0_PG_STOP_FAIL_RESET = 0x0
        PG_STOP_COND_0_PG_STOP_MAT = 0x20
        PG_STOP_COND_0_PG_STOP_MAT_OFFSET = 5
        PG_STOP_COND_0_PG_STOP_MAT_RESET = 0x0
        PG_STOP_COND_0_PG_STOP_MD = 0x40
        PG_STOP_COND_0_PG_STOP_MD_OFFSET = 6
        PG_STOP_COND_0_PG_STOP_MD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BRA_COND0_0
        PG_BRA_COND0_0 = 0x2014d4
        PG_BRA_COND0_0_PG_BRA_SF = 0x1
        PG_BRA_COND0_0_PG_BRA_SF_OFFSET = 0
        PG_BRA_COND0_0_PG_BRA_SF_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_PF = 0x2
        PG_BRA_COND0_0_PG_BRA_PF_OFFSET = 1
        PG_BRA_COND0_0_PG_BRA_PF_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_LC0 = 0x4
        PG_BRA_COND0_0_PG_BRA_LC0_OFFSET = 2
        PG_BRA_COND0_0_PG_BRA_LC0_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_LC1 = 0x8
        PG_BRA_COND0_0_PG_BRA_LC1_OFFSET = 3
        PG_BRA_COND0_0_PG_BRA_LC1_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_LC2 = 0x10
        PG_BRA_COND0_0_PG_BRA_LC2_OFFSET = 4
        PG_BRA_COND0_0_PG_BRA_LC2_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_LC3 = 0x20
        PG_BRA_COND0_0_PG_BRA_LC3_OFFSET = 5
        PG_BRA_COND0_0_PG_BRA_LC3_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_CG = 0x40
        PG_BRA_COND0_0_PG_BRA_CG_OFFSET = 6
        PG_BRA_COND0_0_PG_BRA_CG_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_FLG = 0x80
        PG_BRA_COND0_0_PG_BRA_FLG_OFFSET = 7
        PG_BRA_COND0_0_PG_BRA_FLG_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_LVM = 0x100
        PG_BRA_COND0_0_PG_BRA_LVM_OFFSET = 8
        PG_BRA_COND0_0_PG_BRA_LVM_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_MAT = 0x200
        PG_BRA_COND0_0_PG_BRA_MAT_OFFSET = 9
        PG_BRA_COND0_0_PG_BRA_MAT_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_ANC_BZ = 0x400
        PG_BRA_COND0_0_PG_BRA_ANC_BZ_OFFSET = 10
        PG_BRA_COND0_0_PG_BRA_ANC_BZ_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_DRAM_BZ = 0x800
        PG_BRA_COND0_0_PG_BRA_DRAM_BZ_OFFSET = 11
        PG_BRA_COND0_0_PG_BRA_DRAM_BZ_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_EM0_ECR = 0x1000
        PG_BRA_COND0_0_PG_BRA_EM0_ECR_OFFSET = 12
        PG_BRA_COND0_0_PG_BRA_EM0_ECR_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_EM1_ECR = 0x2000
        PG_BRA_COND0_0_PG_BRA_EM1_ECR_OFFSET = 13
        PG_BRA_COND0_0_PG_BRA_EM1_ECR_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_BLK0 = 0x4000
        PG_BRA_COND0_0_PG_BRA_BLK0_OFFSET = 14
        PG_BRA_COND0_0_PG_BRA_BLK0_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_BLK1 = 0x8000
        PG_BRA_COND0_0_PG_BRA_BLK1_OFFSET = 15
        PG_BRA_COND0_0_PG_BRA_BLK1_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_SF = 0x10000
        PG_BRA_COND0_0_PG_BRA_NO_SF_OFFSET = 16
        PG_BRA_COND0_0_PG_BRA_NO_SF_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_PF = 0x20000
        PG_BRA_COND0_0_PG_BRA_NO_PF_OFFSET = 17
        PG_BRA_COND0_0_PG_BRA_NO_PF_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_LC0 = 0x40000
        PG_BRA_COND0_0_PG_BRA_NO_LC0_OFFSET = 18
        PG_BRA_COND0_0_PG_BRA_NO_LC0_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_LC1 = 0x80000
        PG_BRA_COND0_0_PG_BRA_NO_LC1_OFFSET = 19
        PG_BRA_COND0_0_PG_BRA_NO_LC1_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_LC2 = 0x100000
        PG_BRA_COND0_0_PG_BRA_NO_LC2_OFFSET = 20
        PG_BRA_COND0_0_PG_BRA_NO_LC2_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_LC3 = 0x200000
        PG_BRA_COND0_0_PG_BRA_NO_LC3_OFFSET = 21
        PG_BRA_COND0_0_PG_BRA_NO_LC3_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_CG = 0x400000
        PG_BRA_COND0_0_PG_BRA_NO_CG_OFFSET = 22
        PG_BRA_COND0_0_PG_BRA_NO_CG_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_FLG = 0x800000
        PG_BRA_COND0_0_PG_BRA_NO_FLG_OFFSET = 23
        PG_BRA_COND0_0_PG_BRA_NO_FLG_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_LVM = 0x1000000
        PG_BRA_COND0_0_PG_BRA_NO_LVM_OFFSET = 24
        PG_BRA_COND0_0_PG_BRA_NO_LVM_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_MAT = 0x2000000
        PG_BRA_COND0_0_PG_BRA_NO_MAT_OFFSET = 25
        PG_BRA_COND0_0_PG_BRA_NO_MAT_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_ANC_BZ = 0x4000000
        PG_BRA_COND0_0_PG_BRA_NO_ANC_BZ_OFFSET = 26
        PG_BRA_COND0_0_PG_BRA_NO_ANC_BZ_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_DRAM_BZ = 0x8000000
        PG_BRA_COND0_0_PG_BRA_NO_DRAM_BZ_OFFSET = 27
        PG_BRA_COND0_0_PG_BRA_NO_DRAM_BZ_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_EM0_ECR = 0x10000000
        PG_BRA_COND0_0_PG_BRA_NO_EM0_ECR_OFFSET = 28
        PG_BRA_COND0_0_PG_BRA_NO_EM0_ECR_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_EM1_ECR = 0x20000000
        PG_BRA_COND0_0_PG_BRA_NO_EM1_ECR_OFFSET = 29
        PG_BRA_COND0_0_PG_BRA_NO_EM1_ECR_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_BLK0 = 0x40000000
        PG_BRA_COND0_0_PG_BRA_NO_BLK0_OFFSET = 30
        PG_BRA_COND0_0_PG_BRA_NO_BLK0_RESET = 0x0
        PG_BRA_COND0_0_PG_BRA_NO_BLK1 = 0x80000000
        PG_BRA_COND0_0_PG_BRA_NO_BLK1_OFFSET = 31
        PG_BRA_COND0_0_PG_BRA_NO_BLK1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BRA_COND1_0
        PG_BRA_COND1_0 = 0x21c03c
        PG_BRA_COND1_0_PG_BRA_MDF = 0x1
        PG_BRA_COND1_0_PG_BRA_MDF_OFFSET = 0
        PG_BRA_COND1_0_PG_BRA_MDF_RESET = 0x0
        PG_BRA_COND1_0_PG_BRA_NO_MDF = 0x2
        PG_BRA_COND1_0_PG_BRA_NO_MDF_OFFSET = 1
        PG_BRA_COND1_0_PG_BRA_NO_MDF_RESET = 0x0
        PG_BRA_COND1_0_PG_BRA_INV = 0x4
        PG_BRA_COND1_0_PG_BRA_INV_OFFSET = 2
        PG_BRA_COND1_0_PG_BRA_INV_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_MX_0
        PG_ECR_ADD_MX_0 = 0x201500
        PG_ECR_ADD_MX_0_PG_ECR_ADD_MX = 0x3f
        PG_ECR_ADD_MX_0_PG_ECR_ADD_MX_OFFSET = 0
        PG_ECR_ADD_MX_0_PG_ECR_ADD_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_MA_0
        PG_SCR_RAM_MA_0 = 0x204000
        PG_SCR_RAM_MA_0_PG_SCR_RAM_MA = 0x3ff
        PG_SCR_RAM_MA_0_PG_SCR_RAM_MA_OFFSET = 0
        PG_SCR_RAM_MA_0_PG_SCR_RAM_MA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_MB_0
        PG_SCR_RAM_MB_0 = 0x205000
        PG_SCR_RAM_MB_0_PG_SCR_RAM_MB = 0x3ff
        PG_SCR_RAM_MB_0_PG_SCR_RAM_MB_OFFSET = 0
        PG_SCR_RAM_MB_0_PG_SCR_RAM_MB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_MC_0
        PG_SCR_RAM_MC_0 = 0x206000
        PG_SCR_RAM_MC_0_PG_SCR_RAM_MC = 0x3ff
        PG_SCR_RAM_MC_0_PG_SCR_RAM_MC_OFFSET = 0
        PG_SCR_RAM_MC_0_PG_SCR_RAM_MC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_NA_0
        PG_SCR_RAM_NA_0 = 0x207000
        PG_SCR_RAM_NA_0_PG_SCR_RAM_NA = 0x3ff
        PG_SCR_RAM_NA_0_PG_SCR_RAM_NA_OFFSET = 0
        PG_SCR_RAM_NA_0_PG_SCR_RAM_NA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_NB_0
        PG_SCR_RAM_NB_0 = 0x208000
        PG_SCR_RAM_NB_0_PG_SCR_RAM_NB = 0x3ff
        PG_SCR_RAM_NB_0_PG_SCR_RAM_NB_OFFSET = 0
        PG_SCR_RAM_NB_0_PG_SCR_RAM_NB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_NC_0
        PG_SCR_RAM_NC_0 = 0x209000
        PG_SCR_RAM_NC_0_PG_SCR_RAM_NC = 0x3ff
        PG_SCR_RAM_NC_0_PG_SCR_RAM_NC_OFFSET = 0
        PG_SCR_RAM_NC_0_PG_SCR_RAM_NC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_PER_RAM_0
        TG_PER_RAM_0 = 0x20c000
        TG_PER_RAM_0_TG_PER_RAM = 0xffffff
        TG_PER_RAM_0_TG_PER_RAM_OFFSET = 0
        TG_PER_RAM_0_TG_PER_RAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_PER_EXP_RAM_0
        TG_PER_EXP_RAM_0 = 0x21c400
        TG_PER_EXP_RAM_0_TG_PER_EXP_RAM = 0xffffffff
        TG_PER_EXP_RAM_0_TG_PER_EXP_RAM_OFFSET = 0
        TG_PER_EXP_RAM_0_TG_PER_EXP_RAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_RAM0_M_0
        PG_TP_RAM0_M_0 = 0x20c400
        PG_TP_RAM0_M_0_PG_TP_RAM0_M = 0x3ffff
        PG_TP_RAM0_M_0_PG_TP_RAM0_M_OFFSET = 0
        PG_TP_RAM0_M_0_PG_TP_RAM0_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_RAM1_M_0
        PG_TP_RAM1_M_0 = 0x20c800
        PG_TP_RAM1_M_0_PG_TP_RAM1_M = 0x3ffff
        PG_TP_RAM1_M_0_PG_TP_RAM1_M_OFFSET = 0
        PG_TP_RAM1_M_0_PG_TP_RAM1_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_RAM0_N_0
        PG_TP_RAM0_N_0 = 0x20cc00
        PG_TP_RAM0_N_0_PG_TP_RAM0_N = 0x3ffff
        PG_TP_RAM0_N_0_PG_TP_RAM0_N_OFFSET = 0
        PG_TP_RAM0_N_0_PG_TP_RAM0_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_RAM1_N_0
        PG_TP_RAM1_N_0 = 0x20d400
        PG_TP_RAM1_N_0_PG_TP_RAM1_N = 0x3ffff
        PG_TP_RAM1_N_0_PG_TP_RAM1_N_OFFSET = 0
        PG_TP_RAM1_N_0_PG_TP_RAM1_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM0_M_0
        PG_DG_RAM0_M_0 = 0x210500
        PG_DG_RAM0_M_0_PG_DG_RAM0_M = 0x3ffff
        PG_DG_RAM0_M_0_PG_DG_RAM0_M_OFFSET = 0
        PG_DG_RAM0_M_0_PG_DG_RAM0_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM1_M_0
        PG_DG_RAM1_M_0 = 0x210600
        PG_DG_RAM1_M_0_PG_DG_RAM1_M = 0x3ffff
        PG_DG_RAM1_M_0_PG_DG_RAM1_M_OFFSET = 0
        PG_DG_RAM1_M_0_PG_DG_RAM1_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM2_M_0
        PG_DG_RAM2_M_0 = 0x210700
        PG_DG_RAM2_M_0_PG_DG_RAM2_M = 0x3ffff
        PG_DG_RAM2_M_0_PG_DG_RAM2_M_OFFSET = 0
        PG_DG_RAM2_M_0_PG_DG_RAM2_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM3_M_0
        PG_DG_RAM3_M_0 = 0x210800
        PG_DG_RAM3_M_0_PG_DG_RAM3_M = 0x3ffff
        PG_DG_RAM3_M_0_PG_DG_RAM3_M_OFFSET = 0
        PG_DG_RAM3_M_0_PG_DG_RAM3_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM4_M_0
        PG_DG_RAM4_M_0 = 0x210900
        PG_DG_RAM4_M_0_PG_DG_RAM4_M = 0x3ffff
        PG_DG_RAM4_M_0_PG_DG_RAM4_M_OFFSET = 0
        PG_DG_RAM4_M_0_PG_DG_RAM4_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM5_M_0
        PG_DG_RAM5_M_0 = 0x210a00
        PG_DG_RAM5_M_0_PG_DG_RAM5_M = 0x3ffff
        PG_DG_RAM5_M_0_PG_DG_RAM5_M_OFFSET = 0
        PG_DG_RAM5_M_0_PG_DG_RAM5_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM6_M_0
        PG_DG_RAM6_M_0 = 0x210b00
        PG_DG_RAM6_M_0_PG_ALU_FUNC_M = 0x6000
        PG_DG_RAM6_M_0_PG_ALU_FUNC_M_OFFSET = 13
        PG_DG_RAM6_M_0_PG_ALU_FUNC_M_RESET = 0x0
        PG_DG_RAM6_M_0_PG_SHFT_SEL_M = 0x78000
        PG_DG_RAM6_M_0_PG_SHFT_SEL_M_OFFSET = 15
        PG_DG_RAM6_M_0_PG_SHFT_SEL_M_RESET = 0x0
        PG_DG_RAM6_M_0_PG_DG_OUT_M = 0x300000
        PG_DG_RAM6_M_0_PG_DG_OUT_M_OFFSET = 20
        PG_DG_RAM6_M_0_PG_DG_OUT_M_RESET = 0x0
        PG_DG_RAM6_M_0_PG_DBM_SEL1_M = 0xc00000
        PG_DG_RAM6_M_0_PG_DBM_SEL1_M_OFFSET = 22
        PG_DG_RAM6_M_0_PG_DBM_SEL1_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM7_M_0
        PG_DG_RAM7_M_0 = 0x210c00
        PG_DG_RAM7_M_0_PG_DG_RAM7_M = 0x3ffff
        PG_DG_RAM7_M_0_PG_DG_RAM7_M_OFFSET = 0
        PG_DG_RAM7_M_0_PG_DG_RAM7_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM8_M_0
        PG_DG_RAM8_M_0 = 0x210d00
        PG_DG_RAM8_M_0_PG_DG_RAM8_M = 0x3ffff
        PG_DG_RAM8_M_0_PG_DG_RAM8_M_OFFSET = 0
        PG_DG_RAM8_M_0_PG_DG_RAM8_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM0_N_0
        PG_DG_RAM0_N_0 = 0x210e00
        PG_DG_RAM0_N_0_PG_DG_RAM0_N = 0x3ffff
        PG_DG_RAM0_N_0_PG_DG_RAM0_N_OFFSET = 0
        PG_DG_RAM0_N_0_PG_DG_RAM0_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM1_N_0
        PG_DG_RAM1_N_0 = 0x210f00
        PG_DG_RAM1_N_0_PG_DG_RAM1_N = 0x3ffff
        PG_DG_RAM1_N_0_PG_DG_RAM1_N_OFFSET = 0
        PG_DG_RAM1_N_0_PG_DG_RAM1_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM2_N_0
        PG_DG_RAM2_N_0 = 0x211000
        PG_DG_RAM2_N_0_PG_DG_RAM2_N = 0x3ffff
        PG_DG_RAM2_N_0_PG_DG_RAM2_N_OFFSET = 0
        PG_DG_RAM2_N_0_PG_DG_RAM2_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM3_N_0
        PG_DG_RAM3_N_0 = 0x211100
        PG_DG_RAM3_N_0_PG_DG_RAM3_N = 0x3ffff
        PG_DG_RAM3_N_0_PG_DG_RAM3_N_OFFSET = 0
        PG_DG_RAM3_N_0_PG_DG_RAM3_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM4_N_0
        PG_DG_RAM4_N_0 = 0x211200
        PG_DG_RAM4_N_0_PG_DG_RAM4_N = 0x3ffff
        PG_DG_RAM4_N_0_PG_DG_RAM4_N_OFFSET = 0
        PG_DG_RAM4_N_0_PG_DG_RAM4_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM5_N_0
        PG_DG_RAM5_N_0 = 0x211300
        PG_DG_RAM5_N_0_PG_DG_RAM5_N = 0x3ffff
        PG_DG_RAM5_N_0_PG_DG_RAM5_N_OFFSET = 0
        PG_DG_RAM5_N_0_PG_DG_RAM5_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM6_N_0
        PG_DG_RAM6_N_0 = 0x211400
        PG_DG_RAM6_N_0_PG_ALU_FUNC_N = 0x6000
        PG_DG_RAM6_N_0_PG_ALU_FUNC_N_OFFSET = 13
        PG_DG_RAM6_N_0_PG_ALU_FUNC_N_RESET = 0x0
        PG_DG_RAM6_N_0_PG_SHFT_SEL_N = 0x78000
        PG_DG_RAM6_N_0_PG_SHFT_SEL_N_OFFSET = 15
        PG_DG_RAM6_N_0_PG_SHFT_SEL_N_RESET = 0x0
        PG_DG_RAM6_N_0_PG_DG_OUT_N = 0x300000
        PG_DG_RAM6_N_0_PG_DG_OUT_N_OFFSET = 20
        PG_DG_RAM6_N_0_PG_DG_OUT_N_RESET = 0x0
        PG_DG_RAM6_N_0_PG_DBM_SEL1_N = 0xc00000
        PG_DG_RAM6_N_0_PG_DBM_SEL1_N_OFFSET = 22
        PG_DG_RAM6_N_0_PG_DBM_SEL1_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM7_N_0
        PG_DG_RAM7_N_0 = 0x211500
        PG_DG_RAM7_N_0_PG_DG_RAM7_N = 0x3ffff
        PG_DG_RAM7_N_0_PG_DG_RAM7_N_OFFSET = 0
        PG_DG_RAM7_N_0_PG_DG_RAM7_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM8_N_0
        PG_DG_RAM8_N_0 = 0x211600
        PG_DG_RAM8_N_0_PG_DG_RAM8_N = 0x3ffff
        PG_DG_RAM8_N_0_PG_DG_RAM8_N_OFFSET = 0
        PG_DG_RAM8_N_0_PG_DG_RAM8_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_RAM_ALL_0
        PG_HST_RAM_ALL_0 = 0x27c000
        PG_HST_RAM_ALL_0_PG_HST_RAM_ALL = 0xffffffff
        PG_HST_RAM_ALL_0_PG_HST_RAM_ALL_OFFSET = 0
        PG_HST_RAM_ALL_0_PG_HST_RAM_ALL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_CYC_CNTR_0
        PG_HST_CYC_CNTR_0 = 0x27c100
        PG_HST_CYC_CNTR_0_PG_HST_CYC_CNTR = 0xffffffff
        PG_HST_CYC_CNTR_0_PG_HST_CYC_CNTR_OFFSET = 0
        PG_HST_CYC_CNTR_0_PG_HST_CYC_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LC0_0
        PG_HST_LC0_0 = 0x27c200
        PG_HST_LC0_0_PG_HST_LC0 = 0xffffffff
        PG_HST_LC0_0_PG_HST_LC0_OFFSET = 0
        PG_HST_LC0_0_PG_HST_LC0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LC1_0
        PG_HST_LC1_0 = 0x27c300
        PG_HST_LC1_0_PG_HST_LC1 = 0xffffffff
        PG_HST_LC1_0_PG_HST_LC1_OFFSET = 0
        PG_HST_LC1_0_PG_HST_LC1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LC2_0
        PG_HST_LC2_0 = 0x27c400
        PG_HST_LC2_0_PG_HST_LC2 = 0xffffffff
        PG_HST_LC2_0_PG_HST_LC2_OFFSET = 0
        PG_HST_LC2_0_PG_HST_LC2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LC3_0
        PG_HST_LC3_0 = 0x27c500
        PG_HST_LC3_0_PG_HST_LC3 = 0xffffffff
        PG_HST_LC3_0_PG_HST_LC3_OFFSET = 0
        PG_HST_LC3_0_PG_HST_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_RPT_0
        PG_HST_RPT_0 = 0x27c600
        PG_HST_RPT_0_PG_HST_RPT = 0xffffffff
        PG_HST_RPT_0_PG_HST_RPT_OFFSET = 0
        PG_HST_RPT_0_PG_HST_RPT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_REF_0
        PG_HST_REF_0 = 0x27c700
        PG_HST_REF_0_PG_HST_REF_CNTR = 0xffff
        PG_HST_REF_0_PG_HST_REF_CNTR_OFFSET = 0
        PG_HST_REF_0_PG_HST_REF_CNTR_RESET = 0x0
        PG_HST_REF_0_PG_HST_DEAD_DUT = 0xff0000
        PG_HST_REF_0_PG_HST_DEAD_DUT_OFFSET = 16
        PG_HST_REF_0_PG_HST_DEAD_DUT_RESET = 0x0
        PG_HST_REF_0_PG_HST_DUT_FAIL = 0xff000000
        PG_HST_REF_0_PG_HST_DUT_FAIL_OFFSET = 24
        PG_HST_REF_0_PG_HST_DUT_FAIL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LVM_ADD_0
        PG_HST_LVM_ADD_0 = 0x27c800
        PG_HST_LVM_ADD_0_PG_HST_LVM_ADD = 0xffffffff
        PG_HST_LVM_ADD_0_PG_HST_LVM_ADD_OFFSET = 0
        PG_HST_LVM_ADD_0_PG_HST_LVM_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LVM_CYC_0
        PG_HST_LVM_CYC_0 = 0x27ca00
        PG_HST_LVM_CYC_0_PG_HST_LVM_CYC = 0xffffffff
        PG_HST_LVM_CYC_0_PG_HST_LVM_CYC_OFFSET = 0
        PG_HST_LVM_CYC_0_PG_HST_LVM_CYC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LC0_0
        PG_ERL_FF_LC0_0 = 0x280080
        PG_ERL_FF_LC0_0_PG_ERL_FF_LC0 = 0xffffffff
        PG_ERL_FF_LC0_0_PG_ERL_FF_LC0_OFFSET = 0
        PG_ERL_FF_LC0_0_PG_ERL_FF_LC0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LC1_0
        PG_ERL_FF_LC1_0 = 0x280100
        PG_ERL_FF_LC1_0_PG_ERL_FF_LC1 = 0xffffffff
        PG_ERL_FF_LC1_0_PG_ERL_FF_LC1_OFFSET = 0
        PG_ERL_FF_LC1_0_PG_ERL_FF_LC1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LC2_0
        PG_ERL_FF_LC2_0 = 0x280180
        PG_ERL_FF_LC2_0_PG_ERL_FF_LC2 = 0xffffffff
        PG_ERL_FF_LC2_0_PG_ERL_FF_LC2_OFFSET = 0
        PG_ERL_FF_LC2_0_PG_ERL_FF_LC2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LC3_0
        PG_ERL_FF_LC3_0 = 0x280200
        PG_ERL_FF_LC3_0_PG_ERL_FF_LC3 = 0xffffffff
        PG_ERL_FF_LC3_0_PG_ERL_FF_LC3_OFFSET = 0
        PG_ERL_FF_LC3_0_PG_ERL_FF_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_RPT_0
        PG_ERL_FF_RPT_0 = 0x280280
        PG_ERL_FF_RPT_0_PG_ERL_FF_RPT = 0xffffffff
        PG_ERL_FF_RPT_0_PG_ERL_FF_RPT_OFFSET = 0
        PG_ERL_FF_RPT_0_PG_ERL_FF_RPT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_REF_0
        PG_ERL_FF_REF_0 = 0x280300
        PG_ERL_FF_REF_0_PG_ERL_FF_REF = 0xffffffff
        PG_ERL_FF_REF_0_PG_ERL_FF_REF_OFFSET = 0
        PG_ERL_FF_REF_0_PG_ERL_FF_REF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LVM_ADD_0
        PG_ERL_FF_LVM_ADD_0 = 0x280380
        PG_ERL_FF_LVM_ADD_0_PG_ERL_FF_LVM_ADD = 0xffffffff
        PG_ERL_FF_LVM_ADD_0_PG_ERL_FF_LVM_ADD_OFFSET = 0
        PG_ERL_FF_LVM_ADD_0_PG_ERL_FF_LVM_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LVM_CYC_0
        PG_ERL_FF_LVM_CYC_0 = 0x280400
        PG_ERL_FF_LVM_CYC_0_PG_ERL_FF_LVM_CYC = 0xffffffff
        PG_ERL_FF_LVM_CYC_0_PG_ERL_FF_LVM_CYC_OFFSET = 0
        PG_ERL_FF_LVM_CYC_0_PG_ERL_FF_LVM_CYC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_MAT_URAM_0
        PG_ERL_FF_MAT_URAM_0 = 0x280480
        PG_ERL_FF_MAT_URAM_0_PG_ERL_FF_MAT_URAM = 0xffffffff
        PG_ERL_FF_MAT_URAM_0_PG_ERL_FF_MAT_URAM_OFFSET = 0
        PG_ERL_FF_MAT_URAM_0_PG_ERL_FF_MAT_URAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_CYC_CNTR_0
        PG_LT_FF_CYC_CNTR_0 = 0x284000
        PG_LT_FF_CYC_CNTR_0_PG_LT_FF_CYC_CNTR = 0xffffffff
        PG_LT_FF_CYC_CNTR_0_PG_LT_FF_CYC_CNTR_OFFSET = 0
        PG_LT_FF_CYC_CNTR_0_PG_LT_FF_CYC_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LC0_0
        PG_LT_FF_LC0_0 = 0x284100
        PG_LT_FF_LC0_0_PG_LT_FF_LC0 = 0xffffffff
        PG_LT_FF_LC0_0_PG_LT_FF_LC0_OFFSET = 0
        PG_LT_FF_LC0_0_PG_LT_FF_LC0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LC1_0
        PG_LT_FF_LC1_0 = 0x284200
        PG_LT_FF_LC1_0_PG_LT_FF_LC1 = 0xffffffff
        PG_LT_FF_LC1_0_PG_LT_FF_LC1_OFFSET = 0
        PG_LT_FF_LC1_0_PG_LT_FF_LC1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LC2_0
        PG_LT_FF_LC2_0 = 0x284300
        PG_LT_FF_LC2_0_PG_LT_FF_LC2 = 0xffffffff
        PG_LT_FF_LC2_0_PG_LT_FF_LC2_OFFSET = 0
        PG_LT_FF_LC2_0_PG_LT_FF_LC2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LC3_0
        PG_LT_FF_LC3_0 = 0x284400
        PG_LT_FF_LC3_0_PG_LT_FF_LC3 = 0xffffffff
        PG_LT_FF_LC3_0_PG_LT_FF_LC3_OFFSET = 0
        PG_LT_FF_LC3_0_PG_LT_FF_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_RPT_0
        PG_LT_FF_RPT_0 = 0x284500
        PG_LT_FF_RPT_0_PG_LT_FF_RPT = 0xffffffff
        PG_LT_FF_RPT_0_PG_LT_FF_RPT_OFFSET = 0
        PG_LT_FF_RPT_0_PG_LT_FF_RPT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_REF_0
        PG_LT_FF_REF_0 = 0x284600
        PG_LT_FF_REF_0_PG_LT_FF_REF = 0xffffffff
        PG_LT_FF_REF_0_PG_LT_FF_REF_OFFSET = 0
        PG_LT_FF_REF_0_PG_LT_FF_REF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LVM_ADD_0
        PG_LT_FF_LVM_ADD_0 = 0x284700
        PG_LT_FF_LVM_ADD_0_PG_LT_FF_LVM_ADD = 0xffffffff
        PG_LT_FF_LVM_ADD_0_PG_LT_FF_LVM_ADD_OFFSET = 0
        PG_LT_FF_LVM_ADD_0_PG_LT_FF_LVM_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LVM_CYC_0
        PG_LT_FF_LVM_CYC_0 = 0x284800
        PG_LT_FF_LVM_CYC_0_PG_LT_FF_LVM_CYC = 0xffffffff
        PG_LT_FF_LVM_CYC_0_PG_LT_FF_LVM_CYC_OFFSET = 0
        PG_LT_FF_LVM_CYC_0_PG_LT_FF_LVM_CYC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_MAT_URAM_0
        PG_LT_FF_MAT_URAM_0 = 0x284900
        PG_LT_FF_MAT_URAM_0_PG_LT_FF_MAT_URAM = 0xffffffff
        PG_LT_FF_MAT_URAM_0_PG_LT_FF_MAT_URAM_OFFSET = 0
        PG_LT_FF_MAT_URAM_0_PG_LT_FF_MAT_URAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT0_0
        PG_LT_FF_DAT0_0 = 0x284a00
        PG_LT_FF_DAT0_0_PG_LT_FF_DAT0 = 0xffffffff
        PG_LT_FF_DAT0_0_PG_LT_FF_DAT0_OFFSET = 0
        PG_LT_FF_DAT0_0_PG_LT_FF_DAT0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT1_0
        PG_LT_FF_DAT1_0 = 0x284b00
        PG_LT_FF_DAT1_0_PG_LT_FF_DAT1 = 0xffffffff
        PG_LT_FF_DAT1_0_PG_LT_FF_DAT1_OFFSET = 0
        PG_LT_FF_DAT1_0_PG_LT_FF_DAT1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT2_0
        PG_LT_FF_DAT2_0 = 0x284c00
        PG_LT_FF_DAT2_0_PG_LT_FF_DAT2 = 0xffffffff
        PG_LT_FF_DAT2_0_PG_LT_FF_DAT2_OFFSET = 0
        PG_LT_FF_DAT2_0_PG_LT_FF_DAT2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT3_0
        PG_LT_FF_DAT3_0 = 0x284d00
        PG_LT_FF_DAT3_0_PG_LT_FF_DAT3 = 0xffffffff
        PG_LT_FF_DAT3_0_PG_LT_FF_DAT3_OFFSET = 0
        PG_LT_FF_DAT3_0_PG_LT_FF_DAT3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT4_0
        PG_LT_FF_DAT4_0 = 0x284e00
        PG_LT_FF_DAT4_0_PG_LT_FF_DAT4 = 0xffffffff
        PG_LT_FF_DAT4_0_PG_LT_FF_DAT4_OFFSET = 0
        PG_LT_FF_DAT4_0_PG_LT_FF_DAT4_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_COM_RAM0_0
        PG_COM_RAM0_0 = 0x214000
        PG_COM_RAM0_0_PG_COM_RAM0 = 0xffffffff
        PG_COM_RAM0_0_PG_COM_RAM0_OFFSET = 0
        PG_COM_RAM0_0_PG_COM_RAM0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_COM_RAM1_0
        PG_COM_RAM1_0 = 0x215000
        PG_COM_RAM1_0_PG_COM_RAM1 = 0xff
        PG_COM_RAM1_0_PG_COM_RAM1_OFFSET = 0
        PG_COM_RAM1_0_PG_COM_RAM1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_VP_RAM0_0
        OM_VP_RAM0_0 = 0x220000
        OM_VP_RAM0_0_OM_VP_RAM0 = 0xffffff
        OM_VP_RAM0_0_OM_VP_RAM0_OFFSET = 0
        OM_VP_RAM0_0_OM_VP_RAM0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_VP_RAM1_0
        OM_VP_RAM1_0 = 0x228000
        OM_VP_RAM1_0_OM_VP_CHAN_MSB = 0xffffff
        OM_VP_RAM1_0_OM_VP_CHAN_MSB_OFFSET = 0
        OM_VP_RAM1_0_OM_VP_CHAN_MSB_RESET = 0x0
        OM_VP_RAM1_0_OM_VP_UTIL_A = 0x1000000
        OM_VP_RAM1_0_OM_VP_UTIL_A_OFFSET = 24
        OM_VP_RAM1_0_OM_VP_UTIL_A_RESET = 0x0
        OM_VP_RAM1_0_OM_VP_UTIL_B = 0x2000000
        OM_VP_RAM1_0_OM_VP_UTIL_B_OFFSET = 25
        OM_VP_RAM1_0_OM_VP_UTIL_B_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_ACML_RAM_0
        PG_ANC_ACML_RAM_0 = 0x278000
        PG_ANC_ACML_RAM_0_PG_ANC_ACML_RAM = 0xffff
        PG_ANC_ACML_RAM_0_PG_ANC_ACML_RAM_OFFSET = 0
        PG_ANC_ACML_RAM_0_PG_ANC_ACML_RAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_MSK0_0
        PG_IR_MSK0_0 = 0x2183e4
        PG_IR_MSK0_0_PG_IR_MSK0 = 0xffffffff
        PG_IR_MSK0_0_PG_IR_MSK0_OFFSET = 0
        PG_IR_MSK0_0_PG_IR_MSK0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_MSK1_0
        PG_IR_MSK1_0 = 0x2183e8
        PG_IR_MSK1_0_PG_IR_MSK1 = 0xff
        PG_IR_MSK1_0_PG_IR_MSK1_OFFSET = 0
        PG_IR_MSK1_0_PG_IR_MSK1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_MSKG_0
        PG_IR_MSKG_0 = 0x2183ec
        PG_IR_MSKG_0_PG_IR_STOP = 0x1
        PG_IR_MSKG_0_PG_IR_STOP_OFFSET = 0
        PG_IR_MSKG_0_PG_IR_STOP_RESET = 0x0
        PG_IR_MSKG_0_PG_IR_SF = 0x2
        PG_IR_MSKG_0_PG_IR_SF_OFFSET = 1
        PG_IR_MSKG_0_PG_IR_SF_RESET = 0x0
        PG_IR_MSKG_0_PG_IR_FLG = 0x4
        PG_IR_MSKG_0_PG_IR_FLG_OFFSET = 2
        PG_IR_MSKG_0_PG_IR_FLG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_REG_0
        PG_IR_REG_0 = 0x2183f0
        PG_IR_REG_0_PG_IR_REG = 0x7
        PG_IR_REG_0_PG_IR_REG_OFFSET = 0
        PG_IR_REG_0_PG_IR_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_OUT_0
        PG_IR_OUT_0 = 0x2183f4
        PG_IR_OUT_0_PG_IR_OUT = 0x7
        PG_IR_OUT_0_PG_IR_OUT_OFFSET = 0
        PG_IR_OUT_0_PG_IR_OUT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM1_0
        PG_URAM1_0 = 0x244000
        PG_URAM1_0_UR_CGAX_INV = 0x1
        PG_URAM1_0_UR_CGAX_INV_OFFSET = 0
        PG_URAM1_0_UR_CGAX_INV_RESET = 0x0
        PG_URAM1_0_UR_CGAX_MAIN = 0xe
        PG_URAM1_0_UR_CGAX_MAIN_OFFSET = 1
        PG_URAM1_0_UR_CGAX_MAIN_RESET = 0x0
        PG_URAM1_0_UR_CGAX_ALT = 0x70
        PG_URAM1_0_UR_CGAX_ALT_OFFSET = 4
        PG_URAM1_0_UR_CGAX_ALT_RESET = 0x0
        PG_URAM1_0_UR_CGAY_INV = 0x80
        PG_URAM1_0_UR_CGAY_INV_OFFSET = 7
        PG_URAM1_0_UR_CGAY_INV_RESET = 0x0
        PG_URAM1_0_UR_CGAY_MAIN = 0x700
        PG_URAM1_0_UR_CGAY_MAIN_OFFSET = 8
        PG_URAM1_0_UR_CGAY_MAIN_RESET = 0x0
        PG_URAM1_0_UR_CGAY_ALT = 0x3800
        PG_URAM1_0_UR_CGAY_ALT_OFFSET = 11
        PG_URAM1_0_UR_CGAY_ALT_RESET = 0x0
        PG_URAM1_0_UR_CGAZ_INV = 0x4000
        PG_URAM1_0_UR_CGAZ_INV_OFFSET = 14
        PG_URAM1_0_UR_CGAZ_INV_RESET = 0x0
        PG_URAM1_0_UR_CGAZ_MAIN = 0x38000
        PG_URAM1_0_UR_CGAZ_MAIN_OFFSET = 15
        PG_URAM1_0_UR_CGAZ_MAIN_RESET = 0x0
        PG_URAM1_0_UR_CGAZ_ALT = 0x1c0000
        PG_URAM1_0_UR_CGAZ_ALT_OFFSET = 18
        PG_URAM1_0_UR_CGAZ_ALT_RESET = 0x0
        PG_URAM1_0_UR_CGA_LK = 0x1e00000
        PG_URAM1_0_UR_CGA_LK_OFFSET = 21
        PG_URAM1_0_UR_CGA_LK_RESET = 0x0
        PG_URAM1_0_UR_CGBX_INV = 0x2000000
        PG_URAM1_0_UR_CGBX_INV_OFFSET = 25
        PG_URAM1_0_UR_CGBX_INV_RESET = 0x0
        PG_URAM1_0_UR_CGBX_MAIN = 0x1c000000
        PG_URAM1_0_UR_CGBX_MAIN_OFFSET = 26
        PG_URAM1_0_UR_CGBX_MAIN_RESET = 0x0
        PG_URAM1_0_UR_CGBX_ALT = 0xe0000000
        PG_URAM1_0_UR_CGBX_ALT_OFFSET = 29
        PG_URAM1_0_UR_CGBX_ALT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM2_0
        PG_URAM2_0 = 0x248000
        PG_URAM2_0_UR_CGBY_INV = 0x1
        PG_URAM2_0_UR_CGBY_INV_OFFSET = 0
        PG_URAM2_0_UR_CGBY_INV_RESET = 0x0
        PG_URAM2_0_UR_CGBY_MAIN = 0xe
        PG_URAM2_0_UR_CGBY_MAIN_OFFSET = 1
        PG_URAM2_0_UR_CGBY_MAIN_RESET = 0x0
        PG_URAM2_0_UR_CGBY_ALT = 0x70
        PG_URAM2_0_UR_CGBY_ALT_OFFSET = 4
        PG_URAM2_0_UR_CGBY_ALT_RESET = 0x0
        PG_URAM2_0_UR_CGBZ_INV = 0x80
        PG_URAM2_0_UR_CGBZ_INV_OFFSET = 7
        PG_URAM2_0_UR_CGBZ_INV_RESET = 0x0
        PG_URAM2_0_UR_CGBZ_MAIN = 0x700
        PG_URAM2_0_UR_CGBZ_MAIN_OFFSET = 8
        PG_URAM2_0_UR_CGBZ_MAIN_RESET = 0x0
        PG_URAM2_0_UR_CGBZ_ALT = 0x3800
        PG_URAM2_0_UR_CGBZ_ALT_OFFSET = 11
        PG_URAM2_0_UR_CGBZ_ALT_RESET = 0x0
        PG_URAM2_0_UR_CGB_LK = 0x3c000
        PG_URAM2_0_UR_CGB_LK_OFFSET = 14
        PG_URAM2_0_UR_CGB_LK_RESET = 0x0
        PG_URAM2_0_UR_CGCX_INV = 0x40000
        PG_URAM2_0_UR_CGCX_INV_OFFSET = 18
        PG_URAM2_0_UR_CGCX_INV_RESET = 0x0
        PG_URAM2_0_UR_CGCX_MAIN = 0x380000
        PG_URAM2_0_UR_CGCX_MAIN_OFFSET = 19
        PG_URAM2_0_UR_CGCX_MAIN_RESET = 0x0
        PG_URAM2_0_UR_CGCX_ALT = 0x1c00000
        PG_URAM2_0_UR_CGCX_ALT_OFFSET = 22
        PG_URAM2_0_UR_CGCX_ALT_RESET = 0x0
        PG_URAM2_0_UR_CGCY_INV = 0x2000000
        PG_URAM2_0_UR_CGCY_INV_OFFSET = 25
        PG_URAM2_0_UR_CGCY_INV_RESET = 0x0
        PG_URAM2_0_UR_CGCY_MAIN = 0x1c000000
        PG_URAM2_0_UR_CGCY_MAIN_OFFSET = 26
        PG_URAM2_0_UR_CGCY_MAIN_RESET = 0x0
        PG_URAM2_0_UR_CGCY_ALT = 0xe0000000
        PG_URAM2_0_UR_CGCY_ALT_OFFSET = 29
        PG_URAM2_0_UR_CGCY_ALT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM3_0
        PG_URAM3_0 = 0x24c000
        PG_URAM3_0_UR_CGCZ_INV = 0x1
        PG_URAM3_0_UR_CGCZ_INV_OFFSET = 0
        PG_URAM3_0_UR_CGCZ_INV_RESET = 0x0
        PG_URAM3_0_UR_CGCZ_MAIN = 0xe
        PG_URAM3_0_UR_CGCZ_MAIN_OFFSET = 1
        PG_URAM3_0_UR_CGCZ_MAIN_RESET = 0x0
        PG_URAM3_0_UR_CGCZ_ALT = 0x70
        PG_URAM3_0_UR_CGCZ_ALT_OFFSET = 4
        PG_URAM3_0_UR_CGCZ_ALT_RESET = 0x0
        PG_URAM3_0_UR_CGC_LK = 0x780
        PG_URAM3_0_UR_CGC_LK_OFFSET = 7
        PG_URAM3_0_UR_CGC_LK_RESET = 0x0
        PG_URAM3_0_UR_CGDX_INV = 0x800
        PG_URAM3_0_UR_CGDX_INV_OFFSET = 11
        PG_URAM3_0_UR_CGDX_INV_RESET = 0x0
        PG_URAM3_0_UR_CGDX_MAIN = 0x7000
        PG_URAM3_0_UR_CGDX_MAIN_OFFSET = 12
        PG_URAM3_0_UR_CGDX_MAIN_RESET = 0x0
        PG_URAM3_0_UR_CGDX_ALT = 0x38000
        PG_URAM3_0_UR_CGDX_ALT_OFFSET = 15
        PG_URAM3_0_UR_CGDX_ALT_RESET = 0x0
        PG_URAM3_0_UR_CGDY_INV = 0x40000
        PG_URAM3_0_UR_CGDY_INV_OFFSET = 18
        PG_URAM3_0_UR_CGDY_INV_RESET = 0x0
        PG_URAM3_0_UR_CGDY_MAIN = 0x380000
        PG_URAM3_0_UR_CGDY_MAIN_OFFSET = 19
        PG_URAM3_0_UR_CGDY_MAIN_RESET = 0x0
        PG_URAM3_0_UR_CGDY_ALT = 0x1c00000
        PG_URAM3_0_UR_CGDY_ALT_OFFSET = 22
        PG_URAM3_0_UR_CGDY_ALT_RESET = 0x0
        PG_URAM3_0_UR_CGDZ_INV = 0x2000000
        PG_URAM3_0_UR_CGDZ_INV_OFFSET = 25
        PG_URAM3_0_UR_CGDZ_INV_RESET = 0x0
        PG_URAM3_0_UR_CGDZ_MAIN = 0x1c000000
        PG_URAM3_0_UR_CGDZ_MAIN_OFFSET = 26
        PG_URAM3_0_UR_CGDZ_MAIN_RESET = 0x0
        PG_URAM3_0_UR_CGDZ_ALT = 0xe0000000
        PG_URAM3_0_UR_CGDZ_ALT_OFFSET = 29
        PG_URAM3_0_UR_CGDZ_ALT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM4_0
        PG_URAM4_0 = 0x250000
        PG_URAM4_0_UR_CGD_LK = 0xf
        PG_URAM4_0_UR_CGD_LK_OFFSET = 0
        PG_URAM4_0_UR_CGD_LK_RESET = 0x0
        PG_URAM4_0_UR_CGEX_INV = 0x10
        PG_URAM4_0_UR_CGEX_INV_OFFSET = 4
        PG_URAM4_0_UR_CGEX_INV_RESET = 0x0
        PG_URAM4_0_UR_CGEX_MAIN = 0xe0
        PG_URAM4_0_UR_CGEX_MAIN_OFFSET = 5
        PG_URAM4_0_UR_CGEX_MAIN_RESET = 0x0
        PG_URAM4_0_UR_CGEX_ALT = 0x700
        PG_URAM4_0_UR_CGEX_ALT_OFFSET = 8
        PG_URAM4_0_UR_CGEX_ALT_RESET = 0x0
        PG_URAM4_0_UR_CGEY_INV = 0x800
        PG_URAM4_0_UR_CGEY_INV_OFFSET = 11
        PG_URAM4_0_UR_CGEY_INV_RESET = 0x0
        PG_URAM4_0_UR_CGEY_MAIN = 0x7000
        PG_URAM4_0_UR_CGEY_MAIN_OFFSET = 12
        PG_URAM4_0_UR_CGEY_MAIN_RESET = 0x0
        PG_URAM4_0_UR_CGEY_ALT = 0x38000
        PG_URAM4_0_UR_CGEY_ALT_OFFSET = 15
        PG_URAM4_0_UR_CGEY_ALT_RESET = 0x0
        PG_URAM4_0_UR_CGEZ_INV = 0x40000
        PG_URAM4_0_UR_CGEZ_INV_OFFSET = 18
        PG_URAM4_0_UR_CGEZ_INV_RESET = 0x0
        PG_URAM4_0_UR_CGEZ_MAIN = 0x380000
        PG_URAM4_0_UR_CGEZ_MAIN_OFFSET = 19
        PG_URAM4_0_UR_CGEZ_MAIN_RESET = 0x0
        PG_URAM4_0_UR_CGEZ_ALT = 0x1c00000
        PG_URAM4_0_UR_CGEZ_ALT_OFFSET = 22
        PG_URAM4_0_UR_CGEZ_ALT_RESET = 0x0
        PG_URAM4_0_UR_CGE_LK = 0x1e000000
        PG_URAM4_0_UR_CGE_LK_OFFSET = 25
        PG_URAM4_0_UR_CGE_LK_RESET = 0x0
        PG_URAM4_0_UR_CGFX_MAIN = 0xe0000000
        PG_URAM4_0_UR_CGFX_MAIN_OFFSET = 29
        PG_URAM4_0_UR_CGFX_MAIN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM5_0
        PG_URAM5_0 = 0x254000
        PG_URAM5_0_UR_CGFX_INV = 0x1
        PG_URAM5_0_UR_CGFX_INV_OFFSET = 0
        PG_URAM5_0_UR_CGFX_INV_RESET = 0x0
        PG_URAM5_0_UR_CGFX_ALT = 0xe
        PG_URAM5_0_UR_CGFX_ALT_OFFSET = 1
        PG_URAM5_0_UR_CGFX_ALT_RESET = 0x0
        PG_URAM5_0_UR_CGFY_INV = 0x10
        PG_URAM5_0_UR_CGFY_INV_OFFSET = 4
        PG_URAM5_0_UR_CGFY_INV_RESET = 0x0
        PG_URAM5_0_UR_CGFY_MAIN = 0xe0
        PG_URAM5_0_UR_CGFY_MAIN_OFFSET = 5
        PG_URAM5_0_UR_CGFY_MAIN_RESET = 0x0
        PG_URAM5_0_UR_CGFY_ALT = 0x700
        PG_URAM5_0_UR_CGFY_ALT_OFFSET = 8
        PG_URAM5_0_UR_CGFY_ALT_RESET = 0x0
        PG_URAM5_0_UR_CGFZ_INV = 0x800
        PG_URAM5_0_UR_CGFZ_INV_OFFSET = 11
        PG_URAM5_0_UR_CGFZ_INV_RESET = 0x0
        PG_URAM5_0_UR_CGFZ_MAIN = 0x7000
        PG_URAM5_0_UR_CGFZ_MAIN_OFFSET = 12
        PG_URAM5_0_UR_CGFZ_MAIN_RESET = 0x0
        PG_URAM5_0_UR_CGFZ_ALT = 0x38000
        PG_URAM5_0_UR_CGFZ_ALT_OFFSET = 15
        PG_URAM5_0_UR_CGFZ_ALT_RESET = 0x0
        PG_URAM5_0_UR_CGF_LK = 0x3c0000
        PG_URAM5_0_UR_CGF_LK_OFFSET = 18
        PG_URAM5_0_UR_CGF_LK_RESET = 0x0
        PG_URAM5_0_UR_LD_CGA = 0x400000
        PG_URAM5_0_UR_LD_CGA_OFFSET = 22
        PG_URAM5_0_UR_LD_CGA_RESET = 0x0
        PG_URAM5_0_UR_LD_CGB = 0x800000
        PG_URAM5_0_UR_LD_CGB_OFFSET = 23
        PG_URAM5_0_UR_LD_CGB_RESET = 0x0
        PG_URAM5_0_UR_LD_CGC = 0x1000000
        PG_URAM5_0_UR_LD_CGC_OFFSET = 24
        PG_URAM5_0_UR_LD_CGC_RESET = 0x0
        PG_URAM5_0_UR_LD_CGD = 0x2000000
        PG_URAM5_0_UR_LD_CGD_OFFSET = 25
        PG_URAM5_0_UR_LD_CGD_RESET = 0x0
        PG_URAM5_0_UR_LD_CGE = 0x4000000
        PG_URAM5_0_UR_LD_CGE_OFFSET = 26
        PG_URAM5_0_UR_LD_CGE_RESET = 0x0
        PG_URAM5_0_UR_LD_CGF = 0x8000000
        PG_URAM5_0_UR_LD_CGF_OFFSET = 27
        PG_URAM5_0_UR_LD_CGF_RESET = 0x0
        PG_URAM5_0_UR_LD_CG_X = 0x10000000
        PG_URAM5_0_UR_LD_CG_X_OFFSET = 28
        PG_URAM5_0_UR_LD_CG_X_RESET = 0x0
        PG_URAM5_0_UR_LD_CG_Y = 0x20000000
        PG_URAM5_0_UR_LD_CG_Y_OFFSET = 29
        PG_URAM5_0_UR_LD_CG_Y_RESET = 0x0
        PG_URAM5_0_UR_LD_CG_Z = 0x40000000
        PG_URAM5_0_UR_LD_CG_Z_OFFSET = 30
        PG_URAM5_0_UR_LD_CG_Z_RESET = 0x0
        PG_URAM5_0_UR_LD_LC3 = 0x80000000
        PG_URAM5_0_UR_LD_LC3_OFFSET = 31
        PG_URAM5_0_UR_LD_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM6_0
        PG_URAM6_0 = 0x258000
        PG_URAM6_0_UR_LD_DAT0 = 0xffffffff
        PG_URAM6_0_UR_LD_DAT0_OFFSET = 0
        PG_URAM6_0_UR_LD_DAT0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM7_0
        PG_URAM7_0 = 0x25c000
        PG_URAM7_0_UR_LD_DAT1 = 0xff
        PG_URAM7_0_UR_LD_DAT1_OFFSET = 0
        PG_URAM7_0_UR_LD_DAT1_RESET = 0x0
        PG_URAM7_0_UR_LD_EN = 0x100
        PG_URAM7_0_UR_LD_EN_OFFSET = 8
        PG_URAM7_0_UR_LD_EN_RESET = 0x0
        PG_URAM7_0_UR_LD_EOC = 0x200
        PG_URAM7_0_UR_LD_EOC_OFFSET = 9
        PG_URAM7_0_UR_LD_EOC_RESET = 0x0
        PG_URAM7_0_UR_REF_BRA_EN = 0x400
        PG_URAM7_0_UR_REF_BRA_EN_OFFSET = 10
        PG_URAM7_0_UR_REF_BRA_EN_RESET = 0x0
        PG_URAM7_0_UR_RPT = 0x800
        PG_URAM7_0_UR_RPT_OFFSET = 11
        PG_URAM7_0_UR_RPT_RESET = 0x0
        PG_URAM7_0_UR_STOP = 0x1000
        PG_URAM7_0_UR_STOP_OFFSET = 12
        PG_URAM7_0_UR_STOP_RESET = 0x0
        PG_URAM7_0_UR_CG_CMPX = 0x2000
        PG_URAM7_0_UR_CG_CMPX_OFFSET = 13
        PG_URAM7_0_UR_CG_CMPX_RESET = 0x0
        PG_URAM7_0_UR_CG_CMPY = 0x4000
        PG_URAM7_0_UR_CG_CMPY_OFFSET = 14
        PG_URAM7_0_UR_CG_CMPY_RESET = 0x0
        PG_URAM7_0_UR_CG_CMPZ = 0x8000
        PG_URAM7_0_UR_CG_CMPZ_OFFSET = 15
        PG_URAM7_0_UR_CG_CMPZ_RESET = 0x0
        PG_URAM7_0_UR_TS = 0xff0000
        PG_URAM7_0_UR_TS_OFFSET = 16
        PG_URAM7_0_UR_TS_RESET = 0x0
        PG_URAM7_0_UR_SS = 0xff000000
        PG_URAM7_0_UR_SS_OFFSET = 24
        PG_URAM7_0_UR_SS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM8_0
        PG_URAM8_0 = 0x260000
        PG_URAM8_0_UR_STOP_FAIL = 0x1
        PG_URAM8_0_UR_STOP_FAIL_OFFSET = 0
        PG_URAM8_0_UR_STOP_FAIL_RESET = 0x0
        PG_URAM8_0_UR_STOP_MAT = 0x2
        PG_URAM8_0_UR_STOP_MAT_OFFSET = 1
        PG_URAM8_0_UR_STOP_MAT_RESET = 0x0
        PG_URAM8_0_UR_BRA_MAT = 0x4
        PG_URAM8_0_UR_BRA_MAT_OFFSET = 2
        PG_URAM8_0_UR_BRA_MAT_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_MAT = 0x8
        PG_URAM8_0_UR_BRA_NO_MAT_OFFSET = 3
        PG_URAM8_0_UR_BRA_NO_MAT_RESET = 0x0
        PG_URAM8_0_UR_PF_EN = 0x10
        PG_URAM8_0_UR_PF_EN_OFFSET = 4
        PG_URAM8_0_UR_PF_EN_RESET = 0x0
        PG_URAM8_0_UR_SCOP = 0x20
        PG_URAM8_0_UR_SCOP_OFFSET = 5
        PG_URAM8_0_UR_SCOP_RESET = 0x0
        PG_URAM8_0_UR_STV = 0x40
        PG_URAM8_0_UR_STV_OFFSET = 6
        PG_URAM8_0_UR_STV_RESET = 0x0
        PG_URAM8_0_UR_IGNF = 0x80
        PG_URAM8_0_UR_IGNF_OFFSET = 7
        PG_URAM8_0_UR_IGNF_RESET = 0x0
        PG_URAM8_0_UR_LVM_EN = 0x100
        PG_URAM8_0_UR_LVM_EN_OFFSET = 8
        PG_URAM8_0_UR_LVM_EN_RESET = 0x0
        PG_URAM8_0_UR_DS_M = 0x1fe00
        PG_URAM8_0_UR_DS_M_OFFSET = 9
        PG_URAM8_0_UR_DS_M_RESET = 0x0
        PG_URAM8_0_UR_STOP_BRA = 0x20000
        PG_URAM8_0_UR_STOP_BRA_OFFSET = 17
        PG_URAM8_0_UR_STOP_BRA_RESET = 0x0
        PG_URAM8_0_UR_HLD = 0x40000
        PG_URAM8_0_UR_HLD_OFFSET = 18
        PG_URAM8_0_UR_HLD_RESET = 0x0
        PG_URAM8_0_UR_BRA_HLD = 0x80000
        PG_URAM8_0_UR_BRA_HLD_OFFSET = 19
        PG_URAM8_0_UR_BRA_HLD_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_CG = 0x100000
        PG_URAM8_0_UR_BRA_NO_CG_OFFSET = 20
        PG_URAM8_0_UR_BRA_NO_CG_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_FLG = 0x200000
        PG_URAM8_0_UR_BRA_NO_FLG_OFFSET = 21
        PG_URAM8_0_UR_BRA_NO_FLG_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_LC3 = 0x400000
        PG_URAM8_0_UR_BRA_NO_LC3_OFFSET = 22
        PG_URAM8_0_UR_BRA_NO_LC3_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_LC2 = 0x800000
        PG_URAM8_0_UR_BRA_NO_LC2_OFFSET = 23
        PG_URAM8_0_UR_BRA_NO_LC2_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_LC1 = 0x1000000
        PG_URAM8_0_UR_BRA_NO_LC1_OFFSET = 24
        PG_URAM8_0_UR_BRA_NO_LC1_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_LC0 = 0x2000000
        PG_URAM8_0_UR_BRA_NO_LC0_OFFSET = 25
        PG_URAM8_0_UR_BRA_NO_LC0_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_PF = 0x4000000
        PG_URAM8_0_UR_BRA_NO_PF_OFFSET = 26
        PG_URAM8_0_UR_BRA_NO_PF_RESET = 0x0
        PG_URAM8_0_UR_BRA_NO_SF = 0x8000000
        PG_URAM8_0_UR_BRA_NO_SF_OFFSET = 27
        PG_URAM8_0_UR_BRA_NO_SF_RESET = 0x0
        PG_URAM8_0_UR_FC_A_EN = 0x10000000
        PG_URAM8_0_UR_FC_A_EN_OFFSET = 28
        PG_URAM8_0_UR_FC_A_EN_RESET = 0x0
        PG_URAM8_0_UR_FC_A_RST = 0x20000000
        PG_URAM8_0_UR_FC_A_RST_OFFSET = 29
        PG_URAM8_0_UR_FC_A_RST_RESET = 0x0
        PG_URAM8_0_UR_FC_B_EN = 0x40000000
        PG_URAM8_0_UR_FC_B_EN_OFFSET = 30
        PG_URAM8_0_UR_FC_B_EN_RESET = 0x0
        PG_URAM8_0_UR_FC_B_RST = 0x80000000
        PG_URAM8_0_UR_FC_B_RST_OFFSET = 31
        PG_URAM8_0_UR_FC_B_RST_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM9_0
        PG_URAM9_0 = 0x264000
        PG_URAM9_0_UR_MC_ADDR = 0xffffff
        PG_URAM9_0_UR_MC_ADDR_OFFSET = 0
        PG_URAM9_0_UR_MC_ADDR_RESET = 0x0
        PG_URAM9_0_UR_MC_HOLD = 0x40000000
        PG_URAM9_0_UR_MC_HOLD_OFFSET = 30
        PG_URAM9_0_UR_MC_HOLD_RESET = 0x0
        PG_URAM9_0_UR_MC_BRANCH = 0x80000000
        PG_URAM9_0_UR_MC_BRANCH_OFFSET = 31
        PG_URAM9_0_UR_MC_BRANCH_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM10_0
        PG_URAM10_0 = 0x268000
        PG_URAM10_0_PG_URAM10 = 0xffffffff
        PG_URAM10_0_PG_URAM10_OFFSET = 0
        PG_URAM10_0_PG_URAM10_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM11_0
        PG_URAM11_0 = 0x26c000
        PG_URAM11_0_UR_DS_N = 0xff
        PG_URAM11_0_UR_DS_N_OFFSET = 0
        PG_URAM11_0_UR_DS_N_RESET = 0x0
        PG_URAM11_0_UR_ADD_M = 0x700
        PG_URAM11_0_UR_ADD_M_OFFSET = 8
        PG_URAM11_0_UR_ADD_M_RESET = 0x0
        PG_URAM11_0_UR_ADD_N = 0x3800
        PG_URAM11_0_UR_ADD_N_OFFSET = 11
        PG_URAM11_0_UR_ADD_N_RESET = 0x0
        PG_URAM11_0_UR_DAT_M = 0x1c000
        PG_URAM11_0_UR_DAT_M_OFFSET = 14
        PG_URAM11_0_UR_DAT_M_RESET = 0x0
        PG_URAM11_0_UR_DAT_N = 0xe0000
        PG_URAM11_0_UR_DAT_N_OFFSET = 17
        PG_URAM11_0_UR_DAT_N_RESET = 0x0
        PG_URAM11_0_UR_CG_INV_EOC = 0x100000
        PG_URAM11_0_UR_CG_INV_EOC_OFFSET = 20
        PG_URAM11_0_UR_CG_INV_EOC_RESET = 0x0
        PG_URAM11_0_UR_BRA_PF = 0x200000
        PG_URAM11_0_UR_BRA_PF_OFFSET = 21
        PG_URAM11_0_UR_BRA_PF_RESET = 0x0
        PG_URAM11_0_UR_BRA_SF = 0x400000
        PG_URAM11_0_UR_BRA_SF_OFFSET = 22
        PG_URAM11_0_UR_BRA_SF_RESET = 0x0
        PG_URAM11_0_UR_STOP_NO_BRA = 0x800000
        PG_URAM11_0_UR_STOP_NO_BRA_OFFSET = 23
        PG_URAM11_0_UR_STOP_NO_BRA_RESET = 0x0
        PG_URAM11_0_UR_BRA_ANC_BZ = 0x1000000
        PG_URAM11_0_UR_BRA_ANC_BZ_OFFSET = 24
        PG_URAM11_0_UR_BRA_ANC_BZ_RESET = 0x0
        PG_URAM11_0_UR_BRA_NO_ANC_BZ = 0x2000000
        PG_URAM11_0_UR_BRA_NO_ANC_BZ_OFFSET = 25
        PG_URAM11_0_UR_BRA_NO_ANC_BZ_RESET = 0x0
        PG_URAM11_0_UR_BRA_LVM = 0x4000000
        PG_URAM11_0_UR_BRA_LVM_OFFSET = 26
        PG_URAM11_0_UR_BRA_LVM_RESET = 0x0
        PG_URAM11_0_UR_BRA_NO_LVM = 0x8000000
        PG_URAM11_0_UR_BRA_NO_LVM_OFFSET = 27
        PG_URAM11_0_UR_BRA_NO_LVM_RESET = 0x0
        PG_URAM11_0_UR_BRA_INV = 0x10000000
        PG_URAM11_0_UR_BRA_INV_OFFSET = 28
        PG_URAM11_0_UR_BRA_INV_RESET = 0x0
        PG_URAM11_0_UR_LVM_CNTR_EN = 0x20000000
        PG_URAM11_0_UR_LVM_CNTR_EN_OFFSET = 29
        PG_URAM11_0_UR_LVM_CNTR_EN_RESET = 0x0
        PG_URAM11_0_UR_DBM_EN = 0x40000000
        PG_URAM11_0_UR_DBM_EN_OFFSET = 30
        PG_URAM11_0_UR_DBM_EN_RESET = 0x0
        PG_URAM11_0_UR_ECR_EN = 0x80000000
        PG_URAM11_0_UR_ECR_EN_OFFSET = 31
        PG_URAM11_0_UR_ECR_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM12_0
        PG_URAM12_0 = 0x270000
        PG_URAM12_0_UR_MAT = 0xffff
        PG_URAM12_0_UR_MAT_OFFSET = 0
        PG_URAM12_0_UR_MAT_RESET = 0x0
        PG_URAM12_0_UR_BRA_CG = 0x10000
        PG_URAM12_0_UR_BRA_CG_OFFSET = 16
        PG_URAM12_0_UR_BRA_CG_RESET = 0x0
        PG_URAM12_0_UR_LD_OPC = 0x3e0000
        PG_URAM12_0_UR_LD_OPC_OFFSET = 17
        PG_URAM12_0_UR_LD_OPC_RESET = 0x0
        PG_URAM12_0_UR_EM_CFG_SEL = 0xc00000
        PG_URAM12_0_UR_EM_CFG_SEL_OFFSET = 22
        PG_URAM12_0_UR_EM_CFG_SEL_RESET = 0x0
        PG_URAM12_0_UR_BRA_DRAM_BZ = 0x1000000
        PG_URAM12_0_UR_BRA_DRAM_BZ_OFFSET = 24
        PG_URAM12_0_UR_BRA_DRAM_BZ_RESET = 0x0
        PG_URAM12_0_UR_BRA_NO_DRAM_BZ = 0x2000000
        PG_URAM12_0_UR_BRA_NO_DRAM_BZ_OFFSET = 25
        PG_URAM12_0_UR_BRA_NO_DRAM_BZ_RESET = 0x0
        PG_URAM12_0_UR_REF_LD_EN = 0x4000000
        PG_URAM12_0_UR_REF_LD_EN_OFFSET = 26
        PG_URAM12_0_UR_REF_LD_EN_RESET = 0x0
        PG_URAM12_0_UR_REF_CNT_EN = 0x8000000
        PG_URAM12_0_UR_REF_CNT_EN_OFFSET = 27
        PG_URAM12_0_UR_REF_CNT_EN_RESET = 0x0
        PG_URAM12_0_UR_BRA_EM0_ECR = 0x10000000
        PG_URAM12_0_UR_BRA_EM0_ECR_OFFSET = 28
        PG_URAM12_0_UR_BRA_EM0_ECR_RESET = 0x0
        PG_URAM12_0_UR_BRA_NO_EM0_ECR = 0x20000000
        PG_URAM12_0_UR_BRA_NO_EM0_ECR_OFFSET = 29
        PG_URAM12_0_UR_BRA_NO_EM0_ECR_RESET = 0x0
        PG_URAM12_0_UR_BRA_EM1_ECR = 0x40000000
        PG_URAM12_0_UR_BRA_EM1_ECR_OFFSET = 30
        PG_URAM12_0_UR_BRA_EM1_ECR_RESET = 0x0
        PG_URAM12_0_UR_BRA_NO_EM1_ECR = 0x80000000
        PG_URAM12_0_UR_BRA_NO_EM1_ECR_OFFSET = 31
        PG_URAM12_0_UR_BRA_NO_EM1_ECR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM13_0
        PG_URAM13_0 = 0x274000
        PG_URAM13_0_UR_RST_LC0 = 0x1
        PG_URAM13_0_UR_RST_LC0_OFFSET = 0
        PG_URAM13_0_UR_RST_LC0_RESET = 0x0
        PG_URAM13_0_UR_RST_LC1 = 0x2
        PG_URAM13_0_UR_RST_LC1_OFFSET = 1
        PG_URAM13_0_UR_RST_LC1_RESET = 0x0
        PG_URAM13_0_UR_RST_LC2 = 0x4
        PG_URAM13_0_UR_RST_LC2_OFFSET = 2
        PG_URAM13_0_UR_RST_LC2_RESET = 0x0
        PG_URAM13_0_UR_RST_LC3 = 0x8
        PG_URAM13_0_UR_RST_LC3_OFFSET = 3
        PG_URAM13_0_UR_RST_LC3_RESET = 0x0
        PG_URAM13_0_UR_RST_MAT = 0x10
        PG_URAM13_0_UR_RST_MAT_OFFSET = 4
        PG_URAM13_0_UR_RST_MAT_RESET = 0x0
        PG_URAM13_0_UR_BRA_BLK0 = 0x20
        PG_URAM13_0_UR_BRA_BLK0_OFFSET = 5
        PG_URAM13_0_UR_BRA_BLK0_RESET = 0x0
        PG_URAM13_0_UR_BRA_NO_BLK0 = 0x40
        PG_URAM13_0_UR_BRA_NO_BLK0_OFFSET = 6
        PG_URAM13_0_UR_BRA_NO_BLK0_RESET = 0x0
        PG_URAM13_0_UR_EMU_MEM_SEL = 0xe00
        PG_URAM13_0_UR_EMU_MEM_SEL_OFFSET = 9
        PG_URAM13_0_UR_EMU_MEM_SEL_RESET = 0x0
        PG_URAM13_0_UR_BRA_BLK1 = 0x1000
        PG_URAM13_0_UR_BRA_BLK1_OFFSET = 12
        PG_URAM13_0_UR_BRA_BLK1_RESET = 0x0
        PG_URAM13_0_UR_BRA_NO_BLK1 = 0x2000
        PG_URAM13_0_UR_BRA_NO_BLK1_OFFSET = 13
        PG_URAM13_0_UR_BRA_NO_BLK1_RESET = 0x0
        PG_URAM13_0_UR_BRA_MDF = 0x4000
        PG_URAM13_0_UR_BRA_MDF_OFFSET = 14
        PG_URAM13_0_UR_BRA_MDF_RESET = 0x0
        PG_URAM13_0_UR_BRA_NO_MDF = 0x8000
        PG_URAM13_0_UR_BRA_NO_MDF_OFFSET = 15
        PG_URAM13_0_UR_BRA_NO_MDF_RESET = 0x0
        PG_URAM13_0_UR_MD_MDF_SEL = 0xf0000
        PG_URAM13_0_UR_MD_MDF_SEL_OFFSET = 16
        PG_URAM13_0_UR_MD_MDF_SEL_RESET = 0x0
        PG_URAM13_0_UR_MD_SET_SEL = 0x300000
        PG_URAM13_0_UR_MD_SET_SEL_OFFSET = 20
        PG_URAM13_0_UR_MD_SET_SEL_RESET = 0x0
        PG_URAM13_0_UR_MD_SET_EN = 0x400000
        PG_URAM13_0_UR_MD_SET_EN_OFFSET = 22
        PG_URAM13_0_UR_MD_SET_EN_RESET = 0x0
        PG_URAM13_0_UR_CYC_CNT_EN = 0x800000
        PG_URAM13_0_UR_CYC_CNT_EN_OFFSET = 23
        PG_URAM13_0_UR_CYC_CNT_EN_RESET = 0x0
        PG_URAM13_0_UR_FS = 0xff000000
        PG_URAM13_0_UR_FS_OFFSET = 24
        PG_URAM13_0_UR_FS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_FDUT_0
        PG_MD_FDUT_0 = 0x2183a0
        PG_MD_FDUT_0_PG_MD_FDUT = 0xff
        PG_MD_FDUT_0_PG_MD_FDUT_OFFSET = 0
        PG_MD_FDUT_0_PG_MD_FDUT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_DUT_EN_0
        PG_MD_DUT_EN_0 = 0x2183a8
        PG_MD_DUT_EN_0_PG_MD_DUT_EN = 0xff
        PG_MD_DUT_EN_0_PG_MD_DUT_EN_OFFSET = 0
        PG_MD_DUT_EN_0_PG_MD_DUT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_CFG0_0
        PG_MD_CFG0_0 = 0x2183ac
        PG_MD_CFG0_0_PG_MD_CFG0 = 0xf
        PG_MD_CFG0_0_PG_MD_CFG0_OFFSET = 0
        PG_MD_CFG0_0_PG_MD_CFG0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_CFG1_0
        PG_MD_CFG1_0 = 0x20009c
        PG_MD_CFG1_0_PG_MD_CFG1 = 0xf
        PG_MD_CFG1_0_PG_MD_CFG1_OFFSET = 0
        PG_MD_CFG1_0_PG_MD_CFG1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_PFSF_SEL_0
        PG_MD_PFSF_SEL_0 = 0x2183b0
        PG_MD_PFSF_SEL_0_PG_MD_PFSF_SEL = 0x1
        PG_MD_PFSF_SEL_0_PG_MD_PFSF_SEL_OFFSET = 0
        PG_MD_PFSF_SEL_0_PG_MD_PFSF_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_DF_INV_0
        PG_MD_DF_INV_0 = 0x21c044
        PG_MD_DF_INV_0_PG_MD_DF_INV = 0xff
        PG_MD_DF_INV_0_PG_MD_DF_INV_OFFSET = 0
        PG_MD_DF_INV_0_PG_MD_DF_INV_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_STOP_EN_0
        PG_MD_STOP_EN_0 = 0x2183b4
        PG_MD_STOP_EN_0_PG_MD_STOP_EN = 0x1
        PG_MD_STOP_EN_0_PG_MD_STOP_EN_OFFSET = 0
        PG_MD_STOP_EN_0_PG_MD_STOP_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_LD_SEL_0
        PG_MD_LD_SEL_0 = 0x2183b8
        PG_MD_LD_SEL_0_PG_MD_SET0 = 0xff
        PG_MD_LD_SEL_0_PG_MD_SET0_OFFSET = 0
        PG_MD_LD_SEL_0_PG_MD_SET0_RESET = 0x0
        PG_MD_LD_SEL_0_PG_MD_SET1 = 0xff00
        PG_MD_LD_SEL_0_PG_MD_SET1_OFFSET = 8
        PG_MD_LD_SEL_0_PG_MD_SET1_RESET = 0x0
        PG_MD_LD_SEL_0_PG_MD_SET2 = 0xff0000
        PG_MD_LD_SEL_0_PG_MD_SET2_OFFSET = 16
        PG_MD_LD_SEL_0_PG_MD_SET2_RESET = 0x0
        PG_MD_LD_SEL_0_PG_MD_SET3 = 0xff000000
        PG_MD_LD_SEL_0_PG_MD_SET3_OFFSET = 24
        PG_MD_LD_SEL_0_PG_MD_SET3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT0_0
        PG_MD_MX_DUT0_0 = 0x218000
        PG_MD_MX_DUT0_0_PG_MD_MX_DUT0 = 0x3f
        PG_MD_MX_DUT0_0_PG_MD_MX_DUT0_OFFSET = 0
        PG_MD_MX_DUT0_0_PG_MD_MX_DUT0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT1_0
        PG_MD_MX_DUT1_0 = 0x218080
        PG_MD_MX_DUT1_0_PG_MD_MX_DUT1 = 0x3f
        PG_MD_MX_DUT1_0_PG_MD_MX_DUT1_OFFSET = 0
        PG_MD_MX_DUT1_0_PG_MD_MX_DUT1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT2_0
        PG_MD_MX_DUT2_0 = 0x218100
        PG_MD_MX_DUT2_0_PG_MD_MX_DUT2 = 0x3f
        PG_MD_MX_DUT2_0_PG_MD_MX_DUT2_OFFSET = 0
        PG_MD_MX_DUT2_0_PG_MD_MX_DUT2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT3_0
        PG_MD_MX_DUT3_0 = 0x218180
        PG_MD_MX_DUT3_0_PG_MD_MX_DUT3 = 0x3f
        PG_MD_MX_DUT3_0_PG_MD_MX_DUT3_OFFSET = 0
        PG_MD_MX_DUT3_0_PG_MD_MX_DUT3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT4_0
        PG_MD_MX_DUT4_0 = 0x218200
        PG_MD_MX_DUT4_0_PG_MD_MX_DUT4 = 0x3f
        PG_MD_MX_DUT4_0_PG_MD_MX_DUT4_OFFSET = 0
        PG_MD_MX_DUT4_0_PG_MD_MX_DUT4_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT5_0
        PG_MD_MX_DUT5_0 = 0x218280
        PG_MD_MX_DUT5_0_PG_MD_MX_DUT5 = 0x3f
        PG_MD_MX_DUT5_0_PG_MD_MX_DUT5_OFFSET = 0
        PG_MD_MX_DUT5_0_PG_MD_MX_DUT5_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT6_0
        PG_MD_MX_DUT6_0 = 0x218300
        PG_MD_MX_DUT6_0_PG_MD_MX_DUT6 = 0x3f
        PG_MD_MX_DUT6_0_PG_MD_MX_DUT6_OFFSET = 0
        PG_MD_MX_DUT6_0_PG_MD_MX_DUT6_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT7_0
        PG_MD_MX_DUT7_0 = 0x218380
        PG_MD_MX_DUT7_0_PG_MD_MX_DUT7 = 0x3f
        PG_MD_MX_DUT7_0_PG_MD_MX_DUT7_OFFSET = 0
        PG_MD_MX_DUT7_0_PG_MD_MX_DUT7_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_RST_EN_0
        PG_MD_RST_EN_0 = 0x21c000
        PG_MD_RST_EN_0_PG_MD_RST_EN = 0x1
        PG_MD_RST_EN_0_PG_MD_RST_EN_OFFSET = 0
        PG_MD_RST_EN_0_PG_MD_RST_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_WE_0
        PG_MD_MX_WE_0 = 0x2183bc
        PG_MD_MX_WE_0_PG_MD_MX_WE = 0xf
        PG_MD_MX_WE_0_PG_MD_MX_WE_OFFSET = 0
        PG_MD_MX_WE_0_PG_MD_MX_WE_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_IGNF_0
        PG_MD_MX_IGNF_0 = 0x2183c0
        PG_MD_MX_IGNF_0_PG_MD_MX_IGNF = 0xf
        PG_MD_MX_IGNF_0_PG_MD_MX_IGNF_OFFSET = 0
        PG_MD_MX_IGNF_0_PG_MD_MX_IGNF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BLK_CNTR_SEL0_0
        PG_BLK_CNTR_SEL0_0 = 0x2183c4
        PG_BLK_CNTR_SEL0_0_PG_BLK_CNTR_SEL0 = 0x1f
        PG_BLK_CNTR_SEL0_0_PG_BLK_CNTR_SEL0_OFFSET = 0
        PG_BLK_CNTR_SEL0_0_PG_BLK_CNTR_SEL0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_REF_HI16_0
        PG_REF_HI16_0 = 0x2183c8
        PG_REF_HI16_0_PG_REF_HI16 = 0x1
        PG_REF_HI16_0_PG_REF_HI16_OFFSET = 0
        PG_REF_HI16_0_PG_REF_HI16_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BAD_BLK_RAM0_0
        PG_BAD_BLK_RAM0_0 = 0x21a000
        PG_BAD_BLK_RAM0_0_PG_BAD_BLK_RAM0 = 0xffffffff
        PG_BAD_BLK_RAM0_0_PG_BAD_BLK_RAM0_OFFSET = 0
        PG_BAD_BLK_RAM0_0_PG_BAD_BLK_RAM0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BAD_BLK_RAM1_0
        PG_BAD_BLK_RAM1_0 = 0x21e000
        PG_BAD_BLK_RAM1_0_PG_BAD_BLK_RAM1 = 0xffffffff
        PG_BAD_BLK_RAM1_0_PG_BAD_BLK_RAM1_OFFSET = 0
        PG_BAD_BLK_RAM1_0_PG_BAD_BLK_RAM1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BLK_PFSF_SEL_0
        PG_BLK_PFSF_SEL_0 = 0x2183cc
        PG_BLK_PFSF_SEL_0_PG_BLK_PFSF_SEL = 0x1
        PG_BLK_PFSF_SEL_0_PG_BLK_PFSF_SEL_OFFSET = 0
        PG_BLK_PFSF_SEL_0_PG_BLK_PFSF_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TOT_SF_SEL_0
        PG_TOT_SF_SEL_0 = 0x21c004
        PG_TOT_SF_SEL_0_PG_TOT_SF_SEL = 0x1
        PG_TOT_SF_SEL_0_PG_TOT_SF_SEL_OFFSET = 0
        PG_TOT_SF_SEL_0_PG_TOT_SF_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ACT0_0
        PG_EM_ACT0_0 = 0x21c028
        PG_EM_ACT0_0_PG_EM_ACT0 = 0x1
        PG_EM_ACT0_0_PG_EM_ACT0_OFFSET = 0
        PG_EM_ACT0_0_PG_EM_ACT0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ACT1_0
        PG_EM_ACT1_0 = 0x21c02c
        PG_EM_ACT1_0_PG_EM_ACT1 = 0x1
        PG_EM_ACT1_0_PG_EM_ACT1_OFFSET = 0
        PG_EM_ACT1_0_PG_EM_ACT1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ACT2_0
        PG_EM_ACT2_0 = 0x21c030
        PG_EM_ACT2_0_PG_EM_ACT2 = 0x1
        PG_EM_ACT2_0_PG_EM_ACT2_OFFSET = 0
        PG_EM_ACT2_0_PG_EM_ACT2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ACT3_0
        PG_EM_ACT3_0 = 0x21c034
        PG_EM_ACT3_0_PG_EM_ACT3 = 0x1
        PG_EM_ACT3_0_PG_EM_ACT3_OFFSET = 0
        PG_EM_ACT3_0_PG_EM_ACT3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BLK_MD_EN_0
        PG_BLK_MD_EN_0 = 0x21c038
        PG_BLK_MD_EN_0_PG_BLK_MD_EN = 0x1
        PG_BLK_MD_EN_0_PG_BLK_MD_EN_OFFSET = 0
        PG_BLK_MD_EN_0_PG_BLK_MD_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_MIX_M_0
        PG_TP_MIX_M_0 = 0x21c040
        PG_TP_MIX_M_0_PG_TP_MIX_MA = 0xff
        PG_TP_MIX_M_0_PG_TP_MIX_MA_OFFSET = 0
        PG_TP_MIX_M_0_PG_TP_MIX_MA_RESET = 0x0
        PG_TP_MIX_M_0_PG_TP_MIX_MB = 0xff00
        PG_TP_MIX_M_0_PG_TP_MIX_MB_OFFSET = 8
        PG_TP_MIX_M_0_PG_TP_MIX_MB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_MIX_N_0
        PG_TP_MIX_N_0 = 0x21c048
        PG_TP_MIX_N_0_PG_TP_MIX_NA = 0xff
        PG_TP_MIX_N_0_PG_TP_MIX_NA_OFFSET = 0
        PG_TP_MIX_N_0_PG_TP_MIX_NA_RESET = 0x0
        PG_TP_MIX_N_0_PG_TP_MIX_NB = 0xff00
        PG_TP_MIX_N_0_PG_TP_MIX_NB_OFFSET = 8
        PG_TP_MIX_N_0_PG_TP_MIX_NB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_MIN_0
        PG_ECR_ADD_MIN_0 = 0x21c090
        PG_ECR_ADD_MIN_0_PG_ECR_ADD_MIN = 0xffffffff
        PG_ECR_ADD_MIN_0_PG_ECR_ADD_MIN_OFFSET = 0
        PG_ECR_ADD_MIN_0_PG_ECR_ADD_MIN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_MAX_0
        PG_ECR_ADD_MAX_0 = 0x21c094
        PG_ECR_ADD_MAX_0_PG_ECR_ADD_MAX = 0xffffffff
        PG_ECR_ADD_MAX_0_PG_ECR_ADD_MAX_OFFSET = 0
        PG_ECR_ADD_MAX_0_PG_ECR_ADD_MAX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_K2_XA_0
        PG_K2_XA_0 = 0x21c098
        PG_K2_XA_0_PG_K2_XA = 0x1
        PG_K2_XA_0_PG_K2_XA_OFFSET = 0
        PG_K2_XA_0_PG_K2_XA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LVM_ADD_MIN_0
        PG_LVM_ADD_MIN_0 = 0x21c09c
        PG_LVM_ADD_MIN_0_PG_LVM_ADD_MIN = 0xffffffff
        PG_LVM_ADD_MIN_0_PG_LVM_ADD_MIN_OFFSET = 0
        PG_LVM_ADD_MIN_0_PG_LVM_ADD_MIN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LVM_ADD_MAX_0
        PG_LVM_ADD_MAX_0 = 0x21c0bc
        PG_LVM_ADD_MAX_0_PG_LVM_ADD_MAX = 0xffffffff
        PG_LVM_ADD_MAX_0_PG_LVM_ADD_MAX_OFFSET = 0
        PG_LVM_ADD_MAX_0_PG_LVM_ADD_MAX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG_DEL_SEL_0
        PG_FLG_DEL_SEL_0 = 0x21c800
        PG_FLG_DEL_SEL_0_PG_FLG_DEL_SEL = 0xf
        PG_FLG_DEL_SEL_0_PG_FLG_DEL_SEL_OFFSET = 0
        PG_FLG_DEL_SEL_0_PG_FLG_DEL_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_RAM_SUB_RTN_STCK_0
        PG_RAM_SUB_RTN_STCK_0 = 0x284f00
        PG_RAM_SUB_RTN_STCK_0_PG_RAM_SUB_RTN_STCK = 0x7ff
        PG_RAM_SUB_RTN_STCK_0_PG_RAM_SUB_RTN_STCK_OFFSET = 0
        PG_RAM_SUB_RTN_STCK_0_PG_RAM_SUB_RTN_STCK_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SHTC_DG_FF_0
        PG_SHTC_DG_FF_0 = 0x284f40
        PG_SHTC_DG_FF_0_PG_SHTC_DG_FF = 0xffffffff
        PG_SHTC_DG_FF_0_PG_SHTC_DG_FF_OFFSET = 0
        PG_SHTC_DG_FF_0_PG_SHTC_DG_FF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SHTC_DG_FF_MSB_0
        PG_SHTC_DG_FF_MSB_0 = 0x284f80
        PG_SHTC_DG_FF_MSB_0_PG_SHTC_DG_FF_MSB = 0xffff
        PG_SHTC_DG_FF_MSB_0_PG_SHTC_DG_FF_MSB_OFFSET = 0
        PG_SHTC_DG_FF_MSB_0_PG_SHTC_DG_FF_MSB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_STOP_SF_0
        PG_STOP_SF_0 = 0x2183fc
        PG_STOP_SF_0_PG_STOP_SF = 0x1
        PG_STOP_SF_0_PG_STOP_SF_OFFSET = 0
        PG_STOP_SF_0_PG_STOP_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_PF_STRT_0
        PG_PF_STRT_0 = 0x21cc00
        PG_PF_STRT_0_PG_PF_STRT = 0x1
        PG_PF_STRT_0_PG_PF_STRT_OFFSET = 0
        PG_PF_STRT_0_PG_PF_STRT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_PF_END_0
        PG_PF_END_0 = 0x21cc04
        PG_PF_END_0_PG_PF_END = 0x1
        PG_PF_END_0_PG_PF_END_OFFSET = 0
        PG_PF_END_0_PG_PF_END_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_CLCT_0
        PG_SF_CLCT_0 = 0x21cc20
        PG_SF_CLCT_0_PG_SF_CLCT = 0x1f
        PG_SF_CLCT_0_PG_SF_CLCT_OFFSET = 0
        PG_SF_CLCT_0_PG_SF_CLCT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_END_0
        PG_SF_END_0 = 0x21cc24
        PG_SF_END_0_PG_SF_END = 0x1
        PG_SF_END_0_PG_SF_END_OFFSET = 0
        PG_SF_END_0_PG_SF_END_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_DEL_0
        PG_SF_DEL_0 = 0x21cc28
        PG_SF_DEL_0_PG_SF_DEL = 0x1f
        PG_SF_DEL_0_PG_SF_DEL_OFFSET = 0
        PG_SF_DEL_0_PG_SF_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_BACK_DEL_0
        PG_SF_BACK_DEL_0 = 0x21cc2c
        PG_SF_BACK_DEL_0_PG_SF_BACK_DEL = 0x1f
        PG_SF_BACK_DEL_0_PG_SF_BACK_DEL_OFFSET = 0
        PG_SF_BACK_DEL_0_PG_SF_BACK_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_IN_DEL_0
        PG_SF_IN_DEL_0 = 0x21cc30
        PG_SF_IN_DEL_0_PG_SF_IN_DEL = 0x1f
        PG_SF_IN_DEL_0_PG_SF_IN_DEL_OFFSET = 0
        PG_SF_IN_DEL_0_PG_SF_IN_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_BACK_OUT_DEL_0
        PG_SF_BACK_OUT_DEL_0 = 0x21cc34
        PG_SF_BACK_OUT_DEL_0_PG_SF_BACK_OUT_DEL = 0x1f
        PG_SF_BACK_OUT_DEL_0_PG_SF_BACK_OUT_DEL_OFFSET = 0
        PG_SF_BACK_OUT_DEL_0_PG_SF_BACK_OUT_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_OUT_REG_0
        PG_SF_OUT_REG_0 = 0x21cc38
        PG_SF_OUT_REG_0_PG_SF_OUT_REG = 0x1
        PG_SF_OUT_REG_0_PG_SF_OUT_REG_OFFSET = 0
        PG_SF_OUT_REG_0_PG_SF_OUT_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_IN_BACK_REG_0
        PG_SF_IN_BACK_REG_0 = 0x21cc3c
        PG_SF_IN_BACK_REG_0_PG_SF_IN_BACK_REG = 0x1
        PG_SF_IN_BACK_REG_0_PG_SF_IN_BACK_REG_OFFSET = 0
        PG_SF_IN_BACK_REG_0_PG_SF_IN_BACK_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_CLCT_0
        PG_ANC_BSY_CLCT_0 = 0x21cc40
        PG_ANC_BSY_CLCT_0_PG_ANC_BSY_CLCT = 0x1f
        PG_ANC_BSY_CLCT_0_PG_ANC_BSY_CLCT_OFFSET = 0
        PG_ANC_BSY_CLCT_0_PG_ANC_BSY_CLCT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_END_0
        PG_ANC_BSY_END_0 = 0x21cc44
        PG_ANC_BSY_END_0_PG_ANC_BSY_END = 0x1
        PG_ANC_BSY_END_0_PG_ANC_BSY_END_OFFSET = 0
        PG_ANC_BSY_END_0_PG_ANC_BSY_END_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_DEL_0
        PG_ANC_BSY_DEL_0 = 0x21cc48
        PG_ANC_BSY_DEL_0_PG_ANC_BSY_DEL = 0x1f
        PG_ANC_BSY_DEL_0_PG_ANC_BSY_DEL_OFFSET = 0
        PG_ANC_BSY_DEL_0_PG_ANC_BSY_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_BACK_DEL_0
        PG_ANC_BSY_BACK_DEL_0 = 0x21cc4c
        PG_ANC_BSY_BACK_DEL_0_PG_ANC_BSY_BACK_DEL = 0x1f
        PG_ANC_BSY_BACK_DEL_0_PG_ANC_BSY_BACK_DEL_OFFSET = 0
        PG_ANC_BSY_BACK_DEL_0_PG_ANC_BSY_BACK_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_IN_DEL_0
        PG_ANC_BSY_IN_DEL_0 = 0x21cc50
        PG_ANC_BSY_IN_DEL_0_PG_ANC_BSY_IN_DEL = 0x1f
        PG_ANC_BSY_IN_DEL_0_PG_ANC_BSY_IN_DEL_OFFSET = 0
        PG_ANC_BSY_IN_DEL_0_PG_ANC_BSY_IN_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_BACK_OUT_DEL_0
        PG_ANC_BSY_BACK_OUT_DEL_0 = 0x21cc54
        PG_ANC_BSY_BACK_OUT_DEL_0_PG_ANC_BSY_BACK_OUT_DEL = 0x1f
        PG_ANC_BSY_BACK_OUT_DEL_0_PG_ANC_BSY_BACK_OUT_DEL_OFFSET = 0
        PG_ANC_BSY_BACK_OUT_DEL_0_PG_ANC_BSY_BACK_OUT_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_OUT_REG_0
        PG_ANC_BSY_OUT_REG_0 = 0x21cc58
        PG_ANC_BSY_OUT_REG_0_PG_ANC_BSY_OUT_REG = 0x1
        PG_ANC_BSY_OUT_REG_0_PG_ANC_BSY_OUT_REG_OFFSET = 0
        PG_ANC_BSY_OUT_REG_0_PG_ANC_BSY_OUT_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_IN_BACK_REG_0
        PG_ANC_BSY_IN_BACK_REG_0 = 0x21cc5c
        PG_ANC_BSY_IN_BACK_REG_0_PG_ANC_BSY_IN_BACK_REG = 0x1
        PG_ANC_BSY_IN_BACK_REG_0_PG_ANC_BSY_IN_BACK_REG_OFFSET = 0
        PG_ANC_BSY_IN_BACK_REG_0_PG_ANC_BSY_IN_BACK_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_CLCT_0
        PG_DRAM_BSY_CLCT_0 = 0x21cc60
        PG_DRAM_BSY_CLCT_0_PG_DRAM_BSY_CLCT = 0x1f
        PG_DRAM_BSY_CLCT_0_PG_DRAM_BSY_CLCT_OFFSET = 0
        PG_DRAM_BSY_CLCT_0_PG_DRAM_BSY_CLCT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_END_0
        PG_DRAM_BSY_END_0 = 0x21cc64
        PG_DRAM_BSY_END_0_PG_DRAM_BSY_END = 0x1
        PG_DRAM_BSY_END_0_PG_DRAM_BSY_END_OFFSET = 0
        PG_DRAM_BSY_END_0_PG_DRAM_BSY_END_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_DEL_0
        PG_DRAM_BSY_DEL_0 = 0x21cc68
        PG_DRAM_BSY_DEL_0_PG_DRAM_BSY_DEL = 0x1f
        PG_DRAM_BSY_DEL_0_PG_DRAM_BSY_DEL_OFFSET = 0
        PG_DRAM_BSY_DEL_0_PG_DRAM_BSY_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_BACK_DEL_0
        PG_DRAM_BSY_BACK_DEL_0 = 0x21cc6c
        PG_DRAM_BSY_BACK_DEL_0_PG_DRAM_BSY_BACK_DEL = 0x1f
        PG_DRAM_BSY_BACK_DEL_0_PG_DRAM_BSY_BACK_DEL_OFFSET = 0
        PG_DRAM_BSY_BACK_DEL_0_PG_DRAM_BSY_BACK_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_IN_DEL_0
        PG_DRAM_BSY_IN_DEL_0 = 0x21cc70
        PG_DRAM_BSY_IN_DEL_0_PG_DRAM_BSY_IN_DEL = 0x1f
        PG_DRAM_BSY_IN_DEL_0_PG_DRAM_BSY_IN_DEL_OFFSET = 0
        PG_DRAM_BSY_IN_DEL_0_PG_DRAM_BSY_IN_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_BACK_OUT_DEL_0
        PG_DRAM_BSY_BACK_OUT_DEL_0 = 0x21cc74
        PG_DRAM_BSY_BACK_OUT_DEL_0_PG_DRAM_BSY_BACK_OUT_DEL = 0x1f
        PG_DRAM_BSY_BACK_OUT_DEL_0_PG_DRAM_BSY_BACK_OUT_DEL_OFFSET = 0
        PG_DRAM_BSY_BACK_OUT_DEL_0_PG_DRAM_BSY_BACK_OUT_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_OUT_REG_0
        PG_DRAM_BSY_OUT_REG_0 = 0x21cc78
        PG_DRAM_BSY_OUT_REG_0_PG_DRAM_BSY_OUT_REG = 0x1
        PG_DRAM_BSY_OUT_REG_0_PG_DRAM_BSY_OUT_REG_OFFSET = 0
        PG_DRAM_BSY_OUT_REG_0_PG_DRAM_BSY_OUT_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_IN_BACK_REG_0
        PG_DRAM_BSY_IN_BACK_REG_0 = 0x21cc7c
        PG_DRAM_BSY_IN_BACK_REG_0_PG_DRAM_BSY_IN_BACK_REG = 0x1
        PG_DRAM_BSY_IN_BACK_REG_0_PG_DRAM_BSY_IN_BACK_REG_OFFSET = 0
        PG_DRAM_BSY_IN_BACK_REG_0_PG_DRAM_BSY_IN_BACK_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_ES_EXT_0
        PG_IN_EM0_ES_EXT_0 = 0x285000
        PG_IN_EM0_ES_EXT_0_PG_IN_EM0_ES_EXT = 0x7ffff
        PG_IN_EM0_ES_EXT_0_PG_IN_EM0_ES_EXT_OFFSET = 0
        PG_IN_EM0_ES_EXT_0_PG_IN_EM0_ES_EXT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_0
        PG_IN_EM0_A_DAT_0 = 0x285004
        PG_IN_EM0_A_DAT_0_PG_IN_EM0_A_DAT = 0xffffffff
        PG_IN_EM0_A_DAT_0_PG_IN_EM0_A_DAT_OFFSET = 0
        PG_IN_EM0_A_DAT_0_PG_IN_EM0_A_DAT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_MS_0
        PG_IN_EM0_A_DAT_MS_0 = 0x285008
        PG_IN_EM0_A_DAT_MS_0_PG_IN_EM0_A_DAT_MS = 0xffff
        PG_IN_EM0_A_DAT_MS_0_PG_IN_EM0_A_DAT_MS_OFFSET = 0
        PG_IN_EM0_A_DAT_MS_0_PG_IN_EM0_A_DAT_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_0
        PG_IN_EM0_B_DAT_0 = 0x28500c
        PG_IN_EM0_B_DAT_0_PG_IN_EM0_B_DAT = 0xffffffff
        PG_IN_EM0_B_DAT_0_PG_IN_EM0_B_DAT_OFFSET = 0
        PG_IN_EM0_B_DAT_0_PG_IN_EM0_B_DAT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_MS_0
        PG_IN_EM0_B_DAT_MS_0 = 0x285010
        PG_IN_EM0_B_DAT_MS_0_PG_IN_EM0_B_DAT_MS = 0xffff
        PG_IN_EM0_B_DAT_MS_0_PG_IN_EM0_B_DAT_MS_OFFSET = 0
        PG_IN_EM0_B_DAT_MS_0_PG_IN_EM0_B_DAT_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_EN_0
        PG_IN_EM0_A_DAT_EN_0 = 0x285014
        PG_IN_EM0_A_DAT_EN_0_PG_IN_EM0_A_DAT_EN = 0x1
        PG_IN_EM0_A_DAT_EN_0_PG_IN_EM0_A_DAT_EN_OFFSET = 0
        PG_IN_EM0_A_DAT_EN_0_PG_IN_EM0_A_DAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_EN_0
        PG_IN_EM0_B_DAT_EN_0 = 0x285018
        PG_IN_EM0_B_DAT_EN_0_PG_IN_EM0_B_DAT_EN = 0x1
        PG_IN_EM0_B_DAT_EN_0_PG_IN_EM0_B_DAT_EN_OFFSET = 0
        PG_IN_EM0_B_DAT_EN_0_PG_IN_EM0_B_DAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_ECR_FLG_0
        PG_IN_EM0_ECR_FLG_0 = 0x28501c
        PG_IN_EM0_ECR_FLG_0_PG_IN_EM0_ECR_FLG = 0x1
        PG_IN_EM0_ECR_FLG_0_PG_IN_EM0_ECR_FLG_OFFSET = 0
        PG_IN_EM0_ECR_FLG_0_PG_IN_EM0_ECR_FLG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_1_SF_0
        PG_OUT_EM0_CH_1_SF_0 = 0x285020
        PG_OUT_EM0_CH_1_SF_0_PG_OUT_EM0_CH_1_SF = 0xffffffff
        PG_OUT_EM0_CH_1_SF_0_PG_OUT_EM0_CH_1_SF_OFFSET = 0
        PG_OUT_EM0_CH_1_SF_0_PG_OUT_EM0_CH_1_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_1_SF_MS_0
        PG_OUT_EM0_CH_1_SF_MS_0 = 0x285024
        PG_OUT_EM0_CH_1_SF_MS_0_PG_OUT_EM0_CH_1_SF_MS = 0xffff
        PG_OUT_EM0_CH_1_SF_MS_0_PG_OUT_EM0_CH_1_SF_MS_OFFSET = 0
        PG_OUT_EM0_CH_1_SF_MS_0_PG_OUT_EM0_CH_1_SF_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_2_SF_0
        PG_OUT_EM0_CH_2_SF_0 = 0x285028
        PG_OUT_EM0_CH_2_SF_0_PG_OUT_EM0_CH_2_SF = 0xffffffff
        PG_OUT_EM0_CH_2_SF_0_PG_OUT_EM0_CH_2_SF_OFFSET = 0
        PG_OUT_EM0_CH_2_SF_0_PG_OUT_EM0_CH_2_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_2_SF_MS_0
        PG_OUT_EM0_CH_2_SF_MS_0 = 0x28502c
        PG_OUT_EM0_CH_2_SF_MS_0_PG_OUT_EM0_CH_2_SF_MS = 0xffff
        PG_OUT_EM0_CH_2_SF_MS_0_PG_OUT_EM0_CH_2_SF_MS_OFFSET = 0
        PG_OUT_EM0_CH_2_SF_MS_0_PG_OUT_EM0_CH_2_SF_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_ADD_0
        PG_OUT_EM0_ADD_0 = 0x285030
        PG_OUT_EM0_ADD_0_PG_OUT_EM0_ADD = 0xffffffff
        PG_OUT_EM0_ADD_0_PG_OUT_EM0_ADD_OFFSET = 0
        PG_OUT_EM0_ADD_0_PG_OUT_EM0_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_ADD_ALT_0
        PG_OUT_EM0_ADD_ALT_0 = 0x285034
        PG_OUT_EM0_ADD_ALT_0_PG_OUT_EM0_ADD_ALT = 0xffffffff
        PG_OUT_EM0_ADD_ALT_0_PG_OUT_EM0_ADD_ALT_OFFSET = 0
        PG_OUT_EM0_ADD_ALT_0_PG_OUT_EM0_ADD_ALT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_MEM_SEL_0
        PG_OUT_EM_MEM_SEL_0 = 0x285038
        PG_OUT_EM_MEM_SEL_0_PG_OUT_EM_MEM_SEL = 0x7
        PG_OUT_EM_MEM_SEL_0_PG_OUT_EM_MEM_SEL_OFFSET = 0
        PG_OUT_EM_MEM_SEL_0_PG_OUT_EM_MEM_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_XFR_0
        PG_OUT_EM_XFR_0 = 0x28503c
        PG_OUT_EM_XFR_0_PG_OUT_EM_XFR = 0x1
        PG_OUT_EM_XFR_0_PG_OUT_EM_XFR_OFFSET = 0
        PG_OUT_EM_XFR_0_PG_OUT_EM_XFR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_ALT_XFR_0
        PG_OUT_EM_ALT_XFR_0 = 0x285040
        PG_OUT_EM_ALT_XFR_0_PG_OUT_EM_ALT_XFR = 0x1
        PG_OUT_EM_ALT_XFR_0_PG_OUT_EM_ALT_XFR_OFFSET = 0
        PG_OUT_EM_ALT_XFR_0_PG_OUT_EM_ALT_XFR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_XFR2_0
        PG_OUT_EM_XFR2_0 = 0x285044
        PG_OUT_EM_XFR2_0_PG_OUT_EM_XFR2 = 0x1
        PG_OUT_EM_XFR2_0_PG_OUT_EM_XFR2_OFFSET = 0
        PG_OUT_EM_XFR2_0_PG_OUT_EM_XFR2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_ALT_XFR2_0
        PG_OUT_EM_ALT_XFR2_0 = 0x285048
        PG_OUT_EM_ALT_XFR2_0_PG_OUT_EM_ALT_XFR2 = 0x1
        PG_OUT_EM_ALT_XFR2_0_PG_OUT_EM_ALT_XFR2_OFFSET = 0
        PG_OUT_EM_ALT_XFR2_0_PG_OUT_EM_ALT_XFR2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_DRAM_STRT_0
        PG_OUT_EM_DRAM_STRT_0 = 0x28504c
        PG_OUT_EM_DRAM_STRT_0_PG_OUT_EM_DRAM_STRT = 0x1
        PG_OUT_EM_DRAM_STRT_0_PG_OUT_EM_DRAM_STRT_OFFSET = 0
        PG_OUT_EM_DRAM_STRT_0_PG_OUT_EM_DRAM_STRT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_BDIR_A_0
        PG_OUT_EM0_BDIR_A_0 = 0x285050
        PG_OUT_EM0_BDIR_A_0_PG_OUT_EM0_BDIR_A = 0x1
        PG_OUT_EM0_BDIR_A_0_PG_OUT_EM0_BDIR_A_OFFSET = 0
        PG_OUT_EM0_BDIR_A_0_PG_OUT_EM0_BDIR_A_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_BDIR_B_0
        PG_OUT_EM0_BDIR_B_0 = 0x285054
        PG_OUT_EM0_BDIR_B_0_PG_OUT_EM0_BDIR_B = 0x1
        PG_OUT_EM0_BDIR_B_0_PG_OUT_EM0_BDIR_B_OFFSET = 0
        PG_OUT_EM0_BDIR_B_0_PG_OUT_EM0_BDIR_B_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_ES_EXT_0
        PG_IN_EM1_ES_EXT_0 = 0x285058
        PG_IN_EM1_ES_EXT_0_PG_IN_EM1_ES_EXT = 0x7ffff
        PG_IN_EM1_ES_EXT_0_PG_IN_EM1_ES_EXT_OFFSET = 0
        PG_IN_EM1_ES_EXT_0_PG_IN_EM1_ES_EXT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_0
        PG_IN_EM1_C_DAT_0 = 0x28505c
        PG_IN_EM1_C_DAT_0_PG_IN_EM1_C_DAT = 0xffffffff
        PG_IN_EM1_C_DAT_0_PG_IN_EM1_C_DAT_OFFSET = 0
        PG_IN_EM1_C_DAT_0_PG_IN_EM1_C_DAT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_MS_0
        PG_IN_EM1_C_DAT_MS_0 = 0x285060
        PG_IN_EM1_C_DAT_MS_0_PG_IN_EM1_C_DAT_MS = 0xffff
        PG_IN_EM1_C_DAT_MS_0_PG_IN_EM1_C_DAT_MS_OFFSET = 0
        PG_IN_EM1_C_DAT_MS_0_PG_IN_EM1_C_DAT_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_0
        PG_IN_EM1_D_DAT_0 = 0x285064
        PG_IN_EM1_D_DAT_0_PG_IN_EM1_D_DAT = 0xffffffff
        PG_IN_EM1_D_DAT_0_PG_IN_EM1_D_DAT_OFFSET = 0
        PG_IN_EM1_D_DAT_0_PG_IN_EM1_D_DAT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_MS_0
        PG_IN_EM1_D_DAT_MS_0 = 0x285068
        PG_IN_EM1_D_DAT_MS_0_PG_IN_EM1_D_DAT_MS = 0xffff
        PG_IN_EM1_D_DAT_MS_0_PG_IN_EM1_D_DAT_MS_OFFSET = 0
        PG_IN_EM1_D_DAT_MS_0_PG_IN_EM1_D_DAT_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_EN_0
        PG_IN_EM1_C_DAT_EN_0 = 0x28506c
        PG_IN_EM1_C_DAT_EN_0_PG_IN_EM1_C_DAT_EN = 0x1
        PG_IN_EM1_C_DAT_EN_0_PG_IN_EM1_C_DAT_EN_OFFSET = 0
        PG_IN_EM1_C_DAT_EN_0_PG_IN_EM1_C_DAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_EN_0
        PG_IN_EM1_D_DAT_EN_0 = 0x285070
        PG_IN_EM1_D_DAT_EN_0_PG_IN_EM1_D_DAT_EN = 0x1
        PG_IN_EM1_D_DAT_EN_0_PG_IN_EM1_D_DAT_EN_OFFSET = 0
        PG_IN_EM1_D_DAT_EN_0_PG_IN_EM1_D_DAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_ECR_FLG_0
        PG_IN_EM1_ECR_FLG_0 = 0x285074
        PG_IN_EM1_ECR_FLG_0_PG_IN_EM1_ECR_FLG = 0x1
        PG_IN_EM1_ECR_FLG_0_PG_IN_EM1_ECR_FLG_OFFSET = 0
        PG_IN_EM1_ECR_FLG_0_PG_IN_EM1_ECR_FLG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_1_SF_0
        PG_OUT_EM1_CH_1_SF_0 = 0x285078
        PG_OUT_EM1_CH_1_SF_0_PG_OUT_EM1_CH_1_SF = 0xffffffff
        PG_OUT_EM1_CH_1_SF_0_PG_OUT_EM1_CH_1_SF_OFFSET = 0
        PG_OUT_EM1_CH_1_SF_0_PG_OUT_EM1_CH_1_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_1_SF_MS_0
        PG_OUT_EM1_CH_1_SF_MS_0 = 0x28507c
        PG_OUT_EM1_CH_1_SF_MS_0_PG_OUT_EM1_CH_1_SF_MS = 0xffff
        PG_OUT_EM1_CH_1_SF_MS_0_PG_OUT_EM1_CH_1_SF_MS_OFFSET = 0
        PG_OUT_EM1_CH_1_SF_MS_0_PG_OUT_EM1_CH_1_SF_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_2_SF_0
        PG_OUT_EM1_CH_2_SF_0 = 0x285080
        PG_OUT_EM1_CH_2_SF_0_PG_OUT_EM1_CH_2_SF = 0xffffffff
        PG_OUT_EM1_CH_2_SF_0_PG_OUT_EM1_CH_2_SF_OFFSET = 0
        PG_OUT_EM1_CH_2_SF_0_PG_OUT_EM1_CH_2_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_2_SF_MS_0
        PG_OUT_EM1_CH_2_SF_MS_0 = 0x285084
        PG_OUT_EM1_CH_2_SF_MS_0_PG_OUT_EM1_CH_2_SF_MS = 0xffff
        PG_OUT_EM1_CH_2_SF_MS_0_PG_OUT_EM1_CH_2_SF_MS_OFFSET = 0
        PG_OUT_EM1_CH_2_SF_MS_0_PG_OUT_EM1_CH_2_SF_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_BDIR_C_0
        PG_OUT_EM1_BDIR_C_0 = 0x285088
        PG_OUT_EM1_BDIR_C_0_PG_OUT_EM1_BDIR_C = 0x1
        PG_OUT_EM1_BDIR_C_0_PG_OUT_EM1_BDIR_C_OFFSET = 0
        PG_OUT_EM1_BDIR_C_0_PG_OUT_EM1_BDIR_C_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_BDIR_D_0
        PG_OUT_EM1_BDIR_D_0 = 0x28508c
        PG_OUT_EM1_BDIR_D_0_PG_OUT_EM1_BDIR_D = 0x1
        PG_OUT_EM1_BDIR_D_0_PG_OUT_EM1_BDIR_D_OFFSET = 0
        PG_OUT_EM1_BDIR_D_0_PG_OUT_EM1_BDIR_D_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_TOP_OUT_0
        PG_DB_DRV_EM_TOP_OUT_0 = 0x285090
        PG_DB_DRV_EM_TOP_OUT_0_PG_DB_DRV_EM_TOP_OUT = 0x1
        PG_DB_DRV_EM_TOP_OUT_0_PG_DB_DRV_EM_TOP_OUT_OFFSET = 0
        PG_DB_DRV_EM_TOP_OUT_0_PG_DB_DRV_EM_TOP_OUT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_TOP_IN_0
        PG_DB_DRV_EM_TOP_IN_0 = 0x285094
        PG_DB_DRV_EM_TOP_IN_0_PG_DB_DRV_EM_TOP_IN = 0x1
        PG_DB_DRV_EM_TOP_IN_0_PG_DB_DRV_EM_TOP_IN_OFFSET = 0
        PG_DB_DRV_EM_TOP_IN_0_PG_DB_DRV_EM_TOP_IN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_BTM_OUT_0
        PG_DB_DRV_EM_BTM_OUT_0 = 0x285098
        PG_DB_DRV_EM_BTM_OUT_0_PG_DB_DRV_EM_BTM_OUT = 0x1
        PG_DB_DRV_EM_BTM_OUT_0_PG_DB_DRV_EM_BTM_OUT_OFFSET = 0
        PG_DB_DRV_EM_BTM_OUT_0_PG_DB_DRV_EM_BTM_OUT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_BTM_IN_0
        PG_DB_DRV_EM_BTM_IN_0 = 0x28509c
        PG_DB_DRV_EM_BTM_IN_0_PG_DB_DRV_EM_BTM_IN = 0x1
        PG_DB_DRV_EM_BTM_IN_0_PG_DB_DRV_EM_BTM_IN_OFFSET = 0
        PG_DB_DRV_EM_BTM_IN_0_PG_DB_DRV_EM_BTM_IN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_DRAM_BSY_0
        PG_IN_DRAM_BSY_0 = 0x2850a0
        PG_IN_DRAM_BSY_0_PG_IN_DRAM_BSY = 0x1
        PG_IN_DRAM_BSY_0_PG_IN_DRAM_BSY_OFFSET = 0
        PG_IN_DRAM_BSY_0_PG_IN_DRAM_BSY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_ANC_BSY_0
        PG_IN_ANC_BSY_0 = 0x2850a4
        PG_IN_ANC_BSY_0_PG_IN_ANC_BSY = 0x1
        PG_IN_ANC_BSY_0_PG_IN_ANC_BSY_OFFSET = 0
        PG_IN_ANC_BSY_0_PG_IN_ANC_BSY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_ANC_FAIL_0
        PG_IN_ANC_FAIL_0 = 0x2850a8
        PG_IN_ANC_FAIL_0_PG_IN_ANC_FAIL = 0x1
        PG_IN_ANC_FAIL_0_PG_IN_ANC_FAIL_OFFSET = 0
        PG_IN_ANC_FAIL_0_PG_IN_ANC_FAIL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV0_0
        PG_EM_PRT_PSV0_0 = 0x21cc80
        PG_EM_PRT_PSV0_0_PG_EM_PRT_PSV0 = 0xf
        PG_EM_PRT_PSV0_0_PG_EM_PRT_PSV0_OFFSET = 0
        PG_EM_PRT_PSV0_0_PG_EM_PRT_PSV0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV1_0
        PG_EM_PRT_PSV1_0 = 0x21cc84
        PG_EM_PRT_PSV1_0_PG_EM_PRT_PSV1 = 0xf
        PG_EM_PRT_PSV1_0_PG_EM_PRT_PSV1_OFFSET = 0
        PG_EM_PRT_PSV1_0_PG_EM_PRT_PSV1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV2_0
        PG_EM_PRT_PSV2_0 = 0x21cc88
        PG_EM_PRT_PSV2_0_PG_EM_PRT_PSV2 = 0xf
        PG_EM_PRT_PSV2_0_PG_EM_PRT_PSV2_OFFSET = 0
        PG_EM_PRT_PSV2_0_PG_EM_PRT_PSV2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV3_0
        PG_EM_PRT_PSV3_0 = 0x21cc8c
        PG_EM_PRT_PSV3_0_PG_EM_PRT_PSV3 = 0xf
        PG_EM_PRT_PSV3_0_PG_EM_PRT_PSV3_OFFSET = 0
        PG_EM_PRT_PSV3_0_PG_EM_PRT_PSV3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_FLG_DEL_0
        PG_OUT_FLG_DEL_0 = 0x21cc90
        PG_OUT_FLG_DEL_0_PG_OUT_FLG_DEL = 0xf
        PG_OUT_FLG_DEL_0_PG_OUT_FLG_DEL_OFFSET = 0
        PG_OUT_FLG_DEL_0_PG_OUT_FLG_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_ACML_RAM_ADDR_0
        PG_ANC_ACML_RAM_ADDR_0 = 0x21cc94
        PG_ANC_ACML_RAM_ADDR_0_PG_ANC_ACML_RAM_ADDR = 0x3ff
        PG_ANC_ACML_RAM_ADDR_0_PG_ANC_ACML_RAM_ADDR_OFFSET = 0
        PG_ANC_ACML_RAM_ADDR_0_PG_ANC_ACML_RAM_ADDR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_ACML_OVFL_0
        PG_ANC_ACML_OVFL_0 = 0x21cc98
        PG_ANC_ACML_OVFL_0_PG_ANC_ACML_OVFL = 0x1
        PG_ANC_ACML_OVFL_0_PG_ANC_ACML_OVFL_OFFSET = 0
        PG_ANC_ACML_OVFL_0_PG_ANC_ACML_OVFL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_DEL_2_0
        PG_SF_DEL_2_0 = 0x21cc9c
        PG_SF_DEL_2_0_PG_SF_DEL_2 = 0x1
        PG_SF_DEL_2_0_PG_SF_DEL_2_OFFSET = 0
        PG_SF_DEL_2_0_PG_SF_DEL_2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_BACK_DEL_2_0
        PG_SF_BACK_DEL_2_0 = 0x21cca0
        PG_SF_BACK_DEL_2_0_PG_SF_BACK_DEL_2 = 0x1
        PG_SF_BACK_DEL_2_0_PG_SF_BACK_DEL_2_OFFSET = 0
        PG_SF_BACK_DEL_2_0_PG_SF_BACK_DEL_2_RESET = 0x0
 
        #class DPIN96_OMNI : #OMNIL
        # Definitions for OMNIL_OMNIL::OM_CH_REG_1
        OM_CH_REG_1 = 0x600004
        OM_CH_REG_1_OM_CH_REG = 0x1fff
        OM_CH_REG_1_OM_CH_REG_OFFSET = 0
        OM_CH_REG_1_OM_CH_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_PG_STRT_1
        OM_PG_STRT_1 = 0x600008
        OM_PG_STRT_1_OM_PG_STRT = 0x1
        OM_PG_STRT_1_OM_PG_STRT_OFFSET = 0
        OM_PG_STRT_1_OM_PG_STRT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_PG_STOP_1
        OM_PG_STOP_1 = 0x60000c
        OM_PG_STOP_1_OM_PG_STOP = 0x1
        OM_PG_STOP_1_OM_PG_STOP_OFFSET = 0
        OM_PG_STOP_1_OM_PG_STOP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_DUM_1
        OM_DUM_1 = 0x600010
        OM_DUM_1_OM_DUM = 0xffffffff
        OM_DUM_1_OM_DUM_OFFSET = 0
        OM_DUM_1_OM_DUM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_INV_RD_1
        OM_INV_RD_1 = 0x600014
        OM_INV_RD_1_OM_INV_RD = 0x1
        OM_INV_RD_1_OM_INV_RD_OFFSET = 0
        OM_INV_RD_1_OM_INV_RD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CYC_CMP_1
        PG_CYC_CMP_1 = 0x600040
        PG_CYC_CMP_1_PG_CYC_CMP = 0xffffffff
        PG_CYC_CMP_1_PG_CYC_CMP_OFFSET = 0
        PG_CYC_CMP_1_PG_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CYC_CNTR_1
        PG_CYC_CNTR_1 = 0x600044
        PG_CYC_CNTR_1_PG_CYC_CNTR = 0xffffffff
        PG_CYC_CNTR_1_PG_CYC_CNTR_OFFSET = 0
        PG_CYC_CNTR_1_PG_CYC_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG_EN0_1
        PG_FLG_EN0_1 = 0x600048
        PG_FLG_EN0_1_PG_FLG_EN0 = 0xffffffff
        PG_FLG_EN0_1_PG_FLG_EN0_OFFSET = 0
        PG_FLG_EN0_1_PG_FLG_EN0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG_EN1_1
        PG_FLG_EN1_1 = 0x60004c
        PG_FLG_EN1_1_PG_FLG_EN1 = 0xff
        PG_FLG_EN1_1_PG_FLG_EN1_OFFSET = 0
        PG_FLG_EN1_1_PG_FLG_EN1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG0_1
        PG_FLG0_1 = 0x600050
        PG_FLG0_1_PG_FLG0 = 0xffffffff
        PG_FLG0_1_PG_FLG0_OFFSET = 0
        PG_FLG0_1_PG_FLG0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG1_1
        PG_FLG1_1 = 0x600054
        PG_FLG1_1_PG_FLG1 = 0xff
        PG_FLG1_1_PG_FLG1_OFFSET = 0
        PG_FLG1_1_PG_FLG1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LC0_1
        PG_LC0_1 = 0x600060
        PG_LC0_1_PG_LC0 = 0xffffffff
        PG_LC0_1_PG_LC0_OFFSET = 0
        PG_LC0_1_PG_LC0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LC1_1
        PG_LC1_1 = 0x600064
        PG_LC1_1_PG_LC1 = 0xffffffff
        PG_LC1_1_PG_LC1_OFFSET = 0
        PG_LC1_1_PG_LC1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LC2_1
        PG_LC2_1 = 0x600068
        PG_LC2_1_PG_LC2 = 0xffffffff
        PG_LC2_1_PG_LC2_OFFSET = 0
        PG_LC2_1_PG_LC2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LC3_1
        PG_LC3_1 = 0x60006c
        PG_LC3_1_PG_LC3 = 0xffffffff
        PG_LC3_1_PG_LC3_OFFSET = 0
        PG_LC3_1_PG_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_REF_ADD_1
        PG_REF_ADD_1 = 0x600070
        PG_REF_ADD_1_PG_REF_ADD = 0x7ff
        PG_REF_ADD_1_PG_REF_ADD_OFFSET = 0
        PG_REF_ADD_1_PG_REF_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_REF_PRE_1
        PG_REF_PRE_1 = 0x600074
        PG_REF_PRE_1_PG_REF_PRE = 0xffffffff
        PG_REF_PRE_1_PG_REF_PRE_OFFSET = 0
        PG_REF_PRE_1_PG_REF_PRE_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_RPT_1
        PG_RPT_1 = 0x600078
        PG_RPT_1_PG_RPT = 0xffffffff
        PG_RPT_1_PG_RPT_OFFSET = 0
        PG_RPT_1_PG_RPT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM_ADD_1
        PG_URAM_ADD_1 = 0x60007c
        PG_URAM_ADD_1_PG_URAM_ADD = 0x7ff
        PG_URAM_ADD_1_PG_URAM_ADD_OFFSET = 0
        PG_URAM_ADD_1_PG_URAM_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CYC_MOD_1
        PG_CYC_MOD_1 = 0x600080
        PG_CYC_MOD_1_PG_CYC_MOD = 0x1
        PG_CYC_MOD_1_PG_CYC_MOD_OFFSET = 0
        PG_CYC_MOD_1_PG_CYC_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_REF_MOD_1
        PG_REF_MOD_1 = 0x600084
        PG_REF_MOD_1_PG_REF_MOD = 0x1
        PG_REF_MOD_1_PG_REF_MOD_OFFSET = 0
        PG_REF_MOD_1_PG_REF_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CYC_CMP_STOP_EN_1
        PG_CYC_CMP_STOP_EN_1 = 0x600088
        PG_CYC_CMP_STOP_EN_1_PG_CYC_CMP_STOP_EN = 0x1
        PG_CYC_CMP_STOP_EN_1_PG_CYC_CMP_STOP_EN_OFFSET = 0
        PG_CYC_CMP_STOP_EN_1_PG_CYC_CMP_STOP_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_STRT_PER_1
        TG_STRT_PER_1 = 0x60008c
        TG_STRT_PER_1_TG_STRT_PER = 0x1
        TG_STRT_PER_1_TG_STRT_PER_OFFSET = 0
        TG_STRT_PER_1_TG_STRT_PER_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_FRC_DFLT_PER_1
        TG_FRC_DFLT_PER_1 = 0x600090
        TG_FRC_DFLT_PER_1_TG_FRC_DFLT_PER = 0x1
        TG_FRC_DFLT_PER_1_TG_FRC_DFLT_PER_OFFSET = 0
        TG_FRC_DFLT_PER_1_TG_FRC_DFLT_PER_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_DFLT_PER_VAL_1
        TG_DFLT_PER_VAL_1 = 0x600094
        TG_DFLT_PER_VAL_1_TG_DFLT_PER_VAL = 0xffffff
        TG_DFLT_PER_VAL_1_TG_DFLT_PER_VAL_OFFSET = 0
        TG_DFLT_PER_VAL_1_TG_DFLT_PER_VAL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_SCF_CMP_1
        TG_SCF_CMP_1 = 0x600098
        TG_SCF_CMP_1_TG_SCF_CMP = 0x7fff
        TG_SCF_CMP_1_TG_SCF_CMP_OFFSET = 0
        TG_SCF_CMP_1_TG_SCF_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_AX_1
        PG_CG_CMP_AX_1 = 0x600100
        PG_CG_CMP_AX_1_PG_CG_CMP_AX = 0xffff
        PG_CG_CMP_AX_1_PG_CG_CMP_AX_OFFSET = 0
        PG_CG_CMP_AX_1_PG_CG_CMP_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_AY_1
        PG_CG_CMP_AY_1 = 0x600104
        PG_CG_CMP_AY_1_PG_CG_CMP_AY = 0xffff
        PG_CG_CMP_AY_1_PG_CG_CMP_AY_OFFSET = 0
        PG_CG_CMP_AY_1_PG_CG_CMP_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_AZ_1
        PG_CG_CMP_AZ_1 = 0x600108
        PG_CG_CMP_AZ_1_PG_CG_CMP_AZ = 0xff
        PG_CG_CMP_AZ_1_PG_CG_CMP_AZ_OFFSET = 0
        PG_CG_CMP_AZ_1_PG_CG_CMP_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_BX_1
        PG_CG_CMP_BX_1 = 0x60010c
        PG_CG_CMP_BX_1_PG_CG_CMP_BX = 0xffff
        PG_CG_CMP_BX_1_PG_CG_CMP_BX_OFFSET = 0
        PG_CG_CMP_BX_1_PG_CG_CMP_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_BY_1
        PG_CG_CMP_BY_1 = 0x600110
        PG_CG_CMP_BY_1_PG_CG_CMP_BY = 0xffff
        PG_CG_CMP_BY_1_PG_CG_CMP_BY_OFFSET = 0
        PG_CG_CMP_BY_1_PG_CG_CMP_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_BZ_1
        PG_CG_CMP_BZ_1 = 0x600114
        PG_CG_CMP_BZ_1_PG_CG_CMP_BZ = 0xff
        PG_CG_CMP_BZ_1_PG_CG_CMP_BZ_OFFSET = 0
        PG_CG_CMP_BZ_1_PG_CG_CMP_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_CX_1
        PG_CG_CMP_CX_1 = 0x600118
        PG_CG_CMP_CX_1_PG_CG_CMP_CX = 0xffff
        PG_CG_CMP_CX_1_PG_CG_CMP_CX_OFFSET = 0
        PG_CG_CMP_CX_1_PG_CG_CMP_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_CY_1
        PG_CG_CMP_CY_1 = 0x60011c
        PG_CG_CMP_CY_1_PG_CG_CMP_CY = 0xffff
        PG_CG_CMP_CY_1_PG_CG_CMP_CY_OFFSET = 0
        PG_CG_CMP_CY_1_PG_CG_CMP_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_CZ_1
        PG_CG_CMP_CZ_1 = 0x600120
        PG_CG_CMP_CZ_1_PG_CG_CMP_CZ = 0xff
        PG_CG_CMP_CZ_1_PG_CG_CMP_CZ_OFFSET = 0
        PG_CG_CMP_CZ_1_PG_CG_CMP_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_DX_1
        PG_CG_CMP_DX_1 = 0x600124
        PG_CG_CMP_DX_1_PG_CG_CMP_DX = 0xffff
        PG_CG_CMP_DX_1_PG_CG_CMP_DX_OFFSET = 0
        PG_CG_CMP_DX_1_PG_CG_CMP_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_DY_1
        PG_CG_CMP_DY_1 = 0x600128
        PG_CG_CMP_DY_1_PG_CG_CMP_DY = 0xffff
        PG_CG_CMP_DY_1_PG_CG_CMP_DY_OFFSET = 0
        PG_CG_CMP_DY_1_PG_CG_CMP_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_DZ_1
        PG_CG_CMP_DZ_1 = 0x60012c
        PG_CG_CMP_DZ_1_PG_CG_CMP_DZ = 0xff
        PG_CG_CMP_DZ_1_PG_CG_CMP_DZ_OFFSET = 0
        PG_CG_CMP_DZ_1_PG_CG_CMP_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_EX_1
        PG_CG_CMP_EX_1 = 0x600130
        PG_CG_CMP_EX_1_PG_CG_CMP_EX = 0xffff
        PG_CG_CMP_EX_1_PG_CG_CMP_EX_OFFSET = 0
        PG_CG_CMP_EX_1_PG_CG_CMP_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_EY_1
        PG_CG_CMP_EY_1 = 0x600134
        PG_CG_CMP_EY_1_PG_CG_CMP_EY = 0xffff
        PG_CG_CMP_EY_1_PG_CG_CMP_EY_OFFSET = 0
        PG_CG_CMP_EY_1_PG_CG_CMP_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_EZ_1
        PG_CG_CMP_EZ_1 = 0x600138
        PG_CG_CMP_EZ_1_PG_CG_CMP_EZ = 0xff
        PG_CG_CMP_EZ_1_PG_CG_CMP_EZ_OFFSET = 0
        PG_CG_CMP_EZ_1_PG_CG_CMP_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_FX_1
        PG_CG_CMP_FX_1 = 0x60013c
        PG_CG_CMP_FX_1_PG_CG_CMP_FX = 0xffff
        PG_CG_CMP_FX_1_PG_CG_CMP_FX_OFFSET = 0
        PG_CG_CMP_FX_1_PG_CG_CMP_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_FY_1
        PG_CG_CMP_FY_1 = 0x600140
        PG_CG_CMP_FY_1_PG_CG_CMP_FY = 0xffff
        PG_CG_CMP_FY_1_PG_CG_CMP_FY_OFFSET = 0
        PG_CG_CMP_FY_1_PG_CG_CMP_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CMP_FZ_1
        PG_CG_CMP_FZ_1 = 0x600144
        PG_CG_CMP_FZ_1_PG_CG_CMP_FZ = 0xff
        PG_CG_CMP_FZ_1_PG_CG_CMP_FZ_OFFSET = 0
        PG_CG_CMP_FZ_1_PG_CG_CMP_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_AX_1
        PG_CG_EN_AX_1 = 0x600180
        PG_CG_EN_AX_1_PG_CG_EN_AX = 0xffff
        PG_CG_EN_AX_1_PG_CG_EN_AX_OFFSET = 0
        PG_CG_EN_AX_1_PG_CG_EN_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_AY_1
        PG_CG_EN_AY_1 = 0x600184
        PG_CG_EN_AY_1_PG_CG_EN_AY = 0xffff
        PG_CG_EN_AY_1_PG_CG_EN_AY_OFFSET = 0
        PG_CG_EN_AY_1_PG_CG_EN_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_AZ_1
        PG_CG_EN_AZ_1 = 0x600188
        PG_CG_EN_AZ_1_PG_CG_EN_AZ = 0xff
        PG_CG_EN_AZ_1_PG_CG_EN_AZ_OFFSET = 0
        PG_CG_EN_AZ_1_PG_CG_EN_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_BX_1
        PG_CG_EN_BX_1 = 0x60018c
        PG_CG_EN_BX_1_PG_CG_EN_BX = 0xffff
        PG_CG_EN_BX_1_PG_CG_EN_BX_OFFSET = 0
        PG_CG_EN_BX_1_PG_CG_EN_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_BY_1
        PG_CG_EN_BY_1 = 0x600190
        PG_CG_EN_BY_1_PG_CG_EN_BY = 0xffff
        PG_CG_EN_BY_1_PG_CG_EN_BY_OFFSET = 0
        PG_CG_EN_BY_1_PG_CG_EN_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_BZ_1
        PG_CG_EN_BZ_1 = 0x600194
        PG_CG_EN_BZ_1_PG_CG_EN_BZ = 0xff
        PG_CG_EN_BZ_1_PG_CG_EN_BZ_OFFSET = 0
        PG_CG_EN_BZ_1_PG_CG_EN_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_CX_1
        PG_CG_EN_CX_1 = 0x600198
        PG_CG_EN_CX_1_PG_CG_EN_CX = 0xffff
        PG_CG_EN_CX_1_PG_CG_EN_CX_OFFSET = 0
        PG_CG_EN_CX_1_PG_CG_EN_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_CY_1
        PG_CG_EN_CY_1 = 0x60019c
        PG_CG_EN_CY_1_PG_CG_EN_CY = 0xffff
        PG_CG_EN_CY_1_PG_CG_EN_CY_OFFSET = 0
        PG_CG_EN_CY_1_PG_CG_EN_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_CZ_1
        PG_CG_EN_CZ_1 = 0x6001a0
        PG_CG_EN_CZ_1_PG_CG_EN_CZ = 0xff
        PG_CG_EN_CZ_1_PG_CG_EN_CZ_OFFSET = 0
        PG_CG_EN_CZ_1_PG_CG_EN_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_DX_1
        PG_CG_EN_DX_1 = 0x6001a4
        PG_CG_EN_DX_1_PG_CG_EN_DX = 0xffff
        PG_CG_EN_DX_1_PG_CG_EN_DX_OFFSET = 0
        PG_CG_EN_DX_1_PG_CG_EN_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_DY_1
        PG_CG_EN_DY_1 = 0x6001a8
        PG_CG_EN_DY_1_PG_CG_EN_DY = 0xffff
        PG_CG_EN_DY_1_PG_CG_EN_DY_OFFSET = 0
        PG_CG_EN_DY_1_PG_CG_EN_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_DZ_1
        PG_CG_EN_DZ_1 = 0x6001ac
        PG_CG_EN_DZ_1_PG_CG_EN_DZ = 0xff
        PG_CG_EN_DZ_1_PG_CG_EN_DZ_OFFSET = 0
        PG_CG_EN_DZ_1_PG_CG_EN_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_EX_1
        PG_CG_EN_EX_1 = 0x6001b0
        PG_CG_EN_EX_1_PG_CG_EN_EX = 0xffff
        PG_CG_EN_EX_1_PG_CG_EN_EX_OFFSET = 0
        PG_CG_EN_EX_1_PG_CG_EN_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_EY_1
        PG_CG_EN_EY_1 = 0x6001b4
        PG_CG_EN_EY_1_PG_CG_EN_EY = 0xffff
        PG_CG_EN_EY_1_PG_CG_EN_EY_OFFSET = 0
        PG_CG_EN_EY_1_PG_CG_EN_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_EZ_1
        PG_CG_EN_EZ_1 = 0x6001b8
        PG_CG_EN_EZ_1_PG_CG_EN_EZ = 0xff
        PG_CG_EN_EZ_1_PG_CG_EN_EZ_OFFSET = 0
        PG_CG_EN_EZ_1_PG_CG_EN_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_FX_1
        PG_CG_EN_FX_1 = 0x6001bc
        PG_CG_EN_FX_1_PG_CG_EN_FX = 0xffff
        PG_CG_EN_FX_1_PG_CG_EN_FX_OFFSET = 0
        PG_CG_EN_FX_1_PG_CG_EN_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_FY_1
        PG_CG_EN_FY_1 = 0x6001c0
        PG_CG_EN_FY_1_PG_CG_EN_FY = 0xffff
        PG_CG_EN_FY_1_PG_CG_EN_FY_OFFSET = 0
        PG_CG_EN_FY_1_PG_CG_EN_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EN_FZ_1
        PG_CG_EN_FZ_1 = 0x6001c4
        PG_CG_EN_FZ_1_PG_CG_EN_FZ = 0xff
        PG_CG_EN_FZ_1_PG_CG_EN_FZ_OFFSET = 0
        PG_CG_EN_FZ_1_PG_CG_EN_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_AX_1
        PG_CG_IDX_AX_1 = 0x600200
        PG_CG_IDX_AX_1_PG_CG_IDX_AX = 0xf
        PG_CG_IDX_AX_1_PG_CG_IDX_AX_OFFSET = 0
        PG_CG_IDX_AX_1_PG_CG_IDX_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_AY_1
        PG_CG_IDX_AY_1 = 0x600204
        PG_CG_IDX_AY_1_PG_CG_IDX_AY = 0xf
        PG_CG_IDX_AY_1_PG_CG_IDX_AY_OFFSET = 0
        PG_CG_IDX_AY_1_PG_CG_IDX_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_AZ_1
        PG_CG_IDX_AZ_1 = 0x600208
        PG_CG_IDX_AZ_1_PG_CG_IDX_AZ = 0xf
        PG_CG_IDX_AZ_1_PG_CG_IDX_AZ_OFFSET = 0
        PG_CG_IDX_AZ_1_PG_CG_IDX_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_BX_1
        PG_CG_IDX_BX_1 = 0x60020c
        PG_CG_IDX_BX_1_PG_CG_IDX_BX = 0xf
        PG_CG_IDX_BX_1_PG_CG_IDX_BX_OFFSET = 0
        PG_CG_IDX_BX_1_PG_CG_IDX_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_BY_1
        PG_CG_IDX_BY_1 = 0x600210
        PG_CG_IDX_BY_1_PG_CG_IDX_BY = 0xf
        PG_CG_IDX_BY_1_PG_CG_IDX_BY_OFFSET = 0
        PG_CG_IDX_BY_1_PG_CG_IDX_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_BZ_1
        PG_CG_IDX_BZ_1 = 0x600214
        PG_CG_IDX_BZ_1_PG_CG_IDX_BZ = 0xf
        PG_CG_IDX_BZ_1_PG_CG_IDX_BZ_OFFSET = 0
        PG_CG_IDX_BZ_1_PG_CG_IDX_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_CX_1
        PG_CG_IDX_CX_1 = 0x600218
        PG_CG_IDX_CX_1_PG_CG_IDX_CX = 0xf
        PG_CG_IDX_CX_1_PG_CG_IDX_CX_OFFSET = 0
        PG_CG_IDX_CX_1_PG_CG_IDX_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_CY_1
        PG_CG_IDX_CY_1 = 0x60021c
        PG_CG_IDX_CY_1_PG_CG_IDX_CY = 0xf
        PG_CG_IDX_CY_1_PG_CG_IDX_CY_OFFSET = 0
        PG_CG_IDX_CY_1_PG_CG_IDX_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_CZ_1
        PG_CG_IDX_CZ_1 = 0x600220
        PG_CG_IDX_CZ_1_PG_CG_IDX_CZ = 0xf
        PG_CG_IDX_CZ_1_PG_CG_IDX_CZ_OFFSET = 0
        PG_CG_IDX_CZ_1_PG_CG_IDX_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_DX_1
        PG_CG_IDX_DX_1 = 0x600224
        PG_CG_IDX_DX_1_PG_CG_IDX_DX = 0xf
        PG_CG_IDX_DX_1_PG_CG_IDX_DX_OFFSET = 0
        PG_CG_IDX_DX_1_PG_CG_IDX_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_DY_1
        PG_CG_IDX_DY_1 = 0x600228
        PG_CG_IDX_DY_1_PG_CG_IDX_DY = 0xf
        PG_CG_IDX_DY_1_PG_CG_IDX_DY_OFFSET = 0
        PG_CG_IDX_DY_1_PG_CG_IDX_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_DZ_1
        PG_CG_IDX_DZ_1 = 0x60022c
        PG_CG_IDX_DZ_1_PG_CG_IDX_DZ = 0xf
        PG_CG_IDX_DZ_1_PG_CG_IDX_DZ_OFFSET = 0
        PG_CG_IDX_DZ_1_PG_CG_IDX_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_EX_1
        PG_CG_IDX_EX_1 = 0x600230
        PG_CG_IDX_EX_1_PG_CG_IDX_EX = 0xf
        PG_CG_IDX_EX_1_PG_CG_IDX_EX_OFFSET = 0
        PG_CG_IDX_EX_1_PG_CG_IDX_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_EY_1
        PG_CG_IDX_EY_1 = 0x600234
        PG_CG_IDX_EY_1_PG_CG_IDX_EY = 0xf
        PG_CG_IDX_EY_1_PG_CG_IDX_EY_OFFSET = 0
        PG_CG_IDX_EY_1_PG_CG_IDX_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_EZ_1
        PG_CG_IDX_EZ_1 = 0x600238
        PG_CG_IDX_EZ_1_PG_CG_IDX_EZ = 0xf
        PG_CG_IDX_EZ_1_PG_CG_IDX_EZ_OFFSET = 0
        PG_CG_IDX_EZ_1_PG_CG_IDX_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_FX_1
        PG_CG_IDX_FX_1 = 0x60023c
        PG_CG_IDX_FX_1_PG_CG_IDX_FX = 0xf
        PG_CG_IDX_FX_1_PG_CG_IDX_FX_OFFSET = 0
        PG_CG_IDX_FX_1_PG_CG_IDX_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_FY_1
        PG_CG_IDX_FY_1 = 0x600240
        PG_CG_IDX_FY_1_PG_CG_IDX_FY = 0xf
        PG_CG_IDX_FY_1_PG_CG_IDX_FY_OFFSET = 0
        PG_CG_IDX_FY_1_PG_CG_IDX_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_IDX_FZ_1
        PG_CG_IDX_FZ_1 = 0x600244
        PG_CG_IDX_FZ_1_PG_CG_IDX_FZ = 0xf
        PG_CG_IDX_FZ_1_PG_CG_IDX_FZ_OFFSET = 0
        PG_CG_IDX_FZ_1_PG_CG_IDX_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_AX_1
        PG_CG_PRE_AX_1 = 0x600280
        PG_CG_PRE_AX_1_PG_CG_PRE_AX = 0xffff
        PG_CG_PRE_AX_1_PG_CG_PRE_AX_OFFSET = 0
        PG_CG_PRE_AX_1_PG_CG_PRE_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_AY_1
        PG_CG_PRE_AY_1 = 0x600284
        PG_CG_PRE_AY_1_PG_CG_PRE_AY = 0xffff
        PG_CG_PRE_AY_1_PG_CG_PRE_AY_OFFSET = 0
        PG_CG_PRE_AY_1_PG_CG_PRE_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_AZ_1
        PG_CG_PRE_AZ_1 = 0x600288
        PG_CG_PRE_AZ_1_PG_CG_PRE_AZ = 0xff
        PG_CG_PRE_AZ_1_PG_CG_PRE_AZ_OFFSET = 0
        PG_CG_PRE_AZ_1_PG_CG_PRE_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_BX_1
        PG_CG_PRE_BX_1 = 0x60028c
        PG_CG_PRE_BX_1_PG_CG_PRE_BX = 0xffff
        PG_CG_PRE_BX_1_PG_CG_PRE_BX_OFFSET = 0
        PG_CG_PRE_BX_1_PG_CG_PRE_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_BY_1
        PG_CG_PRE_BY_1 = 0x600290
        PG_CG_PRE_BY_1_PG_CG_PRE_BY = 0xffff
        PG_CG_PRE_BY_1_PG_CG_PRE_BY_OFFSET = 0
        PG_CG_PRE_BY_1_PG_CG_PRE_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_BZ_1
        PG_CG_PRE_BZ_1 = 0x600294
        PG_CG_PRE_BZ_1_PG_CG_PRE_BZ = 0xff
        PG_CG_PRE_BZ_1_PG_CG_PRE_BZ_OFFSET = 0
        PG_CG_PRE_BZ_1_PG_CG_PRE_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_CX_1
        PG_CG_PRE_CX_1 = 0x600298
        PG_CG_PRE_CX_1_PG_CG_PRE_CX = 0xffff
        PG_CG_PRE_CX_1_PG_CG_PRE_CX_OFFSET = 0
        PG_CG_PRE_CX_1_PG_CG_PRE_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_CY_1
        PG_CG_PRE_CY_1 = 0x60029c
        PG_CG_PRE_CY_1_PG_CG_PRE_CY = 0xffff
        PG_CG_PRE_CY_1_PG_CG_PRE_CY_OFFSET = 0
        PG_CG_PRE_CY_1_PG_CG_PRE_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_CZ_1
        PG_CG_PRE_CZ_1 = 0x6002a0
        PG_CG_PRE_CZ_1_PG_CG_PRE_CZ = 0xff
        PG_CG_PRE_CZ_1_PG_CG_PRE_CZ_OFFSET = 0
        PG_CG_PRE_CZ_1_PG_CG_PRE_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_DX_1
        PG_CG_PRE_DX_1 = 0x6002a4
        PG_CG_PRE_DX_1_PG_CG_PRE_DX = 0xffff
        PG_CG_PRE_DX_1_PG_CG_PRE_DX_OFFSET = 0
        PG_CG_PRE_DX_1_PG_CG_PRE_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_DY_1
        PG_CG_PRE_DY_1 = 0x6002a8
        PG_CG_PRE_DY_1_PG_CG_PRE_DY = 0xffff
        PG_CG_PRE_DY_1_PG_CG_PRE_DY_OFFSET = 0
        PG_CG_PRE_DY_1_PG_CG_PRE_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_DZ_1
        PG_CG_PRE_DZ_1 = 0x6002ac
        PG_CG_PRE_DZ_1_PG_CG_PRE_DZ = 0xff
        PG_CG_PRE_DZ_1_PG_CG_PRE_DZ_OFFSET = 0
        PG_CG_PRE_DZ_1_PG_CG_PRE_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_EX_1
        PG_CG_PRE_EX_1 = 0x6002b0
        PG_CG_PRE_EX_1_PG_CG_PRE_EX = 0xffff
        PG_CG_PRE_EX_1_PG_CG_PRE_EX_OFFSET = 0
        PG_CG_PRE_EX_1_PG_CG_PRE_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_EY_1
        PG_CG_PRE_EY_1 = 0x6002b4
        PG_CG_PRE_EY_1_PG_CG_PRE_EY = 0xffff
        PG_CG_PRE_EY_1_PG_CG_PRE_EY_OFFSET = 0
        PG_CG_PRE_EY_1_PG_CG_PRE_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_EZ_1
        PG_CG_PRE_EZ_1 = 0x6002b8
        PG_CG_PRE_EZ_1_PG_CG_PRE_EZ = 0xff
        PG_CG_PRE_EZ_1_PG_CG_PRE_EZ_OFFSET = 0
        PG_CG_PRE_EZ_1_PG_CG_PRE_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_FX_1
        PG_CG_PRE_FX_1 = 0x6002bc
        PG_CG_PRE_FX_1_PG_CG_PRE_FX = 0xffff
        PG_CG_PRE_FX_1_PG_CG_PRE_FX_OFFSET = 0
        PG_CG_PRE_FX_1_PG_CG_PRE_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_FY_1
        PG_CG_PRE_FY_1 = 0x6002c0
        PG_CG_PRE_FY_1_PG_CG_PRE_FY = 0xffff
        PG_CG_PRE_FY_1_PG_CG_PRE_FY_OFFSET = 0
        PG_CG_PRE_FY_1_PG_CG_PRE_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_PRE_FZ_1
        PG_CG_PRE_FZ_1 = 0x6002c4
        PG_CG_PRE_FZ_1_PG_CG_PRE_FZ = 0xff
        PG_CG_PRE_FZ_1_PG_CG_PRE_FZ_OFFSET = 0
        PG_CG_PRE_FZ_1_PG_CG_PRE_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_AX_1
        PG_CG_AX_1 = 0x600300
        PG_CG_AX_1_PG_CG_AX = 0xffff
        PG_CG_AX_1_PG_CG_AX_OFFSET = 0
        PG_CG_AX_1_PG_CG_AX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_AY_1
        PG_CG_AY_1 = 0x600304
        PG_CG_AY_1_PG_CG_AY = 0xffff
        PG_CG_AY_1_PG_CG_AY_OFFSET = 0
        PG_CG_AY_1_PG_CG_AY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_AZ_1
        PG_CG_AZ_1 = 0x600308
        PG_CG_AZ_1_PG_CG_AZ = 0xff
        PG_CG_AZ_1_PG_CG_AZ_OFFSET = 0
        PG_CG_AZ_1_PG_CG_AZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_BX_1
        PG_CG_BX_1 = 0x60030c
        PG_CG_BX_1_PG_CG_BX = 0xffff
        PG_CG_BX_1_PG_CG_BX_OFFSET = 0
        PG_CG_BX_1_PG_CG_BX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_BY_1
        PG_CG_BY_1 = 0x600310
        PG_CG_BY_1_PG_CG_BY = 0xffff
        PG_CG_BY_1_PG_CG_BY_OFFSET = 0
        PG_CG_BY_1_PG_CG_BY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_BZ_1
        PG_CG_BZ_1 = 0x600314
        PG_CG_BZ_1_PG_CG_BZ = 0xff
        PG_CG_BZ_1_PG_CG_BZ_OFFSET = 0
        PG_CG_BZ_1_PG_CG_BZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CX_1
        PG_CG_CX_1 = 0x600318
        PG_CG_CX_1_PG_CG_CX = 0xffff
        PG_CG_CX_1_PG_CG_CX_OFFSET = 0
        PG_CG_CX_1_PG_CG_CX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CY_1
        PG_CG_CY_1 = 0x60031c
        PG_CG_CY_1_PG_CG_CY = 0xffff
        PG_CG_CY_1_PG_CG_CY_OFFSET = 0
        PG_CG_CY_1_PG_CG_CY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_CZ_1
        PG_CG_CZ_1 = 0x600320
        PG_CG_CZ_1_PG_CG_CZ = 0xff
        PG_CG_CZ_1_PG_CG_CZ_OFFSET = 0
        PG_CG_CZ_1_PG_CG_CZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_DX_1
        PG_CG_DX_1 = 0x600324
        PG_CG_DX_1_PG_CG_DX = 0xffff
        PG_CG_DX_1_PG_CG_DX_OFFSET = 0
        PG_CG_DX_1_PG_CG_DX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_DY_1
        PG_CG_DY_1 = 0x600328
        PG_CG_DY_1_PG_CG_DY = 0xffff
        PG_CG_DY_1_PG_CG_DY_OFFSET = 0
        PG_CG_DY_1_PG_CG_DY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_DZ_1
        PG_CG_DZ_1 = 0x60032c
        PG_CG_DZ_1_PG_CG_DZ = 0xff
        PG_CG_DZ_1_PG_CG_DZ_OFFSET = 0
        PG_CG_DZ_1_PG_CG_DZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EX_1
        PG_CG_EX_1 = 0x600330
        PG_CG_EX_1_PG_CG_EX = 0xffff
        PG_CG_EX_1_PG_CG_EX_OFFSET = 0
        PG_CG_EX_1_PG_CG_EX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EY_1
        PG_CG_EY_1 = 0x600334
        PG_CG_EY_1_PG_CG_EY = 0xffff
        PG_CG_EY_1_PG_CG_EY_OFFSET = 0
        PG_CG_EY_1_PG_CG_EY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_EZ_1
        PG_CG_EZ_1 = 0x600338
        PG_CG_EZ_1_PG_CG_EZ = 0xff
        PG_CG_EZ_1_PG_CG_EZ_OFFSET = 0
        PG_CG_EZ_1_PG_CG_EZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_FX_1
        PG_CG_FX_1 = 0x60033c
        PG_CG_FX_1_PG_CG_FX = 0xffff
        PG_CG_FX_1_PG_CG_FX_OFFSET = 0
        PG_CG_FX_1_PG_CG_FX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_FY_1
        PG_CG_FY_1 = 0x600340
        PG_CG_FY_1_PG_CG_FY = 0xffff
        PG_CG_FY_1_PG_CG_FY_OFFSET = 0
        PG_CG_FY_1_PG_CG_FY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CG_FZ_1
        PG_CG_FZ_1 = 0x600344
        PG_CG_FZ_1_PG_CG_FZ = 0xff
        PG_CG_FZ_1_PG_CG_FZ_OFFSET = 0
        PG_CG_FZ_1_PG_CG_FZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_MA_1
        PG_SCR_MX_MA_1 = 0x600400
        PG_SCR_MX_MA_1_PG_SCR_MX_MA = 0x3f
        PG_SCR_MX_MA_1_PG_SCR_MX_MA_OFFSET = 0
        PG_SCR_MX_MA_1_PG_SCR_MX_MA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_MB_1
        PG_SCR_MX_MB_1 = 0x600440
        PG_SCR_MX_MB_1_PG_SCR_MX_MB = 0x3f
        PG_SCR_MX_MB_1_PG_SCR_MX_MB_OFFSET = 0
        PG_SCR_MX_MB_1_PG_SCR_MX_MB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_MC_1
        PG_SCR_MX_MC_1 = 0x600480
        PG_SCR_MX_MC_1_PG_SCR_MX_MC = 0x3f
        PG_SCR_MX_MC_1_PG_SCR_MX_MC_OFFSET = 0
        PG_SCR_MX_MC_1_PG_SCR_MX_MC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_EN_M_1
        PG_SCR_DB_MX_EN_M_1 = 0x6004c0
        PG_SCR_DB_MX_EN_M_1_PG_SCR_DB_MX_EN_M = 0x1
        PG_SCR_DB_MX_EN_M_1_PG_SCR_DB_MX_EN_M_OFFSET = 0
        PG_SCR_DB_MX_EN_M_1_PG_SCR_DB_MX_EN_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MX_1
        PG_SCR_DB_MX_DAT_MX_1 = 0x6004c4
        PG_SCR_DB_MX_DAT_MX_1_PG_SCR_DB_MX_DAT_MX = 0xffff
        PG_SCR_DB_MX_DAT_MX_1_PG_SCR_DB_MX_DAT_MX_OFFSET = 0
        PG_SCR_DB_MX_DAT_MX_1_PG_SCR_DB_MX_DAT_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MY_1
        PG_SCR_DB_MX_DAT_MY_1 = 0x6004c8
        PG_SCR_DB_MX_DAT_MY_1_PG_SCR_DB_MX_DAT_MY = 0xffff
        PG_SCR_DB_MX_DAT_MY_1_PG_SCR_DB_MX_DAT_MY_OFFSET = 0
        PG_SCR_DB_MX_DAT_MY_1_PG_SCR_DB_MX_DAT_MY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MZ_1
        PG_SCR_DB_MX_DAT_MZ_1 = 0x6004cc
        PG_SCR_DB_MX_DAT_MZ_1_PG_SCR_DB_MX_DAT_MZ = 0xff
        PG_SCR_DB_MX_DAT_MZ_1_PG_SCR_DB_MX_DAT_MZ_OFFSET = 0
        PG_SCR_DB_MX_DAT_MZ_1_PG_SCR_DB_MX_DAT_MZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_NA_1
        PG_SCR_MX_NA_1 = 0x600500
        PG_SCR_MX_NA_1_PG_SCR_MX_NA = 0x3f
        PG_SCR_MX_NA_1_PG_SCR_MX_NA_OFFSET = 0
        PG_SCR_MX_NA_1_PG_SCR_MX_NA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_NB_1
        PG_SCR_MX_NB_1 = 0x600540
        PG_SCR_MX_NB_1_PG_SCR_MX_NB = 0x3f
        PG_SCR_MX_NB_1_PG_SCR_MX_NB_OFFSET = 0
        PG_SCR_MX_NB_1_PG_SCR_MX_NB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_MX_NC_1
        PG_SCR_MX_NC_1 = 0x600580
        PG_SCR_MX_NC_1_PG_SCR_MX_NC = 0x3f
        PG_SCR_MX_NC_1_PG_SCR_MX_NC_OFFSET = 0
        PG_SCR_MX_NC_1_PG_SCR_MX_NC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_EN_N_1
        PG_SCR_DB_MX_EN_N_1 = 0x6005c0
        PG_SCR_DB_MX_EN_N_1_PG_SCR_DB_MX_EN_N = 0x1
        PG_SCR_DB_MX_EN_N_1_PG_SCR_DB_MX_EN_N_OFFSET = 0
        PG_SCR_DB_MX_EN_N_1_PG_SCR_DB_MX_EN_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NX_1
        PG_SCR_DB_MX_DAT_NX_1 = 0x6005c4
        PG_SCR_DB_MX_DAT_NX_1_PG_SCR_DB_MX_DAT_NX = 0xffff
        PG_SCR_DB_MX_DAT_NX_1_PG_SCR_DB_MX_DAT_NX_OFFSET = 0
        PG_SCR_DB_MX_DAT_NX_1_PG_SCR_DB_MX_DAT_NX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NY_1
        PG_SCR_DB_MX_DAT_NY_1 = 0x6005c8
        PG_SCR_DB_MX_DAT_NY_1_PG_SCR_DB_MX_DAT_NY = 0xffff
        PG_SCR_DB_MX_DAT_NY_1_PG_SCR_DB_MX_DAT_NY_OFFSET = 0
        PG_SCR_DB_MX_DAT_NY_1_PG_SCR_DB_MX_DAT_NY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NZ_1
        PG_SCR_DB_MX_DAT_NZ_1 = 0x6005cc
        PG_SCR_DB_MX_DAT_NZ_1_PG_SCR_DB_MX_DAT_NZ = 0xff
        PG_SCR_DB_MX_DAT_NZ_1_PG_SCR_DB_MX_DAT_NZ_OFFSET = 0
        PG_SCR_DB_MX_DAT_NZ_1_PG_SCR_DB_MX_DAT_NZ_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_OUT_M0_1
        PG_SCR_OUT_M0_1 = 0x6005d0
        PG_SCR_OUT_M0_1_PG_SCR_OUT_M0 = 0xffffffff
        PG_SCR_OUT_M0_1_PG_SCR_OUT_M0_OFFSET = 0
        PG_SCR_OUT_M0_1_PG_SCR_OUT_M0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_OUT_M1_1
        PG_SCR_OUT_M1_1 = 0x6005d4
        PG_SCR_OUT_M1_1_PG_SCR_OUT_M1 = 0xffff
        PG_SCR_OUT_M1_1_PG_SCR_OUT_M1_OFFSET = 0
        PG_SCR_OUT_M1_1_PG_SCR_OUT_M1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_OUT_N0_1
        PG_SCR_OUT_N0_1 = 0x6005d8
        PG_SCR_OUT_N0_1_PG_SCR_OUT_N0 = 0xffffffff
        PG_SCR_OUT_N0_1_PG_SCR_OUT_N0_OFFSET = 0
        PG_SCR_OUT_N0_1_PG_SCR_OUT_N0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_OUT_N1_1
        PG_SCR_OUT_N1_1 = 0x6005dc
        PG_SCR_OUT_N1_1_PG_SCR_OUT_N1 = 0xffff
        PG_SCR_OUT_N1_1_PG_SCR_OUT_N1_OFFSET = 0
        PG_SCR_OUT_N1_1_PG_SCR_OUT_N1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_ADD_1
        PG_HST_ADD_1 = 0x600600
        PG_HST_ADD_1_PG_HST_ADD = 0x3f
        PG_HST_ADD_1_PG_HST_ADD_OFFSET = 0
        PG_HST_ADD_1_PG_HST_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_OVER_1
        PG_HST_OVER_1 = 0x600604
        PG_HST_OVER_1_PG_HST_OVER = 0x1
        PG_HST_OVER_1_PG_HST_OVER_OFFSET = 0
        PG_HST_OVER_1_PG_HST_OVER_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC0_CMP_1
        PG_ARM_LC0_CMP_1 = 0x600610
        PG_ARM_LC0_CMP_1_PG_ARM_LC0_CMP = 0xffffffff
        PG_ARM_LC0_CMP_1_PG_ARM_LC0_CMP_OFFSET = 0
        PG_ARM_LC0_CMP_1_PG_ARM_LC0_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC1_CMP_1
        PG_ARM_LC1_CMP_1 = 0x600614
        PG_ARM_LC1_CMP_1_PG_ARM_LC1_CMP = 0xffffffff
        PG_ARM_LC1_CMP_1_PG_ARM_LC1_CMP_OFFSET = 0
        PG_ARM_LC1_CMP_1_PG_ARM_LC1_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC2_CMP_1
        PG_ARM_LC2_CMP_1 = 0x600618
        PG_ARM_LC2_CMP_1_PG_ARM_LC2_CMP = 0xffffffff
        PG_ARM_LC2_CMP_1_PG_ARM_LC2_CMP_OFFSET = 0
        PG_ARM_LC2_CMP_1_PG_ARM_LC2_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC3_CMP_1
        PG_ARM_LC3_CMP_1 = 0x60061c
        PG_ARM_LC3_CMP_1_PG_ARM_LC3_CMP = 0xffffffff
        PG_ARM_LC3_CMP_1_PG_ARM_LC3_CMP_OFFSET = 0
        PG_ARM_LC3_CMP_1_PG_ARM_LC3_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_URAM_CMP_1
        PG_ARM_URAM_CMP_1 = 0x600620
        PG_ARM_URAM_CMP_1_PG_ARM_URAM_CMP = 0x7ff
        PG_ARM_URAM_CMP_1_PG_ARM_URAM_CMP_OFFSET = 0
        PG_ARM_URAM_CMP_1_PG_ARM_URAM_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_RPT_CMP_1
        PG_ARM_RPT_CMP_1 = 0x600624
        PG_ARM_RPT_CMP_1_PG_ARM_RPT_CMP = 0xffffffff
        PG_ARM_RPT_CMP_1_PG_ARM_RPT_CMP_OFFSET = 0
        PG_ARM_RPT_CMP_1_PG_ARM_RPT_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_CYC_CMP_1
        PG_ARM_CYC_CMP_1 = 0x600628
        PG_ARM_CYC_CMP_1_PG_ARM_CYC_CMP = 0xffffffff
        PG_ARM_CYC_CMP_1_PG_ARM_CYC_CMP_OFFSET = 0
        PG_ARM_CYC_CMP_1_PG_ARM_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_REF_CMP_1
        PG_ARM_REF_CMP_1 = 0x60062c
        PG_ARM_REF_CMP_1_PG_ARM_REF_CMP = 0xffffffff
        PG_ARM_REF_CMP_1_PG_ARM_REF_CMP_OFFSET = 0
        PG_ARM_REF_CMP_1_PG_ARM_REF_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_STK_CMP_1
        PG_ARM_STK_CMP_1 = 0x600630
        PG_ARM_STK_CMP_1_PG_ARM_STK_CMP = 0xf
        PG_ARM_STK_CMP_1_PG_ARM_STK_CMP_OFFSET = 0
        PG_ARM_STK_CMP_1_PG_ARM_STK_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LVM_ADD_CMP_1
        PG_ARM_LVM_ADD_CMP_1 = 0x600634
        PG_ARM_LVM_ADD_CMP_1_PG_ARM_LVM_ADD_CMP = 0xffffffff
        PG_ARM_LVM_ADD_CMP_1_PG_ARM_LVM_ADD_CMP_OFFSET = 0
        PG_ARM_LVM_ADD_CMP_1_PG_ARM_LVM_ADD_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_MAT_CMP_1
        PG_ARM_MAT_CMP_1 = 0x600638
        PG_ARM_MAT_CMP_1_PG_ARM_MAT_CMP = 0xffff
        PG_ARM_MAT_CMP_1_PG_ARM_MAT_CMP_OFFSET = 0
        PG_ARM_MAT_CMP_1_PG_ARM_MAT_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LVM_CYC_CMP_1
        PG_ARM_LVM_CYC_CMP_1 = 0x60063c
        PG_ARM_LVM_CYC_CMP_1_PG_ARM_LVM_CYC_CMP = 0xffffffff
        PG_ARM_LVM_CYC_CMP_1_PG_ARM_LVM_CYC_CMP_OFFSET = 0
        PG_ARM_LVM_CYC_CMP_1_PG_ARM_LVM_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_CMP0_1
        PG_ARM_ADD_M_CMP0_1 = 0x600640
        PG_ARM_ADD_M_CMP0_1_PG_ARM_ADD_M_CMP0 = 0xffffffff
        PG_ARM_ADD_M_CMP0_1_PG_ARM_ADD_M_CMP0_OFFSET = 0
        PG_ARM_ADD_M_CMP0_1_PG_ARM_ADD_M_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_CMP1_1
        PG_ARM_ADD_M_CMP1_1 = 0x600644
        PG_ARM_ADD_M_CMP1_1_PG_ARM_ADD_M_CMP1 = 0xff
        PG_ARM_ADD_M_CMP1_1_PG_ARM_ADD_M_CMP1_OFFSET = 0
        PG_ARM_ADD_M_CMP1_1_PG_ARM_ADD_M_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_CMP0_1
        PG_ARM_ADD_N_CMP0_1 = 0x600648
        PG_ARM_ADD_N_CMP0_1_PG_ARM_ADD_N_CMP0 = 0xffffffff
        PG_ARM_ADD_N_CMP0_1_PG_ARM_ADD_N_CMP0_OFFSET = 0
        PG_ARM_ADD_N_CMP0_1_PG_ARM_ADD_N_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_CMP1_1
        PG_ARM_ADD_N_CMP1_1 = 0x60064c
        PG_ARM_ADD_N_CMP1_1_PG_ARM_ADD_N_CMP1 = 0xff
        PG_ARM_ADD_N_CMP1_1_PG_ARM_ADD_N_CMP1_OFFSET = 0
        PG_ARM_ADD_N_CMP1_1_PG_ARM_ADD_N_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_CMP0_1
        PG_ARM_DAT_M_CMP0_1 = 0x600650
        PG_ARM_DAT_M_CMP0_1_PG_ARM_DAT_M_CMP0 = 0xffffffff
        PG_ARM_DAT_M_CMP0_1_PG_ARM_DAT_M_CMP0_OFFSET = 0
        PG_ARM_DAT_M_CMP0_1_PG_ARM_DAT_M_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_CMP1_1
        PG_ARM_DAT_M_CMP1_1 = 0x600654
        PG_ARM_DAT_M_CMP1_1_PG_ARM_DAT_M_CMP1 = 0xf
        PG_ARM_DAT_M_CMP1_1_PG_ARM_DAT_M_CMP1_OFFSET = 0
        PG_ARM_DAT_M_CMP1_1_PG_ARM_DAT_M_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_CMP0_1
        PG_ARM_DAT_N_CMP0_1 = 0x600658
        PG_ARM_DAT_N_CMP0_1_PG_ARM_DAT_N_CMP0 = 0xffffffff
        PG_ARM_DAT_N_CMP0_1_PG_ARM_DAT_N_CMP0_OFFSET = 0
        PG_ARM_DAT_N_CMP0_1_PG_ARM_DAT_N_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_CMP1_1
        PG_ARM_DAT_N_CMP1_1 = 0x60065c
        PG_ARM_DAT_N_CMP1_1_PG_ARM_DAT_N_CMP1 = 0xf
        PG_ARM_DAT_N_CMP1_1_PG_ARM_DAT_N_CMP1_OFFSET = 0
        PG_ARM_DAT_N_CMP1_1_PG_ARM_DAT_N_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC0_CMP_1
        PG_TRIG_LC0_CMP_1 = 0x600660
        PG_TRIG_LC0_CMP_1_PG_TRIG_LC0_CMP = 0xffffffff
        PG_TRIG_LC0_CMP_1_PG_TRIG_LC0_CMP_OFFSET = 0
        PG_TRIG_LC0_CMP_1_PG_TRIG_LC0_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC1_CMP_1
        PG_TRIG_LC1_CMP_1 = 0x600664
        PG_TRIG_LC1_CMP_1_PG_TRIG_LC1_CMP = 0xffffffff
        PG_TRIG_LC1_CMP_1_PG_TRIG_LC1_CMP_OFFSET = 0
        PG_TRIG_LC1_CMP_1_PG_TRIG_LC1_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC2_CMP_1
        PG_TRIG_LC2_CMP_1 = 0x600668
        PG_TRIG_LC2_CMP_1_PG_TRIG_LC2_CMP = 0xffffffff
        PG_TRIG_LC2_CMP_1_PG_TRIG_LC2_CMP_OFFSET = 0
        PG_TRIG_LC2_CMP_1_PG_TRIG_LC2_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC3_CMP_1
        PG_TRIG_LC3_CMP_1 = 0x60066c
        PG_TRIG_LC3_CMP_1_PG_TRIG_LC3_CMP = 0xffffffff
        PG_TRIG_LC3_CMP_1_PG_TRIG_LC3_CMP_OFFSET = 0
        PG_TRIG_LC3_CMP_1_PG_TRIG_LC3_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_URAM_CMP_1
        PG_TRIG_URAM_CMP_1 = 0x600670
        PG_TRIG_URAM_CMP_1_PG_TRIG_URAM_CMP = 0x7ff
        PG_TRIG_URAM_CMP_1_PG_TRIG_URAM_CMP_OFFSET = 0
        PG_TRIG_URAM_CMP_1_PG_TRIG_URAM_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_RPT_CMP_1
        PG_TRIG_RPT_CMP_1 = 0x600674
        PG_TRIG_RPT_CMP_1_PG_TRIG_RPT_CMP = 0xffffffff
        PG_TRIG_RPT_CMP_1_PG_TRIG_RPT_CMP_OFFSET = 0
        PG_TRIG_RPT_CMP_1_PG_TRIG_RPT_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_CYC_CMP_1
        PG_TRIG_CYC_CMP_1 = 0x600678
        PG_TRIG_CYC_CMP_1_PG_TRIG_CYC_CMP = 0xffffffff
        PG_TRIG_CYC_CMP_1_PG_TRIG_CYC_CMP_OFFSET = 0
        PG_TRIG_CYC_CMP_1_PG_TRIG_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_REF_CMP_1
        PG_TRIG_REF_CMP_1 = 0x60067c
        PG_TRIG_REF_CMP_1_PG_TRIG_REF_CMP = 0xffffffff
        PG_TRIG_REF_CMP_1_PG_TRIG_REF_CMP_OFFSET = 0
        PG_TRIG_REF_CMP_1_PG_TRIG_REF_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_STK_CMP_1
        PG_TRIG_STK_CMP_1 = 0x600680
        PG_TRIG_STK_CMP_1_PG_TRIG_STK_CMP = 0xf
        PG_TRIG_STK_CMP_1_PG_TRIG_STK_CMP_OFFSET = 0
        PG_TRIG_STK_CMP_1_PG_TRIG_STK_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LVM_ADD_CMP_1
        PG_TRIG_LVM_ADD_CMP_1 = 0x600684
        PG_TRIG_LVM_ADD_CMP_1_PG_TRIG_LVM_ADD_CMP = 0xffffffff
        PG_TRIG_LVM_ADD_CMP_1_PG_TRIG_LVM_ADD_CMP_OFFSET = 0
        PG_TRIG_LVM_ADD_CMP_1_PG_TRIG_LVM_ADD_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_MAT_CMP_1
        PG_TRIG_MAT_CMP_1 = 0x600688
        PG_TRIG_MAT_CMP_1_PG_TRIG_MAT_CMP = 0xffff
        PG_TRIG_MAT_CMP_1_PG_TRIG_MAT_CMP_OFFSET = 0
        PG_TRIG_MAT_CMP_1_PG_TRIG_MAT_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LVM_CYC_CMP_1
        PG_TRIG_LVM_CYC_CMP_1 = 0x60068c
        PG_TRIG_LVM_CYC_CMP_1_PG_TRIG_LVM_CYC_CMP = 0xffffffff
        PG_TRIG_LVM_CYC_CMP_1_PG_TRIG_LVM_CYC_CMP_OFFSET = 0
        PG_TRIG_LVM_CYC_CMP_1_PG_TRIG_LVM_CYC_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_CMP0_1
        PG_TRIG_ADD_M_CMP0_1 = 0x600690
        PG_TRIG_ADD_M_CMP0_1_PG_TRIG_ADD_M_CMP0 = 0xffffffff
        PG_TRIG_ADD_M_CMP0_1_PG_TRIG_ADD_M_CMP0_OFFSET = 0
        PG_TRIG_ADD_M_CMP0_1_PG_TRIG_ADD_M_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_CMP1_1
        PG_TRIG_ADD_M_CMP1_1 = 0x600694
        PG_TRIG_ADD_M_CMP1_1_PG_TRIG_ADD_M_CMP1 = 0xff
        PG_TRIG_ADD_M_CMP1_1_PG_TRIG_ADD_M_CMP1_OFFSET = 0
        PG_TRIG_ADD_M_CMP1_1_PG_TRIG_ADD_M_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_CMP0_1
        PG_TRIG_ADD_N_CMP0_1 = 0x600698
        PG_TRIG_ADD_N_CMP0_1_PG_TRIG_ADD_N_CMP0 = 0xffffffff
        PG_TRIG_ADD_N_CMP0_1_PG_TRIG_ADD_N_CMP0_OFFSET = 0
        PG_TRIG_ADD_N_CMP0_1_PG_TRIG_ADD_N_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_CMP1_1
        PG_TRIG_ADD_N_CMP1_1 = 0x60069c
        PG_TRIG_ADD_N_CMP1_1_PG_TRIG_ADD_N_CMP1 = 0xff
        PG_TRIG_ADD_N_CMP1_1_PG_TRIG_ADD_N_CMP1_OFFSET = 0
        PG_TRIG_ADD_N_CMP1_1_PG_TRIG_ADD_N_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_CMP0_1
        PG_TRIG_DAT_M_CMP0_1 = 0x6006a0
        PG_TRIG_DAT_M_CMP0_1_PG_TRIG_DAT_M_CMP0 = 0xffffffff
        PG_TRIG_DAT_M_CMP0_1_PG_TRIG_DAT_M_CMP0_OFFSET = 0
        PG_TRIG_DAT_M_CMP0_1_PG_TRIG_DAT_M_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_CMP1_1
        PG_TRIG_DAT_M_CMP1_1 = 0x6006a4
        PG_TRIG_DAT_M_CMP1_1_PG_TRIG_DAT_M_CMP1 = 0xf
        PG_TRIG_DAT_M_CMP1_1_PG_TRIG_DAT_M_CMP1_OFFSET = 0
        PG_TRIG_DAT_M_CMP1_1_PG_TRIG_DAT_M_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_CMP0_1
        PG_TRIG_DAT_N_CMP0_1 = 0x6006a8
        PG_TRIG_DAT_N_CMP0_1_PG_TRIG_DAT_N_CMP0 = 0xffffffff
        PG_TRIG_DAT_N_CMP0_1_PG_TRIG_DAT_N_CMP0_OFFSET = 0
        PG_TRIG_DAT_N_CMP0_1_PG_TRIG_DAT_N_CMP0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_CMP1_1
        PG_TRIG_DAT_N_CMP1_1 = 0x6006ac
        PG_TRIG_DAT_N_CMP1_1_PG_TRIG_DAT_N_CMP1 = 0xf
        PG_TRIG_DAT_N_CMP1_1_PG_TRIG_DAT_N_CMP1_OFFSET = 0
        PG_TRIG_DAT_N_CMP1_1_PG_TRIG_DAT_N_CMP1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC0_EN_1
        PG_ARM_LC0_EN_1 = 0x6006b0
        PG_ARM_LC0_EN_1_PG_ARM_LC0_EN = 0x1
        PG_ARM_LC0_EN_1_PG_ARM_LC0_EN_OFFSET = 0
        PG_ARM_LC0_EN_1_PG_ARM_LC0_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC1_EN_1
        PG_ARM_LC1_EN_1 = 0x6006b4
        PG_ARM_LC1_EN_1_PG_ARM_LC1_EN = 0x1
        PG_ARM_LC1_EN_1_PG_ARM_LC1_EN_OFFSET = 0
        PG_ARM_LC1_EN_1_PG_ARM_LC1_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC2_EN_1
        PG_ARM_LC2_EN_1 = 0x6006b8
        PG_ARM_LC2_EN_1_PG_ARM_LC2_EN = 0x1
        PG_ARM_LC2_EN_1_PG_ARM_LC2_EN_OFFSET = 0
        PG_ARM_LC2_EN_1_PG_ARM_LC2_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LC3_EN_1
        PG_ARM_LC3_EN_1 = 0x6006bc
        PG_ARM_LC3_EN_1_PG_ARM_LC3_EN = 0x1
        PG_ARM_LC3_EN_1_PG_ARM_LC3_EN_OFFSET = 0
        PG_ARM_LC3_EN_1_PG_ARM_LC3_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_URAM_EN_1
        PG_ARM_URAM_EN_1 = 0x6006c0
        PG_ARM_URAM_EN_1_PG_ARM_URAM_EN = 0x1
        PG_ARM_URAM_EN_1_PG_ARM_URAM_EN_OFFSET = 0
        PG_ARM_URAM_EN_1_PG_ARM_URAM_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_RPT_EN_1
        PG_ARM_RPT_EN_1 = 0x6006c4
        PG_ARM_RPT_EN_1_PG_ARM_RPT_EN = 0x1
        PG_ARM_RPT_EN_1_PG_ARM_RPT_EN_OFFSET = 0
        PG_ARM_RPT_EN_1_PG_ARM_RPT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_CYC_EN_1
        PG_ARM_CYC_EN_1 = 0x6006c8
        PG_ARM_CYC_EN_1_PG_ARM_CYC_EN = 0x1
        PG_ARM_CYC_EN_1_PG_ARM_CYC_EN_OFFSET = 0
        PG_ARM_CYC_EN_1_PG_ARM_CYC_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_REF_EN_1
        PG_ARM_REF_EN_1 = 0x6006cc
        PG_ARM_REF_EN_1_PG_ARM_REF_EN = 0x1
        PG_ARM_REF_EN_1_PG_ARM_REF_EN_OFFSET = 0
        PG_ARM_REF_EN_1_PG_ARM_REF_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_STK_EN_1
        PG_ARM_STK_EN_1 = 0x6006d0
        PG_ARM_STK_EN_1_PG_ARM_STK_EN = 0x1
        PG_ARM_STK_EN_1_PG_ARM_STK_EN_OFFSET = 0
        PG_ARM_STK_EN_1_PG_ARM_STK_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LVM_ADD_EN_1
        PG_ARM_LVM_ADD_EN_1 = 0x6006d4
        PG_ARM_LVM_ADD_EN_1_PG_ARM_LVM_ADD_EN = 0x1
        PG_ARM_LVM_ADD_EN_1_PG_ARM_LVM_ADD_EN_OFFSET = 0
        PG_ARM_LVM_ADD_EN_1_PG_ARM_LVM_ADD_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_MAT_EN_1
        PG_ARM_MAT_EN_1 = 0x6006d8
        PG_ARM_MAT_EN_1_PG_ARM_MAT_EN = 0x1
        PG_ARM_MAT_EN_1_PG_ARM_MAT_EN_OFFSET = 0
        PG_ARM_MAT_EN_1_PG_ARM_MAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_LVM_CYC_EN_1
        PG_ARM_LVM_CYC_EN_1 = 0x6006dc
        PG_ARM_LVM_CYC_EN_1_PG_ARM_LVM_CYC_EN = 0x1
        PG_ARM_LVM_CYC_EN_1_PG_ARM_LVM_CYC_EN_OFFSET = 0
        PG_ARM_LVM_CYC_EN_1_PG_ARM_LVM_CYC_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_EN_1
        PG_ARM_ADD_M_EN_1 = 0x6006e0
        PG_ARM_ADD_M_EN_1_PG_ARM_ADD_M_EN = 0x1
        PG_ARM_ADD_M_EN_1_PG_ARM_ADD_M_EN_OFFSET = 0
        PG_ARM_ADD_M_EN_1_PG_ARM_ADD_M_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_EN_1
        PG_ARM_ADD_N_EN_1 = 0x6006e4
        PG_ARM_ADD_N_EN_1_PG_ARM_ADD_N_EN = 0x1
        PG_ARM_ADD_N_EN_1_PG_ARM_ADD_N_EN_OFFSET = 0
        PG_ARM_ADD_N_EN_1_PG_ARM_ADD_N_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_EN_1
        PG_ARM_DAT_M_EN_1 = 0x6006e8
        PG_ARM_DAT_M_EN_1_PG_ARM_DAT_M_EN = 0x1
        PG_ARM_DAT_M_EN_1_PG_ARM_DAT_M_EN_OFFSET = 0
        PG_ARM_DAT_M_EN_1_PG_ARM_DAT_M_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_EN_1
        PG_ARM_DAT_N_EN_1 = 0x6006ec
        PG_ARM_DAT_N_EN_1_PG_ARM_DAT_N_EN = 0x1
        PG_ARM_DAT_N_EN_1_PG_ARM_DAT_N_EN_OFFSET = 0
        PG_ARM_DAT_N_EN_1_PG_ARM_DAT_N_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC0_EN_1
        PG_TRIG_LC0_EN_1 = 0x6006f0
        PG_TRIG_LC0_EN_1_PG_TRIG_LC0_EN = 0x1
        PG_TRIG_LC0_EN_1_PG_TRIG_LC0_EN_OFFSET = 0
        PG_TRIG_LC0_EN_1_PG_TRIG_LC0_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC1_EN_1
        PG_TRIG_LC1_EN_1 = 0x6006f4
        PG_TRIG_LC1_EN_1_PG_TRIG_LC1_EN = 0x1
        PG_TRIG_LC1_EN_1_PG_TRIG_LC1_EN_OFFSET = 0
        PG_TRIG_LC1_EN_1_PG_TRIG_LC1_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC2_EN_1
        PG_TRIG_LC2_EN_1 = 0x6006f8
        PG_TRIG_LC2_EN_1_PG_TRIG_LC2_EN = 0x1
        PG_TRIG_LC2_EN_1_PG_TRIG_LC2_EN_OFFSET = 0
        PG_TRIG_LC2_EN_1_PG_TRIG_LC2_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LC3_EN_1
        PG_TRIG_LC3_EN_1 = 0x6006fc
        PG_TRIG_LC3_EN_1_PG_TRIG_LC3_EN = 0x1
        PG_TRIG_LC3_EN_1_PG_TRIG_LC3_EN_OFFSET = 0
        PG_TRIG_LC3_EN_1_PG_TRIG_LC3_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_URAM_EN_1
        PG_TRIG_URAM_EN_1 = 0x600700
        PG_TRIG_URAM_EN_1_PG_TRIG_URAM_EN = 0x1
        PG_TRIG_URAM_EN_1_PG_TRIG_URAM_EN_OFFSET = 0
        PG_TRIG_URAM_EN_1_PG_TRIG_URAM_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_RPT_EN_1
        PG_TRIG_RPT_EN_1 = 0x600704
        PG_TRIG_RPT_EN_1_PG_TRIG_RPT_EN = 0x1
        PG_TRIG_RPT_EN_1_PG_TRIG_RPT_EN_OFFSET = 0
        PG_TRIG_RPT_EN_1_PG_TRIG_RPT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_CYC_EN_1
        PG_TRIG_CYC_EN_1 = 0x600708
        PG_TRIG_CYC_EN_1_PG_TRIG_CYC_EN = 0x1
        PG_TRIG_CYC_EN_1_PG_TRIG_CYC_EN_OFFSET = 0
        PG_TRIG_CYC_EN_1_PG_TRIG_CYC_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_REF_EN_1
        PG_TRIG_REF_EN_1 = 0x60070c
        PG_TRIG_REF_EN_1_PG_TRIG_REF_EN = 0x1
        PG_TRIG_REF_EN_1_PG_TRIG_REF_EN_OFFSET = 0
        PG_TRIG_REF_EN_1_PG_TRIG_REF_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_STK_EN_1
        PG_TRIG_STK_EN_1 = 0x600710
        PG_TRIG_STK_EN_1_PG_TRIG_STK_EN = 0x1
        PG_TRIG_STK_EN_1_PG_TRIG_STK_EN_OFFSET = 0
        PG_TRIG_STK_EN_1_PG_TRIG_STK_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LVM_ADD_EN_1
        PG_TRIG_LVM_ADD_EN_1 = 0x600714
        PG_TRIG_LVM_ADD_EN_1_PG_TRIG_LVM_ADD_EN = 0x1
        PG_TRIG_LVM_ADD_EN_1_PG_TRIG_LVM_ADD_EN_OFFSET = 0
        PG_TRIG_LVM_ADD_EN_1_PG_TRIG_LVM_ADD_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_MAT_EN_1
        PG_TRIG_MAT_EN_1 = 0x600718
        PG_TRIG_MAT_EN_1_PG_TRIG_MAT_EN = 0x1
        PG_TRIG_MAT_EN_1_PG_TRIG_MAT_EN_OFFSET = 0
        PG_TRIG_MAT_EN_1_PG_TRIG_MAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_LVM_CYC_EN_1
        PG_TRIG_LVM_CYC_EN_1 = 0x60071c
        PG_TRIG_LVM_CYC_EN_1_PG_TRIG_LVM_CYC_EN = 0x1
        PG_TRIG_LVM_CYC_EN_1_PG_TRIG_LVM_CYC_EN_OFFSET = 0
        PG_TRIG_LVM_CYC_EN_1_PG_TRIG_LVM_CYC_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_EN_1
        PG_TRIG_ADD_M_EN_1 = 0x600720
        PG_TRIG_ADD_M_EN_1_PG_TRIG_ADD_M_EN = 0x1
        PG_TRIG_ADD_M_EN_1_PG_TRIG_ADD_M_EN_OFFSET = 0
        PG_TRIG_ADD_M_EN_1_PG_TRIG_ADD_M_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_EN_1
        PG_TRIG_ADD_N_EN_1 = 0x600724
        PG_TRIG_ADD_N_EN_1_PG_TRIG_ADD_N_EN = 0x1
        PG_TRIG_ADD_N_EN_1_PG_TRIG_ADD_N_EN_OFFSET = 0
        PG_TRIG_ADD_N_EN_1_PG_TRIG_ADD_N_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_EN_1
        PG_TRIG_DAT_M_EN_1 = 0x600728
        PG_TRIG_DAT_M_EN_1_PG_TRIG_DAT_M_EN = 0x1
        PG_TRIG_DAT_M_EN_1_PG_TRIG_DAT_M_EN_OFFSET = 0
        PG_TRIG_DAT_M_EN_1_PG_TRIG_DAT_M_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_EN_1
        PG_TRIG_DAT_N_EN_1 = 0x60072c
        PG_TRIG_DAT_N_EN_1_PG_TRIG_DAT_N_EN = 0x1
        PG_TRIG_DAT_N_EN_1_PG_TRIG_DAT_N_EN_OFFSET = 0
        PG_TRIG_DAT_N_EN_1_PG_TRIG_DAT_N_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_MOD_STV_1
        PG_HST_MOD_STV_1 = 0x600730
        PG_HST_MOD_STV_1_PG_HST_MOD_STV = 0x1
        PG_HST_MOD_STV_1_PG_HST_MOD_STV_OFFSET = 0
        PG_HST_MOD_STV_1_PG_HST_MOD_STV_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_MOD_SOF_1
        PG_HST_MOD_SOF_1 = 0x600734
        PG_HST_MOD_SOF_1_PG_HST_MOD_SOF = 0x1
        PG_HST_MOD_SOF_1_PG_HST_MOD_SOF_OFFSET = 0
        PG_HST_MOD_SOF_1_PG_HST_MOD_SOF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ARM_MOD_1
        PG_ARM_MOD_1 = 0x600738
        PG_ARM_MOD_1_PG_ARM_MOD = 0x1
        PG_ARM_MOD_1_PG_ARM_MOD_OFFSET = 0
        PG_ARM_MOD_1_PG_ARM_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_MOD_1
        PG_TRIG_MOD_1 = 0x60073c
        PG_TRIG_MOD_1_PG_TRIG_MOD = 0x1
        PG_TRIG_MOD_1_PG_TRIG_MOD_OFFSET = 0
        PG_TRIG_MOD_1_PG_TRIG_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_STOP_CNTR_1
        PG_HST_STOP_CNTR_1 = 0x600740
        PG_HST_STOP_CNTR_1_PG_HST_STOP_CNTR = 0x3f
        PG_HST_STOP_CNTR_1_PG_HST_STOP_CNTR_OFFSET = 0
        PG_HST_STOP_CNTR_1_PG_HST_STOP_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TRIG_SF_EN_1
        PG_TRIG_SF_EN_1 = 0x600744
        PG_TRIG_SF_EN_1_PG_TRIG_SF_EN = 0x1
        PG_TRIG_SF_EN_1_PG_TRIG_SF_EN_OFFSET = 0
        PG_TRIG_SF_EN_1_PG_TRIG_SF_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBG_CMP_1
        PG_DBG_CMP_1 = 0x600748
        PG_DBG_CMP_1_PG_DBG_CMP = 0xffffffff
        PG_DBG_CMP_1_PG_DBG_CMP_OFFSET = 0
        PG_DBG_CMP_1_PG_DBG_CMP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBG_MOD_1
        PG_DBG_MOD_1 = 0x60074c
        PG_DBG_MOD_1_PG_DBG_LC0 = 0x1
        PG_DBG_MOD_1_PG_DBG_LC0_OFFSET = 0
        PG_DBG_MOD_1_PG_DBG_LC0_RESET = 0x0
        PG_DBG_MOD_1_PG_DBG_LC1 = 0x2
        PG_DBG_MOD_1_PG_DBG_LC1_OFFSET = 1
        PG_DBG_MOD_1_PG_DBG_LC1_RESET = 0x0
        PG_DBG_MOD_1_PG_DBG_LC2 = 0x4
        PG_DBG_MOD_1_PG_DBG_LC2_OFFSET = 2
        PG_DBG_MOD_1_PG_DBG_LC2_RESET = 0x0
        PG_DBG_MOD_1_PG_DBG_LC3 = 0x8
        PG_DBG_MOD_1_PG_DBG_LC3_OFFSET = 3
        PG_DBG_MOD_1_PG_DBG_LC3_RESET = 0x0
        PG_DBG_MOD_1_PG_DBG_RPT = 0x10
        PG_DBG_MOD_1_PG_DBG_RPT_OFFSET = 4
        PG_DBG_MOD_1_PG_DBG_RPT_RESET = 0x0
        PG_DBG_MOD_1_PG_DBG_MAT = 0x20
        PG_DBG_MOD_1_PG_DBG_MAT_OFFSET = 5
        PG_DBG_MOD_1_PG_DBG_MAT_RESET = 0x0
        PG_DBG_MOD_1_PG_DBG_REF = 0x40
        PG_DBG_MOD_1_PG_DBG_REF_OFFSET = 6
        PG_DBG_MOD_1_PG_DBG_REF_RESET = 0x0
        PG_DBG_MOD_1_PG_DBG_LVM_CYC = 0x80
        PG_DBG_MOD_1_PG_DBG_LVM_CYC_OFFSET = 7
        PG_DBG_MOD_1_PG_DBG_LVM_CYC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_X_M_1
        PG_DG_MX_COIN_IN_X_M_1 = 0x600a00
        PG_DG_MX_COIN_IN_X_M_1_PG_DG_MX_COIN_IN_X_M = 0x3f
        PG_DG_MX_COIN_IN_X_M_1_PG_DG_MX_COIN_IN_X_M_OFFSET = 0
        PG_DG_MX_COIN_IN_X_M_1_PG_DG_MX_COIN_IN_X_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_Y_M_1
        PG_DG_MX_COIN_IN_Y_M_1 = 0x600a40
        PG_DG_MX_COIN_IN_Y_M_1_PG_DG_MX_COIN_IN_Y_M = 0x3f
        PG_DG_MX_COIN_IN_Y_M_1_PG_DG_MX_COIN_IN_Y_M_OFFSET = 0
        PG_DG_MX_COIN_IN_Y_M_1_PG_DG_MX_COIN_IN_Y_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_IN_J_M_1
        PG_DG_MX_IN_J_M_1 = 0x600b00
        PG_DG_MX_IN_J_M_1_PG_DG_MX_IN_J_M = 0x3f
        PG_DG_MX_IN_J_M_1_PG_DG_MX_IN_J_M_OFFSET = 0
        PG_DG_MX_IN_J_M_1_PG_DG_MX_IN_J_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_IN_K_M_1
        PG_DG_MX_IN_K_M_1 = 0x600c00
        PG_DG_MX_IN_K_M_1_PG_DG_MX_IN_K_M = 0x3f
        PG_DG_MX_IN_K_M_1_PG_DG_MX_IN_K_M_OFFSET = 0
        PG_DG_MX_IN_K_M_1_PG_DG_MX_IN_K_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_MX_M_1
        PG_TP_MX_M_1 = 0x600d00
        PG_TP_MX_M_1_PG_TP_MX_M = 0x3f
        PG_TP_MX_M_1_PG_TP_MX_M_OFFSET = 0
        PG_TP_MX_M_1_PG_TP_MX_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_X_N_1
        PG_DG_MX_COIN_IN_X_N_1 = 0x600d40
        PG_DG_MX_COIN_IN_X_N_1_PG_DG_MX_COIN_IN_X_N = 0x3f
        PG_DG_MX_COIN_IN_X_N_1_PG_DG_MX_COIN_IN_X_N_OFFSET = 0
        PG_DG_MX_COIN_IN_X_N_1_PG_DG_MX_COIN_IN_X_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_Y_N_1
        PG_DG_MX_COIN_IN_Y_N_1 = 0x600d80
        PG_DG_MX_COIN_IN_Y_N_1_PG_DG_MX_COIN_IN_Y_N = 0x3f
        PG_DG_MX_COIN_IN_Y_N_1_PG_DG_MX_COIN_IN_Y_N_OFFSET = 0
        PG_DG_MX_COIN_IN_Y_N_1_PG_DG_MX_COIN_IN_Y_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_IN_J_N_1
        PG_DG_MX_IN_J_N_1 = 0x600e00
        PG_DG_MX_IN_J_N_1_PG_DG_MX_IN_J_N = 0x3f
        PG_DG_MX_IN_J_N_1_PG_DG_MX_IN_J_N_OFFSET = 0
        PG_DG_MX_IN_J_N_1_PG_DG_MX_IN_J_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_MX_IN_K_N_1
        PG_DG_MX_IN_K_N_1 = 0x601000
        PG_DG_MX_IN_K_N_1_PG_DG_MX_IN_K_N = 0x3f
        PG_DG_MX_IN_K_N_1_PG_DG_MX_IN_K_N_OFFSET = 0
        PG_DG_MX_IN_K_N_1_PG_DG_MX_IN_K_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_MX_N_1
        PG_TP_MX_N_1 = 0x601200
        PG_TP_MX_N_1_PG_TP_MX_N = 0x3f
        PG_TP_MX_N_1_PG_TP_MX_N_OFFSET = 0
        PG_TP_MX_N_1_PG_TP_MX_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBM_ADD_MX_1
        PG_DBM_ADD_MX_1 = 0x601300
        PG_DBM_ADD_MX_1_PG_DBM_ADD_MX = 0x3f
        PG_DBM_ADD_MX_1_PG_DBM_ADD_MX_OFFSET = 0
        PG_DBM_ADD_MX_1_PG_DBM_ADD_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBM_ADD_SRC_1
        PG_DBM_ADD_SRC_1 = 0x601400
        PG_DBM_ADD_SRC_1_PG_DBM_ADD_SRC = 0x3
        PG_DBM_ADD_SRC_1_PG_DBM_ADD_SRC_OFFSET = 0
        PG_DBM_ADD_SRC_1_PG_DBM_ADD_SRC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBM_ADD_MIN_1
        PG_DBM_ADD_MIN_1 = 0x601404
        PG_DBM_ADD_MIN_1_PG_DBM_ADD_MIN = 0xffffffff
        PG_DBM_ADD_MIN_1_PG_DBM_ADD_MIN_OFFSET = 0
        PG_DBM_ADD_MIN_1_PG_DBM_ADD_MIN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DBM_ADD_MAX_1
        PG_DBM_ADD_MAX_1 = 0x601408
        PG_DBM_ADD_MAX_1_PG_DBM_ADD_MAX = 0xffffffff
        PG_DBM_ADD_MAX_1_PG_DBM_ADD_MAX_OFFSET = 0
        PG_DBM_ADD_MAX_1_PG_DBM_ADD_MAX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCOP_MX_1
        PG_SCOP_MX_1 = 0x60140c
        PG_SCOP_MX_1_PG_SCOP_MX = 0xf
        PG_SCOP_MX_1_PG_SCOP_MX_OFFSET = 0
        PG_SCOP_MX_1_PG_SCOP_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_DBG_SW_CFG_1
        TG_DBG_SW_CFG_1 = 0x601410
        TG_DBG_SW_CFG_1_TG_SW_TIM = 0xf
        TG_DBG_SW_CFG_1_TG_SW_TIM_OFFSET = 0
        TG_DBG_SW_CFG_1_TG_SW_TIM_RESET = 0x0
        TG_DBG_SW_CFG_1_TG_SW_PW = 0xf0
        TG_DBG_SW_CFG_1_TG_SW_PW_OFFSET = 4
        TG_DBG_SW_CFG_1_TG_SW_PW_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_COM_RAM_ADD_CNTR_1
        PG_COM_RAM_ADD_CNTR_1 = 0x601418
        PG_COM_RAM_ADD_CNTR_1_PG_COM_RAM_ADD_CNTR = 0x3ff
        PG_COM_RAM_ADD_CNTR_1_PG_COM_RAM_ADD_CNTR_OFFSET = 0
        PG_COM_RAM_ADD_CNTR_1_PG_COM_RAM_ADD_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_STAT_1
        PG_STAT_1 = 0x601424
        PG_STAT_1_PG_BUSY = 0x1
        PG_STAT_1_PG_BUSY_OFFSET = 0
        PG_STAT_1_PG_BUSY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SET_FLG0_1
        PG_SET_FLG0_1 = 0x601428
        PG_SET_FLG0_1_PG_SET_FLG0 = 0xffffffff
        PG_SET_FLG0_1_PG_SET_FLG0_OFFSET = 0
        PG_SET_FLG0_1_PG_SET_FLG0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SET_FLG1_1
        PG_SET_FLG1_1 = 0x60142c
        PG_SET_FLG1_1_PG_SET_FLG1 = 0xff
        PG_SET_FLG1_1_PG_SET_FLG1_OFFSET = 0
        PG_SET_FLG1_1_PG_SET_FLG1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CLR_FLG0_1
        PG_CLR_FLG0_1 = 0x601430
        PG_CLR_FLG0_1_PG_CLR_FLG0 = 0xffffffff
        PG_CLR_FLG0_1_PG_CLR_FLG0_OFFSET = 0
        PG_CLR_FLG0_1_PG_CLR_FLG0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_CLR_FLG1_1
        PG_CLR_FLG1_1 = 0x601434
        PG_CLR_FLG1_1_PG_CLR_FLG1 = 0xff
        PG_CLR_FLG1_1_PG_CLR_FLG1_OFFSET = 0
        PG_CLR_FLG1_1_PG_CLR_FLG1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX0_1
        PG_EM_FF_DAT_MX0_1 = 0x601490
        PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM0_MX0 = 0x3
        PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM0_MX0_OFFSET = 0
        PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM0_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM0_MX0 = 0xc
        PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM0_MX0_OFFSET = 2
        PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM0_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM1_MX0 = 0x30
        PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM1_MX0_OFFSET = 4
        PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM1_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM1_MX0 = 0xc0
        PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM1_MX0_OFFSET = 6
        PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM1_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_M_MX0 = 0x300
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_M_MX0_OFFSET = 8
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_M_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_N_MX0 = 0xc00
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_N_MX0_OFFSET = 10
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_N_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_O_MX0 = 0x3000
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_O_MX0_OFFSET = 12
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_O_MX0_RESET = 0x0
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_P_MX0 = 0xc000
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_P_MX0_OFFSET = 14
        PG_EM_FF_DAT_MX0_1_PG_EM_LVM_P_MX0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX1_1
        PG_EM_FF_DAT_MX1_1 = 0x601494
        PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM0_MX1 = 0x3
        PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM0_MX1_OFFSET = 0
        PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM0_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM0_MX1 = 0xc
        PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM0_MX1_OFFSET = 2
        PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM0_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM1_MX1 = 0x30
        PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM1_MX1_OFFSET = 4
        PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM1_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM1_MX1 = 0xc0
        PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM1_MX1_OFFSET = 6
        PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM1_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_M_MX1 = 0x300
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_M_MX1_OFFSET = 8
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_M_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_N_MX1 = 0xc00
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_N_MX1_OFFSET = 10
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_N_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_O_MX1 = 0x3000
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_O_MX1_OFFSET = 12
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_O_MX1_RESET = 0x0
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_P_MX1 = 0xc000
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_P_MX1_OFFSET = 14
        PG_EM_FF_DAT_MX1_1_PG_EM_LVM_P_MX1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX2_1
        PG_EM_FF_DAT_MX2_1 = 0x601498
        PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM0_MX2 = 0x3
        PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM0_MX2_OFFSET = 0
        PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM0_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM0_MX2 = 0xc
        PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM0_MX2_OFFSET = 2
        PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM0_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM1_MX2 = 0x30
        PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM1_MX2_OFFSET = 4
        PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM1_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM1_MX2 = 0xc0
        PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM1_MX2_OFFSET = 6
        PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM1_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_M_MX2 = 0x300
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_M_MX2_OFFSET = 8
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_M_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_N_MX2 = 0xc00
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_N_MX2_OFFSET = 10
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_N_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_O_MX2 = 0x3000
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_O_MX2_OFFSET = 12
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_O_MX2_RESET = 0x0
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_P_MX2 = 0xc000
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_P_MX2_OFFSET = 14
        PG_EM_FF_DAT_MX2_1_PG_EM_LVM_P_MX2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX3_1
        PG_EM_FF_DAT_MX3_1 = 0x60149c
        PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM0_MX3 = 0x3
        PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM0_MX3_OFFSET = 0
        PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM0_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM0_MX3 = 0xc
        PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM0_MX3_OFFSET = 2
        PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM0_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM1_MX3 = 0x30
        PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM1_MX3_OFFSET = 4
        PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM1_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM1_MX3 = 0xc0
        PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM1_MX3_OFFSET = 6
        PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM1_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_M_MX3 = 0x300
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_M_MX3_OFFSET = 8
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_M_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_N_MX3 = 0xc00
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_N_MX3_OFFSET = 10
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_N_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_O_MX3 = 0x3000
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_O_MX3_OFFSET = 12
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_O_MX3_RESET = 0x0
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_P_MX3 = 0xc000
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_P_MX3_OFFSET = 14
        PG_EM_FF_DAT_MX3_1_PG_EM_LVM_P_MX3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX0_1
        PG_EM_FF_ES_MX0_1 = 0x6014a0
        PG_EM_FF_ES_MX0_1_PG_EM_FF_ES_MX0 = 0x1
        PG_EM_FF_ES_MX0_1_PG_EM_FF_ES_MX0_OFFSET = 0
        PG_EM_FF_ES_MX0_1_PG_EM_FF_ES_MX0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX1_1
        PG_EM_FF_ES_MX1_1 = 0x6014a4
        PG_EM_FF_ES_MX1_1_PG_EM_FF_ES_MX1 = 0x1
        PG_EM_FF_ES_MX1_1_PG_EM_FF_ES_MX1_OFFSET = 0
        PG_EM_FF_ES_MX1_1_PG_EM_FF_ES_MX1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX2_1
        PG_EM_FF_ES_MX2_1 = 0x6014a8
        PG_EM_FF_ES_MX2_1_PG_EM_FF_ES_MX2 = 0x1
        PG_EM_FF_ES_MX2_1_PG_EM_FF_ES_MX2_OFFSET = 0
        PG_EM_FF_ES_MX2_1_PG_EM_FF_ES_MX2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX3_1
        PG_EM_FF_ES_MX3_1 = 0x6014ac
        PG_EM_FF_ES_MX3_1_PG_EM_FF_ES_MX3 = 0x1
        PG_EM_FF_ES_MX3_1_PG_EM_FF_ES_MX3_OFFSET = 0
        PG_EM_FF_ES_MX3_1_PG_EM_FF_ES_MX3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_MAIN_DAT_MOD_1
        PG_EM0_MAIN_DAT_MOD_1 = 0x601480
        PG_EM0_MAIN_DAT_MOD_1_PG_EM0_MAIN_DAT_MOD = 0x7
        PG_EM0_MAIN_DAT_MOD_1_PG_EM0_MAIN_DAT_MOD_OFFSET = 0
        PG_EM0_MAIN_DAT_MOD_1_PG_EM0_MAIN_DAT_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_ALT_DAT_MOD_1
        PG_EM0_ALT_DAT_MOD_1 = 0x601484
        PG_EM0_ALT_DAT_MOD_1_PG_EM0_ALT_DAT_MOD = 0x7
        PG_EM0_ALT_DAT_MOD_1_PG_EM0_ALT_DAT_MOD_OFFSET = 0
        PG_EM0_ALT_DAT_MOD_1_PG_EM0_ALT_DAT_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_MAIN_DAT_MOD_1
        PG_EM1_MAIN_DAT_MOD_1 = 0x601488
        PG_EM1_MAIN_DAT_MOD_1_PG_EM1_MAIN_DAT_MOD = 0x7
        PG_EM1_MAIN_DAT_MOD_1_PG_EM1_MAIN_DAT_MOD_OFFSET = 0
        PG_EM1_MAIN_DAT_MOD_1_PG_EM1_MAIN_DAT_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_ALT_DAT_MOD_1
        PG_EM1_ALT_DAT_MOD_1 = 0x60148c
        PG_EM1_ALT_DAT_MOD_1_PG_EM1_ALT_DAT_MOD = 0x7
        PG_EM1_ALT_DAT_MOD_1_PG_EM1_ALT_DAT_MOD_OFFSET = 0
        PG_EM1_ALT_DAT_MOD_1_PG_EM1_ALT_DAT_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_MAIN_ADD_MOD_1
        PG_EM_MAIN_ADD_MOD_1 = 0x6014b8
        PG_EM_MAIN_ADD_MOD_1_PG_EM_MAIN_ADD_MOD = 0x7
        PG_EM_MAIN_ADD_MOD_1_PG_EM_MAIN_ADD_MOD_OFFSET = 0
        PG_EM_MAIN_ADD_MOD_1_PG_EM_MAIN_ADD_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ALT_ADD_MOD_1
        PG_EM_ALT_ADD_MOD_1 = 0x6014bc
        PG_EM_ALT_ADD_MOD_1_PG_EM_ALT_ADD_MOD = 0x7
        PG_EM_ALT_ADD_MOD_1_PG_EM_ALT_ADD_MOD_OFFSET = 0
        PG_EM_ALT_ADD_MOD_1_PG_EM_ALT_ADD_MOD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_OUT_MX_A_1
        TG_OUT_MX_A_1 = 0x6014c0
        TG_OUT_MX_A_1_TG_OUT_MX_A = 0x7
        TG_OUT_MX_A_1_TG_OUT_MX_A_OFFSET = 0
        TG_OUT_MX_A_1_TG_OUT_MX_A_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_OUT_MX_B_1
        TG_OUT_MX_B_1 = 0x6014c4
        TG_OUT_MX_B_1_TG_OUT_MX_B = 0x7
        TG_OUT_MX_B_1_TG_OUT_MX_B_OFFSET = 0
        TG_OUT_MX_B_1_TG_OUT_MX_B_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_OUT_MX_C_1
        TG_OUT_MX_C_1 = 0x6014c8
        TG_OUT_MX_C_1_TG_OUT_MX_C = 0x7
        TG_OUT_MX_C_1_TG_OUT_MX_C_OFFSET = 0
        TG_OUT_MX_C_1_TG_OUT_MX_C_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_OUT_MX_D_1
        TG_OUT_MX_D_1 = 0x6014cc
        TG_OUT_MX_D_1_TG_OUT_MX_D = 0x7
        TG_OUT_MX_D_1_TG_OUT_MX_D_OFFSET = 0
        TG_OUT_MX_D_1_TG_OUT_MX_D_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_SW_M_1
        PG_TP_SW_M_1 = 0x6014dc
        PG_TP_SW_M_1_PG_TP_SW_M = 0x1
        PG_TP_SW_M_1_PG_TP_SW_M_OFFSET = 0
        PG_TP_SW_M_1_PG_TP_SW_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_SW_O_1
        PG_TP_SW_O_1 = 0x6014e0
        PG_TP_SW_O_1_PG_TP_SW_O = 0x1
        PG_TP_SW_O_1_PG_TP_SW_O_OFFSET = 0
        PG_TP_SW_O_1_PG_TP_SW_O_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_SW_N_1
        PG_TP_SW_N_1 = 0x6014e4
        PG_TP_SW_N_1_PG_TP_SW_N = 0x1
        PG_TP_SW_N_1_PG_TP_SW_N_OFFSET = 0
        PG_TP_SW_N_1_PG_TP_SW_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_SW_P_1
        PG_TP_SW_P_1 = 0x6014e8
        PG_TP_SW_P_1_PG_TP_SW_P = 0x1
        PG_TP_SW_P_1_PG_TP_SW_P_OFFSET = 0
        PG_TP_SW_P_1_PG_TP_SW_P_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DEL_MX_1
        PG_DEL_MX_1 = 0x6014ec
        PG_DEL_MX_1_PG_DEL_MX = 0xf
        PG_DEL_MX_1_PG_DEL_MX_OFFSET = 0
        PG_DEL_MX_1_PG_DEL_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_SRC_1
        PG_ECR_ADD_SRC_1 = 0x6014f8
        PG_ECR_ADD_SRC_1_PG_ECR_ADD_SRC = 0x1
        PG_ECR_ADD_SRC_1_PG_ECR_ADD_SRC_OFFSET = 0
        PG_ECR_ADD_SRC_1_PG_ECR_ADD_SRC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_FF_1
        PG_ECR_ADD_FF_1 = 0x601c00
        PG_ECR_ADD_FF_1_PG_ECR_ADD_FF = 0xffffffff
        PG_ECR_ADD_FF_1_PG_ECR_ADD_FF_OFFSET = 0
        PG_ECR_ADD_FF_1_PG_ECR_ADD_FF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MAT_FF_EARLY_1
        PG_MAT_FF_EARLY_1 = 0x618400
        PG_MAT_FF_EARLY_1_PG_MAT_FF_EARLY = 0xffff
        PG_MAT_FF_EARLY_1_PG_MAT_FF_EARLY_OFFSET = 0
        PG_MAT_FF_EARLY_1_PG_MAT_FF_EARLY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MAT_FF_LATE_1
        PG_MAT_FF_LATE_1 = 0x618480
        PG_MAT_FF_LATE_1_PG_MAT_FF_LATE = 0xffff
        PG_MAT_FF_LATE_1_PG_MAT_FF_LATE_OFFSET = 0
        PG_MAT_FF_LATE_1_PG_MAT_FF_LATE_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_A_1
        PG_EM0_DB_FF_A_1 = 0x618800
        PG_EM0_DB_FF_A_1_PG_EM0_DB_FF_A = 0xffffffff
        PG_EM0_DB_FF_A_1_PG_EM0_DB_FF_A_OFFSET = 0
        PG_EM0_DB_FF_A_1_PG_EM0_DB_FF_A_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_AM_1
        PG_EM0_DB_FF_AM_1 = 0x618840
        PG_EM0_DB_FF_AM_1_PG_EM0_DB_FF_AM = 0xffff
        PG_EM0_DB_FF_AM_1_PG_EM0_DB_FF_AM_OFFSET = 0
        PG_EM0_DB_FF_AM_1_PG_EM0_DB_FF_AM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_B_1
        PG_EM0_DB_FF_B_1 = 0x618880
        PG_EM0_DB_FF_B_1_PG_EM0_DB_FF_B = 0xffffffff
        PG_EM0_DB_FF_B_1_PG_EM0_DB_FF_B_OFFSET = 0
        PG_EM0_DB_FF_B_1_PG_EM0_DB_FF_B_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_BM_1
        PG_EM0_DB_FF_BM_1 = 0x6188c0
        PG_EM0_DB_FF_BM_1_PG_EM0_DB_FF_BM = 0xffff
        PG_EM0_DB_FF_BM_1_PG_EM0_DB_FF_BM_OFFSET = 0
        PG_EM0_DB_FF_BM_1_PG_EM0_DB_FF_BM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_C_1
        PG_EM1_DB_FF_C_1 = 0x618900
        PG_EM1_DB_FF_C_1_PG_EM1_DB_FF_C = 0xffffffff
        PG_EM1_DB_FF_C_1_PG_EM1_DB_FF_C_OFFSET = 0
        PG_EM1_DB_FF_C_1_PG_EM1_DB_FF_C_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_CM_1
        PG_EM1_DB_FF_CM_1 = 0x618940
        PG_EM1_DB_FF_CM_1_PG_EM1_DB_FF_CM = 0xffff
        PG_EM1_DB_FF_CM_1_PG_EM1_DB_FF_CM_OFFSET = 0
        PG_EM1_DB_FF_CM_1_PG_EM1_DB_FF_CM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_D_1
        PG_EM1_DB_FF_D_1 = 0x618980
        PG_EM1_DB_FF_D_1_PG_EM1_DB_FF_D = 0xffffffff
        PG_EM1_DB_FF_D_1_PG_EM1_DB_FF_D_OFFSET = 0
        PG_EM1_DB_FF_D_1_PG_EM1_DB_FF_D_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_DM_1
        PG_EM1_DB_FF_DM_1 = 0x6189c0
        PG_EM1_DB_FF_DM_1_PG_EM1_DB_FF_DM = 0xffff
        PG_EM1_DB_FF_DM_1_PG_EM1_DB_FF_DM_OFFSET = 0
        PG_EM1_DB_FF_DM_1_PG_EM1_DB_FF_DM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_ES_1
        PG_EM0_DB_FF_ES_1 = 0x618a00
        PG_EM0_DB_FF_ES_1_PG_EM0_TS = 0xff
        PG_EM0_DB_FF_ES_1_PG_EM0_TS_OFFSET = 0
        PG_EM0_DB_FF_ES_1_PG_EM0_TS_RESET = 0x0
        PG_EM0_DB_FF_ES_1_PG_EM0_FS = 0xff00
        PG_EM0_DB_FF_ES_1_PG_EM0_FS_OFFSET = 8
        PG_EM0_DB_FF_ES_1_PG_EM0_FS_RESET = 0x0
        PG_EM0_DB_FF_ES_1_PG_EM0_STV = 0x10000
        PG_EM0_DB_FF_ES_1_PG_EM0_STV_OFFSET = 16
        PG_EM0_DB_FF_ES_1_PG_EM0_STV_RESET = 0x0
        PG_EM0_DB_FF_ES_1_PG_EM0_IGNF = 0x20000
        PG_EM0_DB_FF_ES_1_PG_EM0_IGNF_OFFSET = 17
        PG_EM0_DB_FF_ES_1_PG_EM0_IGNF_RESET = 0x0
        PG_EM0_DB_FF_ES_1_PG_EM0_SCOP = 0x40000
        PG_EM0_DB_FF_ES_1_PG_EM0_SCOP_OFFSET = 18
        PG_EM0_DB_FF_ES_1_PG_EM0_SCOP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_ES_1
        PG_EM1_DB_FF_ES_1 = 0x618a40
        PG_EM1_DB_FF_ES_1_PG_EM1_TS = 0xff
        PG_EM1_DB_FF_ES_1_PG_EM1_TS_OFFSET = 0
        PG_EM1_DB_FF_ES_1_PG_EM1_TS_RESET = 0x0
        PG_EM1_DB_FF_ES_1_PG_EM1_FS = 0xff00
        PG_EM1_DB_FF_ES_1_PG_EM1_FS_OFFSET = 8
        PG_EM1_DB_FF_ES_1_PG_EM1_FS_RESET = 0x0
        PG_EM1_DB_FF_ES_1_PG_EM1_STV = 0x10000
        PG_EM1_DB_FF_ES_1_PG_EM1_STV_OFFSET = 16
        PG_EM1_DB_FF_ES_1_PG_EM1_STV_RESET = 0x0
        PG_EM1_DB_FF_ES_1_PG_EM1_IGNF = 0x20000
        PG_EM1_DB_FF_ES_1_PG_EM1_IGNF_OFFSET = 17
        PG_EM1_DB_FF_ES_1_PG_EM1_IGNF_RESET = 0x0
        PG_EM1_DB_FF_ES_1_PG_EM1_SCOP = 0x40000
        PG_EM1_DB_FF_ES_1_PG_EM1_SCOP_OFFSET = 18
        PG_EM1_DB_FF_ES_1_PG_EM1_SCOP_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_STOP_COND_1
        PG_STOP_COND_1 = 0x6014d0
        PG_STOP_COND_1_PG_STOP_URAM = 0x1
        PG_STOP_COND_1_PG_STOP_URAM_OFFSET = 0
        PG_STOP_COND_1_PG_STOP_URAM_RESET = 0x0
        PG_STOP_COND_1_PG_STOP_BRA = 0x2
        PG_STOP_COND_1_PG_STOP_BRA_OFFSET = 1
        PG_STOP_COND_1_PG_STOP_BRA_RESET = 0x0
        PG_STOP_COND_1_PG_STOP_NO_BRA = 0x4
        PG_STOP_COND_1_PG_STOP_NO_BRA_OFFSET = 2
        PG_STOP_COND_1_PG_STOP_NO_BRA_RESET = 0x0
        PG_STOP_COND_1_PG_STOP_CYC = 0x8
        PG_STOP_COND_1_PG_STOP_CYC_OFFSET = 3
        PG_STOP_COND_1_PG_STOP_CYC_RESET = 0x0
        PG_STOP_COND_1_PG_STOP_FAIL = 0x10
        PG_STOP_COND_1_PG_STOP_FAIL_OFFSET = 4
        PG_STOP_COND_1_PG_STOP_FAIL_RESET = 0x0
        PG_STOP_COND_1_PG_STOP_MAT = 0x20
        PG_STOP_COND_1_PG_STOP_MAT_OFFSET = 5
        PG_STOP_COND_1_PG_STOP_MAT_RESET = 0x0
        PG_STOP_COND_1_PG_STOP_MD = 0x40
        PG_STOP_COND_1_PG_STOP_MD_OFFSET = 6
        PG_STOP_COND_1_PG_STOP_MD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BRA_COND0_1
        PG_BRA_COND0_1 = 0x6014d4
        PG_BRA_COND0_1_PG_BRA_SF = 0x1
        PG_BRA_COND0_1_PG_BRA_SF_OFFSET = 0
        PG_BRA_COND0_1_PG_BRA_SF_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_PF = 0x2
        PG_BRA_COND0_1_PG_BRA_PF_OFFSET = 1
        PG_BRA_COND0_1_PG_BRA_PF_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_LC0 = 0x4
        PG_BRA_COND0_1_PG_BRA_LC0_OFFSET = 2
        PG_BRA_COND0_1_PG_BRA_LC0_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_LC1 = 0x8
        PG_BRA_COND0_1_PG_BRA_LC1_OFFSET = 3
        PG_BRA_COND0_1_PG_BRA_LC1_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_LC2 = 0x10
        PG_BRA_COND0_1_PG_BRA_LC2_OFFSET = 4
        PG_BRA_COND0_1_PG_BRA_LC2_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_LC3 = 0x20
        PG_BRA_COND0_1_PG_BRA_LC3_OFFSET = 5
        PG_BRA_COND0_1_PG_BRA_LC3_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_CG = 0x40
        PG_BRA_COND0_1_PG_BRA_CG_OFFSET = 6
        PG_BRA_COND0_1_PG_BRA_CG_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_FLG = 0x80
        PG_BRA_COND0_1_PG_BRA_FLG_OFFSET = 7
        PG_BRA_COND0_1_PG_BRA_FLG_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_LVM = 0x100
        PG_BRA_COND0_1_PG_BRA_LVM_OFFSET = 8
        PG_BRA_COND0_1_PG_BRA_LVM_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_MAT = 0x200
        PG_BRA_COND0_1_PG_BRA_MAT_OFFSET = 9
        PG_BRA_COND0_1_PG_BRA_MAT_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_ANC_BZ = 0x400
        PG_BRA_COND0_1_PG_BRA_ANC_BZ_OFFSET = 10
        PG_BRA_COND0_1_PG_BRA_ANC_BZ_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_DRAM_BZ = 0x800
        PG_BRA_COND0_1_PG_BRA_DRAM_BZ_OFFSET = 11
        PG_BRA_COND0_1_PG_BRA_DRAM_BZ_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_EM0_ECR = 0x1000
        PG_BRA_COND0_1_PG_BRA_EM0_ECR_OFFSET = 12
        PG_BRA_COND0_1_PG_BRA_EM0_ECR_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_EM1_ECR = 0x2000
        PG_BRA_COND0_1_PG_BRA_EM1_ECR_OFFSET = 13
        PG_BRA_COND0_1_PG_BRA_EM1_ECR_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_BLK0 = 0x4000
        PG_BRA_COND0_1_PG_BRA_BLK0_OFFSET = 14
        PG_BRA_COND0_1_PG_BRA_BLK0_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_BLK1 = 0x8000
        PG_BRA_COND0_1_PG_BRA_BLK1_OFFSET = 15
        PG_BRA_COND0_1_PG_BRA_BLK1_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_SF = 0x10000
        PG_BRA_COND0_1_PG_BRA_NO_SF_OFFSET = 16
        PG_BRA_COND0_1_PG_BRA_NO_SF_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_PF = 0x20000
        PG_BRA_COND0_1_PG_BRA_NO_PF_OFFSET = 17
        PG_BRA_COND0_1_PG_BRA_NO_PF_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_LC0 = 0x40000
        PG_BRA_COND0_1_PG_BRA_NO_LC0_OFFSET = 18
        PG_BRA_COND0_1_PG_BRA_NO_LC0_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_LC1 = 0x80000
        PG_BRA_COND0_1_PG_BRA_NO_LC1_OFFSET = 19
        PG_BRA_COND0_1_PG_BRA_NO_LC1_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_LC2 = 0x100000
        PG_BRA_COND0_1_PG_BRA_NO_LC2_OFFSET = 20
        PG_BRA_COND0_1_PG_BRA_NO_LC2_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_LC3 = 0x200000
        PG_BRA_COND0_1_PG_BRA_NO_LC3_OFFSET = 21
        PG_BRA_COND0_1_PG_BRA_NO_LC3_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_CG = 0x400000
        PG_BRA_COND0_1_PG_BRA_NO_CG_OFFSET = 22
        PG_BRA_COND0_1_PG_BRA_NO_CG_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_FLG = 0x800000
        PG_BRA_COND0_1_PG_BRA_NO_FLG_OFFSET = 23
        PG_BRA_COND0_1_PG_BRA_NO_FLG_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_LVM = 0x1000000
        PG_BRA_COND0_1_PG_BRA_NO_LVM_OFFSET = 24
        PG_BRA_COND0_1_PG_BRA_NO_LVM_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_MAT = 0x2000000
        PG_BRA_COND0_1_PG_BRA_NO_MAT_OFFSET = 25
        PG_BRA_COND0_1_PG_BRA_NO_MAT_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_ANC_BZ = 0x4000000
        PG_BRA_COND0_1_PG_BRA_NO_ANC_BZ_OFFSET = 26
        PG_BRA_COND0_1_PG_BRA_NO_ANC_BZ_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_DRAM_BZ = 0x8000000
        PG_BRA_COND0_1_PG_BRA_NO_DRAM_BZ_OFFSET = 27
        PG_BRA_COND0_1_PG_BRA_NO_DRAM_BZ_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_EM0_ECR = 0x10000000
        PG_BRA_COND0_1_PG_BRA_NO_EM0_ECR_OFFSET = 28
        PG_BRA_COND0_1_PG_BRA_NO_EM0_ECR_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_EM1_ECR = 0x20000000
        PG_BRA_COND0_1_PG_BRA_NO_EM1_ECR_OFFSET = 29
        PG_BRA_COND0_1_PG_BRA_NO_EM1_ECR_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_BLK0 = 0x40000000
        PG_BRA_COND0_1_PG_BRA_NO_BLK0_OFFSET = 30
        PG_BRA_COND0_1_PG_BRA_NO_BLK0_RESET = 0x0
        PG_BRA_COND0_1_PG_BRA_NO_BLK1 = 0x80000000
        PG_BRA_COND0_1_PG_BRA_NO_BLK1_OFFSET = 31
        PG_BRA_COND0_1_PG_BRA_NO_BLK1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BRA_COND1_1
        PG_BRA_COND1_1 = 0x61c03c
        PG_BRA_COND1_1_PG_BRA_MDF = 0x1
        PG_BRA_COND1_1_PG_BRA_MDF_OFFSET = 0
        PG_BRA_COND1_1_PG_BRA_MDF_RESET = 0x0
        PG_BRA_COND1_1_PG_BRA_NO_MDF = 0x2
        PG_BRA_COND1_1_PG_BRA_NO_MDF_OFFSET = 1
        PG_BRA_COND1_1_PG_BRA_NO_MDF_RESET = 0x0
        PG_BRA_COND1_1_PG_BRA_INV = 0x4
        PG_BRA_COND1_1_PG_BRA_INV_OFFSET = 2
        PG_BRA_COND1_1_PG_BRA_INV_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_MX_1
        PG_ECR_ADD_MX_1 = 0x601500
        PG_ECR_ADD_MX_1_PG_ECR_ADD_MX = 0x3f
        PG_ECR_ADD_MX_1_PG_ECR_ADD_MX_OFFSET = 0
        PG_ECR_ADD_MX_1_PG_ECR_ADD_MX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_MA_1
        PG_SCR_RAM_MA_1 = 0x604000
        PG_SCR_RAM_MA_1_PG_SCR_RAM_MA = 0x3ff
        PG_SCR_RAM_MA_1_PG_SCR_RAM_MA_OFFSET = 0
        PG_SCR_RAM_MA_1_PG_SCR_RAM_MA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_MB_1
        PG_SCR_RAM_MB_1 = 0x605000
        PG_SCR_RAM_MB_1_PG_SCR_RAM_MB = 0x3ff
        PG_SCR_RAM_MB_1_PG_SCR_RAM_MB_OFFSET = 0
        PG_SCR_RAM_MB_1_PG_SCR_RAM_MB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_MC_1
        PG_SCR_RAM_MC_1 = 0x606000
        PG_SCR_RAM_MC_1_PG_SCR_RAM_MC = 0x3ff
        PG_SCR_RAM_MC_1_PG_SCR_RAM_MC_OFFSET = 0
        PG_SCR_RAM_MC_1_PG_SCR_RAM_MC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_NA_1
        PG_SCR_RAM_NA_1 = 0x607000
        PG_SCR_RAM_NA_1_PG_SCR_RAM_NA = 0x3ff
        PG_SCR_RAM_NA_1_PG_SCR_RAM_NA_OFFSET = 0
        PG_SCR_RAM_NA_1_PG_SCR_RAM_NA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_NB_1
        PG_SCR_RAM_NB_1 = 0x608000
        PG_SCR_RAM_NB_1_PG_SCR_RAM_NB = 0x3ff
        PG_SCR_RAM_NB_1_PG_SCR_RAM_NB_OFFSET = 0
        PG_SCR_RAM_NB_1_PG_SCR_RAM_NB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SCR_RAM_NC_1
        PG_SCR_RAM_NC_1 = 0x609000
        PG_SCR_RAM_NC_1_PG_SCR_RAM_NC = 0x3ff
        PG_SCR_RAM_NC_1_PG_SCR_RAM_NC_OFFSET = 0
        PG_SCR_RAM_NC_1_PG_SCR_RAM_NC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_PER_RAM_1
        TG_PER_RAM_1 = 0x60c000
        TG_PER_RAM_1_TG_PER_RAM = 0xffffff
        TG_PER_RAM_1_TG_PER_RAM_OFFSET = 0
        TG_PER_RAM_1_TG_PER_RAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::TG_PER_EXP_RAM_1
        TG_PER_EXP_RAM_1 = 0x61c400
        TG_PER_EXP_RAM_1_TG_PER_EXP_RAM = 0xffffffff
        TG_PER_EXP_RAM_1_TG_PER_EXP_RAM_OFFSET = 0
        TG_PER_EXP_RAM_1_TG_PER_EXP_RAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_RAM0_M_1
        PG_TP_RAM0_M_1 = 0x60c400
        PG_TP_RAM0_M_1_PG_TP_RAM0_M = 0x3ffff
        PG_TP_RAM0_M_1_PG_TP_RAM0_M_OFFSET = 0
        PG_TP_RAM0_M_1_PG_TP_RAM0_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_RAM1_M_1
        PG_TP_RAM1_M_1 = 0x60c800
        PG_TP_RAM1_M_1_PG_TP_RAM1_M = 0x3ffff
        PG_TP_RAM1_M_1_PG_TP_RAM1_M_OFFSET = 0
        PG_TP_RAM1_M_1_PG_TP_RAM1_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_RAM0_N_1
        PG_TP_RAM0_N_1 = 0x60cc00
        PG_TP_RAM0_N_1_PG_TP_RAM0_N = 0x3ffff
        PG_TP_RAM0_N_1_PG_TP_RAM0_N_OFFSET = 0
        PG_TP_RAM0_N_1_PG_TP_RAM0_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_RAM1_N_1
        PG_TP_RAM1_N_1 = 0x60d400
        PG_TP_RAM1_N_1_PG_TP_RAM1_N = 0x3ffff
        PG_TP_RAM1_N_1_PG_TP_RAM1_N_OFFSET = 0
        PG_TP_RAM1_N_1_PG_TP_RAM1_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM0_M_1
        PG_DG_RAM0_M_1 = 0x610500
        PG_DG_RAM0_M_1_PG_DG_RAM0_M = 0x3ffff
        PG_DG_RAM0_M_1_PG_DG_RAM0_M_OFFSET = 0
        PG_DG_RAM0_M_1_PG_DG_RAM0_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM1_M_1
        PG_DG_RAM1_M_1 = 0x610600
        PG_DG_RAM1_M_1_PG_DG_RAM1_M = 0x3ffff
        PG_DG_RAM1_M_1_PG_DG_RAM1_M_OFFSET = 0
        PG_DG_RAM1_M_1_PG_DG_RAM1_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM2_M_1
        PG_DG_RAM2_M_1 = 0x610700
        PG_DG_RAM2_M_1_PG_DG_RAM2_M = 0x3ffff
        PG_DG_RAM2_M_1_PG_DG_RAM2_M_OFFSET = 0
        PG_DG_RAM2_M_1_PG_DG_RAM2_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM3_M_1
        PG_DG_RAM3_M_1 = 0x610800
        PG_DG_RAM3_M_1_PG_DG_RAM3_M = 0x3ffff
        PG_DG_RAM3_M_1_PG_DG_RAM3_M_OFFSET = 0
        PG_DG_RAM3_M_1_PG_DG_RAM3_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM4_M_1
        PG_DG_RAM4_M_1 = 0x610900
        PG_DG_RAM4_M_1_PG_DG_RAM4_M = 0x3ffff
        PG_DG_RAM4_M_1_PG_DG_RAM4_M_OFFSET = 0
        PG_DG_RAM4_M_1_PG_DG_RAM4_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM5_M_1
        PG_DG_RAM5_M_1 = 0x610a00
        PG_DG_RAM5_M_1_PG_DG_RAM5_M = 0x3ffff
        PG_DG_RAM5_M_1_PG_DG_RAM5_M_OFFSET = 0
        PG_DG_RAM5_M_1_PG_DG_RAM5_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM6_M_1
        PG_DG_RAM6_M_1 = 0x610b00
        PG_DG_RAM6_M_1_PG_ALU_FUNC_M = 0x6000
        PG_DG_RAM6_M_1_PG_ALU_FUNC_M_OFFSET = 13
        PG_DG_RAM6_M_1_PG_ALU_FUNC_M_RESET = 0x0
        PG_DG_RAM6_M_1_PG_SHFT_SEL_M = 0x78000
        PG_DG_RAM6_M_1_PG_SHFT_SEL_M_OFFSET = 15
        PG_DG_RAM6_M_1_PG_SHFT_SEL_M_RESET = 0x0
        PG_DG_RAM6_M_1_PG_DG_OUT_M = 0x300000
        PG_DG_RAM6_M_1_PG_DG_OUT_M_OFFSET = 20
        PG_DG_RAM6_M_1_PG_DG_OUT_M_RESET = 0x0
        PG_DG_RAM6_M_1_PG_DBM_SEL1_M = 0xc00000
        PG_DG_RAM6_M_1_PG_DBM_SEL1_M_OFFSET = 22
        PG_DG_RAM6_M_1_PG_DBM_SEL1_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM7_M_1
        PG_DG_RAM7_M_1 = 0x610c00
        PG_DG_RAM7_M_1_PG_DG_RAM7_M = 0x3ffff
        PG_DG_RAM7_M_1_PG_DG_RAM7_M_OFFSET = 0
        PG_DG_RAM7_M_1_PG_DG_RAM7_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM8_M_1
        PG_DG_RAM8_M_1 = 0x610d00
        PG_DG_RAM8_M_1_PG_DG_RAM8_M = 0x3ffff
        PG_DG_RAM8_M_1_PG_DG_RAM8_M_OFFSET = 0
        PG_DG_RAM8_M_1_PG_DG_RAM8_M_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM0_N_1
        PG_DG_RAM0_N_1 = 0x610e00
        PG_DG_RAM0_N_1_PG_DG_RAM0_N = 0x3ffff
        PG_DG_RAM0_N_1_PG_DG_RAM0_N_OFFSET = 0
        PG_DG_RAM0_N_1_PG_DG_RAM0_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM1_N_1
        PG_DG_RAM1_N_1 = 0x610f00
        PG_DG_RAM1_N_1_PG_DG_RAM1_N = 0x3ffff
        PG_DG_RAM1_N_1_PG_DG_RAM1_N_OFFSET = 0
        PG_DG_RAM1_N_1_PG_DG_RAM1_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM2_N_1
        PG_DG_RAM2_N_1 = 0x611000
        PG_DG_RAM2_N_1_PG_DG_RAM2_N = 0x3ffff
        PG_DG_RAM2_N_1_PG_DG_RAM2_N_OFFSET = 0
        PG_DG_RAM2_N_1_PG_DG_RAM2_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM3_N_1
        PG_DG_RAM3_N_1 = 0x611100
        PG_DG_RAM3_N_1_PG_DG_RAM3_N = 0x3ffff
        PG_DG_RAM3_N_1_PG_DG_RAM3_N_OFFSET = 0
        PG_DG_RAM3_N_1_PG_DG_RAM3_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM4_N_1
        PG_DG_RAM4_N_1 = 0x611200
        PG_DG_RAM4_N_1_PG_DG_RAM4_N = 0x3ffff
        PG_DG_RAM4_N_1_PG_DG_RAM4_N_OFFSET = 0
        PG_DG_RAM4_N_1_PG_DG_RAM4_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM5_N_1
        PG_DG_RAM5_N_1 = 0x611300
        PG_DG_RAM5_N_1_PG_DG_RAM5_N = 0x3ffff
        PG_DG_RAM5_N_1_PG_DG_RAM5_N_OFFSET = 0
        PG_DG_RAM5_N_1_PG_DG_RAM5_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM6_N_1
        PG_DG_RAM6_N_1 = 0x611400
        PG_DG_RAM6_N_1_PG_ALU_FUNC_N = 0x6000
        PG_DG_RAM6_N_1_PG_ALU_FUNC_N_OFFSET = 13
        PG_DG_RAM6_N_1_PG_ALU_FUNC_N_RESET = 0x0
        PG_DG_RAM6_N_1_PG_SHFT_SEL_N = 0x78000
        PG_DG_RAM6_N_1_PG_SHFT_SEL_N_OFFSET = 15
        PG_DG_RAM6_N_1_PG_SHFT_SEL_N_RESET = 0x0
        PG_DG_RAM6_N_1_PG_DG_OUT_N = 0x300000
        PG_DG_RAM6_N_1_PG_DG_OUT_N_OFFSET = 20
        PG_DG_RAM6_N_1_PG_DG_OUT_N_RESET = 0x0
        PG_DG_RAM6_N_1_PG_DBM_SEL1_N = 0xc00000
        PG_DG_RAM6_N_1_PG_DBM_SEL1_N_OFFSET = 22
        PG_DG_RAM6_N_1_PG_DBM_SEL1_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM7_N_1
        PG_DG_RAM7_N_1 = 0x611500
        PG_DG_RAM7_N_1_PG_DG_RAM7_N = 0x3ffff
        PG_DG_RAM7_N_1_PG_DG_RAM7_N_OFFSET = 0
        PG_DG_RAM7_N_1_PG_DG_RAM7_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DG_RAM8_N_1
        PG_DG_RAM8_N_1 = 0x611600
        PG_DG_RAM8_N_1_PG_DG_RAM8_N = 0x3ffff
        PG_DG_RAM8_N_1_PG_DG_RAM8_N_OFFSET = 0
        PG_DG_RAM8_N_1_PG_DG_RAM8_N_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_RAM_ALL_1
        PG_HST_RAM_ALL_1 = 0x67c000
        PG_HST_RAM_ALL_1_PG_HST_RAM_ALL = 0xffffffff
        PG_HST_RAM_ALL_1_PG_HST_RAM_ALL_OFFSET = 0
        PG_HST_RAM_ALL_1_PG_HST_RAM_ALL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_CYC_CNTR_1
        PG_HST_CYC_CNTR_1 = 0x67c100
        PG_HST_CYC_CNTR_1_PG_HST_CYC_CNTR = 0xffffffff
        PG_HST_CYC_CNTR_1_PG_HST_CYC_CNTR_OFFSET = 0
        PG_HST_CYC_CNTR_1_PG_HST_CYC_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LC0_1
        PG_HST_LC0_1 = 0x67c200
        PG_HST_LC0_1_PG_HST_LC0 = 0xffffffff
        PG_HST_LC0_1_PG_HST_LC0_OFFSET = 0
        PG_HST_LC0_1_PG_HST_LC0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LC1_1
        PG_HST_LC1_1 = 0x67c300
        PG_HST_LC1_1_PG_HST_LC1 = 0xffffffff
        PG_HST_LC1_1_PG_HST_LC1_OFFSET = 0
        PG_HST_LC1_1_PG_HST_LC1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LC2_1
        PG_HST_LC2_1 = 0x67c400
        PG_HST_LC2_1_PG_HST_LC2 = 0xffffffff
        PG_HST_LC2_1_PG_HST_LC2_OFFSET = 0
        PG_HST_LC2_1_PG_HST_LC2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LC3_1
        PG_HST_LC3_1 = 0x67c500
        PG_HST_LC3_1_PG_HST_LC3 = 0xffffffff
        PG_HST_LC3_1_PG_HST_LC3_OFFSET = 0
        PG_HST_LC3_1_PG_HST_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_RPT_1
        PG_HST_RPT_1 = 0x67c600
        PG_HST_RPT_1_PG_HST_RPT = 0xffffffff
        PG_HST_RPT_1_PG_HST_RPT_OFFSET = 0
        PG_HST_RPT_1_PG_HST_RPT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_REF_1
        PG_HST_REF_1 = 0x67c700
        PG_HST_REF_1_PG_HST_REF_CNTR = 0xffff
        PG_HST_REF_1_PG_HST_REF_CNTR_OFFSET = 0
        PG_HST_REF_1_PG_HST_REF_CNTR_RESET = 0x0
        PG_HST_REF_1_PG_HST_DEAD_DUT = 0xff0000
        PG_HST_REF_1_PG_HST_DEAD_DUT_OFFSET = 16
        PG_HST_REF_1_PG_HST_DEAD_DUT_RESET = 0x0
        PG_HST_REF_1_PG_HST_DUT_FAIL = 0xff000000
        PG_HST_REF_1_PG_HST_DUT_FAIL_OFFSET = 24
        PG_HST_REF_1_PG_HST_DUT_FAIL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LVM_ADD_1
        PG_HST_LVM_ADD_1 = 0x67c800
        PG_HST_LVM_ADD_1_PG_HST_LVM_ADD = 0xffffffff
        PG_HST_LVM_ADD_1_PG_HST_LVM_ADD_OFFSET = 0
        PG_HST_LVM_ADD_1_PG_HST_LVM_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_HST_LVM_CYC_1
        PG_HST_LVM_CYC_1 = 0x67ca00
        PG_HST_LVM_CYC_1_PG_HST_LVM_CYC = 0xffffffff
        PG_HST_LVM_CYC_1_PG_HST_LVM_CYC_OFFSET = 0
        PG_HST_LVM_CYC_1_PG_HST_LVM_CYC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LC0_1
        PG_ERL_FF_LC0_1 = 0x680080
        PG_ERL_FF_LC0_1_PG_ERL_FF_LC0 = 0xffffffff
        PG_ERL_FF_LC0_1_PG_ERL_FF_LC0_OFFSET = 0
        PG_ERL_FF_LC0_1_PG_ERL_FF_LC0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LC1_1
        PG_ERL_FF_LC1_1 = 0x680100
        PG_ERL_FF_LC1_1_PG_ERL_FF_LC1 = 0xffffffff
        PG_ERL_FF_LC1_1_PG_ERL_FF_LC1_OFFSET = 0
        PG_ERL_FF_LC1_1_PG_ERL_FF_LC1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LC2_1
        PG_ERL_FF_LC2_1 = 0x680180
        PG_ERL_FF_LC2_1_PG_ERL_FF_LC2 = 0xffffffff
        PG_ERL_FF_LC2_1_PG_ERL_FF_LC2_OFFSET = 0
        PG_ERL_FF_LC2_1_PG_ERL_FF_LC2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LC3_1
        PG_ERL_FF_LC3_1 = 0x680200
        PG_ERL_FF_LC3_1_PG_ERL_FF_LC3 = 0xffffffff
        PG_ERL_FF_LC3_1_PG_ERL_FF_LC3_OFFSET = 0
        PG_ERL_FF_LC3_1_PG_ERL_FF_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_RPT_1
        PG_ERL_FF_RPT_1 = 0x680280
        PG_ERL_FF_RPT_1_PG_ERL_FF_RPT = 0xffffffff
        PG_ERL_FF_RPT_1_PG_ERL_FF_RPT_OFFSET = 0
        PG_ERL_FF_RPT_1_PG_ERL_FF_RPT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_REF_1
        PG_ERL_FF_REF_1 = 0x680300
        PG_ERL_FF_REF_1_PG_ERL_FF_REF = 0xffffffff
        PG_ERL_FF_REF_1_PG_ERL_FF_REF_OFFSET = 0
        PG_ERL_FF_REF_1_PG_ERL_FF_REF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LVM_ADD_1
        PG_ERL_FF_LVM_ADD_1 = 0x680380
        PG_ERL_FF_LVM_ADD_1_PG_ERL_FF_LVM_ADD = 0xffffffff
        PG_ERL_FF_LVM_ADD_1_PG_ERL_FF_LVM_ADD_OFFSET = 0
        PG_ERL_FF_LVM_ADD_1_PG_ERL_FF_LVM_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_LVM_CYC_1
        PG_ERL_FF_LVM_CYC_1 = 0x680400
        PG_ERL_FF_LVM_CYC_1_PG_ERL_FF_LVM_CYC = 0xffffffff
        PG_ERL_FF_LVM_CYC_1_PG_ERL_FF_LVM_CYC_OFFSET = 0
        PG_ERL_FF_LVM_CYC_1_PG_ERL_FF_LVM_CYC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ERL_FF_MAT_URAM_1
        PG_ERL_FF_MAT_URAM_1 = 0x680480
        PG_ERL_FF_MAT_URAM_1_PG_ERL_FF_MAT_URAM = 0xffffffff
        PG_ERL_FF_MAT_URAM_1_PG_ERL_FF_MAT_URAM_OFFSET = 0
        PG_ERL_FF_MAT_URAM_1_PG_ERL_FF_MAT_URAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_CYC_CNTR_1
        PG_LT_FF_CYC_CNTR_1 = 0x684000
        PG_LT_FF_CYC_CNTR_1_PG_LT_FF_CYC_CNTR = 0xffffffff
        PG_LT_FF_CYC_CNTR_1_PG_LT_FF_CYC_CNTR_OFFSET = 0
        PG_LT_FF_CYC_CNTR_1_PG_LT_FF_CYC_CNTR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LC0_1
        PG_LT_FF_LC0_1 = 0x684100
        PG_LT_FF_LC0_1_PG_LT_FF_LC0 = 0xffffffff
        PG_LT_FF_LC0_1_PG_LT_FF_LC0_OFFSET = 0
        PG_LT_FF_LC0_1_PG_LT_FF_LC0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LC1_1
        PG_LT_FF_LC1_1 = 0x684200
        PG_LT_FF_LC1_1_PG_LT_FF_LC1 = 0xffffffff
        PG_LT_FF_LC1_1_PG_LT_FF_LC1_OFFSET = 0
        PG_LT_FF_LC1_1_PG_LT_FF_LC1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LC2_1
        PG_LT_FF_LC2_1 = 0x684300
        PG_LT_FF_LC2_1_PG_LT_FF_LC2 = 0xffffffff
        PG_LT_FF_LC2_1_PG_LT_FF_LC2_OFFSET = 0
        PG_LT_FF_LC2_1_PG_LT_FF_LC2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LC3_1
        PG_LT_FF_LC3_1 = 0x684400
        PG_LT_FF_LC3_1_PG_LT_FF_LC3 = 0xffffffff
        PG_LT_FF_LC3_1_PG_LT_FF_LC3_OFFSET = 0
        PG_LT_FF_LC3_1_PG_LT_FF_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_RPT_1
        PG_LT_FF_RPT_1 = 0x684500
        PG_LT_FF_RPT_1_PG_LT_FF_RPT = 0xffffffff
        PG_LT_FF_RPT_1_PG_LT_FF_RPT_OFFSET = 0
        PG_LT_FF_RPT_1_PG_LT_FF_RPT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_REF_1
        PG_LT_FF_REF_1 = 0x684600
        PG_LT_FF_REF_1_PG_LT_FF_REF = 0xffffffff
        PG_LT_FF_REF_1_PG_LT_FF_REF_OFFSET = 0
        PG_LT_FF_REF_1_PG_LT_FF_REF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LVM_ADD_1
        PG_LT_FF_LVM_ADD_1 = 0x684700
        PG_LT_FF_LVM_ADD_1_PG_LT_FF_LVM_ADD = 0xffffffff
        PG_LT_FF_LVM_ADD_1_PG_LT_FF_LVM_ADD_OFFSET = 0
        PG_LT_FF_LVM_ADD_1_PG_LT_FF_LVM_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_LVM_CYC_1
        PG_LT_FF_LVM_CYC_1 = 0x684800
        PG_LT_FF_LVM_CYC_1_PG_LT_FF_LVM_CYC = 0xffffffff
        PG_LT_FF_LVM_CYC_1_PG_LT_FF_LVM_CYC_OFFSET = 0
        PG_LT_FF_LVM_CYC_1_PG_LT_FF_LVM_CYC_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_MAT_URAM_1
        PG_LT_FF_MAT_URAM_1 = 0x684900
        PG_LT_FF_MAT_URAM_1_PG_LT_FF_MAT_URAM = 0xffffffff
        PG_LT_FF_MAT_URAM_1_PG_LT_FF_MAT_URAM_OFFSET = 0
        PG_LT_FF_MAT_URAM_1_PG_LT_FF_MAT_URAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT0_1
        PG_LT_FF_DAT0_1 = 0x684a00
        PG_LT_FF_DAT0_1_PG_LT_FF_DAT0 = 0xffffffff
        PG_LT_FF_DAT0_1_PG_LT_FF_DAT0_OFFSET = 0
        PG_LT_FF_DAT0_1_PG_LT_FF_DAT0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT1_1
        PG_LT_FF_DAT1_1 = 0x684b00
        PG_LT_FF_DAT1_1_PG_LT_FF_DAT1 = 0xffffffff
        PG_LT_FF_DAT1_1_PG_LT_FF_DAT1_OFFSET = 0
        PG_LT_FF_DAT1_1_PG_LT_FF_DAT1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT2_1
        PG_LT_FF_DAT2_1 = 0x684c00
        PG_LT_FF_DAT2_1_PG_LT_FF_DAT2 = 0xffffffff
        PG_LT_FF_DAT2_1_PG_LT_FF_DAT2_OFFSET = 0
        PG_LT_FF_DAT2_1_PG_LT_FF_DAT2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT3_1
        PG_LT_FF_DAT3_1 = 0x684d00
        PG_LT_FF_DAT3_1_PG_LT_FF_DAT3 = 0xffffffff
        PG_LT_FF_DAT3_1_PG_LT_FF_DAT3_OFFSET = 0
        PG_LT_FF_DAT3_1_PG_LT_FF_DAT3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LT_FF_DAT4_1
        PG_LT_FF_DAT4_1 = 0x684e00
        PG_LT_FF_DAT4_1_PG_LT_FF_DAT4 = 0xffffffff
        PG_LT_FF_DAT4_1_PG_LT_FF_DAT4_OFFSET = 0
        PG_LT_FF_DAT4_1_PG_LT_FF_DAT4_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_COM_RAM0_1
        PG_COM_RAM0_1 = 0x614000
        PG_COM_RAM0_1_PG_COM_RAM0 = 0xffffffff
        PG_COM_RAM0_1_PG_COM_RAM0_OFFSET = 0
        PG_COM_RAM0_1_PG_COM_RAM0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_COM_RAM1_1
        PG_COM_RAM1_1 = 0x615000
        PG_COM_RAM1_1_PG_COM_RAM1 = 0xff
        PG_COM_RAM1_1_PG_COM_RAM1_OFFSET = 0
        PG_COM_RAM1_1_PG_COM_RAM1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_VP_RAM0_1
        OM_VP_RAM0_1 = 0x620000
        OM_VP_RAM0_1_OM_VP_RAM0 = 0xffffff
        OM_VP_RAM0_1_OM_VP_RAM0_OFFSET = 0
        OM_VP_RAM0_1_OM_VP_RAM0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::OM_VP_RAM1_1
        OM_VP_RAM1_1 = 0x628000
        OM_VP_RAM1_1_OM_VP_CHAN_MSB = 0xffffff
        OM_VP_RAM1_1_OM_VP_CHAN_MSB_OFFSET = 0
        OM_VP_RAM1_1_OM_VP_CHAN_MSB_RESET = 0x0
        OM_VP_RAM1_1_OM_VP_UTIL_A = 0x1000000
        OM_VP_RAM1_1_OM_VP_UTIL_A_OFFSET = 24
        OM_VP_RAM1_1_OM_VP_UTIL_A_RESET = 0x0
        OM_VP_RAM1_1_OM_VP_UTIL_B = 0x2000000
        OM_VP_RAM1_1_OM_VP_UTIL_B_OFFSET = 25
        OM_VP_RAM1_1_OM_VP_UTIL_B_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_ACML_RAM_1
        PG_ANC_ACML_RAM_1 = 0x678000
        PG_ANC_ACML_RAM_1_PG_ANC_ACML_RAM = 0xffff
        PG_ANC_ACML_RAM_1_PG_ANC_ACML_RAM_OFFSET = 0
        PG_ANC_ACML_RAM_1_PG_ANC_ACML_RAM_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_MSK0_1
        PG_IR_MSK0_1 = 0x6183e4
        PG_IR_MSK0_1_PG_IR_MSK0 = 0xffffffff
        PG_IR_MSK0_1_PG_IR_MSK0_OFFSET = 0
        PG_IR_MSK0_1_PG_IR_MSK0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_MSK1_1
        PG_IR_MSK1_1 = 0x6183e8
        PG_IR_MSK1_1_PG_IR_MSK1 = 0xff
        PG_IR_MSK1_1_PG_IR_MSK1_OFFSET = 0
        PG_IR_MSK1_1_PG_IR_MSK1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_MSKG_1
        PG_IR_MSKG_1 = 0x6183ec
        PG_IR_MSKG_1_PG_IR_STOP = 0x1
        PG_IR_MSKG_1_PG_IR_STOP_OFFSET = 0
        PG_IR_MSKG_1_PG_IR_STOP_RESET = 0x0
        PG_IR_MSKG_1_PG_IR_SF = 0x2
        PG_IR_MSKG_1_PG_IR_SF_OFFSET = 1
        PG_IR_MSKG_1_PG_IR_SF_RESET = 0x0
        PG_IR_MSKG_1_PG_IR_FLG = 0x4
        PG_IR_MSKG_1_PG_IR_FLG_OFFSET = 2
        PG_IR_MSKG_1_PG_IR_FLG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_REG_1
        PG_IR_REG_1 = 0x6183f0
        PG_IR_REG_1_PG_IR_REG = 0x7
        PG_IR_REG_1_PG_IR_REG_OFFSET = 0
        PG_IR_REG_1_PG_IR_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IR_OUT_1
        PG_IR_OUT_1 = 0x6183f4
        PG_IR_OUT_1_PG_IR_OUT = 0x7
        PG_IR_OUT_1_PG_IR_OUT_OFFSET = 0
        PG_IR_OUT_1_PG_IR_OUT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM1_1
        PG_URAM1_1 = 0x644000
        PG_URAM1_1_UR_CGAX_INV = 0x1
        PG_URAM1_1_UR_CGAX_INV_OFFSET = 0
        PG_URAM1_1_UR_CGAX_INV_RESET = 0x0
        PG_URAM1_1_UR_CGAX_MAIN = 0xe
        PG_URAM1_1_UR_CGAX_MAIN_OFFSET = 1
        PG_URAM1_1_UR_CGAX_MAIN_RESET = 0x0
        PG_URAM1_1_UR_CGAX_ALT = 0x70
        PG_URAM1_1_UR_CGAX_ALT_OFFSET = 4
        PG_URAM1_1_UR_CGAX_ALT_RESET = 0x0
        PG_URAM1_1_UR_CGAY_INV = 0x80
        PG_URAM1_1_UR_CGAY_INV_OFFSET = 7
        PG_URAM1_1_UR_CGAY_INV_RESET = 0x0
        PG_URAM1_1_UR_CGAY_MAIN = 0x700
        PG_URAM1_1_UR_CGAY_MAIN_OFFSET = 8
        PG_URAM1_1_UR_CGAY_MAIN_RESET = 0x0
        PG_URAM1_1_UR_CGAY_ALT = 0x3800
        PG_URAM1_1_UR_CGAY_ALT_OFFSET = 11
        PG_URAM1_1_UR_CGAY_ALT_RESET = 0x0
        PG_URAM1_1_UR_CGAZ_INV = 0x4000
        PG_URAM1_1_UR_CGAZ_INV_OFFSET = 14
        PG_URAM1_1_UR_CGAZ_INV_RESET = 0x0
        PG_URAM1_1_UR_CGAZ_MAIN = 0x38000
        PG_URAM1_1_UR_CGAZ_MAIN_OFFSET = 15
        PG_URAM1_1_UR_CGAZ_MAIN_RESET = 0x0
        PG_URAM1_1_UR_CGAZ_ALT = 0x1c0000
        PG_URAM1_1_UR_CGAZ_ALT_OFFSET = 18
        PG_URAM1_1_UR_CGAZ_ALT_RESET = 0x0
        PG_URAM1_1_UR_CGA_LK = 0x1e00000
        PG_URAM1_1_UR_CGA_LK_OFFSET = 21
        PG_URAM1_1_UR_CGA_LK_RESET = 0x0
        PG_URAM1_1_UR_CGBX_INV = 0x2000000
        PG_URAM1_1_UR_CGBX_INV_OFFSET = 25
        PG_URAM1_1_UR_CGBX_INV_RESET = 0x0
        PG_URAM1_1_UR_CGBX_MAIN = 0x1c000000
        PG_URAM1_1_UR_CGBX_MAIN_OFFSET = 26
        PG_URAM1_1_UR_CGBX_MAIN_RESET = 0x0
        PG_URAM1_1_UR_CGBX_ALT = 0xe0000000
        PG_URAM1_1_UR_CGBX_ALT_OFFSET = 29
        PG_URAM1_1_UR_CGBX_ALT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM2_1
        PG_URAM2_1 = 0x648000
        PG_URAM2_1_UR_CGBY_INV = 0x1
        PG_URAM2_1_UR_CGBY_INV_OFFSET = 0
        PG_URAM2_1_UR_CGBY_INV_RESET = 0x0
        PG_URAM2_1_UR_CGBY_MAIN = 0xe
        PG_URAM2_1_UR_CGBY_MAIN_OFFSET = 1
        PG_URAM2_1_UR_CGBY_MAIN_RESET = 0x0
        PG_URAM2_1_UR_CGBY_ALT = 0x70
        PG_URAM2_1_UR_CGBY_ALT_OFFSET = 4
        PG_URAM2_1_UR_CGBY_ALT_RESET = 0x0
        PG_URAM2_1_UR_CGBZ_INV = 0x80
        PG_URAM2_1_UR_CGBZ_INV_OFFSET = 7
        PG_URAM2_1_UR_CGBZ_INV_RESET = 0x0
        PG_URAM2_1_UR_CGBZ_MAIN = 0x700
        PG_URAM2_1_UR_CGBZ_MAIN_OFFSET = 8
        PG_URAM2_1_UR_CGBZ_MAIN_RESET = 0x0
        PG_URAM2_1_UR_CGBZ_ALT = 0x3800
        PG_URAM2_1_UR_CGBZ_ALT_OFFSET = 11
        PG_URAM2_1_UR_CGBZ_ALT_RESET = 0x0
        PG_URAM2_1_UR_CGB_LK = 0x3c000
        PG_URAM2_1_UR_CGB_LK_OFFSET = 14
        PG_URAM2_1_UR_CGB_LK_RESET = 0x0
        PG_URAM2_1_UR_CGCX_INV = 0x40000
        PG_URAM2_1_UR_CGCX_INV_OFFSET = 18
        PG_URAM2_1_UR_CGCX_INV_RESET = 0x0
        PG_URAM2_1_UR_CGCX_MAIN = 0x380000
        PG_URAM2_1_UR_CGCX_MAIN_OFFSET = 19
        PG_URAM2_1_UR_CGCX_MAIN_RESET = 0x0
        PG_URAM2_1_UR_CGCX_ALT = 0x1c00000
        PG_URAM2_1_UR_CGCX_ALT_OFFSET = 22
        PG_URAM2_1_UR_CGCX_ALT_RESET = 0x0
        PG_URAM2_1_UR_CGCY_INV = 0x2000000
        PG_URAM2_1_UR_CGCY_INV_OFFSET = 25
        PG_URAM2_1_UR_CGCY_INV_RESET = 0x0
        PG_URAM2_1_UR_CGCY_MAIN = 0x1c000000
        PG_URAM2_1_UR_CGCY_MAIN_OFFSET = 26
        PG_URAM2_1_UR_CGCY_MAIN_RESET = 0x0
        PG_URAM2_1_UR_CGCY_ALT = 0xe0000000
        PG_URAM2_1_UR_CGCY_ALT_OFFSET = 29
        PG_URAM2_1_UR_CGCY_ALT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM3_1
        PG_URAM3_1 = 0x64c000
        PG_URAM3_1_UR_CGCZ_INV = 0x1
        PG_URAM3_1_UR_CGCZ_INV_OFFSET = 0
        PG_URAM3_1_UR_CGCZ_INV_RESET = 0x0
        PG_URAM3_1_UR_CGCZ_MAIN = 0xe
        PG_URAM3_1_UR_CGCZ_MAIN_OFFSET = 1
        PG_URAM3_1_UR_CGCZ_MAIN_RESET = 0x0
        PG_URAM3_1_UR_CGCZ_ALT = 0x70
        PG_URAM3_1_UR_CGCZ_ALT_OFFSET = 4
        PG_URAM3_1_UR_CGCZ_ALT_RESET = 0x0
        PG_URAM3_1_UR_CGC_LK = 0x780
        PG_URAM3_1_UR_CGC_LK_OFFSET = 7
        PG_URAM3_1_UR_CGC_LK_RESET = 0x0
        PG_URAM3_1_UR_CGDX_INV = 0x800
        PG_URAM3_1_UR_CGDX_INV_OFFSET = 11
        PG_URAM3_1_UR_CGDX_INV_RESET = 0x0
        PG_URAM3_1_UR_CGDX_MAIN = 0x7000
        PG_URAM3_1_UR_CGDX_MAIN_OFFSET = 12
        PG_URAM3_1_UR_CGDX_MAIN_RESET = 0x0
        PG_URAM3_1_UR_CGDX_ALT = 0x38000
        PG_URAM3_1_UR_CGDX_ALT_OFFSET = 15
        PG_URAM3_1_UR_CGDX_ALT_RESET = 0x0
        PG_URAM3_1_UR_CGDY_INV = 0x40000
        PG_URAM3_1_UR_CGDY_INV_OFFSET = 18
        PG_URAM3_1_UR_CGDY_INV_RESET = 0x0
        PG_URAM3_1_UR_CGDY_MAIN = 0x380000
        PG_URAM3_1_UR_CGDY_MAIN_OFFSET = 19
        PG_URAM3_1_UR_CGDY_MAIN_RESET = 0x0
        PG_URAM3_1_UR_CGDY_ALT = 0x1c00000
        PG_URAM3_1_UR_CGDY_ALT_OFFSET = 22
        PG_URAM3_1_UR_CGDY_ALT_RESET = 0x0
        PG_URAM3_1_UR_CGDZ_INV = 0x2000000
        PG_URAM3_1_UR_CGDZ_INV_OFFSET = 25
        PG_URAM3_1_UR_CGDZ_INV_RESET = 0x0
        PG_URAM3_1_UR_CGDZ_MAIN = 0x1c000000
        PG_URAM3_1_UR_CGDZ_MAIN_OFFSET = 26
        PG_URAM3_1_UR_CGDZ_MAIN_RESET = 0x0
        PG_URAM3_1_UR_CGDZ_ALT = 0xe0000000
        PG_URAM3_1_UR_CGDZ_ALT_OFFSET = 29
        PG_URAM3_1_UR_CGDZ_ALT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM4_1
        PG_URAM4_1 = 0x650000
        PG_URAM4_1_UR_CGD_LK = 0xf
        PG_URAM4_1_UR_CGD_LK_OFFSET = 0
        PG_URAM4_1_UR_CGD_LK_RESET = 0x0
        PG_URAM4_1_UR_CGEX_INV = 0x10
        PG_URAM4_1_UR_CGEX_INV_OFFSET = 4
        PG_URAM4_1_UR_CGEX_INV_RESET = 0x0
        PG_URAM4_1_UR_CGEX_MAIN = 0xe0
        PG_URAM4_1_UR_CGEX_MAIN_OFFSET = 5
        PG_URAM4_1_UR_CGEX_MAIN_RESET = 0x0
        PG_URAM4_1_UR_CGEX_ALT = 0x700
        PG_URAM4_1_UR_CGEX_ALT_OFFSET = 8
        PG_URAM4_1_UR_CGEX_ALT_RESET = 0x0
        PG_URAM4_1_UR_CGEY_INV = 0x800
        PG_URAM4_1_UR_CGEY_INV_OFFSET = 11
        PG_URAM4_1_UR_CGEY_INV_RESET = 0x0
        PG_URAM4_1_UR_CGEY_MAIN = 0x7000
        PG_URAM4_1_UR_CGEY_MAIN_OFFSET = 12
        PG_URAM4_1_UR_CGEY_MAIN_RESET = 0x0
        PG_URAM4_1_UR_CGEY_ALT = 0x38000
        PG_URAM4_1_UR_CGEY_ALT_OFFSET = 15
        PG_URAM4_1_UR_CGEY_ALT_RESET = 0x0
        PG_URAM4_1_UR_CGEZ_INV = 0x40000
        PG_URAM4_1_UR_CGEZ_INV_OFFSET = 18
        PG_URAM4_1_UR_CGEZ_INV_RESET = 0x0
        PG_URAM4_1_UR_CGEZ_MAIN = 0x380000
        PG_URAM4_1_UR_CGEZ_MAIN_OFFSET = 19
        PG_URAM4_1_UR_CGEZ_MAIN_RESET = 0x0
        PG_URAM4_1_UR_CGEZ_ALT = 0x1c00000
        PG_URAM4_1_UR_CGEZ_ALT_OFFSET = 22
        PG_URAM4_1_UR_CGEZ_ALT_RESET = 0x0
        PG_URAM4_1_UR_CGE_LK = 0x1e000000
        PG_URAM4_1_UR_CGE_LK_OFFSET = 25
        PG_URAM4_1_UR_CGE_LK_RESET = 0x0
        PG_URAM4_1_UR_CGFX_MAIN = 0xe0000000
        PG_URAM4_1_UR_CGFX_MAIN_OFFSET = 29
        PG_URAM4_1_UR_CGFX_MAIN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM5_1
        PG_URAM5_1 = 0x654000
        PG_URAM5_1_UR_CGFX_INV = 0x1
        PG_URAM5_1_UR_CGFX_INV_OFFSET = 0
        PG_URAM5_1_UR_CGFX_INV_RESET = 0x0
        PG_URAM5_1_UR_CGFX_ALT = 0xe
        PG_URAM5_1_UR_CGFX_ALT_OFFSET = 1
        PG_URAM5_1_UR_CGFX_ALT_RESET = 0x0
        PG_URAM5_1_UR_CGFY_INV = 0x10
        PG_URAM5_1_UR_CGFY_INV_OFFSET = 4
        PG_URAM5_1_UR_CGFY_INV_RESET = 0x0
        PG_URAM5_1_UR_CGFY_MAIN = 0xe0
        PG_URAM5_1_UR_CGFY_MAIN_OFFSET = 5
        PG_URAM5_1_UR_CGFY_MAIN_RESET = 0x0
        PG_URAM5_1_UR_CGFY_ALT = 0x700
        PG_URAM5_1_UR_CGFY_ALT_OFFSET = 8
        PG_URAM5_1_UR_CGFY_ALT_RESET = 0x0
        PG_URAM5_1_UR_CGFZ_INV = 0x800
        PG_URAM5_1_UR_CGFZ_INV_OFFSET = 11
        PG_URAM5_1_UR_CGFZ_INV_RESET = 0x0
        PG_URAM5_1_UR_CGFZ_MAIN = 0x7000
        PG_URAM5_1_UR_CGFZ_MAIN_OFFSET = 12
        PG_URAM5_1_UR_CGFZ_MAIN_RESET = 0x0
        PG_URAM5_1_UR_CGFZ_ALT = 0x38000
        PG_URAM5_1_UR_CGFZ_ALT_OFFSET = 15
        PG_URAM5_1_UR_CGFZ_ALT_RESET = 0x0
        PG_URAM5_1_UR_CGF_LK = 0x3c0000
        PG_URAM5_1_UR_CGF_LK_OFFSET = 18
        PG_URAM5_1_UR_CGF_LK_RESET = 0x0
        PG_URAM5_1_UR_LD_CGA = 0x400000
        PG_URAM5_1_UR_LD_CGA_OFFSET = 22
        PG_URAM5_1_UR_LD_CGA_RESET = 0x0
        PG_URAM5_1_UR_LD_CGB = 0x800000
        PG_URAM5_1_UR_LD_CGB_OFFSET = 23
        PG_URAM5_1_UR_LD_CGB_RESET = 0x0
        PG_URAM5_1_UR_LD_CGC = 0x1000000
        PG_URAM5_1_UR_LD_CGC_OFFSET = 24
        PG_URAM5_1_UR_LD_CGC_RESET = 0x0
        PG_URAM5_1_UR_LD_CGD = 0x2000000
        PG_URAM5_1_UR_LD_CGD_OFFSET = 25
        PG_URAM5_1_UR_LD_CGD_RESET = 0x0
        PG_URAM5_1_UR_LD_CGE = 0x4000000
        PG_URAM5_1_UR_LD_CGE_OFFSET = 26
        PG_URAM5_1_UR_LD_CGE_RESET = 0x0
        PG_URAM5_1_UR_LD_CGF = 0x8000000
        PG_URAM5_1_UR_LD_CGF_OFFSET = 27
        PG_URAM5_1_UR_LD_CGF_RESET = 0x0
        PG_URAM5_1_UR_LD_CG_X = 0x10000000
        PG_URAM5_1_UR_LD_CG_X_OFFSET = 28
        PG_URAM5_1_UR_LD_CG_X_RESET = 0x0
        PG_URAM5_1_UR_LD_CG_Y = 0x20000000
        PG_URAM5_1_UR_LD_CG_Y_OFFSET = 29
        PG_URAM5_1_UR_LD_CG_Y_RESET = 0x0
        PG_URAM5_1_UR_LD_CG_Z = 0x40000000
        PG_URAM5_1_UR_LD_CG_Z_OFFSET = 30
        PG_URAM5_1_UR_LD_CG_Z_RESET = 0x0
        PG_URAM5_1_UR_LD_LC3 = 0x80000000
        PG_URAM5_1_UR_LD_LC3_OFFSET = 31
        PG_URAM5_1_UR_LD_LC3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM6_1
        PG_URAM6_1 = 0x658000
        PG_URAM6_1_UR_LD_DAT0 = 0xffffffff
        PG_URAM6_1_UR_LD_DAT0_OFFSET = 0
        PG_URAM6_1_UR_LD_DAT0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM7_1
        PG_URAM7_1 = 0x65c000
        PG_URAM7_1_UR_LD_DAT1 = 0xff
        PG_URAM7_1_UR_LD_DAT1_OFFSET = 0
        PG_URAM7_1_UR_LD_DAT1_RESET = 0x0
        PG_URAM7_1_UR_LD_EN = 0x100
        PG_URAM7_1_UR_LD_EN_OFFSET = 8
        PG_URAM7_1_UR_LD_EN_RESET = 0x0
        PG_URAM7_1_UR_LD_EOC = 0x200
        PG_URAM7_1_UR_LD_EOC_OFFSET = 9
        PG_URAM7_1_UR_LD_EOC_RESET = 0x0
        PG_URAM7_1_UR_REF_BRA_EN = 0x400
        PG_URAM7_1_UR_REF_BRA_EN_OFFSET = 10
        PG_URAM7_1_UR_REF_BRA_EN_RESET = 0x0
        PG_URAM7_1_UR_RPT = 0x800
        PG_URAM7_1_UR_RPT_OFFSET = 11
        PG_URAM7_1_UR_RPT_RESET = 0x0
        PG_URAM7_1_UR_STOP = 0x1000
        PG_URAM7_1_UR_STOP_OFFSET = 12
        PG_URAM7_1_UR_STOP_RESET = 0x0
        PG_URAM7_1_UR_CG_CMPX = 0x2000
        PG_URAM7_1_UR_CG_CMPX_OFFSET = 13
        PG_URAM7_1_UR_CG_CMPX_RESET = 0x0
        PG_URAM7_1_UR_CG_CMPY = 0x4000
        PG_URAM7_1_UR_CG_CMPY_OFFSET = 14
        PG_URAM7_1_UR_CG_CMPY_RESET = 0x0
        PG_URAM7_1_UR_CG_CMPZ = 0x8000
        PG_URAM7_1_UR_CG_CMPZ_OFFSET = 15
        PG_URAM7_1_UR_CG_CMPZ_RESET = 0x0
        PG_URAM7_1_UR_TS = 0xff0000
        PG_URAM7_1_UR_TS_OFFSET = 16
        PG_URAM7_1_UR_TS_RESET = 0x0
        PG_URAM7_1_UR_SS = 0xff000000
        PG_URAM7_1_UR_SS_OFFSET = 24
        PG_URAM7_1_UR_SS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM8_1
        PG_URAM8_1 = 0x660000
        PG_URAM8_1_UR_STOP_FAIL = 0x1
        PG_URAM8_1_UR_STOP_FAIL_OFFSET = 0
        PG_URAM8_1_UR_STOP_FAIL_RESET = 0x0
        PG_URAM8_1_UR_STOP_MAT = 0x2
        PG_URAM8_1_UR_STOP_MAT_OFFSET = 1
        PG_URAM8_1_UR_STOP_MAT_RESET = 0x0
        PG_URAM8_1_UR_BRA_MAT = 0x4
        PG_URAM8_1_UR_BRA_MAT_OFFSET = 2
        PG_URAM8_1_UR_BRA_MAT_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_MAT = 0x8
        PG_URAM8_1_UR_BRA_NO_MAT_OFFSET = 3
        PG_URAM8_1_UR_BRA_NO_MAT_RESET = 0x0
        PG_URAM8_1_UR_PF_EN = 0x10
        PG_URAM8_1_UR_PF_EN_OFFSET = 4
        PG_URAM8_1_UR_PF_EN_RESET = 0x0
        PG_URAM8_1_UR_SCOP = 0x20
        PG_URAM8_1_UR_SCOP_OFFSET = 5
        PG_URAM8_1_UR_SCOP_RESET = 0x0
        PG_URAM8_1_UR_STV = 0x40
        PG_URAM8_1_UR_STV_OFFSET = 6
        PG_URAM8_1_UR_STV_RESET = 0x0
        PG_URAM8_1_UR_IGNF = 0x80
        PG_URAM8_1_UR_IGNF_OFFSET = 7
        PG_URAM8_1_UR_IGNF_RESET = 0x0
        PG_URAM8_1_UR_LVM_EN = 0x100
        PG_URAM8_1_UR_LVM_EN_OFFSET = 8
        PG_URAM8_1_UR_LVM_EN_RESET = 0x0
        PG_URAM8_1_UR_DS_M = 0x1fe00
        PG_URAM8_1_UR_DS_M_OFFSET = 9
        PG_URAM8_1_UR_DS_M_RESET = 0x0
        PG_URAM8_1_UR_STOP_BRA = 0x20000
        PG_URAM8_1_UR_STOP_BRA_OFFSET = 17
        PG_URAM8_1_UR_STOP_BRA_RESET = 0x0
        PG_URAM8_1_UR_HLD = 0x40000
        PG_URAM8_1_UR_HLD_OFFSET = 18
        PG_URAM8_1_UR_HLD_RESET = 0x0
        PG_URAM8_1_UR_BRA_HLD = 0x80000
        PG_URAM8_1_UR_BRA_HLD_OFFSET = 19
        PG_URAM8_1_UR_BRA_HLD_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_CG = 0x100000
        PG_URAM8_1_UR_BRA_NO_CG_OFFSET = 20
        PG_URAM8_1_UR_BRA_NO_CG_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_FLG = 0x200000
        PG_URAM8_1_UR_BRA_NO_FLG_OFFSET = 21
        PG_URAM8_1_UR_BRA_NO_FLG_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_LC3 = 0x400000
        PG_URAM8_1_UR_BRA_NO_LC3_OFFSET = 22
        PG_URAM8_1_UR_BRA_NO_LC3_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_LC2 = 0x800000
        PG_URAM8_1_UR_BRA_NO_LC2_OFFSET = 23
        PG_URAM8_1_UR_BRA_NO_LC2_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_LC1 = 0x1000000
        PG_URAM8_1_UR_BRA_NO_LC1_OFFSET = 24
        PG_URAM8_1_UR_BRA_NO_LC1_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_LC0 = 0x2000000
        PG_URAM8_1_UR_BRA_NO_LC0_OFFSET = 25
        PG_URAM8_1_UR_BRA_NO_LC0_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_PF = 0x4000000
        PG_URAM8_1_UR_BRA_NO_PF_OFFSET = 26
        PG_URAM8_1_UR_BRA_NO_PF_RESET = 0x0
        PG_URAM8_1_UR_BRA_NO_SF = 0x8000000
        PG_URAM8_1_UR_BRA_NO_SF_OFFSET = 27
        PG_URAM8_1_UR_BRA_NO_SF_RESET = 0x0
        PG_URAM8_1_UR_FC_A_EN = 0x10000000
        PG_URAM8_1_UR_FC_A_EN_OFFSET = 28
        PG_URAM8_1_UR_FC_A_EN_RESET = 0x0
        PG_URAM8_1_UR_FC_A_RST = 0x20000000
        PG_URAM8_1_UR_FC_A_RST_OFFSET = 29
        PG_URAM8_1_UR_FC_A_RST_RESET = 0x0
        PG_URAM8_1_UR_FC_B_EN = 0x40000000
        PG_URAM8_1_UR_FC_B_EN_OFFSET = 30
        PG_URAM8_1_UR_FC_B_EN_RESET = 0x0
        PG_URAM8_1_UR_FC_B_RST = 0x80000000
        PG_URAM8_1_UR_FC_B_RST_OFFSET = 31
        PG_URAM8_1_UR_FC_B_RST_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM9_1
        PG_URAM9_1 = 0x664000
        PG_URAM9_1_UR_MC_ADDR = 0xffffff
        PG_URAM9_1_UR_MC_ADDR_OFFSET = 0
        PG_URAM9_1_UR_MC_ADDR_RESET = 0x0
        PG_URAM9_1_UR_MC_HOLD = 0x40000000
        PG_URAM9_1_UR_MC_HOLD_OFFSET = 30
        PG_URAM9_1_UR_MC_HOLD_RESET = 0x0
        PG_URAM9_1_UR_MC_BRANCH = 0x80000000
        PG_URAM9_1_UR_MC_BRANCH_OFFSET = 31
        PG_URAM9_1_UR_MC_BRANCH_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM10_1
        PG_URAM10_1 = 0x668000
        PG_URAM10_1_PG_URAM10 = 0xffffffff
        PG_URAM10_1_PG_URAM10_OFFSET = 0
        PG_URAM10_1_PG_URAM10_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM11_1
        PG_URAM11_1 = 0x66c000
        PG_URAM11_1_UR_DS_N = 0xff
        PG_URAM11_1_UR_DS_N_OFFSET = 0
        PG_URAM11_1_UR_DS_N_RESET = 0x0
        PG_URAM11_1_UR_ADD_M = 0x700
        PG_URAM11_1_UR_ADD_M_OFFSET = 8
        PG_URAM11_1_UR_ADD_M_RESET = 0x0
        PG_URAM11_1_UR_ADD_N = 0x3800
        PG_URAM11_1_UR_ADD_N_OFFSET = 11
        PG_URAM11_1_UR_ADD_N_RESET = 0x0
        PG_URAM11_1_UR_DAT_M = 0x1c000
        PG_URAM11_1_UR_DAT_M_OFFSET = 14
        PG_URAM11_1_UR_DAT_M_RESET = 0x0
        PG_URAM11_1_UR_DAT_N = 0xe0000
        PG_URAM11_1_UR_DAT_N_OFFSET = 17
        PG_URAM11_1_UR_DAT_N_RESET = 0x0
        PG_URAM11_1_UR_CG_INV_EOC = 0x100000
        PG_URAM11_1_UR_CG_INV_EOC_OFFSET = 20
        PG_URAM11_1_UR_CG_INV_EOC_RESET = 0x0
        PG_URAM11_1_UR_BRA_PF = 0x200000
        PG_URAM11_1_UR_BRA_PF_OFFSET = 21
        PG_URAM11_1_UR_BRA_PF_RESET = 0x0
        PG_URAM11_1_UR_BRA_SF = 0x400000
        PG_URAM11_1_UR_BRA_SF_OFFSET = 22
        PG_URAM11_1_UR_BRA_SF_RESET = 0x0
        PG_URAM11_1_UR_STOP_NO_BRA = 0x800000
        PG_URAM11_1_UR_STOP_NO_BRA_OFFSET = 23
        PG_URAM11_1_UR_STOP_NO_BRA_RESET = 0x0
        PG_URAM11_1_UR_BRA_ANC_BZ = 0x1000000
        PG_URAM11_1_UR_BRA_ANC_BZ_OFFSET = 24
        PG_URAM11_1_UR_BRA_ANC_BZ_RESET = 0x0
        PG_URAM11_1_UR_BRA_NO_ANC_BZ = 0x2000000
        PG_URAM11_1_UR_BRA_NO_ANC_BZ_OFFSET = 25
        PG_URAM11_1_UR_BRA_NO_ANC_BZ_RESET = 0x0
        PG_URAM11_1_UR_BRA_LVM = 0x4000000
        PG_URAM11_1_UR_BRA_LVM_OFFSET = 26
        PG_URAM11_1_UR_BRA_LVM_RESET = 0x0
        PG_URAM11_1_UR_BRA_NO_LVM = 0x8000000
        PG_URAM11_1_UR_BRA_NO_LVM_OFFSET = 27
        PG_URAM11_1_UR_BRA_NO_LVM_RESET = 0x0
        PG_URAM11_1_UR_BRA_INV = 0x10000000
        PG_URAM11_1_UR_BRA_INV_OFFSET = 28
        PG_URAM11_1_UR_BRA_INV_RESET = 0x0
        PG_URAM11_1_UR_LVM_CNTR_EN = 0x20000000
        PG_URAM11_1_UR_LVM_CNTR_EN_OFFSET = 29
        PG_URAM11_1_UR_LVM_CNTR_EN_RESET = 0x0
        PG_URAM11_1_UR_DBM_EN = 0x40000000
        PG_URAM11_1_UR_DBM_EN_OFFSET = 30
        PG_URAM11_1_UR_DBM_EN_RESET = 0x0
        PG_URAM11_1_UR_ECR_EN = 0x80000000
        PG_URAM11_1_UR_ECR_EN_OFFSET = 31
        PG_URAM11_1_UR_ECR_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM12_1
        PG_URAM12_1 = 0x670000
        PG_URAM12_1_UR_MAT = 0xffff
        PG_URAM12_1_UR_MAT_OFFSET = 0
        PG_URAM12_1_UR_MAT_RESET = 0x0
        PG_URAM12_1_UR_BRA_CG = 0x10000
        PG_URAM12_1_UR_BRA_CG_OFFSET = 16
        PG_URAM12_1_UR_BRA_CG_RESET = 0x0
        PG_URAM12_1_UR_LD_OPC = 0x3e0000
        PG_URAM12_1_UR_LD_OPC_OFFSET = 17
        PG_URAM12_1_UR_LD_OPC_RESET = 0x0
        PG_URAM12_1_UR_EM_CFG_SEL = 0xc00000
        PG_URAM12_1_UR_EM_CFG_SEL_OFFSET = 22
        PG_URAM12_1_UR_EM_CFG_SEL_RESET = 0x0
        PG_URAM12_1_UR_BRA_DRAM_BZ = 0x1000000
        PG_URAM12_1_UR_BRA_DRAM_BZ_OFFSET = 24
        PG_URAM12_1_UR_BRA_DRAM_BZ_RESET = 0x0
        PG_URAM12_1_UR_BRA_NO_DRAM_BZ = 0x2000000
        PG_URAM12_1_UR_BRA_NO_DRAM_BZ_OFFSET = 25
        PG_URAM12_1_UR_BRA_NO_DRAM_BZ_RESET = 0x0
        PG_URAM12_1_UR_REF_LD_EN = 0x4000000
        PG_URAM12_1_UR_REF_LD_EN_OFFSET = 26
        PG_URAM12_1_UR_REF_LD_EN_RESET = 0x0
        PG_URAM12_1_UR_REF_CNT_EN = 0x8000000
        PG_URAM12_1_UR_REF_CNT_EN_OFFSET = 27
        PG_URAM12_1_UR_REF_CNT_EN_RESET = 0x0
        PG_URAM12_1_UR_BRA_EM0_ECR = 0x10000000
        PG_URAM12_1_UR_BRA_EM0_ECR_OFFSET = 28
        PG_URAM12_1_UR_BRA_EM0_ECR_RESET = 0x0
        PG_URAM12_1_UR_BRA_NO_EM0_ECR = 0x20000000
        PG_URAM12_1_UR_BRA_NO_EM0_ECR_OFFSET = 29
        PG_URAM12_1_UR_BRA_NO_EM0_ECR_RESET = 0x0
        PG_URAM12_1_UR_BRA_EM1_ECR = 0x40000000
        PG_URAM12_1_UR_BRA_EM1_ECR_OFFSET = 30
        PG_URAM12_1_UR_BRA_EM1_ECR_RESET = 0x0
        PG_URAM12_1_UR_BRA_NO_EM1_ECR = 0x80000000
        PG_URAM12_1_UR_BRA_NO_EM1_ECR_OFFSET = 31
        PG_URAM12_1_UR_BRA_NO_EM1_ECR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_URAM13_1
        PG_URAM13_1 = 0x674000
        PG_URAM13_1_UR_RST_LC0 = 0x1
        PG_URAM13_1_UR_RST_LC0_OFFSET = 0
        PG_URAM13_1_UR_RST_LC0_RESET = 0x0
        PG_URAM13_1_UR_RST_LC1 = 0x2
        PG_URAM13_1_UR_RST_LC1_OFFSET = 1
        PG_URAM13_1_UR_RST_LC1_RESET = 0x0
        PG_URAM13_1_UR_RST_LC2 = 0x4
        PG_URAM13_1_UR_RST_LC2_OFFSET = 2
        PG_URAM13_1_UR_RST_LC2_RESET = 0x0
        PG_URAM13_1_UR_RST_LC3 = 0x8
        PG_URAM13_1_UR_RST_LC3_OFFSET = 3
        PG_URAM13_1_UR_RST_LC3_RESET = 0x0
        PG_URAM13_1_UR_RST_MAT = 0x10
        PG_URAM13_1_UR_RST_MAT_OFFSET = 4
        PG_URAM13_1_UR_RST_MAT_RESET = 0x0
        PG_URAM13_1_UR_BRA_BLK0 = 0x20
        PG_URAM13_1_UR_BRA_BLK0_OFFSET = 5
        PG_URAM13_1_UR_BRA_BLK0_RESET = 0x0
        PG_URAM13_1_UR_BRA_NO_BLK0 = 0x40
        PG_URAM13_1_UR_BRA_NO_BLK0_OFFSET = 6
        PG_URAM13_1_UR_BRA_NO_BLK0_RESET = 0x0
        PG_URAM13_1_UR_EMU_MEM_SEL = 0xe00
        PG_URAM13_1_UR_EMU_MEM_SEL_OFFSET = 9
        PG_URAM13_1_UR_EMU_MEM_SEL_RESET = 0x0
        PG_URAM13_1_UR_BRA_BLK1 = 0x1000
        PG_URAM13_1_UR_BRA_BLK1_OFFSET = 12
        PG_URAM13_1_UR_BRA_BLK1_RESET = 0x0
        PG_URAM13_1_UR_BRA_NO_BLK1 = 0x2000
        PG_URAM13_1_UR_BRA_NO_BLK1_OFFSET = 13
        PG_URAM13_1_UR_BRA_NO_BLK1_RESET = 0x0
        PG_URAM13_1_UR_BRA_MDF = 0x4000
        PG_URAM13_1_UR_BRA_MDF_OFFSET = 14
        PG_URAM13_1_UR_BRA_MDF_RESET = 0x0
        PG_URAM13_1_UR_BRA_NO_MDF = 0x8000
        PG_URAM13_1_UR_BRA_NO_MDF_OFFSET = 15
        PG_URAM13_1_UR_BRA_NO_MDF_RESET = 0x0
        PG_URAM13_1_UR_MD_MDF_SEL = 0xf0000
        PG_URAM13_1_UR_MD_MDF_SEL_OFFSET = 16
        PG_URAM13_1_UR_MD_MDF_SEL_RESET = 0x0
        PG_URAM13_1_UR_MD_SET_SEL = 0x300000
        PG_URAM13_1_UR_MD_SET_SEL_OFFSET = 20
        PG_URAM13_1_UR_MD_SET_SEL_RESET = 0x0
        PG_URAM13_1_UR_MD_SET_EN = 0x400000
        PG_URAM13_1_UR_MD_SET_EN_OFFSET = 22
        PG_URAM13_1_UR_MD_SET_EN_RESET = 0x0
        PG_URAM13_1_UR_CYC_CNT_EN = 0x800000
        PG_URAM13_1_UR_CYC_CNT_EN_OFFSET = 23
        PG_URAM13_1_UR_CYC_CNT_EN_RESET = 0x0
        PG_URAM13_1_UR_FS = 0xff000000
        PG_URAM13_1_UR_FS_OFFSET = 24
        PG_URAM13_1_UR_FS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_FDUT_1
        PG_MD_FDUT_1 = 0x6183a0
        PG_MD_FDUT_1_PG_MD_FDUT = 0xff
        PG_MD_FDUT_1_PG_MD_FDUT_OFFSET = 0
        PG_MD_FDUT_1_PG_MD_FDUT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_DUT_EN_1
        PG_MD_DUT_EN_1 = 0x6183a8
        PG_MD_DUT_EN_1_PG_MD_DUT_EN = 0xff
        PG_MD_DUT_EN_1_PG_MD_DUT_EN_OFFSET = 0
        PG_MD_DUT_EN_1_PG_MD_DUT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_CFG0_1
        PG_MD_CFG0_1 = 0x6183ac
        PG_MD_CFG0_1_PG_MD_CFG0 = 0xf
        PG_MD_CFG0_1_PG_MD_CFG0_OFFSET = 0
        PG_MD_CFG0_1_PG_MD_CFG0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_CFG1_1
        PG_MD_CFG1_1 = 0x60009c
        PG_MD_CFG1_1_PG_MD_CFG1 = 0xf
        PG_MD_CFG1_1_PG_MD_CFG1_OFFSET = 0
        PG_MD_CFG1_1_PG_MD_CFG1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_PFSF_SEL_1
        PG_MD_PFSF_SEL_1 = 0x6183b0
        PG_MD_PFSF_SEL_1_PG_MD_PFSF_SEL = 0x1
        PG_MD_PFSF_SEL_1_PG_MD_PFSF_SEL_OFFSET = 0
        PG_MD_PFSF_SEL_1_PG_MD_PFSF_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_DF_INV_1
        PG_MD_DF_INV_1 = 0x61c044
        PG_MD_DF_INV_1_PG_MD_DF_INV = 0xff
        PG_MD_DF_INV_1_PG_MD_DF_INV_OFFSET = 0
        PG_MD_DF_INV_1_PG_MD_DF_INV_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_STOP_EN_1
        PG_MD_STOP_EN_1 = 0x6183b4
        PG_MD_STOP_EN_1_PG_MD_STOP_EN = 0x1
        PG_MD_STOP_EN_1_PG_MD_STOP_EN_OFFSET = 0
        PG_MD_STOP_EN_1_PG_MD_STOP_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_LD_SEL_1
        PG_MD_LD_SEL_1 = 0x6183b8
        PG_MD_LD_SEL_1_PG_MD_SET0 = 0xff
        PG_MD_LD_SEL_1_PG_MD_SET0_OFFSET = 0
        PG_MD_LD_SEL_1_PG_MD_SET0_RESET = 0x0
        PG_MD_LD_SEL_1_PG_MD_SET1 = 0xff00
        PG_MD_LD_SEL_1_PG_MD_SET1_OFFSET = 8
        PG_MD_LD_SEL_1_PG_MD_SET1_RESET = 0x0
        PG_MD_LD_SEL_1_PG_MD_SET2 = 0xff0000
        PG_MD_LD_SEL_1_PG_MD_SET2_OFFSET = 16
        PG_MD_LD_SEL_1_PG_MD_SET2_RESET = 0x0
        PG_MD_LD_SEL_1_PG_MD_SET3 = 0xff000000
        PG_MD_LD_SEL_1_PG_MD_SET3_OFFSET = 24
        PG_MD_LD_SEL_1_PG_MD_SET3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT0_1
        PG_MD_MX_DUT0_1 = 0x618000
        PG_MD_MX_DUT0_1_PG_MD_MX_DUT0 = 0x3f
        PG_MD_MX_DUT0_1_PG_MD_MX_DUT0_OFFSET = 0
        PG_MD_MX_DUT0_1_PG_MD_MX_DUT0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT1_1
        PG_MD_MX_DUT1_1 = 0x618080
        PG_MD_MX_DUT1_1_PG_MD_MX_DUT1 = 0x3f
        PG_MD_MX_DUT1_1_PG_MD_MX_DUT1_OFFSET = 0
        PG_MD_MX_DUT1_1_PG_MD_MX_DUT1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT2_1
        PG_MD_MX_DUT2_1 = 0x618100
        PG_MD_MX_DUT2_1_PG_MD_MX_DUT2 = 0x3f
        PG_MD_MX_DUT2_1_PG_MD_MX_DUT2_OFFSET = 0
        PG_MD_MX_DUT2_1_PG_MD_MX_DUT2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT3_1
        PG_MD_MX_DUT3_1 = 0x618180
        PG_MD_MX_DUT3_1_PG_MD_MX_DUT3 = 0x3f
        PG_MD_MX_DUT3_1_PG_MD_MX_DUT3_OFFSET = 0
        PG_MD_MX_DUT3_1_PG_MD_MX_DUT3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT4_1
        PG_MD_MX_DUT4_1 = 0x618200
        PG_MD_MX_DUT4_1_PG_MD_MX_DUT4 = 0x3f
        PG_MD_MX_DUT4_1_PG_MD_MX_DUT4_OFFSET = 0
        PG_MD_MX_DUT4_1_PG_MD_MX_DUT4_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT5_1
        PG_MD_MX_DUT5_1 = 0x618280
        PG_MD_MX_DUT5_1_PG_MD_MX_DUT5 = 0x3f
        PG_MD_MX_DUT5_1_PG_MD_MX_DUT5_OFFSET = 0
        PG_MD_MX_DUT5_1_PG_MD_MX_DUT5_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT6_1
        PG_MD_MX_DUT6_1 = 0x618300
        PG_MD_MX_DUT6_1_PG_MD_MX_DUT6 = 0x3f
        PG_MD_MX_DUT6_1_PG_MD_MX_DUT6_OFFSET = 0
        PG_MD_MX_DUT6_1_PG_MD_MX_DUT6_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_DUT7_1
        PG_MD_MX_DUT7_1 = 0x618380
        PG_MD_MX_DUT7_1_PG_MD_MX_DUT7 = 0x3f
        PG_MD_MX_DUT7_1_PG_MD_MX_DUT7_OFFSET = 0
        PG_MD_MX_DUT7_1_PG_MD_MX_DUT7_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_RST_EN_1
        PG_MD_RST_EN_1 = 0x61c000
        PG_MD_RST_EN_1_PG_MD_RST_EN = 0x1
        PG_MD_RST_EN_1_PG_MD_RST_EN_OFFSET = 0
        PG_MD_RST_EN_1_PG_MD_RST_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_WE_1
        PG_MD_MX_WE_1 = 0x6183bc
        PG_MD_MX_WE_1_PG_MD_MX_WE = 0xf
        PG_MD_MX_WE_1_PG_MD_MX_WE_OFFSET = 0
        PG_MD_MX_WE_1_PG_MD_MX_WE_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_MD_MX_IGNF_1
        PG_MD_MX_IGNF_1 = 0x6183c0
        PG_MD_MX_IGNF_1_PG_MD_MX_IGNF = 0xf
        PG_MD_MX_IGNF_1_PG_MD_MX_IGNF_OFFSET = 0
        PG_MD_MX_IGNF_1_PG_MD_MX_IGNF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BLK_CNTR_SEL0_1
        PG_BLK_CNTR_SEL0_1 = 0x6183c4
        PG_BLK_CNTR_SEL0_1_PG_BLK_CNTR_SEL0 = 0x1f
        PG_BLK_CNTR_SEL0_1_PG_BLK_CNTR_SEL0_OFFSET = 0
        PG_BLK_CNTR_SEL0_1_PG_BLK_CNTR_SEL0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_REF_HI16_1
        PG_REF_HI16_1 = 0x6183c8
        PG_REF_HI16_1_PG_REF_HI16 = 0x1
        PG_REF_HI16_1_PG_REF_HI16_OFFSET = 0
        PG_REF_HI16_1_PG_REF_HI16_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BAD_BLK_RAM0_1
        PG_BAD_BLK_RAM0_1 = 0x61a000
        PG_BAD_BLK_RAM0_1_PG_BAD_BLK_RAM0 = 0xffffffff
        PG_BAD_BLK_RAM0_1_PG_BAD_BLK_RAM0_OFFSET = 0
        PG_BAD_BLK_RAM0_1_PG_BAD_BLK_RAM0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BAD_BLK_RAM1_1
        PG_BAD_BLK_RAM1_1 = 0x61e000
        PG_BAD_BLK_RAM1_1_PG_BAD_BLK_RAM1 = 0xffffffff
        PG_BAD_BLK_RAM1_1_PG_BAD_BLK_RAM1_OFFSET = 0
        PG_BAD_BLK_RAM1_1_PG_BAD_BLK_RAM1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BLK_PFSF_SEL_1
        PG_BLK_PFSF_SEL_1 = 0x6183cc
        PG_BLK_PFSF_SEL_1_PG_BLK_PFSF_SEL = 0x1
        PG_BLK_PFSF_SEL_1_PG_BLK_PFSF_SEL_OFFSET = 0
        PG_BLK_PFSF_SEL_1_PG_BLK_PFSF_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TOT_SF_SEL_1
        PG_TOT_SF_SEL_1 = 0x61c004
        PG_TOT_SF_SEL_1_PG_TOT_SF_SEL = 0x1
        PG_TOT_SF_SEL_1_PG_TOT_SF_SEL_OFFSET = 0
        PG_TOT_SF_SEL_1_PG_TOT_SF_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ACT0_1
        PG_EM_ACT0_1 = 0x61c028
        PG_EM_ACT0_1_PG_EM_ACT0 = 0x1
        PG_EM_ACT0_1_PG_EM_ACT0_OFFSET = 0
        PG_EM_ACT0_1_PG_EM_ACT0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ACT1_1
        PG_EM_ACT1_1 = 0x61c02c
        PG_EM_ACT1_1_PG_EM_ACT1 = 0x1
        PG_EM_ACT1_1_PG_EM_ACT1_OFFSET = 0
        PG_EM_ACT1_1_PG_EM_ACT1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ACT2_1
        PG_EM_ACT2_1 = 0x61c030
        PG_EM_ACT2_1_PG_EM_ACT2 = 0x1
        PG_EM_ACT2_1_PG_EM_ACT2_OFFSET = 0
        PG_EM_ACT2_1_PG_EM_ACT2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_ACT3_1
        PG_EM_ACT3_1 = 0x61c034
        PG_EM_ACT3_1_PG_EM_ACT3 = 0x1
        PG_EM_ACT3_1_PG_EM_ACT3_OFFSET = 0
        PG_EM_ACT3_1_PG_EM_ACT3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_BLK_MD_EN_1
        PG_BLK_MD_EN_1 = 0x61c038
        PG_BLK_MD_EN_1_PG_BLK_MD_EN = 0x1
        PG_BLK_MD_EN_1_PG_BLK_MD_EN_OFFSET = 0
        PG_BLK_MD_EN_1_PG_BLK_MD_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_MIX_M_1
        PG_TP_MIX_M_1 = 0x61c040
        PG_TP_MIX_M_1_PG_TP_MIX_MA = 0xff
        PG_TP_MIX_M_1_PG_TP_MIX_MA_OFFSET = 0
        PG_TP_MIX_M_1_PG_TP_MIX_MA_RESET = 0x0
        PG_TP_MIX_M_1_PG_TP_MIX_MB = 0xff00
        PG_TP_MIX_M_1_PG_TP_MIX_MB_OFFSET = 8
        PG_TP_MIX_M_1_PG_TP_MIX_MB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_TP_MIX_N_1
        PG_TP_MIX_N_1 = 0x61c048
        PG_TP_MIX_N_1_PG_TP_MIX_NA = 0xff
        PG_TP_MIX_N_1_PG_TP_MIX_NA_OFFSET = 0
        PG_TP_MIX_N_1_PG_TP_MIX_NA_RESET = 0x0
        PG_TP_MIX_N_1_PG_TP_MIX_NB = 0xff00
        PG_TP_MIX_N_1_PG_TP_MIX_NB_OFFSET = 8
        PG_TP_MIX_N_1_PG_TP_MIX_NB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_MIN_1
        PG_ECR_ADD_MIN_1 = 0x61c090
        PG_ECR_ADD_MIN_1_PG_ECR_ADD_MIN = 0xffffffff
        PG_ECR_ADD_MIN_1_PG_ECR_ADD_MIN_OFFSET = 0
        PG_ECR_ADD_MIN_1_PG_ECR_ADD_MIN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ECR_ADD_MAX_1
        PG_ECR_ADD_MAX_1 = 0x61c094
        PG_ECR_ADD_MAX_1_PG_ECR_ADD_MAX = 0xffffffff
        PG_ECR_ADD_MAX_1_PG_ECR_ADD_MAX_OFFSET = 0
        PG_ECR_ADD_MAX_1_PG_ECR_ADD_MAX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_K2_XA_1
        PG_K2_XA_1 = 0x61c098
        PG_K2_XA_1_PG_K2_XA = 0x1
        PG_K2_XA_1_PG_K2_XA_OFFSET = 0
        PG_K2_XA_1_PG_K2_XA_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LVM_ADD_MIN_1
        PG_LVM_ADD_MIN_1 = 0x61c09c
        PG_LVM_ADD_MIN_1_PG_LVM_ADD_MIN = 0xffffffff
        PG_LVM_ADD_MIN_1_PG_LVM_ADD_MIN_OFFSET = 0
        PG_LVM_ADD_MIN_1_PG_LVM_ADD_MIN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_LVM_ADD_MAX_1
        PG_LVM_ADD_MAX_1 = 0x61c0bc
        PG_LVM_ADD_MAX_1_PG_LVM_ADD_MAX = 0xffffffff
        PG_LVM_ADD_MAX_1_PG_LVM_ADD_MAX_OFFSET = 0
        PG_LVM_ADD_MAX_1_PG_LVM_ADD_MAX_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_FLG_DEL_SEL_1
        PG_FLG_DEL_SEL_1 = 0x61c800
        PG_FLG_DEL_SEL_1_PG_FLG_DEL_SEL = 0xf
        PG_FLG_DEL_SEL_1_PG_FLG_DEL_SEL_OFFSET = 0
        PG_FLG_DEL_SEL_1_PG_FLG_DEL_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_RAM_SUB_RTN_STCK_1
        PG_RAM_SUB_RTN_STCK_1 = 0x684f00
        PG_RAM_SUB_RTN_STCK_1_PG_RAM_SUB_RTN_STCK = 0x7ff
        PG_RAM_SUB_RTN_STCK_1_PG_RAM_SUB_RTN_STCK_OFFSET = 0
        PG_RAM_SUB_RTN_STCK_1_PG_RAM_SUB_RTN_STCK_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SHTC_DG_FF_1
        PG_SHTC_DG_FF_1 = 0x684f40
        PG_SHTC_DG_FF_1_PG_SHTC_DG_FF = 0xffffffff
        PG_SHTC_DG_FF_1_PG_SHTC_DG_FF_OFFSET = 0
        PG_SHTC_DG_FF_1_PG_SHTC_DG_FF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SHTC_DG_FF_MSB_1
        PG_SHTC_DG_FF_MSB_1 = 0x684f80
        PG_SHTC_DG_FF_MSB_1_PG_SHTC_DG_FF_MSB = 0xffff
        PG_SHTC_DG_FF_MSB_1_PG_SHTC_DG_FF_MSB_OFFSET = 0
        PG_SHTC_DG_FF_MSB_1_PG_SHTC_DG_FF_MSB_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_STOP_SF_1
        PG_STOP_SF_1 = 0x6183fc
        PG_STOP_SF_1_PG_STOP_SF = 0x1
        PG_STOP_SF_1_PG_STOP_SF_OFFSET = 0
        PG_STOP_SF_1_PG_STOP_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_PF_STRT_1
        PG_PF_STRT_1 = 0x61cc00
        PG_PF_STRT_1_PG_PF_STRT = 0x1
        PG_PF_STRT_1_PG_PF_STRT_OFFSET = 0
        PG_PF_STRT_1_PG_PF_STRT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_PF_END_1
        PG_PF_END_1 = 0x61cc04
        PG_PF_END_1_PG_PF_END = 0x1
        PG_PF_END_1_PG_PF_END_OFFSET = 0
        PG_PF_END_1_PG_PF_END_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_CLCT_1
        PG_SF_CLCT_1 = 0x61cc20
        PG_SF_CLCT_1_PG_SF_CLCT = 0x1f
        PG_SF_CLCT_1_PG_SF_CLCT_OFFSET = 0
        PG_SF_CLCT_1_PG_SF_CLCT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_END_1
        PG_SF_END_1 = 0x61cc24
        PG_SF_END_1_PG_SF_END = 0x1
        PG_SF_END_1_PG_SF_END_OFFSET = 0
        PG_SF_END_1_PG_SF_END_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_DEL_1
        PG_SF_DEL_1 = 0x61cc28
        PG_SF_DEL_1_PG_SF_DEL = 0x1f
        PG_SF_DEL_1_PG_SF_DEL_OFFSET = 0
        PG_SF_DEL_1_PG_SF_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_BACK_DEL_1
        PG_SF_BACK_DEL_1 = 0x61cc2c
        PG_SF_BACK_DEL_1_PG_SF_BACK_DEL = 0x1f
        PG_SF_BACK_DEL_1_PG_SF_BACK_DEL_OFFSET = 0
        PG_SF_BACK_DEL_1_PG_SF_BACK_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_IN_DEL_1
        PG_SF_IN_DEL_1 = 0x61cc30
        PG_SF_IN_DEL_1_PG_SF_IN_DEL = 0x1f
        PG_SF_IN_DEL_1_PG_SF_IN_DEL_OFFSET = 0
        PG_SF_IN_DEL_1_PG_SF_IN_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_BACK_OUT_DEL_1
        PG_SF_BACK_OUT_DEL_1 = 0x61cc34
        PG_SF_BACK_OUT_DEL_1_PG_SF_BACK_OUT_DEL = 0x1f
        PG_SF_BACK_OUT_DEL_1_PG_SF_BACK_OUT_DEL_OFFSET = 0
        PG_SF_BACK_OUT_DEL_1_PG_SF_BACK_OUT_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_OUT_REG_1
        PG_SF_OUT_REG_1 = 0x61cc38
        PG_SF_OUT_REG_1_PG_SF_OUT_REG = 0x1
        PG_SF_OUT_REG_1_PG_SF_OUT_REG_OFFSET = 0
        PG_SF_OUT_REG_1_PG_SF_OUT_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_IN_BACK_REG_1
        PG_SF_IN_BACK_REG_1 = 0x61cc3c
        PG_SF_IN_BACK_REG_1_PG_SF_IN_BACK_REG = 0x1
        PG_SF_IN_BACK_REG_1_PG_SF_IN_BACK_REG_OFFSET = 0
        PG_SF_IN_BACK_REG_1_PG_SF_IN_BACK_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_CLCT_1
        PG_ANC_BSY_CLCT_1 = 0x61cc40
        PG_ANC_BSY_CLCT_1_PG_ANC_BSY_CLCT = 0x1f
        PG_ANC_BSY_CLCT_1_PG_ANC_BSY_CLCT_OFFSET = 0
        PG_ANC_BSY_CLCT_1_PG_ANC_BSY_CLCT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_END_1
        PG_ANC_BSY_END_1 = 0x61cc44
        PG_ANC_BSY_END_1_PG_ANC_BSY_END = 0x1
        PG_ANC_BSY_END_1_PG_ANC_BSY_END_OFFSET = 0
        PG_ANC_BSY_END_1_PG_ANC_BSY_END_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_DEL_1
        PG_ANC_BSY_DEL_1 = 0x61cc48
        PG_ANC_BSY_DEL_1_PG_ANC_BSY_DEL = 0x1f
        PG_ANC_BSY_DEL_1_PG_ANC_BSY_DEL_OFFSET = 0
        PG_ANC_BSY_DEL_1_PG_ANC_BSY_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_BACK_DEL_1
        PG_ANC_BSY_BACK_DEL_1 = 0x61cc4c
        PG_ANC_BSY_BACK_DEL_1_PG_ANC_BSY_BACK_DEL = 0x1f
        PG_ANC_BSY_BACK_DEL_1_PG_ANC_BSY_BACK_DEL_OFFSET = 0
        PG_ANC_BSY_BACK_DEL_1_PG_ANC_BSY_BACK_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_IN_DEL_1
        PG_ANC_BSY_IN_DEL_1 = 0x61cc50
        PG_ANC_BSY_IN_DEL_1_PG_ANC_BSY_IN_DEL = 0x1f
        PG_ANC_BSY_IN_DEL_1_PG_ANC_BSY_IN_DEL_OFFSET = 0
        PG_ANC_BSY_IN_DEL_1_PG_ANC_BSY_IN_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_BACK_OUT_DEL_1
        PG_ANC_BSY_BACK_OUT_DEL_1 = 0x61cc54
        PG_ANC_BSY_BACK_OUT_DEL_1_PG_ANC_BSY_BACK_OUT_DEL = 0x1f
        PG_ANC_BSY_BACK_OUT_DEL_1_PG_ANC_BSY_BACK_OUT_DEL_OFFSET = 0
        PG_ANC_BSY_BACK_OUT_DEL_1_PG_ANC_BSY_BACK_OUT_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_OUT_REG_1
        PG_ANC_BSY_OUT_REG_1 = 0x61cc58
        PG_ANC_BSY_OUT_REG_1_PG_ANC_BSY_OUT_REG = 0x1
        PG_ANC_BSY_OUT_REG_1_PG_ANC_BSY_OUT_REG_OFFSET = 0
        PG_ANC_BSY_OUT_REG_1_PG_ANC_BSY_OUT_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_BSY_IN_BACK_REG_1
        PG_ANC_BSY_IN_BACK_REG_1 = 0x61cc5c
        PG_ANC_BSY_IN_BACK_REG_1_PG_ANC_BSY_IN_BACK_REG = 0x1
        PG_ANC_BSY_IN_BACK_REG_1_PG_ANC_BSY_IN_BACK_REG_OFFSET = 0
        PG_ANC_BSY_IN_BACK_REG_1_PG_ANC_BSY_IN_BACK_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_CLCT_1
        PG_DRAM_BSY_CLCT_1 = 0x61cc60
        PG_DRAM_BSY_CLCT_1_PG_DRAM_BSY_CLCT = 0x1f
        PG_DRAM_BSY_CLCT_1_PG_DRAM_BSY_CLCT_OFFSET = 0
        PG_DRAM_BSY_CLCT_1_PG_DRAM_BSY_CLCT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_END_1
        PG_DRAM_BSY_END_1 = 0x61cc64
        PG_DRAM_BSY_END_1_PG_DRAM_BSY_END = 0x1
        PG_DRAM_BSY_END_1_PG_DRAM_BSY_END_OFFSET = 0
        PG_DRAM_BSY_END_1_PG_DRAM_BSY_END_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_DEL_1
        PG_DRAM_BSY_DEL_1 = 0x61cc68
        PG_DRAM_BSY_DEL_1_PG_DRAM_BSY_DEL = 0x1f
        PG_DRAM_BSY_DEL_1_PG_DRAM_BSY_DEL_OFFSET = 0
        PG_DRAM_BSY_DEL_1_PG_DRAM_BSY_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_BACK_DEL_1
        PG_DRAM_BSY_BACK_DEL_1 = 0x61cc6c
        PG_DRAM_BSY_BACK_DEL_1_PG_DRAM_BSY_BACK_DEL = 0x1f
        PG_DRAM_BSY_BACK_DEL_1_PG_DRAM_BSY_BACK_DEL_OFFSET = 0
        PG_DRAM_BSY_BACK_DEL_1_PG_DRAM_BSY_BACK_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_IN_DEL_1
        PG_DRAM_BSY_IN_DEL_1 = 0x61cc70
        PG_DRAM_BSY_IN_DEL_1_PG_DRAM_BSY_IN_DEL = 0x1f
        PG_DRAM_BSY_IN_DEL_1_PG_DRAM_BSY_IN_DEL_OFFSET = 0
        PG_DRAM_BSY_IN_DEL_1_PG_DRAM_BSY_IN_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_BACK_OUT_DEL_1
        PG_DRAM_BSY_BACK_OUT_DEL_1 = 0x61cc74
        PG_DRAM_BSY_BACK_OUT_DEL_1_PG_DRAM_BSY_BACK_OUT_DEL = 0x1f
        PG_DRAM_BSY_BACK_OUT_DEL_1_PG_DRAM_BSY_BACK_OUT_DEL_OFFSET = 0
        PG_DRAM_BSY_BACK_OUT_DEL_1_PG_DRAM_BSY_BACK_OUT_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_OUT_REG_1
        PG_DRAM_BSY_OUT_REG_1 = 0x61cc78
        PG_DRAM_BSY_OUT_REG_1_PG_DRAM_BSY_OUT_REG = 0x1
        PG_DRAM_BSY_OUT_REG_1_PG_DRAM_BSY_OUT_REG_OFFSET = 0
        PG_DRAM_BSY_OUT_REG_1_PG_DRAM_BSY_OUT_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DRAM_BSY_IN_BACK_REG_1
        PG_DRAM_BSY_IN_BACK_REG_1 = 0x61cc7c
        PG_DRAM_BSY_IN_BACK_REG_1_PG_DRAM_BSY_IN_BACK_REG = 0x1
        PG_DRAM_BSY_IN_BACK_REG_1_PG_DRAM_BSY_IN_BACK_REG_OFFSET = 0
        PG_DRAM_BSY_IN_BACK_REG_1_PG_DRAM_BSY_IN_BACK_REG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_ES_EXT_1
        PG_IN_EM0_ES_EXT_1 = 0x685000
        PG_IN_EM0_ES_EXT_1_PG_IN_EM0_ES_EXT = 0x7ffff
        PG_IN_EM0_ES_EXT_1_PG_IN_EM0_ES_EXT_OFFSET = 0
        PG_IN_EM0_ES_EXT_1_PG_IN_EM0_ES_EXT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_1
        PG_IN_EM0_A_DAT_1 = 0x685004
        PG_IN_EM0_A_DAT_1_PG_IN_EM0_A_DAT = 0xffffffff
        PG_IN_EM0_A_DAT_1_PG_IN_EM0_A_DAT_OFFSET = 0
        PG_IN_EM0_A_DAT_1_PG_IN_EM0_A_DAT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_MS_1
        PG_IN_EM0_A_DAT_MS_1 = 0x685008
        PG_IN_EM0_A_DAT_MS_1_PG_IN_EM0_A_DAT_MS = 0xffff
        PG_IN_EM0_A_DAT_MS_1_PG_IN_EM0_A_DAT_MS_OFFSET = 0
        PG_IN_EM0_A_DAT_MS_1_PG_IN_EM0_A_DAT_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_1
        PG_IN_EM0_B_DAT_1 = 0x68500c
        PG_IN_EM0_B_DAT_1_PG_IN_EM0_B_DAT = 0xffffffff
        PG_IN_EM0_B_DAT_1_PG_IN_EM0_B_DAT_OFFSET = 0
        PG_IN_EM0_B_DAT_1_PG_IN_EM0_B_DAT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_MS_1
        PG_IN_EM0_B_DAT_MS_1 = 0x685010
        PG_IN_EM0_B_DAT_MS_1_PG_IN_EM0_B_DAT_MS = 0xffff
        PG_IN_EM0_B_DAT_MS_1_PG_IN_EM0_B_DAT_MS_OFFSET = 0
        PG_IN_EM0_B_DAT_MS_1_PG_IN_EM0_B_DAT_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_EN_1
        PG_IN_EM0_A_DAT_EN_1 = 0x685014
        PG_IN_EM0_A_DAT_EN_1_PG_IN_EM0_A_DAT_EN = 0x1
        PG_IN_EM0_A_DAT_EN_1_PG_IN_EM0_A_DAT_EN_OFFSET = 0
        PG_IN_EM0_A_DAT_EN_1_PG_IN_EM0_A_DAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_EN_1
        PG_IN_EM0_B_DAT_EN_1 = 0x685018
        PG_IN_EM0_B_DAT_EN_1_PG_IN_EM0_B_DAT_EN = 0x1
        PG_IN_EM0_B_DAT_EN_1_PG_IN_EM0_B_DAT_EN_OFFSET = 0
        PG_IN_EM0_B_DAT_EN_1_PG_IN_EM0_B_DAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM0_ECR_FLG_1
        PG_IN_EM0_ECR_FLG_1 = 0x68501c
        PG_IN_EM0_ECR_FLG_1_PG_IN_EM0_ECR_FLG = 0x1
        PG_IN_EM0_ECR_FLG_1_PG_IN_EM0_ECR_FLG_OFFSET = 0
        PG_IN_EM0_ECR_FLG_1_PG_IN_EM0_ECR_FLG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_1_SF_1
        PG_OUT_EM0_CH_1_SF_1 = 0x685020
        PG_OUT_EM0_CH_1_SF_1_PG_OUT_EM0_CH_1_SF = 0xffffffff
        PG_OUT_EM0_CH_1_SF_1_PG_OUT_EM0_CH_1_SF_OFFSET = 0
        PG_OUT_EM0_CH_1_SF_1_PG_OUT_EM0_CH_1_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_1_SF_MS_1
        PG_OUT_EM0_CH_1_SF_MS_1 = 0x685024
        PG_OUT_EM0_CH_1_SF_MS_1_PG_OUT_EM0_CH_1_SF_MS = 0xffff
        PG_OUT_EM0_CH_1_SF_MS_1_PG_OUT_EM0_CH_1_SF_MS_OFFSET = 0
        PG_OUT_EM0_CH_1_SF_MS_1_PG_OUT_EM0_CH_1_SF_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_2_SF_1
        PG_OUT_EM0_CH_2_SF_1 = 0x685028
        PG_OUT_EM0_CH_2_SF_1_PG_OUT_EM0_CH_2_SF = 0xffffffff
        PG_OUT_EM0_CH_2_SF_1_PG_OUT_EM0_CH_2_SF_OFFSET = 0
        PG_OUT_EM0_CH_2_SF_1_PG_OUT_EM0_CH_2_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_2_SF_MS_1
        PG_OUT_EM0_CH_2_SF_MS_1 = 0x68502c
        PG_OUT_EM0_CH_2_SF_MS_1_PG_OUT_EM0_CH_2_SF_MS = 0xffff
        PG_OUT_EM0_CH_2_SF_MS_1_PG_OUT_EM0_CH_2_SF_MS_OFFSET = 0
        PG_OUT_EM0_CH_2_SF_MS_1_PG_OUT_EM0_CH_2_SF_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_ADD_1
        PG_OUT_EM0_ADD_1 = 0x685030
        PG_OUT_EM0_ADD_1_PG_OUT_EM0_ADD = 0xffffffff
        PG_OUT_EM0_ADD_1_PG_OUT_EM0_ADD_OFFSET = 0
        PG_OUT_EM0_ADD_1_PG_OUT_EM0_ADD_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_ADD_ALT_1
        PG_OUT_EM0_ADD_ALT_1 = 0x685034
        PG_OUT_EM0_ADD_ALT_1_PG_OUT_EM0_ADD_ALT = 0xffffffff
        PG_OUT_EM0_ADD_ALT_1_PG_OUT_EM0_ADD_ALT_OFFSET = 0
        PG_OUT_EM0_ADD_ALT_1_PG_OUT_EM0_ADD_ALT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_MEM_SEL_1
        PG_OUT_EM_MEM_SEL_1 = 0x685038
        PG_OUT_EM_MEM_SEL_1_PG_OUT_EM_MEM_SEL = 0x7
        PG_OUT_EM_MEM_SEL_1_PG_OUT_EM_MEM_SEL_OFFSET = 0
        PG_OUT_EM_MEM_SEL_1_PG_OUT_EM_MEM_SEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_XFR_1
        PG_OUT_EM_XFR_1 = 0x68503c
        PG_OUT_EM_XFR_1_PG_OUT_EM_XFR = 0x1
        PG_OUT_EM_XFR_1_PG_OUT_EM_XFR_OFFSET = 0
        PG_OUT_EM_XFR_1_PG_OUT_EM_XFR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_ALT_XFR_1
        PG_OUT_EM_ALT_XFR_1 = 0x685040
        PG_OUT_EM_ALT_XFR_1_PG_OUT_EM_ALT_XFR = 0x1
        PG_OUT_EM_ALT_XFR_1_PG_OUT_EM_ALT_XFR_OFFSET = 0
        PG_OUT_EM_ALT_XFR_1_PG_OUT_EM_ALT_XFR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_XFR2_1
        PG_OUT_EM_XFR2_1 = 0x685044
        PG_OUT_EM_XFR2_1_PG_OUT_EM_XFR2 = 0x1
        PG_OUT_EM_XFR2_1_PG_OUT_EM_XFR2_OFFSET = 0
        PG_OUT_EM_XFR2_1_PG_OUT_EM_XFR2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_ALT_XFR2_1
        PG_OUT_EM_ALT_XFR2_1 = 0x685048
        PG_OUT_EM_ALT_XFR2_1_PG_OUT_EM_ALT_XFR2 = 0x1
        PG_OUT_EM_ALT_XFR2_1_PG_OUT_EM_ALT_XFR2_OFFSET = 0
        PG_OUT_EM_ALT_XFR2_1_PG_OUT_EM_ALT_XFR2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM_DRAM_STRT_1
        PG_OUT_EM_DRAM_STRT_1 = 0x68504c
        PG_OUT_EM_DRAM_STRT_1_PG_OUT_EM_DRAM_STRT = 0x1
        PG_OUT_EM_DRAM_STRT_1_PG_OUT_EM_DRAM_STRT_OFFSET = 0
        PG_OUT_EM_DRAM_STRT_1_PG_OUT_EM_DRAM_STRT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_BDIR_A_1
        PG_OUT_EM0_BDIR_A_1 = 0x685050
        PG_OUT_EM0_BDIR_A_1_PG_OUT_EM0_BDIR_A = 0x1
        PG_OUT_EM0_BDIR_A_1_PG_OUT_EM0_BDIR_A_OFFSET = 0
        PG_OUT_EM0_BDIR_A_1_PG_OUT_EM0_BDIR_A_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM0_BDIR_B_1
        PG_OUT_EM0_BDIR_B_1 = 0x685054
        PG_OUT_EM0_BDIR_B_1_PG_OUT_EM0_BDIR_B = 0x1
        PG_OUT_EM0_BDIR_B_1_PG_OUT_EM0_BDIR_B_OFFSET = 0
        PG_OUT_EM0_BDIR_B_1_PG_OUT_EM0_BDIR_B_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_ES_EXT_1
        PG_IN_EM1_ES_EXT_1 = 0x685058
        PG_IN_EM1_ES_EXT_1_PG_IN_EM1_ES_EXT = 0x7ffff
        PG_IN_EM1_ES_EXT_1_PG_IN_EM1_ES_EXT_OFFSET = 0
        PG_IN_EM1_ES_EXT_1_PG_IN_EM1_ES_EXT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_1
        PG_IN_EM1_C_DAT_1 = 0x68505c
        PG_IN_EM1_C_DAT_1_PG_IN_EM1_C_DAT = 0xffffffff
        PG_IN_EM1_C_DAT_1_PG_IN_EM1_C_DAT_OFFSET = 0
        PG_IN_EM1_C_DAT_1_PG_IN_EM1_C_DAT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_MS_1
        PG_IN_EM1_C_DAT_MS_1 = 0x685060
        PG_IN_EM1_C_DAT_MS_1_PG_IN_EM1_C_DAT_MS = 0xffff
        PG_IN_EM1_C_DAT_MS_1_PG_IN_EM1_C_DAT_MS_OFFSET = 0
        PG_IN_EM1_C_DAT_MS_1_PG_IN_EM1_C_DAT_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_1
        PG_IN_EM1_D_DAT_1 = 0x685064
        PG_IN_EM1_D_DAT_1_PG_IN_EM1_D_DAT = 0xffffffff
        PG_IN_EM1_D_DAT_1_PG_IN_EM1_D_DAT_OFFSET = 0
        PG_IN_EM1_D_DAT_1_PG_IN_EM1_D_DAT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_MS_1
        PG_IN_EM1_D_DAT_MS_1 = 0x685068
        PG_IN_EM1_D_DAT_MS_1_PG_IN_EM1_D_DAT_MS = 0xffff
        PG_IN_EM1_D_DAT_MS_1_PG_IN_EM1_D_DAT_MS_OFFSET = 0
        PG_IN_EM1_D_DAT_MS_1_PG_IN_EM1_D_DAT_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_EN_1
        PG_IN_EM1_C_DAT_EN_1 = 0x68506c
        PG_IN_EM1_C_DAT_EN_1_PG_IN_EM1_C_DAT_EN = 0x1
        PG_IN_EM1_C_DAT_EN_1_PG_IN_EM1_C_DAT_EN_OFFSET = 0
        PG_IN_EM1_C_DAT_EN_1_PG_IN_EM1_C_DAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_EN_1
        PG_IN_EM1_D_DAT_EN_1 = 0x685070
        PG_IN_EM1_D_DAT_EN_1_PG_IN_EM1_D_DAT_EN = 0x1
        PG_IN_EM1_D_DAT_EN_1_PG_IN_EM1_D_DAT_EN_OFFSET = 0
        PG_IN_EM1_D_DAT_EN_1_PG_IN_EM1_D_DAT_EN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_EM1_ECR_FLG_1
        PG_IN_EM1_ECR_FLG_1 = 0x685074
        PG_IN_EM1_ECR_FLG_1_PG_IN_EM1_ECR_FLG = 0x1
        PG_IN_EM1_ECR_FLG_1_PG_IN_EM1_ECR_FLG_OFFSET = 0
        PG_IN_EM1_ECR_FLG_1_PG_IN_EM1_ECR_FLG_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_1_SF_1
        PG_OUT_EM1_CH_1_SF_1 = 0x685078
        PG_OUT_EM1_CH_1_SF_1_PG_OUT_EM1_CH_1_SF = 0xffffffff
        PG_OUT_EM1_CH_1_SF_1_PG_OUT_EM1_CH_1_SF_OFFSET = 0
        PG_OUT_EM1_CH_1_SF_1_PG_OUT_EM1_CH_1_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_1_SF_MS_1
        PG_OUT_EM1_CH_1_SF_MS_1 = 0x68507c
        PG_OUT_EM1_CH_1_SF_MS_1_PG_OUT_EM1_CH_1_SF_MS = 0xffff
        PG_OUT_EM1_CH_1_SF_MS_1_PG_OUT_EM1_CH_1_SF_MS_OFFSET = 0
        PG_OUT_EM1_CH_1_SF_MS_1_PG_OUT_EM1_CH_1_SF_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_2_SF_1
        PG_OUT_EM1_CH_2_SF_1 = 0x685080
        PG_OUT_EM1_CH_2_SF_1_PG_OUT_EM1_CH_2_SF = 0xffffffff
        PG_OUT_EM1_CH_2_SF_1_PG_OUT_EM1_CH_2_SF_OFFSET = 0
        PG_OUT_EM1_CH_2_SF_1_PG_OUT_EM1_CH_2_SF_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_2_SF_MS_1
        PG_OUT_EM1_CH_2_SF_MS_1 = 0x685084
        PG_OUT_EM1_CH_2_SF_MS_1_PG_OUT_EM1_CH_2_SF_MS = 0xffff
        PG_OUT_EM1_CH_2_SF_MS_1_PG_OUT_EM1_CH_2_SF_MS_OFFSET = 0
        PG_OUT_EM1_CH_2_SF_MS_1_PG_OUT_EM1_CH_2_SF_MS_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_BDIR_C_1
        PG_OUT_EM1_BDIR_C_1 = 0x685088
        PG_OUT_EM1_BDIR_C_1_PG_OUT_EM1_BDIR_C = 0x1
        PG_OUT_EM1_BDIR_C_1_PG_OUT_EM1_BDIR_C_OFFSET = 0
        PG_OUT_EM1_BDIR_C_1_PG_OUT_EM1_BDIR_C_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_EM1_BDIR_D_1
        PG_OUT_EM1_BDIR_D_1 = 0x68508c
        PG_OUT_EM1_BDIR_D_1_PG_OUT_EM1_BDIR_D = 0x1
        PG_OUT_EM1_BDIR_D_1_PG_OUT_EM1_BDIR_D_OFFSET = 0
        PG_OUT_EM1_BDIR_D_1_PG_OUT_EM1_BDIR_D_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_TOP_OUT_1
        PG_DB_DRV_EM_TOP_OUT_1 = 0x685090
        PG_DB_DRV_EM_TOP_OUT_1_PG_DB_DRV_EM_TOP_OUT = 0x1
        PG_DB_DRV_EM_TOP_OUT_1_PG_DB_DRV_EM_TOP_OUT_OFFSET = 0
        PG_DB_DRV_EM_TOP_OUT_1_PG_DB_DRV_EM_TOP_OUT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_TOP_IN_1
        PG_DB_DRV_EM_TOP_IN_1 = 0x685094
        PG_DB_DRV_EM_TOP_IN_1_PG_DB_DRV_EM_TOP_IN = 0x1
        PG_DB_DRV_EM_TOP_IN_1_PG_DB_DRV_EM_TOP_IN_OFFSET = 0
        PG_DB_DRV_EM_TOP_IN_1_PG_DB_DRV_EM_TOP_IN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_BTM_OUT_1
        PG_DB_DRV_EM_BTM_OUT_1 = 0x685098
        PG_DB_DRV_EM_BTM_OUT_1_PG_DB_DRV_EM_BTM_OUT = 0x1
        PG_DB_DRV_EM_BTM_OUT_1_PG_DB_DRV_EM_BTM_OUT_OFFSET = 0
        PG_DB_DRV_EM_BTM_OUT_1_PG_DB_DRV_EM_BTM_OUT_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_BTM_IN_1
        PG_DB_DRV_EM_BTM_IN_1 = 0x68509c
        PG_DB_DRV_EM_BTM_IN_1_PG_DB_DRV_EM_BTM_IN = 0x1
        PG_DB_DRV_EM_BTM_IN_1_PG_DB_DRV_EM_BTM_IN_OFFSET = 0
        PG_DB_DRV_EM_BTM_IN_1_PG_DB_DRV_EM_BTM_IN_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_DRAM_BSY_1
        PG_IN_DRAM_BSY_1 = 0x6850a0
        PG_IN_DRAM_BSY_1_PG_IN_DRAM_BSY = 0x1
        PG_IN_DRAM_BSY_1_PG_IN_DRAM_BSY_OFFSET = 0
        PG_IN_DRAM_BSY_1_PG_IN_DRAM_BSY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_ANC_BSY_1
        PG_IN_ANC_BSY_1 = 0x6850a4
        PG_IN_ANC_BSY_1_PG_IN_ANC_BSY = 0x1
        PG_IN_ANC_BSY_1_PG_IN_ANC_BSY_OFFSET = 0
        PG_IN_ANC_BSY_1_PG_IN_ANC_BSY_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_IN_ANC_FAIL_1
        PG_IN_ANC_FAIL_1 = 0x6850a8
        PG_IN_ANC_FAIL_1_PG_IN_ANC_FAIL = 0x1
        PG_IN_ANC_FAIL_1_PG_IN_ANC_FAIL_OFFSET = 0
        PG_IN_ANC_FAIL_1_PG_IN_ANC_FAIL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV0_1
        PG_EM_PRT_PSV0_1 = 0x61cc80
        PG_EM_PRT_PSV0_1_PG_EM_PRT_PSV0 = 0xf
        PG_EM_PRT_PSV0_1_PG_EM_PRT_PSV0_OFFSET = 0
        PG_EM_PRT_PSV0_1_PG_EM_PRT_PSV0_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV1_1
        PG_EM_PRT_PSV1_1 = 0x61cc84
        PG_EM_PRT_PSV1_1_PG_EM_PRT_PSV1 = 0xf
        PG_EM_PRT_PSV1_1_PG_EM_PRT_PSV1_OFFSET = 0
        PG_EM_PRT_PSV1_1_PG_EM_PRT_PSV1_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV2_1
        PG_EM_PRT_PSV2_1 = 0x61cc88
        PG_EM_PRT_PSV2_1_PG_EM_PRT_PSV2 = 0xf
        PG_EM_PRT_PSV2_1_PG_EM_PRT_PSV2_OFFSET = 0
        PG_EM_PRT_PSV2_1_PG_EM_PRT_PSV2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV3_1
        PG_EM_PRT_PSV3_1 = 0x61cc8c
        PG_EM_PRT_PSV3_1_PG_EM_PRT_PSV3 = 0xf
        PG_EM_PRT_PSV3_1_PG_EM_PRT_PSV3_OFFSET = 0
        PG_EM_PRT_PSV3_1_PG_EM_PRT_PSV3_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_OUT_FLG_DEL_1
        PG_OUT_FLG_DEL_1 = 0x61cc90
        PG_OUT_FLG_DEL_1_PG_OUT_FLG_DEL = 0xf
        PG_OUT_FLG_DEL_1_PG_OUT_FLG_DEL_OFFSET = 0
        PG_OUT_FLG_DEL_1_PG_OUT_FLG_DEL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_ACML_RAM_ADDR_1
        PG_ANC_ACML_RAM_ADDR_1 = 0x61cc94
        PG_ANC_ACML_RAM_ADDR_1_PG_ANC_ACML_RAM_ADDR = 0x3ff
        PG_ANC_ACML_RAM_ADDR_1_PG_ANC_ACML_RAM_ADDR_OFFSET = 0
        PG_ANC_ACML_RAM_ADDR_1_PG_ANC_ACML_RAM_ADDR_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_ANC_ACML_OVFL_1
        PG_ANC_ACML_OVFL_1 = 0x61cc98
        PG_ANC_ACML_OVFL_1_PG_ANC_ACML_OVFL = 0x1
        PG_ANC_ACML_OVFL_1_PG_ANC_ACML_OVFL_OFFSET = 0
        PG_ANC_ACML_OVFL_1_PG_ANC_ACML_OVFL_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_DEL_2_1
        PG_SF_DEL_2_1 = 0x61cc9c
        PG_SF_DEL_2_1_PG_SF_DEL_2 = 0x1
        PG_SF_DEL_2_1_PG_SF_DEL_2_OFFSET = 0
        PG_SF_DEL_2_1_PG_SF_DEL_2_RESET = 0x0
        # Definitions for OMNIL_OMNIL::PG_SF_BACK_DEL_2_1
        PG_SF_BACK_DEL_2_1 = 0x61cca0
        PG_SF_BACK_DEL_2_1_PG_SF_BACK_DEL_2 = 0x1
        PG_SF_BACK_DEL_2_1_PG_SF_BACK_DEL_2_OFFSET = 0
        PG_SF_BACK_DEL_2_1_PG_SF_BACK_DEL_2_RESET = 0x0
 
        #class DPIN96_OMNI : #OMNIH
        # Definitions for OMNIH_OMNIH::TG_DBG_LO_CMPR_0
        TG_DBG_LO_CMPR_0 = 0x31c000
        TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_MX = 0x7
        TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_MX_OFFSET = 0
        TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_MX_RESET = 0x0
        TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_EN = 0x8
        TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_EN_OFFSET = 3
        TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_EN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_DBG_HI_CMPR_0
        TG_DBG_HI_CMPR_0 = 0x31c004
        TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_MX = 0x7
        TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_MX_OFFSET = 0
        TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_MX_RESET = 0x0
        TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_EN = 0x8
        TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_EN_OFFSET = 3
        TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_EN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_DBG_SS_DATA_MX_0
        TG_DBG_SS_DATA_MX_0 = 0x31c018
        TG_DBG_SS_DATA_MX_0_TG_DBG_SS_DATA_MX = 0x3ffffff
        TG_DBG_SS_DATA_MX_0_TG_DBG_SS_DATA_MX_OFFSET = 0
        TG_DBG_SS_DATA_MX_0_TG_DBG_SS_DATA_MX_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_DBG_SS_DATA_RDBK_0
        TG_DBG_SS_DATA_RDBK_0 = 0x31c01c
        TG_DBG_SS_DATA_RDBK_0_TG_DBG_SS_DATA_RDBK = 0x1fff
        TG_DBG_SS_DATA_RDBK_0_TG_DBG_SS_DATA_RDBK_OFFSET = 0
        TG_DBG_SS_DATA_RDBK_0_TG_DBG_SS_DATA_RDBK_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_HST_MOD_0
        TG_HST_MOD_0 = 0x30141c
        TG_HST_MOD_0_TG_A_HST_MOD = 0x1
        TG_HST_MOD_0_TG_A_HST_MOD_OFFSET = 0
        TG_HST_MOD_0_TG_A_HST_MOD_RESET = 0x0
        TG_HST_MOD_0_TG_B_HST_MOD = 0x2
        TG_HST_MOD_0_TG_B_HST_MOD_OFFSET = 1
        TG_HST_MOD_0_TG_B_HST_MOD_RESET = 0x0
        TG_HST_MOD_0_TG_C_HST_MOD = 0x4
        TG_HST_MOD_0_TG_C_HST_MOD_OFFSET = 2
        TG_HST_MOD_0_TG_C_HST_MOD_RESET = 0x0
        TG_HST_MOD_0_TG_D_HST_MOD = 0x8
        TG_HST_MOD_0_TG_D_HST_MOD_OFFSET = 3
        TG_HST_MOD_0_TG_D_HST_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_DRV_CAL_0
        TG_A_DRV_CAL_0 = 0x300000
        TG_A_DRV_CAL_0_TG_A_DRV_CAL = 0xff
        TG_A_DRV_CAL_0_TG_A_DRV_CAL_OFFSET = 0
        TG_A_DRV_CAL_0_TG_A_DRV_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_EXP_CAL_0
        TG_A_EXP_CAL_0 = 0x300004
        TG_A_EXP_CAL_0_TG_A_EXP_CAL = 0xff
        TG_A_EXP_CAL_0_TG_A_EXP_CAL_OFFSET = 0
        TG_A_EXP_CAL_0_TG_A_EXP_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_DRV_CAL_0
        TG_B_DRV_CAL_0 = 0x300008
        TG_B_DRV_CAL_0_TG_B_DRV_CAL = 0xff
        TG_B_DRV_CAL_0_TG_B_DRV_CAL_OFFSET = 0
        TG_B_DRV_CAL_0_TG_B_DRV_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_EXP_CAL_0
        TG_B_EXP_CAL_0 = 0x30000c
        TG_B_EXP_CAL_0_TG_B_EXP_CAL = 0xff
        TG_B_EXP_CAL_0_TG_B_EXP_CAL_OFFSET = 0
        TG_B_EXP_CAL_0_TG_B_EXP_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_DRV_CAL_0
        TG_C_DRV_CAL_0 = 0x300010
        TG_C_DRV_CAL_0_TG_C_DRV_CAL = 0xff
        TG_C_DRV_CAL_0_TG_C_DRV_CAL_OFFSET = 0
        TG_C_DRV_CAL_0_TG_C_DRV_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_EXP_CAL_0
        TG_C_EXP_CAL_0 = 0x300014
        TG_C_EXP_CAL_0_TG_C_EXP_CAL = 0xff
        TG_C_EXP_CAL_0_TG_C_EXP_CAL_OFFSET = 0
        TG_C_EXP_CAL_0_TG_C_EXP_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_DRV_CAL_0
        TG_D_DRV_CAL_0 = 0x300018
        TG_D_DRV_CAL_0_TG_D_DRV_CAL = 0xff
        TG_D_DRV_CAL_0_TG_D_DRV_CAL_OFFSET = 0
        TG_D_DRV_CAL_0_TG_D_DRV_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_EXP_CAL_0
        TG_D_EXP_CAL_0 = 0x30001c
        TG_D_EXP_CAL_0_TG_D_EXP_CAL = 0xff
        TG_D_EXP_CAL_0_TG_D_EXP_CAL_OFFSET = 0
        TG_D_EXP_CAL_0_TG_D_EXP_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE0_0
        TG_SPARE0_0 = 0x300020
        TG_SPARE0_0_TG_SPARE0 = 0xff
        TG_SPARE0_0_TG_SPARE0_OFFSET = 0
        TG_SPARE0_0_TG_SPARE0_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE1_0
        TG_SPARE1_0 = 0x300024
        TG_SPARE1_0_TG_SPARE1 = 0xff
        TG_SPARE1_0_TG_SPARE1_OFFSET = 0
        TG_SPARE1_0_TG_SPARE1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE2_0
        TG_SPARE2_0 = 0x300028
        TG_SPARE2_0_TG_SPARE2 = 0xff
        TG_SPARE2_0_TG_SPARE2_OFFSET = 0
        TG_SPARE2_0_TG_SPARE2_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE3_0
        TG_SPARE3_0 = 0x30002c
        TG_SPARE3_0_TG_SPARE3 = 0xff
        TG_SPARE3_0_TG_SPARE3_OFFSET = 0
        TG_SPARE3_0_TG_SPARE3_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE4_0
        TG_SPARE4_0 = 0x300030
        TG_SPARE4_0_TG_SPARE4 = 0xff
        TG_SPARE4_0_TG_SPARE4_OFFSET = 0
        TG_SPARE4_0_TG_SPARE4_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE5_0
        TG_SPARE5_0 = 0x300034
        TG_SPARE5_0_TG_SPARE5 = 0xff
        TG_SPARE5_0_TG_SPARE5_OFFSET = 0
        TG_SPARE5_0_TG_SPARE5_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE6_0
        TG_SPARE6_0 = 0x300038
        TG_SPARE6_0_TG_SPARE6 = 0xff
        TG_SPARE6_0_TG_SPARE6_OFFSET = 0
        TG_SPARE6_0_TG_SPARE6_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE7_0
        TG_SPARE7_0 = 0x30003c
        TG_SPARE7_0_TG_SPARE7 = 0xff
        TG_SPARE7_0_TG_SPARE7_OFFSET = 0
        TG_SPARE7_0_TG_SPARE7_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_DRV_DD_0
        TG_FMT_DRV_DD_0 = 0x300048
        TG_FMT_DRV_DD_0_TG_FMT_DRV_DD = 0x1
        TG_FMT_DRV_DD_0_TG_FMT_DRV_DD_OFFSET = 0
        TG_FMT_DRV_DD_0_TG_FMT_DRV_DD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_DRV_HIZ_0
        TG_FMT_DRV_HIZ_0 = 0x30004c
        TG_FMT_DRV_HIZ_0_TG_FMT_DRV_HIZ = 0x1
        TG_FMT_DRV_HIZ_0_TG_FMT_DRV_HIZ_OFFSET = 0
        TG_FMT_DRV_HIZ_0_TG_FMT_DRV_HIZ_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_DRV_MISC_0
        TG_FMT_DRV_MISC_0 = 0x300050
        TG_FMT_DRV_MISC_0_TG_FMT_DRV_MISC = 0x1
        TG_FMT_DRV_MISC_0_TG_FMT_DRV_MISC_OFFSET = 0
        TG_FMT_DRV_MISC_0_TG_FMT_DRV_MISC_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_EXP_HIZ_0
        TG_FMT_EXP_HIZ_0 = 0x300054
        TG_FMT_EXP_HIZ_0_TG_FMT_EXP_HIZ = 0x1
        TG_FMT_EXP_HIZ_0_TG_FMT_EXP_HIZ_OFFSET = 0
        TG_FMT_EXP_HIZ_0_TG_FMT_EXP_HIZ_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_EXP_WIND_0
        TG_FMT_EXP_WIND_0 = 0x300058
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_HI_COMP = 0x3
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_HI_COMP_OFFSET = 0
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_HI_COMP_RESET = 0x0
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_LO_COMP = 0xc
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_LO_COMP_OFFSET = 2
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_LO_COMP_RESET = 0x0
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_OPEN = 0x10
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_OPEN_OFFSET = 4
        TG_FMT_EXP_WIND_0_TG_FMT_WIND_OPEN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_RST_EN_0
        TG_FMT_RST_EN_0 = 0x30005c
        TG_FMT_RST_EN_0_TG_FMT_RST_DD = 0x1
        TG_FMT_RST_EN_0_TG_FMT_RST_DD_OFFSET = 0
        TG_FMT_RST_EN_0_TG_FMT_RST_DD_RESET = 0x0
        TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_DRV = 0x2
        TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_DRV_OFFSET = 1
        TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_DRV_RESET = 0x0
        TG_FMT_RST_EN_0_TG_FMT_RST_MISC = 0x4
        TG_FMT_RST_EN_0_TG_FMT_RST_MISC_OFFSET = 2
        TG_FMT_RST_EN_0_TG_FMT_RST_MISC_RESET = 0x0
        TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_EXP = 0x8
        TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_EXP_OFFSET = 3
        TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_EXP_RESET = 0x0
        TG_FMT_RST_EN_0_TG_FMT_RST_WIND = 0x10
        TG_FMT_RST_EN_0_TG_FMT_RST_WIND_OFFSET = 4
        TG_FMT_RST_EN_0_TG_FMT_RST_WIND_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_HIZ_MOD_0
        TG_FMT_HIZ_MOD_0 = 0x300060
        TG_FMT_HIZ_MOD_0_TG_FMT_HIZ_MOD = 0x1
        TG_FMT_HIZ_MOD_0_TG_FMT_HIZ_MOD_OFFSET = 0
        TG_FMT_HIZ_MOD_0_TG_FMT_HIZ_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FP_STB_RD_0
        TG_A_FP_STB_RD_0 = 0x300064
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_DAT = 0x1
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_DAT_OFFSET = 0
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_DAT_RESET = 0x0
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_DAT = 0x2
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_DAT_OFFSET = 1
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_DAT_RESET = 0x0
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_EXP = 0x4
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_EXP_OFFSET = 2
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_EXP_RESET = 0x0
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_EXP = 0x8
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_EXP_OFFSET = 3
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_EXP_RESET = 0x0
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_GLIT = 0x10
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_GLIT_OFFSET = 4
        TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_GLIT_RESET = 0x0
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_GLIT = 0x20
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_GLIT_OFFSET = 5
        TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_GLIT_RESET = 0x0
        TG_A_FP_STB_RD_0_TG_A_FP_IGNF = 0x40
        TG_A_FP_STB_RD_0_TG_A_FP_IGNF_OFFSET = 6
        TG_A_FP_STB_RD_0_TG_A_FP_IGNF_RESET = 0x0
        TG_A_FP_STB_RD_0_TG_A_FP_FRC_FAIL = 0x80
        TG_A_FP_STB_RD_0_TG_A_FP_FRC_FAIL_OFFSET = 7
        TG_A_FP_STB_RD_0_TG_A_FP_FRC_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FP_STB_RD_0
        TG_B_FP_STB_RD_0 = 0x300068
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_DAT = 0x1
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_DAT_OFFSET = 0
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_DAT_RESET = 0x0
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_DAT = 0x2
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_DAT_OFFSET = 1
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_DAT_RESET = 0x0
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_EXP = 0x4
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_EXP_OFFSET = 2
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_EXP_RESET = 0x0
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_EXP = 0x8
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_EXP_OFFSET = 3
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_EXP_RESET = 0x0
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_GLIT = 0x10
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_GLIT_OFFSET = 4
        TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_GLIT_RESET = 0x0
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_GLIT = 0x20
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_GLIT_OFFSET = 5
        TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_GLIT_RESET = 0x0
        TG_B_FP_STB_RD_0_TG_B_FP_IGNF = 0x40
        TG_B_FP_STB_RD_0_TG_B_FP_IGNF_OFFSET = 6
        TG_B_FP_STB_RD_0_TG_B_FP_IGNF_RESET = 0x0
        TG_B_FP_STB_RD_0_TG_B_FP_FRC_FAIL = 0x80
        TG_B_FP_STB_RD_0_TG_B_FP_FRC_FAIL_OFFSET = 7
        TG_B_FP_STB_RD_0_TG_B_FP_FRC_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FP_STB_RD_0
        TG_C_FP_STB_RD_0 = 0x30006c
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_DAT = 0x1
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_DAT_OFFSET = 0
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_DAT_RESET = 0x0
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_DAT = 0x2
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_DAT_OFFSET = 1
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_DAT_RESET = 0x0
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_EXP = 0x4
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_EXP_OFFSET = 2
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_EXP_RESET = 0x0
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_EXP = 0x8
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_EXP_OFFSET = 3
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_EXP_RESET = 0x0
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_GLIT = 0x10
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_GLIT_OFFSET = 4
        TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_GLIT_RESET = 0x0
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_GLIT = 0x20
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_GLIT_OFFSET = 5
        TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_GLIT_RESET = 0x0
        TG_C_FP_STB_RD_0_TG_C_FP_IGNF = 0x40
        TG_C_FP_STB_RD_0_TG_C_FP_IGNF_OFFSET = 6
        TG_C_FP_STB_RD_0_TG_C_FP_IGNF_RESET = 0x0
        TG_C_FP_STB_RD_0_TG_C_FP_FRC_FAIL = 0x80
        TG_C_FP_STB_RD_0_TG_C_FP_FRC_FAIL_OFFSET = 7
        TG_C_FP_STB_RD_0_TG_C_FP_FRC_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FP_STB_RD_0
        TG_D_FP_STB_RD_0 = 0x300070
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_DAT = 0x1
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_DAT_OFFSET = 0
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_DAT_RESET = 0x0
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_DAT = 0x2
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_DAT_OFFSET = 1
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_DAT_RESET = 0x0
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_EXP = 0x4
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_EXP_OFFSET = 2
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_EXP_RESET = 0x0
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_EXP = 0x8
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_EXP_OFFSET = 3
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_EXP_RESET = 0x0
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_GLIT = 0x10
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_GLIT_OFFSET = 4
        TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_GLIT_RESET = 0x0
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_GLIT = 0x20
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_GLIT_OFFSET = 5
        TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_GLIT_RESET = 0x0
        TG_D_FP_STB_RD_0_TG_D_FP_IGNF = 0x40
        TG_D_FP_STB_RD_0_TG_D_FP_IGNF_OFFSET = 6
        TG_D_FP_STB_RD_0_TG_D_FP_IGNF_RESET = 0x0
        TG_D_FP_STB_RD_0_TG_D_FP_FRC_FAIL = 0x80
        TG_D_FP_STB_RD_0_TG_D_FP_FRC_FAIL_OFFSET = 7
        TG_D_FP_STB_RD_0_TG_D_FP_FRC_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_HST_ADD_0
        TG_HST_ADD_0 = 0x300074
        TG_HST_ADD_0_TG_HST_ADD = 0x3f
        TG_HST_ADD_0_TG_HST_ADD_OFFSET = 0
        TG_HST_ADD_0_TG_HST_ADD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FP_FC_A_0
        TG_FP_FC_A_0 = 0x30007c
        TG_FP_FC_A_0_TG_FC_A = 0xffff
        TG_FP_FC_A_0_TG_FC_A_OFFSET = 0
        TG_FP_FC_A_0_TG_FC_A_RESET = 0x0
        TG_FP_FC_A_0_TG_FC_A_OVER = 0x10000
        TG_FP_FC_A_0_TG_FC_A_OVER_OFFSET = 16
        TG_FP_FC_A_0_TG_FC_A_OVER_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FP_FC_B_0
        TG_FP_FC_B_0 = 0x300080
        TG_FP_FC_B_0_TG_FC_B = 0xffff
        TG_FP_FC_B_0_TG_FC_B_OFFSET = 0
        TG_FP_FC_B_0_TG_FC_B_RESET = 0x0
        TG_FP_FC_B_0_TG_FC_B_OVER = 0x10000
        TG_FP_FC_B_0_TG_FC_B_OVER_OFFSET = 16
        TG_FP_FC_B_0_TG_FC_B_OVER_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FP_LF_SHFT_0
        TG_FP_LF_SHFT_0 = 0x300098
        TG_FP_LF_SHFT_0_TG_FP_LF_SHFT = 0xffff
        TG_FP_LF_SHFT_0_TG_FP_LF_SHFT_OFFSET = 0
        TG_FP_LF_SHFT_0_TG_FP_LF_SHFT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FP_ACCU_FAIL_0
        TG_FP_ACCU_FAIL_0 = 0x300084
        TG_FP_ACCU_FAIL_0_TG_FP_ACCU_FAIL = 0x1
        TG_FP_ACCU_FAIL_0_TG_FP_ACCU_FAIL_OFFSET = 0
        TG_FP_ACCU_FAIL_0_TG_FP_ACCU_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_M_0
        TG_IN_MX_DAT_M_0 = 0x300088
        TG_IN_MX_DAT_M_0_TG_IN_MX_DAT_M = 0x3f
        TG_IN_MX_DAT_M_0_TG_IN_MX_DAT_M_OFFSET = 0
        TG_IN_MX_DAT_M_0_TG_IN_MX_DAT_M_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_N_0
        TG_IN_MX_DAT_N_0 = 0x30008c
        TG_IN_MX_DAT_N_0_TG_IN_MX_DAT_N = 0x3f
        TG_IN_MX_DAT_N_0_TG_IN_MX_DAT_N_OFFSET = 0
        TG_IN_MX_DAT_N_0_TG_IN_MX_DAT_N_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_O_0
        TG_IN_MX_DAT_O_0 = 0x300090
        TG_IN_MX_DAT_O_0_TG_IN_MX_DAT_O = 0x3f
        TG_IN_MX_DAT_O_0_TG_IN_MX_DAT_O_OFFSET = 0
        TG_IN_MX_DAT_O_0_TG_IN_MX_DAT_O_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_P_0
        TG_IN_MX_DAT_P_0 = 0x300094
        TG_IN_MX_DAT_P_0_TG_IN_MX_DAT_P = 0x3f
        TG_IN_MX_DAT_P_0_TG_IN_MX_DAT_P_OFFSET = 0
        TG_IN_MX_DAT_P_0_TG_IN_MX_DAT_P_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_DRV_VRN_CFG_0
        TG_A_DRV_VRN_CFG_0 = 0x3000c0
        TG_A_DRV_VRN_CFG_0_TG_A_DRV_VRN_CFG = 0x1
        TG_A_DRV_VRN_CFG_0_TG_A_DRV_VRN_CFG_OFFSET = 0
        TG_A_DRV_VRN_CFG_0_TG_A_DRV_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_EXP_VRN_CFG_0
        TG_A_EXP_VRN_CFG_0 = 0x3000c4
        TG_A_EXP_VRN_CFG_0_TG_A_EXP_VRN_CFG = 0x1
        TG_A_EXP_VRN_CFG_0_TG_A_EXP_VRN_CFG_OFFSET = 0
        TG_A_EXP_VRN_CFG_0_TG_A_EXP_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_DRV_VRN_CFG_0
        TG_B_DRV_VRN_CFG_0 = 0x3000c8
        TG_B_DRV_VRN_CFG_0_TG_B_DRV_VRN_CFG = 0x1
        TG_B_DRV_VRN_CFG_0_TG_B_DRV_VRN_CFG_OFFSET = 0
        TG_B_DRV_VRN_CFG_0_TG_B_DRV_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_EXP_VRN_CFG_0
        TG_B_EXP_VRN_CFG_0 = 0x3000cc
        TG_B_EXP_VRN_CFG_0_TG_B_EXP_VRN_CFG = 0x1
        TG_B_EXP_VRN_CFG_0_TG_B_EXP_VRN_CFG_OFFSET = 0
        TG_B_EXP_VRN_CFG_0_TG_B_EXP_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_DRV_VRN_CFG_0
        TG_C_DRV_VRN_CFG_0 = 0x3000d0
        TG_C_DRV_VRN_CFG_0_TG_C_DRV_VRN_CFG = 0x1
        TG_C_DRV_VRN_CFG_0_TG_C_DRV_VRN_CFG_OFFSET = 0
        TG_C_DRV_VRN_CFG_0_TG_C_DRV_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_EXP_VRN_CFG_0
        TG_C_EXP_VRN_CFG_0 = 0x3000d4
        TG_C_EXP_VRN_CFG_0_TG_C_EXP_VRN_CFG = 0x1
        TG_C_EXP_VRN_CFG_0_TG_C_EXP_VRN_CFG_OFFSET = 0
        TG_C_EXP_VRN_CFG_0_TG_C_EXP_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_DRV_VRN_CFG_0
        TG_D_DRV_VRN_CFG_0 = 0x3000d8
        TG_D_DRV_VRN_CFG_0_TG_D_DRV_VRN_CFG = 0x1
        TG_D_DRV_VRN_CFG_0_TG_D_DRV_VRN_CFG_OFFSET = 0
        TG_D_DRV_VRN_CFG_0_TG_D_DRV_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_EXP_VRN_CFG_0
        TG_D_EXP_VRN_CFG_0 = 0x3000dc
        TG_D_EXP_VRN_CFG_0_TG_D_EXP_VRN_CFG = 0x1
        TG_D_EXP_VRN_CFG_0_TG_D_EXP_VRN_CFG_OFFSET = 0
        TG_D_EXP_VRN_CFG_0_TG_D_EXP_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_MOD_0
        TG_CAL_MOD_0 = 0x300100
        TG_CAL_MOD_0_TG_EXP_4_DRV = 0xf
        TG_CAL_MOD_0_TG_EXP_4_DRV_OFFSET = 0
        TG_CAL_MOD_0_TG_EXP_4_DRV_RESET = 0x0
        TG_CAL_MOD_0_TG_DRV_4_EXP = 0xf0
        TG_CAL_MOD_0_TG_DRV_4_EXP_OFFSET = 4
        TG_CAL_MOD_0_TG_DRV_4_EXP_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_VRN_SDB_MOD_0
        TG_VRN_SDB_MOD_0 = 0x31c020
        TG_VRN_SDB_MOD_0_TG_VRN_SDB_MOD = 0x1
        TG_VRN_SDB_MOD_0_TG_VRN_SDB_MOD_OFFSET = 0
        TG_VRN_SDB_MOD_0_TG_VRN_SDB_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE8_0
        TG_SPARE8_0 = 0x300104
        TG_SPARE8_0_TG_SPARE8 = 0xff
        TG_SPARE8_0_TG_SPARE8_OFFSET = 0
        TG_SPARE8_0_TG_SPARE8_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE9_0
        TG_SPARE9_0 = 0x300108
        TG_SPARE9_0_TG_SPARE9 = 0xff
        TG_SPARE9_0_TG_SPARE9_OFFSET = 0
        TG_SPARE9_0_TG_SPARE9_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_DBG_SW_MX_0
        TG_DBG_SW_MX_0 = 0x300118
        TG_DBG_SW_MX_0_TG_DBG_SW_MX = 0x3
        TG_DBG_SW_MX_0_TG_DBG_SW_MX_OFFSET = 0
        TG_DBG_SW_MX_0_TG_DBG_SW_MX_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_ADD_M_0
        TG_IN_MX_ADD_M_0 = 0x30051c
        TG_IN_MX_ADD_M_0_TG_IN_MX_ADD_M = 0x7f
        TG_IN_MX_ADD_M_0_TG_IN_MX_ADD_M_OFFSET = 0
        TG_IN_MX_ADD_M_0_TG_IN_MX_ADD_M_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_ADD_N_0
        TG_IN_MX_ADD_N_0 = 0x300520
        TG_IN_MX_ADD_N_0_TG_IN_MX_ADD_N = 0x7f
        TG_IN_MX_ADD_N_0_TG_IN_MX_ADD_N_OFFSET = 0
        TG_IN_MX_ADD_N_0_TG_IN_MX_ADD_N_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_EDGES_DIS_0
        TG_EDGES_DIS_0 = 0x300524
        TG_EDGES_DIS_0_TG_EDGES_DIS = 0x1
        TG_EDGES_DIS_0_TG_EDGES_DIS_OFFSET = 0
        TG_EDGES_DIS_0_TG_EDGES_DIS_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_TS_RAM_A_0
        TG_TS_RAM_A_0 = 0x30e000
        TG_TS_RAM_A_0_TG_TS_RAM_A = 0xffffff
        TG_TS_RAM_A_0_TG_TS_RAM_A_OFFSET = 0
        TG_TS_RAM_A_0_TG_TS_RAM_A_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_TS_RAM_B_0
        TG_TS_RAM_B_0 = 0x30e400
        TG_TS_RAM_B_0_TG_TS_RAM_B = 0xffffff
        TG_TS_RAM_B_0_TG_TS_RAM_B_OFFSET = 0
        TG_TS_RAM_B_0_TG_TS_RAM_B_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_TS_RAM_C_0
        TG_TS_RAM_C_0 = 0x30e800
        TG_TS_RAM_C_0_TG_TS_RAM_C = 0xffffff
        TG_TS_RAM_C_0_TG_TS_RAM_C_OFFSET = 0
        TG_TS_RAM_C_0_TG_TS_RAM_C_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_TS_RAM_D_0
        TG_TS_RAM_D_0 = 0x30ec00
        TG_TS_RAM_D_0_TG_TS_RAM_D = 0xffffff
        TG_TS_RAM_D_0_TG_TS_RAM_D_OFFSET = 0
        TG_TS_RAM_D_0_TG_TS_RAM_D_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_0
        TG_FS_RAM_0 = 0x318000
        TG_FS_RAM_0_TG_FS_MAIN_A = 0xff
        TG_FS_RAM_0_TG_FS_MAIN_A_OFFSET = 0
        TG_FS_RAM_0_TG_FS_MAIN_A_RESET = 0x0
        TG_FS_RAM_0_TG_FS_MAIN_B = 0xff00
        TG_FS_RAM_0_TG_FS_MAIN_B_OFFSET = 8
        TG_FS_RAM_0_TG_FS_MAIN_B_RESET = 0x0
        TG_FS_RAM_0_TG_FS_MAIN_C = 0xff0000
        TG_FS_RAM_0_TG_FS_MAIN_C_OFFSET = 16
        TG_FS_RAM_0_TG_FS_MAIN_C_RESET = 0x0
        TG_FS_RAM_0_TG_FS_MAIN_D = 0xff000000
        TG_FS_RAM_0_TG_FS_MAIN_D_OFFSET = 24
        TG_FS_RAM_0_TG_FS_MAIN_D_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_A_0
        TG_FS_RAM_A_0 = 0x30f000
        TG_FS_RAM_A_0_TG_FMT_A = 0x3f
        TG_FS_RAM_A_0_TG_FMT_A_OFFSET = 0
        TG_FS_RAM_A_0_TG_FMT_A_RESET = 0x0
        TG_FS_RAM_A_0_TG_DIS_A = 0x40
        TG_FS_RAM_A_0_TG_DIS_A_OFFSET = 6
        TG_FS_RAM_A_0_TG_DIS_A_RESET = 0x0
        TG_FS_RAM_A_0_TG_STB_A = 0x80
        TG_FS_RAM_A_0_TG_STB_A_OFFSET = 7
        TG_FS_RAM_A_0_TG_STB_A_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_B_0
        TG_FS_RAM_B_0 = 0x30f400
        TG_FS_RAM_B_0_TG_FMT_B = 0x3f
        TG_FS_RAM_B_0_TG_FMT_B_OFFSET = 0
        TG_FS_RAM_B_0_TG_FMT_B_RESET = 0x0
        TG_FS_RAM_B_0_TG_DIS_B = 0x40
        TG_FS_RAM_B_0_TG_DIS_B_OFFSET = 6
        TG_FS_RAM_B_0_TG_DIS_B_RESET = 0x0
        TG_FS_RAM_B_0_TG_STB_B = 0x80
        TG_FS_RAM_B_0_TG_STB_B_OFFSET = 7
        TG_FS_RAM_B_0_TG_STB_B_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_C_0
        TG_FS_RAM_C_0 = 0x30f800
        TG_FS_RAM_C_0_TG_FMT_C = 0x3f
        TG_FS_RAM_C_0_TG_FMT_C_OFFSET = 0
        TG_FS_RAM_C_0_TG_FMT_C_RESET = 0x0
        TG_FS_RAM_C_0_TG_DIS_C = 0x40
        TG_FS_RAM_C_0_TG_DIS_C_OFFSET = 6
        TG_FS_RAM_C_0_TG_DIS_C_RESET = 0x0
        TG_FS_RAM_C_0_TG_STB_C = 0x80
        TG_FS_RAM_C_0_TG_STB_C_OFFSET = 7
        TG_FS_RAM_C_0_TG_STB_C_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_D_0
        TG_FS_RAM_D_0 = 0x30fc00
        TG_FS_RAM_D_0_TG_FMT_D = 0x3f
        TG_FS_RAM_D_0_TG_FMT_D_OFFSET = 0
        TG_FS_RAM_D_0_TG_FMT_D_RESET = 0x0
        TG_FS_RAM_D_0_TG_DIS_D = 0x40
        TG_FS_RAM_D_0_TG_DIS_D_OFFSET = 6
        TG_FS_RAM_D_0_TG_DIS_D_RESET = 0x0
        TG_FS_RAM_D_0_TG_STB_D = 0x80
        TG_FS_RAM_D_0_TG_STB_D_OFFSET = 7
        TG_FS_RAM_D_0_TG_STB_D_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SS_RAM_0
        TG_SS_RAM_0 = 0x30d800
        TG_SS_RAM_0_TG_SS0 = 0xf
        TG_SS_RAM_0_TG_SS0_OFFSET = 0
        TG_SS_RAM_0_TG_SS0_RESET = 0x0
        TG_SS_RAM_0_TG_SS1 = 0xf0
        TG_SS_RAM_0_TG_SS1_OFFSET = 4
        TG_SS_RAM_0_TG_SS1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_LOG_RAM0_0
        TG_FMT_LOG_RAM0_0 = 0x301000
        TG_FMT_LOG_RAM0_0_TG_FMT_DRV = 0xf
        TG_FMT_LOG_RAM0_0_TG_FMT_DRV_OFFSET = 0
        TG_FMT_LOG_RAM0_0_TG_FMT_DRV_RESET = 0x0
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_DRV = 0x10
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_DRV_OFFSET = 4
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_DRV_RESET = 0x0
        TG_FMT_LOG_RAM0_0_TG_FMT_MISC = 0x1e0
        TG_FMT_LOG_RAM0_0_TG_FMT_MISC_OFFSET = 5
        TG_FMT_LOG_RAM0_0_TG_FMT_MISC_RESET = 0x0
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_MISC = 0x200
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_MISC_OFFSET = 9
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_MISC_RESET = 0x0
        TG_FMT_LOG_RAM0_0_TG_FMT_HIZ = 0x3c00
        TG_FMT_LOG_RAM0_0_TG_FMT_HIZ_OFFSET = 10
        TG_FMT_LOG_RAM0_0_TG_FMT_HIZ_RESET = 0x0
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_HIZ = 0x4000
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_HIZ_OFFSET = 14
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_HIZ_RESET = 0x0
        TG_FMT_LOG_RAM0_0_TG_FMT_HI = 0x78000
        TG_FMT_LOG_RAM0_0_TG_FMT_HI_OFFSET = 15
        TG_FMT_LOG_RAM0_0_TG_FMT_HI_RESET = 0x0
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_HI = 0x80000
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_HI_OFFSET = 19
        TG_FMT_LOG_RAM0_0_TG_FMT_INV_HI_RESET = 0x0
        TG_FMT_LOG_RAM0_0_TG_FMT_LO = 0xf00000
        TG_FMT_LOG_RAM0_0_TG_FMT_LO_OFFSET = 20
        TG_FMT_LOG_RAM0_0_TG_FMT_LO_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_LOG_RAM1_0
        TG_FMT_LOG_RAM1_0 = 0x301100
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_LO = 0x1
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_LO_OFFSET = 0
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_LO_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_OP = 0x1e
        TG_FMT_LOG_RAM1_0_TG_FMT_OP_OFFSET = 1
        TG_FMT_LOG_RAM1_0_TG_FMT_OP_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_OP = 0x20
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_OP_OFFSET = 5
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_OP_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_CLO = 0x3c0
        TG_FMT_LOG_RAM1_0_TG_FMT_CLO_OFFSET = 6
        TG_FMT_LOG_RAM1_0_TG_FMT_CLO_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_CLO = 0x400
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_CLO_OFFSET = 10
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_CLO_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_FAIL = 0x7800
        TG_FMT_LOG_RAM1_0_TG_FMT_FAIL_OFFSET = 11
        TG_FMT_LOG_RAM1_0_TG_FMT_FAIL_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_FAIL = 0x8000
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_FAIL_OFFSET = 15
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_FAIL_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_IGNF = 0xf0000
        TG_FMT_LOG_RAM1_0_TG_FMT_IGNF_OFFSET = 16
        TG_FMT_LOG_RAM1_0_TG_FMT_IGNF_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_IGNF = 0x100000
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_IGNF_OFFSET = 20
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_IGNF_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_CAL = 0x1e00000
        TG_FMT_LOG_RAM1_0_TG_FMT_CAL_OFFSET = 21
        TG_FMT_LOG_RAM1_0_TG_FMT_CAL_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_CAL = 0x2000000
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_CAL_OFFSET = 25
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_CAL_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_FMX = 0x3c000000
        TG_FMT_LOG_RAM1_0_TG_FMT_FMX_OFFSET = 26
        TG_FMT_LOG_RAM1_0_TG_FMT_FMX_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_FMX = 0x40000000
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_FMX_OFFSET = 30
        TG_FMT_LOG_RAM1_0_TG_FMT_INV_FMX_RESET = 0x0
        TG_FMT_LOG_RAM1_0_TG_FMT_DRV_EXP = 0x80000000
        TG_FMT_LOG_RAM1_0_TG_FMT_DRV_EXP_OFFSET = 31
        TG_FMT_LOG_RAM1_0_TG_FMT_DRV_EXP_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_RAM0_0
        TG_CAL_RAM0_0 = 0x301800
        TG_CAL_RAM0_0_TG_CAL_RAM0 = 0xfff
        TG_CAL_RAM0_0_TG_CAL_RAM0_OFFSET = 0
        TG_CAL_RAM0_0_TG_CAL_RAM0_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_RAM1_0
        TG_CAL_RAM1_0 = 0x301a00
        TG_CAL_RAM1_0_TG_CAL_RAM1 = 0xfff
        TG_CAL_RAM1_0_TG_CAL_RAM1_OFFSET = 0
        TG_CAL_RAM1_0_TG_CAL_RAM1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_RAM2_0
        TG_CAL_RAM2_0 = 0x301c00
        TG_CAL_RAM2_0_TG_CAL_RAM2 = 0xfff
        TG_CAL_RAM2_0_TG_CAL_RAM2_OFFSET = 0
        TG_CAL_RAM2_0_TG_CAL_RAM2_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_RAM3_0
        TG_CAL_RAM3_0 = 0x301e00
        TG_CAL_RAM3_0_TG_CAL_RAM3 = 0xfff
        TG_CAL_RAM3_0_TG_CAL_RAM3_OFFSET = 0
        TG_CAL_RAM3_0_TG_CAL_RAM3_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_HST_RAM_0
        TG_HST_RAM_0 = 0x303e00
        TG_HST_RAM_0_TG_A_HST_HI_GLIT = 0x1
        TG_HST_RAM_0_TG_A_HST_HI_GLIT_OFFSET = 0
        TG_HST_RAM_0_TG_A_HST_HI_GLIT_RESET = 0x0
        TG_HST_RAM_0_TG_A_HST_LO_GLIT = 0x2
        TG_HST_RAM_0_TG_A_HST_LO_GLIT_OFFSET = 1
        TG_HST_RAM_0_TG_A_HST_LO_GLIT_RESET = 0x0
        TG_HST_RAM_0_TG_A_HST_HI_COMP = 0x4
        TG_HST_RAM_0_TG_A_HST_HI_COMP_OFFSET = 2
        TG_HST_RAM_0_TG_A_HST_HI_COMP_RESET = 0x0
        TG_HST_RAM_0_TG_A_HST_LO_COMP = 0x8
        TG_HST_RAM_0_TG_A_HST_LO_COMP_OFFSET = 3
        TG_HST_RAM_0_TG_A_HST_LO_COMP_RESET = 0x0
        TG_HST_RAM_0_TG_A_HST_FAIL = 0x10
        TG_HST_RAM_0_TG_A_HST_FAIL_OFFSET = 4
        TG_HST_RAM_0_TG_A_HST_FAIL_RESET = 0x0
        TG_HST_RAM_0_TG_A_HST_STB = 0x20
        TG_HST_RAM_0_TG_A_HST_STB_OFFSET = 5
        TG_HST_RAM_0_TG_A_HST_STB_RESET = 0x0
        TG_HST_RAM_0_TG_B_HST_HI_GLIT = 0x40
        TG_HST_RAM_0_TG_B_HST_HI_GLIT_OFFSET = 6
        TG_HST_RAM_0_TG_B_HST_HI_GLIT_RESET = 0x0
        TG_HST_RAM_0_TG_B_HST_LO_GLIT = 0x80
        TG_HST_RAM_0_TG_B_HST_LO_GLIT_OFFSET = 7
        TG_HST_RAM_0_TG_B_HST_LO_GLIT_RESET = 0x0
        TG_HST_RAM_0_TG_B_HST_HI_COMP = 0x100
        TG_HST_RAM_0_TG_B_HST_HI_COMP_OFFSET = 8
        TG_HST_RAM_0_TG_B_HST_HI_COMP_RESET = 0x0
        TG_HST_RAM_0_TG_B_HST_LO_COMP = 0x200
        TG_HST_RAM_0_TG_B_HST_LO_COMP_OFFSET = 9
        TG_HST_RAM_0_TG_B_HST_LO_COMP_RESET = 0x0
        TG_HST_RAM_0_TG_B_HST_FAIL = 0x400
        TG_HST_RAM_0_TG_B_HST_FAIL_OFFSET = 10
        TG_HST_RAM_0_TG_B_HST_FAIL_RESET = 0x0
        TG_HST_RAM_0_TG_B_HST_STB = 0x800
        TG_HST_RAM_0_TG_B_HST_STB_OFFSET = 11
        TG_HST_RAM_0_TG_B_HST_STB_RESET = 0x0
        TG_HST_RAM_0_TG_C_HST_HI_GLIT = 0x1000
        TG_HST_RAM_0_TG_C_HST_HI_GLIT_OFFSET = 12
        TG_HST_RAM_0_TG_C_HST_HI_GLIT_RESET = 0x0
        TG_HST_RAM_0_TG_C_HST_LO_GLIT = 0x2000
        TG_HST_RAM_0_TG_C_HST_LO_GLIT_OFFSET = 13
        TG_HST_RAM_0_TG_C_HST_LO_GLIT_RESET = 0x0
        TG_HST_RAM_0_TG_C_HST_HI_COMP = 0x4000
        TG_HST_RAM_0_TG_C_HST_HI_COMP_OFFSET = 14
        TG_HST_RAM_0_TG_C_HST_HI_COMP_RESET = 0x0
        TG_HST_RAM_0_TG_C_HST_LO_COMP = 0x8000
        TG_HST_RAM_0_TG_C_HST_LO_COMP_OFFSET = 15
        TG_HST_RAM_0_TG_C_HST_LO_COMP_RESET = 0x0
        TG_HST_RAM_0_TG_C_HST_FAIL = 0x10000
        TG_HST_RAM_0_TG_C_HST_FAIL_OFFSET = 16
        TG_HST_RAM_0_TG_C_HST_FAIL_RESET = 0x0
        TG_HST_RAM_0_TG_C_HST_STB = 0x20000
        TG_HST_RAM_0_TG_C_HST_STB_OFFSET = 17
        TG_HST_RAM_0_TG_C_HST_STB_RESET = 0x0
        TG_HST_RAM_0_TG_D_HST_HI_GLIT = 0x40000
        TG_HST_RAM_0_TG_D_HST_HI_GLIT_OFFSET = 18
        TG_HST_RAM_0_TG_D_HST_HI_GLIT_RESET = 0x0
        TG_HST_RAM_0_TG_D_HST_LO_GLIT = 0x80000
        TG_HST_RAM_0_TG_D_HST_LO_GLIT_OFFSET = 19
        TG_HST_RAM_0_TG_D_HST_LO_GLIT_RESET = 0x0
        TG_HST_RAM_0_TG_D_HST_HI_COMP = 0x100000
        TG_HST_RAM_0_TG_D_HST_HI_COMP_OFFSET = 20
        TG_HST_RAM_0_TG_D_HST_HI_COMP_RESET = 0x0
        TG_HST_RAM_0_TG_D_HST_LO_COMP = 0x200000
        TG_HST_RAM_0_TG_D_HST_LO_COMP_OFFSET = 21
        TG_HST_RAM_0_TG_D_HST_LO_COMP_RESET = 0x0
        TG_HST_RAM_0_TG_D_HST_FAIL = 0x400000
        TG_HST_RAM_0_TG_D_HST_FAIL_OFFSET = 22
        TG_HST_RAM_0_TG_D_HST_FAIL_RESET = 0x0
        TG_HST_RAM_0_TG_D_HST_STB = 0x800000
        TG_HST_RAM_0_TG_D_HST_STB_OFFSET = 23
        TG_HST_RAM_0_TG_D_HST_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_DRV_VRN_CAL_RAM_0
        TG_A_DRV_VRN_CAL_RAM_0 = 0x304000
        TG_A_DRV_VRN_CAL_RAM_0_TG_A_DRV_VRN_CAL_RAM = 0x3ff
        TG_A_DRV_VRN_CAL_RAM_0_TG_A_DRV_VRN_CAL_RAM_OFFSET = 0
        TG_A_DRV_VRN_CAL_RAM_0_TG_A_DRV_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_DRV_VRN_CAL_RAM_0
        TG_B_DRV_VRN_CAL_RAM_0 = 0x304400
        TG_B_DRV_VRN_CAL_RAM_0_TG_B_DRV_VRN_CAL_RAM = 0x3ff
        TG_B_DRV_VRN_CAL_RAM_0_TG_B_DRV_VRN_CAL_RAM_OFFSET = 0
        TG_B_DRV_VRN_CAL_RAM_0_TG_B_DRV_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_DRV_VRN_CAL_RAM_0
        TG_C_DRV_VRN_CAL_RAM_0 = 0x304800
        TG_C_DRV_VRN_CAL_RAM_0_TG_C_DRV_VRN_CAL_RAM = 0x3ff
        TG_C_DRV_VRN_CAL_RAM_0_TG_C_DRV_VRN_CAL_RAM_OFFSET = 0
        TG_C_DRV_VRN_CAL_RAM_0_TG_C_DRV_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_DRV_VRN_CAL_RAM_0
        TG_D_DRV_VRN_CAL_RAM_0 = 0x304c00
        TG_D_DRV_VRN_CAL_RAM_0_TG_D_DRV_VRN_CAL_RAM = 0x3ff
        TG_D_DRV_VRN_CAL_RAM_0_TG_D_DRV_VRN_CAL_RAM_OFFSET = 0
        TG_D_DRV_VRN_CAL_RAM_0_TG_D_DRV_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_EXP_VRN_CAL_RAM_0
        TG_A_EXP_VRN_CAL_RAM_0 = 0x305000
        TG_A_EXP_VRN_CAL_RAM_0_TG_A_EXP_VRN_CAL_RAM = 0x3ff
        TG_A_EXP_VRN_CAL_RAM_0_TG_A_EXP_VRN_CAL_RAM_OFFSET = 0
        TG_A_EXP_VRN_CAL_RAM_0_TG_A_EXP_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_EXP_VRN_CAL_RAM_0
        TG_B_EXP_VRN_CAL_RAM_0 = 0x305400
        TG_B_EXP_VRN_CAL_RAM_0_TG_B_EXP_VRN_CAL_RAM = 0x3ff
        TG_B_EXP_VRN_CAL_RAM_0_TG_B_EXP_VRN_CAL_RAM_OFFSET = 0
        TG_B_EXP_VRN_CAL_RAM_0_TG_B_EXP_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_EXP_VRN_CAL_RAM_0
        TG_C_EXP_VRN_CAL_RAM_0 = 0x305800
        TG_C_EXP_VRN_CAL_RAM_0_TG_C_EXP_VRN_CAL_RAM = 0x3ff
        TG_C_EXP_VRN_CAL_RAM_0_TG_C_EXP_VRN_CAL_RAM_OFFSET = 0
        TG_C_EXP_VRN_CAL_RAM_0_TG_C_EXP_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_EXP_VRN_CAL_RAM_0
        TG_D_EXP_VRN_CAL_RAM_0 = 0x305c00
        TG_D_EXP_VRN_CAL_RAM_0_TG_D_EXP_VRN_CAL_RAM = 0x3ff
        TG_D_EXP_VRN_CAL_RAM_0_TG_D_EXP_VRN_CAL_RAM_OFFSET = 0
        TG_D_EXP_VRN_CAL_RAM_0_TG_D_EXP_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE0_0
        TG_RAM_SPARE0_0 = 0x306000
        TG_RAM_SPARE0_0_TG_RAM_SPARE0 = 0x3ff
        TG_RAM_SPARE0_0_TG_RAM_SPARE0_OFFSET = 0
        TG_RAM_SPARE0_0_TG_RAM_SPARE0_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE1_0
        TG_RAM_SPARE1_0 = 0x306400
        TG_RAM_SPARE1_0_TG_RAM_SPARE1 = 0xff
        TG_RAM_SPARE1_0_TG_RAM_SPARE1_OFFSET = 0
        TG_RAM_SPARE1_0_TG_RAM_SPARE1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE2_0
        TG_RAM_SPARE2_0 = 0x306800
        TG_RAM_SPARE2_0_TG_RAM_SPARE2 = 0xff
        TG_RAM_SPARE2_0_TG_RAM_SPARE2_OFFSET = 0
        TG_RAM_SPARE2_0_TG_RAM_SPARE2_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE3_0
        TG_RAM_SPARE3_0 = 0x306c00
        TG_RAM_SPARE3_0_TG_RAM_SPARE3 = 0xff
        TG_RAM_SPARE3_0_TG_RAM_SPARE3_OFFSET = 0
        TG_RAM_SPARE3_0_TG_RAM_SPARE3_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE4_0
        TG_RAM_SPARE4_0 = 0x307000
        TG_RAM_SPARE4_0_TG_RAM_SPARE4 = 0xff
        TG_RAM_SPARE4_0_TG_RAM_SPARE4_OFFSET = 0
        TG_RAM_SPARE4_0_TG_RAM_SPARE4_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE5_0
        TG_RAM_SPARE5_0 = 0x307400
        TG_RAM_SPARE5_0_TG_RAM_SPARE5 = 0xff
        TG_RAM_SPARE5_0_TG_RAM_SPARE5_OFFSET = 0
        TG_RAM_SPARE5_0_TG_RAM_SPARE5_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE6_0
        TG_RAM_SPARE6_0 = 0x307800
        TG_RAM_SPARE6_0_TG_RAM_SPARE6 = 0xff
        TG_RAM_SPARE6_0_TG_RAM_SPARE6_OFFSET = 0
        TG_RAM_SPARE6_0_TG_RAM_SPARE6_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE7_0
        TG_RAM_SPARE7_0 = 0x307c00
        TG_RAM_SPARE7_0_TG_RAM_SPARE7 = 0xff
        TG_RAM_SPARE7_0_TG_RAM_SPARE7_OFFSET = 0
        TG_RAM_SPARE7_0_TG_RAM_SPARE7_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_ALL_VRN_CAL_RAM_0
        TG_ALL_VRN_CAL_RAM_0 = 0x308000
        TG_ALL_VRN_CAL_RAM_0_TG_ALL_VRN_CAL_RAM = 0x3ff
        TG_ALL_VRN_CAL_RAM_0_TG_ALL_VRN_CAL_RAM_OFFSET = 0
        TG_ALL_VRN_CAL_RAM_0_TG_ALL_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_LATE_FF_RAM_0
        TG_LATE_FF_RAM_0 = 0x314600
        TG_LATE_FF_RAM_0_TG_LATE_FF_RAM = 0xffffff
        TG_LATE_FF_RAM_0_TG_LATE_FF_RAM_OFFSET = 0
        TG_LATE_FF_RAM_0_TG_LATE_FF_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_DRV_DAT_0
        TG_A_FF_DRV_DAT_0 = 0x310000
        TG_A_FF_DRV_DAT_0_TG_A_FF_DRV_DAT = 0xf
        TG_A_FF_DRV_DAT_0_TG_A_FF_DRV_DAT_OFFSET = 0
        TG_A_FF_DRV_DAT_0_TG_A_FF_DRV_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_DRV_DAT_0
        TG_B_FF_DRV_DAT_0 = 0x310100
        TG_B_FF_DRV_DAT_0_TG_B_FF_DRV_DAT = 0xf
        TG_B_FF_DRV_DAT_0_TG_B_FF_DRV_DAT_OFFSET = 0
        TG_B_FF_DRV_DAT_0_TG_B_FF_DRV_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_DRV_DAT_0
        TG_C_FF_DRV_DAT_0 = 0x310200
        TG_C_FF_DRV_DAT_0_TG_C_FF_DRV_DAT = 0xf
        TG_C_FF_DRV_DAT_0_TG_C_FF_DRV_DAT_OFFSET = 0
        TG_C_FF_DRV_DAT_0_TG_C_FF_DRV_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_DRV_DAT_0
        TG_D_FF_DRV_DAT_0 = 0x310300
        TG_D_FF_DRV_DAT_0_TG_D_FF_DRV_DAT = 0xf
        TG_D_FF_DRV_DAT_0_TG_D_FF_DRV_DAT_OFFSET = 0
        TG_D_FF_DRV_DAT_0_TG_D_FF_DRV_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_EXP_DAT_0
        TG_A_FF_EXP_DAT_0 = 0x310400
        TG_A_FF_EXP_DAT_0_TG_A_FF_EXP_DAT = 0xff
        TG_A_FF_EXP_DAT_0_TG_A_FF_EXP_DAT_OFFSET = 0
        TG_A_FF_EXP_DAT_0_TG_A_FF_EXP_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_EXP_DAT_0
        TG_B_FF_EXP_DAT_0 = 0x310500
        TG_B_FF_EXP_DAT_0_TG_B_FF_EXP_DAT = 0xff
        TG_B_FF_EXP_DAT_0_TG_B_FF_EXP_DAT_OFFSET = 0
        TG_B_FF_EXP_DAT_0_TG_B_FF_EXP_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_EXP_DAT_0
        TG_C_FF_EXP_DAT_0 = 0x310600
        TG_C_FF_EXP_DAT_0_TG_C_FF_EXP_DAT = 0xff
        TG_C_FF_EXP_DAT_0_TG_C_FF_EXP_DAT_OFFSET = 0
        TG_C_FF_EXP_DAT_0_TG_C_FF_EXP_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_EXP_DAT_0
        TG_D_FF_EXP_DAT_0 = 0x310700
        TG_D_FF_EXP_DAT_0_TG_D_FF_EXP_DAT = 0xff
        TG_D_FF_EXP_DAT_0_TG_D_FF_EXP_DAT_OFFSET = 0
        TG_D_FF_EXP_DAT_0_TG_D_FF_EXP_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_DRV_VRN_0
        TG_A_FF_DRV_VRN_0 = 0x314000
        TG_A_FF_DRV_VRN_0_TG_A_FF_DRV_VRN = 0xff
        TG_A_FF_DRV_VRN_0_TG_A_FF_DRV_VRN_OFFSET = 0
        TG_A_FF_DRV_VRN_0_TG_A_FF_DRV_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_DRV_VRN_0
        TG_B_FF_DRV_VRN_0 = 0x314080
        TG_B_FF_DRV_VRN_0_TG_B_FF_DRV_VRN = 0xff
        TG_B_FF_DRV_VRN_0_TG_B_FF_DRV_VRN_OFFSET = 0
        TG_B_FF_DRV_VRN_0_TG_B_FF_DRV_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_DRV_VRN_0
        TG_C_FF_DRV_VRN_0 = 0x314100
        TG_C_FF_DRV_VRN_0_TG_C_FF_DRV_VRN = 0xff
        TG_C_FF_DRV_VRN_0_TG_C_FF_DRV_VRN_OFFSET = 0
        TG_C_FF_DRV_VRN_0_TG_C_FF_DRV_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_DRV_VRN_0
        TG_D_FF_DRV_VRN_0 = 0x314180
        TG_D_FF_DRV_VRN_0_TG_D_FF_DRV_VRN = 0xff
        TG_D_FF_DRV_VRN_0_TG_D_FF_DRV_VRN_OFFSET = 0
        TG_D_FF_DRV_VRN_0_TG_D_FF_DRV_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_EXP_VRN_0
        TG_A_FF_EXP_VRN_0 = 0x314200
        TG_A_FF_EXP_VRN_0_TG_A_FF_EXP_VRN = 0xff
        TG_A_FF_EXP_VRN_0_TG_A_FF_EXP_VRN_OFFSET = 0
        TG_A_FF_EXP_VRN_0_TG_A_FF_EXP_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_EXP_VRN_0
        TG_B_FF_EXP_VRN_0 = 0x314280
        TG_B_FF_EXP_VRN_0_TG_B_FF_EXP_VRN = 0xff
        TG_B_FF_EXP_VRN_0_TG_B_FF_EXP_VRN_OFFSET = 0
        TG_B_FF_EXP_VRN_0_TG_B_FF_EXP_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_EXP_VRN_0
        TG_C_FF_EXP_VRN_0 = 0x314300
        TG_C_FF_EXP_VRN_0_TG_C_FF_EXP_VRN = 0xff
        TG_C_FF_EXP_VRN_0_TG_C_FF_EXP_VRN_OFFSET = 0
        TG_C_FF_EXP_VRN_0_TG_C_FF_EXP_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_EXP_VRN_0
        TG_D_FF_EXP_VRN_0 = 0x314380
        TG_D_FF_EXP_VRN_0_TG_D_FF_EXP_VRN = 0xff
        TG_D_FF_EXP_VRN_0_TG_D_FF_EXP_VRN_OFFSET = 0
        TG_D_FF_EXP_VRN_0_TG_D_FF_EXP_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_STB_0
        TG_A_FF_STB_0 = 0x314400
        TG_A_FF_STB_0_TG_A_FF_STB = 0x3f
        TG_A_FF_STB_0_TG_A_FF_STB_OFFSET = 0
        TG_A_FF_STB_0_TG_A_FF_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_STB_0
        TG_B_FF_STB_0 = 0x314480
        TG_B_FF_STB_0_TG_B_FF_STB = 0x3f
        TG_B_FF_STB_0_TG_B_FF_STB_OFFSET = 0
        TG_B_FF_STB_0_TG_B_FF_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_STB_0
        TG_C_FF_STB_0 = 0x314500
        TG_C_FF_STB_0_TG_C_FF_STB = 0x3f
        TG_C_FF_STB_0_TG_C_FF_STB_OFFSET = 0
        TG_C_FF_STB_0_TG_C_FF_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_STB_0
        TG_D_FF_STB_0 = 0x314580
        TG_D_FF_STB_0_TG_D_FF_STB = 0x3f
        TG_D_FF_STB_0_TG_D_FF_STB_OFFSET = 0
        TG_D_FF_STB_0_TG_D_FF_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FAIL_MX_PF_0
        TG_FAIL_MX_PF_0 = 0x3000fc
        TG_FAIL_MX_PF_0_TG_FAIL_MX_PF = 0xf
        TG_FAIL_MX_PF_0_TG_FAIL_MX_PF_OFFSET = 0
        TG_FAIL_MX_PF_0_TG_FAIL_MX_PF_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SW_CLK_SRC_0
        TG_SW_CLK_SRC_0 = 0x30010c
        TG_SW_CLK_SRC_0_TG_SW_CLK_SRC = 0x1
        TG_SW_CLK_SRC_0_TG_SW_CLK_SRC_OFFSET = 0
        TG_SW_CLK_SRC_0_TG_SW_CLK_SRC_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_MOD_0
        TG_CLK10_2P5_CAL_MOD_0 = 0x3000e0
        TG_CLK10_2P5_CAL_MOD_0_TG_CLK10_2P5_CAL_MOD = 0x1
        TG_CLK10_2P5_CAL_MOD_0_TG_CLK10_2P5_CAL_MOD_OFFSET = 0
        TG_CLK10_2P5_CAL_MOD_0_TG_CLK10_2P5_CAL_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_FAIL_MOD_0
        TG_FMT_FAIL_MOD_0 = 0x3000e4
        TG_FMT_FAIL_MOD_0_TG_A_FAIL_MOD = 0x3
        TG_FMT_FAIL_MOD_0_TG_A_FAIL_MOD_OFFSET = 0
        TG_FMT_FAIL_MOD_0_TG_A_FAIL_MOD_RESET = 0x0
        TG_FMT_FAIL_MOD_0_TG_B_FAIL_MOD = 0xc
        TG_FMT_FAIL_MOD_0_TG_B_FAIL_MOD_OFFSET = 2
        TG_FMT_FAIL_MOD_0_TG_B_FAIL_MOD_RESET = 0x0
        TG_FMT_FAIL_MOD_0_TG_C_FAIL_MOD = 0x30
        TG_FMT_FAIL_MOD_0_TG_C_FAIL_MOD_OFFSET = 4
        TG_FMT_FAIL_MOD_0_TG_C_FAIL_MOD_RESET = 0x0
        TG_FMT_FAIL_MOD_0_TG_D_FAIL_MOD = 0xc0
        TG_FMT_FAIL_MOD_0_TG_D_FAIL_MOD_OFFSET = 6
        TG_FMT_FAIL_MOD_0_TG_D_FAIL_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_VAL_0
        TG_CLK10_2P5_CAL_VAL_0 = 0x3000f8
        TG_CLK10_2P5_CAL_VAL_0_TG_CLK10_2P5_CAL_VAL = 0xfffff
        TG_CLK10_2P5_CAL_VAL_0_TG_CLK10_2P5_CAL_VAL_OFFSET = 0
        TG_CLK10_2P5_CAL_VAL_0_TG_CLK10_2P5_CAL_VAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_RDBK_0
        TG_CLK10_2P5_CAL_RDBK_0 = 0x31c010
        TG_CLK10_2P5_CAL_RDBK_0_TG_CLK10_2P5_CAL_RDBK = 0x1
        TG_CLK10_2P5_CAL_RDBK_0_TG_CLK10_2P5_CAL_RDBK_OFFSET = 0
        TG_CLK10_2P5_CAL_RDBK_0_TG_CLK10_2P5_CAL_RDBK_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_CNTR_0
        TG_CLK10_2P5_CAL_CNTR_0 = 0x3000f4
        TG_CLK10_2P5_CAL_CNTR_0_TG_CLK10_2P5_CAL_CNTR = 0xff
        TG_CLK10_2P5_CAL_CNTR_0_TG_CLK10_2P5_CAL_CNTR_OFFSET = 0
        TG_CLK10_2P5_CAL_CNTR_0_TG_CLK10_2P5_CAL_CNTR_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_EVEN_ODD_CH_MX_MOD_0
        TG_EVEN_ODD_CH_MX_MOD_0 = 0x3000f0
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_IN_EN = 0x1
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_IN_EN_OFFSET = 0
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_IN_EN_RESET = 0x0
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_OUT_EN = 0x2
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_OUT_EN_OFFSET = 1
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_OUT_EN_RESET = 0x0
        TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_IN_EN = 0x4
        TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_IN_EN_OFFSET = 2
        TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_IN_EN_RESET = 0x0
        TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_OUT_EN = 0x8
        TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_OUT_EN_OFFSET = 3
        TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_OUT_EN_RESET = 0x0
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_TO_PAD_DIS = 0x10
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_TO_PAD_DIS_OFFSET = 4
        TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_TO_PAD_DIS_RESET = 0x0
        # Definitions for OMNIH_OMNIH::PG_MD_DDUT_0
        PG_MD_DDUT_0 = 0x380000
        PG_MD_DDUT_0_PG_MD_DDUT = 0xff
        PG_MD_DDUT_0_PG_MD_DDUT_OFFSET = 0
        PG_MD_DDUT_0_PG_MD_DDUT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::PG_BLK_CNTR_SEL1_0
        PG_BLK_CNTR_SEL1_0 = 0x31c00c
        PG_BLK_CNTR_SEL1_0_PG_BLK_CNTR_SEL1 = 0x1f
        PG_BLK_CNTR_SEL1_0_PG_BLK_CNTR_SEL1_OFFSET = 0
        PG_BLK_CNTR_SEL1_0_PG_BLK_CNTR_SEL1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::PG_BLK_FAIL_CFG0_0
        PG_BLK_FAIL_CFG0_0 = 0x31c024
        PG_BLK_FAIL_CFG0_0_PG_BLK_FAIL_CFG0 = 0xf
        PG_BLK_FAIL_CFG0_0_PG_BLK_FAIL_CFG0_OFFSET = 0
        PG_BLK_FAIL_CFG0_0_PG_BLK_FAIL_CFG0_RESET = 0x0
        # Definitions for OMNIH_OMNIH::PG_BLK_FAIL_CFG1_0
        PG_BLK_FAIL_CFG1_0 = 0x31c028
        PG_BLK_FAIL_CFG1_0_PG_BLK_FAIL_CFG1 = 0xf
        PG_BLK_FAIL_CFG1_0_PG_BLK_FAIL_CFG1_OFFSET = 0
        PG_BLK_FAIL_CFG1_0_PG_BLK_FAIL_CFG1_RESET = 0x0
 
        #class DPIN96_OMNI : #OMNIH
        # Definitions for OMNIH_OMNIH::TG_DBG_LO_CMPR_1
        TG_DBG_LO_CMPR_1 = 0x71c000
        TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_MX = 0x7
        TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_MX_OFFSET = 0
        TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_MX_RESET = 0x0
        TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_EN = 0x8
        TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_EN_OFFSET = 3
        TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_EN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_DBG_HI_CMPR_1
        TG_DBG_HI_CMPR_1 = 0x71c004
        TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_MX = 0x7
        TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_MX_OFFSET = 0
        TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_MX_RESET = 0x0
        TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_EN = 0x8
        TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_EN_OFFSET = 3
        TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_EN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_DBG_SS_DATA_MX_1
        TG_DBG_SS_DATA_MX_1 = 0x71c018
        TG_DBG_SS_DATA_MX_1_TG_DBG_SS_DATA_MX = 0x3ffffff
        TG_DBG_SS_DATA_MX_1_TG_DBG_SS_DATA_MX_OFFSET = 0
        TG_DBG_SS_DATA_MX_1_TG_DBG_SS_DATA_MX_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_DBG_SS_DATA_RDBK_1
        TG_DBG_SS_DATA_RDBK_1 = 0x71c01c
        TG_DBG_SS_DATA_RDBK_1_TG_DBG_SS_DATA_RDBK = 0x1fff
        TG_DBG_SS_DATA_RDBK_1_TG_DBG_SS_DATA_RDBK_OFFSET = 0
        TG_DBG_SS_DATA_RDBK_1_TG_DBG_SS_DATA_RDBK_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_HST_MOD_1
        TG_HST_MOD_1 = 0x70141c
        TG_HST_MOD_1_TG_A_HST_MOD = 0x1
        TG_HST_MOD_1_TG_A_HST_MOD_OFFSET = 0
        TG_HST_MOD_1_TG_A_HST_MOD_RESET = 0x0
        TG_HST_MOD_1_TG_B_HST_MOD = 0x2
        TG_HST_MOD_1_TG_B_HST_MOD_OFFSET = 1
        TG_HST_MOD_1_TG_B_HST_MOD_RESET = 0x0
        TG_HST_MOD_1_TG_C_HST_MOD = 0x4
        TG_HST_MOD_1_TG_C_HST_MOD_OFFSET = 2
        TG_HST_MOD_1_TG_C_HST_MOD_RESET = 0x0
        TG_HST_MOD_1_TG_D_HST_MOD = 0x8
        TG_HST_MOD_1_TG_D_HST_MOD_OFFSET = 3
        TG_HST_MOD_1_TG_D_HST_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_DRV_CAL_1
        TG_A_DRV_CAL_1 = 0x700000
        TG_A_DRV_CAL_1_TG_A_DRV_CAL = 0xff
        TG_A_DRV_CAL_1_TG_A_DRV_CAL_OFFSET = 0
        TG_A_DRV_CAL_1_TG_A_DRV_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_EXP_CAL_1
        TG_A_EXP_CAL_1 = 0x700004
        TG_A_EXP_CAL_1_TG_A_EXP_CAL = 0xff
        TG_A_EXP_CAL_1_TG_A_EXP_CAL_OFFSET = 0
        TG_A_EXP_CAL_1_TG_A_EXP_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_DRV_CAL_1
        TG_B_DRV_CAL_1 = 0x700008
        TG_B_DRV_CAL_1_TG_B_DRV_CAL = 0xff
        TG_B_DRV_CAL_1_TG_B_DRV_CAL_OFFSET = 0
        TG_B_DRV_CAL_1_TG_B_DRV_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_EXP_CAL_1
        TG_B_EXP_CAL_1 = 0x70000c
        TG_B_EXP_CAL_1_TG_B_EXP_CAL = 0xff
        TG_B_EXP_CAL_1_TG_B_EXP_CAL_OFFSET = 0
        TG_B_EXP_CAL_1_TG_B_EXP_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_DRV_CAL_1
        TG_C_DRV_CAL_1 = 0x700010
        TG_C_DRV_CAL_1_TG_C_DRV_CAL = 0xff
        TG_C_DRV_CAL_1_TG_C_DRV_CAL_OFFSET = 0
        TG_C_DRV_CAL_1_TG_C_DRV_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_EXP_CAL_1
        TG_C_EXP_CAL_1 = 0x700014
        TG_C_EXP_CAL_1_TG_C_EXP_CAL = 0xff
        TG_C_EXP_CAL_1_TG_C_EXP_CAL_OFFSET = 0
        TG_C_EXP_CAL_1_TG_C_EXP_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_DRV_CAL_1
        TG_D_DRV_CAL_1 = 0x700018
        TG_D_DRV_CAL_1_TG_D_DRV_CAL = 0xff
        TG_D_DRV_CAL_1_TG_D_DRV_CAL_OFFSET = 0
        TG_D_DRV_CAL_1_TG_D_DRV_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_EXP_CAL_1
        TG_D_EXP_CAL_1 = 0x70001c
        TG_D_EXP_CAL_1_TG_D_EXP_CAL = 0xff
        TG_D_EXP_CAL_1_TG_D_EXP_CAL_OFFSET = 0
        TG_D_EXP_CAL_1_TG_D_EXP_CAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE0_1
        TG_SPARE0_1 = 0x700020
        TG_SPARE0_1_TG_SPARE0 = 0xff
        TG_SPARE0_1_TG_SPARE0_OFFSET = 0
        TG_SPARE0_1_TG_SPARE0_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE1_1
        TG_SPARE1_1 = 0x700024
        TG_SPARE1_1_TG_SPARE1 = 0xff
        TG_SPARE1_1_TG_SPARE1_OFFSET = 0
        TG_SPARE1_1_TG_SPARE1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE2_1
        TG_SPARE2_1 = 0x700028
        TG_SPARE2_1_TG_SPARE2 = 0xff
        TG_SPARE2_1_TG_SPARE2_OFFSET = 0
        TG_SPARE2_1_TG_SPARE2_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE3_1
        TG_SPARE3_1 = 0x70002c
        TG_SPARE3_1_TG_SPARE3 = 0xff
        TG_SPARE3_1_TG_SPARE3_OFFSET = 0
        TG_SPARE3_1_TG_SPARE3_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE4_1
        TG_SPARE4_1 = 0x700030
        TG_SPARE4_1_TG_SPARE4 = 0xff
        TG_SPARE4_1_TG_SPARE4_OFFSET = 0
        TG_SPARE4_1_TG_SPARE4_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE5_1
        TG_SPARE5_1 = 0x700034
        TG_SPARE5_1_TG_SPARE5 = 0xff
        TG_SPARE5_1_TG_SPARE5_OFFSET = 0
        TG_SPARE5_1_TG_SPARE5_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE6_1
        TG_SPARE6_1 = 0x700038
        TG_SPARE6_1_TG_SPARE6 = 0xff
        TG_SPARE6_1_TG_SPARE6_OFFSET = 0
        TG_SPARE6_1_TG_SPARE6_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE7_1
        TG_SPARE7_1 = 0x70003c
        TG_SPARE7_1_TG_SPARE7 = 0xff
        TG_SPARE7_1_TG_SPARE7_OFFSET = 0
        TG_SPARE7_1_TG_SPARE7_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_DRV_DD_1
        TG_FMT_DRV_DD_1 = 0x700048
        TG_FMT_DRV_DD_1_TG_FMT_DRV_DD = 0x1
        TG_FMT_DRV_DD_1_TG_FMT_DRV_DD_OFFSET = 0
        TG_FMT_DRV_DD_1_TG_FMT_DRV_DD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_DRV_HIZ_1
        TG_FMT_DRV_HIZ_1 = 0x70004c
        TG_FMT_DRV_HIZ_1_TG_FMT_DRV_HIZ = 0x1
        TG_FMT_DRV_HIZ_1_TG_FMT_DRV_HIZ_OFFSET = 0
        TG_FMT_DRV_HIZ_1_TG_FMT_DRV_HIZ_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_DRV_MISC_1
        TG_FMT_DRV_MISC_1 = 0x700050
        TG_FMT_DRV_MISC_1_TG_FMT_DRV_MISC = 0x1
        TG_FMT_DRV_MISC_1_TG_FMT_DRV_MISC_OFFSET = 0
        TG_FMT_DRV_MISC_1_TG_FMT_DRV_MISC_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_EXP_HIZ_1
        TG_FMT_EXP_HIZ_1 = 0x700054
        TG_FMT_EXP_HIZ_1_TG_FMT_EXP_HIZ = 0x1
        TG_FMT_EXP_HIZ_1_TG_FMT_EXP_HIZ_OFFSET = 0
        TG_FMT_EXP_HIZ_1_TG_FMT_EXP_HIZ_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_EXP_WIND_1
        TG_FMT_EXP_WIND_1 = 0x700058
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_HI_COMP = 0x3
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_HI_COMP_OFFSET = 0
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_HI_COMP_RESET = 0x0
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_LO_COMP = 0xc
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_LO_COMP_OFFSET = 2
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_LO_COMP_RESET = 0x0
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_OPEN = 0x10
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_OPEN_OFFSET = 4
        TG_FMT_EXP_WIND_1_TG_FMT_WIND_OPEN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_RST_EN_1
        TG_FMT_RST_EN_1 = 0x70005c
        TG_FMT_RST_EN_1_TG_FMT_RST_DD = 0x1
        TG_FMT_RST_EN_1_TG_FMT_RST_DD_OFFSET = 0
        TG_FMT_RST_EN_1_TG_FMT_RST_DD_RESET = 0x0
        TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_DRV = 0x2
        TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_DRV_OFFSET = 1
        TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_DRV_RESET = 0x0
        TG_FMT_RST_EN_1_TG_FMT_RST_MISC = 0x4
        TG_FMT_RST_EN_1_TG_FMT_RST_MISC_OFFSET = 2
        TG_FMT_RST_EN_1_TG_FMT_RST_MISC_RESET = 0x0
        TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_EXP = 0x8
        TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_EXP_OFFSET = 3
        TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_EXP_RESET = 0x0
        TG_FMT_RST_EN_1_TG_FMT_RST_WIND = 0x10
        TG_FMT_RST_EN_1_TG_FMT_RST_WIND_OFFSET = 4
        TG_FMT_RST_EN_1_TG_FMT_RST_WIND_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_HIZ_MOD_1
        TG_FMT_HIZ_MOD_1 = 0x700060
        TG_FMT_HIZ_MOD_1_TG_FMT_HIZ_MOD = 0x1
        TG_FMT_HIZ_MOD_1_TG_FMT_HIZ_MOD_OFFSET = 0
        TG_FMT_HIZ_MOD_1_TG_FMT_HIZ_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FP_STB_RD_1
        TG_A_FP_STB_RD_1 = 0x700064
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_DAT = 0x1
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_DAT_OFFSET = 0
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_DAT_RESET = 0x0
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_DAT = 0x2
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_DAT_OFFSET = 1
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_DAT_RESET = 0x0
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_EXP = 0x4
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_EXP_OFFSET = 2
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_EXP_RESET = 0x0
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_EXP = 0x8
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_EXP_OFFSET = 3
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_EXP_RESET = 0x0
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_GLIT = 0x10
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_GLIT_OFFSET = 4
        TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_GLIT_RESET = 0x0
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_GLIT = 0x20
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_GLIT_OFFSET = 5
        TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_GLIT_RESET = 0x0
        TG_A_FP_STB_RD_1_TG_A_FP_IGNF = 0x40
        TG_A_FP_STB_RD_1_TG_A_FP_IGNF_OFFSET = 6
        TG_A_FP_STB_RD_1_TG_A_FP_IGNF_RESET = 0x0
        TG_A_FP_STB_RD_1_TG_A_FP_FRC_FAIL = 0x80
        TG_A_FP_STB_RD_1_TG_A_FP_FRC_FAIL_OFFSET = 7
        TG_A_FP_STB_RD_1_TG_A_FP_FRC_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FP_STB_RD_1
        TG_B_FP_STB_RD_1 = 0x700068
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_DAT = 0x1
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_DAT_OFFSET = 0
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_DAT_RESET = 0x0
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_DAT = 0x2
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_DAT_OFFSET = 1
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_DAT_RESET = 0x0
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_EXP = 0x4
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_EXP_OFFSET = 2
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_EXP_RESET = 0x0
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_EXP = 0x8
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_EXP_OFFSET = 3
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_EXP_RESET = 0x0
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_GLIT = 0x10
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_GLIT_OFFSET = 4
        TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_GLIT_RESET = 0x0
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_GLIT = 0x20
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_GLIT_OFFSET = 5
        TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_GLIT_RESET = 0x0
        TG_B_FP_STB_RD_1_TG_B_FP_IGNF = 0x40
        TG_B_FP_STB_RD_1_TG_B_FP_IGNF_OFFSET = 6
        TG_B_FP_STB_RD_1_TG_B_FP_IGNF_RESET = 0x0
        TG_B_FP_STB_RD_1_TG_B_FP_FRC_FAIL = 0x80
        TG_B_FP_STB_RD_1_TG_B_FP_FRC_FAIL_OFFSET = 7
        TG_B_FP_STB_RD_1_TG_B_FP_FRC_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FP_STB_RD_1
        TG_C_FP_STB_RD_1 = 0x70006c
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_DAT = 0x1
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_DAT_OFFSET = 0
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_DAT_RESET = 0x0
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_DAT = 0x2
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_DAT_OFFSET = 1
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_DAT_RESET = 0x0
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_EXP = 0x4
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_EXP_OFFSET = 2
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_EXP_RESET = 0x0
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_EXP = 0x8
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_EXP_OFFSET = 3
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_EXP_RESET = 0x0
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_GLIT = 0x10
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_GLIT_OFFSET = 4
        TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_GLIT_RESET = 0x0
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_GLIT = 0x20
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_GLIT_OFFSET = 5
        TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_GLIT_RESET = 0x0
        TG_C_FP_STB_RD_1_TG_C_FP_IGNF = 0x40
        TG_C_FP_STB_RD_1_TG_C_FP_IGNF_OFFSET = 6
        TG_C_FP_STB_RD_1_TG_C_FP_IGNF_RESET = 0x0
        TG_C_FP_STB_RD_1_TG_C_FP_FRC_FAIL = 0x80
        TG_C_FP_STB_RD_1_TG_C_FP_FRC_FAIL_OFFSET = 7
        TG_C_FP_STB_RD_1_TG_C_FP_FRC_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FP_STB_RD_1
        TG_D_FP_STB_RD_1 = 0x700070
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_DAT = 0x1
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_DAT_OFFSET = 0
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_DAT_RESET = 0x0
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_DAT = 0x2
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_DAT_OFFSET = 1
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_DAT_RESET = 0x0
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_EXP = 0x4
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_EXP_OFFSET = 2
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_EXP_RESET = 0x0
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_EXP = 0x8
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_EXP_OFFSET = 3
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_EXP_RESET = 0x0
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_GLIT = 0x10
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_GLIT_OFFSET = 4
        TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_GLIT_RESET = 0x0
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_GLIT = 0x20
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_GLIT_OFFSET = 5
        TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_GLIT_RESET = 0x0
        TG_D_FP_STB_RD_1_TG_D_FP_IGNF = 0x40
        TG_D_FP_STB_RD_1_TG_D_FP_IGNF_OFFSET = 6
        TG_D_FP_STB_RD_1_TG_D_FP_IGNF_RESET = 0x0
        TG_D_FP_STB_RD_1_TG_D_FP_FRC_FAIL = 0x80
        TG_D_FP_STB_RD_1_TG_D_FP_FRC_FAIL_OFFSET = 7
        TG_D_FP_STB_RD_1_TG_D_FP_FRC_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_HST_ADD_1
        TG_HST_ADD_1 = 0x700074
        TG_HST_ADD_1_TG_HST_ADD = 0x3f
        TG_HST_ADD_1_TG_HST_ADD_OFFSET = 0
        TG_HST_ADD_1_TG_HST_ADD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FP_FC_A_1
        TG_FP_FC_A_1 = 0x70007c
        TG_FP_FC_A_1_TG_FC_A = 0xffff
        TG_FP_FC_A_1_TG_FC_A_OFFSET = 0
        TG_FP_FC_A_1_TG_FC_A_RESET = 0x0
        TG_FP_FC_A_1_TG_FC_A_OVER = 0x10000
        TG_FP_FC_A_1_TG_FC_A_OVER_OFFSET = 16
        TG_FP_FC_A_1_TG_FC_A_OVER_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FP_FC_B_1
        TG_FP_FC_B_1 = 0x700080
        TG_FP_FC_B_1_TG_FC_B = 0xffff
        TG_FP_FC_B_1_TG_FC_B_OFFSET = 0
        TG_FP_FC_B_1_TG_FC_B_RESET = 0x0
        TG_FP_FC_B_1_TG_FC_B_OVER = 0x10000
        TG_FP_FC_B_1_TG_FC_B_OVER_OFFSET = 16
        TG_FP_FC_B_1_TG_FC_B_OVER_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FP_LF_SHFT_1
        TG_FP_LF_SHFT_1 = 0x700098
        TG_FP_LF_SHFT_1_TG_FP_LF_SHFT = 0xffff
        TG_FP_LF_SHFT_1_TG_FP_LF_SHFT_OFFSET = 0
        TG_FP_LF_SHFT_1_TG_FP_LF_SHFT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FP_ACCU_FAIL_1
        TG_FP_ACCU_FAIL_1 = 0x700084
        TG_FP_ACCU_FAIL_1_TG_FP_ACCU_FAIL = 0x1
        TG_FP_ACCU_FAIL_1_TG_FP_ACCU_FAIL_OFFSET = 0
        TG_FP_ACCU_FAIL_1_TG_FP_ACCU_FAIL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_M_1
        TG_IN_MX_DAT_M_1 = 0x700088
        TG_IN_MX_DAT_M_1_TG_IN_MX_DAT_M = 0x3f
        TG_IN_MX_DAT_M_1_TG_IN_MX_DAT_M_OFFSET = 0
        TG_IN_MX_DAT_M_1_TG_IN_MX_DAT_M_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_N_1
        TG_IN_MX_DAT_N_1 = 0x70008c
        TG_IN_MX_DAT_N_1_TG_IN_MX_DAT_N = 0x3f
        TG_IN_MX_DAT_N_1_TG_IN_MX_DAT_N_OFFSET = 0
        TG_IN_MX_DAT_N_1_TG_IN_MX_DAT_N_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_O_1
        TG_IN_MX_DAT_O_1 = 0x700090
        TG_IN_MX_DAT_O_1_TG_IN_MX_DAT_O = 0x3f
        TG_IN_MX_DAT_O_1_TG_IN_MX_DAT_O_OFFSET = 0
        TG_IN_MX_DAT_O_1_TG_IN_MX_DAT_O_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_P_1
        TG_IN_MX_DAT_P_1 = 0x700094
        TG_IN_MX_DAT_P_1_TG_IN_MX_DAT_P = 0x3f
        TG_IN_MX_DAT_P_1_TG_IN_MX_DAT_P_OFFSET = 0
        TG_IN_MX_DAT_P_1_TG_IN_MX_DAT_P_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_DRV_VRN_CFG_1
        TG_A_DRV_VRN_CFG_1 = 0x7000c0
        TG_A_DRV_VRN_CFG_1_TG_A_DRV_VRN_CFG = 0x1
        TG_A_DRV_VRN_CFG_1_TG_A_DRV_VRN_CFG_OFFSET = 0
        TG_A_DRV_VRN_CFG_1_TG_A_DRV_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_EXP_VRN_CFG_1
        TG_A_EXP_VRN_CFG_1 = 0x7000c4
        TG_A_EXP_VRN_CFG_1_TG_A_EXP_VRN_CFG = 0x1
        TG_A_EXP_VRN_CFG_1_TG_A_EXP_VRN_CFG_OFFSET = 0
        TG_A_EXP_VRN_CFG_1_TG_A_EXP_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_DRV_VRN_CFG_1
        TG_B_DRV_VRN_CFG_1 = 0x7000c8
        TG_B_DRV_VRN_CFG_1_TG_B_DRV_VRN_CFG = 0x1
        TG_B_DRV_VRN_CFG_1_TG_B_DRV_VRN_CFG_OFFSET = 0
        TG_B_DRV_VRN_CFG_1_TG_B_DRV_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_EXP_VRN_CFG_1
        TG_B_EXP_VRN_CFG_1 = 0x7000cc
        TG_B_EXP_VRN_CFG_1_TG_B_EXP_VRN_CFG = 0x1
        TG_B_EXP_VRN_CFG_1_TG_B_EXP_VRN_CFG_OFFSET = 0
        TG_B_EXP_VRN_CFG_1_TG_B_EXP_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_DRV_VRN_CFG_1
        TG_C_DRV_VRN_CFG_1 = 0x7000d0
        TG_C_DRV_VRN_CFG_1_TG_C_DRV_VRN_CFG = 0x1
        TG_C_DRV_VRN_CFG_1_TG_C_DRV_VRN_CFG_OFFSET = 0
        TG_C_DRV_VRN_CFG_1_TG_C_DRV_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_EXP_VRN_CFG_1
        TG_C_EXP_VRN_CFG_1 = 0x7000d4
        TG_C_EXP_VRN_CFG_1_TG_C_EXP_VRN_CFG = 0x1
        TG_C_EXP_VRN_CFG_1_TG_C_EXP_VRN_CFG_OFFSET = 0
        TG_C_EXP_VRN_CFG_1_TG_C_EXP_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_DRV_VRN_CFG_1
        TG_D_DRV_VRN_CFG_1 = 0x7000d8
        TG_D_DRV_VRN_CFG_1_TG_D_DRV_VRN_CFG = 0x1
        TG_D_DRV_VRN_CFG_1_TG_D_DRV_VRN_CFG_OFFSET = 0
        TG_D_DRV_VRN_CFG_1_TG_D_DRV_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_EXP_VRN_CFG_1
        TG_D_EXP_VRN_CFG_1 = 0x7000dc
        TG_D_EXP_VRN_CFG_1_TG_D_EXP_VRN_CFG = 0x1
        TG_D_EXP_VRN_CFG_1_TG_D_EXP_VRN_CFG_OFFSET = 0
        TG_D_EXP_VRN_CFG_1_TG_D_EXP_VRN_CFG_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_MOD_1
        TG_CAL_MOD_1 = 0x700100
        TG_CAL_MOD_1_TG_EXP_4_DRV = 0xf
        TG_CAL_MOD_1_TG_EXP_4_DRV_OFFSET = 0
        TG_CAL_MOD_1_TG_EXP_4_DRV_RESET = 0x0
        TG_CAL_MOD_1_TG_DRV_4_EXP = 0xf0
        TG_CAL_MOD_1_TG_DRV_4_EXP_OFFSET = 4
        TG_CAL_MOD_1_TG_DRV_4_EXP_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_VRN_SDB_MOD_1
        TG_VRN_SDB_MOD_1 = 0x71c020
        TG_VRN_SDB_MOD_1_TG_VRN_SDB_MOD = 0x1
        TG_VRN_SDB_MOD_1_TG_VRN_SDB_MOD_OFFSET = 0
        TG_VRN_SDB_MOD_1_TG_VRN_SDB_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE8_1
        TG_SPARE8_1 = 0x700104
        TG_SPARE8_1_TG_SPARE8 = 0xff
        TG_SPARE8_1_TG_SPARE8_OFFSET = 0
        TG_SPARE8_1_TG_SPARE8_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SPARE9_1
        TG_SPARE9_1 = 0x700108
        TG_SPARE9_1_TG_SPARE9 = 0xff
        TG_SPARE9_1_TG_SPARE9_OFFSET = 0
        TG_SPARE9_1_TG_SPARE9_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_DBG_SW_MX_1
        TG_DBG_SW_MX_1 = 0x700118
        TG_DBG_SW_MX_1_TG_DBG_SW_MX = 0x3
        TG_DBG_SW_MX_1_TG_DBG_SW_MX_OFFSET = 0
        TG_DBG_SW_MX_1_TG_DBG_SW_MX_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_ADD_M_1
        TG_IN_MX_ADD_M_1 = 0x70051c
        TG_IN_MX_ADD_M_1_TG_IN_MX_ADD_M = 0x7f
        TG_IN_MX_ADD_M_1_TG_IN_MX_ADD_M_OFFSET = 0
        TG_IN_MX_ADD_M_1_TG_IN_MX_ADD_M_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_IN_MX_ADD_N_1
        TG_IN_MX_ADD_N_1 = 0x700520
        TG_IN_MX_ADD_N_1_TG_IN_MX_ADD_N = 0x7f
        TG_IN_MX_ADD_N_1_TG_IN_MX_ADD_N_OFFSET = 0
        TG_IN_MX_ADD_N_1_TG_IN_MX_ADD_N_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_EDGES_DIS_1
        TG_EDGES_DIS_1 = 0x700524
        TG_EDGES_DIS_1_TG_EDGES_DIS = 0x1
        TG_EDGES_DIS_1_TG_EDGES_DIS_OFFSET = 0
        TG_EDGES_DIS_1_TG_EDGES_DIS_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_TS_RAM_A_1
        TG_TS_RAM_A_1 = 0x70e000
        TG_TS_RAM_A_1_TG_TS_RAM_A = 0xffffff
        TG_TS_RAM_A_1_TG_TS_RAM_A_OFFSET = 0
        TG_TS_RAM_A_1_TG_TS_RAM_A_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_TS_RAM_B_1
        TG_TS_RAM_B_1 = 0x70e400
        TG_TS_RAM_B_1_TG_TS_RAM_B = 0xffffff
        TG_TS_RAM_B_1_TG_TS_RAM_B_OFFSET = 0
        TG_TS_RAM_B_1_TG_TS_RAM_B_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_TS_RAM_C_1
        TG_TS_RAM_C_1 = 0x70e800
        TG_TS_RAM_C_1_TG_TS_RAM_C = 0xffffff
        TG_TS_RAM_C_1_TG_TS_RAM_C_OFFSET = 0
        TG_TS_RAM_C_1_TG_TS_RAM_C_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_TS_RAM_D_1
        TG_TS_RAM_D_1 = 0x70ec00
        TG_TS_RAM_D_1_TG_TS_RAM_D = 0xffffff
        TG_TS_RAM_D_1_TG_TS_RAM_D_OFFSET = 0
        TG_TS_RAM_D_1_TG_TS_RAM_D_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_1
        TG_FS_RAM_1 = 0x718000
        TG_FS_RAM_1_TG_FS_MAIN_A = 0xff
        TG_FS_RAM_1_TG_FS_MAIN_A_OFFSET = 0
        TG_FS_RAM_1_TG_FS_MAIN_A_RESET = 0x0
        TG_FS_RAM_1_TG_FS_MAIN_B = 0xff00
        TG_FS_RAM_1_TG_FS_MAIN_B_OFFSET = 8
        TG_FS_RAM_1_TG_FS_MAIN_B_RESET = 0x0
        TG_FS_RAM_1_TG_FS_MAIN_C = 0xff0000
        TG_FS_RAM_1_TG_FS_MAIN_C_OFFSET = 16
        TG_FS_RAM_1_TG_FS_MAIN_C_RESET = 0x0
        TG_FS_RAM_1_TG_FS_MAIN_D = 0xff000000
        TG_FS_RAM_1_TG_FS_MAIN_D_OFFSET = 24
        TG_FS_RAM_1_TG_FS_MAIN_D_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_A_1
        TG_FS_RAM_A_1 = 0x70f000
        TG_FS_RAM_A_1_TG_FMT_A = 0x3f
        TG_FS_RAM_A_1_TG_FMT_A_OFFSET = 0
        TG_FS_RAM_A_1_TG_FMT_A_RESET = 0x0
        TG_FS_RAM_A_1_TG_DIS_A = 0x40
        TG_FS_RAM_A_1_TG_DIS_A_OFFSET = 6
        TG_FS_RAM_A_1_TG_DIS_A_RESET = 0x0
        TG_FS_RAM_A_1_TG_STB_A = 0x80
        TG_FS_RAM_A_1_TG_STB_A_OFFSET = 7
        TG_FS_RAM_A_1_TG_STB_A_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_B_1
        TG_FS_RAM_B_1 = 0x70f400
        TG_FS_RAM_B_1_TG_FMT_B = 0x3f
        TG_FS_RAM_B_1_TG_FMT_B_OFFSET = 0
        TG_FS_RAM_B_1_TG_FMT_B_RESET = 0x0
        TG_FS_RAM_B_1_TG_DIS_B = 0x40
        TG_FS_RAM_B_1_TG_DIS_B_OFFSET = 6
        TG_FS_RAM_B_1_TG_DIS_B_RESET = 0x0
        TG_FS_RAM_B_1_TG_STB_B = 0x80
        TG_FS_RAM_B_1_TG_STB_B_OFFSET = 7
        TG_FS_RAM_B_1_TG_STB_B_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_C_1
        TG_FS_RAM_C_1 = 0x70f800
        TG_FS_RAM_C_1_TG_FMT_C = 0x3f
        TG_FS_RAM_C_1_TG_FMT_C_OFFSET = 0
        TG_FS_RAM_C_1_TG_FMT_C_RESET = 0x0
        TG_FS_RAM_C_1_TG_DIS_C = 0x40
        TG_FS_RAM_C_1_TG_DIS_C_OFFSET = 6
        TG_FS_RAM_C_1_TG_DIS_C_RESET = 0x0
        TG_FS_RAM_C_1_TG_STB_C = 0x80
        TG_FS_RAM_C_1_TG_STB_C_OFFSET = 7
        TG_FS_RAM_C_1_TG_STB_C_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FS_RAM_D_1
        TG_FS_RAM_D_1 = 0x70fc00
        TG_FS_RAM_D_1_TG_FMT_D = 0x3f
        TG_FS_RAM_D_1_TG_FMT_D_OFFSET = 0
        TG_FS_RAM_D_1_TG_FMT_D_RESET = 0x0
        TG_FS_RAM_D_1_TG_DIS_D = 0x40
        TG_FS_RAM_D_1_TG_DIS_D_OFFSET = 6
        TG_FS_RAM_D_1_TG_DIS_D_RESET = 0x0
        TG_FS_RAM_D_1_TG_STB_D = 0x80
        TG_FS_RAM_D_1_TG_STB_D_OFFSET = 7
        TG_FS_RAM_D_1_TG_STB_D_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SS_RAM_1
        TG_SS_RAM_1 = 0x70d800
        TG_SS_RAM_1_TG_SS0 = 0xf
        TG_SS_RAM_1_TG_SS0_OFFSET = 0
        TG_SS_RAM_1_TG_SS0_RESET = 0x0
        TG_SS_RAM_1_TG_SS1 = 0xf0
        TG_SS_RAM_1_TG_SS1_OFFSET = 4
        TG_SS_RAM_1_TG_SS1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_LOG_RAM0_1
        TG_FMT_LOG_RAM0_1 = 0x701000
        TG_FMT_LOG_RAM0_1_TG_FMT_DRV = 0xf
        TG_FMT_LOG_RAM0_1_TG_FMT_DRV_OFFSET = 0
        TG_FMT_LOG_RAM0_1_TG_FMT_DRV_RESET = 0x0
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_DRV = 0x10
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_DRV_OFFSET = 4
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_DRV_RESET = 0x0
        TG_FMT_LOG_RAM0_1_TG_FMT_MISC = 0x1e0
        TG_FMT_LOG_RAM0_1_TG_FMT_MISC_OFFSET = 5
        TG_FMT_LOG_RAM0_1_TG_FMT_MISC_RESET = 0x0
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_MISC = 0x200
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_MISC_OFFSET = 9
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_MISC_RESET = 0x0
        TG_FMT_LOG_RAM0_1_TG_FMT_HIZ = 0x3c00
        TG_FMT_LOG_RAM0_1_TG_FMT_HIZ_OFFSET = 10
        TG_FMT_LOG_RAM0_1_TG_FMT_HIZ_RESET = 0x0
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_HIZ = 0x4000
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_HIZ_OFFSET = 14
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_HIZ_RESET = 0x0
        TG_FMT_LOG_RAM0_1_TG_FMT_HI = 0x78000
        TG_FMT_LOG_RAM0_1_TG_FMT_HI_OFFSET = 15
        TG_FMT_LOG_RAM0_1_TG_FMT_HI_RESET = 0x0
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_HI = 0x80000
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_HI_OFFSET = 19
        TG_FMT_LOG_RAM0_1_TG_FMT_INV_HI_RESET = 0x0
        TG_FMT_LOG_RAM0_1_TG_FMT_LO = 0xf00000
        TG_FMT_LOG_RAM0_1_TG_FMT_LO_OFFSET = 20
        TG_FMT_LOG_RAM0_1_TG_FMT_LO_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_LOG_RAM1_1
        TG_FMT_LOG_RAM1_1 = 0x701100
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_LO = 0x1
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_LO_OFFSET = 0
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_LO_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_OP = 0x1e
        TG_FMT_LOG_RAM1_1_TG_FMT_OP_OFFSET = 1
        TG_FMT_LOG_RAM1_1_TG_FMT_OP_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_OP = 0x20
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_OP_OFFSET = 5
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_OP_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_CLO = 0x3c0
        TG_FMT_LOG_RAM1_1_TG_FMT_CLO_OFFSET = 6
        TG_FMT_LOG_RAM1_1_TG_FMT_CLO_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_CLO = 0x400
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_CLO_OFFSET = 10
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_CLO_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_FAIL = 0x7800
        TG_FMT_LOG_RAM1_1_TG_FMT_FAIL_OFFSET = 11
        TG_FMT_LOG_RAM1_1_TG_FMT_FAIL_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_FAIL = 0x8000
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_FAIL_OFFSET = 15
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_FAIL_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_IGNF = 0xf0000
        TG_FMT_LOG_RAM1_1_TG_FMT_IGNF_OFFSET = 16
        TG_FMT_LOG_RAM1_1_TG_FMT_IGNF_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_IGNF = 0x100000
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_IGNF_OFFSET = 20
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_IGNF_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_CAL = 0x1e00000
        TG_FMT_LOG_RAM1_1_TG_FMT_CAL_OFFSET = 21
        TG_FMT_LOG_RAM1_1_TG_FMT_CAL_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_CAL = 0x2000000
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_CAL_OFFSET = 25
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_CAL_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_FMX = 0x3c000000
        TG_FMT_LOG_RAM1_1_TG_FMT_FMX_OFFSET = 26
        TG_FMT_LOG_RAM1_1_TG_FMT_FMX_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_FMX = 0x40000000
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_FMX_OFFSET = 30
        TG_FMT_LOG_RAM1_1_TG_FMT_INV_FMX_RESET = 0x0
        TG_FMT_LOG_RAM1_1_TG_FMT_DRV_EXP = 0x80000000
        TG_FMT_LOG_RAM1_1_TG_FMT_DRV_EXP_OFFSET = 31
        TG_FMT_LOG_RAM1_1_TG_FMT_DRV_EXP_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_RAM0_1
        TG_CAL_RAM0_1 = 0x701800
        TG_CAL_RAM0_1_TG_CAL_RAM0 = 0xfff
        TG_CAL_RAM0_1_TG_CAL_RAM0_OFFSET = 0
        TG_CAL_RAM0_1_TG_CAL_RAM0_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_RAM1_1
        TG_CAL_RAM1_1 = 0x701a00
        TG_CAL_RAM1_1_TG_CAL_RAM1 = 0xfff
        TG_CAL_RAM1_1_TG_CAL_RAM1_OFFSET = 0
        TG_CAL_RAM1_1_TG_CAL_RAM1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_RAM2_1
        TG_CAL_RAM2_1 = 0x701c00
        TG_CAL_RAM2_1_TG_CAL_RAM2 = 0xfff
        TG_CAL_RAM2_1_TG_CAL_RAM2_OFFSET = 0
        TG_CAL_RAM2_1_TG_CAL_RAM2_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CAL_RAM3_1
        TG_CAL_RAM3_1 = 0x701e00
        TG_CAL_RAM3_1_TG_CAL_RAM3 = 0xfff
        TG_CAL_RAM3_1_TG_CAL_RAM3_OFFSET = 0
        TG_CAL_RAM3_1_TG_CAL_RAM3_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_HST_RAM_1
        TG_HST_RAM_1 = 0x703e00
        TG_HST_RAM_1_TG_A_HST_HI_GLIT = 0x1
        TG_HST_RAM_1_TG_A_HST_HI_GLIT_OFFSET = 0
        TG_HST_RAM_1_TG_A_HST_HI_GLIT_RESET = 0x0
        TG_HST_RAM_1_TG_A_HST_LO_GLIT = 0x2
        TG_HST_RAM_1_TG_A_HST_LO_GLIT_OFFSET = 1
        TG_HST_RAM_1_TG_A_HST_LO_GLIT_RESET = 0x0
        TG_HST_RAM_1_TG_A_HST_HI_COMP = 0x4
        TG_HST_RAM_1_TG_A_HST_HI_COMP_OFFSET = 2
        TG_HST_RAM_1_TG_A_HST_HI_COMP_RESET = 0x0
        TG_HST_RAM_1_TG_A_HST_LO_COMP = 0x8
        TG_HST_RAM_1_TG_A_HST_LO_COMP_OFFSET = 3
        TG_HST_RAM_1_TG_A_HST_LO_COMP_RESET = 0x0
        TG_HST_RAM_1_TG_A_HST_FAIL = 0x10
        TG_HST_RAM_1_TG_A_HST_FAIL_OFFSET = 4
        TG_HST_RAM_1_TG_A_HST_FAIL_RESET = 0x0
        TG_HST_RAM_1_TG_A_HST_STB = 0x20
        TG_HST_RAM_1_TG_A_HST_STB_OFFSET = 5
        TG_HST_RAM_1_TG_A_HST_STB_RESET = 0x0
        TG_HST_RAM_1_TG_B_HST_HI_GLIT = 0x40
        TG_HST_RAM_1_TG_B_HST_HI_GLIT_OFFSET = 6
        TG_HST_RAM_1_TG_B_HST_HI_GLIT_RESET = 0x0
        TG_HST_RAM_1_TG_B_HST_LO_GLIT = 0x80
        TG_HST_RAM_1_TG_B_HST_LO_GLIT_OFFSET = 7
        TG_HST_RAM_1_TG_B_HST_LO_GLIT_RESET = 0x0
        TG_HST_RAM_1_TG_B_HST_HI_COMP = 0x100
        TG_HST_RAM_1_TG_B_HST_HI_COMP_OFFSET = 8
        TG_HST_RAM_1_TG_B_HST_HI_COMP_RESET = 0x0
        TG_HST_RAM_1_TG_B_HST_LO_COMP = 0x200
        TG_HST_RAM_1_TG_B_HST_LO_COMP_OFFSET = 9
        TG_HST_RAM_1_TG_B_HST_LO_COMP_RESET = 0x0
        TG_HST_RAM_1_TG_B_HST_FAIL = 0x400
        TG_HST_RAM_1_TG_B_HST_FAIL_OFFSET = 10
        TG_HST_RAM_1_TG_B_HST_FAIL_RESET = 0x0
        TG_HST_RAM_1_TG_B_HST_STB = 0x800
        TG_HST_RAM_1_TG_B_HST_STB_OFFSET = 11
        TG_HST_RAM_1_TG_B_HST_STB_RESET = 0x0
        TG_HST_RAM_1_TG_C_HST_HI_GLIT = 0x1000
        TG_HST_RAM_1_TG_C_HST_HI_GLIT_OFFSET = 12
        TG_HST_RAM_1_TG_C_HST_HI_GLIT_RESET = 0x0
        TG_HST_RAM_1_TG_C_HST_LO_GLIT = 0x2000
        TG_HST_RAM_1_TG_C_HST_LO_GLIT_OFFSET = 13
        TG_HST_RAM_1_TG_C_HST_LO_GLIT_RESET = 0x0
        TG_HST_RAM_1_TG_C_HST_HI_COMP = 0x4000
        TG_HST_RAM_1_TG_C_HST_HI_COMP_OFFSET = 14
        TG_HST_RAM_1_TG_C_HST_HI_COMP_RESET = 0x0
        TG_HST_RAM_1_TG_C_HST_LO_COMP = 0x8000
        TG_HST_RAM_1_TG_C_HST_LO_COMP_OFFSET = 15
        TG_HST_RAM_1_TG_C_HST_LO_COMP_RESET = 0x0
        TG_HST_RAM_1_TG_C_HST_FAIL = 0x10000
        TG_HST_RAM_1_TG_C_HST_FAIL_OFFSET = 16
        TG_HST_RAM_1_TG_C_HST_FAIL_RESET = 0x0
        TG_HST_RAM_1_TG_C_HST_STB = 0x20000
        TG_HST_RAM_1_TG_C_HST_STB_OFFSET = 17
        TG_HST_RAM_1_TG_C_HST_STB_RESET = 0x0
        TG_HST_RAM_1_TG_D_HST_HI_GLIT = 0x40000
        TG_HST_RAM_1_TG_D_HST_HI_GLIT_OFFSET = 18
        TG_HST_RAM_1_TG_D_HST_HI_GLIT_RESET = 0x0
        TG_HST_RAM_1_TG_D_HST_LO_GLIT = 0x80000
        TG_HST_RAM_1_TG_D_HST_LO_GLIT_OFFSET = 19
        TG_HST_RAM_1_TG_D_HST_LO_GLIT_RESET = 0x0
        TG_HST_RAM_1_TG_D_HST_HI_COMP = 0x100000
        TG_HST_RAM_1_TG_D_HST_HI_COMP_OFFSET = 20
        TG_HST_RAM_1_TG_D_HST_HI_COMP_RESET = 0x0
        TG_HST_RAM_1_TG_D_HST_LO_COMP = 0x200000
        TG_HST_RAM_1_TG_D_HST_LO_COMP_OFFSET = 21
        TG_HST_RAM_1_TG_D_HST_LO_COMP_RESET = 0x0
        TG_HST_RAM_1_TG_D_HST_FAIL = 0x400000
        TG_HST_RAM_1_TG_D_HST_FAIL_OFFSET = 22
        TG_HST_RAM_1_TG_D_HST_FAIL_RESET = 0x0
        TG_HST_RAM_1_TG_D_HST_STB = 0x800000
        TG_HST_RAM_1_TG_D_HST_STB_OFFSET = 23
        TG_HST_RAM_1_TG_D_HST_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_DRV_VRN_CAL_RAM_1
        TG_A_DRV_VRN_CAL_RAM_1 = 0x704000
        TG_A_DRV_VRN_CAL_RAM_1_TG_A_DRV_VRN_CAL_RAM = 0x3ff
        TG_A_DRV_VRN_CAL_RAM_1_TG_A_DRV_VRN_CAL_RAM_OFFSET = 0
        TG_A_DRV_VRN_CAL_RAM_1_TG_A_DRV_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_DRV_VRN_CAL_RAM_1
        TG_B_DRV_VRN_CAL_RAM_1 = 0x704400
        TG_B_DRV_VRN_CAL_RAM_1_TG_B_DRV_VRN_CAL_RAM = 0x3ff
        TG_B_DRV_VRN_CAL_RAM_1_TG_B_DRV_VRN_CAL_RAM_OFFSET = 0
        TG_B_DRV_VRN_CAL_RAM_1_TG_B_DRV_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_DRV_VRN_CAL_RAM_1
        TG_C_DRV_VRN_CAL_RAM_1 = 0x704800
        TG_C_DRV_VRN_CAL_RAM_1_TG_C_DRV_VRN_CAL_RAM = 0x3ff
        TG_C_DRV_VRN_CAL_RAM_1_TG_C_DRV_VRN_CAL_RAM_OFFSET = 0
        TG_C_DRV_VRN_CAL_RAM_1_TG_C_DRV_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_DRV_VRN_CAL_RAM_1
        TG_D_DRV_VRN_CAL_RAM_1 = 0x704c00
        TG_D_DRV_VRN_CAL_RAM_1_TG_D_DRV_VRN_CAL_RAM = 0x3ff
        TG_D_DRV_VRN_CAL_RAM_1_TG_D_DRV_VRN_CAL_RAM_OFFSET = 0
        TG_D_DRV_VRN_CAL_RAM_1_TG_D_DRV_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_EXP_VRN_CAL_RAM_1
        TG_A_EXP_VRN_CAL_RAM_1 = 0x705000
        TG_A_EXP_VRN_CAL_RAM_1_TG_A_EXP_VRN_CAL_RAM = 0x3ff
        TG_A_EXP_VRN_CAL_RAM_1_TG_A_EXP_VRN_CAL_RAM_OFFSET = 0
        TG_A_EXP_VRN_CAL_RAM_1_TG_A_EXP_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_EXP_VRN_CAL_RAM_1
        TG_B_EXP_VRN_CAL_RAM_1 = 0x705400
        TG_B_EXP_VRN_CAL_RAM_1_TG_B_EXP_VRN_CAL_RAM = 0x3ff
        TG_B_EXP_VRN_CAL_RAM_1_TG_B_EXP_VRN_CAL_RAM_OFFSET = 0
        TG_B_EXP_VRN_CAL_RAM_1_TG_B_EXP_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_EXP_VRN_CAL_RAM_1
        TG_C_EXP_VRN_CAL_RAM_1 = 0x705800
        TG_C_EXP_VRN_CAL_RAM_1_TG_C_EXP_VRN_CAL_RAM = 0x3ff
        TG_C_EXP_VRN_CAL_RAM_1_TG_C_EXP_VRN_CAL_RAM_OFFSET = 0
        TG_C_EXP_VRN_CAL_RAM_1_TG_C_EXP_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_EXP_VRN_CAL_RAM_1
        TG_D_EXP_VRN_CAL_RAM_1 = 0x705c00
        TG_D_EXP_VRN_CAL_RAM_1_TG_D_EXP_VRN_CAL_RAM = 0x3ff
        TG_D_EXP_VRN_CAL_RAM_1_TG_D_EXP_VRN_CAL_RAM_OFFSET = 0
        TG_D_EXP_VRN_CAL_RAM_1_TG_D_EXP_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE0_1
        TG_RAM_SPARE0_1 = 0x706000
        TG_RAM_SPARE0_1_TG_RAM_SPARE0 = 0x3ff
        TG_RAM_SPARE0_1_TG_RAM_SPARE0_OFFSET = 0
        TG_RAM_SPARE0_1_TG_RAM_SPARE0_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE1_1
        TG_RAM_SPARE1_1 = 0x706400
        TG_RAM_SPARE1_1_TG_RAM_SPARE1 = 0xff
        TG_RAM_SPARE1_1_TG_RAM_SPARE1_OFFSET = 0
        TG_RAM_SPARE1_1_TG_RAM_SPARE1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE2_1
        TG_RAM_SPARE2_1 = 0x706800
        TG_RAM_SPARE2_1_TG_RAM_SPARE2 = 0xff
        TG_RAM_SPARE2_1_TG_RAM_SPARE2_OFFSET = 0
        TG_RAM_SPARE2_1_TG_RAM_SPARE2_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE3_1
        TG_RAM_SPARE3_1 = 0x706c00
        TG_RAM_SPARE3_1_TG_RAM_SPARE3 = 0xff
        TG_RAM_SPARE3_1_TG_RAM_SPARE3_OFFSET = 0
        TG_RAM_SPARE3_1_TG_RAM_SPARE3_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE4_1
        TG_RAM_SPARE4_1 = 0x707000
        TG_RAM_SPARE4_1_TG_RAM_SPARE4 = 0xff
        TG_RAM_SPARE4_1_TG_RAM_SPARE4_OFFSET = 0
        TG_RAM_SPARE4_1_TG_RAM_SPARE4_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE5_1
        TG_RAM_SPARE5_1 = 0x707400
        TG_RAM_SPARE5_1_TG_RAM_SPARE5 = 0xff
        TG_RAM_SPARE5_1_TG_RAM_SPARE5_OFFSET = 0
        TG_RAM_SPARE5_1_TG_RAM_SPARE5_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE6_1
        TG_RAM_SPARE6_1 = 0x707800
        TG_RAM_SPARE6_1_TG_RAM_SPARE6 = 0xff
        TG_RAM_SPARE6_1_TG_RAM_SPARE6_OFFSET = 0
        TG_RAM_SPARE6_1_TG_RAM_SPARE6_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_RAM_SPARE7_1
        TG_RAM_SPARE7_1 = 0x707c00
        TG_RAM_SPARE7_1_TG_RAM_SPARE7 = 0xff
        TG_RAM_SPARE7_1_TG_RAM_SPARE7_OFFSET = 0
        TG_RAM_SPARE7_1_TG_RAM_SPARE7_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_ALL_VRN_CAL_RAM_1
        TG_ALL_VRN_CAL_RAM_1 = 0x708000
        TG_ALL_VRN_CAL_RAM_1_TG_ALL_VRN_CAL_RAM = 0x3ff
        TG_ALL_VRN_CAL_RAM_1_TG_ALL_VRN_CAL_RAM_OFFSET = 0
        TG_ALL_VRN_CAL_RAM_1_TG_ALL_VRN_CAL_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_LATE_FF_RAM_1
        TG_LATE_FF_RAM_1 = 0x714600
        TG_LATE_FF_RAM_1_TG_LATE_FF_RAM = 0xffffff
        TG_LATE_FF_RAM_1_TG_LATE_FF_RAM_OFFSET = 0
        TG_LATE_FF_RAM_1_TG_LATE_FF_RAM_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_DRV_DAT_1
        TG_A_FF_DRV_DAT_1 = 0x710000
        TG_A_FF_DRV_DAT_1_TG_A_FF_DRV_DAT = 0xf
        TG_A_FF_DRV_DAT_1_TG_A_FF_DRV_DAT_OFFSET = 0
        TG_A_FF_DRV_DAT_1_TG_A_FF_DRV_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_DRV_DAT_1
        TG_B_FF_DRV_DAT_1 = 0x710100
        TG_B_FF_DRV_DAT_1_TG_B_FF_DRV_DAT = 0xf
        TG_B_FF_DRV_DAT_1_TG_B_FF_DRV_DAT_OFFSET = 0
        TG_B_FF_DRV_DAT_1_TG_B_FF_DRV_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_DRV_DAT_1
        TG_C_FF_DRV_DAT_1 = 0x710200
        TG_C_FF_DRV_DAT_1_TG_C_FF_DRV_DAT = 0xf
        TG_C_FF_DRV_DAT_1_TG_C_FF_DRV_DAT_OFFSET = 0
        TG_C_FF_DRV_DAT_1_TG_C_FF_DRV_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_DRV_DAT_1
        TG_D_FF_DRV_DAT_1 = 0x710300
        TG_D_FF_DRV_DAT_1_TG_D_FF_DRV_DAT = 0xf
        TG_D_FF_DRV_DAT_1_TG_D_FF_DRV_DAT_OFFSET = 0
        TG_D_FF_DRV_DAT_1_TG_D_FF_DRV_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_EXP_DAT_1
        TG_A_FF_EXP_DAT_1 = 0x710400
        TG_A_FF_EXP_DAT_1_TG_A_FF_EXP_DAT = 0xff
        TG_A_FF_EXP_DAT_1_TG_A_FF_EXP_DAT_OFFSET = 0
        TG_A_FF_EXP_DAT_1_TG_A_FF_EXP_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_EXP_DAT_1
        TG_B_FF_EXP_DAT_1 = 0x710500
        TG_B_FF_EXP_DAT_1_TG_B_FF_EXP_DAT = 0xff
        TG_B_FF_EXP_DAT_1_TG_B_FF_EXP_DAT_OFFSET = 0
        TG_B_FF_EXP_DAT_1_TG_B_FF_EXP_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_EXP_DAT_1
        TG_C_FF_EXP_DAT_1 = 0x710600
        TG_C_FF_EXP_DAT_1_TG_C_FF_EXP_DAT = 0xff
        TG_C_FF_EXP_DAT_1_TG_C_FF_EXP_DAT_OFFSET = 0
        TG_C_FF_EXP_DAT_1_TG_C_FF_EXP_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_EXP_DAT_1
        TG_D_FF_EXP_DAT_1 = 0x710700
        TG_D_FF_EXP_DAT_1_TG_D_FF_EXP_DAT = 0xff
        TG_D_FF_EXP_DAT_1_TG_D_FF_EXP_DAT_OFFSET = 0
        TG_D_FF_EXP_DAT_1_TG_D_FF_EXP_DAT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_DRV_VRN_1
        TG_A_FF_DRV_VRN_1 = 0x714000
        TG_A_FF_DRV_VRN_1_TG_A_FF_DRV_VRN = 0xff
        TG_A_FF_DRV_VRN_1_TG_A_FF_DRV_VRN_OFFSET = 0
        TG_A_FF_DRV_VRN_1_TG_A_FF_DRV_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_DRV_VRN_1
        TG_B_FF_DRV_VRN_1 = 0x714080
        TG_B_FF_DRV_VRN_1_TG_B_FF_DRV_VRN = 0xff
        TG_B_FF_DRV_VRN_1_TG_B_FF_DRV_VRN_OFFSET = 0
        TG_B_FF_DRV_VRN_1_TG_B_FF_DRV_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_DRV_VRN_1
        TG_C_FF_DRV_VRN_1 = 0x714100
        TG_C_FF_DRV_VRN_1_TG_C_FF_DRV_VRN = 0xff
        TG_C_FF_DRV_VRN_1_TG_C_FF_DRV_VRN_OFFSET = 0
        TG_C_FF_DRV_VRN_1_TG_C_FF_DRV_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_DRV_VRN_1
        TG_D_FF_DRV_VRN_1 = 0x714180
        TG_D_FF_DRV_VRN_1_TG_D_FF_DRV_VRN = 0xff
        TG_D_FF_DRV_VRN_1_TG_D_FF_DRV_VRN_OFFSET = 0
        TG_D_FF_DRV_VRN_1_TG_D_FF_DRV_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_EXP_VRN_1
        TG_A_FF_EXP_VRN_1 = 0x714200
        TG_A_FF_EXP_VRN_1_TG_A_FF_EXP_VRN = 0xff
        TG_A_FF_EXP_VRN_1_TG_A_FF_EXP_VRN_OFFSET = 0
        TG_A_FF_EXP_VRN_1_TG_A_FF_EXP_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_EXP_VRN_1
        TG_B_FF_EXP_VRN_1 = 0x714280
        TG_B_FF_EXP_VRN_1_TG_B_FF_EXP_VRN = 0xff
        TG_B_FF_EXP_VRN_1_TG_B_FF_EXP_VRN_OFFSET = 0
        TG_B_FF_EXP_VRN_1_TG_B_FF_EXP_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_EXP_VRN_1
        TG_C_FF_EXP_VRN_1 = 0x714300
        TG_C_FF_EXP_VRN_1_TG_C_FF_EXP_VRN = 0xff
        TG_C_FF_EXP_VRN_1_TG_C_FF_EXP_VRN_OFFSET = 0
        TG_C_FF_EXP_VRN_1_TG_C_FF_EXP_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_EXP_VRN_1
        TG_D_FF_EXP_VRN_1 = 0x714380
        TG_D_FF_EXP_VRN_1_TG_D_FF_EXP_VRN = 0xff
        TG_D_FF_EXP_VRN_1_TG_D_FF_EXP_VRN_OFFSET = 0
        TG_D_FF_EXP_VRN_1_TG_D_FF_EXP_VRN_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_A_FF_STB_1
        TG_A_FF_STB_1 = 0x714400
        TG_A_FF_STB_1_TG_A_FF_STB = 0x3f
        TG_A_FF_STB_1_TG_A_FF_STB_OFFSET = 0
        TG_A_FF_STB_1_TG_A_FF_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_B_FF_STB_1
        TG_B_FF_STB_1 = 0x714480
        TG_B_FF_STB_1_TG_B_FF_STB = 0x3f
        TG_B_FF_STB_1_TG_B_FF_STB_OFFSET = 0
        TG_B_FF_STB_1_TG_B_FF_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_C_FF_STB_1
        TG_C_FF_STB_1 = 0x714500
        TG_C_FF_STB_1_TG_C_FF_STB = 0x3f
        TG_C_FF_STB_1_TG_C_FF_STB_OFFSET = 0
        TG_C_FF_STB_1_TG_C_FF_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_D_FF_STB_1
        TG_D_FF_STB_1 = 0x714580
        TG_D_FF_STB_1_TG_D_FF_STB = 0x3f
        TG_D_FF_STB_1_TG_D_FF_STB_OFFSET = 0
        TG_D_FF_STB_1_TG_D_FF_STB_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FAIL_MX_PF_1
        TG_FAIL_MX_PF_1 = 0x7000fc
        TG_FAIL_MX_PF_1_TG_FAIL_MX_PF = 0xf
        TG_FAIL_MX_PF_1_TG_FAIL_MX_PF_OFFSET = 0
        TG_FAIL_MX_PF_1_TG_FAIL_MX_PF_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_SW_CLK_SRC_1
        TG_SW_CLK_SRC_1 = 0x70010c
        TG_SW_CLK_SRC_1_TG_SW_CLK_SRC = 0x1
        TG_SW_CLK_SRC_1_TG_SW_CLK_SRC_OFFSET = 0
        TG_SW_CLK_SRC_1_TG_SW_CLK_SRC_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_MOD_1
        TG_CLK10_2P5_CAL_MOD_1 = 0x7000e0
        TG_CLK10_2P5_CAL_MOD_1_TG_CLK10_2P5_CAL_MOD = 0x1
        TG_CLK10_2P5_CAL_MOD_1_TG_CLK10_2P5_CAL_MOD_OFFSET = 0
        TG_CLK10_2P5_CAL_MOD_1_TG_CLK10_2P5_CAL_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_FMT_FAIL_MOD_1
        TG_FMT_FAIL_MOD_1 = 0x7000e4
        TG_FMT_FAIL_MOD_1_TG_A_FAIL_MOD = 0x3
        TG_FMT_FAIL_MOD_1_TG_A_FAIL_MOD_OFFSET = 0
        TG_FMT_FAIL_MOD_1_TG_A_FAIL_MOD_RESET = 0x0
        TG_FMT_FAIL_MOD_1_TG_B_FAIL_MOD = 0xc
        TG_FMT_FAIL_MOD_1_TG_B_FAIL_MOD_OFFSET = 2
        TG_FMT_FAIL_MOD_1_TG_B_FAIL_MOD_RESET = 0x0
        TG_FMT_FAIL_MOD_1_TG_C_FAIL_MOD = 0x30
        TG_FMT_FAIL_MOD_1_TG_C_FAIL_MOD_OFFSET = 4
        TG_FMT_FAIL_MOD_1_TG_C_FAIL_MOD_RESET = 0x0
        TG_FMT_FAIL_MOD_1_TG_D_FAIL_MOD = 0xc0
        TG_FMT_FAIL_MOD_1_TG_D_FAIL_MOD_OFFSET = 6
        TG_FMT_FAIL_MOD_1_TG_D_FAIL_MOD_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_VAL_1
        TG_CLK10_2P5_CAL_VAL_1 = 0x7000f8
        TG_CLK10_2P5_CAL_VAL_1_TG_CLK10_2P5_CAL_VAL = 0xfffff
        TG_CLK10_2P5_CAL_VAL_1_TG_CLK10_2P5_CAL_VAL_OFFSET = 0
        TG_CLK10_2P5_CAL_VAL_1_TG_CLK10_2P5_CAL_VAL_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_RDBK_1
        TG_CLK10_2P5_CAL_RDBK_1 = 0x71c010
        TG_CLK10_2P5_CAL_RDBK_1_TG_CLK10_2P5_CAL_RDBK = 0x1
        TG_CLK10_2P5_CAL_RDBK_1_TG_CLK10_2P5_CAL_RDBK_OFFSET = 0
        TG_CLK10_2P5_CAL_RDBK_1_TG_CLK10_2P5_CAL_RDBK_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_CNTR_1
        TG_CLK10_2P5_CAL_CNTR_1 = 0x7000f4
        TG_CLK10_2P5_CAL_CNTR_1_TG_CLK10_2P5_CAL_CNTR = 0xff
        TG_CLK10_2P5_CAL_CNTR_1_TG_CLK10_2P5_CAL_CNTR_OFFSET = 0
        TG_CLK10_2P5_CAL_CNTR_1_TG_CLK10_2P5_CAL_CNTR_RESET = 0x0
        # Definitions for OMNIH_OMNIH::TG_EVEN_ODD_CH_MX_MOD_1
        TG_EVEN_ODD_CH_MX_MOD_1 = 0x7000f0
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_IN_EN = 0x1
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_IN_EN_OFFSET = 0
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_IN_EN_RESET = 0x0
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_OUT_EN = 0x2
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_OUT_EN_OFFSET = 1
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_OUT_EN_RESET = 0x0
        TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_IN_EN = 0x4
        TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_IN_EN_OFFSET = 2
        TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_IN_EN_RESET = 0x0
        TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_OUT_EN = 0x8
        TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_OUT_EN_OFFSET = 3
        TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_OUT_EN_RESET = 0x0
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_TO_PAD_DIS = 0x10
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_TO_PAD_DIS_OFFSET = 4
        TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_TO_PAD_DIS_RESET = 0x0
        # Definitions for OMNIH_OMNIH::PG_MD_DDUT_1
        PG_MD_DDUT_1 = 0x780000
        PG_MD_DDUT_1_PG_MD_DDUT = 0xff
        PG_MD_DDUT_1_PG_MD_DDUT_OFFSET = 0
        PG_MD_DDUT_1_PG_MD_DDUT_RESET = 0x0
        # Definitions for OMNIH_OMNIH::PG_BLK_CNTR_SEL1_1
        PG_BLK_CNTR_SEL1_1 = 0x71c00c
        PG_BLK_CNTR_SEL1_1_PG_BLK_CNTR_SEL1 = 0x1f
        PG_BLK_CNTR_SEL1_1_PG_BLK_CNTR_SEL1_OFFSET = 0
        PG_BLK_CNTR_SEL1_1_PG_BLK_CNTR_SEL1_RESET = 0x0
        # Definitions for OMNIH_OMNIH::PG_BLK_FAIL_CFG0_1
        PG_BLK_FAIL_CFG0_1 = 0x71c024
        PG_BLK_FAIL_CFG0_1_PG_BLK_FAIL_CFG0 = 0xf
        PG_BLK_FAIL_CFG0_1_PG_BLK_FAIL_CFG0_OFFSET = 0
        PG_BLK_FAIL_CFG0_1_PG_BLK_FAIL_CFG0_RESET = 0x0
        # Definitions for OMNIH_OMNIH::PG_BLK_FAIL_CFG1_1
        PG_BLK_FAIL_CFG1_1 = 0x71c028
        PG_BLK_FAIL_CFG1_1_PG_BLK_FAIL_CFG1 = 0xf
        PG_BLK_FAIL_CFG1_1_PG_BLK_FAIL_CFG1_OFFSET = 0
        PG_BLK_FAIL_CFG1_1_PG_BLK_FAIL_CFG1_RESET = 0x0
