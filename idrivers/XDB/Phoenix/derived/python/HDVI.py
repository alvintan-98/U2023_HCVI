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
    class HDVI : #Hdvi
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_FPGAREVISION
        CSCHDVI_BI_FPGAREVISION = 0x0
        CSCHDVI_BI_FPGAREVISION_BITFIELD = 0xffffffff
        CSCHDVI_BI_FPGAREVISION_BITFIELD_OFFSET = 0
        CSCHDVI_BI_FPGAREVISION_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_FWREVISION
        CSCHDVI_BI_FWREVISION = 0x4
        CSCHDVI_BI_FWREVISION_BITFIELD = 0xffffffff
        CSCHDVI_BI_FWREVISION_BITFIELD_OFFSET = 0
        CSCHDVI_BI_FWREVISION_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RESET
        CSCHDVI_BI_RESET = 0x8
        CSCHDVI_BI_RESET_BITFIELD = 0xffffffff
        CSCHDVI_BI_RESET_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RESET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_PAGE
        CSCHDVI_BI_PAGE = 0x10
        CSCHDVI_BI_PAGE_BITFIELD = 0xffffffff
        CSCHDVI_BI_PAGE_BITFIELD_OFFSET = 0
        CSCHDVI_BI_PAGE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TALARMVALUE
        CSCHDVI_BI_TALARMVALUE = 0x18
        CSCHDVI_BI_TALARMVALUE_BITFIELD = 0xffffffff
        CSCHDVI_BI_TALARMVALUE_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TALARMVALUE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRIGGERENABLE
        CSCHDVI_BI_TRIGGERENABLE = 0x20
        CSCHDVI_BI_TRIGGERENABLE_BITFIELD = 0xffffffff
        CSCHDVI_BI_TRIGGERENABLE_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TRIGGERENABLE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_LBUSCLK
        CSCHDVI_BI_LBUSCLK = 0x38
        CSCHDVI_BI_LBUSCLK_BITFIELD = 0xffffffff
        CSCHDVI_BI_LBUSCLK_BITFIELD_OFFSET = 0
        CSCHDVI_BI_LBUSCLK_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_ALARMLATCH
        CSCHDVI_BI_ALARMLATCH = 0x40
        CSCHDVI_BI_ALARMLATCH_BITFIELD = 0xffffffff
        CSCHDVI_BI_ALARMLATCH_BITFIELD_OFFSET = 0
        CSCHDVI_BI_ALARMLATCH_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMHOSTBASEADDR
        CSCHDVI_BI_MMHOSTBASEADDR = 0x58
        CSCHDVI_BI_MMHOSTBASEADDR_BITFIELD = 0xffffffff
        CSCHDVI_BI_MMHOSTBASEADDR_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MMHOSTBASEADDR_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMHOSTDATASIZE
        CSCHDVI_BI_MMHOSTDATASIZE = 0x60
        CSCHDVI_BI_MMHOSTDATASIZE_BITFIELD = 0xffffffff
        CSCHDVI_BI_MMHOSTDATASIZE_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MMHOSTDATASIZE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMHOSTMSGBSE
        CSCHDVI_BI_MMHOSTMSGBSE = 0x68
        CSCHDVI_BI_MMHOSTMSGBSE_BITFIELD = 0xffffffff
        CSCHDVI_BI_MMHOSTMSGBSE_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MMHOSTMSGBSE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMMODECNTL
        CSCHDVI_BI_MMMODECNTL = 0x78
        CSCHDVI_BI_MMMODECNTL_BITFIELD = 0xffffffff
        CSCHDVI_BI_MMMODECNTL_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MMMODECNTL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MSTRSTATES
        CSCHDVI_BI_MSTRSTATES = 0x80
        CSCHDVI_BI_MSTRSTATES_BITFIELD = 0xffffffff
        CSCHDVI_BI_MSTRSTATES_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MSTRSTATES_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_ALARM
        CSCHDVI_BI_ALARM = 0x98
        CSCHDVI_BI_ALARM_BITFIELD = 0xffffffff
        CSCHDVI_BI_ALARM_BITFIELD_OFFSET = 0
        CSCHDVI_BI_ALARM_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG0
        CSCHDVI_BI_RTRIG0 = 0xa0
        CSCHDVI_BI_RTRIG0_BITFIELD = 0xffffffff
        CSCHDVI_BI_RTRIG0_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RTRIG0_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG1
        CSCHDVI_BI_RTRIG1 = 0xa4
        CSCHDVI_BI_RTRIG1_BITFIELD = 0xffffffff
        CSCHDVI_BI_RTRIG1_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RTRIG1_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG2
        CSCHDVI_BI_RTRIG2 = 0xa8
        CSCHDVI_BI_RTRIG2_BITFIELD = 0xffffffff
        CSCHDVI_BI_RTRIG2_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RTRIG2_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG3
        CSCHDVI_BI_RTRIG3 = 0xac
        CSCHDVI_BI_RTRIG3_BITFIELD = 0xffffffff
        CSCHDVI_BI_RTRIG3_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RTRIG3_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG4
        CSCHDVI_BI_RTRIG4 = 0xb0
        CSCHDVI_BI_RTRIG4_BITFIELD = 0xffffffff
        CSCHDVI_BI_RTRIG4_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RTRIG4_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG5
        CSCHDVI_BI_RTRIG5 = 0xb4
        CSCHDVI_BI_RTRIG5_BITFIELD = 0xffffffff
        CSCHDVI_BI_RTRIG5_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RTRIG5_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG6
        CSCHDVI_BI_RTRIG6 = 0xb8
        CSCHDVI_BI_RTRIG6_BITFIELD = 0xffffffff
        CSCHDVI_BI_RTRIG6_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RTRIG6_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG7
        CSCHDVI_BI_RTRIG7 = 0xbc
        CSCHDVI_BI_RTRIG7_BITFIELD = 0xffffffff
        CSCHDVI_BI_RTRIG7_BITFIELD_OFFSET = 0
        CSCHDVI_BI_RTRIG7_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRGWRDLY
        CSCHDVI_BI_TRGWRDLY = 0xe0
        CSCHDVI_BI_TRGWRDLY_BITFIELD = 0xffffffff
        CSCHDVI_BI_TRGWRDLY_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TRGWRDLY_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRGRDDLY
        CSCHDVI_BI_TRGRDDLY = 0xe8
        CSCHDVI_BI_TRGRDDLY_BITFIELD = 0xffffffff
        CSCHDVI_BI_TRGRDDLY_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TRGRDDLY_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRIGDLY
        CSCHDVI_BI_TRIGDLY = 0xf0
        CSCHDVI_BI_TRIGDLY_BITFIELD = 0xffffffff
        CSCHDVI_BI_TRIGDLY_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TRIGDLY_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRIGINSTRRATE
        CSCHDVI_BI_TRIGINSTRRATE = 0xf8
        CSCHDVI_BI_TRIGINSTRRATE_BITFIELD = 0xffffffff
        CSCHDVI_BI_TRIGINSTRRATE_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TRIGINSTRRATE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_FIFODEPTH
        CSCHDVI_BI_FIFODEPTH = 0x100
        CSCHDVI_BI_FIFODEPTH_BITFIELD = 0xffffffff
        CSCHDVI_BI_FIFODEPTH_BITFIELD_OFFSET = 0
        CSCHDVI_BI_FIFODEPTH_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_BURSTSTART
        CSCHDVI_BI_BURSTSTART = 0x108
        CSCHDVI_BI_BURSTSTART_BITFIELD = 0xffffffff
        CSCHDVI_BI_BURSTSTART_BITFIELD_OFFSET = 0
        CSCHDVI_BI_BURSTSTART_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_BURSTCOUNTREQUEST
        CSCHDVI_BI_BURSTCOUNTREQUEST = 0x110
        CSCHDVI_BI_BURSTCOUNTREQUEST_BITFIELD = 0xffffffff
        CSCHDVI_BI_BURSTCOUNTREQUEST_BITFIELD_OFFSET = 0
        CSCHDVI_BI_BURSTCOUNTREQUEST_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_BURSTCOUNTEND
        CSCHDVI_BI_BURSTCOUNTEND = 0x118
        CSCHDVI_BI_BURSTCOUNTEND_BITFIELD = 0xffffffff
        CSCHDVI_BI_BURSTCOUNTEND_BITFIELD_OFFSET = 0
        CSCHDVI_BI_BURSTCOUNTEND_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_BURSTRDMOD
        CSCHDVI_BI_BURSTRDMOD = 0x120
        CSCHDVI_BI_BURSTRDMOD_BITFIELD = 0xffffffff
        CSCHDVI_BI_BURSTRDMOD_BITFIELD_OFFSET = 0
        CSCHDVI_BI_BURSTRDMOD_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_PECNTRRD
        CSCHDVI_BI_PECNTRRD = 0x128
        CSCHDVI_BI_PECNTRRD_BITFIELD = 0xffffffff
        CSCHDVI_BI_PECNTRRD_BITFIELD_OFFSET = 0
        CSCHDVI_BI_PECNTRRD_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_CALBUSRLY
        CSCHDVI_BI_CALBUSRLY = 0x130
        CSCHDVI_BI_CALBUSRLY_BITFIELD = 0xffffffff
        CSCHDVI_BI_CALBUSRLY_BITFIELD_OFFSET = 0
        CSCHDVI_BI_CALBUSRLY_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_SCOPEMUXA
        CSCHDVI_BI_SCOPEMUXA = 0x138
        CSCHDVI_BI_SCOPEMUXA_BITFIELD = 0xffffffff
        CSCHDVI_BI_SCOPEMUXA_BITFIELD_OFFSET = 0
        CSCHDVI_BI_SCOPEMUXA_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_SCOPEMUXB
        CSCHDVI_BI_SCOPEMUXB = 0x140
        CSCHDVI_BI_SCOPEMUXB_BITFIELD = 0xffffffff
        CSCHDVI_BI_SCOPEMUXB_BITFIELD_OFFSET = 0
        CSCHDVI_BI_SCOPEMUXB_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRIGOUTSELGEN
        CSCHDVI_BI_TRIGOUTSELGEN = 0x148
        CSCHDVI_BI_TRIGOUTSELGEN_BITFIELD = 0xffffffff
        CSCHDVI_BI_TRIGOUTSELGEN_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TRIGOUTSELGEN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_XXXXXXXX
        CSCHDVI_BI_XXXXXXXX = 0x150
        CSCHDVI_BI_XXXXXXXX_BITFIELD = 0xffffffff
        CSCHDVI_BI_XXXXXXXX_BITFIELD_OFFSET = 0
        CSCHDVI_BI_XXXXXXXX_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MODREVISION
        CSCHDVI_BI_MODREVISION = 0x158
        CSCHDVI_BI_MODREVISION_BITFIELD = 0xffffffff
        CSCHDVI_BI_MODREVISION_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MODREVISION_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_INSTFDTA
        CSCHDVI_BI_INSTFDTA = 0x160
        CSCHDVI_BI_INSTFDTA_BITFIELD = 0xffffffff
        CSCHDVI_BI_INSTFDTA_BITFIELD_OFFSET = 0
        CSCHDVI_BI_INSTFDTA_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_INSTFCNT
        CSCHDVI_BI_INSTFCNT = 0x168
        CSCHDVI_BI_INSTFCNT_BITFIELD = 0xffffffff
        CSCHDVI_BI_INSTFCNT_BITFIELD_OFFSET = 0
        CSCHDVI_BI_INSTFCNT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_INSTFCCC
        CSCHDVI_BI_INSTFCCC = 0x170
        CSCHDVI_BI_INSTFCCC_BITFIELD = 0xffffffff
        CSCHDVI_BI_INSTFCCC_BITFIELD_OFFSET = 0
        CSCHDVI_BI_INSTFCCC_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMSTADD
        CSCHDVI_BI_MMSTADD = 0x178
        CSCHDVI_BI_MMSTADD_BITFIELD = 0xffffffff
        CSCHDVI_BI_MMSTADD_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MMSTADD_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMSPADD
        CSCHDVI_BI_MMSPADD = 0x180
        CSCHDVI_BI_MMSPADD_BITFIELD = 0xffffffff
        CSCHDVI_BI_MMSPADD_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MMSPADD_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMID
        CSCHDVI_BI_MMID = 0x188
        CSCHDVI_BI_MMID_BITFIELD = 0xffffffff
        CSCHDVI_BI_MMID_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MMID_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_DPIN96ID
        CSCHDVI_BI_DPIN96ID = 0x190
        CSCHDVI_BI_DPIN96ID_BITFIELD = 0xffffffff
        CSCHDVI_BI_DPIN96ID_BITFIELD_OFFSET = 0
        CSCHDVI_BI_DPIN96ID_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_FAILSTAT
        CSCHDVI_BI_FAILSTAT = 0x198
        CSCHDVI_BI_FAILSTAT_BITFIELD = 0xffffffff
        CSCHDVI_BI_FAILSTAT_BITFIELD_OFFSET = 0
        CSCHDVI_BI_FAILSTAT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_NULLVEC
        CSCHDVI_BI_NULLVEC = 0x1a0
        CSCHDVI_BI_NULLVEC_BITFIELD = 0xffffffff
        CSCHDVI_BI_NULLVEC_BITFIELD_OFFSET = 0
        CSCHDVI_BI_NULLVEC_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TIMER1
        CSCHDVI_BI_TIMER1 = 0x1a4
        CSCHDVI_BI_TIMER1_BITFIELD = 0xffffffff
        CSCHDVI_BI_TIMER1_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TIMER1_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_TIMER2
        CSCHDVI_BI_TIMER2 = 0x1a8
        CSCHDVI_BI_TIMER2_BITFIELD = 0xffffffff
        CSCHDVI_BI_TIMER2_BITFIELD_OFFSET = 0
        CSCHDVI_BI_TIMER2_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MASTERPHYSADDR
        CSCHDVI_BI_MASTERPHYSADDR = 0x1c0
        CSCHDVI_BI_MASTERPHYSADDR_BITFIELD = 0xffffffff
        CSCHDVI_BI_MASTERPHYSADDR_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MASTERPHYSADDR_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MASTERCURRADDR
        CSCHDVI_BI_MASTERCURRADDR = 0x1c4
        CSCHDVI_BI_MASTERCURRADDR_BITFIELD = 0xffffffff
        CSCHDVI_BI_MASTERCURRADDR_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MASTERCURRADDR_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MASTERMODECSR0
        CSCHDVI_BI_MASTERMODECSR0 = 0x1c8
        CSCHDVI_BI_MASTERMODECSR0_BITFIELD = 0xffffffff
        CSCHDVI_BI_MASTERMODECSR0_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MASTERMODECSR0_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_MASTERMODECRC32
        CSCHDVI_BI_MASTERMODECRC32 = 0x1cc
        CSCHDVI_BI_MASTERMODECRC32_BITFIELD = 0xffffffff
        CSCHDVI_BI_MASTERMODECRC32_BITFIELD_OFFSET = 0
        CSCHDVI_BI_MASTERMODECRC32_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_JTAGCSR
        CSCHDVI_BI_JTAGCSR = 0x1e0
        CSCHDVI_BI_JTAGCSR_BITFIELD = 0xffffffff
        CSCHDVI_BI_JTAGCSR_BITFIELD_OFFSET = 0
        CSCHDVI_BI_JTAGCSR_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_IC2BIINT
        CSCHDVI_BI_IC2BIINT = 0x1e4
        CSCHDVI_BI_IC2BIINT_BITFIELD = 0xffffffff
        CSCHDVI_BI_IC2BIINT_BITFIELD_OFFSET = 0
        CSCHDVI_BI_IC2BIINT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_BISTAT
        CSCHDVI_BI_BISTAT = 0x1e8
        CSCHDVI_BI_BISTAT_BITFIELD = 0xffffffff
        CSCHDVI_BI_BISTAT_BITFIELD_OFFSET = 0
        CSCHDVI_BI_BISTAT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_BI_DMACOUNT
        CSCHDVI_BI_DMACOUNT = 0x1f0
        CSCHDVI_BI_DMACOUNT_BITFIELD = 0xffffffff
        CSCHDVI_BI_DMACOUNT_BITFIELD_OFFSET = 0
        CSCHDVI_BI_DMACOUNT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_FPGAREVISION
        CSCHDVI_IC_FPGAREVISION = 0x800000
        CSCHDVI_IC_FPGAREVISION_BITFIELD = 0xffffffff
        CSCHDVI_IC_FPGAREVISION_BITFIELD_OFFSET = 0
        CSCHDVI_IC_FPGAREVISION_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_FPGABUILDDATE
        CSCHDVI_IC_FPGABUILDDATE = 0x800004
        CSCHDVI_IC_FPGABUILDDATE_BITFIELD = 0xffffffff
        CSCHDVI_IC_FPGABUILDDATE_BITFIELD_OFFSET = 0
        CSCHDVI_IC_FPGABUILDDATE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_MEMORYBANKSELECT
        CSCHDVI_IC_MEMORYBANKSELECT = 0x800008
        CSCHDVI_IC_MEMORYBANKSELECT_BITFIELD = 0xffffffff
        CSCHDVI_IC_MEMORYBANKSELECT_BITFIELD_OFFSET = 0
        CSCHDVI_IC_MEMORYBANKSELECT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_ICSTATUS
        CSCHDVI_IC_ICSTATUS = 0x800010
        CSCHDVI_IC_ICSTATUS_BITFIELD = 0xffffffff
        CSCHDVI_IC_ICSTATUS_BITFIELD_OFFSET = 0
        CSCHDVI_IC_ICSTATUS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_ICSTATUS2
        CSCHDVI_IC_ICSTATUS2 = 0x800014
        CSCHDVI_IC_ICSTATUS2_BITFIELD = 0xffffffff
        CSCHDVI_IC_ICSTATUS2_BITFIELD_OFFSET = 0
        CSCHDVI_IC_ICSTATUS2_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_CALRELAYS
        CSCHDVI_IC_CALRELAYS = 0x800020
        CSCHDVI_IC_CALRELAYS_BITFIELD = 0xffffffff
        CSCHDVI_IC_CALRELAYS_BITFIELD_OFFSET = 0
        CSCHDVI_IC_CALRELAYS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_CALLOAD
        CSCHDVI_IC_CALLOAD = 0x800024
        CSCHDVI_IC_CALLOAD_BITFIELD = 0xffffffff
        CSCHDVI_IC_CALLOAD_BITFIELD_OFFSET = 0
        CSCHDVI_IC_CALLOAD_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GANGRELAYS
        CSCHDVI_IC_GANGRELAYS = 0x800028
        CSCHDVI_IC_GANGRELAYS_BITFIELD = 0xffffffff
        CSCHDVI_IC_GANGRELAYS_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GANGRELAYS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VOLTAGECLAMPS
        CSCHDVI_VIS_VOLTAGECLAMPS = 0x801000
        CSCHDVI_VIS_VOLTAGECLAMPS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_VOLTAGECLAMPS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_VOLTAGECLAMPS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASUREMENTUNIT
        CSCHDVI_VIS_MEASUREMENTUNIT = 0x801004
        CSCHDVI_VIS_MEASUREMENTUNIT_BITFIELD = 0xffffffff
        CSCHDVI_VIS_MEASUREMENTUNIT_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_MEASUREMENTUNIT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_CMRRADJUST
        CSCHDVI_VIS_CMRRADJUST = 0x801008
        CSCHDVI_VIS_CMRRADJUST_BITFIELD = 0xffffffff
        CSCHDVI_VIS_CMRRADJUST_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_CMRRADJUST_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_FORCEVOLTAGE
        CSCHDVI_VIS_FORCEVOLTAGE = 0x80100c
        CSCHDVI_VIS_FORCEVOLTAGE_BITFIELD = 0xffffffff
        CSCHDVI_VIS_FORCEVOLTAGE_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_FORCEVOLTAGE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MONITORFEEDBACK
        CSCHDVI_VIS_MONITORFEEDBACK = 0x801010
        CSCHDVI_VIS_MONITORFEEDBACK_BITFIELD = 0xffffffff
        CSCHDVI_VIS_MONITORFEEDBACK_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_MONITORFEEDBACK_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MODE
        CSCHDVI_VIS_MODE = 0x801014
        CSCHDVI_VIS_MODE_BITFIELD = 0xffffffff
        CSCHDVI_VIS_MODE_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_MODE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_FORCESENCE
        CSCHDVI_VIS_FORCESENCE = 0x801018
        CSCHDVI_VIS_FORCESENCE_BITFIELD = 0xffffffff
        CSCHDVI_VIS_FORCESENCE_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_FORCESENCE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_SLEWRATEOPTIONS
        CSCHDVI_VIS_SLEWRATEOPTIONS = 0x80101c
        CSCHDVI_VIS_SLEWRATEOPTIONS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_SLEWRATEOPTIONS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_SLEWRATEOPTIONS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_DACCALUPPERBITS
        CSCHDVI_VIS_DACCALUPPERBITS = 0x801020
        CSCHDVI_VIS_DACCALUPPERBITS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_DACCALUPPERBITS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_DACCALUPPERBITS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_DACCALMIDDLEBITS
        CSCHDVI_VIS_DACCALMIDDLEBITS = 0x801024
        CSCHDVI_VIS_DACCALMIDDLEBITS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_DACCALMIDDLEBITS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_DACCALMIDDLEBITS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_KELVINCLAMPALARMS
        CSCHDVI_VIS_KELVINCLAMPALARMS = 0x801028
        CSCHDVI_VIS_KELVINCLAMPALARMS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_KELVINCLAMPALARMS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_KELVINCLAMPALARMS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_TEMPERATUREALARM
        CSCHDVI_VIS_TEMPERATUREALARM = 0x80102c
        CSCHDVI_VIS_TEMPERATUREALARM_BITFIELD = 0xffffffff
        CSCHDVI_VIS_TEMPERATUREALARM_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_TEMPERATUREALARM_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ALARMCONTROL
        CSCHDVI_VIS_ALARMCONTROL = 0x801030
        CSCHDVI_VIS_ALARMCONTROL_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ALARMCONTROL_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ALARMCONTROL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_EXTDACGAIN
        CSCHDVI_VIS_EXTDACGAIN = 0x801034
        CSCHDVI_VIS_EXTDACGAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_EXTDACGAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_EXTDACGAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LU_ADCOFFSET
        CSCHDVI_VIS_LU_ADCOFFSET = 0x801038
        CSCHDVI_VIS_LU_ADCOFFSET_BITFIELD = 0xffffffff
        CSCHDVI_VIS_LU_ADCOFFSET_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_LU_ADCOFFSET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LU_ADCGAIN
        CSCHDVI_VIS_LU_ADCGAIN = 0x80103c
        CSCHDVI_VIS_LU_ADCGAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_LU_ADCGAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_LU_ADCGAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACRANGESEL
        CSCHDVI_VIS_RTDACRANGESEL = 0x801040
        CSCHDVI_VIS_RTDACRANGESEL_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACRANGESEL_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACRANGESEL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ADDERSTARTADDR
        CSCHDVI_VIS_ADDERSTARTADDR = 0x801044
        CSCHDVI_VIS_ADDERSTARTADDR_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ADDERSTARTADDR_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ADDERSTARTADDR_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ADDERINCADDR
        CSCHDVI_VIS_ADDERINCADDR = 0x801048
        CSCHDVI_VIS_ADDERINCADDR_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ADDERINCADDR_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ADDERINCADDR_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACCONTROL
        CSCHDVI_VIS_RTDACCONTROL = 0x80104c
        CSCHDVI_VIS_RTDACCONTROL_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACCONTROL_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACCONTROL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACLEVEL
        CSCHDVI_VIS_RTDACLEVEL = 0x801050
        CSCHDVI_VIS_RTDACLEVEL_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACLEVEL_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACLEVEL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDELTA
        CSCHDVI_VIS_RTDELTA = 0x801054
        CSCHDVI_VIS_RTDELTA_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDELTA_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDELTA_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE0VALUE
        CSCHDVI_VIS_RTDACFORCE0VALUE = 0x801058
        CSCHDVI_VIS_RTDACFORCE0VALUE_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACFORCE0VALUE_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACFORCE0VALUE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE1VALUE
        CSCHDVI_VIS_RTDACFORCE1VALUE = 0x80105c
        CSCHDVI_VIS_RTDACFORCE1VALUE_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACFORCE1VALUE_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACFORCE1VALUE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSOURCE
        CSCHDVI_VIS_ICLSOURCE = 0x801060
        CSCHDVI_VIS_ICLSOURCE_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ICLSOURCE_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ICLSOURCE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSINK
        CSCHDVI_VIS_ICLSINK = 0x801064
        CSCHDVI_VIS_ICLSINK_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ICLSINK_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ICLSINK_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSOURCE
        CSCHDVI_VIS_VCLSOURCE = 0x801068
        CSCHDVI_VIS_VCLSOURCE_BITFIELD = 0xffffffff
        CSCHDVI_VIS_VCLSOURCE_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_VCLSOURCE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSINK
        CSCHDVI_VIS_VCLSINK = 0x80106c
        CSCHDVI_VIS_VCLSINK_BITFIELD = 0xffffffff
        CSCHDVI_VIS_VCLSINK_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_VCLSINK_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACCALUPPERBITS
        CSCHDVI_VIS_RTDACCALUPPERBITS = 0x801070
        CSCHDVI_VIS_RTDACCALUPPERBITS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACCALUPPERBITS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACCALUPPERBITS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACCALMIDDLEBITS
        CSCHDVI_VIS_RTDACCALMIDDLEBITS = 0x801074
        CSCHDVI_VIS_RTDACCALMIDDLEBITS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACCALMIDDLEBITS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACCALMIDDLEBITS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VMID
        CSCHDVI_VIS_VMID = 0x801078
        CSCHDVI_VIS_VMID_BITFIELD = 0xffffffff
        CSCHDVI_VIS_VMID_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_VMID_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_DIEID
        CSCHDVI_VIS_DIEID = 0x80107c
        CSCHDVI_VIS_DIEID_BITFIELD = 0xffffffff
        CSCHDVI_VIS_DIEID_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_DIEID_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE0OFFSET
        CSCHDVI_VIS_RTDACFORCE0OFFSET = 0x801080
        CSCHDVI_VIS_RTDACFORCE0OFFSET_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACFORCE0OFFSET_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACFORCE0OFFSET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE1OFFSET
        CSCHDVI_VIS_RTDACFORCE1OFFSET = 0x801084
        CSCHDVI_VIS_RTDACFORCE1OFFSET_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACFORCE1OFFSET_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACFORCE1OFFSET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE0GAIN
        CSCHDVI_VIS_RTDACFORCE0GAIN = 0x801088
        CSCHDVI_VIS_RTDACFORCE0GAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACFORCE0GAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACFORCE0GAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE1GAIN
        CSCHDVI_VIS_RTDACFORCE1GAIN = 0x80108c
        CSCHDVI_VIS_RTDACFORCE1GAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RTDACFORCE1GAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RTDACFORCE1GAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSOURCEOFFSET
        CSCHDVI_VIS_ICLSOURCEOFFSET = 0x801090
        CSCHDVI_VIS_ICLSOURCEOFFSET_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ICLSOURCEOFFSET_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ICLSOURCEOFFSET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSOURCEGAIN
        CSCHDVI_VIS_ICLSOURCEGAIN = 0x801094
        CSCHDVI_VIS_ICLSOURCEGAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ICLSOURCEGAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ICLSOURCEGAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSINKOFFSET
        CSCHDVI_VIS_ICLSINKOFFSET = 0x801098
        CSCHDVI_VIS_ICLSINKOFFSET_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ICLSINKOFFSET_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ICLSINKOFFSET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSINKGAIN
        CSCHDVI_VIS_ICLSINKGAIN = 0x80109c
        CSCHDVI_VIS_ICLSINKGAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ICLSINKGAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ICLSINKGAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSOURCEOFFSET
        CSCHDVI_VIS_VCLSOURCEOFFSET = 0x8010a0
        CSCHDVI_VIS_VCLSOURCEOFFSET_BITFIELD = 0xffffffff
        CSCHDVI_VIS_VCLSOURCEOFFSET_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_VCLSOURCEOFFSET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSOURCEGAIN
        CSCHDVI_VIS_VCLSOURCEGAIN = 0x8010a4
        CSCHDVI_VIS_VCLSOURCEGAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_VCLSOURCEGAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_VCLSOURCEGAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSINKOFFSET
        CSCHDVI_VIS_VCLSINKOFFSET = 0x8010a8
        CSCHDVI_VIS_VCLSINKOFFSET_BITFIELD = 0xffffffff
        CSCHDVI_VIS_VCLSINKOFFSET_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_VCLSINKOFFSET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSINKGAIN
        CSCHDVI_VIS_VCLSINKGAIN = 0x8010ac
        CSCHDVI_VIS_VCLSINKGAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_VCLSINKGAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_VCLSINKGAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LU_PASOFFSET
        CSCHDVI_VIS_LU_PASOFFSET = 0x8010c0
        CSCHDVI_VIS_LU_PASOFFSET_BITFIELD = 0xffffffff
        CSCHDVI_VIS_LU_PASOFFSET_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_LU_PASOFFSET_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LU_PASGAIN
        CSCHDVI_VIS_LU_PASGAIN = 0x8010c4
        CSCHDVI_VIS_LU_PASGAIN_BITFIELD = 0xffffffff
        CSCHDVI_VIS_LU_PASGAIN_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_LU_PASGAIN_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_STARTMEASUREMENT
        CSCHDVI_VIS_STARTMEASUREMENT = 0x8010c8
        CSCHDVI_VIS_STARTMEASUREMENT_BITFIELD = 0xffffffff
        CSCHDVI_VIS_STARTMEASUREMENT_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_STARTMEASUREMENT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_TESTCOMMAND
        CSCHDVI_VIS_TESTCOMMAND = 0x8010cc
        CSCHDVI_VIS_TESTCOMMAND_BITFIELD = 0xffffffff
        CSCHDVI_VIS_TESTCOMMAND_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_TESTCOMMAND_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASUREDVALUELOW
        CSCHDVI_VIS_MEASUREDVALUELOW = 0x8010d0
        CSCHDVI_VIS_MEASUREDVALUELOW_BITFIELD = 0xffffffff
        CSCHDVI_VIS_MEASUREDVALUELOW_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_MEASUREDVALUELOW_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASUREDVALUEHIGH
        CSCHDVI_VIS_MEASUREDVALUEHIGH = 0x8010d4
        CSCHDVI_VIS_MEASUREDVALUEHIGH_BITFIELD = 0xffffffff
        CSCHDVI_VIS_MEASUREDVALUEHIGH_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_MEASUREDVALUEHIGH_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RELAYS
        CSCHDVI_VIS_RELAYS = 0x8010d8
        CSCHDVI_VIS_RELAYS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_RELAYS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_RELAYS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASBUFPOINTER
        CSCHDVI_VIS_MEASBUFPOINTER = 0x8010dc
        CSCHDVI_VIS_MEASBUFPOINTER_BITFIELD = 0xffffffff
        CSCHDVI_VIS_MEASBUFPOINTER_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_MEASBUFPOINTER_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_WAVEBUFPOINTER
        CSCHDVI_VIS_WAVEBUFPOINTER = 0x8010e0
        CSCHDVI_VIS_WAVEBUFPOINTER_BITFIELD = 0xffffffff
        CSCHDVI_VIS_WAVEBUFPOINTER_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_WAVEBUFPOINTER_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_WAVEBUFSTART
        CSCHDVI_VIS_WAVEBUFSTART = 0x8010e4
        CSCHDVI_VIS_WAVEBUFSTART_BITFIELD = 0xffffffff
        CSCHDVI_VIS_WAVEBUFSTART_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_WAVEBUFSTART_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_WAVEBUFEND
        CSCHDVI_VIS_WAVEBUFEND = 0x8010e8
        CSCHDVI_VIS_WAVEBUFEND_BITFIELD = 0xffffffff
        CSCHDVI_VIS_WAVEBUFEND_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_WAVEBUFEND_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_EVENTS
        CSCHDVI_VIS_EVENTS = 0x8010ec
        CSCHDVI_VIS_EVENTS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_EVENTS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_EVENTS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT0_RO
        CSCHDVI_IC_GROUP_VISSELECT0_RO = 0x8010f0
        CSCHDVI_IC_GROUP_VISSELECT0_RO_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_VISSELECT0_RO_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_VISSELECT0_RO_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT32_RO
        CSCHDVI_IC_GROUP_VISSELECT32_RO = 0x8010f4
        CSCHDVI_IC_GROUP_VISSELECT32_RO_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_VISSELECT32_RO_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_VISSELECT32_RO_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT64_RO
        CSCHDVI_IC_GROUP_VISSELECT64_RO = 0x8010f8
        CSCHDVI_IC_GROUP_VISSELECT64_RO_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_VISSELECT64_RO_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_VISSELECT64_RO_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_EVENTSTATUS
        CSCHDVI_VIS_EVENTSTATUS = 0x8010fc
        CSCHDVI_VIS_EVENTSTATUS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_EVENTSTATUS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_EVENTSTATUS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ALARMSTATUS
        CSCHDVI_VIS_ALARMSTATUS = 0x801100
        CSCHDVI_VIS_ALARMSTATUS_BITFIELD = 0xffffffff
        CSCHDVI_VIS_ALARMSTATUS_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_ALARMSTATUS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LM_TEMPERATURE
        CSCHDVI_VIS_LM_TEMPERATURE = 0x801104
        CSCHDVI_VIS_LM_TEMPERATURE_BITFIELD = 0xffffffff
        CSCHDVI_VIS_LM_TEMPERATURE_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_LM_TEMPERATURE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_DACCORRECTION
        CSCHDVI_VIS_DACCORRECTION = 0x80111c
        CSCHDVI_VIS_DACCORRECTION_BITFIELD = 0xffffffff
        CSCHDVI_VIS_DACCORRECTION_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_DACCORRECTION_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASUREMENT_CONFIG
        CSCHDVI_VIS_MEASUREMENT_CONFIG = 0x801150
        CSCHDVI_VIS_MEASUREMENT_CONFIG_BITFIELD = 0xffffffff
        CSCHDVI_VIS_MEASUREMENT_CONFIG_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_MEASUREMENT_CONFIG_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_TEMP_ALARM_CONTROL
        CSCHDVI_TEMP_ALARM_CONTROL = 0x801154
        CSCHDVI_TEMP_ALARM_CONTROL_BITFIELD = 0xffffffff
        CSCHDVI_TEMP_ALARM_CONTROL_BITFIELD_OFFSET = 0
        CSCHDVI_TEMP_ALARM_CONTROL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASBUFCONTROL
        CSCHDVI_VIS_MEASBUFCONTROL = 0x801158
        CSCHDVI_VIS_MEASBUFCONTROL_BITFIELD = 0xffffffff
        CSCHDVI_VIS_MEASBUFCONTROL_BITFIELD_OFFSET = 0
        CSCHDVI_VIS_MEASBUFCONTROL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_MMODE
        CSCHDVI_PAS_MMODE = 0x802004
        CSCHDVI_PAS_MMODE_BITFIELD = 0xffffffff
        CSCHDVI_PAS_MMODE_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_MMODE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_SWTRIGGER
        CSCHDVI_PAS_SWTRIGGER = 0x802008
        CSCHDVI_PAS_SWTRIGGER_BITFIELD = 0xffffffff
        CSCHDVI_PAS_SWTRIGGER_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_SWTRIGGER_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_TESTLED
        CSCHDVI_PAS_TESTLED = 0x80200c
        CSCHDVI_PAS_TESTLED_BITFIELD = 0xffffffff
        CSCHDVI_PAS_TESTLED_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_TESTLED_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_REVISION
        CSCHDVI_PAS_REVISION = 0x802010
        CSCHDVI_PAS_REVISION_BITFIELD = 0xffffffff
        CSCHDVI_PAS_REVISION_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_REVISION_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_MODULEMEMORY
        CSCHDVI_PAS_MODULEMEMORY = 0x802014
        CSCHDVI_PAS_MODULEMEMORY_BITFIELD = 0xffffffff
        CSCHDVI_PAS_MODULEMEMORY_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_MODULEMEMORY_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_STARTADDRESS
        CSCHDVI_PAS_STARTADDRESS = 0x802018
        CSCHDVI_PAS_STARTADDRESS_BITFIELD = 0xffffffff
        CSCHDVI_PAS_STARTADDRESS_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_STARTADDRESS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_ENDADDRESS
        CSCHDVI_PAS_ENDADDRESS = 0x80201c
        CSCHDVI_PAS_ENDADDRESS_BITFIELD = 0xffffffff
        CSCHDVI_PAS_ENDADDRESS_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_ENDADDRESS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_ADDRESSCOUNTER
        CSCHDVI_PAS_ADDRESSCOUNTER = 0x802020
        CSCHDVI_PAS_ADDRESSCOUNTER_BITFIELD = 0xffffffff
        CSCHDVI_PAS_ADDRESSCOUNTER_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_ADDRESSCOUNTER_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_TRIGGERCLOCKSELECT
        CSCHDVI_PAS_TRIGGERCLOCKSELECT = 0x802024
        CSCHDVI_PAS_TRIGGERCLOCKSELECT_BITFIELD = 0xffffffff
        CSCHDVI_PAS_TRIGGERCLOCKSELECT_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_TRIGGERCLOCKSELECT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_DAC
        CSCHDVI_PAS_DAC = 0x802028
        CSCHDVI_PAS_DAC_BITFIELD = 0xffffffff
        CSCHDVI_PAS_DAC_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_DAC_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_RANGE
        CSCHDVI_PAS_RANGE = 0x80202c
        CSCHDVI_PAS_RANGE_BITFIELD = 0xffffffff
        CSCHDVI_PAS_RANGE_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_RANGE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_LOOPMODE
        CSCHDVI_PAS_LOOPMODE = 0x802030
        CSCHDVI_PAS_LOOPMODE_BITFIELD = 0xffffffff
        CSCHDVI_PAS_LOOPMODE_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_LOOPMODE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_IDLESTATUSCONTROL
        CSCHDVI_PAS_IDLESTATUSCONTROL = 0x802034
        CSCHDVI_PAS_IDLESTATUSCONTROL_BITFIELD = 0xffffffff
        CSCHDVI_PAS_IDLESTATUSCONTROL_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_IDLESTATUSCONTROL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_MANUALDDS
        CSCHDVI_PAS_MANUALDDS = 0x802038
        CSCHDVI_PAS_MANUALDDS_BITFIELD = 0xffffffff
        CSCHDVI_PAS_MANUALDDS_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_MANUALDDS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_DDSCONTROL
        CSCHDVI_PAS_DDSCONTROL = 0x80203c
        CSCHDVI_PAS_DDSCONTROL_BITFIELD = 0xffffffff
        CSCHDVI_PAS_DDSCONTROL_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_DDSCONTROL_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_RESETADDRESSCOUNTER
        CSCHDVI_PAS_RESETADDRESSCOUNTER = 0x802040
        CSCHDVI_PAS_RESETADDRESSCOUNTER_BITFIELD = 0xffffffff
        CSCHDVI_PAS_RESETADDRESSCOUNTER_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_RESETADDRESSCOUNTER_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_RETRIGGERMODE
        CSCHDVI_PAS_RETRIGGERMODE = 0x802044
        CSCHDVI_PAS_RETRIGGERMODE_BITFIELD = 0xffffffff
        CSCHDVI_PAS_RETRIGGERMODE_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_RETRIGGERMODE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_DDSREGISTERBASE
        CSCHDVI_PAS_DDSREGISTERBASE = 0x802100
        CSCHDVI_PAS_DDSREGISTERBASE_BITFIELD = 0xffffffff
        CSCHDVI_PAS_DDSREGISTERBASE_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_DDSREGISTERBASE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_SAMPLECLOCKDEVIDER
        CSCHDVI_PAS_SAMPLECLOCKDEVIDER = 0x802400
        CSCHDVI_PAS_SAMPLECLOCKDEVIDER_BITFIELD = 0xffffffff
        CSCHDVI_PAS_SAMPLECLOCKDEVIDER_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_SAMPLECLOCKDEVIDER_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_TRIGGERMUX
        CSCHDVI_PAS_TRIGGERMUX = 0x802404
        CSCHDVI_PAS_TRIGGERMUX_BITFIELD = 0xffffffff
        CSCHDVI_PAS_TRIGGERMUX_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_TRIGGERMUX_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_MODULEBUSY
        CSCHDVI_PAS_MODULEBUSY = 0x802408
        CSCHDVI_PAS_MODULEBUSY_BITFIELD = 0xffffffff
        CSCHDVI_PAS_MODULEBUSY_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_MODULEBUSY_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_STARTSTOPMODE
        CSCHDVI_PAS_STARTSTOPMODE = 0x80240c
        CSCHDVI_PAS_STARTSTOPMODE_BITFIELD = 0xffffffff
        CSCHDVI_PAS_STARTSTOPMODE_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_STARTSTOPMODE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_OFFSETCOURSE_3V
        CSCHDVI_PAS_A_OFFSETCOURSE_3V = 0x802500
        CSCHDVI_PAS_A_OFFSETCOURSE_3V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_A_OFFSETCOURSE_3V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_A_OFFSETCOURSE_3V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_OFFSETFINE_3V
        CSCHDVI_PAS_A_OFFSETFINE_3V = 0x802504
        CSCHDVI_PAS_A_OFFSETFINE_3V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_A_OFFSETFINE_3V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_A_OFFSETFINE_3V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_GAINCOURSE_3V
        CSCHDVI_PAS_A_GAINCOURSE_3V = 0x802508
        CSCHDVI_PAS_A_GAINCOURSE_3V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_A_GAINCOURSE_3V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_A_GAINCOURSE_3V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_GAINFINE_3V
        CSCHDVI_PAS_A_GAINFINE_3V = 0x80250c
        CSCHDVI_PAS_A_GAINFINE_3V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_A_GAINFINE_3V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_A_GAINFINE_3V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_OFFSETCOURSE_3V
        CSCHDVI_PAS_B_OFFSETCOURSE_3V = 0x802510
        CSCHDVI_PAS_B_OFFSETCOURSE_3V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_B_OFFSETCOURSE_3V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_B_OFFSETCOURSE_3V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_OFFSETFINE_3V
        CSCHDVI_PAS_B_OFFSETFINE_3V = 0x802514
        CSCHDVI_PAS_B_OFFSETFINE_3V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_B_OFFSETFINE_3V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_B_OFFSETFINE_3V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_GAINCOURSE_3V
        CSCHDVI_PAS_B_GAINCOURSE_3V = 0x802518
        CSCHDVI_PAS_B_GAINCOURSE_3V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_B_GAINCOURSE_3V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_B_GAINCOURSE_3V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_GAINFINE_3V
        CSCHDVI_PAS_B_GAINFINE_3V = 0x80251c
        CSCHDVI_PAS_B_GAINFINE_3V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_B_GAINFINE_3V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_B_GAINFINE_3V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_OFFSETCOURSE_6V
        CSCHDVI_PAS_A_OFFSETCOURSE_6V = 0x802520
        CSCHDVI_PAS_A_OFFSETCOURSE_6V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_A_OFFSETCOURSE_6V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_A_OFFSETCOURSE_6V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_OFFSETFINE_6V
        CSCHDVI_PAS_A_OFFSETFINE_6V = 0x802524
        CSCHDVI_PAS_A_OFFSETFINE_6V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_A_OFFSETFINE_6V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_A_OFFSETFINE_6V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_GAINCOURSE_6V
        CSCHDVI_PAS_A_GAINCOURSE_6V = 0x802528
        CSCHDVI_PAS_A_GAINCOURSE_6V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_A_GAINCOURSE_6V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_A_GAINCOURSE_6V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_GAINFINE_6V
        CSCHDVI_PAS_A_GAINFINE_6V = 0x80252c
        CSCHDVI_PAS_A_GAINFINE_6V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_A_GAINFINE_6V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_A_GAINFINE_6V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_OFFSETCOURSE_6V
        CSCHDVI_PAS_B_OFFSETCOURSE_6V = 0x802530
        CSCHDVI_PAS_B_OFFSETCOURSE_6V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_B_OFFSETCOURSE_6V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_B_OFFSETCOURSE_6V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_OFFSETFINE_6V
        CSCHDVI_PAS_B_OFFSETFINE_6V = 0x802534
        CSCHDVI_PAS_B_OFFSETFINE_6V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_B_OFFSETFINE_6V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_B_OFFSETFINE_6V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_GAINCOURSE_6V
        CSCHDVI_PAS_B_GAINCOURSE_6V = 0x802538
        CSCHDVI_PAS_B_GAINCOURSE_6V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_B_GAINCOURSE_6V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_B_GAINCOURSE_6V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_GAINFINE_6V
        CSCHDVI_PAS_B_GAINFINE_6V = 0x80253c
        CSCHDVI_PAS_B_GAINFINE_6V_BITFIELD = 0xffffffff
        CSCHDVI_PAS_B_GAINFINE_6V_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_B_GAINFINE_6V_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_I2C_PAGEADDRESS
        CSCHDVI_PAS_I2C_PAGEADDRESS = 0x802540
        CSCHDVI_PAS_I2C_PAGEADDRESS_BITFIELD = 0xffffffff
        CSCHDVI_PAS_I2C_PAGEADDRESS_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_I2C_PAGEADDRESS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_I2C_DATA
        CSCHDVI_PAS_I2C_DATA = 0x802800
        CSCHDVI_PAS_I2C_DATA_BITFIELD = 0xffffffff
        CSCHDVI_PAS_I2C_DATA_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_I2C_DATA_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_PAS_TEMPERATURE
        CSCHDVI_PAS_TEMPERATURE = 0x802bfc
        CSCHDVI_PAS_TEMPERATURE_BITFIELD = 0xffffffff
        CSCHDVI_PAS_TEMPERATURE_BITFIELD_OFFSET = 0
        CSCHDVI_PAS_TEMPERATURE_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_DATA
        CSCHDVI_IC_GROUP_DATA = 0xa00000
        CSCHDVI_IC_GROUP_DATA_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_DATA_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_DATA_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_ACTIVESITES
        CSCHDVI_IC_GROUP_ACTIVESITES = 0x840000
        CSCHDVI_IC_GROUP_ACTIVESITES_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_ACTIVESITES_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_ACTIVESITES_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_SELECT
        CSCHDVI_IC_GROUP_SELECT = 0x840200
        CSCHDVI_IC_GROUP_SELECT_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_SELECT_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_SELECT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_SITEIDS
        CSCHDVI_IC_GROUP_SITEIDS = 0x840400
        CSCHDVI_IC_GROUP_SITEIDS_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_SITEIDS_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_SITEIDS_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT0
        CSCHDVI_IC_GROUP_VISSELECT0 = 0x840600
        CSCHDVI_IC_GROUP_VISSELECT0_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_VISSELECT0_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_VISSELECT0_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT32
        CSCHDVI_IC_GROUP_VISSELECT32 = 0x840604
        CSCHDVI_IC_GROUP_VISSELECT32_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_VISSELECT32_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_VISSELECT32_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT64
        CSCHDVI_IC_GROUP_VISSELECT64 = 0x840608
        CSCHDVI_IC_GROUP_VISSELECT64_BITFIELD = 0xffffffff
        CSCHDVI_IC_GROUP_VISSELECT64_BITFIELD_OFFSET = 0
        CSCHDVI_IC_GROUP_VISSELECT64_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_SW_LIMITVHI
        CSCHDVI_SW_LIMITVHI = 0x10000001
        CSCHDVI_SW_LIMITVHI_BITFIELD = 0xffffffff
        CSCHDVI_SW_LIMITVHI_BITFIELD_OFFSET = 0
        CSCHDVI_SW_LIMITVHI_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_SW_LIMITVLO
        CSCHDVI_SW_LIMITVLO = 0x10000002
        CSCHDVI_SW_LIMITVLO_BITFIELD = 0xffffffff
        CSCHDVI_SW_LIMITVLO_BITFIELD_OFFSET = 0
        CSCHDVI_SW_LIMITVLO_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_SW_LIMITIHI
        CSCHDVI_SW_LIMITIHI = 0x10000003
        CSCHDVI_SW_LIMITIHI_BITFIELD = 0xffffffff
        CSCHDVI_SW_LIMITIHI_BITFIELD_OFFSET = 0
        CSCHDVI_SW_LIMITIHI_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_SW_LIMITILO
        CSCHDVI_SW_LIMITILO = 0x10000004
        CSCHDVI_SW_LIMITILO_BITFIELD = 0xffffffff
        CSCHDVI_SW_LIMITILO_BITFIELD_OFFSET = 0
        CSCHDVI_SW_LIMITILO_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_SW_VISSELECT
        CSCHDVI_SW_VISSELECT = 0x10000005
        CSCHDVI_SW_VISSELECT_BITFIELD = 0xffffffff
        CSCHDVI_SW_VISSELECT_BITFIELD_OFFSET = 0
        CSCHDVI_SW_VISSELECT_BITFIELD_RESET = 0x0
        # Definitions for Hdvi_Hdvi::CSCHDVI_SW_DIFFPAIR
        CSCHDVI_SW_DIFFPAIR = 0x10000007
        CSCHDVI_SW_DIFFPAIR_BITFIELD = 0xffffffff
        CSCHDVI_SW_DIFFPAIR_BITFIELD_OFFSET = 0
        CSCHDVI_SW_DIFFPAIR_BITFIELD_RESET = 0x0
