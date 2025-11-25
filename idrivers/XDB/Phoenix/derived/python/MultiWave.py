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
    class MW_BI : #Calprom
        # Definitions for Calprom_Calprom::BI_CAL_PROM_MODE
        BI_CAL_PROM_MODE = 0x1240
        BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W = 0x1
        BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W_OFFSET = 0
        BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W_RESET = 0x0
        BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R = 0x2
        BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R_OFFSET = 1
        BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R_RESET = 0x0
        # Definitions for Calprom_Calprom::BI_CAL_PROM_ADDR
        BI_CAL_PROM_ADDR = 0x1244
        BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR = 0xfff
        BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR_OFFSET = 0
        BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR_RESET = 0x0
        # Definitions for Calprom_Calprom::BI_CAL_PROM_DATA
        BI_CAL_PROM_DATA = 0x1248
        BI_CAL_PROM_DATA_BI_CAL_PROM_DATA = 0xffffff
        BI_CAL_PROM_DATA_BI_CAL_PROM_DATA_OFFSET = 0
        BI_CAL_PROM_DATA_BI_CAL_PROM_DATA_RESET = 0x0
        # Definitions for Calprom_Calprom::BI_CAL_PROM_STAT
        BI_CAL_PROM_STAT = 0x124c
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP = 0x1
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP_OFFSET = 0
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP_RESET = 0x0
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL = 0x2
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL_OFFSET = 1
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL_RESET = 0x0
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0 = 0x4
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0_OFFSET = 2
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0_RESET = 0x0
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1 = 0x8
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1_OFFSET = 3
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1_RESET = 0x0
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN = 0x80
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN_OFFSET = 7
        BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN_RESET = 0x0
 
        #class MW_BI : #Channel
        # Definitions for Channel_Channel::BI_CH_MASK
        BI_CH_MASK = 0x1040
        BI_CH_MASK_BI_IC0_SELECT = 0x1
        BI_CH_MASK_BI_IC0_SELECT_OFFSET = 0
        BI_CH_MASK_BI_IC0_SELECT_RESET = 0x0
        BI_CH_MASK_BI_IC1_SELECT = 0x2
        BI_CH_MASK_BI_IC1_SELECT_OFFSET = 1
        BI_CH_MASK_BI_IC1_SELECT_RESET = 0x0
        BI_CH_MASK_BI_IC2_SELECT = 0x4
        BI_CH_MASK_BI_IC2_SELECT_OFFSET = 2
        BI_CH_MASK_BI_IC2_SELECT_RESET = 0x0
        BI_CH_MASK_BI_IC3_SELECT = 0x8
        BI_CH_MASK_BI_IC3_SELECT_OFFSET = 3
        BI_CH_MASK_BI_IC3_SELECT_RESET = 0x0
 
        #class MW_BI : #Debug
        # Definitions for Debug_Debug::BI_REG_TEST
        BI_REG_TEST = 0x1038
        BI_REG_TEST_BI_REG_TEST = 0xffffffff
        BI_REG_TEST_BI_REG_TEST_OFFSET = 0
        BI_REG_TEST_BI_REG_TEST_RESET = 0x0
        # Definitions for Debug_Debug::BI_STATUS
        BI_STATUS = 0x1048
        BI_STATUS_BI_FLOAT_ALIVE = 0x1
        BI_STATUS_BI_FLOAT_ALIVE_OFFSET = 0
        BI_STATUS_BI_FLOAT_ALIVE_RESET = 0x0
        BI_STATUS_BI_MGT_READY0 = 0x2
        BI_STATUS_BI_MGT_READY0_OFFSET = 1
        BI_STATUS_BI_MGT_READY0_RESET = 0x0
        BI_STATUS_BI_MGT_READY1 = 0x4
        BI_STATUS_BI_MGT_READY1_OFFSET = 2
        BI_STATUS_BI_MGT_READY1_RESET = 0x0
        BI_STATUS_BI_MGT_READY2 = 0x8
        BI_STATUS_BI_MGT_READY2_OFFSET = 3
        BI_STATUS_BI_MGT_READY2_RESET = 0x0
        BI_STATUS_BI_MGT_READY3 = 0x10
        BI_STATUS_BI_MGT_READY3_OFFSET = 4
        BI_STATUS_BI_MGT_READY3_RESET = 0x0
        BI_STATUS_BI_ALL_MGT_READY = 0x20
        BI_STATUS_BI_ALL_MGT_READY_OFFSET = 5
        BI_STATUS_BI_ALL_MGT_READY_RESET = 0x0
        # Definitions for Debug_Debug::BI_TRG_IC_READ
        BI_TRG_IC_READ = 0x10a0
        BI_TRG_IC_READ_BI_TRG_IC_READ = 0xffffffff
        BI_TRG_IC_READ_BI_TRG_IC_READ_OFFSET = 0
        BI_TRG_IC_READ_BI_TRG_IC_READ_RESET = 0x0
        # Definitions for Debug_Debug::BI_TRG_BP_READ
        BI_TRG_BP_READ = 0x10b0
        BI_TRG_BP_READ_BI_TRG_BP_READ = 0x3fffffff
        BI_TRG_BP_READ_BI_TRG_BP_READ_OFFSET = 0
        BI_TRG_BP_READ_BI_TRG_BP_READ_RESET = 0x0
        # Definitions for Debug_Debug::BI_TRG_PULSE
        BI_TRG_PULSE = 0x10b4
        BI_TRG_PULSE_BI_TRG_PULSE = 0xfffff
        BI_TRG_PULSE_BI_TRG_PULSE_OFFSET = 0
        BI_TRG_PULSE_BI_TRG_PULSE_RESET = 0x0
        # Definitions for Debug_Debug::BI_TRG_RSFF
        BI_TRG_RSFF = 0x10b8
        BI_TRG_RSFF_BI_TRG_RSFF = 0xfffff
        BI_TRG_RSFF_BI_TRG_RSFF_OFFSET = 0
        BI_TRG_RSFF_BI_TRG_RSFF_RESET = 0x0
        # Definitions for Debug_Debug::BI_MGT0_ADDR_CNT
        BI_MGT0_ADDR_CNT = 0x10c8
        BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT = 0xfffff
        BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT_OFFSET = 0
        BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT_RESET = 0x0
        # Definitions for Debug_Debug::BI_MGT0_DATA_CNT
        BI_MGT0_DATA_CNT = 0x10cc
        BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT = 0xfffff
        BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT_OFFSET = 0
        BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT_RESET = 0x0
        # Definitions for Debug_Debug::BI_MGT0_ADDR
        BI_MGT0_ADDR = 0x10c0
        BI_MGT0_ADDR_BI_MGT0_ADDR = 0xfffff
        BI_MGT0_ADDR_BI_MGT0_ADDR_OFFSET = 0
        BI_MGT0_ADDR_BI_MGT0_ADDR_RESET = 0x0
        # Definitions for Debug_Debug::BI_MGT0_DATA
        BI_MGT0_DATA = 0x10c4
        BI_MGT0_DATA_BI_MGT0_DATA = 0xfffff
        BI_MGT0_DATA_BI_MGT0_DATA_OFFSET = 0
        BI_MGT0_DATA_BI_MGT0_DATA_RESET = 0x0
 
        #class MW_BI : #JTAG
        # Definitions for JTAG_JTAG::BI_JTAG_IF_VER
        BI_JTAG_IF_VER = 0x1200
        BI_JTAG_IF_VER_BI_JTAG_IF_VER = 0xffff
        BI_JTAG_IF_VER_BI_JTAG_IF_VER_OFFSET = 0
        BI_JTAG_IF_VER_BI_JTAG_IF_VER_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_CSR
        BI_JTAG_CSR = 0x1204
        BI_JTAG_CSR_BI_JTAG_CSR_TRIG = 0x1
        BI_JTAG_CSR_BI_JTAG_CSR_TRIG_OFFSET = 0
        BI_JTAG_CSR_BI_JTAG_CSR_TRIG_RESET = 0x0
        BI_JTAG_CSR_BI_JTAG_CSR_STAT = 0x7ff
        BI_JTAG_CSR_BI_JTAG_CSR_STAT_OFFSET = 0
        BI_JTAG_CSR_BI_JTAG_CSR_STAT_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_TMS
        BI_JTAG_TMS = 0x1208
        BI_JTAG_TMS_BI_JTAG_TMS = 0xffffffff
        BI_JTAG_TMS_BI_JTAG_TMS_OFFSET = 0
        BI_JTAG_TMS_BI_JTAG_TMS_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_TDI
        BI_JTAG_TDI = 0x120c
        BI_JTAG_TDI_BI_JTAG_TDI = 0xffffffff
        BI_JTAG_TDI_BI_JTAG_TDI_OFFSET = 0
        BI_JTAG_TDI_BI_JTAG_TDI_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_TDO
        BI_JTAG_TDO = 0x1210
        BI_JTAG_TDO_BI_JTAG_TDO = 0xffffffff
        BI_JTAG_TDO_BI_JTAG_TDO_OFFSET = 0
        BI_JTAG_TDO_BI_JTAG_TDO_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_TCK
        BI_JTAG_TCK = 0x1214
        BI_JTAG_TCK_BI_JTAG_TCK = 0x1ff
        BI_JTAG_TCK_BI_JTAG_TCK_OFFSET = 0
        BI_JTAG_TCK_BI_JTAG_TCK_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_PORT
        BI_JTAG_PORT = 0x1218
        BI_JTAG_PORT_BI_JTAG_PORT = 0x1
        BI_JTAG_PORT_BI_JTAG_PORT_OFFSET = 0
        BI_JTAG_PORT_BI_JTAG_PORT_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_BIT_CNT
        BI_JTAG_BIT_CNT = 0x121c
        BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT = 0x1f
        BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_OFFSET = 0
        BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_MODE
        BI_JTAG_MODE = 0x1220
        BI_JTAG_MODE_BI_JTAG_MODE = 0x1
        BI_JTAG_MODE_BI_JTAG_MODE_OFFSET = 0
        BI_JTAG_MODE_BI_JTAG_MODE_RESET = 0x0
 
        #class MW_BI : #Localbus
        # Definitions for Localbus_Localbus::BI_READ_WRITE_CNT
        BI_READ_WRITE_CNT = 0x24
        BI_READ_WRITE_CNT_BI_READ_CNT = 0xffff
        BI_READ_WRITE_CNT_BI_READ_CNT_OFFSET = 0
        BI_READ_WRITE_CNT_BI_READ_CNT_RESET = 0x0
        BI_READ_WRITE_CNT_BI_WRITE_CNT = 0xffff0000
        BI_READ_WRITE_CNT_BI_WRITE_CNT_OFFSET = 16
        BI_READ_WRITE_CNT_BI_WRITE_CNT_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_TIMEOUT_INFO
        BI_TIMEOUT_INFO = 0x28
        BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR = 0xffffff
        BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR_OFFSET = 0
        BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR_RESET = 0x0
        BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT = 0xf000000
        BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT_OFFSET = 24
        BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT_RESET = 0x0
        BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT = 0xf0000000
        BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT_OFFSET = 28
        BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_CLK50_DEL_CNT
        BI_CLK50_DEL_CNT = 0x2c
        BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT = 0xf
        BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT_OFFSET = 0
        BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_MASTER_PHYS_ADDR
        BI_MASTER_PHYS_ADDR = 0x1c0
        BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR = 0xffffffff
        BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_OFFSET = 0
        BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_MASTER_CURR_ADDR
        BI_MASTER_CURR_ADDR = 0x1c4
        BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR = 0xffffffff
        BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_OFFSET = 0
        BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_MASTER_CSR0
        BI_MASTER_CSR0 = 0x1c8
        BI_MASTER_CSR0_BI_MASTER_ENA = 0x1
        BI_MASTER_CSR0_BI_MASTER_ENA_OFFSET = 0
        BI_MASTER_CSR0_BI_MASTER_ENA_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_BURST_PAGE_CSR0
        BI_BURST_PAGE_CSR0 = 0x1d0
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST = 0x1
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST_OFFSET = 0
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST_RESET = 0x0
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH = 0x2
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH_OFFSET = 1
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH_RESET = 0x0
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC = 0x4
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC_OFFSET = 2
        BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_BURST_PAGE_DEST_ADDR
        BI_BURST_PAGE_DEST_ADDR = 0x1d4
        BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR = 0xffffff
        BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR_OFFSET = 0
        BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_BURST_PAGE_INFO1
        BI_BURST_PAGE_INFO1 = 0x1d8
        BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM = 0xf000000
        BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM_OFFSET = 24
        BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM_RESET = 0x0
        BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR = 0xffffff
        BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR_OFFSET = 0
        BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_BURST_PAGE_INFO2
        BI_BURST_PAGE_INFO2 = 0x1dc
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE = 0x3
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE_OFFSET = 0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE = 0xc
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE_OFFSET = 2
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE = 0x30
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE_OFFSET = 4
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE = 0xc0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE_OFFSET = 6
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE = 0x300
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE_OFFSET = 8
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE = 0xc00
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE_OFFSET = 10
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE = 0x3000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE_OFFSET = 12
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE = 0xc000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE_OFFSET = 14
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE = 0x30000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE_OFFSET = 16
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE = 0xc0000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE_OFFSET = 18
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE = 0x300000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE_OFFSET = 20
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE = 0xc00000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE_OFFSET = 22
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE = 0x3000000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE_OFFSET = 24
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE = 0xc000000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE_OFFSET = 26
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE = 0x30000000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE_OFFSET = 28
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE_RESET = 0x0
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE = 0xc0000000
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE_OFFSET = 30
        BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_MASTER_BURST_LEN
        BI_MASTER_BURST_LEN = 0x1f4
        BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN = 0xf
        BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN_OFFSET = 0
        BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_MASTER_TEST_REG
        BI_MASTER_TEST_REG = 0x1f8
        BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL = 0x7fffffff
        BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL_OFFSET = 0
        BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL_RESET = 0x0
        BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB = 0x80000000
        BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB_OFFSET = 31
        BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB_RESET = 0x0
        # Definitions for Localbus_Localbus::BI_MASTER_TEST_REG2
        BI_MASTER_TEST_REG2 = 0x1fc
        BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2 = 0x1ffffff
        BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2_OFFSET = 0
        BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2_RESET = 0x0
 
        #class MW_BI : #Status
        # Definitions for Status_Status::BI_TEMP5_IIC
        BI_TEMP5_IIC = 0x1050
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN = 0x1
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN_OFFSET = 0
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN_RESET = 0x0
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG = 0xff00
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG_OFFSET = 8
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG_RESET = 0x0
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA = 0xff0000
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA_OFFSET = 16
        BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA_RESET = 0x0
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR = 0xfe
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR_OFFSET = 1
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR_RESET = 0x0
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA = 0xff0000
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA_OFFSET = 16
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA_RESET = 0x0
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY = 0x1000000
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY_OFFSET = 24
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY_RESET = 0x0
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY = 0x2000000
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY_OFFSET = 25
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY_RESET = 0x0
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED = 0x4000000
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED_OFFSET = 26
        BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP1_SENSOR
        BI_TEMP1_SENSOR = 0x1100
        BI_TEMP1_SENSOR_BI_TEMP1_SENSOR = 0xff80
        BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_OFFSET = 7
        BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP1_CFG
        BI_TEMP1_CFG = 0x1104
        BI_TEMP1_CFG_BI_TEMP1_CFG = 0xff
        BI_TEMP1_CFG_BI_TEMP1_CFG_OFFSET = 0
        BI_TEMP1_CFG_BI_TEMP1_CFG_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP1_LOW_LIMIT
        BI_TEMP1_LOW_LIMIT = 0x1108
        BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT = 0xff80
        BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_OFFSET = 7
        BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP1_HIGH_LIMIT
        BI_TEMP1_HIGH_LIMIT = 0x110c
        BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT = 0xff80
        BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_OFFSET = 7
        BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP2_SENSOR
        BI_TEMP2_SENSOR = 0x1110
        BI_TEMP2_SENSOR_BI_TEMP2_SENSOR = 0xff80
        BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_OFFSET = 7
        BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP2_CFG
        BI_TEMP2_CFG = 0x1114
        BI_TEMP2_CFG_BI_TEMP2_CFG = 0xff
        BI_TEMP2_CFG_BI_TEMP2_CFG_OFFSET = 0
        BI_TEMP2_CFG_BI_TEMP2_CFG_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP2_LOW_LIMIT
        BI_TEMP2_LOW_LIMIT = 0x1118
        BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT = 0xff80
        BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_OFFSET = 7
        BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP2_HIGH_LIMIT
        BI_TEMP2_HIGH_LIMIT = 0x111c
        BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT = 0xff80
        BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_OFFSET = 7
        BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP3_SENSOR
        BI_TEMP3_SENSOR = 0x1120
        BI_TEMP3_SENSOR_BI_TEMP3_SENSOR = 0xff80
        BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_OFFSET = 7
        BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP3_CFG
        BI_TEMP3_CFG = 0x1124
        BI_TEMP3_CFG_BI_TEMP3_CFG = 0xff
        BI_TEMP3_CFG_BI_TEMP3_CFG_OFFSET = 0
        BI_TEMP3_CFG_BI_TEMP3_CFG_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP3_LOW_LIMIT
        BI_TEMP3_LOW_LIMIT = 0x1128
        BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT = 0xff80
        BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_OFFSET = 7
        BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP3_HIGH_LIMIT
        BI_TEMP3_HIGH_LIMIT = 0x112c
        BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT = 0xff80
        BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_OFFSET = 7
        BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP4_SENSOR
        BI_TEMP4_SENSOR = 0x1130
        BI_TEMP4_SENSOR_BI_TEMP4_SENSOR = 0xff80
        BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_OFFSET = 7
        BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP4_CFG
        BI_TEMP4_CFG = 0x1134
        BI_TEMP4_CFG_BI_TEMP4_CFG = 0xff
        BI_TEMP4_CFG_BI_TEMP4_CFG_OFFSET = 0
        BI_TEMP4_CFG_BI_TEMP4_CFG_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP4_LOW_LIMIT
        BI_TEMP4_LOW_LIMIT = 0x1138
        BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT = 0xff80
        BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_OFFSET = 7
        BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP4_HIGH_LIMIT
        BI_TEMP4_HIGH_LIMIT = 0x113c
        BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT = 0xff80
        BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_OFFSET = 7
        BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_OVR_TEMP
        BI_OVR_TEMP = 0x1140
        BI_OVR_TEMP_BI_OVR_TEMP = 0xf
        BI_OVR_TEMP_BI_OVR_TEMP_OFFSET = 0
        BI_OVR_TEMP_BI_OVR_TEMP_RESET = 0x0
        # Definitions for Status_Status::BI_ALARM
        BI_ALARM = 0x1310
        BI_ALARM_BI_ALARM_OVR_TEMP = 0xf
        BI_ALARM_BI_ALARM_OVR_TEMP_OFFSET = 0
        BI_ALARM_BI_ALARM_OVR_TEMP_RESET = 0x0
        BI_ALARM_BI_ALARM_SUPPLY = 0x10
        BI_ALARM_BI_ALARM_SUPPLY_OFFSET = 4
        BI_ALARM_BI_ALARM_SUPPLY_RESET = 0x0
        BI_ALARM_BI_ALARM_GND = 0x60
        BI_ALARM_BI_ALARM_GND_OFFSET = 5
        BI_ALARM_BI_ALARM_GND_RESET = 0x0
        # Definitions for Status_Status::BI_ALARM_STORE
        BI_ALARM_STORE = 0x1314
        BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP = 0xf
        BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP_OFFSET = 0
        BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP_RESET = 0x0
        BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY = 0x10
        BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY_OFFSET = 4
        BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY_RESET = 0x0
        BI_ALARM_STORE_BI_ALARM_STORE_GND = 0x60
        BI_ALARM_STORE_BI_ALARM_STORE_GND_OFFSET = 5
        BI_ALARM_STORE_BI_ALARM_STORE_GND_RESET = 0x0
        # Definitions for Status_Status::BI_SUM_ALARM_EN
        BI_SUM_ALARM_EN = 0x1318
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP = 0xf
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP_OFFSET = 0
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP_RESET = 0x0
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY = 0x10
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY_OFFSET = 4
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY_RESET = 0x0
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND = 0x60
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND_OFFSET = 5
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND_RESET = 0x0
        # Definitions for Status_Status::BI_SUM_STORE_EN
        BI_SUM_STORE_EN = 0x131c
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP = 0xf
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP_OFFSET = 0
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP_RESET = 0x0
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY = 0x10
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY_OFFSET = 4
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY_RESET = 0x0
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND = 0x60
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND_OFFSET = 5
        BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND_RESET = 0x0
        # Definitions for Status_Status::BI_STORE_ALARM_EN
        BI_STORE_ALARM_EN = 0x1320
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP = 0xf
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP_OFFSET = 0
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP_RESET = 0x0
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY = 0x10
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY_OFFSET = 4
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY_RESET = 0x0
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND = 0x60
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND_OFFSET = 5
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND_RESET = 0x0
        # Definitions for Status_Status::BI_CLEAR_ALARMS
        BI_CLEAR_ALARMS = 0x1324
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP = 0xf
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP_OFFSET = 0
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP_RESET = 0x0
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY = 0x10
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY_OFFSET = 4
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY_RESET = 0x0
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND = 0x60
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND_OFFSET = 5
        BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND_RESET = 0x0
 
        #class MW_BI : #System
        # Definitions for System_System::BI_REV_LEGACY
        BI_REV_LEGACY = 0x30
        BI_REV_LEGACY_BI_REV_LEGACY = 0xffffffff
        BI_REV_LEGACY_BI_REV_LEGACY_OFFSET = 0
        BI_REV_LEGACY_BI_REV_LEGACY_RESET = 0x0
        # Definitions for System_System::BI_REV
        BI_REV = 0x1030
        BI_REV_BI_REV_BOARD_REV = 0xf
        BI_REV_BI_REV_BOARD_REV_OFFSET = 0
        BI_REV_BI_REV_BOARD_REV_RESET = 0x0
        BI_REV_BI_REV_SLOT_NUMBER = 0xf000000
        BI_REV_BI_REV_SLOT_NUMBER_OFFSET = 24
        BI_REV_BI_REV_SLOT_NUMBER_RESET = 0x0
        # Definitions for System_System::BI_PLD_VER
        BI_PLD_VER = 0x1034
        BI_PLD_VER_BI_PLD_VER_SEL = 0xf
        BI_PLD_VER_BI_PLD_VER_SEL_OFFSET = 0
        BI_PLD_VER_BI_PLD_VER_SEL_RESET = 0x0
        BI_PLD_VER_BI_PLD_VER_RB = 0xffff
        BI_PLD_VER_BI_PLD_VER_RB_OFFSET = 0
        BI_PLD_VER_BI_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::BI_RST
        BI_RST = 0x1074
        BI_RST_BI_RST_RESET_IF = 0x1
        BI_RST_BI_RST_RESET_IF_OFFSET = 0
        BI_RST_BI_RST_RESET_IF_RESET = 0x0
        BI_RST_BI_RST_INIT_REG_IF = 0x2
        BI_RST_BI_RST_INIT_REG_IF_OFFSET = 1
        BI_RST_BI_RST_INIT_REG_IF_RESET = 0x0
        BI_RST_BI_RST_INIT_OPT_IF = 0x4
        BI_RST_BI_RST_INIT_OPT_IF_OFFSET = 2
        BI_RST_BI_RST_INIT_OPT_IF_RESET = 0x0
        BI_RST_BI_RST_WAIT_POW = 0x8
        BI_RST_BI_RST_WAIT_POW_OFFSET = 3
        BI_RST_BI_RST_WAIT_POW_RESET = 0x0
        BI_RST_BI_RST_RESET_F = 0x10
        BI_RST_BI_RST_RESET_F_OFFSET = 4
        BI_RST_BI_RST_RESET_F_RESET = 0x0
        BI_RST_BI_RST_INIT_REG_F = 0x20
        BI_RST_BI_RST_INIT_REG_F_OFFSET = 5
        BI_RST_BI_RST_INIT_REG_F_RESET = 0x0
        BI_RST_BI_RST_INIT_OPT_F = 0x40
        BI_RST_BI_RST_INIT_OPT_F_OFFSET = 6
        BI_RST_BI_RST_INIT_OPT_F_RESET = 0x0
        BI_RST_BI_RST_RDY = 0x80
        BI_RST_BI_RST_RDY_OFFSET = 7
        BI_RST_BI_RST_RDY_RESET = 0x0
        # Definitions for System_System::BI_CONNECT_GND
        BI_CONNECT_GND = 0x1328
        BI_CONNECT_GND_BI_CONNECT_GND = 0x1
        BI_CONNECT_GND_BI_CONNECT_GND_OFFSET = 0
        BI_CONNECT_GND_BI_CONNECT_GND_RESET = 0x0
        # Definitions for System_System::BI_CAL_RLYS
        BI_CAL_RLYS = 0x19d0
        BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD = 0x1
        BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD_OFFSET = 0
        BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD_RESET = 0x0
        BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD = 0x2
        BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD_OFFSET = 1
        BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD_RESET = 0x0
        BI_CAL_RLYS_BI_CAL_RLYS_FH = 0x4
        BI_CAL_RLYS_BI_CAL_RLYS_FH_OFFSET = 2
        BI_CAL_RLYS_BI_CAL_RLYS_FH_RESET = 0x0
        BI_CAL_RLYS_BI_CAL_RLYS_FL = 0x8
        BI_CAL_RLYS_BI_CAL_RLYS_FL_OFFSET = 3
        BI_CAL_RLYS_BI_CAL_RLYS_FL_RESET = 0x0
        BI_CAL_RLYS_BI_CAL_RLYS_SL = 0x10
        BI_CAL_RLYS_BI_CAL_RLYS_SL_OFFSET = 4
        BI_CAL_RLYS_BI_CAL_RLYS_SL_RESET = 0x0
        BI_CAL_RLYS_BI_CAL_RLYS_SH = 0x20
        BI_CAL_RLYS_BI_CAL_RLYS_SH_OFFSET = 5
        BI_CAL_RLYS_BI_CAL_RLYS_SH_RESET = 0x0
        BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND = 0x40
        BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND_OFFSET = 6
        BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND_RESET = 0x0
 
        #class MW_BI : #Supply
        # Definitions for Supply_Supply::BI_SUP_MON_TRSH_33_48
        BI_SUP_MON_TRSH_33_48 = 0x1600
        BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN = 0xfff
        BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN_OFFSET = 0
        BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN_RESET = 0x0
        BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX = 0xfff000
        BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX_OFFSET = 12
        BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_MEAS_33_48
        BI_SUP_MEAS_33_48 = 0x1680
        BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48 = 0xfff
        BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48_OFFSET = 0
        BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_STO_33_48
        BI_SUP_STO_33_48 = 0x1700
        BI_SUP_STO_33_48_BI_SUP_STO_33_48 = 0xfff
        BI_SUP_STO_33_48_BI_SUP_STO_33_48_OFFSET = 0
        BI_SUP_STO_33_48_BI_SUP_STO_33_48_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_ALARM_33_48
        BI_SUP_ALARM_33_48 = 0x1780
        BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48 = 0xffff
        BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48_OFFSET = 0
        BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_MON_TRSH_1_32
        BI_SUP_MON_TRSH_1_32 = 0x1800
        BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN = 0xfff
        BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN_OFFSET = 0
        BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN_RESET = 0x0
        BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX = 0xfff000
        BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX_OFFSET = 12
        BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_MEAS_1_32
        BI_SUP_MEAS_1_32 = 0x1880
        BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32 = 0xfff
        BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32_OFFSET = 0
        BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_STO_1_32
        BI_SUP_STO_1_32 = 0x1900
        BI_SUP_STO_1_32_BI_SUP_STO_1_32 = 0xfff
        BI_SUP_STO_1_32_BI_SUP_STO_1_32_OFFSET = 0
        BI_SUP_STO_1_32_BI_SUP_STO_1_32_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_ALARM_1_32
        BI_SUP_ALARM_1_32 = 0x1980
        BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32 = 0xffffffff
        BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32_OFFSET = 0
        BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_STO_MEAS
        BI_SUP_STO_MEAS = 0x1984
        BI_SUP_STO_MEAS_BI_SUP_STO_MEAS = 0x3f
        BI_SUP_STO_MEAS_BI_SUP_STO_MEAS_OFFSET = 0
        BI_SUP_STO_MEAS_BI_SUP_STO_MEAS_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_SW
        BI_SUP_SW = 0x1988
        BI_SUP_SW_BI_SUP_SW = 0xffff
        BI_SUP_SW_BI_SUP_SW_OFFSET = 0
        BI_SUP_SW_BI_SUP_SW_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_MEAS_CNTR
        BI_SUP_MEAS_CNTR = 0x198c
        BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT = 0x3f
        BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT_OFFSET = 0
        BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT_RESET = 0x0
        BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN = 0x80
        BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN_OFFSET = 7
        BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_SW_COMMON
        BI_SUP_SW_COMMON = 0x19c0
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN = 0x1
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN_OFFSET = 0
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN_RESET = 0x0
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF = 0x2
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF_OFFSET = 1
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF_RESET = 0x0
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON = 0x4
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON_OFFSET = 2
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON_RESET = 0x0
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON = 0x8
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON_OFFSET = 3
        BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_STAT
        BI_SUP_STAT = 0x19c4
        BI_SUP_STAT_BI_SUP_STAT_ALARM = 0x1
        BI_SUP_STAT_BI_SUP_STAT_ALARM_OFFSET = 0
        BI_SUP_STAT_BI_SUP_STAT_ALARM_RESET = 0x0
        BI_SUP_STAT_BI_SUP_STAT_OK = 0x2
        BI_SUP_STAT_BI_SUP_STAT_OK_OFFSET = 1
        BI_SUP_STAT_BI_SUP_STAT_OK_RESET = 0x0
        BI_SUP_STAT_BI_SUP_STAT_ON = 0x4
        BI_SUP_STAT_BI_SUP_STAT_ON_OFFSET = 2
        BI_SUP_STAT_BI_SUP_STAT_ON_RESET = 0x0
        BI_SUP_STAT_BI_SUP_STAT_SUM_ALM = 0x8
        BI_SUP_STAT_BI_SUP_STAT_SUM_ALM_OFFSET = 3
        BI_SUP_STAT_BI_SUP_STAT_SUM_ALM_RESET = 0x0
        BI_SUP_STAT_BI_SUP_STAT_PWR_DN = 0x10
        BI_SUP_STAT_BI_SUP_STAT_PWR_DN_OFFSET = 4
        BI_SUP_STAT_BI_SUP_STAT_PWR_DN_RESET = 0x0
        # Definitions for Supply_Supply::BI_SUP_PHASE
        BI_SUP_PHASE = 0x1a00
        BI_SUP_PHASE_BI_SUP_PHASE = 0x7fffff
        BI_SUP_PHASE_BI_SUP_PHASE_OFFSET = 0
        BI_SUP_PHASE_BI_SUP_PHASE_RESET = 0x0
 
        #class MW_BI : #Trigger
        # Definitions for Trigger_Trigger::BI_DAC_START_SEL
        BI_DAC_START_SEL = 0x1500
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH0 = 0xf
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH0_OFFSET = 0
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH0_RESET = 0x0
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH1 = 0xf0
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH1_OFFSET = 4
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH1_RESET = 0x0
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH2 = 0xf00
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH2_OFFSET = 8
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH2_RESET = 0x0
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH3 = 0xf000
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH3_OFFSET = 12
        BI_DAC_START_SEL_BI_DAC_START_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_DAC_TRIG_SEL
        BI_DAC_TRIG_SEL = 0x1504
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0 = 0xf
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0_OFFSET = 0
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0_RESET = 0x0
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1 = 0xf0
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1_OFFSET = 4
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1_RESET = 0x0
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2 = 0xf00
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2_OFFSET = 8
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2_RESET = 0x0
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3 = 0xf000
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3_OFFSET = 12
        BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_DAC_LOOP_SEL
        BI_DAC_LOOP_SEL = 0x1508
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0 = 0xf
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0_OFFSET = 0
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0_RESET = 0x0
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1 = 0xf0
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1_OFFSET = 4
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1_RESET = 0x0
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2 = 0xf00
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2_OFFSET = 8
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2_RESET = 0x0
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3 = 0xf000
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3_OFFSET = 12
        BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_ADC_START_SEL
        BI_ADC_START_SEL = 0x150c
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH0 = 0xf
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH0_OFFSET = 0
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH0_RESET = 0x0
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH1 = 0xf0
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH1_OFFSET = 4
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH1_RESET = 0x0
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH2 = 0xf00
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH2_OFFSET = 8
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH2_RESET = 0x0
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH3 = 0xf000
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH3_OFFSET = 12
        BI_ADC_START_SEL_BI_ADC_START_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_ADC_TRIG_SEL
        BI_ADC_TRIG_SEL = 0x1510
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0 = 0xf
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0_OFFSET = 0
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0_RESET = 0x0
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1 = 0xf0
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1_OFFSET = 4
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1_RESET = 0x0
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2 = 0xf00
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2_OFFSET = 8
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2_RESET = 0x0
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3 = 0xf000
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3_OFFSET = 12
        BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_DAC_PMU_GATE_SEL
        BI_DAC_PMU_GATE_SEL = 0x1514
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0 = 0xf
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0_OFFSET = 0
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0_RESET = 0x0
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1 = 0xf0
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1_OFFSET = 4
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1_RESET = 0x0
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2 = 0xf00
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2_OFFSET = 8
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2_RESET = 0x0
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3 = 0xf000
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3_OFFSET = 12
        BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_DAC_PMU_TRIG_SEL
        BI_DAC_PMU_TRIG_SEL = 0x1518
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0 = 0xf
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0_OFFSET = 0
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0_RESET = 0x0
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1 = 0xf0
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1_OFFSET = 4
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1_RESET = 0x0
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2 = 0xf00
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2_OFFSET = 8
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2_RESET = 0x0
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3 = 0xf000
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3_OFFSET = 12
        BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_ADC_PMU_GATE_SEL
        BI_ADC_PMU_GATE_SEL = 0x151c
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0 = 0xf
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0_OFFSET = 0
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0_RESET = 0x0
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1 = 0xf0
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1_OFFSET = 4
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1_RESET = 0x0
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2 = 0xf00
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2_OFFSET = 8
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2_RESET = 0x0
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3 = 0xf000
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3_OFFSET = 12
        BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_ADC_PMU_TRIG_SEL
        BI_ADC_PMU_TRIG_SEL = 0x1520
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0 = 0xf
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0_OFFSET = 0
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0_RESET = 0x0
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1 = 0xf0
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1_OFFSET = 4
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1_RESET = 0x0
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2 = 0xf00
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2_OFFSET = 8
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2_RESET = 0x0
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3 = 0xf000
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3_OFFSET = 12
        BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE0_SRC
        BI_BP_LINE0_SRC = 0x1540
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN = 0x1
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN_OFFSET = 0
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN_RESET = 0x0
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL = 0xfe
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL_OFFSET = 1
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL_RESET = 0x0
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV = 0x100
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV_OFFSET = 8
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV_RESET = 0x0
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT = 0x200
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_OFFSET = 9
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_RESET = 0x0
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK = 0x400
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK_OFFSET = 10
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK_RESET = 0x0
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV = 0x800
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV_OFFSET = 11
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV_RESET = 0x0
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN = 0x1000
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_OFFSET = 12
        BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE1_SRC
        BI_BP_LINE1_SRC = 0x1544
        BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN = 0x1
        BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN_OFFSET = 0
        BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN_RESET = 0x0
        BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL = 0x3e
        BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL_OFFSET = 1
        BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE2_SRC
        BI_BP_LINE2_SRC = 0x1548
        BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN = 0x1
        BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN_OFFSET = 0
        BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN_RESET = 0x0
        BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL = 0x3e
        BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL_OFFSET = 1
        BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE3_SRC
        BI_BP_LINE3_SRC = 0x154c
        BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN = 0x1
        BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN_OFFSET = 0
        BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN_RESET = 0x0
        BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL = 0x3e
        BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL_OFFSET = 1
        BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE4_SRC
        BI_BP_LINE4_SRC = 0x1550
        BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN = 0x1
        BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN_OFFSET = 0
        BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN_RESET = 0x0
        BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL = 0x3e
        BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL_OFFSET = 1
        BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE5_SRC
        BI_BP_LINE5_SRC = 0x1554
        BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN = 0x1
        BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN_OFFSET = 0
        BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN_RESET = 0x0
        BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL = 0x3e
        BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL_OFFSET = 1
        BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE6_SRC
        BI_BP_LINE6_SRC = 0x1558
        BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN = 0x1
        BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN_OFFSET = 0
        BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN_RESET = 0x0
        BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL = 0x3e
        BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL_OFFSET = 1
        BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE7_SRC
        BI_BP_LINE7_SRC = 0x155c
        BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN = 0x1
        BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN_OFFSET = 0
        BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN_RESET = 0x0
        BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL = 0x3e
        BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL_OFFSET = 1
        BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE8_SRC
        BI_BP_LINE8_SRC = 0x1560
        BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN = 0x1
        BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN_OFFSET = 0
        BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN_RESET = 0x0
        BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL = 0x3e
        BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL_OFFSET = 1
        BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_BP_LINE9_SRC
        BI_BP_LINE9_SRC = 0x1564
        BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN = 0x1
        BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN_OFFSET = 0
        BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN_RESET = 0x0
        BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL = 0x3e
        BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL_OFFSET = 1
        BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL_RESET = 0x0
    class MW_IC : #CalLoads
        # Definitions for CalLoads_CalLoads::IC_CAL_LOADS
        IC_CAL_LOADS = 0x48300
        IC_CAL_LOADS_IC_CAL_LOADS_R = 0x7
        IC_CAL_LOADS_IC_CAL_LOADS_R_OFFSET = 0
        IC_CAL_LOADS_IC_CAL_LOADS_R_RESET = 0x0
        IC_CAL_LOADS_IC_CAL_LOADS_ENA = 0x8
        IC_CAL_LOADS_IC_CAL_LOADS_ENA_OFFSET = 3
        IC_CAL_LOADS_IC_CAL_LOADS_ENA_RESET = 0x0
        # Definitions for CalLoads_CalLoads::IC_PMU_RELAYS_CAL
        IC_PMU_RELAYS_CAL = 0x50304
        IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE = 0x7
        IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE_OFFSET = 0
        IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE_RESET = 0x0
        IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA = 0x8
        IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA_OFFSET = 3
        IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA_RESET = 0x0
 
        #class MW_IC : #Alarm
        # Definitions for Alarm_Alarm::IC_ALARM_READ
        IC_ALARM_READ = 0x40310
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P = 0x1
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P_OFFSET = 0
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N = 0x2
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N_OFFSET = 1
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P = 0x4
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P_OFFSET = 2
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N = 0x8
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N_OFFSET = 3
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P = 0x10
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P_OFFSET = 4
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N = 0x20
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N_OFFSET = 5
        IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80
        IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7
        IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC = 0x100
        IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8
        IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200
        IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9
        IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400
        IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10
        IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS = 0x1800
        IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11
        IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS = 0x6000
        IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS_OFFSET = 13
        IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS_RESET = 0x0
        IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000
        IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_STORED_ALARM_READ
        IC_STORED_ALARM_READ = 0x40314
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P = 0x1
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N = 0x2
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P = 0x4
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N = 0x8
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P = 0x10
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N = 0x20
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA
        IC_SUM_ALARM_ENA = 0x40318
        IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA = 0xffff
        IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA_OFFSET = 0
        IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_SUM_STORED_ENA
        IC_SUM_STORED_ENA = 0x4031c
        IC_SUM_STORED_ENA_IC_SUM_STORED_ENA = 0xffff
        IC_SUM_STORED_ENA_IC_SUM_STORED_ENA_OFFSET = 0
        IC_SUM_STORED_ENA_IC_SUM_STORED_ENA_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA
        IC_STORED_ALARM_ENA = 0x40320
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_ALARM_CLEAR
        IC_ALARM_CLEAR = 0x40324
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P = 0x1
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N = 0x2
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P = 0x4
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N = 0x8
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P = 0x10
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N = 0x20
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC = 0x100
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS = 0x6000
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0
 
        #class MW_IC : #Alarm
        # Definitions for Alarm_Alarm::IC_ALARM_READ_1
        IC_ALARM_READ_1 = 0x48310
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5P = 0x1
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5P_OFFSET = 0
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5P_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5N = 0x2
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5N_OFFSET = 1
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5N_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12P = 0x4
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12P_OFFSET = 2
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12P_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12N = 0x8
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12N_OFFSET = 3
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12N_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18P = 0x10
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18P_OFFSET = 4
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18P_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18N = 0x20
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18N_OFFSET = 5
        IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18N_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80
        IC_ALARM_READ_1_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7
        IC_ALARM_READ_1_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_DDS_LSYNC = 0x100
        IC_ALARM_READ_1_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8
        IC_ALARM_READ_1_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200
        IC_ALARM_READ_1_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9
        IC_ALARM_READ_1_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400
        IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10
        IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_TRIGGER_STATUS = 0x1800
        IC_ALARM_READ_1_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11
        IC_ALARM_READ_1_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_DATA_STATUS = 0x6000
        IC_ALARM_READ_1_IC_ALARM_READ_DATA_STATUS_OFFSET = 13
        IC_ALARM_READ_1_IC_ALARM_READ_DATA_STATUS_RESET = 0x0
        IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000
        IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_STORED_ALARM_READ_1
        IC_STORED_ALARM_READ_1 = 0x48314
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5P = 0x1
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5N = 0x2
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12P = 0x4
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12N = 0x8
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18P = 0x10
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18N = 0x20
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA_1
        IC_SUM_ALARM_ENA_1 = 0x48318
        IC_SUM_ALARM_ENA_1_IC_SUM_ALARM_ENA = 0xffff
        IC_SUM_ALARM_ENA_1_IC_SUM_ALARM_ENA_OFFSET = 0
        IC_SUM_ALARM_ENA_1_IC_SUM_ALARM_ENA_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_SUM_STORED_ENA_1
        IC_SUM_STORED_ENA_1 = 0x4831c
        IC_SUM_STORED_ENA_1_IC_SUM_STORED_ENA = 0xffff
        IC_SUM_STORED_ENA_1_IC_SUM_STORED_ENA_OFFSET = 0
        IC_SUM_STORED_ENA_1_IC_SUM_STORED_ENA_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA_1
        IC_STORED_ALARM_ENA_1 = 0x48320
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_ALARM_CLEAR_1
        IC_ALARM_CLEAR_1 = 0x48324
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5P = 0x1
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5N = 0x2
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12P = 0x4
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12N = 0x8
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18P = 0x10
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18N = 0x20
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DDS_LSYNC = 0x100
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DATA_STATUS = 0x6000
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0
 
        #class MW_IC : #Alarm
        # Definitions for Alarm_Alarm::IC_ALARM_READ_2
        IC_ALARM_READ_2 = 0x50310
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5P = 0x1
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5P_OFFSET = 0
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5P_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5N = 0x2
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5N_OFFSET = 1
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5N_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12P = 0x4
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12P_OFFSET = 2
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12P_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12N = 0x8
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12N_OFFSET = 3
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12N_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18P = 0x10
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18P_OFFSET = 4
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18P_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18N = 0x20
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18N_OFFSET = 5
        IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18N_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80
        IC_ALARM_READ_2_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7
        IC_ALARM_READ_2_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_DDS_LSYNC = 0x100
        IC_ALARM_READ_2_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8
        IC_ALARM_READ_2_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200
        IC_ALARM_READ_2_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9
        IC_ALARM_READ_2_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400
        IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10
        IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_TRIGGER_STATUS = 0x1800
        IC_ALARM_READ_2_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11
        IC_ALARM_READ_2_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_DATA_STATUS = 0x6000
        IC_ALARM_READ_2_IC_ALARM_READ_DATA_STATUS_OFFSET = 13
        IC_ALARM_READ_2_IC_ALARM_READ_DATA_STATUS_RESET = 0x0
        IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000
        IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_STORED_ALARM_READ_2
        IC_STORED_ALARM_READ_2 = 0x50314
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5P = 0x1
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5N = 0x2
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12P = 0x4
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12N = 0x8
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18P = 0x10
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18N = 0x20
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA_2
        IC_SUM_ALARM_ENA_2 = 0x50318
        IC_SUM_ALARM_ENA_2_IC_SUM_ALARM_ENA = 0xffff
        IC_SUM_ALARM_ENA_2_IC_SUM_ALARM_ENA_OFFSET = 0
        IC_SUM_ALARM_ENA_2_IC_SUM_ALARM_ENA_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_SUM_STORED_ENA_2
        IC_SUM_STORED_ENA_2 = 0x5031c
        IC_SUM_STORED_ENA_2_IC_SUM_STORED_ENA = 0xffff
        IC_SUM_STORED_ENA_2_IC_SUM_STORED_ENA_OFFSET = 0
        IC_SUM_STORED_ENA_2_IC_SUM_STORED_ENA_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA_2
        IC_STORED_ALARM_ENA_2 = 0x50320
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_ALARM_CLEAR_2
        IC_ALARM_CLEAR_2 = 0x50324
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5P = 0x1
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5N = 0x2
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12P = 0x4
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12N = 0x8
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18P = 0x10
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18N = 0x20
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DDS_LSYNC = 0x100
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DATA_STATUS = 0x6000
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0
 
        #class MW_IC : #Alarm
        # Definitions for Alarm_Alarm::IC_ALARM_READ_3
        IC_ALARM_READ_3 = 0x58310
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5P = 0x1
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5P_OFFSET = 0
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5P_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5N = 0x2
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5N_OFFSET = 1
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5N_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12P = 0x4
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12P_OFFSET = 2
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12P_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12N = 0x8
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12N_OFFSET = 3
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12N_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18P = 0x10
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18P_OFFSET = 4
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18P_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18N = 0x20
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18N_OFFSET = 5
        IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18N_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80
        IC_ALARM_READ_3_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7
        IC_ALARM_READ_3_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_DDS_LSYNC = 0x100
        IC_ALARM_READ_3_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8
        IC_ALARM_READ_3_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200
        IC_ALARM_READ_3_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9
        IC_ALARM_READ_3_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400
        IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10
        IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_TRIGGER_STATUS = 0x1800
        IC_ALARM_READ_3_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11
        IC_ALARM_READ_3_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_DATA_STATUS = 0x6000
        IC_ALARM_READ_3_IC_ALARM_READ_DATA_STATUS_OFFSET = 13
        IC_ALARM_READ_3_IC_ALARM_READ_DATA_STATUS_RESET = 0x0
        IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000
        IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_STORED_ALARM_READ_3
        IC_STORED_ALARM_READ_3 = 0x58314
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5P = 0x1
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5N = 0x2
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12P = 0x4
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12N = 0x8
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18P = 0x10
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18N = 0x20
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA_3
        IC_SUM_ALARM_ENA_3 = 0x58318
        IC_SUM_ALARM_ENA_3_IC_SUM_ALARM_ENA = 0xffff
        IC_SUM_ALARM_ENA_3_IC_SUM_ALARM_ENA_OFFSET = 0
        IC_SUM_ALARM_ENA_3_IC_SUM_ALARM_ENA_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_SUM_STORED_ENA_3
        IC_SUM_STORED_ENA_3 = 0x5831c
        IC_SUM_STORED_ENA_3_IC_SUM_STORED_ENA = 0xffff
        IC_SUM_STORED_ENA_3_IC_SUM_STORED_ENA_OFFSET = 0
        IC_SUM_STORED_ENA_3_IC_SUM_STORED_ENA_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA_3
        IC_STORED_ALARM_ENA_3 = 0x58320
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0
        # Definitions for Alarm_Alarm::IC_ALARM_CLEAR_3
        IC_ALARM_CLEAR_3 = 0x58324
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5P = 0x1
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5N = 0x2
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12P = 0x4
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12N = 0x8
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18P = 0x10
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18N = 0x20
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DDS_LSYNC = 0x100
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DATA_STATUS = 0x6000
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15
        IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0
 
        #class MW_IC : #Analog
        # Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL
        IC_DAC_TRIGGER_CTRL = 0x40060
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15
        IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_CTRL
        IC_DAC_CTRL = 0x401c4
        IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD = 0x1
        IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD_OFFSET = 0
        IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL = 0x2
        IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL_OFFSET = 1
        IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA = 0x4
        IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA_OFFSET = 2
        IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_ARM = 0x8
        IC_DAC_CTRL_IC_DAC_CTRL_ARM_OFFSET = 3
        IC_DAC_CTRL_IC_DAC_CTRL_ARM_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE = 0x10
        IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE_OFFSET = 4
        IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION = 0x20
        IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION_OFFSET = 5
        IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_RAM = 0x40
        IC_DAC_CTRL_IC_DAC_CTRL_RAM_OFFSET = 6
        IC_DAC_CTRL_IC_DAC_CTRL_RAM_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_TYPE = 0x80
        IC_DAC_CTRL_IC_DAC_CTRL_TYPE_OFFSET = 7
        IC_DAC_CTRL_IC_DAC_CTRL_TYPE_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_WAVE = 0x100
        IC_DAC_CTRL_IC_DAC_CTRL_WAVE_OFFSET = 8
        IC_DAC_CTRL_IC_DAC_CTRL_WAVE_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET = 0x200
        IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9
        IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET = 0x400
        IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10
        IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0
        IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE = 0x800
        IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11
        IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL
        IC_AC_PMU_DAC_CTRL = 0x401e0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15
        IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_LF_CTRL
        IC_AC_LF_CTRL = 0x401e4
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS = 0x1
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND = 0x80
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK = 0x1000
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001 = 0x8000
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001_OFFSET = 15
        IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_HF_CTRL
        IC_AC_HF_CTRL = 0x40208
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE = 0xff
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER = 0x3c
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE = 0x300
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10
        IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_LF_BASE_P
        IC_DAC_LF_BASE_P = 0x40340
        IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P = 0xffff
        IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P_OFFSET = 0
        IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_LF_BASE_N
        IC_DAC_LF_BASE_N = 0x40344
        IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N = 0xffff
        IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N_OFFSET = 0
        IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_HF_BASE_P
        IC_DAC_HF_BASE_P = 0x40348
        IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P = 0xffff
        IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P_OFFSET = 0
        IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_HF_BASE_N
        IC_DAC_HF_BASE_N = 0x4034c
        IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N = 0xffff
        IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N_OFFSET = 0
        IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1
        IC_ADC_AD7760_CTRL_REG1 = 0x40404
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4
        IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2
        IC_ADC_AD7760_CTRL_REG2 = 0x40408
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD = 0x8
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5
        IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG
        IC_ADC_AD7760_RESET_REG = 0x40418
        IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1
        IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0
        IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0
        IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC = 0x2
        IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1
        IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_LF_DIRECT
        IC_ADC_LF_DIRECT = 0x40420
        IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT = 0xffffffff
        IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT_OFFSET = 0
        IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_HF_DIRECT
        IC_ADC_HF_DIRECT = 0x40480
        IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT = 0xffff
        IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT_OFFSET = 0
        IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW
        IC_ADC_ACCU_DATA_LOW = 0x40540
        IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW = 0xffffffff
        IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW_OFFSET = 0
        IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH
        IC_ADC_ACCU_DATA_HIGH = 0x40544
        IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH = 0xffff
        IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0
        IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP_MIN
        IC_ADC_COMP_MIN = 0x40548
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA = 0x1ffffff
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA_OFFSET = 0
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA_RESET = 0x0
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST = 0xc000000
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST_OFFSET = 26
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST_RESET = 0x0
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES = 0xf0000000
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES_OFFSET = 28
        IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_MAX
        IC_ADC_MAX = 0x4054c
        IC_ADC_MAX_IC_ADC_MAX = 0x1ffffff
        IC_ADC_MAX_IC_ADC_MAX_OFFSET = 0
        IC_ADC_MAX_IC_ADC_MAX_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP1_LOW
        IC_ADC_COMP1_LOW = 0x40550
        IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW = 0x1ffffff
        IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW_OFFSET = 0
        IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP1_HIGH
        IC_ADC_COMP1_HIGH = 0x40554
        IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH = 0x1ffffff
        IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH_OFFSET = 0
        IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP2_LOW
        IC_ADC_COMP2_LOW = 0x40558
        IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW = 0x1ffffff
        IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW_OFFSET = 0
        IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP2_HIGH
        IC_ADC_COMP2_HIGH = 0x4055c
        IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH = 0x1ffffff
        IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH_OFFSET = 0
        IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_CTRL
        IC_ADC_CTRL = 0x40580
        IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL = 0x2
        IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL_OFFSET = 1
        IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL_RESET = 0x0
        IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA = 0x4
        IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA_OFFSET = 2
        IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA_RESET = 0x0
        IC_ADC_CTRL_IC_ADC_CTRL_ARM = 0x8
        IC_ADC_CTRL_IC_ADC_CTRL_ARM_OFFSET = 3
        IC_ADC_CTRL_IC_ADC_CTRL_ARM_RESET = 0x0
        IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE = 0x10
        IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE_OFFSET = 4
        IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE_RESET = 0x0
        IC_ADC_CTRL_IC_ADC_CTRL_RAM = 0x20
        IC_ADC_CTRL_IC_ADC_CTRL_RAM_OFFSET = 5
        IC_ADC_CTRL_IC_ADC_CTRL_RAM_RESET = 0x0
        IC_ADC_CTRL_IC_ADC_CTRL_LF_READY = 0x40
        IC_ADC_CTRL_IC_ADC_CTRL_LF_READY_OFFSET = 6
        IC_ADC_CTRL_IC_ADC_CTRL_LF_READY_RESET = 0x0
        IC_ADC_CTRL_IC_ADC_CTRL_COMP1 = 0x80
        IC_ADC_CTRL_IC_ADC_CTRL_COMP1_OFFSET = 7
        IC_ADC_CTRL_IC_ADC_CTRL_COMP1_RESET = 0x0
        IC_ADC_CTRL_IC_ADC_CTRL_COMP2 = 0x100
        IC_ADC_CTRL_IC_ADC_CTRL_COMP2_OFFSET = 8
        IC_ADC_CTRL_IC_ADC_CTRL_COMP2_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR
        IC_ADC_SAMPLE_START_ADDR = 0x40584
        IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR = 0x1fffff
        IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0
        IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT
        IC_ADC_SAMPLE_COUNT = 0x40588
        IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT = 0xffffffff
        IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_DECIMATION
        IC_ADC_DECIMATION = 0x4058c
        IC_ADC_DECIMATION_IC_ADC_DECIMATION = 0xffffffff
        IC_ADC_DECIMATION_IC_ADC_DECIMATION_OFFSET = 0
        IC_ADC_DECIMATION_IC_ADC_DECIMATION_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT
        IC_ADC_ACTUAL_SAMPLE_COUNT = 0x40590
        IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff
        IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_RAM_SIZE
        IC_ADC_RAM_SIZE = 0x40594
        IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE = 0xffffffff
        IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE_OFFSET = 0
        IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT
        IC_ADC_SEGMENT_COUNT = 0x40598
        IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT = 0xffff
        IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT_OFFSET = 0
        IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR
        IC_DAC_SAMPLE_START_ADDR = 0x40740
        IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR = 0x1fffff
        IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0
        IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR
        IC_DAC_SAMPLE_END_ADDR = 0x40744
        IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR = 0x1fffff
        IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0
        IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS
        IC_DAC_SAMPLE_INCREMENT_POS = 0x40748
        IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff
        IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0
        IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET
        IC_DAC_SAMPLE_START_OFFSET = 0x4074c
        IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff
        IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0
        IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW
        IC_DAC_SAMPLE_COUNT_LOW = 0x40750
        IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff
        IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0
        IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH
        IC_DAC_SAMPLE_COUNT_HIGH = 0x40754
        IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f
        IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0
        IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0
        IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20
        IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5
        IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT
        IC_DAC_ACTUAL_SAMPLE_COUNT = 0x40758
        IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff
        IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE
        IC_DAC_RAMP_START_VALUE = 0x40760
        IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE = 0xffffff
        IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE_OFFSET = 0
        IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE
        IC_DAC_RAMP_END_VALUE = 0x40764
        IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE = 0xffffff
        IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE_OFFSET = 0
        IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS
        IC_DAC_RAMP_INCREMENT_POS = 0x40768
        IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS = 0xffffff
        IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0
        IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE
        IC_DAC_RAMP_START_OFFSET_VALUE = 0x4076c
        IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff
        IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0
        IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG
        IC_DAC_RAMP_INCREMENT_NEG = 0x40770
        IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff
        IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0
        IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SCALE
        IC_DAC_SCALE = 0x40780
        IC_DAC_SCALE_IC_DAC_SCALE = 0x1ffff
        IC_DAC_SCALE_IC_DAC_SCALE_OFFSET = 0
        IC_DAC_SCALE_IC_DAC_SCALE_RESET = 0x0
        # Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT
        IC_UP_DOWN_CHANGE_COUNT = 0x40784
        IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT = 0xff
        IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0
        IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_STATUS
        IC_DAC_STATUS = 0x40788
        IC_DAC_STATUS_IC_DAC_STATUS = 0x1
        IC_DAC_STATUS_IC_DAC_STATUS_OFFSET = 0
        IC_DAC_STATUS_IC_DAC_STATUS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_PICO
        IC_DAC_PICO = 0x4078c
        IC_DAC_PICO_IC_DAC_PICO = 0xffffffff
        IC_DAC_PICO_IC_DAC_PICO_OFFSET = 0
        IC_DAC_PICO_IC_DAC_PICO_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAM_SIZE
        IC_DAC_RAM_SIZE = 0x40790
        IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE = 0xffffffff
        IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE_OFFSET = 0
        IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE_RESET = 0x0
 
        #class MW_IC : #Analog
        # Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL_1
        IC_DAC_TRIGGER_CTRL_1 = 0x48060
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15
        IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_CTRL_1
        IC_DAC_CTRL_1 = 0x481c4
        IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_PD = 0x1
        IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_PD_OFFSET = 0
        IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_PD_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_SEL = 0x2
        IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_SEL_OFFSET = 1
        IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_SEL_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_LF_ENA = 0x4
        IC_DAC_CTRL_1_IC_DAC_CTRL_LF_ENA_OFFSET = 2
        IC_DAC_CTRL_1_IC_DAC_CTRL_LF_ENA_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_ARM = 0x8
        IC_DAC_CTRL_1_IC_DAC_CTRL_ARM_OFFSET = 3
        IC_DAC_CTRL_1_IC_DAC_CTRL_ARM_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_SAMPLE = 0x10
        IC_DAC_CTRL_1_IC_DAC_CTRL_SAMPLE_OFFSET = 4
        IC_DAC_CTRL_1_IC_DAC_CTRL_SAMPLE_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_DIRECTION = 0x20
        IC_DAC_CTRL_1_IC_DAC_CTRL_DIRECTION_OFFSET = 5
        IC_DAC_CTRL_1_IC_DAC_CTRL_DIRECTION_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_RAM = 0x40
        IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_OFFSET = 6
        IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_TYPE = 0x80
        IC_DAC_CTRL_1_IC_DAC_CTRL_TYPE_OFFSET = 7
        IC_DAC_CTRL_1_IC_DAC_CTRL_TYPE_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_WAVE = 0x100
        IC_DAC_CTRL_1_IC_DAC_CTRL_WAVE_OFFSET = 8
        IC_DAC_CTRL_1_IC_DAC_CTRL_WAVE_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_CLK_RESET = 0x200
        IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9
        IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_DAC_CLK_RESET = 0x400
        IC_DAC_CTRL_1_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10
        IC_DAC_CTRL_1_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0
        IC_DAC_CTRL_1_IC_DAC_CTRL_UP_DN_MODE = 0x800
        IC_DAC_CTRL_1_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11
        IC_DAC_CTRL_1_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL_1
        IC_AC_PMU_DAC_CTRL_1 = 0x481e0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15
        IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_LF_CTRL_1
        IC_AC_LF_CTRL_1 = 0x481e4
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_DDS = 0x1
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_GND = 0x80
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_GBS_CLK = 0x1000
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_X1001 = 0x8000
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_X1001_OFFSET = 15
        IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_X1001_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_HF_CTRL_1
        IC_AC_HF_CTRL_1 = 0x48208
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_RANGE = 0xff
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_FILTER = 0x3c
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_RANGE = 0x300
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10
        IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_LF_BASE_P_1
        IC_DAC_LF_BASE_P_1 = 0x48340
        IC_DAC_LF_BASE_P_1_IC_DAC_LF_BASE_P = 0xffff
        IC_DAC_LF_BASE_P_1_IC_DAC_LF_BASE_P_OFFSET = 0
        IC_DAC_LF_BASE_P_1_IC_DAC_LF_BASE_P_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_LF_BASE_N_1
        IC_DAC_LF_BASE_N_1 = 0x48344
        IC_DAC_LF_BASE_N_1_IC_DAC_LF_BASE_N = 0xffff
        IC_DAC_LF_BASE_N_1_IC_DAC_LF_BASE_N_OFFSET = 0
        IC_DAC_LF_BASE_N_1_IC_DAC_LF_BASE_N_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_HF_BASE_P_1
        IC_DAC_HF_BASE_P_1 = 0x48348
        IC_DAC_HF_BASE_P_1_IC_DAC_HF_BASE_P = 0xffff
        IC_DAC_HF_BASE_P_1_IC_DAC_HF_BASE_P_OFFSET = 0
        IC_DAC_HF_BASE_P_1_IC_DAC_HF_BASE_P_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_HF_BASE_N_1
        IC_DAC_HF_BASE_N_1 = 0x4834c
        IC_DAC_HF_BASE_N_1_IC_DAC_HF_BASE_N = 0xffff
        IC_DAC_HF_BASE_N_1_IC_DAC_HF_BASE_N_OFFSET = 0
        IC_DAC_HF_BASE_N_1_IC_DAC_HF_BASE_N_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1_1
        IC_ADC_AD7760_CTRL_REG1_1 = 0x48404
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4
        IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2_1
        IC_ADC_AD7760_CTRL_REG2_1 = 0x48408
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_PD = 0x8
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5
        IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG_1
        IC_ADC_AD7760_RESET_REG_1 = 0x48418
        IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1
        IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0
        IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0
        IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_SYNC = 0x2
        IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1
        IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_LF_DIRECT_1
        IC_ADC_LF_DIRECT_1 = 0x48420
        IC_ADC_LF_DIRECT_1_IC_ADC_LF_DIRECT = 0xffffffff
        IC_ADC_LF_DIRECT_1_IC_ADC_LF_DIRECT_OFFSET = 0
        IC_ADC_LF_DIRECT_1_IC_ADC_LF_DIRECT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_HF_DIRECT_1
        IC_ADC_HF_DIRECT_1 = 0x48480
        IC_ADC_HF_DIRECT_1_IC_ADC_HF_DIRECT = 0xffff
        IC_ADC_HF_DIRECT_1_IC_ADC_HF_DIRECT_OFFSET = 0
        IC_ADC_HF_DIRECT_1_IC_ADC_HF_DIRECT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW_1
        IC_ADC_ACCU_DATA_LOW_1 = 0x48540
        IC_ADC_ACCU_DATA_LOW_1_IC_ADC_ACCU_DATA_LOW = 0xffffffff
        IC_ADC_ACCU_DATA_LOW_1_IC_ADC_ACCU_DATA_LOW_OFFSET = 0
        IC_ADC_ACCU_DATA_LOW_1_IC_ADC_ACCU_DATA_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH_1
        IC_ADC_ACCU_DATA_HIGH_1 = 0x48544
        IC_ADC_ACCU_DATA_HIGH_1_IC_ADC_ACCU_DATA_HIGH = 0xffff
        IC_ADC_ACCU_DATA_HIGH_1_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0
        IC_ADC_ACCU_DATA_HIGH_1_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP_MIN_1
        IC_ADC_COMP_MIN_1 = 0x48548
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_DATA = 0x1ffffff
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_DATA_OFFSET = 0
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_DATA_RESET = 0x0
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_HYST = 0xc000000
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_HYST_OFFSET = 26
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_HYST_RESET = 0x0
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_LINES = 0xf0000000
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_LINES_OFFSET = 28
        IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_LINES_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_MAX_1
        IC_ADC_MAX_1 = 0x4854c
        IC_ADC_MAX_1_IC_ADC_MAX = 0x1ffffff
        IC_ADC_MAX_1_IC_ADC_MAX_OFFSET = 0
        IC_ADC_MAX_1_IC_ADC_MAX_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP1_LOW_1
        IC_ADC_COMP1_LOW_1 = 0x48550
        IC_ADC_COMP1_LOW_1_IC_ADC_COMP1_LOW = 0x1ffffff
        IC_ADC_COMP1_LOW_1_IC_ADC_COMP1_LOW_OFFSET = 0
        IC_ADC_COMP1_LOW_1_IC_ADC_COMP1_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP1_HIGH_1
        IC_ADC_COMP1_HIGH_1 = 0x48554
        IC_ADC_COMP1_HIGH_1_IC_ADC_COMP1_HIGH = 0x1ffffff
        IC_ADC_COMP1_HIGH_1_IC_ADC_COMP1_HIGH_OFFSET = 0
        IC_ADC_COMP1_HIGH_1_IC_ADC_COMP1_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP2_LOW_1
        IC_ADC_COMP2_LOW_1 = 0x48558
        IC_ADC_COMP2_LOW_1_IC_ADC_COMP2_LOW = 0x1ffffff
        IC_ADC_COMP2_LOW_1_IC_ADC_COMP2_LOW_OFFSET = 0
        IC_ADC_COMP2_LOW_1_IC_ADC_COMP2_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP2_HIGH_1
        IC_ADC_COMP2_HIGH_1 = 0x4855c
        IC_ADC_COMP2_HIGH_1_IC_ADC_COMP2_HIGH = 0x1ffffff
        IC_ADC_COMP2_HIGH_1_IC_ADC_COMP2_HIGH_OFFSET = 0
        IC_ADC_COMP2_HIGH_1_IC_ADC_COMP2_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_CTRL_1
        IC_ADC_CTRL_1 = 0x48580
        IC_ADC_CTRL_1_IC_ADC_CTRL_CLK_SEL = 0x2
        IC_ADC_CTRL_1_IC_ADC_CTRL_CLK_SEL_OFFSET = 1
        IC_ADC_CTRL_1_IC_ADC_CTRL_CLK_SEL_RESET = 0x0
        IC_ADC_CTRL_1_IC_ADC_CTRL_LF_ENA = 0x4
        IC_ADC_CTRL_1_IC_ADC_CTRL_LF_ENA_OFFSET = 2
        IC_ADC_CTRL_1_IC_ADC_CTRL_LF_ENA_RESET = 0x0
        IC_ADC_CTRL_1_IC_ADC_CTRL_ARM = 0x8
        IC_ADC_CTRL_1_IC_ADC_CTRL_ARM_OFFSET = 3
        IC_ADC_CTRL_1_IC_ADC_CTRL_ARM_RESET = 0x0
        IC_ADC_CTRL_1_IC_ADC_CTRL_SAMPLE = 0x10
        IC_ADC_CTRL_1_IC_ADC_CTRL_SAMPLE_OFFSET = 4
        IC_ADC_CTRL_1_IC_ADC_CTRL_SAMPLE_RESET = 0x0
        IC_ADC_CTRL_1_IC_ADC_CTRL_RAM = 0x20
        IC_ADC_CTRL_1_IC_ADC_CTRL_RAM_OFFSET = 5
        IC_ADC_CTRL_1_IC_ADC_CTRL_RAM_RESET = 0x0
        IC_ADC_CTRL_1_IC_ADC_CTRL_LF_READY = 0x40
        IC_ADC_CTRL_1_IC_ADC_CTRL_LF_READY_OFFSET = 6
        IC_ADC_CTRL_1_IC_ADC_CTRL_LF_READY_RESET = 0x0
        IC_ADC_CTRL_1_IC_ADC_CTRL_COMP1 = 0x80
        IC_ADC_CTRL_1_IC_ADC_CTRL_COMP1_OFFSET = 7
        IC_ADC_CTRL_1_IC_ADC_CTRL_COMP1_RESET = 0x0
        IC_ADC_CTRL_1_IC_ADC_CTRL_COMP2 = 0x100
        IC_ADC_CTRL_1_IC_ADC_CTRL_COMP2_OFFSET = 8
        IC_ADC_CTRL_1_IC_ADC_CTRL_COMP2_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR_1
        IC_ADC_SAMPLE_START_ADDR_1 = 0x48584
        IC_ADC_SAMPLE_START_ADDR_1_IC_ADC_SAMPLE_START_ADDR = 0x1fffff
        IC_ADC_SAMPLE_START_ADDR_1_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0
        IC_ADC_SAMPLE_START_ADDR_1_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT_1
        IC_ADC_SAMPLE_COUNT_1 = 0x48588
        IC_ADC_SAMPLE_COUNT_1_IC_ADC_SAMPLE_COUNT = 0xffffffff
        IC_ADC_SAMPLE_COUNT_1_IC_ADC_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_SAMPLE_COUNT_1_IC_ADC_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_DECIMATION_1
        IC_ADC_DECIMATION_1 = 0x4858c
        IC_ADC_DECIMATION_1_IC_ADC_DECIMATION = 0xffffffff
        IC_ADC_DECIMATION_1_IC_ADC_DECIMATION_OFFSET = 0
        IC_ADC_DECIMATION_1_IC_ADC_DECIMATION_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT_1
        IC_ADC_ACTUAL_SAMPLE_COUNT_1 = 0x48590
        IC_ADC_ACTUAL_SAMPLE_COUNT_1_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff
        IC_ADC_ACTUAL_SAMPLE_COUNT_1_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_ACTUAL_SAMPLE_COUNT_1_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_RAM_SIZE_1
        IC_ADC_RAM_SIZE_1 = 0x48594
        IC_ADC_RAM_SIZE_1_IC_ADC_RAM_SIZE = 0xffffffff
        IC_ADC_RAM_SIZE_1_IC_ADC_RAM_SIZE_OFFSET = 0
        IC_ADC_RAM_SIZE_1_IC_ADC_RAM_SIZE_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT_1
        IC_ADC_SEGMENT_COUNT_1 = 0x48598
        IC_ADC_SEGMENT_COUNT_1_IC_ADC_SEGMENT_COUNT = 0xffff
        IC_ADC_SEGMENT_COUNT_1_IC_ADC_SEGMENT_COUNT_OFFSET = 0
        IC_ADC_SEGMENT_COUNT_1_IC_ADC_SEGMENT_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR_1
        IC_DAC_SAMPLE_START_ADDR_1 = 0x48740
        IC_DAC_SAMPLE_START_ADDR_1_IC_DAC_SAMPLE_START_ADDR = 0x1fffff
        IC_DAC_SAMPLE_START_ADDR_1_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0
        IC_DAC_SAMPLE_START_ADDR_1_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR_1
        IC_DAC_SAMPLE_END_ADDR_1 = 0x48744
        IC_DAC_SAMPLE_END_ADDR_1_IC_DAC_SAMPLE_END_ADDR = 0x1fffff
        IC_DAC_SAMPLE_END_ADDR_1_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0
        IC_DAC_SAMPLE_END_ADDR_1_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS_1
        IC_DAC_SAMPLE_INCREMENT_POS_1 = 0x48748
        IC_DAC_SAMPLE_INCREMENT_POS_1_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff
        IC_DAC_SAMPLE_INCREMENT_POS_1_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0
        IC_DAC_SAMPLE_INCREMENT_POS_1_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET_1
        IC_DAC_SAMPLE_START_OFFSET_1 = 0x4874c
        IC_DAC_SAMPLE_START_OFFSET_1_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff
        IC_DAC_SAMPLE_START_OFFSET_1_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0
        IC_DAC_SAMPLE_START_OFFSET_1_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW_1
        IC_DAC_SAMPLE_COUNT_LOW_1 = 0x48750
        IC_DAC_SAMPLE_COUNT_LOW_1_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff
        IC_DAC_SAMPLE_COUNT_LOW_1_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0
        IC_DAC_SAMPLE_COUNT_LOW_1_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH_1
        IC_DAC_SAMPLE_COUNT_HIGH_1 = 0x48754
        IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f
        IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0
        IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0
        IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20
        IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5
        IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT_1
        IC_DAC_ACTUAL_SAMPLE_COUNT_1 = 0x48758
        IC_DAC_ACTUAL_SAMPLE_COUNT_1_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff
        IC_DAC_ACTUAL_SAMPLE_COUNT_1_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_ACTUAL_SAMPLE_COUNT_1_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE_1
        IC_DAC_RAMP_START_VALUE_1 = 0x48760
        IC_DAC_RAMP_START_VALUE_1_IC_DAC_RAMP_START_VALUE = 0xffffff
        IC_DAC_RAMP_START_VALUE_1_IC_DAC_RAMP_START_VALUE_OFFSET = 0
        IC_DAC_RAMP_START_VALUE_1_IC_DAC_RAMP_START_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE_1
        IC_DAC_RAMP_END_VALUE_1 = 0x48764
        IC_DAC_RAMP_END_VALUE_1_IC_DAC_RAMP_END_VALUE = 0xffffff
        IC_DAC_RAMP_END_VALUE_1_IC_DAC_RAMP_END_VALUE_OFFSET = 0
        IC_DAC_RAMP_END_VALUE_1_IC_DAC_RAMP_END_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS_1
        IC_DAC_RAMP_INCREMENT_POS_1 = 0x48768
        IC_DAC_RAMP_INCREMENT_POS_1_IC_DAC_RAMP_INCREMENT_POS = 0xffffff
        IC_DAC_RAMP_INCREMENT_POS_1_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0
        IC_DAC_RAMP_INCREMENT_POS_1_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE_1
        IC_DAC_RAMP_START_OFFSET_VALUE_1 = 0x4876c
        IC_DAC_RAMP_START_OFFSET_VALUE_1_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff
        IC_DAC_RAMP_START_OFFSET_VALUE_1_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0
        IC_DAC_RAMP_START_OFFSET_VALUE_1_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG_1
        IC_DAC_RAMP_INCREMENT_NEG_1 = 0x48770
        IC_DAC_RAMP_INCREMENT_NEG_1_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff
        IC_DAC_RAMP_INCREMENT_NEG_1_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0
        IC_DAC_RAMP_INCREMENT_NEG_1_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SCALE_1
        IC_DAC_SCALE_1 = 0x48780
        IC_DAC_SCALE_1_IC_DAC_SCALE = 0x1ffff
        IC_DAC_SCALE_1_IC_DAC_SCALE_OFFSET = 0
        IC_DAC_SCALE_1_IC_DAC_SCALE_RESET = 0x0
        # Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT_1
        IC_UP_DOWN_CHANGE_COUNT_1 = 0x48784
        IC_UP_DOWN_CHANGE_COUNT_1_IC_UP_DOWN_CHANGE_COUNT = 0xff
        IC_UP_DOWN_CHANGE_COUNT_1_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0
        IC_UP_DOWN_CHANGE_COUNT_1_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_STATUS_1
        IC_DAC_STATUS_1 = 0x48788
        IC_DAC_STATUS_1_IC_DAC_STATUS = 0x1
        IC_DAC_STATUS_1_IC_DAC_STATUS_OFFSET = 0
        IC_DAC_STATUS_1_IC_DAC_STATUS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_PICO_1
        IC_DAC_PICO_1 = 0x4878c
        IC_DAC_PICO_1_IC_DAC_PICO = 0xffffffff
        IC_DAC_PICO_1_IC_DAC_PICO_OFFSET = 0
        IC_DAC_PICO_1_IC_DAC_PICO_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAM_SIZE_1
        IC_DAC_RAM_SIZE_1 = 0x48790
        IC_DAC_RAM_SIZE_1_IC_DAC_RAM_SIZE = 0xffffffff
        IC_DAC_RAM_SIZE_1_IC_DAC_RAM_SIZE_OFFSET = 0
        IC_DAC_RAM_SIZE_1_IC_DAC_RAM_SIZE_RESET = 0x0
 
        #class MW_IC : #Analog
        # Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL_2
        IC_DAC_TRIGGER_CTRL_2 = 0x50060
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15
        IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_CTRL_2
        IC_DAC_CTRL_2 = 0x501c4
        IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_PD = 0x1
        IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_PD_OFFSET = 0
        IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_PD_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_SEL = 0x2
        IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_SEL_OFFSET = 1
        IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_SEL_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_LF_ENA = 0x4
        IC_DAC_CTRL_2_IC_DAC_CTRL_LF_ENA_OFFSET = 2
        IC_DAC_CTRL_2_IC_DAC_CTRL_LF_ENA_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_ARM = 0x8
        IC_DAC_CTRL_2_IC_DAC_CTRL_ARM_OFFSET = 3
        IC_DAC_CTRL_2_IC_DAC_CTRL_ARM_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_SAMPLE = 0x10
        IC_DAC_CTRL_2_IC_DAC_CTRL_SAMPLE_OFFSET = 4
        IC_DAC_CTRL_2_IC_DAC_CTRL_SAMPLE_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_DIRECTION = 0x20
        IC_DAC_CTRL_2_IC_DAC_CTRL_DIRECTION_OFFSET = 5
        IC_DAC_CTRL_2_IC_DAC_CTRL_DIRECTION_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_RAM = 0x40
        IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_OFFSET = 6
        IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_TYPE = 0x80
        IC_DAC_CTRL_2_IC_DAC_CTRL_TYPE_OFFSET = 7
        IC_DAC_CTRL_2_IC_DAC_CTRL_TYPE_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_WAVE = 0x100
        IC_DAC_CTRL_2_IC_DAC_CTRL_WAVE_OFFSET = 8
        IC_DAC_CTRL_2_IC_DAC_CTRL_WAVE_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_CLK_RESET = 0x200
        IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9
        IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_DAC_CLK_RESET = 0x400
        IC_DAC_CTRL_2_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10
        IC_DAC_CTRL_2_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0
        IC_DAC_CTRL_2_IC_DAC_CTRL_UP_DN_MODE = 0x800
        IC_DAC_CTRL_2_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11
        IC_DAC_CTRL_2_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL_2
        IC_AC_PMU_DAC_CTRL_2 = 0x501e0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15
        IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_LF_CTRL_2
        IC_AC_LF_CTRL_2 = 0x501e4
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_DDS = 0x1
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_GND = 0x80
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_GBS_CLK = 0x1000
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_X1001 = 0x8000
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_X1001_OFFSET = 15
        IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_X1001_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_HF_CTRL_2
        IC_AC_HF_CTRL_2 = 0x50208
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_RANGE = 0xff
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_FILTER = 0x3c
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_RANGE = 0x300
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10
        IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_LF_BASE_P_2
        IC_DAC_LF_BASE_P_2 = 0x50340
        IC_DAC_LF_BASE_P_2_IC_DAC_LF_BASE_P = 0xffff
        IC_DAC_LF_BASE_P_2_IC_DAC_LF_BASE_P_OFFSET = 0
        IC_DAC_LF_BASE_P_2_IC_DAC_LF_BASE_P_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_LF_BASE_N_2
        IC_DAC_LF_BASE_N_2 = 0x50344
        IC_DAC_LF_BASE_N_2_IC_DAC_LF_BASE_N = 0xffff
        IC_DAC_LF_BASE_N_2_IC_DAC_LF_BASE_N_OFFSET = 0
        IC_DAC_LF_BASE_N_2_IC_DAC_LF_BASE_N_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_HF_BASE_P_2
        IC_DAC_HF_BASE_P_2 = 0x50348
        IC_DAC_HF_BASE_P_2_IC_DAC_HF_BASE_P = 0xffff
        IC_DAC_HF_BASE_P_2_IC_DAC_HF_BASE_P_OFFSET = 0
        IC_DAC_HF_BASE_P_2_IC_DAC_HF_BASE_P_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_HF_BASE_N_2
        IC_DAC_HF_BASE_N_2 = 0x5034c
        IC_DAC_HF_BASE_N_2_IC_DAC_HF_BASE_N = 0xffff
        IC_DAC_HF_BASE_N_2_IC_DAC_HF_BASE_N_OFFSET = 0
        IC_DAC_HF_BASE_N_2_IC_DAC_HF_BASE_N_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1_2
        IC_ADC_AD7760_CTRL_REG1_2 = 0x50404
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4
        IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2_2
        IC_ADC_AD7760_CTRL_REG2_2 = 0x50408
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_PD = 0x8
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5
        IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG_2
        IC_ADC_AD7760_RESET_REG_2 = 0x50418
        IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1
        IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0
        IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0
        IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_SYNC = 0x2
        IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1
        IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_LF_DIRECT_2
        IC_ADC_LF_DIRECT_2 = 0x50420
        IC_ADC_LF_DIRECT_2_IC_ADC_LF_DIRECT = 0xffffffff
        IC_ADC_LF_DIRECT_2_IC_ADC_LF_DIRECT_OFFSET = 0
        IC_ADC_LF_DIRECT_2_IC_ADC_LF_DIRECT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_HF_DIRECT_2
        IC_ADC_HF_DIRECT_2 = 0x50480
        IC_ADC_HF_DIRECT_2_IC_ADC_HF_DIRECT = 0xffff
        IC_ADC_HF_DIRECT_2_IC_ADC_HF_DIRECT_OFFSET = 0
        IC_ADC_HF_DIRECT_2_IC_ADC_HF_DIRECT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW_2
        IC_ADC_ACCU_DATA_LOW_2 = 0x50540
        IC_ADC_ACCU_DATA_LOW_2_IC_ADC_ACCU_DATA_LOW = 0xffffffff
        IC_ADC_ACCU_DATA_LOW_2_IC_ADC_ACCU_DATA_LOW_OFFSET = 0
        IC_ADC_ACCU_DATA_LOW_2_IC_ADC_ACCU_DATA_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH_2
        IC_ADC_ACCU_DATA_HIGH_2 = 0x50544
        IC_ADC_ACCU_DATA_HIGH_2_IC_ADC_ACCU_DATA_HIGH = 0xffff
        IC_ADC_ACCU_DATA_HIGH_2_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0
        IC_ADC_ACCU_DATA_HIGH_2_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP_MIN_2
        IC_ADC_COMP_MIN_2 = 0x50548
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_DATA = 0x1ffffff
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_DATA_OFFSET = 0
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_DATA_RESET = 0x0
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_HYST = 0xc000000
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_HYST_OFFSET = 26
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_HYST_RESET = 0x0
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_LINES = 0xf0000000
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_LINES_OFFSET = 28
        IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_LINES_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_MAX_2
        IC_ADC_MAX_2 = 0x5054c
        IC_ADC_MAX_2_IC_ADC_MAX = 0x1ffffff
        IC_ADC_MAX_2_IC_ADC_MAX_OFFSET = 0
        IC_ADC_MAX_2_IC_ADC_MAX_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP1_LOW_2
        IC_ADC_COMP1_LOW_2 = 0x50550
        IC_ADC_COMP1_LOW_2_IC_ADC_COMP1_LOW = 0x1ffffff
        IC_ADC_COMP1_LOW_2_IC_ADC_COMP1_LOW_OFFSET = 0
        IC_ADC_COMP1_LOW_2_IC_ADC_COMP1_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP1_HIGH_2
        IC_ADC_COMP1_HIGH_2 = 0x50554
        IC_ADC_COMP1_HIGH_2_IC_ADC_COMP1_HIGH = 0x1ffffff
        IC_ADC_COMP1_HIGH_2_IC_ADC_COMP1_HIGH_OFFSET = 0
        IC_ADC_COMP1_HIGH_2_IC_ADC_COMP1_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP2_LOW_2
        IC_ADC_COMP2_LOW_2 = 0x50558
        IC_ADC_COMP2_LOW_2_IC_ADC_COMP2_LOW = 0x1ffffff
        IC_ADC_COMP2_LOW_2_IC_ADC_COMP2_LOW_OFFSET = 0
        IC_ADC_COMP2_LOW_2_IC_ADC_COMP2_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP2_HIGH_2
        IC_ADC_COMP2_HIGH_2 = 0x5055c
        IC_ADC_COMP2_HIGH_2_IC_ADC_COMP2_HIGH = 0x1ffffff
        IC_ADC_COMP2_HIGH_2_IC_ADC_COMP2_HIGH_OFFSET = 0
        IC_ADC_COMP2_HIGH_2_IC_ADC_COMP2_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_CTRL_2
        IC_ADC_CTRL_2 = 0x50580
        IC_ADC_CTRL_2_IC_ADC_CTRL_CLK_SEL = 0x2
        IC_ADC_CTRL_2_IC_ADC_CTRL_CLK_SEL_OFFSET = 1
        IC_ADC_CTRL_2_IC_ADC_CTRL_CLK_SEL_RESET = 0x0
        IC_ADC_CTRL_2_IC_ADC_CTRL_LF_ENA = 0x4
        IC_ADC_CTRL_2_IC_ADC_CTRL_LF_ENA_OFFSET = 2
        IC_ADC_CTRL_2_IC_ADC_CTRL_LF_ENA_RESET = 0x0
        IC_ADC_CTRL_2_IC_ADC_CTRL_ARM = 0x8
        IC_ADC_CTRL_2_IC_ADC_CTRL_ARM_OFFSET = 3
        IC_ADC_CTRL_2_IC_ADC_CTRL_ARM_RESET = 0x0
        IC_ADC_CTRL_2_IC_ADC_CTRL_SAMPLE = 0x10
        IC_ADC_CTRL_2_IC_ADC_CTRL_SAMPLE_OFFSET = 4
        IC_ADC_CTRL_2_IC_ADC_CTRL_SAMPLE_RESET = 0x0
        IC_ADC_CTRL_2_IC_ADC_CTRL_RAM = 0x20
        IC_ADC_CTRL_2_IC_ADC_CTRL_RAM_OFFSET = 5
        IC_ADC_CTRL_2_IC_ADC_CTRL_RAM_RESET = 0x0
        IC_ADC_CTRL_2_IC_ADC_CTRL_LF_READY = 0x40
        IC_ADC_CTRL_2_IC_ADC_CTRL_LF_READY_OFFSET = 6
        IC_ADC_CTRL_2_IC_ADC_CTRL_LF_READY_RESET = 0x0
        IC_ADC_CTRL_2_IC_ADC_CTRL_COMP1 = 0x80
        IC_ADC_CTRL_2_IC_ADC_CTRL_COMP1_OFFSET = 7
        IC_ADC_CTRL_2_IC_ADC_CTRL_COMP1_RESET = 0x0
        IC_ADC_CTRL_2_IC_ADC_CTRL_COMP2 = 0x100
        IC_ADC_CTRL_2_IC_ADC_CTRL_COMP2_OFFSET = 8
        IC_ADC_CTRL_2_IC_ADC_CTRL_COMP2_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR_2
        IC_ADC_SAMPLE_START_ADDR_2 = 0x50584
        IC_ADC_SAMPLE_START_ADDR_2_IC_ADC_SAMPLE_START_ADDR = 0x1fffff
        IC_ADC_SAMPLE_START_ADDR_2_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0
        IC_ADC_SAMPLE_START_ADDR_2_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT_2
        IC_ADC_SAMPLE_COUNT_2 = 0x50588
        IC_ADC_SAMPLE_COUNT_2_IC_ADC_SAMPLE_COUNT = 0xffffffff
        IC_ADC_SAMPLE_COUNT_2_IC_ADC_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_SAMPLE_COUNT_2_IC_ADC_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_DECIMATION_2
        IC_ADC_DECIMATION_2 = 0x5058c
        IC_ADC_DECIMATION_2_IC_ADC_DECIMATION = 0xffffffff
        IC_ADC_DECIMATION_2_IC_ADC_DECIMATION_OFFSET = 0
        IC_ADC_DECIMATION_2_IC_ADC_DECIMATION_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT_2
        IC_ADC_ACTUAL_SAMPLE_COUNT_2 = 0x50590
        IC_ADC_ACTUAL_SAMPLE_COUNT_2_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff
        IC_ADC_ACTUAL_SAMPLE_COUNT_2_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_ACTUAL_SAMPLE_COUNT_2_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_RAM_SIZE_2
        IC_ADC_RAM_SIZE_2 = 0x50594
        IC_ADC_RAM_SIZE_2_IC_ADC_RAM_SIZE = 0xffffffff
        IC_ADC_RAM_SIZE_2_IC_ADC_RAM_SIZE_OFFSET = 0
        IC_ADC_RAM_SIZE_2_IC_ADC_RAM_SIZE_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT_2
        IC_ADC_SEGMENT_COUNT_2 = 0x50598
        IC_ADC_SEGMENT_COUNT_2_IC_ADC_SEGMENT_COUNT = 0xffff
        IC_ADC_SEGMENT_COUNT_2_IC_ADC_SEGMENT_COUNT_OFFSET = 0
        IC_ADC_SEGMENT_COUNT_2_IC_ADC_SEGMENT_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR_2
        IC_DAC_SAMPLE_START_ADDR_2 = 0x50740
        IC_DAC_SAMPLE_START_ADDR_2_IC_DAC_SAMPLE_START_ADDR = 0x1fffff
        IC_DAC_SAMPLE_START_ADDR_2_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0
        IC_DAC_SAMPLE_START_ADDR_2_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR_2
        IC_DAC_SAMPLE_END_ADDR_2 = 0x50744
        IC_DAC_SAMPLE_END_ADDR_2_IC_DAC_SAMPLE_END_ADDR = 0x1fffff
        IC_DAC_SAMPLE_END_ADDR_2_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0
        IC_DAC_SAMPLE_END_ADDR_2_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS_2
        IC_DAC_SAMPLE_INCREMENT_POS_2 = 0x50748
        IC_DAC_SAMPLE_INCREMENT_POS_2_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff
        IC_DAC_SAMPLE_INCREMENT_POS_2_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0
        IC_DAC_SAMPLE_INCREMENT_POS_2_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET_2
        IC_DAC_SAMPLE_START_OFFSET_2 = 0x5074c
        IC_DAC_SAMPLE_START_OFFSET_2_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff
        IC_DAC_SAMPLE_START_OFFSET_2_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0
        IC_DAC_SAMPLE_START_OFFSET_2_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW_2
        IC_DAC_SAMPLE_COUNT_LOW_2 = 0x50750
        IC_DAC_SAMPLE_COUNT_LOW_2_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff
        IC_DAC_SAMPLE_COUNT_LOW_2_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0
        IC_DAC_SAMPLE_COUNT_LOW_2_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH_2
        IC_DAC_SAMPLE_COUNT_HIGH_2 = 0x50754
        IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f
        IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0
        IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0
        IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20
        IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5
        IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT_2
        IC_DAC_ACTUAL_SAMPLE_COUNT_2 = 0x50758
        IC_DAC_ACTUAL_SAMPLE_COUNT_2_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff
        IC_DAC_ACTUAL_SAMPLE_COUNT_2_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_ACTUAL_SAMPLE_COUNT_2_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE_2
        IC_DAC_RAMP_START_VALUE_2 = 0x50760
        IC_DAC_RAMP_START_VALUE_2_IC_DAC_RAMP_START_VALUE = 0xffffff
        IC_DAC_RAMP_START_VALUE_2_IC_DAC_RAMP_START_VALUE_OFFSET = 0
        IC_DAC_RAMP_START_VALUE_2_IC_DAC_RAMP_START_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE_2
        IC_DAC_RAMP_END_VALUE_2 = 0x50764
        IC_DAC_RAMP_END_VALUE_2_IC_DAC_RAMP_END_VALUE = 0xffffff
        IC_DAC_RAMP_END_VALUE_2_IC_DAC_RAMP_END_VALUE_OFFSET = 0
        IC_DAC_RAMP_END_VALUE_2_IC_DAC_RAMP_END_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS_2
        IC_DAC_RAMP_INCREMENT_POS_2 = 0x50768
        IC_DAC_RAMP_INCREMENT_POS_2_IC_DAC_RAMP_INCREMENT_POS = 0xffffff
        IC_DAC_RAMP_INCREMENT_POS_2_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0
        IC_DAC_RAMP_INCREMENT_POS_2_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE_2
        IC_DAC_RAMP_START_OFFSET_VALUE_2 = 0x5076c
        IC_DAC_RAMP_START_OFFSET_VALUE_2_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff
        IC_DAC_RAMP_START_OFFSET_VALUE_2_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0
        IC_DAC_RAMP_START_OFFSET_VALUE_2_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG_2
        IC_DAC_RAMP_INCREMENT_NEG_2 = 0x50770
        IC_DAC_RAMP_INCREMENT_NEG_2_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff
        IC_DAC_RAMP_INCREMENT_NEG_2_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0
        IC_DAC_RAMP_INCREMENT_NEG_2_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SCALE_2
        IC_DAC_SCALE_2 = 0x50780
        IC_DAC_SCALE_2_IC_DAC_SCALE = 0x1ffff
        IC_DAC_SCALE_2_IC_DAC_SCALE_OFFSET = 0
        IC_DAC_SCALE_2_IC_DAC_SCALE_RESET = 0x0
        # Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT_2
        IC_UP_DOWN_CHANGE_COUNT_2 = 0x50784
        IC_UP_DOWN_CHANGE_COUNT_2_IC_UP_DOWN_CHANGE_COUNT = 0xff
        IC_UP_DOWN_CHANGE_COUNT_2_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0
        IC_UP_DOWN_CHANGE_COUNT_2_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_STATUS_2
        IC_DAC_STATUS_2 = 0x50788
        IC_DAC_STATUS_2_IC_DAC_STATUS = 0x1
        IC_DAC_STATUS_2_IC_DAC_STATUS_OFFSET = 0
        IC_DAC_STATUS_2_IC_DAC_STATUS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_PICO_2
        IC_DAC_PICO_2 = 0x5078c
        IC_DAC_PICO_2_IC_DAC_PICO = 0xffffffff
        IC_DAC_PICO_2_IC_DAC_PICO_OFFSET = 0
        IC_DAC_PICO_2_IC_DAC_PICO_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAM_SIZE_2
        IC_DAC_RAM_SIZE_2 = 0x50790
        IC_DAC_RAM_SIZE_2_IC_DAC_RAM_SIZE = 0xffffffff
        IC_DAC_RAM_SIZE_2_IC_DAC_RAM_SIZE_OFFSET = 0
        IC_DAC_RAM_SIZE_2_IC_DAC_RAM_SIZE_RESET = 0x0
 
        #class MW_IC : #Analog
        # Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL_3
        IC_DAC_TRIGGER_CTRL_3 = 0x58060
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15
        IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_CTRL_3
        IC_DAC_CTRL_3 = 0x581c4
        IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_PD = 0x1
        IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_PD_OFFSET = 0
        IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_PD_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_SEL = 0x2
        IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_SEL_OFFSET = 1
        IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_SEL_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_LF_ENA = 0x4
        IC_DAC_CTRL_3_IC_DAC_CTRL_LF_ENA_OFFSET = 2
        IC_DAC_CTRL_3_IC_DAC_CTRL_LF_ENA_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_ARM = 0x8
        IC_DAC_CTRL_3_IC_DAC_CTRL_ARM_OFFSET = 3
        IC_DAC_CTRL_3_IC_DAC_CTRL_ARM_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_SAMPLE = 0x10
        IC_DAC_CTRL_3_IC_DAC_CTRL_SAMPLE_OFFSET = 4
        IC_DAC_CTRL_3_IC_DAC_CTRL_SAMPLE_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_DIRECTION = 0x20
        IC_DAC_CTRL_3_IC_DAC_CTRL_DIRECTION_OFFSET = 5
        IC_DAC_CTRL_3_IC_DAC_CTRL_DIRECTION_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_RAM = 0x40
        IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_OFFSET = 6
        IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_TYPE = 0x80
        IC_DAC_CTRL_3_IC_DAC_CTRL_TYPE_OFFSET = 7
        IC_DAC_CTRL_3_IC_DAC_CTRL_TYPE_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_WAVE = 0x100
        IC_DAC_CTRL_3_IC_DAC_CTRL_WAVE_OFFSET = 8
        IC_DAC_CTRL_3_IC_DAC_CTRL_WAVE_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_CLK_RESET = 0x200
        IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9
        IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_DAC_CLK_RESET = 0x400
        IC_DAC_CTRL_3_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10
        IC_DAC_CTRL_3_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0
        IC_DAC_CTRL_3_IC_DAC_CTRL_UP_DN_MODE = 0x800
        IC_DAC_CTRL_3_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11
        IC_DAC_CTRL_3_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL_3
        IC_AC_PMU_DAC_CTRL_3 = 0x581e0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15
        IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_LF_CTRL_3
        IC_AC_LF_CTRL_3 = 0x581e4
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_DDS = 0x1
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_GND = 0x80
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_GBS_CLK = 0x1000
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_X1001 = 0x8000
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_X1001_OFFSET = 15
        IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_X1001_RESET = 0x0
        # Definitions for Analog_Analog::IC_AC_HF_CTRL_3
        IC_AC_HF_CTRL_3 = 0x58208
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_RANGE = 0xff
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_FILTER = 0x3c
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_RANGE = 0x300
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10
        IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_LF_BASE_P_3
        IC_DAC_LF_BASE_P_3 = 0x58340
        IC_DAC_LF_BASE_P_3_IC_DAC_LF_BASE_P = 0xffff
        IC_DAC_LF_BASE_P_3_IC_DAC_LF_BASE_P_OFFSET = 0
        IC_DAC_LF_BASE_P_3_IC_DAC_LF_BASE_P_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_LF_BASE_N_3
        IC_DAC_LF_BASE_N_3 = 0x58344
        IC_DAC_LF_BASE_N_3_IC_DAC_LF_BASE_N = 0xffff
        IC_DAC_LF_BASE_N_3_IC_DAC_LF_BASE_N_OFFSET = 0
        IC_DAC_LF_BASE_N_3_IC_DAC_LF_BASE_N_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_HF_BASE_P_3
        IC_DAC_HF_BASE_P_3 = 0x58348
        IC_DAC_HF_BASE_P_3_IC_DAC_HF_BASE_P = 0xffff
        IC_DAC_HF_BASE_P_3_IC_DAC_HF_BASE_P_OFFSET = 0
        IC_DAC_HF_BASE_P_3_IC_DAC_HF_BASE_P_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_HF_BASE_N_3
        IC_DAC_HF_BASE_N_3 = 0x5834c
        IC_DAC_HF_BASE_N_3_IC_DAC_HF_BASE_N = 0xffff
        IC_DAC_HF_BASE_N_3_IC_DAC_HF_BASE_N_OFFSET = 0
        IC_DAC_HF_BASE_N_3_IC_DAC_HF_BASE_N_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1_3
        IC_ADC_AD7760_CTRL_REG1_3 = 0x58404
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4
        IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2_3
        IC_ADC_AD7760_CTRL_REG2_3 = 0x58408
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_PD = 0x8
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5
        IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG_3
        IC_ADC_AD7760_RESET_REG_3 = 0x58418
        IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1
        IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0
        IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0
        IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_SYNC = 0x2
        IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1
        IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_LF_DIRECT_3
        IC_ADC_LF_DIRECT_3 = 0x58420
        IC_ADC_LF_DIRECT_3_IC_ADC_LF_DIRECT = 0xffffffff
        IC_ADC_LF_DIRECT_3_IC_ADC_LF_DIRECT_OFFSET = 0
        IC_ADC_LF_DIRECT_3_IC_ADC_LF_DIRECT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_HF_DIRECT_3
        IC_ADC_HF_DIRECT_3 = 0x58480
        IC_ADC_HF_DIRECT_3_IC_ADC_HF_DIRECT = 0xffff
        IC_ADC_HF_DIRECT_3_IC_ADC_HF_DIRECT_OFFSET = 0
        IC_ADC_HF_DIRECT_3_IC_ADC_HF_DIRECT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW_3
        IC_ADC_ACCU_DATA_LOW_3 = 0x58540
        IC_ADC_ACCU_DATA_LOW_3_IC_ADC_ACCU_DATA_LOW = 0xffffffff
        IC_ADC_ACCU_DATA_LOW_3_IC_ADC_ACCU_DATA_LOW_OFFSET = 0
        IC_ADC_ACCU_DATA_LOW_3_IC_ADC_ACCU_DATA_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH_3
        IC_ADC_ACCU_DATA_HIGH_3 = 0x58544
        IC_ADC_ACCU_DATA_HIGH_3_IC_ADC_ACCU_DATA_HIGH = 0xffff
        IC_ADC_ACCU_DATA_HIGH_3_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0
        IC_ADC_ACCU_DATA_HIGH_3_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP_MIN_3
        IC_ADC_COMP_MIN_3 = 0x58548
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_DATA = 0x1ffffff
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_DATA_OFFSET = 0
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_DATA_RESET = 0x0
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_HYST = 0xc000000
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_HYST_OFFSET = 26
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_HYST_RESET = 0x0
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_LINES = 0xf0000000
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_LINES_OFFSET = 28
        IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_LINES_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_MAX_3
        IC_ADC_MAX_3 = 0x5854c
        IC_ADC_MAX_3_IC_ADC_MAX = 0x1ffffff
        IC_ADC_MAX_3_IC_ADC_MAX_OFFSET = 0
        IC_ADC_MAX_3_IC_ADC_MAX_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP1_LOW_3
        IC_ADC_COMP1_LOW_3 = 0x58550
        IC_ADC_COMP1_LOW_3_IC_ADC_COMP1_LOW = 0x1ffffff
        IC_ADC_COMP1_LOW_3_IC_ADC_COMP1_LOW_OFFSET = 0
        IC_ADC_COMP1_LOW_3_IC_ADC_COMP1_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP1_HIGH_3
        IC_ADC_COMP1_HIGH_3 = 0x58554
        IC_ADC_COMP1_HIGH_3_IC_ADC_COMP1_HIGH = 0x1ffffff
        IC_ADC_COMP1_HIGH_3_IC_ADC_COMP1_HIGH_OFFSET = 0
        IC_ADC_COMP1_HIGH_3_IC_ADC_COMP1_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP2_LOW_3
        IC_ADC_COMP2_LOW_3 = 0x58558
        IC_ADC_COMP2_LOW_3_IC_ADC_COMP2_LOW = 0x1ffffff
        IC_ADC_COMP2_LOW_3_IC_ADC_COMP2_LOW_OFFSET = 0
        IC_ADC_COMP2_LOW_3_IC_ADC_COMP2_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_COMP2_HIGH_3
        IC_ADC_COMP2_HIGH_3 = 0x5855c
        IC_ADC_COMP2_HIGH_3_IC_ADC_COMP2_HIGH = 0x1ffffff
        IC_ADC_COMP2_HIGH_3_IC_ADC_COMP2_HIGH_OFFSET = 0
        IC_ADC_COMP2_HIGH_3_IC_ADC_COMP2_HIGH_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_CTRL_3
        IC_ADC_CTRL_3 = 0x58580
        IC_ADC_CTRL_3_IC_ADC_CTRL_CLK_SEL = 0x2
        IC_ADC_CTRL_3_IC_ADC_CTRL_CLK_SEL_OFFSET = 1
        IC_ADC_CTRL_3_IC_ADC_CTRL_CLK_SEL_RESET = 0x0
        IC_ADC_CTRL_3_IC_ADC_CTRL_LF_ENA = 0x4
        IC_ADC_CTRL_3_IC_ADC_CTRL_LF_ENA_OFFSET = 2
        IC_ADC_CTRL_3_IC_ADC_CTRL_LF_ENA_RESET = 0x0
        IC_ADC_CTRL_3_IC_ADC_CTRL_ARM = 0x8
        IC_ADC_CTRL_3_IC_ADC_CTRL_ARM_OFFSET = 3
        IC_ADC_CTRL_3_IC_ADC_CTRL_ARM_RESET = 0x0
        IC_ADC_CTRL_3_IC_ADC_CTRL_SAMPLE = 0x10
        IC_ADC_CTRL_3_IC_ADC_CTRL_SAMPLE_OFFSET = 4
        IC_ADC_CTRL_3_IC_ADC_CTRL_SAMPLE_RESET = 0x0
        IC_ADC_CTRL_3_IC_ADC_CTRL_RAM = 0x20
        IC_ADC_CTRL_3_IC_ADC_CTRL_RAM_OFFSET = 5
        IC_ADC_CTRL_3_IC_ADC_CTRL_RAM_RESET = 0x0
        IC_ADC_CTRL_3_IC_ADC_CTRL_LF_READY = 0x40
        IC_ADC_CTRL_3_IC_ADC_CTRL_LF_READY_OFFSET = 6
        IC_ADC_CTRL_3_IC_ADC_CTRL_LF_READY_RESET = 0x0
        IC_ADC_CTRL_3_IC_ADC_CTRL_COMP1 = 0x80
        IC_ADC_CTRL_3_IC_ADC_CTRL_COMP1_OFFSET = 7
        IC_ADC_CTRL_3_IC_ADC_CTRL_COMP1_RESET = 0x0
        IC_ADC_CTRL_3_IC_ADC_CTRL_COMP2 = 0x100
        IC_ADC_CTRL_3_IC_ADC_CTRL_COMP2_OFFSET = 8
        IC_ADC_CTRL_3_IC_ADC_CTRL_COMP2_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR_3
        IC_ADC_SAMPLE_START_ADDR_3 = 0x58584
        IC_ADC_SAMPLE_START_ADDR_3_IC_ADC_SAMPLE_START_ADDR = 0x1fffff
        IC_ADC_SAMPLE_START_ADDR_3_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0
        IC_ADC_SAMPLE_START_ADDR_3_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT_3
        IC_ADC_SAMPLE_COUNT_3 = 0x58588
        IC_ADC_SAMPLE_COUNT_3_IC_ADC_SAMPLE_COUNT = 0xffffffff
        IC_ADC_SAMPLE_COUNT_3_IC_ADC_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_SAMPLE_COUNT_3_IC_ADC_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_DECIMATION_3
        IC_ADC_DECIMATION_3 = 0x5858c
        IC_ADC_DECIMATION_3_IC_ADC_DECIMATION = 0xffffffff
        IC_ADC_DECIMATION_3_IC_ADC_DECIMATION_OFFSET = 0
        IC_ADC_DECIMATION_3_IC_ADC_DECIMATION_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT_3
        IC_ADC_ACTUAL_SAMPLE_COUNT_3 = 0x58590
        IC_ADC_ACTUAL_SAMPLE_COUNT_3_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff
        IC_ADC_ACTUAL_SAMPLE_COUNT_3_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_ACTUAL_SAMPLE_COUNT_3_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_RAM_SIZE_3
        IC_ADC_RAM_SIZE_3 = 0x58594
        IC_ADC_RAM_SIZE_3_IC_ADC_RAM_SIZE = 0xffffffff
        IC_ADC_RAM_SIZE_3_IC_ADC_RAM_SIZE_OFFSET = 0
        IC_ADC_RAM_SIZE_3_IC_ADC_RAM_SIZE_RESET = 0x0
        # Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT_3
        IC_ADC_SEGMENT_COUNT_3 = 0x58598
        IC_ADC_SEGMENT_COUNT_3_IC_ADC_SEGMENT_COUNT = 0xffff
        IC_ADC_SEGMENT_COUNT_3_IC_ADC_SEGMENT_COUNT_OFFSET = 0
        IC_ADC_SEGMENT_COUNT_3_IC_ADC_SEGMENT_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR_3
        IC_DAC_SAMPLE_START_ADDR_3 = 0x58740
        IC_DAC_SAMPLE_START_ADDR_3_IC_DAC_SAMPLE_START_ADDR = 0x1fffff
        IC_DAC_SAMPLE_START_ADDR_3_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0
        IC_DAC_SAMPLE_START_ADDR_3_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR_3
        IC_DAC_SAMPLE_END_ADDR_3 = 0x58744
        IC_DAC_SAMPLE_END_ADDR_3_IC_DAC_SAMPLE_END_ADDR = 0x1fffff
        IC_DAC_SAMPLE_END_ADDR_3_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0
        IC_DAC_SAMPLE_END_ADDR_3_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS_3
        IC_DAC_SAMPLE_INCREMENT_POS_3 = 0x58748
        IC_DAC_SAMPLE_INCREMENT_POS_3_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff
        IC_DAC_SAMPLE_INCREMENT_POS_3_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0
        IC_DAC_SAMPLE_INCREMENT_POS_3_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET_3
        IC_DAC_SAMPLE_START_OFFSET_3 = 0x5874c
        IC_DAC_SAMPLE_START_OFFSET_3_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff
        IC_DAC_SAMPLE_START_OFFSET_3_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0
        IC_DAC_SAMPLE_START_OFFSET_3_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW_3
        IC_DAC_SAMPLE_COUNT_LOW_3 = 0x58750
        IC_DAC_SAMPLE_COUNT_LOW_3_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff
        IC_DAC_SAMPLE_COUNT_LOW_3_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0
        IC_DAC_SAMPLE_COUNT_LOW_3_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH_3
        IC_DAC_SAMPLE_COUNT_HIGH_3 = 0x58754
        IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f
        IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0
        IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0
        IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20
        IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5
        IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT_3
        IC_DAC_ACTUAL_SAMPLE_COUNT_3 = 0x58758
        IC_DAC_ACTUAL_SAMPLE_COUNT_3_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff
        IC_DAC_ACTUAL_SAMPLE_COUNT_3_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_ACTUAL_SAMPLE_COUNT_3_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE_3
        IC_DAC_RAMP_START_VALUE_3 = 0x58760
        IC_DAC_RAMP_START_VALUE_3_IC_DAC_RAMP_START_VALUE = 0xffffff
        IC_DAC_RAMP_START_VALUE_3_IC_DAC_RAMP_START_VALUE_OFFSET = 0
        IC_DAC_RAMP_START_VALUE_3_IC_DAC_RAMP_START_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE_3
        IC_DAC_RAMP_END_VALUE_3 = 0x58764
        IC_DAC_RAMP_END_VALUE_3_IC_DAC_RAMP_END_VALUE = 0xffffff
        IC_DAC_RAMP_END_VALUE_3_IC_DAC_RAMP_END_VALUE_OFFSET = 0
        IC_DAC_RAMP_END_VALUE_3_IC_DAC_RAMP_END_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS_3
        IC_DAC_RAMP_INCREMENT_POS_3 = 0x58768
        IC_DAC_RAMP_INCREMENT_POS_3_IC_DAC_RAMP_INCREMENT_POS = 0xffffff
        IC_DAC_RAMP_INCREMENT_POS_3_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0
        IC_DAC_RAMP_INCREMENT_POS_3_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE_3
        IC_DAC_RAMP_START_OFFSET_VALUE_3 = 0x5876c
        IC_DAC_RAMP_START_OFFSET_VALUE_3_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff
        IC_DAC_RAMP_START_OFFSET_VALUE_3_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0
        IC_DAC_RAMP_START_OFFSET_VALUE_3_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG_3
        IC_DAC_RAMP_INCREMENT_NEG_3 = 0x58770
        IC_DAC_RAMP_INCREMENT_NEG_3_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff
        IC_DAC_RAMP_INCREMENT_NEG_3_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0
        IC_DAC_RAMP_INCREMENT_NEG_3_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_SCALE_3
        IC_DAC_SCALE_3 = 0x58780
        IC_DAC_SCALE_3_IC_DAC_SCALE = 0x1ffff
        IC_DAC_SCALE_3_IC_DAC_SCALE_OFFSET = 0
        IC_DAC_SCALE_3_IC_DAC_SCALE_RESET = 0x0
        # Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT_3
        IC_UP_DOWN_CHANGE_COUNT_3 = 0x58784
        IC_UP_DOWN_CHANGE_COUNT_3_IC_UP_DOWN_CHANGE_COUNT = 0xff
        IC_UP_DOWN_CHANGE_COUNT_3_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0
        IC_UP_DOWN_CHANGE_COUNT_3_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_STATUS_3
        IC_DAC_STATUS_3 = 0x58788
        IC_DAC_STATUS_3_IC_DAC_STATUS = 0x1
        IC_DAC_STATUS_3_IC_DAC_STATUS_OFFSET = 0
        IC_DAC_STATUS_3_IC_DAC_STATUS_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_PICO_3
        IC_DAC_PICO_3 = 0x5878c
        IC_DAC_PICO_3_IC_DAC_PICO = 0xffffffff
        IC_DAC_PICO_3_IC_DAC_PICO_OFFSET = 0
        IC_DAC_PICO_3_IC_DAC_PICO_RESET = 0x0
        # Definitions for Analog_Analog::IC_DAC_RAM_SIZE_3
        IC_DAC_RAM_SIZE_3 = 0x58790
        IC_DAC_RAM_SIZE_3_IC_DAC_RAM_SIZE = 0xffffffff
        IC_DAC_RAM_SIZE_3_IC_DAC_RAM_SIZE_OFFSET = 0
        IC_DAC_RAM_SIZE_3_IC_DAC_RAM_SIZE_RESET = 0x0
 
        #class MW_IC : #Cal
        # Definitions for Cal_Cal::IC_TESTLOADS_SPI
        IC_TESTLOADS_SPI = 0x40048
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN = 0x1
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN_OFFSET = 0
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN_RESET = 0x0
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK = 0x2
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK_OFFSET = 1
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK_RESET = 0x0
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI = 0x4
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI_OFFSET = 2
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI_RESET = 0x0
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO = 0x8
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO_OFFSET = 3
        IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL
        IC_ADC_LF_GAIN_CAL = 0x40800
        IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL = 0xfffff
        IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL_OFFSET = 0
        IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL
        IC_ADC_LF_OFFSET_CAL = 0x40900
        IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL = 0xfffff
        IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL_OFFSET = 0
        IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL
        IC_ADC_HF_GAIN_CAL = 0x40a00
        IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL = 0x1fff
        IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL_OFFSET = 0
        IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL
        IC_ADC_HF_OFFSET_CAL = 0x40a80
        IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL = 0x1fff
        IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL_OFFSET = 0
        IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL
        IC_DAC_LF_GAIN_CAL = 0x40b00
        IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL = 0x3ffff
        IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL
        IC_DAC_LF_OFFSET_CAL = 0x40b80
        IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL = 0xfffff
        IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL
        IC_DAC_HF_GAIN_CAL = 0x40c00
        IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL = 0xfff
        IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL
        IC_DAC_HF_OFFSET_CAL = 0x40c40
        IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL = 0xfff
        IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL
        IC_ADC_PMU_MEAS_GAIN_CAL = 0x40c80
        IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff
        IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0
        IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL
        IC_ADC_PMU_MEAS_OFFSET_CAL = 0x40ca0
        IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff
        IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0
        IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL
        IC_DAC_PMU_MEAS_GAIN_CAL = 0x40cc0
        IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff
        IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0
        IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL
        IC_DAC_PMU_MEAS_OFFSET_CAL = 0x40ce0
        IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff
        IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0
        IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_PMU_GAIN_CAL
        IC_PMU_GAIN_CAL = 0x40d00
        IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL = 0xfff
        IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL_OFFSET = 0
        IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_PMU_OFFSET_CAL
        IC_PMU_OFFSET_CAL = 0x40d40
        IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL = 0xfff
        IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL_OFFSET = 0
        IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL
        IC_DAC_HF_BASE_N_OFFSET_CAL = 0x40d80
        IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff
        IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL
        IC_DAC_HF_BASE_P_OFFSET_CAL = 0x40dc0
        IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff
        IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL
        IC_DAC_LF_BASE_N_OFFSET_CAL = 0x40e00
        IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff
        IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL
        IC_DAC_LF_BASE_P_OFFSET_CAL = 0x40e80
        IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff
        IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL
        IC_DAC_HF_BASE_N_GAIN_CAL = 0x40f00
        IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff
        IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL
        IC_DAC_HF_BASE_P_GAIN_CAL = 0x40f04
        IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff
        IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL
        IC_DAC_LF_BASE_N_GAIN_CAL = 0x40f08
        IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff
        IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL
        IC_DAC_LF_BASE_P_GAIN_CAL = 0x40f0c
        IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff
        IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY
        IC_DAC_CAL_RAM_IDELAY = 0x40f80
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31
        IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL
        IC_DAC_CAL_RAM_PIPE_SEL = 0x40fa4
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26
        IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR
        IC_DAC_CAL_RAM_CSR = 0x40fbc
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY = 0x4
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2
        IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY
        IC_ADC_CAL_RAM_IDELAY = 0x40fc0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31
        IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL
        IC_ADC_CAL_RAM_PIPE_SEL = 0x40fe4
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26
        IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR
        IC_ADC_CAL_RAM_CSR = 0x40ffc
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY = 0x4
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2
        IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0
 
        #class MW_IC : #Cal
        # Definitions for Cal_Cal::IC_TESTLOADS_SPI_1
        IC_TESTLOADS_SPI_1 = 0x48048
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_RESETN = 0x1
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_RESETN_OFFSET = 0
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_RESETN_RESET = 0x0
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_CLK = 0x2
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_CLK_OFFSET = 1
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_CLK_RESET = 0x0
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDI = 0x4
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDI_OFFSET = 2
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDI_RESET = 0x0
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDO = 0x8
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDO_OFFSET = 3
        IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDO_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL_1
        IC_ADC_LF_GAIN_CAL_1 = 0x48800
        IC_ADC_LF_GAIN_CAL_1_IC_ADC_LF_GAIN_CAL = 0xfffff
        IC_ADC_LF_GAIN_CAL_1_IC_ADC_LF_GAIN_CAL_OFFSET = 0
        IC_ADC_LF_GAIN_CAL_1_IC_ADC_LF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL_1
        IC_ADC_LF_OFFSET_CAL_1 = 0x48900
        IC_ADC_LF_OFFSET_CAL_1_IC_ADC_LF_OFFSET_CAL = 0xfffff
        IC_ADC_LF_OFFSET_CAL_1_IC_ADC_LF_OFFSET_CAL_OFFSET = 0
        IC_ADC_LF_OFFSET_CAL_1_IC_ADC_LF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL_1
        IC_ADC_HF_GAIN_CAL_1 = 0x48a00
        IC_ADC_HF_GAIN_CAL_1_IC_ADC_HF_GAIN_CAL = 0x1fff
        IC_ADC_HF_GAIN_CAL_1_IC_ADC_HF_GAIN_CAL_OFFSET = 0
        IC_ADC_HF_GAIN_CAL_1_IC_ADC_HF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL_1
        IC_ADC_HF_OFFSET_CAL_1 = 0x48a80
        IC_ADC_HF_OFFSET_CAL_1_IC_ADC_HF_OFFSET_CAL = 0x1fff
        IC_ADC_HF_OFFSET_CAL_1_IC_ADC_HF_OFFSET_CAL_OFFSET = 0
        IC_ADC_HF_OFFSET_CAL_1_IC_ADC_HF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL_1
        IC_DAC_LF_GAIN_CAL_1 = 0x48b00
        IC_DAC_LF_GAIN_CAL_1_IC_DAC_LF_GAIN_CAL = 0x3ffff
        IC_DAC_LF_GAIN_CAL_1_IC_DAC_LF_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_GAIN_CAL_1_IC_DAC_LF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL_1
        IC_DAC_LF_OFFSET_CAL_1 = 0x48b80
        IC_DAC_LF_OFFSET_CAL_1_IC_DAC_LF_OFFSET_CAL = 0xfffff
        IC_DAC_LF_OFFSET_CAL_1_IC_DAC_LF_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_OFFSET_CAL_1_IC_DAC_LF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL_1
        IC_DAC_HF_GAIN_CAL_1 = 0x48c00
        IC_DAC_HF_GAIN_CAL_1_IC_DAC_HF_GAIN_CAL = 0xfff
        IC_DAC_HF_GAIN_CAL_1_IC_DAC_HF_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_GAIN_CAL_1_IC_DAC_HF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL_1
        IC_DAC_HF_OFFSET_CAL_1 = 0x48c40
        IC_DAC_HF_OFFSET_CAL_1_IC_DAC_HF_OFFSET_CAL = 0xfff
        IC_DAC_HF_OFFSET_CAL_1_IC_DAC_HF_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_OFFSET_CAL_1_IC_DAC_HF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL_1
        IC_ADC_PMU_MEAS_GAIN_CAL_1 = 0x48c80
        IC_ADC_PMU_MEAS_GAIN_CAL_1_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff
        IC_ADC_PMU_MEAS_GAIN_CAL_1_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0
        IC_ADC_PMU_MEAS_GAIN_CAL_1_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL_1
        IC_ADC_PMU_MEAS_OFFSET_CAL_1 = 0x48ca0
        IC_ADC_PMU_MEAS_OFFSET_CAL_1_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff
        IC_ADC_PMU_MEAS_OFFSET_CAL_1_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0
        IC_ADC_PMU_MEAS_OFFSET_CAL_1_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL_1
        IC_DAC_PMU_MEAS_GAIN_CAL_1 = 0x48cc0
        IC_DAC_PMU_MEAS_GAIN_CAL_1_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff
        IC_DAC_PMU_MEAS_GAIN_CAL_1_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0
        IC_DAC_PMU_MEAS_GAIN_CAL_1_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL_1
        IC_DAC_PMU_MEAS_OFFSET_CAL_1 = 0x48ce0
        IC_DAC_PMU_MEAS_OFFSET_CAL_1_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff
        IC_DAC_PMU_MEAS_OFFSET_CAL_1_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0
        IC_DAC_PMU_MEAS_OFFSET_CAL_1_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_PMU_GAIN_CAL_1
        IC_PMU_GAIN_CAL_1 = 0x48d00
        IC_PMU_GAIN_CAL_1_IC_PMU_GAIN_CAL = 0xfff
        IC_PMU_GAIN_CAL_1_IC_PMU_GAIN_CAL_OFFSET = 0
        IC_PMU_GAIN_CAL_1_IC_PMU_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_PMU_OFFSET_CAL_1
        IC_PMU_OFFSET_CAL_1 = 0x48d40
        IC_PMU_OFFSET_CAL_1_IC_PMU_OFFSET_CAL = 0xfff
        IC_PMU_OFFSET_CAL_1_IC_PMU_OFFSET_CAL_OFFSET = 0
        IC_PMU_OFFSET_CAL_1_IC_PMU_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL_1
        IC_DAC_HF_BASE_N_OFFSET_CAL_1 = 0x48d80
        IC_DAC_HF_BASE_N_OFFSET_CAL_1_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff
        IC_DAC_HF_BASE_N_OFFSET_CAL_1_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_BASE_N_OFFSET_CAL_1_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL_1
        IC_DAC_HF_BASE_P_OFFSET_CAL_1 = 0x48dc0
        IC_DAC_HF_BASE_P_OFFSET_CAL_1_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff
        IC_DAC_HF_BASE_P_OFFSET_CAL_1_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_BASE_P_OFFSET_CAL_1_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL_1
        IC_DAC_LF_BASE_N_OFFSET_CAL_1 = 0x48e00
        IC_DAC_LF_BASE_N_OFFSET_CAL_1_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff
        IC_DAC_LF_BASE_N_OFFSET_CAL_1_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_BASE_N_OFFSET_CAL_1_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL_1
        IC_DAC_LF_BASE_P_OFFSET_CAL_1 = 0x48e80
        IC_DAC_LF_BASE_P_OFFSET_CAL_1_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff
        IC_DAC_LF_BASE_P_OFFSET_CAL_1_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_BASE_P_OFFSET_CAL_1_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL_1
        IC_DAC_HF_BASE_N_GAIN_CAL_1 = 0x48f00
        IC_DAC_HF_BASE_N_GAIN_CAL_1_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff
        IC_DAC_HF_BASE_N_GAIN_CAL_1_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_BASE_N_GAIN_CAL_1_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL_1
        IC_DAC_HF_BASE_P_GAIN_CAL_1 = 0x48f04
        IC_DAC_HF_BASE_P_GAIN_CAL_1_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff
        IC_DAC_HF_BASE_P_GAIN_CAL_1_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_BASE_P_GAIN_CAL_1_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL_1
        IC_DAC_LF_BASE_N_GAIN_CAL_1 = 0x48f08
        IC_DAC_LF_BASE_N_GAIN_CAL_1_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff
        IC_DAC_LF_BASE_N_GAIN_CAL_1_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_BASE_N_GAIN_CAL_1_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL_1
        IC_DAC_LF_BASE_P_GAIN_CAL_1 = 0x48f0c
        IC_DAC_LF_BASE_P_GAIN_CAL_1_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff
        IC_DAC_LF_BASE_P_GAIN_CAL_1_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_BASE_P_GAIN_CAL_1_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY_1
        IC_DAC_CAL_RAM_IDELAY_1 = 0x48f80
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31
        IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL_1
        IC_DAC_CAL_RAM_PIPE_SEL_1 = 0x48fa4
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26
        IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR_1
        IC_DAC_CAL_RAM_CSR_1 = 0x48fbc
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_BUSY = 0x4
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2
        IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY_1
        IC_ADC_CAL_RAM_IDELAY_1 = 0x48fc0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31
        IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL_1
        IC_ADC_CAL_RAM_PIPE_SEL_1 = 0x48fe4
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26
        IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR_1
        IC_ADC_CAL_RAM_CSR_1 = 0x48ffc
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_BUSY = 0x4
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2
        IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0
 
        #class MW_IC : #Cal
        # Definitions for Cal_Cal::IC_TESTLOADS_SPI_2
        IC_TESTLOADS_SPI_2 = 0x50048
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_RESETN = 0x1
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_RESETN_OFFSET = 0
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_RESETN_RESET = 0x0
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_CLK = 0x2
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_CLK_OFFSET = 1
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_CLK_RESET = 0x0
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDI = 0x4
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDI_OFFSET = 2
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDI_RESET = 0x0
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDO = 0x8
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDO_OFFSET = 3
        IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDO_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL_2
        IC_ADC_LF_GAIN_CAL_2 = 0x50800
        IC_ADC_LF_GAIN_CAL_2_IC_ADC_LF_GAIN_CAL = 0xfffff
        IC_ADC_LF_GAIN_CAL_2_IC_ADC_LF_GAIN_CAL_OFFSET = 0
        IC_ADC_LF_GAIN_CAL_2_IC_ADC_LF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL_2
        IC_ADC_LF_OFFSET_CAL_2 = 0x50900
        IC_ADC_LF_OFFSET_CAL_2_IC_ADC_LF_OFFSET_CAL = 0xfffff
        IC_ADC_LF_OFFSET_CAL_2_IC_ADC_LF_OFFSET_CAL_OFFSET = 0
        IC_ADC_LF_OFFSET_CAL_2_IC_ADC_LF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL_2
        IC_ADC_HF_GAIN_CAL_2 = 0x50a00
        IC_ADC_HF_GAIN_CAL_2_IC_ADC_HF_GAIN_CAL = 0x1fff
        IC_ADC_HF_GAIN_CAL_2_IC_ADC_HF_GAIN_CAL_OFFSET = 0
        IC_ADC_HF_GAIN_CAL_2_IC_ADC_HF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL_2
        IC_ADC_HF_OFFSET_CAL_2 = 0x50a80
        IC_ADC_HF_OFFSET_CAL_2_IC_ADC_HF_OFFSET_CAL = 0x1fff
        IC_ADC_HF_OFFSET_CAL_2_IC_ADC_HF_OFFSET_CAL_OFFSET = 0
        IC_ADC_HF_OFFSET_CAL_2_IC_ADC_HF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL_2
        IC_DAC_LF_GAIN_CAL_2 = 0x50b00
        IC_DAC_LF_GAIN_CAL_2_IC_DAC_LF_GAIN_CAL = 0x3ffff
        IC_DAC_LF_GAIN_CAL_2_IC_DAC_LF_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_GAIN_CAL_2_IC_DAC_LF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL_2
        IC_DAC_LF_OFFSET_CAL_2 = 0x50b80
        IC_DAC_LF_OFFSET_CAL_2_IC_DAC_LF_OFFSET_CAL = 0xfffff
        IC_DAC_LF_OFFSET_CAL_2_IC_DAC_LF_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_OFFSET_CAL_2_IC_DAC_LF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL_2
        IC_DAC_HF_GAIN_CAL_2 = 0x50c00
        IC_DAC_HF_GAIN_CAL_2_IC_DAC_HF_GAIN_CAL = 0xfff
        IC_DAC_HF_GAIN_CAL_2_IC_DAC_HF_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_GAIN_CAL_2_IC_DAC_HF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL_2
        IC_DAC_HF_OFFSET_CAL_2 = 0x50c40
        IC_DAC_HF_OFFSET_CAL_2_IC_DAC_HF_OFFSET_CAL = 0xfff
        IC_DAC_HF_OFFSET_CAL_2_IC_DAC_HF_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_OFFSET_CAL_2_IC_DAC_HF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL_2
        IC_ADC_PMU_MEAS_GAIN_CAL_2 = 0x50c80
        IC_ADC_PMU_MEAS_GAIN_CAL_2_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff
        IC_ADC_PMU_MEAS_GAIN_CAL_2_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0
        IC_ADC_PMU_MEAS_GAIN_CAL_2_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL_2
        IC_ADC_PMU_MEAS_OFFSET_CAL_2 = 0x50ca0
        IC_ADC_PMU_MEAS_OFFSET_CAL_2_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff
        IC_ADC_PMU_MEAS_OFFSET_CAL_2_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0
        IC_ADC_PMU_MEAS_OFFSET_CAL_2_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL_2
        IC_DAC_PMU_MEAS_GAIN_CAL_2 = 0x50cc0
        IC_DAC_PMU_MEAS_GAIN_CAL_2_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff
        IC_DAC_PMU_MEAS_GAIN_CAL_2_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0
        IC_DAC_PMU_MEAS_GAIN_CAL_2_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL_2
        IC_DAC_PMU_MEAS_OFFSET_CAL_2 = 0x50ce0
        IC_DAC_PMU_MEAS_OFFSET_CAL_2_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff
        IC_DAC_PMU_MEAS_OFFSET_CAL_2_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0
        IC_DAC_PMU_MEAS_OFFSET_CAL_2_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_PMU_GAIN_CAL_2
        IC_PMU_GAIN_CAL_2 = 0x50d00
        IC_PMU_GAIN_CAL_2_IC_PMU_GAIN_CAL = 0xfff
        IC_PMU_GAIN_CAL_2_IC_PMU_GAIN_CAL_OFFSET = 0
        IC_PMU_GAIN_CAL_2_IC_PMU_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_PMU_OFFSET_CAL_2
        IC_PMU_OFFSET_CAL_2 = 0x50d40
        IC_PMU_OFFSET_CAL_2_IC_PMU_OFFSET_CAL = 0xfff
        IC_PMU_OFFSET_CAL_2_IC_PMU_OFFSET_CAL_OFFSET = 0
        IC_PMU_OFFSET_CAL_2_IC_PMU_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL_2
        IC_DAC_HF_BASE_N_OFFSET_CAL_2 = 0x50d80
        IC_DAC_HF_BASE_N_OFFSET_CAL_2_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff
        IC_DAC_HF_BASE_N_OFFSET_CAL_2_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_BASE_N_OFFSET_CAL_2_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL_2
        IC_DAC_HF_BASE_P_OFFSET_CAL_2 = 0x50dc0
        IC_DAC_HF_BASE_P_OFFSET_CAL_2_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff
        IC_DAC_HF_BASE_P_OFFSET_CAL_2_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_BASE_P_OFFSET_CAL_2_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL_2
        IC_DAC_LF_BASE_N_OFFSET_CAL_2 = 0x50e00
        IC_DAC_LF_BASE_N_OFFSET_CAL_2_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff
        IC_DAC_LF_BASE_N_OFFSET_CAL_2_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_BASE_N_OFFSET_CAL_2_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL_2
        IC_DAC_LF_BASE_P_OFFSET_CAL_2 = 0x50e80
        IC_DAC_LF_BASE_P_OFFSET_CAL_2_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff
        IC_DAC_LF_BASE_P_OFFSET_CAL_2_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_BASE_P_OFFSET_CAL_2_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL_2
        IC_DAC_HF_BASE_N_GAIN_CAL_2 = 0x50f00
        IC_DAC_HF_BASE_N_GAIN_CAL_2_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff
        IC_DAC_HF_BASE_N_GAIN_CAL_2_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_BASE_N_GAIN_CAL_2_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL_2
        IC_DAC_HF_BASE_P_GAIN_CAL_2 = 0x50f04
        IC_DAC_HF_BASE_P_GAIN_CAL_2_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff
        IC_DAC_HF_BASE_P_GAIN_CAL_2_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_BASE_P_GAIN_CAL_2_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL_2
        IC_DAC_LF_BASE_N_GAIN_CAL_2 = 0x50f08
        IC_DAC_LF_BASE_N_GAIN_CAL_2_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff
        IC_DAC_LF_BASE_N_GAIN_CAL_2_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_BASE_N_GAIN_CAL_2_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL_2
        IC_DAC_LF_BASE_P_GAIN_CAL_2 = 0x50f0c
        IC_DAC_LF_BASE_P_GAIN_CAL_2_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff
        IC_DAC_LF_BASE_P_GAIN_CAL_2_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_BASE_P_GAIN_CAL_2_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY_2
        IC_DAC_CAL_RAM_IDELAY_2 = 0x50f80
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31
        IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL_2
        IC_DAC_CAL_RAM_PIPE_SEL_2 = 0x50fa4
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26
        IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR_2
        IC_DAC_CAL_RAM_CSR_2 = 0x50fbc
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_BUSY = 0x4
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2
        IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY_2
        IC_ADC_CAL_RAM_IDELAY_2 = 0x50fc0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31
        IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL_2
        IC_ADC_CAL_RAM_PIPE_SEL_2 = 0x50fe4
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26
        IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR_2
        IC_ADC_CAL_RAM_CSR_2 = 0x50ffc
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_BUSY = 0x4
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2
        IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0
 
        #class MW_IC : #Cal
        # Definitions for Cal_Cal::IC_TESTLOADS_SPI_3
        IC_TESTLOADS_SPI_3 = 0x58048
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_RESETN = 0x1
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_RESETN_OFFSET = 0
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_RESETN_RESET = 0x0
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_CLK = 0x2
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_CLK_OFFSET = 1
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_CLK_RESET = 0x0
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDI = 0x4
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDI_OFFSET = 2
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDI_RESET = 0x0
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDO = 0x8
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDO_OFFSET = 3
        IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDO_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL_3
        IC_ADC_LF_GAIN_CAL_3 = 0x58800
        IC_ADC_LF_GAIN_CAL_3_IC_ADC_LF_GAIN_CAL = 0xfffff
        IC_ADC_LF_GAIN_CAL_3_IC_ADC_LF_GAIN_CAL_OFFSET = 0
        IC_ADC_LF_GAIN_CAL_3_IC_ADC_LF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL_3
        IC_ADC_LF_OFFSET_CAL_3 = 0x58900
        IC_ADC_LF_OFFSET_CAL_3_IC_ADC_LF_OFFSET_CAL = 0xfffff
        IC_ADC_LF_OFFSET_CAL_3_IC_ADC_LF_OFFSET_CAL_OFFSET = 0
        IC_ADC_LF_OFFSET_CAL_3_IC_ADC_LF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL_3
        IC_ADC_HF_GAIN_CAL_3 = 0x58a00
        IC_ADC_HF_GAIN_CAL_3_IC_ADC_HF_GAIN_CAL = 0x1fff
        IC_ADC_HF_GAIN_CAL_3_IC_ADC_HF_GAIN_CAL_OFFSET = 0
        IC_ADC_HF_GAIN_CAL_3_IC_ADC_HF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL_3
        IC_ADC_HF_OFFSET_CAL_3 = 0x58a80
        IC_ADC_HF_OFFSET_CAL_3_IC_ADC_HF_OFFSET_CAL = 0x1fff
        IC_ADC_HF_OFFSET_CAL_3_IC_ADC_HF_OFFSET_CAL_OFFSET = 0
        IC_ADC_HF_OFFSET_CAL_3_IC_ADC_HF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL_3
        IC_DAC_LF_GAIN_CAL_3 = 0x58b00
        IC_DAC_LF_GAIN_CAL_3_IC_DAC_LF_GAIN_CAL = 0x3ffff
        IC_DAC_LF_GAIN_CAL_3_IC_DAC_LF_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_GAIN_CAL_3_IC_DAC_LF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL_3
        IC_DAC_LF_OFFSET_CAL_3 = 0x58b80
        IC_DAC_LF_OFFSET_CAL_3_IC_DAC_LF_OFFSET_CAL = 0xfffff
        IC_DAC_LF_OFFSET_CAL_3_IC_DAC_LF_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_OFFSET_CAL_3_IC_DAC_LF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL_3
        IC_DAC_HF_GAIN_CAL_3 = 0x58c00
        IC_DAC_HF_GAIN_CAL_3_IC_DAC_HF_GAIN_CAL = 0xfff
        IC_DAC_HF_GAIN_CAL_3_IC_DAC_HF_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_GAIN_CAL_3_IC_DAC_HF_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL_3
        IC_DAC_HF_OFFSET_CAL_3 = 0x58c40
        IC_DAC_HF_OFFSET_CAL_3_IC_DAC_HF_OFFSET_CAL = 0xfff
        IC_DAC_HF_OFFSET_CAL_3_IC_DAC_HF_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_OFFSET_CAL_3_IC_DAC_HF_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL_3
        IC_ADC_PMU_MEAS_GAIN_CAL_3 = 0x58c80
        IC_ADC_PMU_MEAS_GAIN_CAL_3_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff
        IC_ADC_PMU_MEAS_GAIN_CAL_3_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0
        IC_ADC_PMU_MEAS_GAIN_CAL_3_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL_3
        IC_ADC_PMU_MEAS_OFFSET_CAL_3 = 0x58ca0
        IC_ADC_PMU_MEAS_OFFSET_CAL_3_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff
        IC_ADC_PMU_MEAS_OFFSET_CAL_3_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0
        IC_ADC_PMU_MEAS_OFFSET_CAL_3_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL_3
        IC_DAC_PMU_MEAS_GAIN_CAL_3 = 0x58cc0
        IC_DAC_PMU_MEAS_GAIN_CAL_3_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff
        IC_DAC_PMU_MEAS_GAIN_CAL_3_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0
        IC_DAC_PMU_MEAS_GAIN_CAL_3_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL_3
        IC_DAC_PMU_MEAS_OFFSET_CAL_3 = 0x58ce0
        IC_DAC_PMU_MEAS_OFFSET_CAL_3_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff
        IC_DAC_PMU_MEAS_OFFSET_CAL_3_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0
        IC_DAC_PMU_MEAS_OFFSET_CAL_3_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_PMU_GAIN_CAL_3
        IC_PMU_GAIN_CAL_3 = 0x58d00
        IC_PMU_GAIN_CAL_3_IC_PMU_GAIN_CAL = 0xfff
        IC_PMU_GAIN_CAL_3_IC_PMU_GAIN_CAL_OFFSET = 0
        IC_PMU_GAIN_CAL_3_IC_PMU_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_PMU_OFFSET_CAL_3
        IC_PMU_OFFSET_CAL_3 = 0x58d40
        IC_PMU_OFFSET_CAL_3_IC_PMU_OFFSET_CAL = 0xfff
        IC_PMU_OFFSET_CAL_3_IC_PMU_OFFSET_CAL_OFFSET = 0
        IC_PMU_OFFSET_CAL_3_IC_PMU_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL_3
        IC_DAC_HF_BASE_N_OFFSET_CAL_3 = 0x58d80
        IC_DAC_HF_BASE_N_OFFSET_CAL_3_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff
        IC_DAC_HF_BASE_N_OFFSET_CAL_3_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_BASE_N_OFFSET_CAL_3_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL_3
        IC_DAC_HF_BASE_P_OFFSET_CAL_3 = 0x58dc0
        IC_DAC_HF_BASE_P_OFFSET_CAL_3_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff
        IC_DAC_HF_BASE_P_OFFSET_CAL_3_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0
        IC_DAC_HF_BASE_P_OFFSET_CAL_3_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL_3
        IC_DAC_LF_BASE_N_OFFSET_CAL_3 = 0x58e00
        IC_DAC_LF_BASE_N_OFFSET_CAL_3_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff
        IC_DAC_LF_BASE_N_OFFSET_CAL_3_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_BASE_N_OFFSET_CAL_3_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL_3
        IC_DAC_LF_BASE_P_OFFSET_CAL_3 = 0x58e80
        IC_DAC_LF_BASE_P_OFFSET_CAL_3_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff
        IC_DAC_LF_BASE_P_OFFSET_CAL_3_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0
        IC_DAC_LF_BASE_P_OFFSET_CAL_3_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL_3
        IC_DAC_HF_BASE_N_GAIN_CAL_3 = 0x58f00
        IC_DAC_HF_BASE_N_GAIN_CAL_3_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff
        IC_DAC_HF_BASE_N_GAIN_CAL_3_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_BASE_N_GAIN_CAL_3_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL_3
        IC_DAC_HF_BASE_P_GAIN_CAL_3 = 0x58f04
        IC_DAC_HF_BASE_P_GAIN_CAL_3_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff
        IC_DAC_HF_BASE_P_GAIN_CAL_3_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0
        IC_DAC_HF_BASE_P_GAIN_CAL_3_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL_3
        IC_DAC_LF_BASE_N_GAIN_CAL_3 = 0x58f08
        IC_DAC_LF_BASE_N_GAIN_CAL_3_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff
        IC_DAC_LF_BASE_N_GAIN_CAL_3_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_BASE_N_GAIN_CAL_3_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL_3
        IC_DAC_LF_BASE_P_GAIN_CAL_3 = 0x58f0c
        IC_DAC_LF_BASE_P_GAIN_CAL_3_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff
        IC_DAC_LF_BASE_P_GAIN_CAL_3_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0
        IC_DAC_LF_BASE_P_GAIN_CAL_3_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY_3
        IC_DAC_CAL_RAM_IDELAY_3 = 0x58f80
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31
        IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL_3
        IC_DAC_CAL_RAM_PIPE_SEL_3 = 0x58fa4
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26
        IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0
        # Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR_3
        IC_DAC_CAL_RAM_CSR_3 = 0x58fbc
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_BUSY = 0x4
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2
        IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY_3
        IC_ADC_CAL_RAM_IDELAY_3 = 0x58fc0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31
        IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL_3
        IC_ADC_CAL_RAM_PIPE_SEL_3 = 0x58fe4
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26
        IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0
        # Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR_3
        IC_ADC_CAL_RAM_CSR_3 = 0x58ffc
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_BUSY = 0x4
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2
        IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0
 
        #class MW_IC : #Clock
        # Definitions for Clock_Clock::IC_CLK_ENA
        IC_CLK_ENA = 0x40220
        IC_CLK_ENA_IC_CLK_ENA_ADC_HF = 0x1
        IC_CLK_ENA_IC_CLK_ENA_ADC_HF_OFFSET = 0
        IC_CLK_ENA_IC_CLK_ENA_ADC_HF_RESET = 0x0
        IC_CLK_ENA_IC_CLK_ENA_ADC_LF = 0x2
        IC_CLK_ENA_IC_CLK_ENA_ADC_LF_OFFSET = 1
        IC_CLK_ENA_IC_CLK_ENA_ADC_LF_RESET = 0x0
        IC_CLK_ENA_IC_CLK_ENA_DAC_HF = 0x4
        IC_CLK_ENA_IC_CLK_ENA_DAC_HF_OFFSET = 2
        IC_CLK_ENA_IC_CLK_ENA_DAC_HF_RESET = 0x0
        IC_CLK_ENA_IC_CLK_ENA_DAC_LF = 0x8
        IC_CLK_ENA_IC_CLK_ENA_DAC_LF_OFFSET = 3
        IC_CLK_ENA_IC_CLK_ENA_DAC_LF_RESET = 0x0
        IC_CLK_ENA_IC_CLK_ENA_GBS_SEL = 0x10
        IC_CLK_ENA_IC_CLK_ENA_GBS_SEL_OFFSET = 4
        IC_CLK_ENA_IC_CLK_ENA_GBS_SEL_RESET = 0x0
        IC_CLK_ENA_IC_CLK_ENA_GBS = 0x20
        IC_CLK_ENA_IC_CLK_ENA_GBS_OFFSET = 5
        IC_CLK_ENA_IC_CLK_ENA_GBS_RESET = 0x0
        # Definitions for Clock_Clock::IC_CLK_CTRL
        IC_CLK_CTRL = 0x40224
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD = 0x1
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD_OFFSET = 0
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD_RESET = 0x0
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA = 0x2
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA_OFFSET = 1
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA_RESET = 0x0
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2
        IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD = 0x10
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD_OFFSET = 4
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD_RESET = 0x0
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA = 0x20
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA_OFFSET = 5
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA_RESET = 0x0
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6
        IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD = 0x100
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD_OFFSET = 8
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD_RESET = 0x0
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA = 0x200
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA_OFFSET = 9
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA_RESET = 0x0
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10
        IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_HIGH_CNT
        IC_DAC_HIGH_CNT = 0x40240
        IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT = 0x1ffffff
        IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT_OFFSET = 0
        IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_LOW_CNT
        IC_DAC_LOW_CNT = 0x40244
        IC_DAC_LOW_CNT_IC_DAC_LOW_CNT = 0x1ffffff
        IC_DAC_LOW_CNT_IC_DAC_LOW_CNT_OFFSET = 0
        IC_DAC_LOW_CNT_IC_DAC_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE
        IC_DAC_CLK_START_PHASE = 0x4024c
        IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE = 0x3ffffff
        IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE_OFFSET = 0
        IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_HIGH_CNT
        IC_ADC_HIGH_CNT = 0x40260
        IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT = 0x1ffffff
        IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT_OFFSET = 0
        IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_LOW_CNT
        IC_ADC_LOW_CNT = 0x40264
        IC_ADC_LOW_CNT_IC_ADC_LOW_CNT = 0x1ffffff
        IC_ADC_LOW_CNT_IC_ADC_LOW_CNT_OFFSET = 0
        IC_ADC_LOW_CNT_IC_ADC_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE
        IC_ADC_CLK_START_PHASE = 0x4026c
        IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE = 0x3ffffff
        IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE_OFFSET = 0
        IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_HIGH_CNT
        IC_GGS_HIGH_CNT = 0x40270
        IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT = 0x1ffffff
        IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT_OFFSET = 0
        IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_LOW_CNT
        IC_GGS_LOW_CNT = 0x40274
        IC_GGS_LOW_CNT_IC_GGS_LOW_CNT = 0x1ffffff
        IC_GGS_LOW_CNT_IC_GGS_LOW_CNT_OFFSET = 0
        IC_GGS_LOW_CNT_IC_GGS_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE
        IC_GGS_CLK_START_PHASE = 0x4027c
        IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE = 0x3ffffff
        IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE_OFFSET = 0
        IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_CLK
        IC_MEAS_ADC_CLK = 0x40380
        IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK = 0xffffffff
        IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK_OFFSET = 0
        IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_CLK
        IC_MEAS_DAC_CLK = 0x40384
        IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK = 0xffffffff
        IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK_OFFSET = 0
        IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK
        IC_MEAS_ADC_PAR_CLK = 0x40388
        IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK = 0xffffffff
        IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK_OFFSET = 0
        IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK
        IC_MEAS_DAC_PAR_CLK = 0x4038c
        IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK = 0xffffffff
        IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK_OFFSET = 0
        IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK
        IC_MEAS_DAC_RAM_DATA_CLK = 0x40390
        IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff
        IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0
        IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK
        IC_MEAS_DCM_DAC_CLK = 0x40394
        IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK = 0xffffffff
        IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK_OFFSET = 0
        IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK
        IC_MEAS_ADC_RAM_DATA_CLK = 0x40398
        IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff
        IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0
        IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK
        IC_MEAS_DATA_TX_PAR_CLK = 0x403a0
        IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff
        IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0
        IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK
        IC_MEAS_DATA_RX_PAR_CLK = 0x403a4
        IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff
        IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0
        IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK
        IC_MEAS_TRIGGER_TX_PAR_CLK = 0x403a8
        IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff
        IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0
        IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK
        IC_MEAS_TRIGGER_RX_PAR_CLK = 0x403ac
        IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff
        IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0
        IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0
 
        #class MW_IC : #Clock
        # Definitions for Clock_Clock::IC_CLK_ENA_1
        IC_CLK_ENA_1 = 0x48220
        IC_CLK_ENA_1_IC_CLK_ENA_ADC_HF = 0x1
        IC_CLK_ENA_1_IC_CLK_ENA_ADC_HF_OFFSET = 0
        IC_CLK_ENA_1_IC_CLK_ENA_ADC_HF_RESET = 0x0
        IC_CLK_ENA_1_IC_CLK_ENA_ADC_LF = 0x2
        IC_CLK_ENA_1_IC_CLK_ENA_ADC_LF_OFFSET = 1
        IC_CLK_ENA_1_IC_CLK_ENA_ADC_LF_RESET = 0x0
        IC_CLK_ENA_1_IC_CLK_ENA_DAC_HF = 0x4
        IC_CLK_ENA_1_IC_CLK_ENA_DAC_HF_OFFSET = 2
        IC_CLK_ENA_1_IC_CLK_ENA_DAC_HF_RESET = 0x0
        IC_CLK_ENA_1_IC_CLK_ENA_DAC_LF = 0x8
        IC_CLK_ENA_1_IC_CLK_ENA_DAC_LF_OFFSET = 3
        IC_CLK_ENA_1_IC_CLK_ENA_DAC_LF_RESET = 0x0
        IC_CLK_ENA_1_IC_CLK_ENA_GBS_SEL = 0x10
        IC_CLK_ENA_1_IC_CLK_ENA_GBS_SEL_OFFSET = 4
        IC_CLK_ENA_1_IC_CLK_ENA_GBS_SEL_RESET = 0x0
        IC_CLK_ENA_1_IC_CLK_ENA_GBS = 0x20
        IC_CLK_ENA_1_IC_CLK_ENA_GBS_OFFSET = 5
        IC_CLK_ENA_1_IC_CLK_ENA_GBS_RESET = 0x0
        # Definitions for Clock_Clock::IC_CLK_CTRL_1
        IC_CLK_CTRL_1 = 0x48224
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_LD = 0x1
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_LD_OFFSET = 0
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_LD_RESET = 0x0
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_ENA = 0x2
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_ENA_OFFSET = 1
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_ENA_RESET = 0x0
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2
        IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_LD = 0x10
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_LD_OFFSET = 4
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_LD_RESET = 0x0
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_ENA = 0x20
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_ENA_OFFSET = 5
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_ENA_RESET = 0x0
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6
        IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_LD = 0x100
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_LD_OFFSET = 8
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_LD_RESET = 0x0
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_ENA = 0x200
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_ENA_OFFSET = 9
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_ENA_RESET = 0x0
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10
        IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_HIGH_CNT_1
        IC_DAC_HIGH_CNT_1 = 0x48240
        IC_DAC_HIGH_CNT_1_IC_DAC_HIGH_CNT = 0x1ffffff
        IC_DAC_HIGH_CNT_1_IC_DAC_HIGH_CNT_OFFSET = 0
        IC_DAC_HIGH_CNT_1_IC_DAC_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_LOW_CNT_1
        IC_DAC_LOW_CNT_1 = 0x48244
        IC_DAC_LOW_CNT_1_IC_DAC_LOW_CNT = 0x1ffffff
        IC_DAC_LOW_CNT_1_IC_DAC_LOW_CNT_OFFSET = 0
        IC_DAC_LOW_CNT_1_IC_DAC_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE_1
        IC_DAC_CLK_START_PHASE_1 = 0x4824c
        IC_DAC_CLK_START_PHASE_1_IC_DAC_CLK_START_PHASE = 0x3ffffff
        IC_DAC_CLK_START_PHASE_1_IC_DAC_CLK_START_PHASE_OFFSET = 0
        IC_DAC_CLK_START_PHASE_1_IC_DAC_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_HIGH_CNT_1
        IC_ADC_HIGH_CNT_1 = 0x48260
        IC_ADC_HIGH_CNT_1_IC_ADC_HIGH_CNT = 0x1ffffff
        IC_ADC_HIGH_CNT_1_IC_ADC_HIGH_CNT_OFFSET = 0
        IC_ADC_HIGH_CNT_1_IC_ADC_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_LOW_CNT_1
        IC_ADC_LOW_CNT_1 = 0x48264
        IC_ADC_LOW_CNT_1_IC_ADC_LOW_CNT = 0x1ffffff
        IC_ADC_LOW_CNT_1_IC_ADC_LOW_CNT_OFFSET = 0
        IC_ADC_LOW_CNT_1_IC_ADC_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE_1
        IC_ADC_CLK_START_PHASE_1 = 0x4826c
        IC_ADC_CLK_START_PHASE_1_IC_ADC_CLK_START_PHASE = 0x3ffffff
        IC_ADC_CLK_START_PHASE_1_IC_ADC_CLK_START_PHASE_OFFSET = 0
        IC_ADC_CLK_START_PHASE_1_IC_ADC_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_HIGH_CNT_1
        IC_GGS_HIGH_CNT_1 = 0x48270
        IC_GGS_HIGH_CNT_1_IC_GGS_HIGH_CNT = 0x1ffffff
        IC_GGS_HIGH_CNT_1_IC_GGS_HIGH_CNT_OFFSET = 0
        IC_GGS_HIGH_CNT_1_IC_GGS_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_LOW_CNT_1
        IC_GGS_LOW_CNT_1 = 0x48274
        IC_GGS_LOW_CNT_1_IC_GGS_LOW_CNT = 0x1ffffff
        IC_GGS_LOW_CNT_1_IC_GGS_LOW_CNT_OFFSET = 0
        IC_GGS_LOW_CNT_1_IC_GGS_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE_1
        IC_GGS_CLK_START_PHASE_1 = 0x4827c
        IC_GGS_CLK_START_PHASE_1_IC_GGS_CLK_START_PHASE = 0x3ffffff
        IC_GGS_CLK_START_PHASE_1_IC_GGS_CLK_START_PHASE_OFFSET = 0
        IC_GGS_CLK_START_PHASE_1_IC_GGS_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_CLK_1
        IC_MEAS_ADC_CLK_1 = 0x48380
        IC_MEAS_ADC_CLK_1_IC_MEAS_ADC_CLK = 0xffffffff
        IC_MEAS_ADC_CLK_1_IC_MEAS_ADC_CLK_OFFSET = 0
        IC_MEAS_ADC_CLK_1_IC_MEAS_ADC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_CLK_1
        IC_MEAS_DAC_CLK_1 = 0x48384
        IC_MEAS_DAC_CLK_1_IC_MEAS_DAC_CLK = 0xffffffff
        IC_MEAS_DAC_CLK_1_IC_MEAS_DAC_CLK_OFFSET = 0
        IC_MEAS_DAC_CLK_1_IC_MEAS_DAC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK_1
        IC_MEAS_ADC_PAR_CLK_1 = 0x48388
        IC_MEAS_ADC_PAR_CLK_1_IC_MEAS_ADC_PAR_CLK = 0xffffffff
        IC_MEAS_ADC_PAR_CLK_1_IC_MEAS_ADC_PAR_CLK_OFFSET = 0
        IC_MEAS_ADC_PAR_CLK_1_IC_MEAS_ADC_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK_1
        IC_MEAS_DAC_PAR_CLK_1 = 0x4838c
        IC_MEAS_DAC_PAR_CLK_1_IC_MEAS_DAC_PAR_CLK = 0xffffffff
        IC_MEAS_DAC_PAR_CLK_1_IC_MEAS_DAC_PAR_CLK_OFFSET = 0
        IC_MEAS_DAC_PAR_CLK_1_IC_MEAS_DAC_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK_1
        IC_MEAS_DAC_RAM_DATA_CLK_1 = 0x48390
        IC_MEAS_DAC_RAM_DATA_CLK_1_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff
        IC_MEAS_DAC_RAM_DATA_CLK_1_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0
        IC_MEAS_DAC_RAM_DATA_CLK_1_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK_1
        IC_MEAS_DCM_DAC_CLK_1 = 0x48394
        IC_MEAS_DCM_DAC_CLK_1_IC_MEAS_DCM_DAC_CLK = 0xffffffff
        IC_MEAS_DCM_DAC_CLK_1_IC_MEAS_DCM_DAC_CLK_OFFSET = 0
        IC_MEAS_DCM_DAC_CLK_1_IC_MEAS_DCM_DAC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK_1
        IC_MEAS_ADC_RAM_DATA_CLK_1 = 0x48398
        IC_MEAS_ADC_RAM_DATA_CLK_1_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff
        IC_MEAS_ADC_RAM_DATA_CLK_1_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0
        IC_MEAS_ADC_RAM_DATA_CLK_1_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK_1
        IC_MEAS_DATA_TX_PAR_CLK_1 = 0x483a0
        IC_MEAS_DATA_TX_PAR_CLK_1_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff
        IC_MEAS_DATA_TX_PAR_CLK_1_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0
        IC_MEAS_DATA_TX_PAR_CLK_1_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK_1
        IC_MEAS_DATA_RX_PAR_CLK_1 = 0x483a4
        IC_MEAS_DATA_RX_PAR_CLK_1_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff
        IC_MEAS_DATA_RX_PAR_CLK_1_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0
        IC_MEAS_DATA_RX_PAR_CLK_1_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK_1
        IC_MEAS_TRIGGER_TX_PAR_CLK_1 = 0x483a8
        IC_MEAS_TRIGGER_TX_PAR_CLK_1_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff
        IC_MEAS_TRIGGER_TX_PAR_CLK_1_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0
        IC_MEAS_TRIGGER_TX_PAR_CLK_1_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK_1
        IC_MEAS_TRIGGER_RX_PAR_CLK_1 = 0x483ac
        IC_MEAS_TRIGGER_RX_PAR_CLK_1_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff
        IC_MEAS_TRIGGER_RX_PAR_CLK_1_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0
        IC_MEAS_TRIGGER_RX_PAR_CLK_1_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0
 
        #class MW_IC : #Clock
        # Definitions for Clock_Clock::IC_CLK_ENA_2
        IC_CLK_ENA_2 = 0x50220
        IC_CLK_ENA_2_IC_CLK_ENA_ADC_HF = 0x1
        IC_CLK_ENA_2_IC_CLK_ENA_ADC_HF_OFFSET = 0
        IC_CLK_ENA_2_IC_CLK_ENA_ADC_HF_RESET = 0x0
        IC_CLK_ENA_2_IC_CLK_ENA_ADC_LF = 0x2
        IC_CLK_ENA_2_IC_CLK_ENA_ADC_LF_OFFSET = 1
        IC_CLK_ENA_2_IC_CLK_ENA_ADC_LF_RESET = 0x0
        IC_CLK_ENA_2_IC_CLK_ENA_DAC_HF = 0x4
        IC_CLK_ENA_2_IC_CLK_ENA_DAC_HF_OFFSET = 2
        IC_CLK_ENA_2_IC_CLK_ENA_DAC_HF_RESET = 0x0
        IC_CLK_ENA_2_IC_CLK_ENA_DAC_LF = 0x8
        IC_CLK_ENA_2_IC_CLK_ENA_DAC_LF_OFFSET = 3
        IC_CLK_ENA_2_IC_CLK_ENA_DAC_LF_RESET = 0x0
        IC_CLK_ENA_2_IC_CLK_ENA_GBS_SEL = 0x10
        IC_CLK_ENA_2_IC_CLK_ENA_GBS_SEL_OFFSET = 4
        IC_CLK_ENA_2_IC_CLK_ENA_GBS_SEL_RESET = 0x0
        IC_CLK_ENA_2_IC_CLK_ENA_GBS = 0x20
        IC_CLK_ENA_2_IC_CLK_ENA_GBS_OFFSET = 5
        IC_CLK_ENA_2_IC_CLK_ENA_GBS_RESET = 0x0
        # Definitions for Clock_Clock::IC_CLK_CTRL_2
        IC_CLK_CTRL_2 = 0x50224
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_LD = 0x1
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_LD_OFFSET = 0
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_LD_RESET = 0x0
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_ENA = 0x2
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_ENA_OFFSET = 1
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_ENA_RESET = 0x0
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2
        IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_LD = 0x10
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_LD_OFFSET = 4
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_LD_RESET = 0x0
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_ENA = 0x20
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_ENA_OFFSET = 5
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_ENA_RESET = 0x0
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6
        IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_LD = 0x100
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_LD_OFFSET = 8
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_LD_RESET = 0x0
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_ENA = 0x200
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_ENA_OFFSET = 9
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_ENA_RESET = 0x0
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10
        IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_HIGH_CNT_2
        IC_DAC_HIGH_CNT_2 = 0x50240
        IC_DAC_HIGH_CNT_2_IC_DAC_HIGH_CNT = 0x1ffffff
        IC_DAC_HIGH_CNT_2_IC_DAC_HIGH_CNT_OFFSET = 0
        IC_DAC_HIGH_CNT_2_IC_DAC_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_LOW_CNT_2
        IC_DAC_LOW_CNT_2 = 0x50244
        IC_DAC_LOW_CNT_2_IC_DAC_LOW_CNT = 0x1ffffff
        IC_DAC_LOW_CNT_2_IC_DAC_LOW_CNT_OFFSET = 0
        IC_DAC_LOW_CNT_2_IC_DAC_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE_2
        IC_DAC_CLK_START_PHASE_2 = 0x5024c
        IC_DAC_CLK_START_PHASE_2_IC_DAC_CLK_START_PHASE = 0x3ffffff
        IC_DAC_CLK_START_PHASE_2_IC_DAC_CLK_START_PHASE_OFFSET = 0
        IC_DAC_CLK_START_PHASE_2_IC_DAC_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_HIGH_CNT_2
        IC_ADC_HIGH_CNT_2 = 0x50260
        IC_ADC_HIGH_CNT_2_IC_ADC_HIGH_CNT = 0x1ffffff
        IC_ADC_HIGH_CNT_2_IC_ADC_HIGH_CNT_OFFSET = 0
        IC_ADC_HIGH_CNT_2_IC_ADC_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_LOW_CNT_2
        IC_ADC_LOW_CNT_2 = 0x50264
        IC_ADC_LOW_CNT_2_IC_ADC_LOW_CNT = 0x1ffffff
        IC_ADC_LOW_CNT_2_IC_ADC_LOW_CNT_OFFSET = 0
        IC_ADC_LOW_CNT_2_IC_ADC_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE_2
        IC_ADC_CLK_START_PHASE_2 = 0x5026c
        IC_ADC_CLK_START_PHASE_2_IC_ADC_CLK_START_PHASE = 0x3ffffff
        IC_ADC_CLK_START_PHASE_2_IC_ADC_CLK_START_PHASE_OFFSET = 0
        IC_ADC_CLK_START_PHASE_2_IC_ADC_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_HIGH_CNT_2
        IC_GGS_HIGH_CNT_2 = 0x50270
        IC_GGS_HIGH_CNT_2_IC_GGS_HIGH_CNT = 0x1ffffff
        IC_GGS_HIGH_CNT_2_IC_GGS_HIGH_CNT_OFFSET = 0
        IC_GGS_HIGH_CNT_2_IC_GGS_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_LOW_CNT_2
        IC_GGS_LOW_CNT_2 = 0x50274
        IC_GGS_LOW_CNT_2_IC_GGS_LOW_CNT = 0x1ffffff
        IC_GGS_LOW_CNT_2_IC_GGS_LOW_CNT_OFFSET = 0
        IC_GGS_LOW_CNT_2_IC_GGS_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE_2
        IC_GGS_CLK_START_PHASE_2 = 0x5027c
        IC_GGS_CLK_START_PHASE_2_IC_GGS_CLK_START_PHASE = 0x3ffffff
        IC_GGS_CLK_START_PHASE_2_IC_GGS_CLK_START_PHASE_OFFSET = 0
        IC_GGS_CLK_START_PHASE_2_IC_GGS_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_CLK_2
        IC_MEAS_ADC_CLK_2 = 0x50380
        IC_MEAS_ADC_CLK_2_IC_MEAS_ADC_CLK = 0xffffffff
        IC_MEAS_ADC_CLK_2_IC_MEAS_ADC_CLK_OFFSET = 0
        IC_MEAS_ADC_CLK_2_IC_MEAS_ADC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_CLK_2
        IC_MEAS_DAC_CLK_2 = 0x50384
        IC_MEAS_DAC_CLK_2_IC_MEAS_DAC_CLK = 0xffffffff
        IC_MEAS_DAC_CLK_2_IC_MEAS_DAC_CLK_OFFSET = 0
        IC_MEAS_DAC_CLK_2_IC_MEAS_DAC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK_2
        IC_MEAS_ADC_PAR_CLK_2 = 0x50388
        IC_MEAS_ADC_PAR_CLK_2_IC_MEAS_ADC_PAR_CLK = 0xffffffff
        IC_MEAS_ADC_PAR_CLK_2_IC_MEAS_ADC_PAR_CLK_OFFSET = 0
        IC_MEAS_ADC_PAR_CLK_2_IC_MEAS_ADC_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK_2
        IC_MEAS_DAC_PAR_CLK_2 = 0x5038c
        IC_MEAS_DAC_PAR_CLK_2_IC_MEAS_DAC_PAR_CLK = 0xffffffff
        IC_MEAS_DAC_PAR_CLK_2_IC_MEAS_DAC_PAR_CLK_OFFSET = 0
        IC_MEAS_DAC_PAR_CLK_2_IC_MEAS_DAC_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK_2
        IC_MEAS_DAC_RAM_DATA_CLK_2 = 0x50390
        IC_MEAS_DAC_RAM_DATA_CLK_2_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff
        IC_MEAS_DAC_RAM_DATA_CLK_2_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0
        IC_MEAS_DAC_RAM_DATA_CLK_2_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK_2
        IC_MEAS_DCM_DAC_CLK_2 = 0x50394
        IC_MEAS_DCM_DAC_CLK_2_IC_MEAS_DCM_DAC_CLK = 0xffffffff
        IC_MEAS_DCM_DAC_CLK_2_IC_MEAS_DCM_DAC_CLK_OFFSET = 0
        IC_MEAS_DCM_DAC_CLK_2_IC_MEAS_DCM_DAC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK_2
        IC_MEAS_ADC_RAM_DATA_CLK_2 = 0x50398
        IC_MEAS_ADC_RAM_DATA_CLK_2_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff
        IC_MEAS_ADC_RAM_DATA_CLK_2_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0
        IC_MEAS_ADC_RAM_DATA_CLK_2_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK_2
        IC_MEAS_DATA_TX_PAR_CLK_2 = 0x503a0
        IC_MEAS_DATA_TX_PAR_CLK_2_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff
        IC_MEAS_DATA_TX_PAR_CLK_2_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0
        IC_MEAS_DATA_TX_PAR_CLK_2_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK_2
        IC_MEAS_DATA_RX_PAR_CLK_2 = 0x503a4
        IC_MEAS_DATA_RX_PAR_CLK_2_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff
        IC_MEAS_DATA_RX_PAR_CLK_2_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0
        IC_MEAS_DATA_RX_PAR_CLK_2_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK_2
        IC_MEAS_TRIGGER_TX_PAR_CLK_2 = 0x503a8
        IC_MEAS_TRIGGER_TX_PAR_CLK_2_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff
        IC_MEAS_TRIGGER_TX_PAR_CLK_2_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0
        IC_MEAS_TRIGGER_TX_PAR_CLK_2_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK_2
        IC_MEAS_TRIGGER_RX_PAR_CLK_2 = 0x503ac
        IC_MEAS_TRIGGER_RX_PAR_CLK_2_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff
        IC_MEAS_TRIGGER_RX_PAR_CLK_2_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0
        IC_MEAS_TRIGGER_RX_PAR_CLK_2_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0
 
        #class MW_IC : #Clock
        # Definitions for Clock_Clock::IC_CLK_ENA_3
        IC_CLK_ENA_3 = 0x58220
        IC_CLK_ENA_3_IC_CLK_ENA_ADC_HF = 0x1
        IC_CLK_ENA_3_IC_CLK_ENA_ADC_HF_OFFSET = 0
        IC_CLK_ENA_3_IC_CLK_ENA_ADC_HF_RESET = 0x0
        IC_CLK_ENA_3_IC_CLK_ENA_ADC_LF = 0x2
        IC_CLK_ENA_3_IC_CLK_ENA_ADC_LF_OFFSET = 1
        IC_CLK_ENA_3_IC_CLK_ENA_ADC_LF_RESET = 0x0
        IC_CLK_ENA_3_IC_CLK_ENA_DAC_HF = 0x4
        IC_CLK_ENA_3_IC_CLK_ENA_DAC_HF_OFFSET = 2
        IC_CLK_ENA_3_IC_CLK_ENA_DAC_HF_RESET = 0x0
        IC_CLK_ENA_3_IC_CLK_ENA_DAC_LF = 0x8
        IC_CLK_ENA_3_IC_CLK_ENA_DAC_LF_OFFSET = 3
        IC_CLK_ENA_3_IC_CLK_ENA_DAC_LF_RESET = 0x0
        IC_CLK_ENA_3_IC_CLK_ENA_GBS_SEL = 0x10
        IC_CLK_ENA_3_IC_CLK_ENA_GBS_SEL_OFFSET = 4
        IC_CLK_ENA_3_IC_CLK_ENA_GBS_SEL_RESET = 0x0
        IC_CLK_ENA_3_IC_CLK_ENA_GBS = 0x20
        IC_CLK_ENA_3_IC_CLK_ENA_GBS_OFFSET = 5
        IC_CLK_ENA_3_IC_CLK_ENA_GBS_RESET = 0x0
        # Definitions for Clock_Clock::IC_CLK_CTRL_3
        IC_CLK_CTRL_3 = 0x58224
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_LD = 0x1
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_LD_OFFSET = 0
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_LD_RESET = 0x0
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_ENA = 0x2
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_ENA_OFFSET = 1
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_ENA_RESET = 0x0
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2
        IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_LD = 0x10
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_LD_OFFSET = 4
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_LD_RESET = 0x0
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_ENA = 0x20
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_ENA_OFFSET = 5
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_ENA_RESET = 0x0
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6
        IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_LD = 0x100
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_LD_OFFSET = 8
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_LD_RESET = 0x0
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_ENA = 0x200
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_ENA_OFFSET = 9
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_ENA_RESET = 0x0
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10
        IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_HIGH_CNT_3
        IC_DAC_HIGH_CNT_3 = 0x58240
        IC_DAC_HIGH_CNT_3_IC_DAC_HIGH_CNT = 0x1ffffff
        IC_DAC_HIGH_CNT_3_IC_DAC_HIGH_CNT_OFFSET = 0
        IC_DAC_HIGH_CNT_3_IC_DAC_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_LOW_CNT_3
        IC_DAC_LOW_CNT_3 = 0x58244
        IC_DAC_LOW_CNT_3_IC_DAC_LOW_CNT = 0x1ffffff
        IC_DAC_LOW_CNT_3_IC_DAC_LOW_CNT_OFFSET = 0
        IC_DAC_LOW_CNT_3_IC_DAC_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE_3
        IC_DAC_CLK_START_PHASE_3 = 0x5824c
        IC_DAC_CLK_START_PHASE_3_IC_DAC_CLK_START_PHASE = 0x3ffffff
        IC_DAC_CLK_START_PHASE_3_IC_DAC_CLK_START_PHASE_OFFSET = 0
        IC_DAC_CLK_START_PHASE_3_IC_DAC_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_HIGH_CNT_3
        IC_ADC_HIGH_CNT_3 = 0x58260
        IC_ADC_HIGH_CNT_3_IC_ADC_HIGH_CNT = 0x1ffffff
        IC_ADC_HIGH_CNT_3_IC_ADC_HIGH_CNT_OFFSET = 0
        IC_ADC_HIGH_CNT_3_IC_ADC_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_LOW_CNT_3
        IC_ADC_LOW_CNT_3 = 0x58264
        IC_ADC_LOW_CNT_3_IC_ADC_LOW_CNT = 0x1ffffff
        IC_ADC_LOW_CNT_3_IC_ADC_LOW_CNT_OFFSET = 0
        IC_ADC_LOW_CNT_3_IC_ADC_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE_3
        IC_ADC_CLK_START_PHASE_3 = 0x5826c
        IC_ADC_CLK_START_PHASE_3_IC_ADC_CLK_START_PHASE = 0x3ffffff
        IC_ADC_CLK_START_PHASE_3_IC_ADC_CLK_START_PHASE_OFFSET = 0
        IC_ADC_CLK_START_PHASE_3_IC_ADC_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_HIGH_CNT_3
        IC_GGS_HIGH_CNT_3 = 0x58270
        IC_GGS_HIGH_CNT_3_IC_GGS_HIGH_CNT = 0x1ffffff
        IC_GGS_HIGH_CNT_3_IC_GGS_HIGH_CNT_OFFSET = 0
        IC_GGS_HIGH_CNT_3_IC_GGS_HIGH_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_LOW_CNT_3
        IC_GGS_LOW_CNT_3 = 0x58274
        IC_GGS_LOW_CNT_3_IC_GGS_LOW_CNT = 0x1ffffff
        IC_GGS_LOW_CNT_3_IC_GGS_LOW_CNT_OFFSET = 0
        IC_GGS_LOW_CNT_3_IC_GGS_LOW_CNT_RESET = 0x0
        # Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE_3
        IC_GGS_CLK_START_PHASE_3 = 0x5827c
        IC_GGS_CLK_START_PHASE_3_IC_GGS_CLK_START_PHASE = 0x3ffffff
        IC_GGS_CLK_START_PHASE_3_IC_GGS_CLK_START_PHASE_OFFSET = 0
        IC_GGS_CLK_START_PHASE_3_IC_GGS_CLK_START_PHASE_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_CLK_3
        IC_MEAS_ADC_CLK_3 = 0x58380
        IC_MEAS_ADC_CLK_3_IC_MEAS_ADC_CLK = 0xffffffff
        IC_MEAS_ADC_CLK_3_IC_MEAS_ADC_CLK_OFFSET = 0
        IC_MEAS_ADC_CLK_3_IC_MEAS_ADC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_CLK_3
        IC_MEAS_DAC_CLK_3 = 0x58384
        IC_MEAS_DAC_CLK_3_IC_MEAS_DAC_CLK = 0xffffffff
        IC_MEAS_DAC_CLK_3_IC_MEAS_DAC_CLK_OFFSET = 0
        IC_MEAS_DAC_CLK_3_IC_MEAS_DAC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK_3
        IC_MEAS_ADC_PAR_CLK_3 = 0x58388
        IC_MEAS_ADC_PAR_CLK_3_IC_MEAS_ADC_PAR_CLK = 0xffffffff
        IC_MEAS_ADC_PAR_CLK_3_IC_MEAS_ADC_PAR_CLK_OFFSET = 0
        IC_MEAS_ADC_PAR_CLK_3_IC_MEAS_ADC_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK_3
        IC_MEAS_DAC_PAR_CLK_3 = 0x5838c
        IC_MEAS_DAC_PAR_CLK_3_IC_MEAS_DAC_PAR_CLK = 0xffffffff
        IC_MEAS_DAC_PAR_CLK_3_IC_MEAS_DAC_PAR_CLK_OFFSET = 0
        IC_MEAS_DAC_PAR_CLK_3_IC_MEAS_DAC_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK_3
        IC_MEAS_DAC_RAM_DATA_CLK_3 = 0x58390
        IC_MEAS_DAC_RAM_DATA_CLK_3_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff
        IC_MEAS_DAC_RAM_DATA_CLK_3_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0
        IC_MEAS_DAC_RAM_DATA_CLK_3_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK_3
        IC_MEAS_DCM_DAC_CLK_3 = 0x58394
        IC_MEAS_DCM_DAC_CLK_3_IC_MEAS_DCM_DAC_CLK = 0xffffffff
        IC_MEAS_DCM_DAC_CLK_3_IC_MEAS_DCM_DAC_CLK_OFFSET = 0
        IC_MEAS_DCM_DAC_CLK_3_IC_MEAS_DCM_DAC_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK_3
        IC_MEAS_ADC_RAM_DATA_CLK_3 = 0x58398
        IC_MEAS_ADC_RAM_DATA_CLK_3_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff
        IC_MEAS_ADC_RAM_DATA_CLK_3_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0
        IC_MEAS_ADC_RAM_DATA_CLK_3_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK_3
        IC_MEAS_DATA_TX_PAR_CLK_3 = 0x583a0
        IC_MEAS_DATA_TX_PAR_CLK_3_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff
        IC_MEAS_DATA_TX_PAR_CLK_3_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0
        IC_MEAS_DATA_TX_PAR_CLK_3_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK_3
        IC_MEAS_DATA_RX_PAR_CLK_3 = 0x583a4
        IC_MEAS_DATA_RX_PAR_CLK_3_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff
        IC_MEAS_DATA_RX_PAR_CLK_3_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0
        IC_MEAS_DATA_RX_PAR_CLK_3_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK_3
        IC_MEAS_TRIGGER_TX_PAR_CLK_3 = 0x583a8
        IC_MEAS_TRIGGER_TX_PAR_CLK_3_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff
        IC_MEAS_TRIGGER_TX_PAR_CLK_3_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0
        IC_MEAS_TRIGGER_TX_PAR_CLK_3_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0
        # Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK_3
        IC_MEAS_TRIGGER_RX_PAR_CLK_3 = 0x583ac
        IC_MEAS_TRIGGER_RX_PAR_CLK_3_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff
        IC_MEAS_TRIGGER_RX_PAR_CLK_3_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0
        IC_MEAS_TRIGGER_RX_PAR_CLK_3_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0
 
        #class MW_IC : #Dds
        # Definitions for Dds_Dds::IC_CFR1
        IC_CFR1 = 0x40280
        IC_CFR1_IC_CFR1 = 0xffffffff
        IC_CFR1_IC_CFR1_OFFSET = 0
        IC_CFR1_IC_CFR1_RESET = 0x0
        # Definitions for Dds_Dds::IC_CFR2_LOW
        IC_CFR2_LOW = 0x40288
        IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP = 0x38
        IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3
        IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00
        IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8
        IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000
        IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12
        IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000
        IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16
        IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000
        IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24
        IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000
        IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25
        IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29
        IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0
        # Definitions for Dds_Dds::IC_CFR2_HIGH
        IC_CFR2_HIGH = 0x4028c
        IC_CFR2_HIGH_IC_CFR2_HIGH = 0xffffffff
        IC_CFR2_HIGH_IC_CFR2_HIGH_OFFSET = 0
        IC_CFR2_HIGH_IC_CFR2_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_RDFTW
        IC_RDFTW = 0x40290
        IC_RDFTW_IC_RDFTW = 0xffffffff
        IC_RDFTW_IC_RDFTW_OFFSET = 0
        IC_RDFTW_IC_RDFTW_RESET = 0x0
        # Definitions for Dds_Dds::IC_FDFTW
        IC_FDFTW = 0x40298
        IC_FDFTW_IC_FDFTW = 0xffffffff
        IC_FDFTW_IC_FDFTW_OFFSET = 0
        IC_FDFTW_IC_FDFTW_RESET = 0x0
        # Definitions for Dds_Dds::IC_RSRR
        IC_RSRR = 0x402a0
        IC_RSRR_IC_RSRR = 0xffffffff
        IC_RSRR_IC_RSRR_OFFSET = 0
        IC_RSRR_IC_RSRR_RESET = 0x0
        # Definitions for Dds_Dds::IC_FSRR
        IC_FSRR = 0x402a8
        IC_FSRR_IC_FSRR = 0xffffffff
        IC_FSRR_IC_FSRR_OFFSET = 0
        IC_FSRR_IC_FSRR_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR0_LOW
        IC_PCR0_LOW = 0x402b0
        IC_PCR0_LOW_IC_PCR0_LOW = 0xffffffff
        IC_PCR0_LOW_IC_PCR0_LOW_OFFSET = 0
        IC_PCR0_LOW_IC_PCR0_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR0_HIGH
        IC_PCR0_HIGH = 0x402b4
        IC_PCR0_HIGH_IC_PCR0_HIGH = 0x1ffff
        IC_PCR0_HIGH_IC_PCR0_HIGH_OFFSET = 0
        IC_PCR0_HIGH_IC_PCR0_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR1_LOW
        IC_PCR1_LOW = 0x402b8
        IC_PCR1_LOW_IC_PCR1_LOW = 0xffffffff
        IC_PCR1_LOW_IC_PCR1_LOW_OFFSET = 0
        IC_PCR1_LOW_IC_PCR1_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR1_HIGH
        IC_PCR1_HIGH = 0x402bc
        IC_PCR1_HIGH_IC_PCR1_HIGH = 0x1ffff
        IC_PCR1_HIGH_IC_PCR1_HIGH_OFFSET = 0
        IC_PCR1_HIGH_IC_PCR1_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR2_LOW
        IC_PCR2_LOW = 0x402c0
        IC_PCR2_LOW_IC_PCR2_LOW = 0xffffffff
        IC_PCR2_LOW_IC_PCR2_LOW_OFFSET = 0
        IC_PCR2_LOW_IC_PCR2_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR2_HIGH
        IC_PCR2_HIGH = 0x402c4
        IC_PCR2_HIGH_IC_PCR2_HIGH = 0x1ffff
        IC_PCR2_HIGH_IC_PCR2_HIGH_OFFSET = 0
        IC_PCR2_HIGH_IC_PCR2_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR3_LOW
        IC_PCR3_LOW = 0x402c8
        IC_PCR3_LOW_IC_PCR3_LOW = 0xffffffff
        IC_PCR3_LOW_IC_PCR3_LOW_OFFSET = 0
        IC_PCR3_LOW_IC_PCR3_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR3_HIGH
        IC_PCR3_HIGH = 0x402cc
        IC_PCR3_HIGH_IC_PCR3_HIGH = 0x1ffff
        IC_PCR3_HIGH_IC_PCR3_HIGH_OFFSET = 0
        IC_PCR3_HIGH_IC_PCR3_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR4_LOW
        IC_PCR4_LOW = 0x402d0
        IC_PCR4_LOW_IC_PCR4_LOW = 0xffffffff
        IC_PCR4_LOW_IC_PCR4_LOW_OFFSET = 0
        IC_PCR4_LOW_IC_PCR4_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR4_HIGH
        IC_PCR4_HIGH = 0x402d4
        IC_PCR4_HIGH_IC_PCR4_HIGH = 0x1ffff
        IC_PCR4_HIGH_IC_PCR4_HIGH_OFFSET = 0
        IC_PCR4_HIGH_IC_PCR4_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR5_LOW
        IC_PCR5_LOW = 0x402d8
        IC_PCR5_LOW_IC_PCR5_LOW = 0xffffffff
        IC_PCR5_LOW_IC_PCR5_LOW_OFFSET = 0
        IC_PCR5_LOW_IC_PCR5_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR5_HIGH
        IC_PCR5_HIGH = 0x402dc
        IC_PCR5_HIGH_IC_PCR5_HIGH = 0x1ffff
        IC_PCR5_HIGH_IC_PCR5_HIGH_OFFSET = 0
        IC_PCR5_HIGH_IC_PCR5_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR6_LOW
        IC_PCR6_LOW = 0x402e0
        IC_PCR6_LOW_IC_PCR6_LOW = 0xffffffff
        IC_PCR6_LOW_IC_PCR6_LOW_OFFSET = 0
        IC_PCR6_LOW_IC_PCR6_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR6_HIGH
        IC_PCR6_HIGH = 0x402e4
        IC_PCR6_HIGH_IC_PCR6_HIGH = 0x1ffff
        IC_PCR6_HIGH_IC_PCR6_HIGH_OFFSET = 0
        IC_PCR6_HIGH_IC_PCR6_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR7_LOW
        IC_PCR7_LOW = 0x402e8
        IC_PCR7_LOW_IC_PCR7_LOW = 0xffffffff
        IC_PCR7_LOW_IC_PCR7_LOW_OFFSET = 0
        IC_PCR7_LOW_IC_PCR7_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR7_HIGH
        IC_PCR7_HIGH = 0x402ec
        IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ = 0xffff
        IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0
        IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0
        IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000
        IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16
        IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0
 
        #class MW_IC : #Dds
        # Definitions for Dds_Dds::IC_CFR1_1
        IC_CFR1_1 = 0x48280
        IC_CFR1_1_IC_CFR1 = 0xffffffff
        IC_CFR1_1_IC_CFR1_OFFSET = 0
        IC_CFR1_1_IC_CFR1_RESET = 0x0
        # Definitions for Dds_Dds::IC_CFR2_LOW_1
        IC_CFR2_LOW_1 = 0x48288
        IC_CFR2_LOW_1_IC_CFR2_LOW_CHARGE_PUMP = 0x38
        IC_CFR2_LOW_1_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3
        IC_CFR2_LOW_1_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000
        IC_CFR2_LOW_1_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12
        IC_CFR2_LOW_1_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000
        IC_CFR2_LOW_1_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16
        IC_CFR2_LOW_1_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000
        IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24
        IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000
        IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25
        IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29
        IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0
        # Definitions for Dds_Dds::IC_CFR2_HIGH_1
        IC_CFR2_HIGH_1 = 0x4828c
        IC_CFR2_HIGH_1_IC_CFR2_HIGH = 0xffffffff
        IC_CFR2_HIGH_1_IC_CFR2_HIGH_OFFSET = 0
        IC_CFR2_HIGH_1_IC_CFR2_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_RDFTW_1
        IC_RDFTW_1 = 0x48290
        IC_RDFTW_1_IC_RDFTW = 0xffffffff
        IC_RDFTW_1_IC_RDFTW_OFFSET = 0
        IC_RDFTW_1_IC_RDFTW_RESET = 0x0
        # Definitions for Dds_Dds::IC_FDFTW_1
        IC_FDFTW_1 = 0x48298
        IC_FDFTW_1_IC_FDFTW = 0xffffffff
        IC_FDFTW_1_IC_FDFTW_OFFSET = 0
        IC_FDFTW_1_IC_FDFTW_RESET = 0x0
        # Definitions for Dds_Dds::IC_RSRR_1
        IC_RSRR_1 = 0x482a0
        IC_RSRR_1_IC_RSRR = 0xffffffff
        IC_RSRR_1_IC_RSRR_OFFSET = 0
        IC_RSRR_1_IC_RSRR_RESET = 0x0
        # Definitions for Dds_Dds::IC_FSRR_1
        IC_FSRR_1 = 0x482a8
        IC_FSRR_1_IC_FSRR = 0xffffffff
        IC_FSRR_1_IC_FSRR_OFFSET = 0
        IC_FSRR_1_IC_FSRR_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR0_LOW_1
        IC_PCR0_LOW_1 = 0x482b0
        IC_PCR0_LOW_1_IC_PCR0_LOW = 0xffffffff
        IC_PCR0_LOW_1_IC_PCR0_LOW_OFFSET = 0
        IC_PCR0_LOW_1_IC_PCR0_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR0_HIGH_1
        IC_PCR0_HIGH_1 = 0x482b4
        IC_PCR0_HIGH_1_IC_PCR0_HIGH = 0x1ffff
        IC_PCR0_HIGH_1_IC_PCR0_HIGH_OFFSET = 0
        IC_PCR0_HIGH_1_IC_PCR0_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR1_LOW_1
        IC_PCR1_LOW_1 = 0x482b8
        IC_PCR1_LOW_1_IC_PCR1_LOW = 0xffffffff
        IC_PCR1_LOW_1_IC_PCR1_LOW_OFFSET = 0
        IC_PCR1_LOW_1_IC_PCR1_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR1_HIGH_1
        IC_PCR1_HIGH_1 = 0x482bc
        IC_PCR1_HIGH_1_IC_PCR1_HIGH = 0x1ffff
        IC_PCR1_HIGH_1_IC_PCR1_HIGH_OFFSET = 0
        IC_PCR1_HIGH_1_IC_PCR1_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR2_LOW_1
        IC_PCR2_LOW_1 = 0x482c0
        IC_PCR2_LOW_1_IC_PCR2_LOW = 0xffffffff
        IC_PCR2_LOW_1_IC_PCR2_LOW_OFFSET = 0
        IC_PCR2_LOW_1_IC_PCR2_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR2_HIGH_1
        IC_PCR2_HIGH_1 = 0x482c4
        IC_PCR2_HIGH_1_IC_PCR2_HIGH = 0x1ffff
        IC_PCR2_HIGH_1_IC_PCR2_HIGH_OFFSET = 0
        IC_PCR2_HIGH_1_IC_PCR2_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR3_LOW_1
        IC_PCR3_LOW_1 = 0x482c8
        IC_PCR3_LOW_1_IC_PCR3_LOW = 0xffffffff
        IC_PCR3_LOW_1_IC_PCR3_LOW_OFFSET = 0
        IC_PCR3_LOW_1_IC_PCR3_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR3_HIGH_1
        IC_PCR3_HIGH_1 = 0x482cc
        IC_PCR3_HIGH_1_IC_PCR3_HIGH = 0x1ffff
        IC_PCR3_HIGH_1_IC_PCR3_HIGH_OFFSET = 0
        IC_PCR3_HIGH_1_IC_PCR3_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR4_LOW_1
        IC_PCR4_LOW_1 = 0x482d0
        IC_PCR4_LOW_1_IC_PCR4_LOW = 0xffffffff
        IC_PCR4_LOW_1_IC_PCR4_LOW_OFFSET = 0
        IC_PCR4_LOW_1_IC_PCR4_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR4_HIGH_1
        IC_PCR4_HIGH_1 = 0x482d4
        IC_PCR4_HIGH_1_IC_PCR4_HIGH = 0x1ffff
        IC_PCR4_HIGH_1_IC_PCR4_HIGH_OFFSET = 0
        IC_PCR4_HIGH_1_IC_PCR4_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR5_LOW_1
        IC_PCR5_LOW_1 = 0x482d8
        IC_PCR5_LOW_1_IC_PCR5_LOW = 0xffffffff
        IC_PCR5_LOW_1_IC_PCR5_LOW_OFFSET = 0
        IC_PCR5_LOW_1_IC_PCR5_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR5_HIGH_1
        IC_PCR5_HIGH_1 = 0x482dc
        IC_PCR5_HIGH_1_IC_PCR5_HIGH = 0x1ffff
        IC_PCR5_HIGH_1_IC_PCR5_HIGH_OFFSET = 0
        IC_PCR5_HIGH_1_IC_PCR5_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR6_LOW_1
        IC_PCR6_LOW_1 = 0x482e0
        IC_PCR6_LOW_1_IC_PCR6_LOW = 0xffffffff
        IC_PCR6_LOW_1_IC_PCR6_LOW_OFFSET = 0
        IC_PCR6_LOW_1_IC_PCR6_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR6_HIGH_1
        IC_PCR6_HIGH_1 = 0x482e4
        IC_PCR6_HIGH_1_IC_PCR6_HIGH = 0x1ffff
        IC_PCR6_HIGH_1_IC_PCR6_HIGH_OFFSET = 0
        IC_PCR6_HIGH_1_IC_PCR6_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR7_LOW_1
        IC_PCR7_LOW_1 = 0x482e8
        IC_PCR7_LOW_1_IC_PCR7_LOW = 0xffffffff
        IC_PCR7_LOW_1_IC_PCR7_LOW_OFFSET = 0
        IC_PCR7_LOW_1_IC_PCR7_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR7_HIGH_1
        IC_PCR7_HIGH_1 = 0x482ec
        IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_FREQ = 0xffff
        IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0
        IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0
        IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000
        IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16
        IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0
 
        #class MW_IC : #Dds
        # Definitions for Dds_Dds::IC_CFR1_2
        IC_CFR1_2 = 0x50280
        IC_CFR1_2_IC_CFR1 = 0xffffffff
        IC_CFR1_2_IC_CFR1_OFFSET = 0
        IC_CFR1_2_IC_CFR1_RESET = 0x0
        # Definitions for Dds_Dds::IC_CFR2_LOW_2
        IC_CFR2_LOW_2 = 0x50288
        IC_CFR2_LOW_2_IC_CFR2_LOW_CHARGE_PUMP = 0x38
        IC_CFR2_LOW_2_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3
        IC_CFR2_LOW_2_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000
        IC_CFR2_LOW_2_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12
        IC_CFR2_LOW_2_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000
        IC_CFR2_LOW_2_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16
        IC_CFR2_LOW_2_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000
        IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24
        IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000
        IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25
        IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29
        IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0
        # Definitions for Dds_Dds::IC_CFR2_HIGH_2
        IC_CFR2_HIGH_2 = 0x5028c
        IC_CFR2_HIGH_2_IC_CFR2_HIGH = 0xffffffff
        IC_CFR2_HIGH_2_IC_CFR2_HIGH_OFFSET = 0
        IC_CFR2_HIGH_2_IC_CFR2_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_RDFTW_2
        IC_RDFTW_2 = 0x50290
        IC_RDFTW_2_IC_RDFTW = 0xffffffff
        IC_RDFTW_2_IC_RDFTW_OFFSET = 0
        IC_RDFTW_2_IC_RDFTW_RESET = 0x0
        # Definitions for Dds_Dds::IC_FDFTW_2
        IC_FDFTW_2 = 0x50298
        IC_FDFTW_2_IC_FDFTW = 0xffffffff
        IC_FDFTW_2_IC_FDFTW_OFFSET = 0
        IC_FDFTW_2_IC_FDFTW_RESET = 0x0
        # Definitions for Dds_Dds::IC_RSRR_2
        IC_RSRR_2 = 0x502a0
        IC_RSRR_2_IC_RSRR = 0xffffffff
        IC_RSRR_2_IC_RSRR_OFFSET = 0
        IC_RSRR_2_IC_RSRR_RESET = 0x0
        # Definitions for Dds_Dds::IC_FSRR_2
        IC_FSRR_2 = 0x502a8
        IC_FSRR_2_IC_FSRR = 0xffffffff
        IC_FSRR_2_IC_FSRR_OFFSET = 0
        IC_FSRR_2_IC_FSRR_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR0_LOW_2
        IC_PCR0_LOW_2 = 0x502b0
        IC_PCR0_LOW_2_IC_PCR0_LOW = 0xffffffff
        IC_PCR0_LOW_2_IC_PCR0_LOW_OFFSET = 0
        IC_PCR0_LOW_2_IC_PCR0_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR0_HIGH_2
        IC_PCR0_HIGH_2 = 0x502b4
        IC_PCR0_HIGH_2_IC_PCR0_HIGH = 0x1ffff
        IC_PCR0_HIGH_2_IC_PCR0_HIGH_OFFSET = 0
        IC_PCR0_HIGH_2_IC_PCR0_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR1_LOW_2
        IC_PCR1_LOW_2 = 0x502b8
        IC_PCR1_LOW_2_IC_PCR1_LOW = 0xffffffff
        IC_PCR1_LOW_2_IC_PCR1_LOW_OFFSET = 0
        IC_PCR1_LOW_2_IC_PCR1_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR1_HIGH_2
        IC_PCR1_HIGH_2 = 0x502bc
        IC_PCR1_HIGH_2_IC_PCR1_HIGH = 0x1ffff
        IC_PCR1_HIGH_2_IC_PCR1_HIGH_OFFSET = 0
        IC_PCR1_HIGH_2_IC_PCR1_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR2_LOW_2
        IC_PCR2_LOW_2 = 0x502c0
        IC_PCR2_LOW_2_IC_PCR2_LOW = 0xffffffff
        IC_PCR2_LOW_2_IC_PCR2_LOW_OFFSET = 0
        IC_PCR2_LOW_2_IC_PCR2_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR2_HIGH_2
        IC_PCR2_HIGH_2 = 0x502c4
        IC_PCR2_HIGH_2_IC_PCR2_HIGH = 0x1ffff
        IC_PCR2_HIGH_2_IC_PCR2_HIGH_OFFSET = 0
        IC_PCR2_HIGH_2_IC_PCR2_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR3_LOW_2
        IC_PCR3_LOW_2 = 0x502c8
        IC_PCR3_LOW_2_IC_PCR3_LOW = 0xffffffff
        IC_PCR3_LOW_2_IC_PCR3_LOW_OFFSET = 0
        IC_PCR3_LOW_2_IC_PCR3_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR3_HIGH_2
        IC_PCR3_HIGH_2 = 0x502cc
        IC_PCR3_HIGH_2_IC_PCR3_HIGH = 0x1ffff
        IC_PCR3_HIGH_2_IC_PCR3_HIGH_OFFSET = 0
        IC_PCR3_HIGH_2_IC_PCR3_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR4_LOW_2
        IC_PCR4_LOW_2 = 0x502d0
        IC_PCR4_LOW_2_IC_PCR4_LOW = 0xffffffff
        IC_PCR4_LOW_2_IC_PCR4_LOW_OFFSET = 0
        IC_PCR4_LOW_2_IC_PCR4_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR4_HIGH_2
        IC_PCR4_HIGH_2 = 0x502d4
        IC_PCR4_HIGH_2_IC_PCR4_HIGH = 0x1ffff
        IC_PCR4_HIGH_2_IC_PCR4_HIGH_OFFSET = 0
        IC_PCR4_HIGH_2_IC_PCR4_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR5_LOW_2
        IC_PCR5_LOW_2 = 0x502d8
        IC_PCR5_LOW_2_IC_PCR5_LOW = 0xffffffff
        IC_PCR5_LOW_2_IC_PCR5_LOW_OFFSET = 0
        IC_PCR5_LOW_2_IC_PCR5_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR5_HIGH_2
        IC_PCR5_HIGH_2 = 0x502dc
        IC_PCR5_HIGH_2_IC_PCR5_HIGH = 0x1ffff
        IC_PCR5_HIGH_2_IC_PCR5_HIGH_OFFSET = 0
        IC_PCR5_HIGH_2_IC_PCR5_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR6_LOW_2
        IC_PCR6_LOW_2 = 0x502e0
        IC_PCR6_LOW_2_IC_PCR6_LOW = 0xffffffff
        IC_PCR6_LOW_2_IC_PCR6_LOW_OFFSET = 0
        IC_PCR6_LOW_2_IC_PCR6_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR6_HIGH_2
        IC_PCR6_HIGH_2 = 0x502e4
        IC_PCR6_HIGH_2_IC_PCR6_HIGH = 0x1ffff
        IC_PCR6_HIGH_2_IC_PCR6_HIGH_OFFSET = 0
        IC_PCR6_HIGH_2_IC_PCR6_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR7_LOW_2
        IC_PCR7_LOW_2 = 0x502e8
        IC_PCR7_LOW_2_IC_PCR7_LOW = 0xffffffff
        IC_PCR7_LOW_2_IC_PCR7_LOW_OFFSET = 0
        IC_PCR7_LOW_2_IC_PCR7_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR7_HIGH_2
        IC_PCR7_HIGH_2 = 0x502ec
        IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_FREQ = 0xffff
        IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0
        IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0
        IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000
        IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16
        IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0
 
        #class MW_IC : #Dds
        # Definitions for Dds_Dds::IC_CFR1_3
        IC_CFR1_3 = 0x58280
        IC_CFR1_3_IC_CFR1 = 0xffffffff
        IC_CFR1_3_IC_CFR1_OFFSET = 0
        IC_CFR1_3_IC_CFR1_RESET = 0x0
        # Definitions for Dds_Dds::IC_CFR2_LOW_3
        IC_CFR2_LOW_3 = 0x58288
        IC_CFR2_LOW_3_IC_CFR2_LOW_CHARGE_PUMP = 0x38
        IC_CFR2_LOW_3_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3
        IC_CFR2_LOW_3_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000
        IC_CFR2_LOW_3_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12
        IC_CFR2_LOW_3_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000
        IC_CFR2_LOW_3_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16
        IC_CFR2_LOW_3_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000
        IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24
        IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000
        IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25
        IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29
        IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0
        # Definitions for Dds_Dds::IC_CFR2_HIGH_3
        IC_CFR2_HIGH_3 = 0x5828c
        IC_CFR2_HIGH_3_IC_CFR2_HIGH = 0xffffffff
        IC_CFR2_HIGH_3_IC_CFR2_HIGH_OFFSET = 0
        IC_CFR2_HIGH_3_IC_CFR2_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_RDFTW_3
        IC_RDFTW_3 = 0x58290
        IC_RDFTW_3_IC_RDFTW = 0xffffffff
        IC_RDFTW_3_IC_RDFTW_OFFSET = 0
        IC_RDFTW_3_IC_RDFTW_RESET = 0x0
        # Definitions for Dds_Dds::IC_FDFTW_3
        IC_FDFTW_3 = 0x58298
        IC_FDFTW_3_IC_FDFTW = 0xffffffff
        IC_FDFTW_3_IC_FDFTW_OFFSET = 0
        IC_FDFTW_3_IC_FDFTW_RESET = 0x0
        # Definitions for Dds_Dds::IC_RSRR_3
        IC_RSRR_3 = 0x582a0
        IC_RSRR_3_IC_RSRR = 0xffffffff
        IC_RSRR_3_IC_RSRR_OFFSET = 0
        IC_RSRR_3_IC_RSRR_RESET = 0x0
        # Definitions for Dds_Dds::IC_FSRR_3
        IC_FSRR_3 = 0x582a8
        IC_FSRR_3_IC_FSRR = 0xffffffff
        IC_FSRR_3_IC_FSRR_OFFSET = 0
        IC_FSRR_3_IC_FSRR_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR0_LOW_3
        IC_PCR0_LOW_3 = 0x582b0
        IC_PCR0_LOW_3_IC_PCR0_LOW = 0xffffffff
        IC_PCR0_LOW_3_IC_PCR0_LOW_OFFSET = 0
        IC_PCR0_LOW_3_IC_PCR0_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR0_HIGH_3
        IC_PCR0_HIGH_3 = 0x582b4
        IC_PCR0_HIGH_3_IC_PCR0_HIGH = 0x1ffff
        IC_PCR0_HIGH_3_IC_PCR0_HIGH_OFFSET = 0
        IC_PCR0_HIGH_3_IC_PCR0_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR1_LOW_3
        IC_PCR1_LOW_3 = 0x582b8
        IC_PCR1_LOW_3_IC_PCR1_LOW = 0xffffffff
        IC_PCR1_LOW_3_IC_PCR1_LOW_OFFSET = 0
        IC_PCR1_LOW_3_IC_PCR1_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR1_HIGH_3
        IC_PCR1_HIGH_3 = 0x582bc
        IC_PCR1_HIGH_3_IC_PCR1_HIGH = 0x1ffff
        IC_PCR1_HIGH_3_IC_PCR1_HIGH_OFFSET = 0
        IC_PCR1_HIGH_3_IC_PCR1_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR2_LOW_3
        IC_PCR2_LOW_3 = 0x582c0
        IC_PCR2_LOW_3_IC_PCR2_LOW = 0xffffffff
        IC_PCR2_LOW_3_IC_PCR2_LOW_OFFSET = 0
        IC_PCR2_LOW_3_IC_PCR2_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR2_HIGH_3
        IC_PCR2_HIGH_3 = 0x582c4
        IC_PCR2_HIGH_3_IC_PCR2_HIGH = 0x1ffff
        IC_PCR2_HIGH_3_IC_PCR2_HIGH_OFFSET = 0
        IC_PCR2_HIGH_3_IC_PCR2_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR3_LOW_3
        IC_PCR3_LOW_3 = 0x582c8
        IC_PCR3_LOW_3_IC_PCR3_LOW = 0xffffffff
        IC_PCR3_LOW_3_IC_PCR3_LOW_OFFSET = 0
        IC_PCR3_LOW_3_IC_PCR3_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR3_HIGH_3
        IC_PCR3_HIGH_3 = 0x582cc
        IC_PCR3_HIGH_3_IC_PCR3_HIGH = 0x1ffff
        IC_PCR3_HIGH_3_IC_PCR3_HIGH_OFFSET = 0
        IC_PCR3_HIGH_3_IC_PCR3_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR4_LOW_3
        IC_PCR4_LOW_3 = 0x582d0
        IC_PCR4_LOW_3_IC_PCR4_LOW = 0xffffffff
        IC_PCR4_LOW_3_IC_PCR4_LOW_OFFSET = 0
        IC_PCR4_LOW_3_IC_PCR4_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR4_HIGH_3
        IC_PCR4_HIGH_3 = 0x582d4
        IC_PCR4_HIGH_3_IC_PCR4_HIGH = 0x1ffff
        IC_PCR4_HIGH_3_IC_PCR4_HIGH_OFFSET = 0
        IC_PCR4_HIGH_3_IC_PCR4_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR5_LOW_3
        IC_PCR5_LOW_3 = 0x582d8
        IC_PCR5_LOW_3_IC_PCR5_LOW = 0xffffffff
        IC_PCR5_LOW_3_IC_PCR5_LOW_OFFSET = 0
        IC_PCR5_LOW_3_IC_PCR5_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR5_HIGH_3
        IC_PCR5_HIGH_3 = 0x582dc
        IC_PCR5_HIGH_3_IC_PCR5_HIGH = 0x1ffff
        IC_PCR5_HIGH_3_IC_PCR5_HIGH_OFFSET = 0
        IC_PCR5_HIGH_3_IC_PCR5_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR6_LOW_3
        IC_PCR6_LOW_3 = 0x582e0
        IC_PCR6_LOW_3_IC_PCR6_LOW = 0xffffffff
        IC_PCR6_LOW_3_IC_PCR6_LOW_OFFSET = 0
        IC_PCR6_LOW_3_IC_PCR6_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR6_HIGH_3
        IC_PCR6_HIGH_3 = 0x582e4
        IC_PCR6_HIGH_3_IC_PCR6_HIGH = 0x1ffff
        IC_PCR6_HIGH_3_IC_PCR6_HIGH_OFFSET = 0
        IC_PCR6_HIGH_3_IC_PCR6_HIGH_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR7_LOW_3
        IC_PCR7_LOW_3 = 0x582e8
        IC_PCR7_LOW_3_IC_PCR7_LOW = 0xffffffff
        IC_PCR7_LOW_3_IC_PCR7_LOW_OFFSET = 0
        IC_PCR7_LOW_3_IC_PCR7_LOW_RESET = 0x0
        # Definitions for Dds_Dds::IC_PCR7_HIGH_3
        IC_PCR7_HIGH_3 = 0x582ec
        IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_FREQ = 0xffff
        IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0
        IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0
        IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000
        IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16
        IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0
 
        #class MW_IC : #Memory
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W
        IC_ADC_MEM_ADDR_BUS_W = 0x40500
        IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff
        IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0
        IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R
        IC_ADC_MEM_ADDR_BUS_R = 0x40504
        IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff
        IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0
        IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_DATA_W
        IC_ADC_MEM_DATA_W = 0x40508
        IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W = 0xffffffff
        IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W_OFFSET = 0
        IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W
        IC_ADC_MEM_SYNC_W = 0x4050c
        IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W = 0xf
        IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W_OFFSET = 0
        IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_DATA_R
        IC_ADC_MEM_DATA_R = 0x40510
        IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R = 0xffffffff
        IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R_OFFSET = 0
        IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R
        IC_ADC_MEM_SYNC_R = 0x40514
        IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R = 0xf
        IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R_OFFSET = 0
        IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT
        IC_ADC_MEM_ADDR_BLOCK_COUNT = 0x40518
        IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff
        IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0
        IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR
        IC_ADC_MEM_BLOCK_XFER_CSR = 0x4051c
        IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7
        IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0
        IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W
        IC_DAC_MEM_ADDR_BUS_W = 0x40700
        IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff
        IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0
        IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R
        IC_DAC_MEM_ADDR_BUS_R = 0x40704
        IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff
        IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0
        IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_DATA_W
        IC_DAC_MEM_DATA_W = 0x40708
        IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W = 0xffffffff
        IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W_OFFSET = 0
        IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W
        IC_DAC_MEM_SYNC_W = 0x4070c
        IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W = 0xf
        IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W_OFFSET = 0
        IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_DATA_R
        IC_DAC_MEM_DATA_R = 0x40710
        IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R = 0xffffffff
        IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R_OFFSET = 0
        IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R
        IC_DAC_MEM_SYNC_R = 0x40714
        IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R = 0xf
        IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R_OFFSET = 0
        IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT
        IC_DAC_MEM_ADDR_BLOCK_COUNT = 0x40718
        IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff
        IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0
        IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR
        IC_DAC_MEM_BLOCK_XFER_CSR = 0x4071c
        IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff
        IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0
        IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0
 
        #class MW_IC : #Memory
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_1
        IC_ADC_MEM_ADDR_BUS_W_1 = 0x48500
        IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff
        IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0
        IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_1
        IC_ADC_MEM_ADDR_BUS_R_1 = 0x48504
        IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff
        IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0
        IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_1
        IC_ADC_MEM_DATA_W_1 = 0x48508
        IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W = 0xffffffff
        IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W_OFFSET = 0
        IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_1
        IC_ADC_MEM_SYNC_W_1 = 0x4850c
        IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W = 0xf
        IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W_OFFSET = 0
        IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_1
        IC_ADC_MEM_DATA_R_1 = 0x48510
        IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R = 0xffffffff
        IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R_OFFSET = 0
        IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_1
        IC_ADC_MEM_SYNC_R_1 = 0x48514
        IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R = 0xf
        IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R_OFFSET = 0
        IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_1
        IC_ADC_MEM_ADDR_BLOCK_COUNT_1 = 0x48518
        IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff
        IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0
        IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_1
        IC_ADC_MEM_BLOCK_XFER_CSR_1 = 0x4851c
        IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7
        IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0
        IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_1
        IC_DAC_MEM_ADDR_BUS_W_1 = 0x48700
        IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff
        IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0
        IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_1
        IC_DAC_MEM_ADDR_BUS_R_1 = 0x48704
        IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff
        IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0
        IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_1
        IC_DAC_MEM_DATA_W_1 = 0x48708
        IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W = 0xffffffff
        IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W_OFFSET = 0
        IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_1
        IC_DAC_MEM_SYNC_W_1 = 0x4870c
        IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W = 0xf
        IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W_OFFSET = 0
        IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_1
        IC_DAC_MEM_DATA_R_1 = 0x48710
        IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R = 0xffffffff
        IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R_OFFSET = 0
        IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_1
        IC_DAC_MEM_SYNC_R_1 = 0x48714
        IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R = 0xf
        IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R_OFFSET = 0
        IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_1
        IC_DAC_MEM_ADDR_BLOCK_COUNT_1 = 0x48718
        IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff
        IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0
        IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_1
        IC_DAC_MEM_BLOCK_XFER_CSR_1 = 0x4871c
        IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff
        IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0
        IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0
 
        #class MW_IC : #Memory
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_2
        IC_ADC_MEM_ADDR_BUS_W_2 = 0x50500
        IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff
        IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0
        IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_2
        IC_ADC_MEM_ADDR_BUS_R_2 = 0x50504
        IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff
        IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0
        IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_2
        IC_ADC_MEM_DATA_W_2 = 0x50508
        IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W = 0xffffffff
        IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W_OFFSET = 0
        IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_2
        IC_ADC_MEM_SYNC_W_2 = 0x5050c
        IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W = 0xf
        IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W_OFFSET = 0
        IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_2
        IC_ADC_MEM_DATA_R_2 = 0x50510
        IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R = 0xffffffff
        IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R_OFFSET = 0
        IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_2
        IC_ADC_MEM_SYNC_R_2 = 0x50514
        IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R = 0xf
        IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R_OFFSET = 0
        IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_2
        IC_ADC_MEM_ADDR_BLOCK_COUNT_2 = 0x50518
        IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff
        IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0
        IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_2
        IC_ADC_MEM_BLOCK_XFER_CSR_2 = 0x5051c
        IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7
        IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0
        IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_2
        IC_DAC_MEM_ADDR_BUS_W_2 = 0x50700
        IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff
        IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0
        IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_2
        IC_DAC_MEM_ADDR_BUS_R_2 = 0x50704
        IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff
        IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0
        IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_2
        IC_DAC_MEM_DATA_W_2 = 0x50708
        IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W = 0xffffffff
        IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W_OFFSET = 0
        IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_2
        IC_DAC_MEM_SYNC_W_2 = 0x5070c
        IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W = 0xf
        IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W_OFFSET = 0
        IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_2
        IC_DAC_MEM_DATA_R_2 = 0x50710
        IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R = 0xffffffff
        IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R_OFFSET = 0
        IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_2
        IC_DAC_MEM_SYNC_R_2 = 0x50714
        IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R = 0xf
        IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R_OFFSET = 0
        IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_2
        IC_DAC_MEM_ADDR_BLOCK_COUNT_2 = 0x50718
        IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff
        IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0
        IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_2
        IC_DAC_MEM_BLOCK_XFER_CSR_2 = 0x5071c
        IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff
        IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0
        IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0
 
        #class MW_IC : #Memory
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_3
        IC_ADC_MEM_ADDR_BUS_W_3 = 0x58500
        IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff
        IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0
        IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_3
        IC_ADC_MEM_ADDR_BUS_R_3 = 0x58504
        IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff
        IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0
        IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_3
        IC_ADC_MEM_DATA_W_3 = 0x58508
        IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W = 0xffffffff
        IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W_OFFSET = 0
        IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_3
        IC_ADC_MEM_SYNC_W_3 = 0x5850c
        IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W = 0xf
        IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W_OFFSET = 0
        IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_3
        IC_ADC_MEM_DATA_R_3 = 0x58510
        IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R = 0xffffffff
        IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R_OFFSET = 0
        IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_3
        IC_ADC_MEM_SYNC_R_3 = 0x58514
        IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R = 0xf
        IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R_OFFSET = 0
        IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_3
        IC_ADC_MEM_ADDR_BLOCK_COUNT_3 = 0x58518
        IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff
        IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0
        IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0
        # Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_3
        IC_ADC_MEM_BLOCK_XFER_CSR_3 = 0x5851c
        IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7
        IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0
        IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_3
        IC_DAC_MEM_ADDR_BUS_W_3 = 0x58700
        IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff
        IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0
        IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_3
        IC_DAC_MEM_ADDR_BUS_R_3 = 0x58704
        IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff
        IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0
        IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_3
        IC_DAC_MEM_DATA_W_3 = 0x58708
        IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W = 0xffffffff
        IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W_OFFSET = 0
        IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_3
        IC_DAC_MEM_SYNC_W_3 = 0x5870c
        IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W = 0xf
        IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W_OFFSET = 0
        IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_3
        IC_DAC_MEM_DATA_R_3 = 0x58710
        IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R = 0xffffffff
        IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R_OFFSET = 0
        IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_3
        IC_DAC_MEM_SYNC_R_3 = 0x58714
        IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R = 0xf
        IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R_OFFSET = 0
        IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_3
        IC_DAC_MEM_ADDR_BLOCK_COUNT_3 = 0x58718
        IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff
        IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0
        IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0
        # Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_3
        IC_DAC_MEM_BLOCK_XFER_CSR_3 = 0x5871c
        IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff
        IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0
        IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0
 
        #class MW_IC : #Mux
        # Definitions for Mux_Mux::IC_IO_MUX_RELAYS1
        IC_IO_MUX_RELAYS1 = 0x40200
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH = 0x1
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH = 0x100
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15
        IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0
        # Definitions for Mux_Mux::IC_IO_MUX_RELAYS2
        IC_IO_MUX_RELAYS2 = 0x40204
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15
        IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0
 
        #class MW_IC : #Mux
        # Definitions for Mux_Mux::IC_IO_MUX_RELAYS1_1
        IC_IO_MUX_RELAYS1_1 = 0x48200
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_ADC_CH = 0x1
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH = 0x100
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15
        IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0
        # Definitions for Mux_Mux::IC_IO_MUX_RELAYS2_1
        IC_IO_MUX_RELAYS2_1 = 0x48204
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15
        IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0
 
        #class MW_IC : #Mux
        # Definitions for Mux_Mux::IC_IO_MUX_RELAYS1_2
        IC_IO_MUX_RELAYS1_2 = 0x50200
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_ADC_CH = 0x1
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH = 0x100
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15
        IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0
        # Definitions for Mux_Mux::IC_IO_MUX_RELAYS2_2
        IC_IO_MUX_RELAYS2_2 = 0x50204
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15
        IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0
 
        #class MW_IC : #Mux
        # Definitions for Mux_Mux::IC_IO_MUX_RELAYS1_3
        IC_IO_MUX_RELAYS1_3 = 0x58200
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_ADC_CH = 0x1
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH = 0x100
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15
        IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0
        # Definitions for Mux_Mux::IC_IO_MUX_RELAYS2_3
        IC_IO_MUX_RELAYS2_3 = 0x58204
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15
        IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0
 
        #class MW_IC : #Pmu
        # Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE
        IC_DAC_PMU_VFORCE = 0x40100
        IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE = 0xffff
        IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE_OFFSET = 0
        IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE
        IC_DAC_PMU_IFORCE = 0x40104
        IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE = 0xffff
        IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE_OFFSET = 0
        IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P
        IC_DAC_PMU_CLAMP_P = 0x40108
        IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P = 0xffff
        IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P_OFFSET = 0
        IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N
        IC_DAC_PMU_CLAMP_N = 0x4010c
        IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N = 0xffff
        IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N_OFFSET = 0
        IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE
        IC_ADC_PMU_VFORCE = 0x40110
        IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE = 0xffff
        IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE_OFFSET = 0
        IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE
        IC_ADC_PMU_IFORCE = 0x40114
        IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE = 0xffff
        IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE_OFFSET = 0
        IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P
        IC_ADC_PMU_CLAMP_P = 0x40118
        IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P = 0xffff
        IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P_OFFSET = 0
        IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N
        IC_ADC_PMU_CLAMP_N = 0x4011c
        IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N = 0xffff
        IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N_OFFSET = 0
        IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL
        IC_DAC_PMU_CTRL = 0x40120
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA = 0xf
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA_OFFSET = 0
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA_RESET = 0x0
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE = 0x70
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE = 0x380
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE_OFFSET = 7
        IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL
        IC_ADC_PMU_CTRL = 0x40124
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA = 0xf
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA_OFFSET = 0
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA_RESET = 0x0
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE = 0x70
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE = 0x380
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE_OFFSET = 7
        IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RD
        IC_PMU_DBG_RD = 0x40128
        IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT = 0xffffffff
        IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT_OFFSET = 0
        IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_DAT
        IC_PMU_DBG_DAT = 0x4012c
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT = 0xffffff
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET = 0
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_RESET = 0x0
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV = 0x40000000
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV_OFFSET = 30
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV_RESET = 0x0
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE = 0x80000000
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31
        IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ
        IC_PMU_DBG_WRREQ = 0x40130
        IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL = 0xffffffff
        IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0
        IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V
        IC_PMU_DBG_GO_CLMP_V = 0x40134
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH
        IC_PMU_DBG_GO_CLMP_IOTH = 0x40138
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V
        IC_PMU_DBG_GO_FRC_V = 0x4013c
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_DATA
        IC_DAC_PMU_DATA = 0x40140
        IC_DAC_PMU_DATA_IC_DAC_PMU_DATA = 0xffffffff
        IC_DAC_PMU_DATA_IC_DAC_PMU_DATA_OFFSET = 0
        IC_DAC_PMU_DATA_IC_DAC_PMU_DATA_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA
        IC_PMU_DBG_GO_FRC_I2UA = 0x40144
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT
        IC_DAC_PMU_SAMPLE_COUNT = 0x40148
        IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT = 0xffff
        IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS
        IC_DAC_PMU_STATUS = 0x4014c
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY = 0x1
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW = 0x4
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2
        IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ
        IC_DAC_PMU_SAMPLE_FREQ = 0x40150
        IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff
        IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0
        IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0x40154
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH
        IC_PMU_DBG_GO_FRC_IOTH = 0x40158
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC
        IC_PMU_DBG_OFFSET_DAC = 0x4015c
        IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff
        IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0
        IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_CSR
        IC_PMU_DBG_CSR = 0x40160
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC = 0x1
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR = 0x2
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST = 0x4
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST_OFFSET = 2
        IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST_RESET = 0x0
        IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC = 0x8
        IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC_OFFSET = 3
        IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC_RESET = 0x0
        IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR = 0x10
        IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4
        IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0
        IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE = 0x20
        IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE_OFFSET = 5
        IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_SCR
        IC_PMU_DBG_SCR = 0x40164
        IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT = 0x3fffff
        IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT_OFFSET = 0
        IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR
        IC_PMU_DBG_PMUCNTR = 0x40168
        IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff
        IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0
        IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM
        IC_PMU_DBG_RAWGAIN_VM = 0x4016c
        IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA
        IC_PMU_DBG_RAWGAIN_I2UA = 0x40170
        IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA
        IC_PMU_DBG_RAWGAIN_I20UA = 0x40174
        IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA
        IC_PMU_DBG_RAWGAIN_I200UA = 0x40178
        IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA
        IC_PMU_DBG_RAWGAIN_I2MA = 0x4017c
        IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_DATA
        IC_ADC_PMU_DATA = 0x40180
        IC_ADC_PMU_DATA_IC_ADC_PMU_DATA = 0xffffffff
        IC_ADC_PMU_DATA_IC_ADC_PMU_DATA_OFFSET = 0
        IC_ADC_PMU_DATA_IC_ADC_PMU_DATA_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA
        IC_PMU_DBG_RAWGAIN_I25MA = 0x40184
        IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT
        IC_ADC_PMU_SAMPLE_COUNT = 0x40188
        IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT = 0xffff
        IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS
        IC_ADC_PMU_STATUS = 0x4018c
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY = 0x1
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW = 0x4
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2
        IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ
        IC_ADC_PMU_SAMPLE_FREQ = 0x40190
        IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff
        IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0
        IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0x40194
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_MEAS_START
        IC_PMU_MEAS_START = 0x401b0
        IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC = 0x1
        IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC_OFFSET = 0
        IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC_RESET = 0x0
        IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC = 0x2
        IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC_OFFSET = 1
        IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY
        IC_DAC_PMU_START_DLY = 0x401ac
        IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY = 0x1ff
        IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0
        IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY
        IC_ADC_PMU_START_DLY = 0x401b4
        IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY = 0x1ff
        IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0
        IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0
 
        #class MW_IC : #Pmu
        # Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE_1
        IC_DAC_PMU_VFORCE_1 = 0x48100
        IC_DAC_PMU_VFORCE_1_IC_DAC_PMU_VFORCE = 0xffff
        IC_DAC_PMU_VFORCE_1_IC_DAC_PMU_VFORCE_OFFSET = 0
        IC_DAC_PMU_VFORCE_1_IC_DAC_PMU_VFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE_1
        IC_DAC_PMU_IFORCE_1 = 0x48104
        IC_DAC_PMU_IFORCE_1_IC_DAC_PMU_IFORCE = 0xffff
        IC_DAC_PMU_IFORCE_1_IC_DAC_PMU_IFORCE_OFFSET = 0
        IC_DAC_PMU_IFORCE_1_IC_DAC_PMU_IFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P_1
        IC_DAC_PMU_CLAMP_P_1 = 0x48108
        IC_DAC_PMU_CLAMP_P_1_IC_DAC_PMU_CLAMP_P = 0xffff
        IC_DAC_PMU_CLAMP_P_1_IC_DAC_PMU_CLAMP_P_OFFSET = 0
        IC_DAC_PMU_CLAMP_P_1_IC_DAC_PMU_CLAMP_P_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N_1
        IC_DAC_PMU_CLAMP_N_1 = 0x4810c
        IC_DAC_PMU_CLAMP_N_1_IC_DAC_PMU_CLAMP_N = 0xffff
        IC_DAC_PMU_CLAMP_N_1_IC_DAC_PMU_CLAMP_N_OFFSET = 0
        IC_DAC_PMU_CLAMP_N_1_IC_DAC_PMU_CLAMP_N_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE_1
        IC_ADC_PMU_VFORCE_1 = 0x48110
        IC_ADC_PMU_VFORCE_1_IC_ADC_PMU_VFORCE = 0xffff
        IC_ADC_PMU_VFORCE_1_IC_ADC_PMU_VFORCE_OFFSET = 0
        IC_ADC_PMU_VFORCE_1_IC_ADC_PMU_VFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE_1
        IC_ADC_PMU_IFORCE_1 = 0x48114
        IC_ADC_PMU_IFORCE_1_IC_ADC_PMU_IFORCE = 0xffff
        IC_ADC_PMU_IFORCE_1_IC_ADC_PMU_IFORCE_OFFSET = 0
        IC_ADC_PMU_IFORCE_1_IC_ADC_PMU_IFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P_1
        IC_ADC_PMU_CLAMP_P_1 = 0x48118
        IC_ADC_PMU_CLAMP_P_1_IC_ADC_PMU_CLAMP_P = 0xffff
        IC_ADC_PMU_CLAMP_P_1_IC_ADC_PMU_CLAMP_P_OFFSET = 0
        IC_ADC_PMU_CLAMP_P_1_IC_ADC_PMU_CLAMP_P_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N_1
        IC_ADC_PMU_CLAMP_N_1 = 0x4811c
        IC_ADC_PMU_CLAMP_N_1_IC_ADC_PMU_CLAMP_N = 0xffff
        IC_ADC_PMU_CLAMP_N_1_IC_ADC_PMU_CLAMP_N_OFFSET = 0
        IC_ADC_PMU_CLAMP_N_1_IC_ADC_PMU_CLAMP_N_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL_1
        IC_DAC_PMU_CTRL_1 = 0x48120
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_ENA = 0xf
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_ENA_OFFSET = 0
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_ENA_RESET = 0x0
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_RANGE = 0x70
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_MODE = 0x380
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_MODE_OFFSET = 7
        IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_MODE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL_1
        IC_ADC_PMU_CTRL_1 = 0x48124
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_ENA = 0xf
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_ENA_OFFSET = 0
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_ENA_RESET = 0x0
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_RANGE = 0x70
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_MODE = 0x380
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_MODE_OFFSET = 7
        IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_MODE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RD_1
        IC_PMU_DBG_RD_1 = 0x48128
        IC_PMU_DBG_RD_1_IC_PMU_DBG_RD_DAT = 0xffffffff
        IC_PMU_DBG_RD_1_IC_PMU_DBG_RD_DAT_OFFSET = 0
        IC_PMU_DBG_RD_1_IC_PMU_DBG_RD_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_DAT_1
        IC_PMU_DBG_DAT_1 = 0x4812c
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAT = 0xffffff
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAT_OFFSET = 0
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAT_RESET = 0x0
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAV = 0x40000000
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAV_OFFSET = 30
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAV_RESET = 0x0
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_ACTIVE = 0x80000000
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31
        IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ_1
        IC_PMU_DBG_WRREQ_1 = 0x48130
        IC_PMU_DBG_WRREQ_1_IC_PMU_DBG_WRREQ_VAL = 0xffffffff
        IC_PMU_DBG_WRREQ_1_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0
        IC_PMU_DBG_WRREQ_1_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V_1
        IC_PMU_DBG_GO_CLMP_V_1 = 0x48134
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH_1
        IC_PMU_DBG_GO_CLMP_IOTH_1 = 0x48138
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V_1
        IC_PMU_DBG_GO_FRC_V_1 = 0x4813c
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_DATA_1
        IC_DAC_PMU_DATA_1 = 0x48140
        IC_DAC_PMU_DATA_1_IC_DAC_PMU_DATA = 0xffffffff
        IC_DAC_PMU_DATA_1_IC_DAC_PMU_DATA_OFFSET = 0
        IC_DAC_PMU_DATA_1_IC_DAC_PMU_DATA_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA_1
        IC_PMU_DBG_GO_FRC_I2UA_1 = 0x48144
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT_1
        IC_DAC_PMU_SAMPLE_COUNT_1 = 0x48148
        IC_DAC_PMU_SAMPLE_COUNT_1_IC_DAC_PMU_SAMPLE_COUNT = 0xffff
        IC_DAC_PMU_SAMPLE_COUNT_1_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_PMU_SAMPLE_COUNT_1_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS_1
        IC_DAC_PMU_STATUS_1 = 0x4814c
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_BUSY = 0x1
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_OVERFLOW = 0x4
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2
        IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ_1
        IC_DAC_PMU_SAMPLE_FREQ_1 = 0x48150
        IC_DAC_PMU_SAMPLE_FREQ_1_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff
        IC_DAC_PMU_SAMPLE_FREQ_1_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0
        IC_DAC_PMU_SAMPLE_FREQ_1_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1 = 0x48154
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH_1
        IC_PMU_DBG_GO_FRC_IOTH_1 = 0x48158
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC_1
        IC_PMU_DBG_OFFSET_DAC_1 = 0x4815c
        IC_PMU_DBG_OFFSET_DAC_1_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff
        IC_PMU_DBG_OFFSET_DAC_1_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0
        IC_PMU_DBG_OFFSET_DAC_1_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_CSR_1
        IC_PMU_DBG_CSR_1 = 0x48160
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_MC = 0x1
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_SCR = 0x2
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_RST = 0x4
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_RST_OFFSET = 2
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_RST_RESET = 0x0
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_MC = 0x8
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_MC_OFFSET = 3
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_MC_RESET = 0x0
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_SCR = 0x10
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_ACTIVE = 0x20
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_ACTIVE_OFFSET = 5
        IC_PMU_DBG_CSR_1_IC_PMU_DBG_ACTIVE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_SCR_1
        IC_PMU_DBG_SCR_1 = 0x48164
        IC_PMU_DBG_SCR_1_IC_PMU_DBG_SCR_DAT = 0x3fffff
        IC_PMU_DBG_SCR_1_IC_PMU_DBG_SCR_DAT_OFFSET = 0
        IC_PMU_DBG_SCR_1_IC_PMU_DBG_SCR_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR_1
        IC_PMU_DBG_PMUCNTR_1 = 0x48168
        IC_PMU_DBG_PMUCNTR_1_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff
        IC_PMU_DBG_PMUCNTR_1_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0
        IC_PMU_DBG_PMUCNTR_1_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM_1
        IC_PMU_DBG_RAWGAIN_VM_1 = 0x4816c
        IC_PMU_DBG_RAWGAIN_VM_1_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_VM_1_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_VM_1_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA_1
        IC_PMU_DBG_RAWGAIN_I2UA_1 = 0x48170
        IC_PMU_DBG_RAWGAIN_I2UA_1_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I2UA_1_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I2UA_1_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA_1
        IC_PMU_DBG_RAWGAIN_I20UA_1 = 0x48174
        IC_PMU_DBG_RAWGAIN_I20UA_1_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I20UA_1_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I20UA_1_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA_1
        IC_PMU_DBG_RAWGAIN_I200UA_1 = 0x48178
        IC_PMU_DBG_RAWGAIN_I200UA_1_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I200UA_1_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I200UA_1_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA_1
        IC_PMU_DBG_RAWGAIN_I2MA_1 = 0x4817c
        IC_PMU_DBG_RAWGAIN_I2MA_1_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I2MA_1_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I2MA_1_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_DATA_1
        IC_ADC_PMU_DATA_1 = 0x48180
        IC_ADC_PMU_DATA_1_IC_ADC_PMU_DATA = 0xffffffff
        IC_ADC_PMU_DATA_1_IC_ADC_PMU_DATA_OFFSET = 0
        IC_ADC_PMU_DATA_1_IC_ADC_PMU_DATA_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA_1
        IC_PMU_DBG_RAWGAIN_I25MA_1 = 0x48184
        IC_PMU_DBG_RAWGAIN_I25MA_1_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I25MA_1_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I25MA_1_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT_1
        IC_ADC_PMU_SAMPLE_COUNT_1 = 0x48188
        IC_ADC_PMU_SAMPLE_COUNT_1_IC_ADC_PMU_SAMPLE_COUNT = 0xffff
        IC_ADC_PMU_SAMPLE_COUNT_1_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_PMU_SAMPLE_COUNT_1_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS_1
        IC_ADC_PMU_STATUS_1 = 0x4818c
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_BUSY = 0x1
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_OVERFLOW = 0x4
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2
        IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ_1
        IC_ADC_PMU_SAMPLE_FREQ_1 = 0x48190
        IC_ADC_PMU_SAMPLE_FREQ_1_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff
        IC_ADC_PMU_SAMPLE_FREQ_1_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0
        IC_ADC_PMU_SAMPLE_FREQ_1_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1 = 0x48194
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_MEAS_START_1
        IC_PMU_MEAS_START_1 = 0x481b0
        IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_DAC = 0x1
        IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_DAC_OFFSET = 0
        IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_DAC_RESET = 0x0
        IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_ADC = 0x2
        IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_ADC_OFFSET = 1
        IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_ADC_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY_1
        IC_DAC_PMU_START_DLY_1 = 0x481ac
        IC_DAC_PMU_START_DLY_1_IC_DAC_PMU_START_DLY_DLY = 0x1ff
        IC_DAC_PMU_START_DLY_1_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0
        IC_DAC_PMU_START_DLY_1_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY_1
        IC_ADC_PMU_START_DLY_1 = 0x481b4
        IC_ADC_PMU_START_DLY_1_IC_ADC_PMU_START_DLY_DLY = 0x1ff
        IC_ADC_PMU_START_DLY_1_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0
        IC_ADC_PMU_START_DLY_1_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0
 
        #class MW_IC : #Pmu
        # Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE_2
        IC_DAC_PMU_VFORCE_2 = 0x50100
        IC_DAC_PMU_VFORCE_2_IC_DAC_PMU_VFORCE = 0xffff
        IC_DAC_PMU_VFORCE_2_IC_DAC_PMU_VFORCE_OFFSET = 0
        IC_DAC_PMU_VFORCE_2_IC_DAC_PMU_VFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE_2
        IC_DAC_PMU_IFORCE_2 = 0x50104
        IC_DAC_PMU_IFORCE_2_IC_DAC_PMU_IFORCE = 0xffff
        IC_DAC_PMU_IFORCE_2_IC_DAC_PMU_IFORCE_OFFSET = 0
        IC_DAC_PMU_IFORCE_2_IC_DAC_PMU_IFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P_2
        IC_DAC_PMU_CLAMP_P_2 = 0x50108
        IC_DAC_PMU_CLAMP_P_2_IC_DAC_PMU_CLAMP_P = 0xffff
        IC_DAC_PMU_CLAMP_P_2_IC_DAC_PMU_CLAMP_P_OFFSET = 0
        IC_DAC_PMU_CLAMP_P_2_IC_DAC_PMU_CLAMP_P_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N_2
        IC_DAC_PMU_CLAMP_N_2 = 0x5010c
        IC_DAC_PMU_CLAMP_N_2_IC_DAC_PMU_CLAMP_N = 0xffff
        IC_DAC_PMU_CLAMP_N_2_IC_DAC_PMU_CLAMP_N_OFFSET = 0
        IC_DAC_PMU_CLAMP_N_2_IC_DAC_PMU_CLAMP_N_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE_2
        IC_ADC_PMU_VFORCE_2 = 0x50110
        IC_ADC_PMU_VFORCE_2_IC_ADC_PMU_VFORCE = 0xffff
        IC_ADC_PMU_VFORCE_2_IC_ADC_PMU_VFORCE_OFFSET = 0
        IC_ADC_PMU_VFORCE_2_IC_ADC_PMU_VFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE_2
        IC_ADC_PMU_IFORCE_2 = 0x50114
        IC_ADC_PMU_IFORCE_2_IC_ADC_PMU_IFORCE = 0xffff
        IC_ADC_PMU_IFORCE_2_IC_ADC_PMU_IFORCE_OFFSET = 0
        IC_ADC_PMU_IFORCE_2_IC_ADC_PMU_IFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P_2
        IC_ADC_PMU_CLAMP_P_2 = 0x50118
        IC_ADC_PMU_CLAMP_P_2_IC_ADC_PMU_CLAMP_P = 0xffff
        IC_ADC_PMU_CLAMP_P_2_IC_ADC_PMU_CLAMP_P_OFFSET = 0
        IC_ADC_PMU_CLAMP_P_2_IC_ADC_PMU_CLAMP_P_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N_2
        IC_ADC_PMU_CLAMP_N_2 = 0x5011c
        IC_ADC_PMU_CLAMP_N_2_IC_ADC_PMU_CLAMP_N = 0xffff
        IC_ADC_PMU_CLAMP_N_2_IC_ADC_PMU_CLAMP_N_OFFSET = 0
        IC_ADC_PMU_CLAMP_N_2_IC_ADC_PMU_CLAMP_N_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL_2
        IC_DAC_PMU_CTRL_2 = 0x50120
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_ENA = 0xf
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_ENA_OFFSET = 0
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_ENA_RESET = 0x0
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_RANGE = 0x70
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_MODE = 0x380
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_MODE_OFFSET = 7
        IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_MODE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL_2
        IC_ADC_PMU_CTRL_2 = 0x50124
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_ENA = 0xf
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_ENA_OFFSET = 0
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_ENA_RESET = 0x0
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_RANGE = 0x70
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_MODE = 0x380
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_MODE_OFFSET = 7
        IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_MODE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RD_2
        IC_PMU_DBG_RD_2 = 0x50128
        IC_PMU_DBG_RD_2_IC_PMU_DBG_RD_DAT = 0xffffffff
        IC_PMU_DBG_RD_2_IC_PMU_DBG_RD_DAT_OFFSET = 0
        IC_PMU_DBG_RD_2_IC_PMU_DBG_RD_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_DAT_2
        IC_PMU_DBG_DAT_2 = 0x5012c
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAT = 0xffffff
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAT_OFFSET = 0
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAT_RESET = 0x0
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAV = 0x40000000
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAV_OFFSET = 30
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAV_RESET = 0x0
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_ACTIVE = 0x80000000
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31
        IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ_2
        IC_PMU_DBG_WRREQ_2 = 0x50130
        IC_PMU_DBG_WRREQ_2_IC_PMU_DBG_WRREQ_VAL = 0xffffffff
        IC_PMU_DBG_WRREQ_2_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0
        IC_PMU_DBG_WRREQ_2_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V_2
        IC_PMU_DBG_GO_CLMP_V_2 = 0x50134
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH_2
        IC_PMU_DBG_GO_CLMP_IOTH_2 = 0x50138
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V_2
        IC_PMU_DBG_GO_FRC_V_2 = 0x5013c
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_DATA_2
        IC_DAC_PMU_DATA_2 = 0x50140
        IC_DAC_PMU_DATA_2_IC_DAC_PMU_DATA = 0xffffffff
        IC_DAC_PMU_DATA_2_IC_DAC_PMU_DATA_OFFSET = 0
        IC_DAC_PMU_DATA_2_IC_DAC_PMU_DATA_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA_2
        IC_PMU_DBG_GO_FRC_I2UA_2 = 0x50144
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT_2
        IC_DAC_PMU_SAMPLE_COUNT_2 = 0x50148
        IC_DAC_PMU_SAMPLE_COUNT_2_IC_DAC_PMU_SAMPLE_COUNT = 0xffff
        IC_DAC_PMU_SAMPLE_COUNT_2_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_PMU_SAMPLE_COUNT_2_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS_2
        IC_DAC_PMU_STATUS_2 = 0x5014c
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_BUSY = 0x1
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_OVERFLOW = 0x4
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2
        IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ_2
        IC_DAC_PMU_SAMPLE_FREQ_2 = 0x50150
        IC_DAC_PMU_SAMPLE_FREQ_2_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff
        IC_DAC_PMU_SAMPLE_FREQ_2_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0
        IC_DAC_PMU_SAMPLE_FREQ_2_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2 = 0x50154
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH_2
        IC_PMU_DBG_GO_FRC_IOTH_2 = 0x50158
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC_2
        IC_PMU_DBG_OFFSET_DAC_2 = 0x5015c
        IC_PMU_DBG_OFFSET_DAC_2_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff
        IC_PMU_DBG_OFFSET_DAC_2_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0
        IC_PMU_DBG_OFFSET_DAC_2_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_CSR_2
        IC_PMU_DBG_CSR_2 = 0x50160
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_MC = 0x1
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_SCR = 0x2
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_RST = 0x4
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_RST_OFFSET = 2
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_RST_RESET = 0x0
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_MC = 0x8
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_MC_OFFSET = 3
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_MC_RESET = 0x0
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_SCR = 0x10
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_ACTIVE = 0x20
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_ACTIVE_OFFSET = 5
        IC_PMU_DBG_CSR_2_IC_PMU_DBG_ACTIVE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_SCR_2
        IC_PMU_DBG_SCR_2 = 0x50164
        IC_PMU_DBG_SCR_2_IC_PMU_DBG_SCR_DAT = 0x3fffff
        IC_PMU_DBG_SCR_2_IC_PMU_DBG_SCR_DAT_OFFSET = 0
        IC_PMU_DBG_SCR_2_IC_PMU_DBG_SCR_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR_2
        IC_PMU_DBG_PMUCNTR_2 = 0x50168
        IC_PMU_DBG_PMUCNTR_2_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff
        IC_PMU_DBG_PMUCNTR_2_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0
        IC_PMU_DBG_PMUCNTR_2_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM_2
        IC_PMU_DBG_RAWGAIN_VM_2 = 0x5016c
        IC_PMU_DBG_RAWGAIN_VM_2_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_VM_2_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_VM_2_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA_2
        IC_PMU_DBG_RAWGAIN_I2UA_2 = 0x50170
        IC_PMU_DBG_RAWGAIN_I2UA_2_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I2UA_2_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I2UA_2_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA_2
        IC_PMU_DBG_RAWGAIN_I20UA_2 = 0x50174
        IC_PMU_DBG_RAWGAIN_I20UA_2_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I20UA_2_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I20UA_2_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA_2
        IC_PMU_DBG_RAWGAIN_I200UA_2 = 0x50178
        IC_PMU_DBG_RAWGAIN_I200UA_2_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I200UA_2_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I200UA_2_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA_2
        IC_PMU_DBG_RAWGAIN_I2MA_2 = 0x5017c
        IC_PMU_DBG_RAWGAIN_I2MA_2_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I2MA_2_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I2MA_2_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_DATA_2
        IC_ADC_PMU_DATA_2 = 0x50180
        IC_ADC_PMU_DATA_2_IC_ADC_PMU_DATA = 0xffffffff
        IC_ADC_PMU_DATA_2_IC_ADC_PMU_DATA_OFFSET = 0
        IC_ADC_PMU_DATA_2_IC_ADC_PMU_DATA_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA_2
        IC_PMU_DBG_RAWGAIN_I25MA_2 = 0x50184
        IC_PMU_DBG_RAWGAIN_I25MA_2_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I25MA_2_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I25MA_2_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT_2
        IC_ADC_PMU_SAMPLE_COUNT_2 = 0x50188
        IC_ADC_PMU_SAMPLE_COUNT_2_IC_ADC_PMU_SAMPLE_COUNT = 0xffff
        IC_ADC_PMU_SAMPLE_COUNT_2_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_PMU_SAMPLE_COUNT_2_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS_2
        IC_ADC_PMU_STATUS_2 = 0x5018c
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_BUSY = 0x1
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_OVERFLOW = 0x4
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2
        IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ_2
        IC_ADC_PMU_SAMPLE_FREQ_2 = 0x50190
        IC_ADC_PMU_SAMPLE_FREQ_2_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff
        IC_ADC_PMU_SAMPLE_FREQ_2_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0
        IC_ADC_PMU_SAMPLE_FREQ_2_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2 = 0x50194
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_MEAS_START_2
        IC_PMU_MEAS_START_2 = 0x501b0
        IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_DAC = 0x1
        IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_DAC_OFFSET = 0
        IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_DAC_RESET = 0x0
        IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_ADC = 0x2
        IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_ADC_OFFSET = 1
        IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_ADC_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY_2
        IC_DAC_PMU_START_DLY_2 = 0x501ac
        IC_DAC_PMU_START_DLY_2_IC_DAC_PMU_START_DLY_DLY = 0x1ff
        IC_DAC_PMU_START_DLY_2_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0
        IC_DAC_PMU_START_DLY_2_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY_2
        IC_ADC_PMU_START_DLY_2 = 0x501b4
        IC_ADC_PMU_START_DLY_2_IC_ADC_PMU_START_DLY_DLY = 0x1ff
        IC_ADC_PMU_START_DLY_2_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0
        IC_ADC_PMU_START_DLY_2_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0
 
        #class MW_IC : #Pmu
        # Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE_3
        IC_DAC_PMU_VFORCE_3 = 0x58100
        IC_DAC_PMU_VFORCE_3_IC_DAC_PMU_VFORCE = 0xffff
        IC_DAC_PMU_VFORCE_3_IC_DAC_PMU_VFORCE_OFFSET = 0
        IC_DAC_PMU_VFORCE_3_IC_DAC_PMU_VFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE_3
        IC_DAC_PMU_IFORCE_3 = 0x58104
        IC_DAC_PMU_IFORCE_3_IC_DAC_PMU_IFORCE = 0xffff
        IC_DAC_PMU_IFORCE_3_IC_DAC_PMU_IFORCE_OFFSET = 0
        IC_DAC_PMU_IFORCE_3_IC_DAC_PMU_IFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P_3
        IC_DAC_PMU_CLAMP_P_3 = 0x58108
        IC_DAC_PMU_CLAMP_P_3_IC_DAC_PMU_CLAMP_P = 0xffff
        IC_DAC_PMU_CLAMP_P_3_IC_DAC_PMU_CLAMP_P_OFFSET = 0
        IC_DAC_PMU_CLAMP_P_3_IC_DAC_PMU_CLAMP_P_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N_3
        IC_DAC_PMU_CLAMP_N_3 = 0x5810c
        IC_DAC_PMU_CLAMP_N_3_IC_DAC_PMU_CLAMP_N = 0xffff
        IC_DAC_PMU_CLAMP_N_3_IC_DAC_PMU_CLAMP_N_OFFSET = 0
        IC_DAC_PMU_CLAMP_N_3_IC_DAC_PMU_CLAMP_N_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE_3
        IC_ADC_PMU_VFORCE_3 = 0x58110
        IC_ADC_PMU_VFORCE_3_IC_ADC_PMU_VFORCE = 0xffff
        IC_ADC_PMU_VFORCE_3_IC_ADC_PMU_VFORCE_OFFSET = 0
        IC_ADC_PMU_VFORCE_3_IC_ADC_PMU_VFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE_3
        IC_ADC_PMU_IFORCE_3 = 0x58114
        IC_ADC_PMU_IFORCE_3_IC_ADC_PMU_IFORCE = 0xffff
        IC_ADC_PMU_IFORCE_3_IC_ADC_PMU_IFORCE_OFFSET = 0
        IC_ADC_PMU_IFORCE_3_IC_ADC_PMU_IFORCE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P_3
        IC_ADC_PMU_CLAMP_P_3 = 0x58118
        IC_ADC_PMU_CLAMP_P_3_IC_ADC_PMU_CLAMP_P = 0xffff
        IC_ADC_PMU_CLAMP_P_3_IC_ADC_PMU_CLAMP_P_OFFSET = 0
        IC_ADC_PMU_CLAMP_P_3_IC_ADC_PMU_CLAMP_P_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N_3
        IC_ADC_PMU_CLAMP_N_3 = 0x5811c
        IC_ADC_PMU_CLAMP_N_3_IC_ADC_PMU_CLAMP_N = 0xffff
        IC_ADC_PMU_CLAMP_N_3_IC_ADC_PMU_CLAMP_N_OFFSET = 0
        IC_ADC_PMU_CLAMP_N_3_IC_ADC_PMU_CLAMP_N_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL_3
        IC_DAC_PMU_CTRL_3 = 0x58120
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_ENA = 0xf
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_ENA_OFFSET = 0
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_ENA_RESET = 0x0
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_RANGE = 0x70
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_MODE = 0x380
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_MODE_OFFSET = 7
        IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_MODE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL_3
        IC_ADC_PMU_CTRL_3 = 0x58124
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_ENA = 0xf
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_ENA_OFFSET = 0
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_ENA_RESET = 0x0
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_RANGE = 0x70
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_MODE = 0x380
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_MODE_OFFSET = 7
        IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_MODE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RD_3
        IC_PMU_DBG_RD_3 = 0x58128
        IC_PMU_DBG_RD_3_IC_PMU_DBG_RD_DAT = 0xffffffff
        IC_PMU_DBG_RD_3_IC_PMU_DBG_RD_DAT_OFFSET = 0
        IC_PMU_DBG_RD_3_IC_PMU_DBG_RD_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_DAT_3
        IC_PMU_DBG_DAT_3 = 0x5812c
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAT = 0xffffff
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAT_OFFSET = 0
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAT_RESET = 0x0
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAV = 0x40000000
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAV_OFFSET = 30
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAV_RESET = 0x0
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_ACTIVE = 0x80000000
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31
        IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ_3
        IC_PMU_DBG_WRREQ_3 = 0x58130
        IC_PMU_DBG_WRREQ_3_IC_PMU_DBG_WRREQ_VAL = 0xffffffff
        IC_PMU_DBG_WRREQ_3_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0
        IC_PMU_DBG_WRREQ_3_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V_3
        IC_PMU_DBG_GO_CLMP_V_3 = 0x58134
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH_3
        IC_PMU_DBG_GO_CLMP_IOTH_3 = 0x58138
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V_3
        IC_PMU_DBG_GO_FRC_V_3 = 0x5813c
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_DATA_3
        IC_DAC_PMU_DATA_3 = 0x58140
        IC_DAC_PMU_DATA_3_IC_DAC_PMU_DATA = 0xffffffff
        IC_DAC_PMU_DATA_3_IC_DAC_PMU_DATA_OFFSET = 0
        IC_DAC_PMU_DATA_3_IC_DAC_PMU_DATA_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA_3
        IC_PMU_DBG_GO_FRC_I2UA_3 = 0x58144
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT_3
        IC_DAC_PMU_SAMPLE_COUNT_3 = 0x58148
        IC_DAC_PMU_SAMPLE_COUNT_3_IC_DAC_PMU_SAMPLE_COUNT = 0xffff
        IC_DAC_PMU_SAMPLE_COUNT_3_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_PMU_SAMPLE_COUNT_3_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS_3
        IC_DAC_PMU_STATUS_3 = 0x5814c
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_BUSY = 0x1
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_OVERFLOW = 0x4
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2
        IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ_3
        IC_DAC_PMU_SAMPLE_FREQ_3 = 0x58150
        IC_DAC_PMU_SAMPLE_FREQ_3_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff
        IC_DAC_PMU_SAMPLE_FREQ_3_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0
        IC_DAC_PMU_SAMPLE_FREQ_3_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3 = 0x58154
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH_3
        IC_PMU_DBG_GO_FRC_IOTH_3 = 0x58158
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16
        IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC_3
        IC_PMU_DBG_OFFSET_DAC_3 = 0x5815c
        IC_PMU_DBG_OFFSET_DAC_3_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff
        IC_PMU_DBG_OFFSET_DAC_3_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0
        IC_PMU_DBG_OFFSET_DAC_3_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_CSR_3
        IC_PMU_DBG_CSR_3 = 0x58160
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_MC = 0x1
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_SCR = 0x2
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_RST = 0x4
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_RST_OFFSET = 2
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_RST_RESET = 0x0
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_MC = 0x8
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_MC_OFFSET = 3
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_MC_RESET = 0x0
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_SCR = 0x10
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_ACTIVE = 0x20
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_ACTIVE_OFFSET = 5
        IC_PMU_DBG_CSR_3_IC_PMU_DBG_ACTIVE_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_SCR_3
        IC_PMU_DBG_SCR_3 = 0x58164
        IC_PMU_DBG_SCR_3_IC_PMU_DBG_SCR_DAT = 0x3fffff
        IC_PMU_DBG_SCR_3_IC_PMU_DBG_SCR_DAT_OFFSET = 0
        IC_PMU_DBG_SCR_3_IC_PMU_DBG_SCR_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR_3
        IC_PMU_DBG_PMUCNTR_3 = 0x58168
        IC_PMU_DBG_PMUCNTR_3_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff
        IC_PMU_DBG_PMUCNTR_3_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0
        IC_PMU_DBG_PMUCNTR_3_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM_3
        IC_PMU_DBG_RAWGAIN_VM_3 = 0x5816c
        IC_PMU_DBG_RAWGAIN_VM_3_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_VM_3_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_VM_3_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA_3
        IC_PMU_DBG_RAWGAIN_I2UA_3 = 0x58170
        IC_PMU_DBG_RAWGAIN_I2UA_3_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I2UA_3_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I2UA_3_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA_3
        IC_PMU_DBG_RAWGAIN_I20UA_3 = 0x58174
        IC_PMU_DBG_RAWGAIN_I20UA_3_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I20UA_3_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I20UA_3_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA_3
        IC_PMU_DBG_RAWGAIN_I200UA_3 = 0x58178
        IC_PMU_DBG_RAWGAIN_I200UA_3_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I200UA_3_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I200UA_3_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA_3
        IC_PMU_DBG_RAWGAIN_I2MA_3 = 0x5817c
        IC_PMU_DBG_RAWGAIN_I2MA_3_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I2MA_3_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I2MA_3_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_DATA_3
        IC_ADC_PMU_DATA_3 = 0x58180
        IC_ADC_PMU_DATA_3_IC_ADC_PMU_DATA = 0xffffffff
        IC_ADC_PMU_DATA_3_IC_ADC_PMU_DATA_OFFSET = 0
        IC_ADC_PMU_DATA_3_IC_ADC_PMU_DATA_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA_3
        IC_PMU_DBG_RAWGAIN_I25MA_3 = 0x58184
        IC_PMU_DBG_RAWGAIN_I25MA_3_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff
        IC_PMU_DBG_RAWGAIN_I25MA_3_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0
        IC_PMU_DBG_RAWGAIN_I25MA_3_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT_3
        IC_ADC_PMU_SAMPLE_COUNT_3 = 0x58188
        IC_ADC_PMU_SAMPLE_COUNT_3_IC_ADC_PMU_SAMPLE_COUNT = 0xffff
        IC_ADC_PMU_SAMPLE_COUNT_3_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_PMU_SAMPLE_COUNT_3_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS_3
        IC_ADC_PMU_STATUS_3 = 0x5818c
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_BUSY = 0x1
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_OVERFLOW = 0x4
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2
        IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ_3
        IC_ADC_PMU_SAMPLE_FREQ_3 = 0x58190
        IC_ADC_PMU_SAMPLE_FREQ_3_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff
        IC_ADC_PMU_SAMPLE_FREQ_3_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0
        IC_ADC_PMU_SAMPLE_FREQ_3_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3 = 0x58194
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0
        IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_PMU_MEAS_START_3
        IC_PMU_MEAS_START_3 = 0x581b0
        IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_DAC = 0x1
        IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_DAC_OFFSET = 0
        IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_DAC_RESET = 0x0
        IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_ADC = 0x2
        IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_ADC_OFFSET = 1
        IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_ADC_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY_3
        IC_DAC_PMU_START_DLY_3 = 0x581ac
        IC_DAC_PMU_START_DLY_3_IC_DAC_PMU_START_DLY_DLY = 0x1ff
        IC_DAC_PMU_START_DLY_3_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0
        IC_DAC_PMU_START_DLY_3_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0
        # Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY_3
        IC_ADC_PMU_START_DLY_3 = 0x581b4
        IC_ADC_PMU_START_DLY_3_IC_ADC_PMU_START_DLY_DLY = 0x1ff
        IC_ADC_PMU_START_DLY_3_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0
        IC_ADC_PMU_START_DLY_3_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0
 
        #class MW_IC : #System
        # Definitions for System_System::IC_PLD_VER
        IC_PLD_VER = 0x40034
        IC_PLD_VER_IC_PLD_VER_SEL = 0xf
        IC_PLD_VER_IC_PLD_VER_SEL_OFFSET = 0
        IC_PLD_VER_IC_PLD_VER_SEL_RESET = 0x0
        IC_PLD_VER_IC_PLD_VER_RB = 0xffff
        IC_PLD_VER_IC_PLD_VER_RB_OFFSET = 0
        IC_PLD_VER_IC_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::IC_REG_TEST
        IC_REG_TEST = 0x40038
        IC_REG_TEST_IC_REG_TEST = 0xffffffff
        IC_REG_TEST_IC_REG_TEST_OFFSET = 0
        IC_REG_TEST_IC_REG_TEST_RESET = 0x0
        # Definitions for System_System::IC_POWERDOWN_REG
        IC_POWERDOWN_REG = 0x40040
        IC_POWERDOWN_REG_IC_POWERDOWN_REG = 0xffffffff
        IC_POWERDOWN_REG_IC_POWERDOWN_REG_OFFSET = 0
        IC_POWERDOWN_REG_IC_POWERDOWN_REG_RESET = 0x0
        # Definitions for System_System::IC_TOP_CSR0
        IC_TOP_CSR0 = 0x40044
        IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK = 0x1
        IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0
        IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0
        # Definitions for System_System::IC_ADC_TRIGGER_CTRL
        IC_ADC_TRIGGER_CTRL = 0x40070
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15
        IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0
 
        #class MW_IC : #System
        # Definitions for System_System::IC_PLD_VER_1
        IC_PLD_VER_1 = 0x48034
        IC_PLD_VER_1_IC_PLD_VER_SEL = 0xf
        IC_PLD_VER_1_IC_PLD_VER_SEL_OFFSET = 0
        IC_PLD_VER_1_IC_PLD_VER_SEL_RESET = 0x0
        IC_PLD_VER_1_IC_PLD_VER_RB = 0xffff
        IC_PLD_VER_1_IC_PLD_VER_RB_OFFSET = 0
        IC_PLD_VER_1_IC_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::IC_REG_TEST_1
        IC_REG_TEST_1 = 0x48038
        IC_REG_TEST_1_IC_REG_TEST = 0xffffffff
        IC_REG_TEST_1_IC_REG_TEST_OFFSET = 0
        IC_REG_TEST_1_IC_REG_TEST_RESET = 0x0
        # Definitions for System_System::IC_POWERDOWN_REG_1
        IC_POWERDOWN_REG_1 = 0x48040
        IC_POWERDOWN_REG_1_IC_POWERDOWN_REG = 0xffffffff
        IC_POWERDOWN_REG_1_IC_POWERDOWN_REG_OFFSET = 0
        IC_POWERDOWN_REG_1_IC_POWERDOWN_REG_RESET = 0x0
        # Definitions for System_System::IC_TOP_CSR0_1
        IC_TOP_CSR0_1 = 0x48044
        IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK = 0x1
        IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0
        IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0
        # Definitions for System_System::IC_ADC_TRIGGER_CTRL_1
        IC_ADC_TRIGGER_CTRL_1 = 0x48070
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15
        IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0
 
        #class MW_IC : #System
        # Definitions for System_System::IC_PLD_VER_2
        IC_PLD_VER_2 = 0x50034
        IC_PLD_VER_2_IC_PLD_VER_SEL = 0xf
        IC_PLD_VER_2_IC_PLD_VER_SEL_OFFSET = 0
        IC_PLD_VER_2_IC_PLD_VER_SEL_RESET = 0x0
        IC_PLD_VER_2_IC_PLD_VER_RB = 0xffff
        IC_PLD_VER_2_IC_PLD_VER_RB_OFFSET = 0
        IC_PLD_VER_2_IC_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::IC_REG_TEST_2
        IC_REG_TEST_2 = 0x50038
        IC_REG_TEST_2_IC_REG_TEST = 0xffffffff
        IC_REG_TEST_2_IC_REG_TEST_OFFSET = 0
        IC_REG_TEST_2_IC_REG_TEST_RESET = 0x0
        # Definitions for System_System::IC_POWERDOWN_REG_2
        IC_POWERDOWN_REG_2 = 0x50040
        IC_POWERDOWN_REG_2_IC_POWERDOWN_REG = 0xffffffff
        IC_POWERDOWN_REG_2_IC_POWERDOWN_REG_OFFSET = 0
        IC_POWERDOWN_REG_2_IC_POWERDOWN_REG_RESET = 0x0
        # Definitions for System_System::IC_TOP_CSR0_2
        IC_TOP_CSR0_2 = 0x50044
        IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK = 0x1
        IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0
        IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0
        # Definitions for System_System::IC_ADC_TRIGGER_CTRL_2
        IC_ADC_TRIGGER_CTRL_2 = 0x50070
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15
        IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0
 
        #class MW_IC : #System
        # Definitions for System_System::IC_PLD_VER_3
        IC_PLD_VER_3 = 0x58034
        IC_PLD_VER_3_IC_PLD_VER_SEL = 0xf
        IC_PLD_VER_3_IC_PLD_VER_SEL_OFFSET = 0
        IC_PLD_VER_3_IC_PLD_VER_SEL_RESET = 0x0
        IC_PLD_VER_3_IC_PLD_VER_RB = 0xffff
        IC_PLD_VER_3_IC_PLD_VER_RB_OFFSET = 0
        IC_PLD_VER_3_IC_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::IC_REG_TEST_3
        IC_REG_TEST_3 = 0x58038
        IC_REG_TEST_3_IC_REG_TEST = 0xffffffff
        IC_REG_TEST_3_IC_REG_TEST_OFFSET = 0
        IC_REG_TEST_3_IC_REG_TEST_RESET = 0x0
        # Definitions for System_System::IC_POWERDOWN_REG_3
        IC_POWERDOWN_REG_3 = 0x58040
        IC_POWERDOWN_REG_3_IC_POWERDOWN_REG = 0xffffffff
        IC_POWERDOWN_REG_3_IC_POWERDOWN_REG_OFFSET = 0
        IC_POWERDOWN_REG_3_IC_POWERDOWN_REG_RESET = 0x0
        # Definitions for System_System::IC_TOP_CSR0_3
        IC_TOP_CSR0_3 = 0x58044
        IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK = 0x1
        IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0
        IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0
        # Definitions for System_System::IC_ADC_TRIGGER_CTRL_3
        IC_ADC_TRIGGER_CTRL_3 = 0x58070
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15
        IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0
