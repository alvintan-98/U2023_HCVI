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
class SPIBUS :
    class SMTX : #MTX
        # Definitions for MTX::RLY
        RLY = 0x20
        RLY_RESOURCES = "0-63"
        RLY_DATA_WE = 0xff00
        RLY_DATA_WE_OFFSET = 8
        RLY_DATA_WE_RESET = 0x0
        RLY_DATA = 0xff
        RLY_DATA_OFFSET = 0
        RLY_DATA_RESET = 0x0
        # Definitions for MTX::WAIT
        WAIT = 0x24
        WAIT_NO_WAIT = 0x8000
        WAIT_NO_WAIT_OFFSET = 15
        WAIT_NO_WAIT_RESET = 0x0
        WAIT_UNUSED = 0x6000
        WAIT_UNUSED_OFFSET = 13
        WAIT_UNUSED_RESET = 0x0
        WAIT_DLY = 0x1fff
        WAIT_DLY_OFFSET = 0
        WAIT_DLY_RESET = 0x0
        # Definitions for MTX::DSEL_P
        DSEL_P = 0x30
        DSEL_P_ID_WE = 0x4000
        DSEL_P_ID_WE_OFFSET = 14
        DSEL_P_ID_WE_RESET = 0x0
        DSEL_P_ID = 0x1ff
        DSEL_P_ID_OFFSET = 0
        DSEL_P_ID_RESET = 0x0
        # Definitions for MTX::DSEL
        DSEL = 0x34
        DSEL_ON = 0x70
        DSEL_ON_OFFSET = 4
        DSEL_ON_RESET = 0x0
        DSEL_UNUSED = 0x8
        DSEL_UNUSED_OFFSET = 3
        DSEL_UNUSED_RESET = 0x0
        DSEL_OFF = 0x7
        DSEL_OFF_OFFSET = 0
        DSEL_OFF_RESET = 0x0
        # Definitions for MTX::DVAL_P
        DVAL_P = 0x38
        DVAL_P_FIFO_RESET_WE = 0x8000
        DVAL_P_FIFO_RESET_WE_OFFSET = 15
        DVAL_P_FIFO_RESET_WE_RESET = 0x0
        DVAL_P_FIFO_RESET = 0x4000
        DVAL_P_FIFO_RESET_OFFSET = 14
        DVAL_P_FIFO_RESET_RESET = 0x0
        DVAL_P_PTR_WE = 0x8
        DVAL_P_PTR_WE_OFFSET = 3
        DVAL_P_PTR_WE_RESET = 0x0
        DVAL_P_PTR = 0x7
        DVAL_P_PTR_OFFSET = 0
        DVAL_P_PTR_RESET = 0x0
        # Definitions for MTX::DVAL
        DVAL = 0x3c
        DVAL_UNUSED = 0xe000
        DVAL_UNUSED_OFFSET = 13
        DVAL_UNUSED_RESET = 0x0
        DVAL_DLY = 0x1fff
        DVAL_DLY_OFFSET = 0
        DVAL_DLY_RESET = 0x0
 
        #class SMTX : #SpiIP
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
class DMD :
    class VIS16_BI : #Cal
        # Definitions for Cal_Cal::BI_CALS_DMM_RLYS
        BI_CALS_DMM_RLYS = 0x44
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO = 0x1
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO_OFFSET = 0
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO_RESET = 0x0
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO = 0x2
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO_OFFSET = 1
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO_RESET = 0x0
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO = 0x4
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO_OFFSET = 2
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO_RESET = 0x0
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI = 0x8
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI_OFFSET = 3
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI_RESET = 0x0
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI = 0x10
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI_OFFSET = 4
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI_RESET = 0x0
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI = 0x20
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI_OFFSET = 5
        BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI_RESET = 0x0
        # Definitions for Cal_Cal::BI_CALS_CAL_RLYS
        BI_CALS_CAL_RLYS = 0x48
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO = 0x1
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO_OFFSET = 0
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO_RESET = 0x0
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO = 0x2
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO_OFFSET = 1
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO_RESET = 0x0
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI = 0x4
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI_OFFSET = 2
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI_RESET = 0x0
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI = 0x8
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI_OFFSET = 3
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI_RESET = 0x0
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO = 0x10
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO_OFFSET = 4
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO_RESET = 0x0
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI = 0x20
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI_OFFSET = 5
        BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI_RESET = 0x0
        # Definitions for Cal_Cal::BI_CAL_EEPROM_MODE
        BI_CAL_EEPROM_MODE = 0x50
        BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR = 0x1
        BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR_OFFSET = 0
        BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR_RESET = 0x0
        BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD = 0x2
        BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD_OFFSET = 1
        BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD_RESET = 0x0
        # Definitions for Cal_Cal::BI_CAL_EEPROM_ADDR
        BI_CAL_EEPROM_ADDR = 0x54
        BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR = 0xfff
        BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR_OFFSET = 0
        BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR_RESET = 0x0
        # Definitions for Cal_Cal::BI_CAL_EEPROM_DATA
        BI_CAL_EEPROM_DATA = 0x58
        BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA = 0xffff
        BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA_OFFSET = 0
        BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA_RESET = 0x0
        # Definitions for Cal_Cal::BI_CAL_EEPROM_STATUS
        BI_CAL_EEPROM_STATUS = 0x5c
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP = 0x1
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP_OFFSET = 0
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP_RESET = 0x0
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL = 0x2
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL_OFFSET = 1
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL_RESET = 0x0
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0 = 0x4
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0_OFFSET = 2
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0_RESET = 0x0
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1 = 0x8
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1_OFFSET = 3
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1_RESET = 0x0
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN = 0x80
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN_OFFSET = 7
        BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN_RESET = 0x0
 
        #class VIS16_BI : #Debug
        # Definitions for Debug_Debug::BI_REG_TEST
        BI_REG_TEST = 0x38
        BI_REG_TEST_BI_REG_TEST = 0xffffffff
        BI_REG_TEST_BI_REG_TEST_OFFSET = 0
        BI_REG_TEST_BI_REG_TEST_RESET = 0x0
        # Definitions for Debug_Debug::BI_PCB_ID
        BI_PCB_ID = 0x6c
        BI_PCB_ID_BI_PCB_ID = 0x7
        BI_PCB_ID_BI_PCB_ID_OFFSET = 0
        BI_PCB_ID_BI_PCB_ID_RESET = 0x0
        # Definitions for Debug_Debug::BI_SERBUS_TX_CNT
        BI_SERBUS_TX_CNT = 0xe0
        BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT = 0xffff
        BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT_OFFSET = 0
        BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT_RESET = 0x0
        # Definitions for Debug_Debug::BI_SERBUS_RX_CNT
        BI_SERBUS_RX_CNT = 0xe4
        BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT = 0xffff
        BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT_OFFSET = 0
        BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT_RESET = 0x0
        # Definitions for Debug_Debug::BI_SERBUS_ERR_CNT
        BI_SERBUS_ERR_CNT = 0xe8
        BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT = 0xffff
        BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT_OFFSET = 0
        BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT_RESET = 0x0
        # Definitions for Debug_Debug::BI_CLK_SHIFT_TEST
        BI_CLK_SHIFT_TEST = 0xf4
        BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST = 0xffffffff
        BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST_OFFSET = 0
        BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST_RESET = 0x0
        # Definitions for Debug_Debug::BI_CLK_COUNT_TEST
        BI_CLK_COUNT_TEST = 0xf8
        BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST = 0xffffffff
        BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST_OFFSET = 0
        BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST_RESET = 0x0
        # Definitions for Debug_Debug::BI_PIN_TEST
        BI_PIN_TEST = 0xfc
        BI_PIN_TEST_BI_PIN_TEST = 0xf
        BI_PIN_TEST_BI_PIN_TEST_OFFSET = 0
        BI_PIN_TEST_BI_PIN_TEST_RESET = 0x0
        # Definitions for Debug_Debug::BI_TRIG_RSFF_RB
        BI_TRIG_RSFF_RB = 0xa0c
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT = 0xff
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT_OFFSET = 0
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT_RESET = 0x0
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT = 0xff00
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT_OFFSET = 8
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT_RESET = 0x0
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE = 0xff0000
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE_OFFSET = 16
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE_RESET = 0x0
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE = 0xff000000
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE_OFFSET = 24
        BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE_RESET = 0x0
        # Definitions for Debug_Debug::BI_TRIG_CNT_RB
        BI_TRIG_CNT_RB = 0xa10
        BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX = 0xffff
        BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX_OFFSET = 0
        BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX_RESET = 0x0
        BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX = 0xffff0000
        BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX_OFFSET = 16
        BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX_RESET = 0x0
 
        #class VIS16_BI : #JTAG
        # Definitions for JTAG_JTAG::BI_JTAG_CSR
        BI_JTAG_CSR = 0x200
        BI_JTAG_CSR_BI_JTAG_CSR_WAIT = 0x1
        BI_JTAG_CSR_BI_JTAG_CSR_WAIT_OFFSET = 0
        BI_JTAG_CSR_BI_JTAG_CSR_WAIT_RESET = 0x0
        BI_JTAG_CSR_BI_JTAG_CSR_TX = 0x2
        BI_JTAG_CSR_BI_JTAG_CSR_TX_OFFSET = 1
        BI_JTAG_CSR_BI_JTAG_CSR_TX_RESET = 0x0
        BI_JTAG_CSR_BI_JTAG_CSR_EOT = 0x4
        BI_JTAG_CSR_BI_JTAG_CSR_EOT_OFFSET = 2
        BI_JTAG_CSR_BI_JTAG_CSR_EOT_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_BIT_CNT
        BI_JTAG_BIT_CNT = 0x204
        BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT = 0xffff
        BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_OFFSET = 0
        BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_TMS
        BI_JTAG_TMS = 0x208
        BI_JTAG_TMS_BI_JTAG_TMS = 0xffff
        BI_JTAG_TMS_BI_JTAG_TMS_OFFSET = 0
        BI_JTAG_TMS_BI_JTAG_TMS_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_TDI
        BI_JTAG_TDI = 0x20c
        BI_JTAG_TDI_BI_JTAG_TDI = 0xffff
        BI_JTAG_TDI_BI_JTAG_TDI_OFFSET = 0
        BI_JTAG_TDI_BI_JTAG_TDI_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_TDO
        BI_JTAG_TDO = 0x210
        BI_JTAG_TDO_BI_JTAG_TDO = 0xffff
        BI_JTAG_TDO_BI_JTAG_TDO_OFFSET = 0
        BI_JTAG_TDO_BI_JTAG_TDO_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_TCK
        BI_JTAG_TCK = 0x214
        BI_JTAG_TCK_BI_JTAG_TCK = 0xffff
        BI_JTAG_TCK_BI_JTAG_TCK_OFFSET = 0
        BI_JTAG_TCK_BI_JTAG_TCK_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_DIR
        BI_JTAG_DIR = 0x218
        BI_JTAG_DIR_BI_JTAG_DIR = 0x1
        BI_JTAG_DIR_BI_JTAG_DIR_OFFSET = 0
        BI_JTAG_DIR_BI_JTAG_DIR_RESET = 0x0
        # Definitions for JTAG_JTAG::BI_JTAG_BITCNT
        BI_JTAG_BITCNT = 0x21c
        BI_JTAG_BITCNT_BI_JTAG_BITCNT = 0x3fff
        BI_JTAG_BITCNT_BI_JTAG_BITCNT_OFFSET = 0
        BI_JTAG_BITCNT_BI_JTAG_BITCNT_RESET = 0x0
 
        #class VIS16_BI : #Status
        # Definitions for Status_Status::BI_ALARM
        BI_ALARM = 0x80
        BI_ALARM_BI_ALARM = 0xff
        BI_ALARM_BI_ALARM_OFFSET = 0
        BI_ALARM_BI_ALARM_RESET = 0x0
        # Definitions for Status_Status::BI_STORED_ALARM
        BI_STORED_ALARM = 0x84
        BI_STORED_ALARM_BI_STORED_ALARM = 0x7
        BI_STORED_ALARM_BI_STORED_ALARM_OFFSET = 0
        BI_STORED_ALARM_BI_STORED_ALARM_RESET = 0x0
        # Definitions for Status_Status::BI_SUM_ALARM_EN
        BI_SUM_ALARM_EN = 0x88
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN = 0x7
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OFFSET = 0
        BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_RESET = 0x0
        # Definitions for Status_Status::BI_STORE_ALARM_EN
        BI_STORE_ALARM_EN = 0x90
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN = 0x7
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OFFSET = 0
        BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_RESET = 0x0
        # Definitions for Status_Status::BI_ALARM_CLEAR
        BI_ALARM_CLEAR = 0x94
        BI_ALARM_CLEAR_BI_ALARM_CLEAR = 0x1
        BI_ALARM_CLEAR_BI_ALARM_CLEAR_OFFSET = 0
        BI_ALARM_CLEAR_BI_ALARM_CLEAR_RESET = 0x0
        # Definitions for Status_Status::BI_ALARM_CLEAR2
        BI_ALARM_CLEAR2 = 0x98
        BI_ALARM_CLEAR2_BI_ALARM_CLEAR2 = 0x1
        BI_ALARM_CLEAR2_BI_ALARM_CLEAR2_OFFSET = 0
        BI_ALARM_CLEAR2_BI_ALARM_CLEAR2_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP1_SENSOR
        BI_TEMP1_SENSOR = 0x100
        BI_TEMP1_SENSOR_BI_TEMP1_SENSOR = 0xff80
        BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_OFFSET = 7
        BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP1_CFG
        BI_TEMP1_CFG = 0x104
        BI_TEMP1_CFG_BI_TEMP1_CFG = 0xff
        BI_TEMP1_CFG_BI_TEMP1_CFG_OFFSET = 0
        BI_TEMP1_CFG_BI_TEMP1_CFG_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP1_LOW_LIMIT
        BI_TEMP1_LOW_LIMIT = 0x108
        BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT = 0xff80
        BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_OFFSET = 7
        BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP1_HIGH_LIMIT
        BI_TEMP1_HIGH_LIMIT = 0x10c
        BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT = 0xff80
        BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_OFFSET = 7
        BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP2_SENSOR
        BI_TEMP2_SENSOR = 0x110
        BI_TEMP2_SENSOR_BI_TEMP2_SENSOR = 0xff80
        BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_OFFSET = 7
        BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP2_CFG
        BI_TEMP2_CFG = 0x114
        BI_TEMP2_CFG_BI_TEMP2_CFG = 0xff
        BI_TEMP2_CFG_BI_TEMP2_CFG_OFFSET = 0
        BI_TEMP2_CFG_BI_TEMP2_CFG_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP2_LOW_LIMIT
        BI_TEMP2_LOW_LIMIT = 0x118
        BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT = 0xff80
        BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_OFFSET = 7
        BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP2_HIGH_LIMIT
        BI_TEMP2_HIGH_LIMIT = 0x11c
        BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT = 0xff80
        BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_OFFSET = 7
        BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP3_SENSOR
        BI_TEMP3_SENSOR = 0x120
        BI_TEMP3_SENSOR_BI_TEMP3_SENSOR = 0xff80
        BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_OFFSET = 7
        BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP3_CFG
        BI_TEMP3_CFG = 0x124
        BI_TEMP3_CFG_BI_TEMP3_CFG = 0xff
        BI_TEMP3_CFG_BI_TEMP3_CFG_OFFSET = 0
        BI_TEMP3_CFG_BI_TEMP3_CFG_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP3_LOW_LIMIT
        BI_TEMP3_LOW_LIMIT = 0x128
        BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT = 0xff80
        BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_OFFSET = 7
        BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP3_HIGH_LIMIT
        BI_TEMP3_HIGH_LIMIT = 0x12c
        BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT = 0xff80
        BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_OFFSET = 7
        BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP4_SENSOR
        BI_TEMP4_SENSOR = 0x130
        BI_TEMP4_SENSOR_BI_TEMP4_SENSOR = 0xff80
        BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_OFFSET = 7
        BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP4_CFG
        BI_TEMP4_CFG = 0x134
        BI_TEMP4_CFG_BI_TEMP4_CFG = 0xff
        BI_TEMP4_CFG_BI_TEMP4_CFG_OFFSET = 0
        BI_TEMP4_CFG_BI_TEMP4_CFG_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP4_LOW_LIMIT
        BI_TEMP4_LOW_LIMIT = 0x138
        BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT = 0xff80
        BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_OFFSET = 7
        BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_TEMP4_HIGH_LIMIT
        BI_TEMP4_HIGH_LIMIT = 0x13c
        BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT = 0xff80
        BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_OFFSET = 7
        BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::BI_OVR_TEMP
        BI_OVR_TEMP = 0x140
        BI_OVR_TEMP_BI_OVR_TEMP = 0xf
        BI_OVR_TEMP_BI_OVR_TEMP_OFFSET = 0
        BI_OVR_TEMP_BI_OVR_TEMP_RESET = 0x0
 
        #class VIS16_BI : #System
        # Definitions for System_System::BI_REV
        BI_REV = 0x30
        BI_REV_BI_REV_REVISION = 0xff
        BI_REV_BI_REV_REVISION_OFFSET = 0
        BI_REV_BI_REV_REVISION_RESET = 0x0
        BI_REV_BI_REV_VERSION = 0xff00
        BI_REV_BI_REV_VERSION_OFFSET = 8
        BI_REV_BI_REV_VERSION_RESET = 0x0
        BI_REV_BI_REV_TYPE = 0xff0000
        BI_REV_BI_REV_TYPE_OFFSET = 16
        BI_REV_BI_REV_TYPE_RESET = 0x0
        BI_REV_BI_REV_SLOT = 0xff000000
        BI_REV_BI_REV_SLOT_OFFSET = 24
        BI_REV_BI_REV_SLOT_RESET = 0x0
        # Definitions for System_System::BI_PLD_VER
        BI_PLD_VER = 0x34
        BI_PLD_VER_BI_PLD_VER_SEL = 0xf
        BI_PLD_VER_BI_PLD_VER_SEL_OFFSET = 0
        BI_PLD_VER_BI_PLD_VER_SEL_RESET = 0x0
        BI_PLD_VER_BI_PLD_VER_RB = 0xffff
        BI_PLD_VER_BI_PLD_VER_RB_OFFSET = 0
        BI_PLD_VER_BI_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::BI_SUPPLY_EN
        BI_SUPPLY_EN = 0x3c
        BI_SUPPLY_EN_BI_SUPPLY_EN_N12 = 0x1
        BI_SUPPLY_EN_BI_SUPPLY_EN_N12_OFFSET = 0
        BI_SUPPLY_EN_BI_SUPPLY_EN_N12_RESET = 0x0
        BI_SUPPLY_EN_BI_SUPPLY_EN_N24 = 0x2
        BI_SUPPLY_EN_BI_SUPPLY_EN_N24_OFFSET = 1
        BI_SUPPLY_EN_BI_SUPPLY_EN_N24_RESET = 0x0
        BI_SUPPLY_EN_BI_SUPPLY_EN_N36 = 0x4
        BI_SUPPLY_EN_BI_SUPPLY_EN_N36_OFFSET = 2
        BI_SUPPLY_EN_BI_SUPPLY_EN_N36_RESET = 0x0
        BI_SUPPLY_EN_BI_SUPPLY_EN_N72 = 0x8
        BI_SUPPLY_EN_BI_SUPPLY_EN_N72_OFFSET = 3
        BI_SUPPLY_EN_BI_SUPPLY_EN_N72_RESET = 0x0
        BI_SUPPLY_EN_BI_SUPPLY_EN_P12 = 0x10
        BI_SUPPLY_EN_BI_SUPPLY_EN_P12_OFFSET = 4
        BI_SUPPLY_EN_BI_SUPPLY_EN_P12_RESET = 0x0
        BI_SUPPLY_EN_BI_SUPPLY_EN_P24 = 0x20
        BI_SUPPLY_EN_BI_SUPPLY_EN_P24_OFFSET = 5
        BI_SUPPLY_EN_BI_SUPPLY_EN_P24_RESET = 0x0
        BI_SUPPLY_EN_BI_SUPPLY_EN_P36 = 0x40
        BI_SUPPLY_EN_BI_SUPPLY_EN_P36_OFFSET = 6
        BI_SUPPLY_EN_BI_SUPPLY_EN_P36_RESET = 0x0
        BI_SUPPLY_EN_BI_SUPPLY_EN_P72 = 0x80
        BI_SUPPLY_EN_BI_SUPPLY_EN_P72_OFFSET = 7
        BI_SUPPLY_EN_BI_SUPPLY_EN_P72_RESET = 0x0
        # Definitions for System_System::BI_COVER_CLOSE_DISABLE
        BI_COVER_CLOSE_DISABLE = 0x4c
        BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE = 0x1
        BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE_OFFSET = 0
        BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE_RESET = 0x0
        # Definitions for System_System::BI_PIC_CTRL
        BI_PIC_CTRL = 0x70
        BI_PIC_CTRL_BI_PIC_CTRL = 0x3
        BI_PIC_CTRL_BI_PIC_CTRL_OFFSET = 0
        BI_PIC_CTRL_BI_PIC_CTRL_RESET = 0x0
        # Definitions for System_System::BI_RST
        BI_RST = 0x74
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
        # Definitions for System_System::BI_PLD_BUILD
        BI_PLD_BUILD = 0xec
        BI_PLD_BUILD_BI_PLD_BUILD = 0xffffffff
        BI_PLD_BUILD_BI_PLD_BUILD_OFFSET = 0
        BI_PLD_BUILD_BI_PLD_BUILD_RESET = 0x0
        # Definitions for System_System::BI_CH_MASK
        BI_CH_MASK = 0x3f4
        BI_CH_MASK_BI_CH_MASK = 0xffff
        BI_CH_MASK_BI_CH_MASK_OFFSET = 0
        BI_CH_MASK_BI_CH_MASK_RESET = 0x0
 
        #class VIS16_BI : #Trigger
        # Definitions for Trigger_Trigger::BI_TRIG_EXT_EN
        BI_TRIG_EXT_EN = 0xa00
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN = 0xff
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN_OFFSET = 0
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN_RESET = 0x0
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT = 0xff00
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_OFFSET = 8
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_RESET = 0x0
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER = 0xff0000
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER_OFFSET = 16
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER_RESET = 0x0
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK = 0xff000000
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK_OFFSET = 24
        BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_TRIG_IC_RB
        BI_TRIG_IC_RB = 0xa04
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT = 0xff
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT_OFFSET = 0
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT_RESET = 0x0
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT = 0xff00
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT_OFFSET = 8
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT_RESET = 0x0
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE = 0xff0000
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE_OFFSET = 16
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE_RESET = 0x0
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE = 0xff000000
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE_OFFSET = 24
        BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE_RESET = 0x0
        # Definitions for Trigger_Trigger::BI_TRIG_BP_RB
        BI_TRIG_BP_RB = 0xa08
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT = 0xff
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT_OFFSET = 0
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT_RESET = 0x0
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT = 0xff00
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT_OFFSET = 8
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT_RESET = 0x0
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE = 0xff0000
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE_OFFSET = 16
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE_RESET = 0x0
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE = 0xff000000
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE_OFFSET = 24
        BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE_RESET = 0x0
    class VIS16_IC : #Cal
        # Definitions for Cal_Cal::IC_CAL_GAIN_OFFSET
        IC_CAL_GAIN_OFFSET = 0x180800
        IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET = 0x7ff
        IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET_OFFSET = 0
        IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET_RESET = 0x0
        # Definitions for Cal_Cal::IC_CAL_VOLTAGE_CMRR
        IC_CAL_VOLTAGE_CMRR = 0x1809e0
        IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR = 0xff
        IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR_OFFSET = 0
        IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR_RESET = 0x0
        # Definitions for Cal_Cal::IC_CAL_CURRENT_CMRR
        IC_CAL_CURRENT_CMRR = 0x1809e4
        IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR = 0xff
        IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR_OFFSET = 0
        IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR_RESET = 0x0
        # Definitions for Cal_Cal::IC_CAL_DIFFAMP_CMRR
        IC_CAL_DIFFAMP_CMRR = 0x1809e8
        IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR = 0xffff
        IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR_OFFSET = 0
        IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR_RESET = 0x0
 
        #class VIS16_IC : #Comparator
        # Definitions for Comparator_Comparator::IC_COMP_V1_DAC
        IC_COMP_V1_DAC = 0x180500
        IC_COMP_V1_DAC_IC_COMP_V1_DAC = 0xffff
        IC_COMP_V1_DAC_IC_COMP_V1_DAC_OFFSET = 0
        IC_COMP_V1_DAC_IC_COMP_V1_DAC_RESET = 0x0
        # Definitions for Comparator_Comparator::IC_COMP_V2_DAC
        IC_COMP_V2_DAC = 0x180504
        IC_COMP_V2_DAC_IC_COMP_V2_DAC = 0xffff
        IC_COMP_V2_DAC_IC_COMP_V2_DAC_OFFSET = 0
        IC_COMP_V2_DAC_IC_COMP_V2_DAC_RESET = 0x0
        # Definitions for Comparator_Comparator::IC_COMP_I1_DAC
        IC_COMP_I1_DAC = 0x180508
        IC_COMP_I1_DAC_IC_COMP_I1_DAC = 0xffff
        IC_COMP_I1_DAC_IC_COMP_I1_DAC_OFFSET = 0
        IC_COMP_I1_DAC_IC_COMP_I1_DAC_RESET = 0x0
        # Definitions for Comparator_Comparator::IC_COMP_I2_DAC
        IC_COMP_I2_DAC = 0x18050c
        IC_COMP_I2_DAC_IC_COMP_I2_DAC = 0xffff
        IC_COMP_I2_DAC_IC_COMP_I2_DAC_OFFSET = 0
        IC_COMP_I2_DAC_IC_COMP_I2_DAC_RESET = 0x0
 
        #class VIS16_IC : #Gate
        # Definitions for Gate_Gate::IC_SGT_EXT_SELECT
        IC_SGT_EXT_SELECT = 0x180100
        IC_SGT_EXT_SELECT_EXT_START_SEL = 0x1f
        IC_SGT_EXT_SELECT_EXT_START_SEL_OFFSET = 0
        IC_SGT_EXT_SELECT_EXT_START_SEL_RESET = 0x0
        # Definitions for Gate_Gate::IC_SGT_SELECT
        IC_SGT_SELECT = 0x180104
        IC_SGT_SELECT_IC_SGT_SELECT = 0x7
        IC_SGT_SELECT_IC_SGT_SELECT_OFFSET = 0
        IC_SGT_SELECT_IC_SGT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_SGT_TIMER
        IC_SGT_TIMER = 0x180108
        IC_SGT_TIMER_TIMER_START_IN_SEL = 0x3
        IC_SGT_TIMER_TIMER_START_IN_SEL_OFFSET = 0
        IC_SGT_TIMER_TIMER_START_IN_SEL_RESET = 0x0
        # Definitions for Gate_Gate::IC_SGT_TIMER_PULSE_LOW
        IC_SGT_TIMER_PULSE_LOW = 0x18010c
        IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW = 0xffff
        IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW_OFFSET = 0
        IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_SGT_TIMER_PULSE_HIGH
        IC_SGT_TIMER_PULSE_HIGH = 0x180110
        IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH = 0x3ff
        IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH_OFFSET = 0
        IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_SGT_TIMER_DELAY_LOW
        IC_SGT_TIMER_DELAY_LOW = 0x180114
        IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW = 0xffff
        IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW_OFFSET = 0
        IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_SGT_TIMER_DELAY_HIGH
        IC_SGT_TIMER_DELAY_HIGH = 0x180118
        IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH = 0x3ff
        IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH_OFFSET = 0
        IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_SGT_POLARITY
        IC_SGT_POLARITY = 0x18011c
        IC_SGT_POLARITY_IC_SGT_POLARITY = 0xffff
        IC_SGT_POLARITY_IC_SGT_POLARITY_OFFSET = 0
        IC_SGT_POLARITY_IC_SGT_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_CGT_EXT_SELECT
        IC_CGT_EXT_SELECT = 0x180120
        IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT = 0xffff
        IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT_OFFSET = 0
        IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_CGT_SELECT
        IC_CGT_SELECT = 0x180124
        IC_CGT_SELECT_IC_CGT_SELECT = 0xffff
        IC_CGT_SELECT_IC_CGT_SELECT_OFFSET = 0
        IC_CGT_SELECT_IC_CGT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_CGT_TIMER
        IC_CGT_TIMER = 0x180128
        IC_CGT_TIMER_IC_CGT_TIMER = 0xffff
        IC_CGT_TIMER_IC_CGT_TIMER_OFFSET = 0
        IC_CGT_TIMER_IC_CGT_TIMER_RESET = 0x0
        # Definitions for Gate_Gate::IC_CGT_TIMER_PULSE_LOW
        IC_CGT_TIMER_PULSE_LOW = 0x18012c
        IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW = 0xffff
        IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW_OFFSET = 0
        IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_CGT_TIMER_PULSE_HIGH
        IC_CGT_TIMER_PULSE_HIGH = 0x180130
        IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH = 0xffff
        IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH_OFFSET = 0
        IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_CGT_TIMER_DELAY_LOW
        IC_CGT_TIMER_DELAY_LOW = 0x180134
        IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW = 0xffff
        IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW_OFFSET = 0
        IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_CGT_TIMER_DELAY_HIGH
        IC_CGT_TIMER_DELAY_HIGH = 0x180138
        IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH = 0xffff
        IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH_OFFSET = 0
        IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_CGT_POLARITY
        IC_CGT_POLARITY = 0x18013c
        IC_CGT_POLARITY_IC_CGT_POLARITY = 0xffff
        IC_CGT_POLARITY_IC_CGT_POLARITY_OFFSET = 0
        IC_CGT_POLARITY_IC_CGT_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_MGT_EXT_SELECT
        IC_MGT_EXT_SELECT = 0x180140
        IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT = 0xffff
        IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT_OFFSET = 0
        IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_MGT_SELECT
        IC_MGT_SELECT = 0x180144
        IC_MGT_SELECT_IC_MGT_SELECT = 0xffff
        IC_MGT_SELECT_IC_MGT_SELECT_OFFSET = 0
        IC_MGT_SELECT_IC_MGT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_MGT_TIMER
        IC_MGT_TIMER = 0x180148
        IC_MGT_TIMER_IC_MGT_TIMER = 0xffff
        IC_MGT_TIMER_IC_MGT_TIMER_OFFSET = 0
        IC_MGT_TIMER_IC_MGT_TIMER_RESET = 0x0
        # Definitions for Gate_Gate::IC_MGT_TIMER_PULSE_LOW
        IC_MGT_TIMER_PULSE_LOW = 0x18014c
        IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW = 0xffff
        IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW_OFFSET = 0
        IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_MGT_TIMER_PULSE_HIGH
        IC_MGT_TIMER_PULSE_HIGH = 0x180150
        IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH = 0xffff
        IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH_OFFSET = 0
        IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_MGT_TIMER_DELAY_LOW
        IC_MGT_TIMER_DELAY_LOW = 0x180154
        IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW = 0xffff
        IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW_OFFSET = 0
        IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_MGT_TIMER_DELAY_HIGH
        IC_MGT_TIMER_DELAY_HIGH = 0x180158
        IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH = 0xffff
        IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH_OFFSET = 0
        IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_MGT_POLARITY
        IC_MGT_POLARITY = 0x18015c
        IC_MGT_POLARITY_IC_MGT_POLARITY = 0xffff
        IC_MGT_POLARITY_IC_MGT_POLARITY_OFFSET = 0
        IC_MGT_POLARITY_IC_MGT_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTL_EXT_SELECT
        IC_OGTL_EXT_SELECT = 0x180160
        IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT = 0xffff
        IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT_OFFSET = 0
        IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTL_SELECT
        IC_OGTL_SELECT = 0x180164
        IC_OGTL_SELECT_IC_OGTL_SELECT = 0xffff
        IC_OGTL_SELECT_IC_OGTL_SELECT_OFFSET = 0
        IC_OGTL_SELECT_IC_OGTL_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTL_TIMER
        IC_OGTL_TIMER = 0x180168
        IC_OGTL_TIMER_IC_OGTL_TIMER = 0xffff
        IC_OGTL_TIMER_IC_OGTL_TIMER_OFFSET = 0
        IC_OGTL_TIMER_IC_OGTL_TIMER_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTL_TIMER_PULSE_LOW
        IC_OGTL_TIMER_PULSE_LOW = 0x18016c
        IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW = 0xffff
        IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW_OFFSET = 0
        IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTL_TIMER_PULSE_HIGH
        IC_OGTL_TIMER_PULSE_HIGH = 0x180170
        IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH = 0xffff
        IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH_OFFSET = 0
        IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTL_TIMER__DELAY_LOW
        IC_OGTL_TIMER__DELAY_LOW = 0x180174
        IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW = 0xffff
        IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW_OFFSET = 0
        IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTL_TIMER_DELAY_HIGH
        IC_OGTL_TIMER_DELAY_HIGH = 0x180178
        IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH = 0xffff
        IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH_OFFSET = 0
        IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTL_POLARITY
        IC_OGTL_POLARITY = 0x18017c
        IC_OGTL_POLARITY_IC_OGTL_POLARITY = 0xffff
        IC_OGTL_POLARITY_IC_OGTL_POLARITY_OFFSET = 0
        IC_OGTL_POLARITY_IC_OGTL_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTH_EXT_SELECT
        IC_OGTH_EXT_SELECT = 0x180180
        IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT = 0xffff
        IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT_OFFSET = 0
        IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTH_SELECT
        IC_OGTH_SELECT = 0x180184
        IC_OGTH_SELECT_IC_OGTH_SELECT = 0xffff
        IC_OGTH_SELECT_IC_OGTH_SELECT_OFFSET = 0
        IC_OGTH_SELECT_IC_OGTH_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTH_TIMER
        IC_OGTH_TIMER = 0x180188
        IC_OGTH_TIMER_IC_OGTH_TIMER = 0xffff
        IC_OGTH_TIMER_IC_OGTH_TIMER_OFFSET = 0
        IC_OGTH_TIMER_IC_OGTH_TIMER_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTH_TIMER_PULSE_LOW
        IC_OGTH_TIMER_PULSE_LOW = 0x18018c
        IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW = 0xffff
        IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW_OFFSET = 0
        IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTH_TIMER_PULSE_HIGH
        IC_OGTH_TIMER_PULSE_HIGH = 0x180190
        IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH = 0xffff
        IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH_OFFSET = 0
        IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTH_TIMER_DELAY_LOW
        IC_OGTH_TIMER_DELAY_LOW = 0x180194
        IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW = 0xffff
        IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW_OFFSET = 0
        IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTH_TIMER_DELAY_HIGH
        IC_OGTH_TIMER_DELAY_HIGH = 0x180198
        IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH = 0xffff
        IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH_OFFSET = 0
        IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_OGTH_POLARITY
        IC_OGTH_POLARITY = 0x18019c
        IC_OGTH_POLARITY_IC_OGTH_POLARITY = 0xffff
        IC_OGTH_POLARITY_IC_OGTH_POLARITY_OFFSET = 0
        IC_OGTH_POLARITY_IC_OGTH_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_MEAS_SELECT
        IC_MEAS_SELECT = 0x180364
        IC_MEAS_SELECT_SEL0 = 0x1
        IC_MEAS_SELECT_SEL0_OFFSET = 0
        IC_MEAS_SELECT_SEL0_RESET = 0x0
        IC_MEAS_SELECT_SEL1 = 0x2
        IC_MEAS_SELECT_SEL1_OFFSET = 1
        IC_MEAS_SELECT_SEL1_RESET = 0x0
        # Definitions for Gate_Gate::IC_MEAS_TIMER
        IC_MEAS_TIMER = 0x180368
        IC_MEAS_TIMER_TIMER_IN_SEL = 0x1
        IC_MEAS_TIMER_TIMER_IN_SEL_OFFSET = 0
        IC_MEAS_TIMER_TIMER_IN_SEL_RESET = 0x0
        # Definitions for Gate_Gate::IC_MEAS_TIMER_PULSE_LOW
        IC_MEAS_TIMER_PULSE_LOW = 0x18036c
        IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW = 0xffff
        IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW_OFFSET = 0
        IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_MEAS_TIMER_PULSE_HIGH
        IC_MEAS_TIMER_PULSE_HIGH = 0x180370
        IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE = 0x3ff
        IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE_OFFSET = 0
        IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE_RESET = 0x0
        # Definitions for Gate_Gate::IC_MEAS_TIMER_DELAY_LOW
        IC_MEAS_TIMER_DELAY_LOW = 0x180374
        IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW = 0xffff
        IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW_OFFSET = 0
        IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_MEAS_TIMER_DELAY_HIGH
        IC_MEAS_TIMER_DELAY_HIGH = 0x180378
        IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY = 0x3ff
        IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY_OFFSET = 0
        IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY_RESET = 0x0
        # Definitions for Gate_Gate::IC_MEAS_POLARITY
        IC_MEAS_POLARITY = 0x18037c
        IC_MEAS_POLARITY_TIMER_OUT_POLARITY = 0x1
        IC_MEAS_POLARITY_TIMER_OUT_POLARITY_OFFSET = 0
        IC_MEAS_POLARITY_TIMER_OUT_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_GEN_EXT_SELECT
        IC_GEN_EXT_SELECT = 0x180440
        IC_GEN_EXT_SELECT_EXT_SEL = 0x1f
        IC_GEN_EXT_SELECT_EXT_SEL_OFFSET = 0
        IC_GEN_EXT_SELECT_EXT_SEL_RESET = 0x0
        IC_GEN_EXT_SELECT_EXT_INVERT = 0x20
        IC_GEN_EXT_SELECT_EXT_INVERT_OFFSET = 5
        IC_GEN_EXT_SELECT_EXT_INVERT_RESET = 0x0
        # Definitions for Gate_Gate::IC_GEN_SELECT
        IC_GEN_SELECT = 0x180444
        IC_GEN_SELECT_SEL0 = 0x1
        IC_GEN_SELECT_SEL0_OFFSET = 0
        IC_GEN_SELECT_SEL0_RESET = 0x0
        IC_GEN_SELECT_SEL1 = 0x2
        IC_GEN_SELECT_SEL1_OFFSET = 1
        IC_GEN_SELECT_SEL1_RESET = 0x0
        # Definitions for Gate_Gate::IC_GEN_TIMER
        IC_GEN_TIMER = 0x180448
        IC_GEN_TIMER_TIMER_IN_SEL = 0x1
        IC_GEN_TIMER_TIMER_IN_SEL_OFFSET = 0
        IC_GEN_TIMER_TIMER_IN_SEL_RESET = 0x0
        # Definitions for Gate_Gate::IC_GEN_TIMER_PULSE_LOW
        IC_GEN_TIMER_PULSE_LOW = 0x18044c
        IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW = 0xffff
        IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW_OFFSET = 0
        IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_GEN_TIMER_PULSE_HIGH
        IC_GEN_TIMER_PULSE_HIGH = 0x180450
        IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH = 0x3ff
        IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH_OFFSET = 0
        IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_GEN_TIMER_DELAY_LOW
        IC_GEN_TIMER_DELAY_LOW = 0x180454
        IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW = 0xffff
        IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW_OFFSET = 0
        IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_GEN_TIMER_DELAY_HIGH
        IC_GEN_TIMER_DELAY_HIGH = 0x180458
        IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY = 0x3ff
        IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY_OFFSET = 0
        IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY_RESET = 0x0
        # Definitions for Gate_Gate::IC_GEN_POLARITY
        IC_GEN_POLARITY = 0x18045c
        IC_GEN_POLARITY_TIMER_OUT_POLARITY = 0x1
        IC_GEN_POLARITY_TIMER_OUT_POLARITY_OFFSET = 0
        IC_GEN_POLARITY_TIMER_OUT_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_TMU_EXT_SELECT
        IC_TMU_EXT_SELECT = 0x180640
        IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT = 0xffff
        IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT_OFFSET = 0
        IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_TMU_SELECT
        IC_TMU_SELECT = 0x180644
        IC_TMU_SELECT_IC_TMU_SELECT = 0xffff
        IC_TMU_SELECT_IC_TMU_SELECT_OFFSET = 0
        IC_TMU_SELECT_IC_TMU_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_TMU_TIMER
        IC_TMU_TIMER = 0x180648
        IC_TMU_TIMER_IC_TMU_TIMER = 0xffff
        IC_TMU_TIMER_IC_TMU_TIMER_OFFSET = 0
        IC_TMU_TIMER_IC_TMU_TIMER_RESET = 0x0
        # Definitions for Gate_Gate::IC_TMU_TIMER_PULSE_LOW
        IC_TMU_TIMER_PULSE_LOW = 0x18064c
        IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW = 0xffff
        IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW_OFFSET = 0
        IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_TMU_TIMER_PULSE_HIGH
        IC_TMU_TIMER_PULSE_HIGH = 0x180650
        IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH = 0xffff
        IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH_OFFSET = 0
        IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_TMU_TIMER_DELAY_LOW
        IC_TMU_TIMER_DELAY_LOW = 0x180654
        IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW = 0xffff
        IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW_OFFSET = 0
        IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_TMU_TIMER_DELAY_HIGH
        IC_TMU_TIMER_DELAY_HIGH = 0x180658
        IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH = 0xffff
        IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH_OFFSET = 0
        IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_TMU_POLARITY
        IC_TMU_POLARITY = 0x18065c
        IC_TMU_POLARITY_IC_TMU_POLARITY = 0xffff
        IC_TMU_POLARITY_IC_TMU_POLARITY_OFFSET = 0
        IC_TMU_POLARITY_IC_TMU_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_GCLK_EXT_SELECT
        IC_GCLK_EXT_SELECT = 0x180460
        IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT = 0xffff
        IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT_OFFSET = 0
        IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_GCLK_SELECT
        IC_GCLK_SELECT = 0x180464
        IC_GCLK_SELECT_IC_GCLK_SELECT = 0xffff
        IC_GCLK_SELECT_IC_GCLK_SELECT_OFFSET = 0
        IC_GCLK_SELECT_IC_GCLK_SELECT_RESET = 0x0
        # Definitions for Gate_Gate::IC_GCLK_TIMER
        IC_GCLK_TIMER = 0x180468
        IC_GCLK_TIMER_IC_GCLK_TIMER = 0xffff
        IC_GCLK_TIMER_IC_GCLK_TIMER_OFFSET = 0
        IC_GCLK_TIMER_IC_GCLK_TIMER_RESET = 0x0
        # Definitions for Gate_Gate::IC_GCLK_TIMER_PULSE_LOW
        IC_GCLK_TIMER_PULSE_LOW = 0x18046c
        IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW = 0xffff
        IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW_OFFSET = 0
        IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_GCLK_TIMER_PULSE_HIGH
        IC_GCLK_TIMER_PULSE_HIGH = 0x180470
        IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH = 0xffff
        IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH_OFFSET = 0
        IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_GCLK_TIMER_DELAY_LOW
        IC_GCLK_TIMER_DELAY_LOW = 0x180474
        IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW = 0xffff
        IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW_OFFSET = 0
        IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW_RESET = 0x0
        # Definitions for Gate_Gate::IC_GCLK_TIMER_DELAY_HIGH
        IC_GCLK_TIMER_DELAY_HIGH = 0x180478
        IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH = 0xffff
        IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH_OFFSET = 0
        IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH_RESET = 0x0
        # Definitions for Gate_Gate::IC_GCLK_POLARITY
        IC_GCLK_POLARITY = 0x18047c
        IC_GCLK_POLARITY_IC_GCLK_POLARITY = 0xffff
        IC_GCLK_POLARITY_IC_GCLK_POLARITY_OFFSET = 0
        IC_GCLK_POLARITY_IC_GCLK_POLARITY_RESET = 0x0
        # Definitions for Gate_Gate::IC_ERS_ARM_TIMER
        IC_ERS_ARM_TIMER = 0x180660
        IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER = 0xffff
        IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER_OFFSET = 0
        IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER_RESET = 0x0
 
        #class VIS16_IC : #Generator
        # Definitions for Generator_Generator::IC_GEN_FREQ_LOW
        IC_GEN_FREQ_LOW = 0x180400
        IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW = 0xffff
        IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW_OFFSET = 0
        IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_FREQ_HIGH
        IC_GEN_FREQ_HIGH = 0x180404
        IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH = 0x3ff
        IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH_OFFSET = 0
        IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_START_VALUE
        IC_GEN_START_VALUE = 0x180408
        IC_GEN_START_VALUE_IC_GEN_START_VALUE = 0xffff
        IC_GEN_START_VALUE_IC_GEN_START_VALUE_OFFSET = 0
        IC_GEN_START_VALUE_IC_GEN_START_VALUE_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_STOP_VALUE
        IC_GEN_STOP_VALUE = 0x18040c
        IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE = 0xffff
        IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE_OFFSET = 0
        IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_AMPLITUDE
        IC_GEN_AMPLITUDE = 0x180410
        IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE = 0xffff
        IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE_OFFSET = 0
        IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_INITIAL_POS
        IC_GEN_INITIAL_POS = 0x180414
        IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS = 0xffff
        IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS_OFFSET = 0
        IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_MODE
        IC_GEN_MODE = 0x180418
        IC_GEN_MODE_UPDN_EXT_SEL = 0x1
        IC_GEN_MODE_UPDN_EXT_SEL_OFFSET = 0
        IC_GEN_MODE_UPDN_EXT_SEL_RESET = 0x0
        IC_GEN_MODE_UP_DNN_SEL = 0x2
        IC_GEN_MODE_UP_DNN_SEL_OFFSET = 1
        IC_GEN_MODE_UP_DNN_SEL_RESET = 0x0
        IC_GEN_MODE_UNUSED = 0x4
        IC_GEN_MODE_UNUSED_OFFSET = 2
        IC_GEN_MODE_UNUSED_RESET = 0x0
        IC_GEN_MODE_USE_LOOPCNT = 0x8
        IC_GEN_MODE_USE_LOOPCNT_OFFSET = 3
        IC_GEN_MODE_USE_LOOPCNT_RESET = 0x0
        IC_GEN_MODE_CLK_EXT_SEL = 0x10
        IC_GEN_MODE_CLK_EXT_SEL_OFFSET = 4
        IC_GEN_MODE_CLK_EXT_SEL_RESET = 0x0
        IC_GEN_MODE_MODE_SEL = 0x60
        IC_GEN_MODE_MODE_SEL_OFFSET = 5
        IC_GEN_MODE_MODE_SEL_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_INCREMENT
        IC_GEN_INCREMENT = 0x18041c
        IC_GEN_INCREMENT_GEN_INCR_UP = 0xff
        IC_GEN_INCREMENT_GEN_INCR_UP_OFFSET = 0
        IC_GEN_INCREMENT_GEN_INCR_UP_RESET = 0x0
        IC_GEN_INCREMENT_GEN_INCR_DN = 0xff00
        IC_GEN_INCREMENT_GEN_INCR_DN_OFFSET = 8
        IC_GEN_INCREMENT_GEN_INCR_DN_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_LOOPCNT_LOW
        IC_GEN_LOOPCNT_LOW = 0x180420
        IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW = 0xffff
        IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW_OFFSET = 0
        IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW_RESET = 0x0
        # Definitions for Generator_Generator::IC_GEN_LOOPCNT_HIGH
        IC_GEN_LOOPCNT_HIGH = 0x180424
        IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH = 0xffff
        IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH_OFFSET = 0
        IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH_RESET = 0x0
 
        #class VIS16_IC : #Memory
        # Definitions for Memory_Memory::IC_RAM_ADDR
        IC_RAM_ADDR = 0x1804a0
        IC_RAM_ADDR_RAM_ADDR = 0x1fff
        IC_RAM_ADDR_RAM_ADDR_OFFSET = 0
        IC_RAM_ADDR_RAM_ADDR_RESET = 0x0
        IC_RAM_ADDR_RAM_ACCESS_MODE = 0x6000
        IC_RAM_ADDR_RAM_ACCESS_MODE_OFFSET = 13
        IC_RAM_ADDR_RAM_ACCESS_MODE_RESET = 0x0
        IC_RAM_ADDR_UP_DN = 0x8000
        IC_RAM_ADDR_UP_DN_OFFSET = 15
        IC_RAM_ADDR_UP_DN_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DATA
        IC_RAM_DATA = 0x1804a4
        IC_RAM_DATA_IC_RAM_DATA = 0xffff
        IC_RAM_DATA_IC_RAM_DATA_OFFSET = 0
        IC_RAM_DATA_IC_RAM_DATA_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DATA_HIGH
        IC_RAM_DATA_HIGH = 0x1804a8
        IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH = 0x3
        IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH_OFFSET = 0
        IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DISTRIBUTION
        IC_RAM_DISTRIBUTION = 0x1804ac
        IC_RAM_DISTRIBUTION_RAM_BLOCK0 = 0x3
        IC_RAM_DISTRIBUTION_RAM_BLOCK0_OFFSET = 0
        IC_RAM_DISTRIBUTION_RAM_BLOCK0_RESET = 0x0
        IC_RAM_DISTRIBUTION_RAM_BLOCK1 = 0xc
        IC_RAM_DISTRIBUTION_RAM_BLOCK1_OFFSET = 2
        IC_RAM_DISTRIBUTION_RAM_BLOCK1_RESET = 0x0
        IC_RAM_DISTRIBUTION_RAM_BLOCK2 = 0x30
        IC_RAM_DISTRIBUTION_RAM_BLOCK2_OFFSET = 4
        IC_RAM_DISTRIBUTION_RAM_BLOCK2_RESET = 0x0
        IC_RAM_DISTRIBUTION_RAM_BLOCK3 = 0xc0
        IC_RAM_DISTRIBUTION_RAM_BLOCK3_OFFSET = 6
        IC_RAM_DISTRIBUTION_RAM_BLOCK3_RESET = 0x0
        IC_RAM_DISTRIBUTION_RAM_BLOCK4 = 0x300
        IC_RAM_DISTRIBUTION_RAM_BLOCK4_OFFSET = 8
        IC_RAM_DISTRIBUTION_RAM_BLOCK4_RESET = 0x0
        IC_RAM_DISTRIBUTION_RAM_BLOCK5 = 0xc00
        IC_RAM_DISTRIBUTION_RAM_BLOCK5_OFFSET = 10
        IC_RAM_DISTRIBUTION_RAM_BLOCK5_RESET = 0x0
        IC_RAM_DISTRIBUTION_RAM_BLOCK6 = 0x3000
        IC_RAM_DISTRIBUTION_RAM_BLOCK6_OFFSET = 12
        IC_RAM_DISTRIBUTION_RAM_BLOCK6_RESET = 0x0
        IC_RAM_DISTRIBUTION_RAM_BLOCK7 = 0xc000
        IC_RAM_DISTRIBUTION_RAM_BLOCK7_OFFSET = 14
        IC_RAM_DISTRIBUTION_RAM_BLOCK7_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS
        IC_RAM_GEN_ADDR_OFS = 0x1804b0
        IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS = 0x1fff
        IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS_OFFSET = 0
        IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS
        IC_RAM_TMU_ADDR_OFS = 0x1804b4
        IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS = 0x1fff
        IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS_OFFSET = 0
        IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS_RESET = 0x0
 
        #class VIS16_IC : #Mux
        # Definitions for Mux_Mux::IC_FS_LINK_RLYS
        IC_FS_LINK_RLYS = 0x180040
        IC_FS_LINK_RLYS_IC_FS_LINK_RLYS = 0x1
        IC_FS_LINK_RLYS_IC_FS_LINK_RLYS_OFFSET = 0
        IC_FS_LINK_RLYS_IC_FS_LINK_RLYS_RESET = 0x0
 
        #class VIS16_IC : #System
        # Definitions for System_System::IC_PLD_VER
        IC_PLD_VER = 0x180034
        IC_PLD_VER_IC_PLD_VER_SEL = 0x7
        IC_PLD_VER_IC_PLD_VER_SEL_OFFSET = 0
        IC_PLD_VER_IC_PLD_VER_SEL_RESET = 0x0
        IC_PLD_VER_IC_PLD_VER_RB = 0xffff
        IC_PLD_VER_IC_PLD_VER_RB_OFFSET = 0
        IC_PLD_VER_IC_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::IC_REG_TEST
        IC_REG_TEST = 0x180038
        IC_REG_TEST_IC_REG_TEST = 0xffff
        IC_REG_TEST_IC_REG_TEST_OFFSET = 0
        IC_REG_TEST_IC_REG_TEST_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_RLYS
        IC_KELVIN_RLYS = 0x18003c
        IC_KELVIN_RLYS_IC_KELVIN_RLYS = 0x1
        IC_KELVIN_RLYS_IC_KELVIN_RLYS_OFFSET = 0
        IC_KELVIN_RLYS_IC_KELVIN_RLYS_RESET = 0x0
        # Definitions for System_System::IC_REG_ST
        IC_REG_ST = 0x180044
        IC_REG_ST_IC_REG_ST = 0x3
        IC_REG_ST_IC_REG_ST_OFFSET = 0
        IC_REG_ST_IC_REG_ST_RESET = 0x0
        # Definitions for System_System::IC_CAL_HI_GUARD
        IC_CAL_HI_GUARD = 0x180048
        IC_CAL_HI_GUARD_IC_CAL_HI_GUARD = 0x1
        IC_CAL_HI_GUARD_IC_CAL_HI_GUARD_OFFSET = 0
        IC_CAL_HI_GUARD_IC_CAL_HI_GUARD_RESET = 0x0
        # Definitions for System_System::IC_REG_SR
        IC_REG_SR = 0x18004c
        IC_REG_SR_IC_REG_SR = 0x1
        IC_REG_SR_IC_REG_SR_OFFSET = 0
        IC_REG_SR_IC_REG_SR_RESET = 0x0
        # Definitions for System_System::IC_FS_CLAMP_REG
        IC_FS_CLAMP_REG = 0x180050
        IC_FS_CLAMP_REG_IC_FS_CLAMP_REG = 0x1
        IC_FS_CLAMP_REG_IC_FS_CLAMP_REG_OFFSET = 0
        IC_FS_CLAMP_REG_IC_FS_CLAMP_REG_RESET = 0x0
        # Definitions for System_System::IC_HI_LO_S_SHORT
        IC_HI_LO_S_SHORT = 0x180054
        IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT = 0xf
        IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT_OFFSET = 0
        IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT_RESET = 0x0
        # Definitions for System_System::IC_FORCE_SECURITY_ALARM
        IC_FORCE_SECURITY_ALARM = 0x180058
        IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM = 0x1
        IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM_OFFSET = 0
        IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_FORCE_ALARMS
        IC_FORCE_ALARMS = 0x18005c
        IC_FORCE_ALARMS_CLP = 0x1
        IC_FORCE_ALARMS_CLP_OFFSET = 0
        IC_FORCE_ALARMS_CLP_RESET = 0x0
        IC_FORCE_ALARMS_CLN = 0x2
        IC_FORCE_ALARMS_CLN_OFFSET = 1
        IC_FORCE_ALARMS_CLN_RESET = 0x0
        IC_FORCE_ALARMS_SNRD = 0x4
        IC_FORCE_ALARMS_SNRD_OFFSET = 2
        IC_FORCE_ALARMS_SNRD_RESET = 0x0
        IC_FORCE_ALARMS_TOV_AMP = 0x8
        IC_FORCE_ALARMS_TOV_AMP_OFFSET = 3
        IC_FORCE_ALARMS_TOV_AMP_RESET = 0x0
        IC_FORCE_ALARMS_ADC_OVERFLOW = 0x10
        IC_FORCE_ALARMS_ADC_OVERFLOW_OFFSET = 4
        IC_FORCE_ALARMS_ADC_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_ADC_UNDERFLOW = 0x20
        IC_FORCE_ALARMS_ADC_UNDERFLOW_OFFSET = 5
        IC_FORCE_ALARMS_ADC_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_SV_OVERFLOW = 0x40
        IC_FORCE_ALARMS_SV_OVERFLOW_OFFSET = 6
        IC_FORCE_ALARMS_SV_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_SV_UNDERFLOW = 0x80
        IC_FORCE_ALARMS_SV_UNDERFLOW_OFFSET = 7
        IC_FORCE_ALARMS_SV_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_CP_OVERFLOW = 0x100
        IC_FORCE_ALARMS_CP_OVERFLOW_OFFSET = 8
        IC_FORCE_ALARMS_CP_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_CP_UNDERFLOW = 0x200
        IC_FORCE_ALARMS_CP_UNDERFLOW_OFFSET = 9
        IC_FORCE_ALARMS_CP_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_CN_OVERFLOW = 0x400
        IC_FORCE_ALARMS_CN_OVERFLOW_OFFSET = 10
        IC_FORCE_ALARMS_CN_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_CN_UNDERFLOW = 0x800
        IC_FORCE_ALARMS_CN_UNDERFLOW_OFFSET = 11
        IC_FORCE_ALARMS_CN_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_SECURITY_ALARM = 0x1000
        IC_FORCE_ALARMS_SECURITY_ALARM_OFFSET = 12
        IC_FORCE_ALARMS_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_READ_ALARM
        IC_READ_ALARM = 0x180060
        IC_READ_ALARM_CLP = 0x1
        IC_READ_ALARM_CLP_OFFSET = 0
        IC_READ_ALARM_CLP_RESET = 0x0
        IC_READ_ALARM_CLN = 0x2
        IC_READ_ALARM_CLN_OFFSET = 1
        IC_READ_ALARM_CLN_RESET = 0x0
        IC_READ_ALARM_SNRD = 0x4
        IC_READ_ALARM_SNRD_OFFSET = 2
        IC_READ_ALARM_SNRD_RESET = 0x0
        IC_READ_ALARM_TOV_AMP = 0x8
        IC_READ_ALARM_TOV_AMP_OFFSET = 3
        IC_READ_ALARM_TOV_AMP_RESET = 0x0
        IC_READ_ALARM_ADC_OVERFLOW = 0x10
        IC_READ_ALARM_ADC_OVERFLOW_OFFSET = 4
        IC_READ_ALARM_ADC_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_ADC_UNDERFLOW = 0x20
        IC_READ_ALARM_ADC_UNDERFLOW_OFFSET = 5
        IC_READ_ALARM_ADC_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_SV_OVERFLOW = 0x40
        IC_READ_ALARM_SV_OVERFLOW_OFFSET = 6
        IC_READ_ALARM_SV_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_SV_UNDERFLOW = 0x80
        IC_READ_ALARM_SV_UNDERFLOW_OFFSET = 7
        IC_READ_ALARM_SV_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_CP_OVERFLOW = 0x100
        IC_READ_ALARM_CP_OVERFLOW_OFFSET = 8
        IC_READ_ALARM_CP_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_CP_UNDERFLOW = 0x200
        IC_READ_ALARM_CP_UNDERFLOW_OFFSET = 9
        IC_READ_ALARM_CP_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_CN_OVERFLOW = 0x400
        IC_READ_ALARM_CN_OVERFLOW_OFFSET = 10
        IC_READ_ALARM_CN_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_CN_UNDERFLOW = 0x800
        IC_READ_ALARM_CN_UNDERFLOW_OFFSET = 11
        IC_READ_ALARM_CN_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_SECURITY_ALARM = 0x1000
        IC_READ_ALARM_SECURITY_ALARM_OFFSET = 12
        IC_READ_ALARM_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_READ_STORED_ALARM
        IC_READ_STORED_ALARM = 0x180064
        IC_READ_STORED_ALARM_CLP = 0x1
        IC_READ_STORED_ALARM_CLP_OFFSET = 0
        IC_READ_STORED_ALARM_CLP_RESET = 0x0
        IC_READ_STORED_ALARM_CLN = 0x2
        IC_READ_STORED_ALARM_CLN_OFFSET = 1
        IC_READ_STORED_ALARM_CLN_RESET = 0x0
        IC_READ_STORED_ALARM_SNRD = 0x4
        IC_READ_STORED_ALARM_SNRD_OFFSET = 2
        IC_READ_STORED_ALARM_SNRD_RESET = 0x0
        IC_READ_STORED_ALARM_TOV_AMP = 0x8
        IC_READ_STORED_ALARM_TOV_AMP_OFFSET = 3
        IC_READ_STORED_ALARM_TOV_AMP_RESET = 0x0
        IC_READ_STORED_ALARM_TURNED_OFF_GATES = 0x10
        IC_READ_STORED_ALARM_TURNED_OFF_GATES_OFFSET = 4
        IC_READ_STORED_ALARM_TURNED_OFF_GATES_RESET = 0x0
        IC_READ_STORED_ALARM_ADC_OVERFLOW = 0x10
        IC_READ_STORED_ALARM_ADC_OVERFLOW_OFFSET = 4
        IC_READ_STORED_ALARM_ADC_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_ADC_UNDERFLOW = 0x20
        IC_READ_STORED_ALARM_ADC_UNDERFLOW_OFFSET = 5
        IC_READ_STORED_ALARM_ADC_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_SV_OVERFLOW = 0x40
        IC_READ_STORED_ALARM_SV_OVERFLOW_OFFSET = 6
        IC_READ_STORED_ALARM_SV_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_SV_UNDERFLOW = 0x80
        IC_READ_STORED_ALARM_SV_UNDERFLOW_OFFSET = 7
        IC_READ_STORED_ALARM_SV_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_CP_OVERFLOW = 0x100
        IC_READ_STORED_ALARM_CP_OVERFLOW_OFFSET = 8
        IC_READ_STORED_ALARM_CP_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_CP_UNDERFLOW = 0x200
        IC_READ_STORED_ALARM_CP_UNDERFLOW_OFFSET = 9
        IC_READ_STORED_ALARM_CP_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_CN_OVERFLOW = 0x400
        IC_READ_STORED_ALARM_CN_OVERFLOW_OFFSET = 10
        IC_READ_STORED_ALARM_CN_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_CN_UNDERFLOW = 0x800
        IC_READ_STORED_ALARM_CN_UNDERFLOW_OFFSET = 11
        IC_READ_STORED_ALARM_CN_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_SUM_ALARM_ENABLE
        IC_SUM_ALARM_ENABLE = 0x180068
        IC_SUM_ALARM_ENABLE_CLP = 0x1
        IC_SUM_ALARM_ENABLE_CLP_OFFSET = 0
        IC_SUM_ALARM_ENABLE_CLP_RESET = 0x0
        IC_SUM_ALARM_ENABLE_CLN = 0x2
        IC_SUM_ALARM_ENABLE_CLN_OFFSET = 1
        IC_SUM_ALARM_ENABLE_CLN_RESET = 0x0
        IC_SUM_ALARM_ENABLE_SNRD = 0x4
        IC_SUM_ALARM_ENABLE_SNRD_OFFSET = 2
        IC_SUM_ALARM_ENABLE_SNRD_RESET = 0x0
        IC_SUM_ALARM_ENABLE_TOV_AMP = 0x8
        IC_SUM_ALARM_ENABLE_TOV_AMP_OFFSET = 3
        IC_SUM_ALARM_ENABLE_TOV_AMP_RESET = 0x0
        IC_SUM_ALARM_ENABLE_ADC_OVERFLOW = 0x10
        IC_SUM_ALARM_ENABLE_ADC_OVERFLOW_OFFSET = 4
        IC_SUM_ALARM_ENABLE_ADC_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW = 0x20
        IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW_OFFSET = 5
        IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_SV_OVERFLOW = 0x40
        IC_SUM_ALARM_ENABLE_SV_OVERFLOW_OFFSET = 6
        IC_SUM_ALARM_ENABLE_SV_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_SV_UNDERFLOW = 0x80
        IC_SUM_ALARM_ENABLE_SV_UNDERFLOW_OFFSET = 7
        IC_SUM_ALARM_ENABLE_SV_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_CP_OVERFLOW = 0x100
        IC_SUM_ALARM_ENABLE_CP_OVERFLOW_OFFSET = 8
        IC_SUM_ALARM_ENABLE_CP_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_CP_UNDERFLOW = 0x200
        IC_SUM_ALARM_ENABLE_CP_UNDERFLOW_OFFSET = 9
        IC_SUM_ALARM_ENABLE_CP_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_CN_OVERFLOW = 0x400
        IC_SUM_ALARM_ENABLE_CN_OVERFLOW_OFFSET = 10
        IC_SUM_ALARM_ENABLE_CN_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_CN_UNDERFLOW = 0x800
        IC_SUM_ALARM_ENABLE_CN_UNDERFLOW_OFFSET = 11
        IC_SUM_ALARM_ENABLE_CN_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_SECURITY_ALARM = 0x1000
        IC_SUM_ALARM_ENABLE_SECURITY_ALARM_OFFSET = 12
        IC_SUM_ALARM_ENABLE_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_SUM_STORE_ENABLE
        IC_SUM_STORE_ENABLE = 0x18006c
        IC_SUM_STORE_ENABLE_CLP = 0x1
        IC_SUM_STORE_ENABLE_CLP_OFFSET = 0
        IC_SUM_STORE_ENABLE_CLP_RESET = 0x0
        IC_SUM_STORE_ENABLE_CLN = 0x2
        IC_SUM_STORE_ENABLE_CLN_OFFSET = 1
        IC_SUM_STORE_ENABLE_CLN_RESET = 0x0
        IC_SUM_STORE_ENABLE_SNRD = 0x4
        IC_SUM_STORE_ENABLE_SNRD_OFFSET = 2
        IC_SUM_STORE_ENABLE_SNRD_RESET = 0x0
        IC_SUM_STORE_ENABLE_TOV_AMP = 0x8
        IC_SUM_STORE_ENABLE_TOV_AMP_OFFSET = 3
        IC_SUM_STORE_ENABLE_TOV_AMP_RESET = 0x0
        IC_SUM_STORE_ENABLE_ADC_OVERFLOW = 0x10
        IC_SUM_STORE_ENABLE_ADC_OVERFLOW_OFFSET = 4
        IC_SUM_STORE_ENABLE_ADC_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_ADC_UNDERFLOW = 0x20
        IC_SUM_STORE_ENABLE_ADC_UNDERFLOW_OFFSET = 5
        IC_SUM_STORE_ENABLE_ADC_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_SV_OVERFLOW = 0x40
        IC_SUM_STORE_ENABLE_SV_OVERFLOW_OFFSET = 6
        IC_SUM_STORE_ENABLE_SV_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_SV_UNDERFLOW = 0x80
        IC_SUM_STORE_ENABLE_SV_UNDERFLOW_OFFSET = 7
        IC_SUM_STORE_ENABLE_SV_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_CP_OVERFLOW = 0x100
        IC_SUM_STORE_ENABLE_CP_OVERFLOW_OFFSET = 8
        IC_SUM_STORE_ENABLE_CP_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_CP_UNDERFLOW = 0x200
        IC_SUM_STORE_ENABLE_CP_UNDERFLOW_OFFSET = 9
        IC_SUM_STORE_ENABLE_CP_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_CN_OVERFLOW = 0x400
        IC_SUM_STORE_ENABLE_CN_OVERFLOW_OFFSET = 10
        IC_SUM_STORE_ENABLE_CN_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_CN_UNDERFLOW = 0x800
        IC_SUM_STORE_ENABLE_CN_UNDERFLOW_OFFSET = 11
        IC_SUM_STORE_ENABLE_CN_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_SECURITY_ALARM = 0x1000
        IC_SUM_STORE_ENABLE_SECURITY_ALARM_OFFSET = 12
        IC_SUM_STORE_ENABLE_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_STORE_ALARM_ENABLE
        IC_STORE_ALARM_ENABLE = 0x180070
        IC_STORE_ALARM_ENABLE_CLP = 0x1
        IC_STORE_ALARM_ENABLE_CLP_OFFSET = 0
        IC_STORE_ALARM_ENABLE_CLP_RESET = 0x0
        IC_STORE_ALARM_ENABLE_CLN = 0x2
        IC_STORE_ALARM_ENABLE_CLN_OFFSET = 1
        IC_STORE_ALARM_ENABLE_CLN_RESET = 0x0
        IC_STORE_ALARM_ENABLE_SNRD = 0x4
        IC_STORE_ALARM_ENABLE_SNRD_OFFSET = 2
        IC_STORE_ALARM_ENABLE_SNRD_RESET = 0x0
        IC_STORE_ALARM_ENABLE_TOV_AMP = 0x8
        IC_STORE_ALARM_ENABLE_TOV_AMP_OFFSET = 3
        IC_STORE_ALARM_ENABLE_TOV_AMP_RESET = 0x0
        IC_STORE_ALARM_ENABLE_ADC_OVERFLOW = 0x10
        IC_STORE_ALARM_ENABLE_ADC_OVERFLOW_OFFSET = 4
        IC_STORE_ALARM_ENABLE_ADC_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW = 0x20
        IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW_OFFSET = 5
        IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_SV_OVERFLOW = 0x40
        IC_STORE_ALARM_ENABLE_SV_OVERFLOW_OFFSET = 6
        IC_STORE_ALARM_ENABLE_SV_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_SV_UNDERFLOW = 0x80
        IC_STORE_ALARM_ENABLE_SV_UNDERFLOW_OFFSET = 7
        IC_STORE_ALARM_ENABLE_SV_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_CP_OVERFLOW = 0x100
        IC_STORE_ALARM_ENABLE_CP_OVERFLOW_OFFSET = 8
        IC_STORE_ALARM_ENABLE_CP_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_CP_UNDERFLOW = 0x200
        IC_STORE_ALARM_ENABLE_CP_UNDERFLOW_OFFSET = 9
        IC_STORE_ALARM_ENABLE_CP_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_CN_OVERFLOW = 0x400
        IC_STORE_ALARM_ENABLE_CN_OVERFLOW_OFFSET = 10
        IC_STORE_ALARM_ENABLE_CN_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_CN_UNDERFLOW = 0x800
        IC_STORE_ALARM_ENABLE_CN_UNDERFLOW_OFFSET = 11
        IC_STORE_ALARM_ENABLE_CN_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_SECURITY_ALARM = 0x1000
        IC_STORE_ALARM_ENABLE_SECURITY_ALARM_OFFSET = 12
        IC_STORE_ALARM_ENABLE_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_CLEAR_ALARMS
        IC_CLEAR_ALARMS = 0x180074
        IC_CLEAR_ALARMS_CLEAR = 0x1
        IC_CLEAR_ALARMS_CLEAR_OFFSET = 0
        IC_CLEAR_ALARMS_CLEAR_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_TX_CNT_LO
        IC_SERBUS_TX_CNT_LO = 0x180078
        IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO = 0xffff
        IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO_OFFSET = 0
        IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_TX_CNT_HI
        IC_SERBUS_TX_CNT_HI = 0x18007c
        IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI = 0xffff
        IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI_OFFSET = 0
        IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI_RESET = 0x0
        # Definitions for System_System::IC_I_RANGE
        IC_I_RANGE = 0x180080
        IC_I_RANGE_IC_I_RANGE = 0x3ff
        IC_I_RANGE_IC_I_RANGE_OFFSET = 0
        IC_I_RANGE_IC_I_RANGE_RESET = 0x0
        # Definitions for System_System::IC_V_RANGE
        IC_V_RANGE = 0x180084
        IC_V_RANGE_IC_V_RANGE = 0xf
        IC_V_RANGE_IC_V_RANGE_OFFSET = 0
        IC_V_RANGE_IC_V_RANGE_RESET = 0x0
        # Definitions for System_System::IC_HOLD_REGISTER
        IC_HOLD_REGISTER = 0x180088
        IC_HOLD_REGISTER_SOURCE_HOLD = 0x1
        IC_HOLD_REGISTER_SOURCE_HOLD_OFFSET = 0
        IC_HOLD_REGISTER_SOURCE_HOLD_RESET = 0x0
        # Definitions for System_System::IC_MODULATION_MODE
        IC_MODULATION_MODE = 0x18008c
        IC_MODULATION_MODE_V_MODE = 0x1
        IC_MODULATION_MODE_V_MODE_OFFSET = 0
        IC_MODULATION_MODE_V_MODE_RESET = 0x0
        IC_MODULATION_MODE_I_MODE = 0x2
        IC_MODULATION_MODE_I_MODE_OFFSET = 1
        IC_MODULATION_MODE_I_MODE_RESET = 0x0
        # Definitions for System_System::IC_POWER_SUPPLY
        IC_POWER_SUPPLY = 0x180090
        IC_POWER_SUPPLY_P36V_ON = 0x1
        IC_POWER_SUPPLY_P36V_ON_OFFSET = 0
        IC_POWER_SUPPLY_P36V_ON_RESET = 0x0
        IC_POWER_SUPPLY_P72V_ON = 0x2
        IC_POWER_SUPPLY_P72V_ON_OFFSET = 1
        IC_POWER_SUPPLY_P72V_ON_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_READ
        IC_KELVIN_READ = 0x180094
        IC_KELVIN_READ_KEL_HI_READ = 0x1
        IC_KELVIN_READ_KEL_HI_READ_OFFSET = 0
        IC_KELVIN_READ_KEL_HI_READ_RESET = 0x0
        IC_KELVIN_READ_KEL_LO_READ = 0x2
        IC_KELVIN_READ_KEL_LO_READ_OFFSET = 1
        IC_KELVIN_READ_KEL_LO_READ_RESET = 0x0
        # Definitions for System_System::IC_COMP_READ
        IC_COMP_READ = 0x180098
        IC_COMP_READ_COMP_V1 = 0x1
        IC_COMP_READ_COMP_V1_OFFSET = 0
        IC_COMP_READ_COMP_V1_RESET = 0x0
        IC_COMP_READ_COMP_V2 = 0x2
        IC_COMP_READ_COMP_V2_OFFSET = 1
        IC_COMP_READ_COMP_V2_RESET = 0x0
        IC_COMP_READ_COMP_I1 = 0x4
        IC_COMP_READ_COMP_I1_OFFSET = 2
        IC_COMP_READ_COMP_I1_RESET = 0x0
        IC_COMP_READ_COMP_I2 = 0x8
        IC_COMP_READ_COMP_I2_OFFSET = 3
        IC_COMP_READ_COMP_I2_RESET = 0x0
        IC_COMP_READ_COMP_V_HYST = 0x10
        IC_COMP_READ_COMP_V_HYST_OFFSET = 4
        IC_COMP_READ_COMP_V_HYST_RESET = 0x0
        IC_COMP_READ_COMP_I_HYST = 0x20
        IC_COMP_READ_COMP_I_HYST_OFFSET = 5
        IC_COMP_READ_COMP_I_HYST_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_LATCH
        IC_KELVIN_LATCH = 0x18009c
        IC_KELVIN_LATCH_KEL_HI_LATCH = 0x1
        IC_KELVIN_LATCH_KEL_HI_LATCH_OFFSET = 0
        IC_KELVIN_LATCH_KEL_HI_LATCH_RESET = 0x0
        IC_KELVIN_LATCH_KEL_LO_LATCH = 0x2
        IC_KELVIN_LATCH_KEL_LO_LATCH_OFFSET = 1
        IC_KELVIN_LATCH_KEL_LO_LATCH_RESET = 0x0
        # Definitions for System_System::IC_SOURCE_VALUE_DAC
        IC_SOURCE_VALUE_DAC = 0x1800a0
        IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC = 0xffff
        IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC_OFFSET = 0
        IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_POS_DAC
        IC_CLAMP_POS_DAC = 0x1800a4
        IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC = 0xffff
        IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC_OFFSET = 0
        IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_NEG_DAC
        IC_CLAMP_NEG_DAC = 0x1800a8
        IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC = 0xffff
        IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC_OFFSET = 0
        IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC_RESET = 0x0
        # Definitions for System_System::IC_SOURCE_VALUE_TARGET
        IC_SOURCE_VALUE_TARGET = 0x1800b0
        IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET = 0xffff
        IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET_OFFSET = 0
        IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_POS_TARGET
        IC_CLAMP_POS_TARGET = 0x1800b4
        IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET = 0xffff
        IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET_OFFSET = 0
        IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_NEG_TARGET
        IC_CLAMP_NEG_TARGET = 0x1800b8
        IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET = 0xffff
        IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET_OFFSET = 0
        IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_RX_CNT_LO
        IC_SERBUS_RX_CNT_LO = 0x1800e0
        IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO = 0xffff
        IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO_OFFSET = 0
        IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_RX_CNT_HI
        IC_SERBUS_RX_CNT_HI = 0x1800e4
        IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI = 0xffff
        IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI_OFFSET = 0
        IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI_RESET = 0x0
        # Definitions for System_System::IC_PLD_BUILD
        IC_PLD_BUILD = 0x1800ec
        IC_PLD_BUILD_IC_PLD_BUILD = 0xffff
        IC_PLD_BUILD_IC_PLD_BUILD_OFFSET = 0
        IC_PLD_BUILD_IC_PLD_BUILD_RESET = 0x0
        # Definitions for System_System::IC_SV_OUT_OF_RANGE
        IC_SV_OUT_OF_RANGE = 0x1800f0
        IC_SV_OUT_OF_RANGE_SV_OVERFLOW = 0x1
        IC_SV_OUT_OF_RANGE_SV_OVERFLOW_OFFSET = 0
        IC_SV_OUT_OF_RANGE_SV_OVERFLOW_RESET = 0x0
        IC_SV_OUT_OF_RANGE_SV_UNDERFLOW = 0x2
        IC_SV_OUT_OF_RANGE_SV_UNDERFLOW_OFFSET = 1
        IC_SV_OUT_OF_RANGE_SV_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_SV_OUT
        IC_SV_OUT = 0x1800f4
        IC_SV_OUT_IC_SV_OUT = 0xffff
        IC_SV_OUT_IC_SV_OUT_OFFSET = 0
        IC_SV_OUT_IC_SV_OUT_RESET = 0x0
        # Definitions for System_System::IC_CL_OUT_OF_RANGE
        IC_CL_OUT_OF_RANGE = 0x1800f8
        IC_CL_OUT_OF_RANGE_CLP_OVERFLOW = 0x1
        IC_CL_OUT_OF_RANGE_CLP_OVERFLOW_OFFSET = 0
        IC_CL_OUT_OF_RANGE_CLP_OVERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW = 0x2
        IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW_OFFSET = 1
        IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_CLN_OVERFLOW = 0x4
        IC_CL_OUT_OF_RANGE_CLN_OVERFLOW_OFFSET = 2
        IC_CL_OUT_OF_RANGE_CLN_OVERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW = 0x8
        IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW_OFFSET = 3
        IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_CL_OUT
        IC_CL_OUT = 0x1800fc
        IC_CL_OUT_IC_CL_OUT = 0xffff
        IC_CL_OUT_IC_CL_OUT_OFFSET = 0
        IC_CL_OUT_IC_CL_OUT_RESET = 0x0
        # Definitions for System_System::IC_SOFT_TRIGGER
        IC_SOFT_TRIGGER = 0x180200
        IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT = 0x1
        IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT_OFFSET = 0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT_RESET = 0x0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT = 0x2
        IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT_OFFSET = 1
        IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT_RESET = 0x0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT = 0x4
        IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT_OFFSET = 2
        IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT_RESET = 0x0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL = 0x8
        IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL_OFFSET = 3
        IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL_RESET = 0x0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH = 0x10
        IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH_OFFSET = 4
        IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH_RESET = 0x0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG = 0x20
        IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG_OFFSET = 5
        IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG_RESET = 0x0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG = 0x40
        IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG_OFFSET = 6
        IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG_RESET = 0x0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL = 0x80
        IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL_OFFSET = 7
        IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL_RESET = 0x0
        IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU = 0x100
        IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU_OFFSET = 8
        IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU_RESET = 0x0
        # Definitions for System_System::IC_SOFT_STOP
        IC_SOFT_STOP = 0x180204
        IC_SOFT_STOP_SOFT_STOP_SGT = 0x1
        IC_SOFT_STOP_SOFT_STOP_SGT_OFFSET = 0
        IC_SOFT_STOP_SOFT_STOP_SGT_RESET = 0x0
        IC_SOFT_STOP_SOFT_STOP_CGT = 0x2
        IC_SOFT_STOP_SOFT_STOP_CGT_OFFSET = 1
        IC_SOFT_STOP_SOFT_STOP_CGT_RESET = 0x0
        IC_SOFT_STOP_SOFT_STOP_MGT = 0x4
        IC_SOFT_STOP_SOFT_STOP_MGT_OFFSET = 2
        IC_SOFT_STOP_SOFT_STOP_MGT_RESET = 0x0
        IC_SOFT_STOP_SOFT_STOP_OGTL = 0x8
        IC_SOFT_STOP_SOFT_STOP_OGTL_OFFSET = 3
        IC_SOFT_STOP_SOFT_STOP_OGTL_RESET = 0x0
        IC_SOFT_STOP_SOFT_STOP_OGTH = 0x10
        IC_SOFT_STOP_SOFT_STOP_OGTH_OFFSET = 4
        IC_SOFT_STOP_SOFT_STOP_OGTH_RESET = 0x0
        IC_SOFT_STOP_SOFT_STOP_GTRIG = 0x20
        IC_SOFT_STOP_SOFT_STOP_GTRIG_OFFSET = 5
        IC_SOFT_STOP_SOFT_STOP_GTRIG_RESET = 0x0
        IC_SOFT_STOP_SOFT_STOP_RES = 0x40
        IC_SOFT_STOP_SOFT_STOP_RES_OFFSET = 6
        IC_SOFT_STOP_SOFT_STOP_RES_RESET = 0x0
        IC_SOFT_STOP_SOFT_STOP_EXTERNAL = 0x80
        IC_SOFT_STOP_SOFT_STOP_EXTERNAL_OFFSET = 7
        IC_SOFT_STOP_SOFT_STOP_EXTERNAL_RESET = 0x0
        IC_SOFT_STOP_SOFT_STOP_TMU = 0x100
        IC_SOFT_STOP_SOFT_STOP_TMU_OFFSET = 8
        IC_SOFT_STOP_SOFT_STOP_TMU_RESET = 0x0
        # Definitions for System_System::IC_OGT_SELFTEST
        IC_OGT_SELFTEST = 0x180208
        IC_OGT_SELFTEST_OGT_SELFTEST_ENA = 0x1
        IC_OGT_SELFTEST_OGT_SELFTEST_ENA_OFFSET = 0
        IC_OGT_SELFTEST_OGT_SELFTEST_ENA_RESET = 0x0
        IC_OGT_SELFTEST_OGT_HIGH_FORCE = 0x2
        IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET = 1
        IC_OGT_SELFTEST_OGT_HIGH_FORCE_RESET = 0x0
        IC_OGT_SELFTEST_OGT_HIGH_SENSE = 0x4
        IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET = 2
        IC_OGT_SELFTEST_OGT_HIGH_SENSE_RESET = 0x0
        IC_OGT_SELFTEST_GUARD = 0x8
        IC_OGT_SELFTEST_GUARD_OFFSET = 3
        IC_OGT_SELFTEST_GUARD_RESET = 0x0
        IC_OGT_SELFTEST_OGT_LOW_SENSE = 0x10
        IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET = 4
        IC_OGT_SELFTEST_OGT_LOW_SENSE_RESET = 0x0
        # Definitions for System_System::IC_TIMER_STATUS
        IC_TIMER_STATUS = 0x18020c
        IC_TIMER_STATUS_IC_TIMER_STATUS = 0x7f
        IC_TIMER_STATUS_IC_TIMER_STATUS_OFFSET = 0
        IC_TIMER_STATUS_IC_TIMER_STATUS_RESET = 0x0
        # Definitions for System_System::IC_TIMER_RESET
        IC_TIMER_RESET = 0x180210
        IC_TIMER_RESET_SOFT_STOP_SGT = 0x1
        IC_TIMER_RESET_SOFT_STOP_SGT_OFFSET = 0
        IC_TIMER_RESET_SOFT_STOP_SGT_RESET = 0x0
        IC_TIMER_RESET_SOFT_STOP_CGT = 0x2
        IC_TIMER_RESET_SOFT_STOP_CGT_OFFSET = 1
        IC_TIMER_RESET_SOFT_STOP_CGT_RESET = 0x0
        IC_TIMER_RESET_SOFT_STOP_MGT = 0x4
        IC_TIMER_RESET_SOFT_STOP_MGT_OFFSET = 2
        IC_TIMER_RESET_SOFT_STOP_MGT_RESET = 0x0
        IC_TIMER_RESET_SOFT_STOP_OGTL = 0x8
        IC_TIMER_RESET_SOFT_STOP_OGTL_OFFSET = 3
        IC_TIMER_RESET_SOFT_STOP_OGTL_RESET = 0x0
        IC_TIMER_RESET_SOFT_STOP_OGTH = 0x10
        IC_TIMER_RESET_SOFT_STOP_OGTH_OFFSET = 4
        IC_TIMER_RESET_SOFT_STOP_OGTH_RESET = 0x0
        IC_TIMER_RESET_SOFT_STOP_GTRIG = 0x20
        IC_TIMER_RESET_SOFT_STOP_GTRIG_OFFSET = 5
        IC_TIMER_RESET_SOFT_STOP_GTRIG_RESET = 0x0
        IC_TIMER_RESET_NONAME = 0x40
        IC_TIMER_RESET_NONAME_OFFSET = 6
        IC_TIMER_RESET_NONAME_RESET = 0x0
        IC_TIMER_RESET_SOFT_STOP_EXTERNAL = 0x80
        IC_TIMER_RESET_SOFT_STOP_EXTERNAL_OFFSET = 7
        IC_TIMER_RESET_SOFT_STOP_EXTERNAL_RESET = 0x0
        IC_TIMER_RESET_SOFT_STOP_TMU = 0x100
        IC_TIMER_RESET_SOFT_STOP_TMU_OFFSET = 8
        IC_TIMER_RESET_SOFT_STOP_TMU_RESET = 0x0
        # Definitions for System_System::IC_MEAS_DATA_LOW
        IC_MEAS_DATA_LOW = 0x180300
        IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW = 0xffff
        IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW_OFFSET = 0
        IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW_RESET = 0x0
        # Definitions for System_System::IC_MEAS_DATA_HIGH
        IC_MEAS_DATA_HIGH = 0x180304
        IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH = 0xffff
        IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH_OFFSET = 0
        IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH_RESET = 0x0
        # Definitions for System_System::IC_ADC_IN_SELECT
        IC_ADC_IN_SELECT = 0x180308
        IC_ADC_IN_SELECT_ADC_IN_SEL0 = 0x1
        IC_ADC_IN_SELECT_ADC_IN_SEL0_OFFSET = 0
        IC_ADC_IN_SELECT_ADC_IN_SEL0_RESET = 0x0
        IC_ADC_IN_SELECT_ADC_IN_SEL1 = 0x2
        IC_ADC_IN_SELECT_ADC_IN_SEL1_OFFSET = 1
        IC_ADC_IN_SELECT_ADC_IN_SEL1_RESET = 0x0
        # Definitions for System_System::IC_FILTER_SEL
        IC_FILTER_SEL = 0x18030c
        IC_FILTER_SEL_FILTER_SEL0 = 0x1
        IC_FILTER_SEL_FILTER_SEL0_OFFSET = 0
        IC_FILTER_SEL_FILTER_SEL0_RESET = 0x0
        IC_FILTER_SEL_FILTER_SEL1 = 0x2
        IC_FILTER_SEL_FILTER_SEL1_OFFSET = 1
        IC_FILTER_SEL_FILTER_SEL1_RESET = 0x0
        # Definitions for System_System::IC_NUM_SAMPLES
        IC_NUM_SAMPLES = 0x180310
        IC_NUM_SAMPLES_IC_NUM_SAMPLES = 0xffff
        IC_NUM_SAMPLES_IC_NUM_SAMPLES_OFFSET = 0
        IC_NUM_SAMPLES_IC_NUM_SAMPLES_RESET = 0x0
        # Definitions for System_System::IC_DIGITIZER_MODE
        IC_DIGITIZER_MODE = 0x180314
        IC_DIGITIZER_MODE_BUSY = 0x1
        IC_DIGITIZER_MODE_BUSY_OFFSET = 0
        IC_DIGITIZER_MODE_BUSY_RESET = 0x0
        IC_DIGITIZER_MODE_UNDERFLOW = 0x2
        IC_DIGITIZER_MODE_UNDERFLOW_OFFSET = 1
        IC_DIGITIZER_MODE_UNDERFLOW_RESET = 0x0
        IC_DIGITIZER_MODE_OVERFLOW = 0x4
        IC_DIGITIZER_MODE_OVERFLOW_OFFSET = 2
        IC_DIGITIZER_MODE_OVERFLOW_RESET = 0x0
        IC_DIGITIZER_MODE_ADDR_RST_MODE = 0x8
        IC_DIGITIZER_MODE_ADDR_RST_MODE_OFFSET = 3
        IC_DIGITIZER_MODE_ADDR_RST_MODE_RESET = 0x0
        IC_DIGITIZER_MODE_TRIGGER_LATCH = 0x10
        IC_DIGITIZER_MODE_TRIGGER_LATCH_OFFSET = 4
        IC_DIGITIZER_MODE_TRIGGER_LATCH_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_FREQ_LOW
        IC_SAMPLE_FREQ_LOW = 0x180318
        IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW = 0xffff
        IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW_OFFSET = 0
        IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_FREQ_HIGH
        IC_SAMPLE_FREQ_HIGH = 0x18031c
        IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH = 0x7f
        IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH_OFFSET = 0
        IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_COUNT
        IC_SAMPLE_COUNT = 0x180320
        IC_SAMPLE_COUNT_IC_SAMPLE_COUNT = 0xffff
        IC_SAMPLE_COUNT_IC_SAMPLE_COUNT_OFFSET = 0
        IC_SAMPLE_COUNT_IC_SAMPLE_COUNT_RESET = 0x0
        # Definitions for System_System::IC_RESET_RAM_ADDR
        IC_RESET_RAM_ADDR = 0x180324
        IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR = 0x1
        IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR_OFFSET = 0
        IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR_RESET = 0x0
        IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR = 0x2
        IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR_OFFSET = 1
        IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR_RESET = 0x0
        IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH = 0x4
        IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH_OFFSET = 2
        IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH_RESET = 0x0
        # Definitions for System_System::IC_MEAS_RAM_ADDR
        IC_MEAS_RAM_ADDR = 0x180328
        IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR = 0x1fff
        IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_OFFSET = 0
        IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_RESET = 0x0
        IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID = 0x2000
        IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID_OFFSET = 13
        IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID_RESET = 0x0
        # Definitions for System_System::IC_DIG_RAM_POS
        IC_DIG_RAM_POS = 0x18032c
        IC_DIG_RAM_POS_IC_DIG_RAM_POS = 0x3fff
        IC_DIG_RAM_POS_IC_DIG_RAM_POS_OFFSET = 0
        IC_DIG_RAM_POS_IC_DIG_RAM_POS_RESET = 0x0
        # Definitions for System_System::IC_ADC_VALUE
        IC_ADC_VALUE = 0x180330
        IC_ADC_VALUE_IC_ADC_VALUE = 0xffff
        IC_ADC_VALUE_IC_ADC_VALUE_OFFSET = 0
        IC_ADC_VALUE_IC_ADC_VALUE_RESET = 0x0
        # Definitions for System_System::IC_ADC_TESTREG2
        IC_ADC_TESTREG2 = 0x180334
        IC_ADC_TESTREG2_IC_ADC_TESTREG2 = 0xffff
        IC_ADC_TESTREG2_IC_ADC_TESTREG2_OFFSET = 0
        IC_ADC_TESTREG2_IC_ADC_TESTREG2_RESET = 0x0
        # Definitions for System_System::IC_DA_TEST_REG
        IC_DA_TEST_REG = 0x180338
        IC_DA_TEST_REG_IC_DA_TEST_REG = 0xff
        IC_DA_TEST_REG_IC_DA_TEST_REG_OFFSET = 0
        IC_DA_TEST_REG_IC_DA_TEST_REG_RESET = 0x0
        # Definitions for System_System::IC_DIFF_AMP_RANGE
        IC_DIFF_AMP_RANGE = 0x180340
        IC_DIFF_AMP_RANGE_RANGE0 = 0x1
        IC_DIFF_AMP_RANGE_RANGE0_OFFSET = 0
        IC_DIFF_AMP_RANGE_RANGE0_RESET = 0x0
        IC_DIFF_AMP_RANGE_RANGE1 = 0x2
        IC_DIFF_AMP_RANGE_RANGE1_OFFSET = 1
        IC_DIFF_AMP_RANGE_RANGE1_RESET = 0x0
        IC_DIFF_AMP_RANGE_EXT_SEL = 0x1f
        IC_DIFF_AMP_RANGE_EXT_SEL_OFFSET = 0
        IC_DIFF_AMP_RANGE_EXT_SEL_RESET = 0x0
        IC_DIFF_AMP_RANGE_EXT_INVERT = 0x20
        IC_DIFF_AMP_RANGE_EXT_INVERT_OFFSET = 5
        IC_DIFF_AMP_RANGE_EXT_INVERT_RESET = 0x0
 
        #class VIS16_IC : #Tmu
        # Definitions for Tmu_Tmu::IC_TMU_MODE
        IC_TMU_MODE = 0x180600
        IC_TMU_MODE_TMU_MODE = 0x1
        IC_TMU_MODE_TMU_MODE_OFFSET = 0
        IC_TMU_MODE_TMU_MODE_RESET = 0x0
        IC_TMU_MODE_IC_START_POLARITY = 0x2
        IC_TMU_MODE_IC_START_POLARITY_OFFSET = 1
        IC_TMU_MODE_IC_START_POLARITY_RESET = 0x0
        IC_TMU_MODE_IC_STOP_POLARITY = 0x4
        IC_TMU_MODE_IC_STOP_POLARITY_OFFSET = 2
        IC_TMU_MODE_IC_STOP_POLARITY_RESET = 0x0
        # Definitions for Tmu_Tmu::IC_TMU_START_STOP_SEL
        IC_TMU_START_STOP_SEL = 0x180604
        IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL = 0xffff
        IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL_OFFSET = 0
        IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL_RESET = 0x0
        # Definitions for Tmu_Tmu::IC_TMU_DATA_HIGH
        IC_TMU_DATA_HIGH = 0x180608
        IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH = 0xffff
        IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH_OFFSET = 0
        IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH_RESET = 0x0
        # Definitions for Tmu_Tmu::IC_TMU_DATA_LOW
        IC_TMU_DATA_LOW = 0x18060c
        IC_TMU_DATA_LOW_IC_TMU_DATA_LOW = 0xffff
        IC_TMU_DATA_LOW_IC_TMU_DATA_LOW_OFFSET = 0
        IC_TMU_DATA_LOW_IC_TMU_DATA_LOW_RESET = 0x0
        # Definitions for Tmu_Tmu::IC_TMU_STOP_CNT
        IC_TMU_STOP_CNT = 0x180610
        IC_TMU_STOP_CNT_IC_TMU_STOP_CNT = 0xffff
        IC_TMU_STOP_CNT_IC_TMU_STOP_CNT_OFFSET = 0
        IC_TMU_STOP_CNT_IC_TMU_STOP_CNT_RESET = 0x0
 
        #class VIS16_IC : #Trigger
        # Definitions for Trigger_Trigger::IC_TRIGGER_DIR_RD
        IC_TRIGGER_DIR_RD = 0x180a00
        IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD = 0xffff
        IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD_OFFSET = 0
        IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD_RESET = 0x0
        # Definitions for Trigger_Trigger::IC_TRIGGER_MUX
        IC_TRIGGER_MUX = 0x180a40
        IC_TRIGGER_MUX_TRIGGERX_MUX = 0x7
        IC_TRIGGER_MUX_TRIGGERX_MUX_OFFSET = 0
        IC_TRIGGER_MUX_TRIGGERX_MUX_RESET = 0x0
        IC_TRIGGER_MUX_TRIGGERX_INV = 0x8
        IC_TRIGGER_MUX_TRIGGERX_INV_OFFSET = 3
        IC_TRIGGER_MUX_TRIGGERX_INV_RESET = 0x0
 
        #class VIS16_IC : #Memory
        # Definitions for Memory_Memory::IC_RAM_ADDR_4
        IC_RAM_ADDR_4 = 0x1a04a0
        IC_RAM_ADDR_4_RAM_ADDR = 0x1fff
        IC_RAM_ADDR_4_RAM_ADDR_OFFSET = 0
        IC_RAM_ADDR_4_RAM_ADDR_RESET = 0x0
        IC_RAM_ADDR_4_RAM_ACCESS_MODE = 0x6000
        IC_RAM_ADDR_4_RAM_ACCESS_MODE_OFFSET = 13
        IC_RAM_ADDR_4_RAM_ACCESS_MODE_RESET = 0x0
        IC_RAM_ADDR_4_UP_DN = 0x8000
        IC_RAM_ADDR_4_UP_DN_OFFSET = 15
        IC_RAM_ADDR_4_UP_DN_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DATA_4
        IC_RAM_DATA_4 = 0x1a04a4
        IC_RAM_DATA_4_IC_RAM_DATA = 0xffff
        IC_RAM_DATA_4_IC_RAM_DATA_OFFSET = 0
        IC_RAM_DATA_4_IC_RAM_DATA_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DATA_HIGH_4
        IC_RAM_DATA_HIGH_4 = 0x1a04a8
        IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH = 0x3
        IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH_OFFSET = 0
        IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_4
        IC_RAM_DISTRIBUTION_4 = 0x1a04ac
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK0 = 0x3
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK0_OFFSET = 0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK0_RESET = 0x0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK1 = 0xc
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK1_OFFSET = 2
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK1_RESET = 0x0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK2 = 0x30
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK2_OFFSET = 4
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK2_RESET = 0x0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK3 = 0xc0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK3_OFFSET = 6
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK3_RESET = 0x0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK4 = 0x300
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK4_OFFSET = 8
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK4_RESET = 0x0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK5 = 0xc00
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK5_OFFSET = 10
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK5_RESET = 0x0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK6 = 0x3000
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK6_OFFSET = 12
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK6_RESET = 0x0
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK7 = 0xc000
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK7_OFFSET = 14
        IC_RAM_DISTRIBUTION_4_RAM_BLOCK7_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_4
        IC_RAM_GEN_ADDR_OFS_4 = 0x1a04b0
        IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS = 0x1fff
        IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS_OFFSET = 0
        IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_4
        IC_RAM_TMU_ADDR_OFS_4 = 0x1a04b4
        IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS = 0x1fff
        IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS_OFFSET = 0
        IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS_RESET = 0x0
 
        #class VIS16_IC : #Memory
        # Definitions for Memory_Memory::IC_RAM_ADDR_8
        IC_RAM_ADDR_8 = 0x1c04a0
        IC_RAM_ADDR_8_RAM_ADDR = 0x1fff
        IC_RAM_ADDR_8_RAM_ADDR_OFFSET = 0
        IC_RAM_ADDR_8_RAM_ADDR_RESET = 0x0
        IC_RAM_ADDR_8_RAM_ACCESS_MODE = 0x6000
        IC_RAM_ADDR_8_RAM_ACCESS_MODE_OFFSET = 13
        IC_RAM_ADDR_8_RAM_ACCESS_MODE_RESET = 0x0
        IC_RAM_ADDR_8_UP_DN = 0x8000
        IC_RAM_ADDR_8_UP_DN_OFFSET = 15
        IC_RAM_ADDR_8_UP_DN_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DATA_8
        IC_RAM_DATA_8 = 0x1c04a4
        IC_RAM_DATA_8_IC_RAM_DATA = 0xffff
        IC_RAM_DATA_8_IC_RAM_DATA_OFFSET = 0
        IC_RAM_DATA_8_IC_RAM_DATA_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DATA_HIGH_8
        IC_RAM_DATA_HIGH_8 = 0x1c04a8
        IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH = 0x3
        IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH_OFFSET = 0
        IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_8
        IC_RAM_DISTRIBUTION_8 = 0x1c04ac
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK0 = 0x3
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK0_OFFSET = 0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK0_RESET = 0x0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK1 = 0xc
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK1_OFFSET = 2
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK1_RESET = 0x0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK2 = 0x30
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK2_OFFSET = 4
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK2_RESET = 0x0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK3 = 0xc0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK3_OFFSET = 6
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK3_RESET = 0x0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK4 = 0x300
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK4_OFFSET = 8
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK4_RESET = 0x0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK5 = 0xc00
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK5_OFFSET = 10
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK5_RESET = 0x0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK6 = 0x3000
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK6_OFFSET = 12
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK6_RESET = 0x0
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK7 = 0xc000
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK7_OFFSET = 14
        IC_RAM_DISTRIBUTION_8_RAM_BLOCK7_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_8
        IC_RAM_GEN_ADDR_OFS_8 = 0x1c04b0
        IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS = 0x1fff
        IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS_OFFSET = 0
        IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_8
        IC_RAM_TMU_ADDR_OFS_8 = 0x1c04b4
        IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS = 0x1fff
        IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS_OFFSET = 0
        IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS_RESET = 0x0
 
        #class VIS16_IC : #Memory
        # Definitions for Memory_Memory::IC_RAM_ADDR_12
        IC_RAM_ADDR_12 = 0x1e04a0
        IC_RAM_ADDR_12_RAM_ADDR = 0x1fff
        IC_RAM_ADDR_12_RAM_ADDR_OFFSET = 0
        IC_RAM_ADDR_12_RAM_ADDR_RESET = 0x0
        IC_RAM_ADDR_12_RAM_ACCESS_MODE = 0x6000
        IC_RAM_ADDR_12_RAM_ACCESS_MODE_OFFSET = 13
        IC_RAM_ADDR_12_RAM_ACCESS_MODE_RESET = 0x0
        IC_RAM_ADDR_12_UP_DN = 0x8000
        IC_RAM_ADDR_12_UP_DN_OFFSET = 15
        IC_RAM_ADDR_12_UP_DN_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DATA_12
        IC_RAM_DATA_12 = 0x1e04a4
        IC_RAM_DATA_12_IC_RAM_DATA = 0xffff
        IC_RAM_DATA_12_IC_RAM_DATA_OFFSET = 0
        IC_RAM_DATA_12_IC_RAM_DATA_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DATA_HIGH_12
        IC_RAM_DATA_HIGH_12 = 0x1e04a8
        IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH = 0x3
        IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH_OFFSET = 0
        IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_12
        IC_RAM_DISTRIBUTION_12 = 0x1e04ac
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK0 = 0x3
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK0_OFFSET = 0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK0_RESET = 0x0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK1 = 0xc
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK1_OFFSET = 2
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK1_RESET = 0x0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK2 = 0x30
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK2_OFFSET = 4
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK2_RESET = 0x0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK3 = 0xc0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK3_OFFSET = 6
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK3_RESET = 0x0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK4 = 0x300
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK4_OFFSET = 8
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK4_RESET = 0x0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK5 = 0xc00
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK5_OFFSET = 10
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK5_RESET = 0x0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK6 = 0x3000
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK6_OFFSET = 12
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK6_RESET = 0x0
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK7 = 0xc000
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK7_OFFSET = 14
        IC_RAM_DISTRIBUTION_12_RAM_BLOCK7_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_12
        IC_RAM_GEN_ADDR_OFS_12 = 0x1e04b0
        IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS = 0x1fff
        IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS_OFFSET = 0
        IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS_RESET = 0x0
        # Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_12
        IC_RAM_TMU_ADDR_OFS_12 = 0x1e04b4
        IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS = 0x1fff
        IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS_OFFSET = 0
        IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS_RESET = 0x0
 
        #class VIS16_IC : #System
        # Definitions for System_System::IC_PLD_VER_4
        IC_PLD_VER_4 = 0x1a0034
        IC_PLD_VER_4_IC_PLD_VER_SEL = 0x7
        IC_PLD_VER_4_IC_PLD_VER_SEL_OFFSET = 0
        IC_PLD_VER_4_IC_PLD_VER_SEL_RESET = 0x0
        IC_PLD_VER_4_IC_PLD_VER_RB = 0xffff
        IC_PLD_VER_4_IC_PLD_VER_RB_OFFSET = 0
        IC_PLD_VER_4_IC_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::IC_REG_TEST_4
        IC_REG_TEST_4 = 0x1a0038
        IC_REG_TEST_4_IC_REG_TEST = 0xffff
        IC_REG_TEST_4_IC_REG_TEST_OFFSET = 0
        IC_REG_TEST_4_IC_REG_TEST_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_RLYS_4
        IC_KELVIN_RLYS_4 = 0x1a003c
        IC_KELVIN_RLYS_4_IC_KELVIN_RLYS = 0x1
        IC_KELVIN_RLYS_4_IC_KELVIN_RLYS_OFFSET = 0
        IC_KELVIN_RLYS_4_IC_KELVIN_RLYS_RESET = 0x0
        # Definitions for System_System::IC_REG_ST_4
        IC_REG_ST_4 = 0x1a0044
        IC_REG_ST_4_IC_REG_ST = 0x3
        IC_REG_ST_4_IC_REG_ST_OFFSET = 0
        IC_REG_ST_4_IC_REG_ST_RESET = 0x0
        # Definitions for System_System::IC_CAL_HI_GUARD_4
        IC_CAL_HI_GUARD_4 = 0x1a0048
        IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD = 0x1
        IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD_OFFSET = 0
        IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD_RESET = 0x0
        # Definitions for System_System::IC_REG_SR_4
        IC_REG_SR_4 = 0x1a004c
        IC_REG_SR_4_IC_REG_SR = 0x1
        IC_REG_SR_4_IC_REG_SR_OFFSET = 0
        IC_REG_SR_4_IC_REG_SR_RESET = 0x0
        # Definitions for System_System::IC_FS_CLAMP_REG_4
        IC_FS_CLAMP_REG_4 = 0x1a0050
        IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG = 0x1
        IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG_OFFSET = 0
        IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG_RESET = 0x0
        # Definitions for System_System::IC_HI_LO_S_SHORT_4
        IC_HI_LO_S_SHORT_4 = 0x1a0054
        IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT = 0xf
        IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT_OFFSET = 0
        IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT_RESET = 0x0
        # Definitions for System_System::IC_FORCE_SECURITY_ALARM_4
        IC_FORCE_SECURITY_ALARM_4 = 0x1a0058
        IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM = 0x1
        IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM_OFFSET = 0
        IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_FORCE_ALARMS_4
        IC_FORCE_ALARMS_4 = 0x1a005c
        IC_FORCE_ALARMS_4_CLP = 0x1
        IC_FORCE_ALARMS_4_CLP_OFFSET = 0
        IC_FORCE_ALARMS_4_CLP_RESET = 0x0
        IC_FORCE_ALARMS_4_CLN = 0x2
        IC_FORCE_ALARMS_4_CLN_OFFSET = 1
        IC_FORCE_ALARMS_4_CLN_RESET = 0x0
        IC_FORCE_ALARMS_4_SNRD = 0x4
        IC_FORCE_ALARMS_4_SNRD_OFFSET = 2
        IC_FORCE_ALARMS_4_SNRD_RESET = 0x0
        IC_FORCE_ALARMS_4_TOV_AMP = 0x8
        IC_FORCE_ALARMS_4_TOV_AMP_OFFSET = 3
        IC_FORCE_ALARMS_4_TOV_AMP_RESET = 0x0
        IC_FORCE_ALARMS_4_ADC_OVERFLOW = 0x10
        IC_FORCE_ALARMS_4_ADC_OVERFLOW_OFFSET = 4
        IC_FORCE_ALARMS_4_ADC_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_4_ADC_UNDERFLOW = 0x20
        IC_FORCE_ALARMS_4_ADC_UNDERFLOW_OFFSET = 5
        IC_FORCE_ALARMS_4_ADC_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_4_SV_OVERFLOW = 0x40
        IC_FORCE_ALARMS_4_SV_OVERFLOW_OFFSET = 6
        IC_FORCE_ALARMS_4_SV_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_4_SV_UNDERFLOW = 0x80
        IC_FORCE_ALARMS_4_SV_UNDERFLOW_OFFSET = 7
        IC_FORCE_ALARMS_4_SV_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_4_CP_OVERFLOW = 0x100
        IC_FORCE_ALARMS_4_CP_OVERFLOW_OFFSET = 8
        IC_FORCE_ALARMS_4_CP_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_4_CP_UNDERFLOW = 0x200
        IC_FORCE_ALARMS_4_CP_UNDERFLOW_OFFSET = 9
        IC_FORCE_ALARMS_4_CP_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_4_CN_OVERFLOW = 0x400
        IC_FORCE_ALARMS_4_CN_OVERFLOW_OFFSET = 10
        IC_FORCE_ALARMS_4_CN_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_4_CN_UNDERFLOW = 0x800
        IC_FORCE_ALARMS_4_CN_UNDERFLOW_OFFSET = 11
        IC_FORCE_ALARMS_4_CN_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_4_SECURITY_ALARM = 0x1000
        IC_FORCE_ALARMS_4_SECURITY_ALARM_OFFSET = 12
        IC_FORCE_ALARMS_4_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_READ_ALARM_4
        IC_READ_ALARM_4 = 0x1a0060
        IC_READ_ALARM_4_CLP = 0x1
        IC_READ_ALARM_4_CLP_OFFSET = 0
        IC_READ_ALARM_4_CLP_RESET = 0x0
        IC_READ_ALARM_4_CLN = 0x2
        IC_READ_ALARM_4_CLN_OFFSET = 1
        IC_READ_ALARM_4_CLN_RESET = 0x0
        IC_READ_ALARM_4_SNRD = 0x4
        IC_READ_ALARM_4_SNRD_OFFSET = 2
        IC_READ_ALARM_4_SNRD_RESET = 0x0
        IC_READ_ALARM_4_TOV_AMP = 0x8
        IC_READ_ALARM_4_TOV_AMP_OFFSET = 3
        IC_READ_ALARM_4_TOV_AMP_RESET = 0x0
        IC_READ_ALARM_4_ADC_OVERFLOW = 0x10
        IC_READ_ALARM_4_ADC_OVERFLOW_OFFSET = 4
        IC_READ_ALARM_4_ADC_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_4_ADC_UNDERFLOW = 0x20
        IC_READ_ALARM_4_ADC_UNDERFLOW_OFFSET = 5
        IC_READ_ALARM_4_ADC_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_4_SV_OVERFLOW = 0x40
        IC_READ_ALARM_4_SV_OVERFLOW_OFFSET = 6
        IC_READ_ALARM_4_SV_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_4_SV_UNDERFLOW = 0x80
        IC_READ_ALARM_4_SV_UNDERFLOW_OFFSET = 7
        IC_READ_ALARM_4_SV_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_4_CP_OVERFLOW = 0x100
        IC_READ_ALARM_4_CP_OVERFLOW_OFFSET = 8
        IC_READ_ALARM_4_CP_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_4_CP_UNDERFLOW = 0x200
        IC_READ_ALARM_4_CP_UNDERFLOW_OFFSET = 9
        IC_READ_ALARM_4_CP_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_4_CN_OVERFLOW = 0x400
        IC_READ_ALARM_4_CN_OVERFLOW_OFFSET = 10
        IC_READ_ALARM_4_CN_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_4_CN_UNDERFLOW = 0x800
        IC_READ_ALARM_4_CN_UNDERFLOW_OFFSET = 11
        IC_READ_ALARM_4_CN_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_4_SECURITY_ALARM = 0x1000
        IC_READ_ALARM_4_SECURITY_ALARM_OFFSET = 12
        IC_READ_ALARM_4_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_READ_STORED_ALARM_4
        IC_READ_STORED_ALARM_4 = 0x1a0064
        IC_READ_STORED_ALARM_4_CLP = 0x1
        IC_READ_STORED_ALARM_4_CLP_OFFSET = 0
        IC_READ_STORED_ALARM_4_CLP_RESET = 0x0
        IC_READ_STORED_ALARM_4_CLN = 0x2
        IC_READ_STORED_ALARM_4_CLN_OFFSET = 1
        IC_READ_STORED_ALARM_4_CLN_RESET = 0x0
        IC_READ_STORED_ALARM_4_SNRD = 0x4
        IC_READ_STORED_ALARM_4_SNRD_OFFSET = 2
        IC_READ_STORED_ALARM_4_SNRD_RESET = 0x0
        IC_READ_STORED_ALARM_4_TOV_AMP = 0x8
        IC_READ_STORED_ALARM_4_TOV_AMP_OFFSET = 3
        IC_READ_STORED_ALARM_4_TOV_AMP_RESET = 0x0
        IC_READ_STORED_ALARM_4_TURNED_OFF_GATES = 0x10
        IC_READ_STORED_ALARM_4_TURNED_OFF_GATES_OFFSET = 4
        IC_READ_STORED_ALARM_4_TURNED_OFF_GATES_RESET = 0x0
        IC_READ_STORED_ALARM_4_ADC_OVERFLOW = 0x10
        IC_READ_STORED_ALARM_4_ADC_OVERFLOW_OFFSET = 4
        IC_READ_STORED_ALARM_4_ADC_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_4_ADC_UNDERFLOW = 0x20
        IC_READ_STORED_ALARM_4_ADC_UNDERFLOW_OFFSET = 5
        IC_READ_STORED_ALARM_4_ADC_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_4_SV_OVERFLOW = 0x40
        IC_READ_STORED_ALARM_4_SV_OVERFLOW_OFFSET = 6
        IC_READ_STORED_ALARM_4_SV_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_4_SV_UNDERFLOW = 0x80
        IC_READ_STORED_ALARM_4_SV_UNDERFLOW_OFFSET = 7
        IC_READ_STORED_ALARM_4_SV_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_4_CP_OVERFLOW = 0x100
        IC_READ_STORED_ALARM_4_CP_OVERFLOW_OFFSET = 8
        IC_READ_STORED_ALARM_4_CP_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_4_CP_UNDERFLOW = 0x200
        IC_READ_STORED_ALARM_4_CP_UNDERFLOW_OFFSET = 9
        IC_READ_STORED_ALARM_4_CP_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_4_CN_OVERFLOW = 0x400
        IC_READ_STORED_ALARM_4_CN_OVERFLOW_OFFSET = 10
        IC_READ_STORED_ALARM_4_CN_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_4_CN_UNDERFLOW = 0x800
        IC_READ_STORED_ALARM_4_CN_UNDERFLOW_OFFSET = 11
        IC_READ_STORED_ALARM_4_CN_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_SUM_ALARM_ENABLE_4
        IC_SUM_ALARM_ENABLE_4 = 0x1a0068
        IC_SUM_ALARM_ENABLE_4_CLP = 0x1
        IC_SUM_ALARM_ENABLE_4_CLP_OFFSET = 0
        IC_SUM_ALARM_ENABLE_4_CLP_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_CLN = 0x2
        IC_SUM_ALARM_ENABLE_4_CLN_OFFSET = 1
        IC_SUM_ALARM_ENABLE_4_CLN_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_SNRD = 0x4
        IC_SUM_ALARM_ENABLE_4_SNRD_OFFSET = 2
        IC_SUM_ALARM_ENABLE_4_SNRD_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_TOV_AMP = 0x8
        IC_SUM_ALARM_ENABLE_4_TOV_AMP_OFFSET = 3
        IC_SUM_ALARM_ENABLE_4_TOV_AMP_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW = 0x10
        IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW_OFFSET = 4
        IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW = 0x20
        IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5
        IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW = 0x40
        IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW_OFFSET = 6
        IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW = 0x80
        IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW_OFFSET = 7
        IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW = 0x100
        IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW_OFFSET = 8
        IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW = 0x200
        IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW_OFFSET = 9
        IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW = 0x400
        IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW_OFFSET = 10
        IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW = 0x800
        IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW_OFFSET = 11
        IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM = 0x1000
        IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM_OFFSET = 12
        IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_SUM_STORE_ENABLE_4
        IC_SUM_STORE_ENABLE_4 = 0x1a006c
        IC_SUM_STORE_ENABLE_4_CLP = 0x1
        IC_SUM_STORE_ENABLE_4_CLP_OFFSET = 0
        IC_SUM_STORE_ENABLE_4_CLP_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_CLN = 0x2
        IC_SUM_STORE_ENABLE_4_CLN_OFFSET = 1
        IC_SUM_STORE_ENABLE_4_CLN_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_SNRD = 0x4
        IC_SUM_STORE_ENABLE_4_SNRD_OFFSET = 2
        IC_SUM_STORE_ENABLE_4_SNRD_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_TOV_AMP = 0x8
        IC_SUM_STORE_ENABLE_4_TOV_AMP_OFFSET = 3
        IC_SUM_STORE_ENABLE_4_TOV_AMP_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW = 0x10
        IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW_OFFSET = 4
        IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW = 0x20
        IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5
        IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_SV_OVERFLOW = 0x40
        IC_SUM_STORE_ENABLE_4_SV_OVERFLOW_OFFSET = 6
        IC_SUM_STORE_ENABLE_4_SV_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW = 0x80
        IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW_OFFSET = 7
        IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_CP_OVERFLOW = 0x100
        IC_SUM_STORE_ENABLE_4_CP_OVERFLOW_OFFSET = 8
        IC_SUM_STORE_ENABLE_4_CP_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW = 0x200
        IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW_OFFSET = 9
        IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_CN_OVERFLOW = 0x400
        IC_SUM_STORE_ENABLE_4_CN_OVERFLOW_OFFSET = 10
        IC_SUM_STORE_ENABLE_4_CN_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW = 0x800
        IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW_OFFSET = 11
        IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_4_SECURITY_ALARM = 0x1000
        IC_SUM_STORE_ENABLE_4_SECURITY_ALARM_OFFSET = 12
        IC_SUM_STORE_ENABLE_4_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_STORE_ALARM_ENABLE_4
        IC_STORE_ALARM_ENABLE_4 = 0x1a0070
        IC_STORE_ALARM_ENABLE_4_CLP = 0x1
        IC_STORE_ALARM_ENABLE_4_CLP_OFFSET = 0
        IC_STORE_ALARM_ENABLE_4_CLP_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_CLN = 0x2
        IC_STORE_ALARM_ENABLE_4_CLN_OFFSET = 1
        IC_STORE_ALARM_ENABLE_4_CLN_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_SNRD = 0x4
        IC_STORE_ALARM_ENABLE_4_SNRD_OFFSET = 2
        IC_STORE_ALARM_ENABLE_4_SNRD_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_TOV_AMP = 0x8
        IC_STORE_ALARM_ENABLE_4_TOV_AMP_OFFSET = 3
        IC_STORE_ALARM_ENABLE_4_TOV_AMP_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW = 0x10
        IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW_OFFSET = 4
        IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW = 0x20
        IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5
        IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW = 0x40
        IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW_OFFSET = 6
        IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW = 0x80
        IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW_OFFSET = 7
        IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW = 0x100
        IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW_OFFSET = 8
        IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW = 0x200
        IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW_OFFSET = 9
        IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW = 0x400
        IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW_OFFSET = 10
        IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW = 0x800
        IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW_OFFSET = 11
        IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM = 0x1000
        IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM_OFFSET = 12
        IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_CLEAR_ALARMS_4
        IC_CLEAR_ALARMS_4 = 0x1a0074
        IC_CLEAR_ALARMS_4_CLEAR = 0x1
        IC_CLEAR_ALARMS_4_CLEAR_OFFSET = 0
        IC_CLEAR_ALARMS_4_CLEAR_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_TX_CNT_LO_4
        IC_SERBUS_TX_CNT_LO_4 = 0x1a0078
        IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO = 0xffff
        IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO_OFFSET = 0
        IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_TX_CNT_HI_4
        IC_SERBUS_TX_CNT_HI_4 = 0x1a007c
        IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI = 0xffff
        IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI_OFFSET = 0
        IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI_RESET = 0x0
        # Definitions for System_System::IC_I_RANGE_4
        IC_I_RANGE_4 = 0x1a0080
        IC_I_RANGE_4_IC_I_RANGE = 0x3ff
        IC_I_RANGE_4_IC_I_RANGE_OFFSET = 0
        IC_I_RANGE_4_IC_I_RANGE_RESET = 0x0
        # Definitions for System_System::IC_V_RANGE_4
        IC_V_RANGE_4 = 0x1a0084
        IC_V_RANGE_4_IC_V_RANGE = 0xf
        IC_V_RANGE_4_IC_V_RANGE_OFFSET = 0
        IC_V_RANGE_4_IC_V_RANGE_RESET = 0x0
        # Definitions for System_System::IC_HOLD_REGISTER_4
        IC_HOLD_REGISTER_4 = 0x1a0088
        IC_HOLD_REGISTER_4_SOURCE_HOLD = 0x1
        IC_HOLD_REGISTER_4_SOURCE_HOLD_OFFSET = 0
        IC_HOLD_REGISTER_4_SOURCE_HOLD_RESET = 0x0
        # Definitions for System_System::IC_MODULATION_MODE_4
        IC_MODULATION_MODE_4 = 0x1a008c
        IC_MODULATION_MODE_4_V_MODE = 0x1
        IC_MODULATION_MODE_4_V_MODE_OFFSET = 0
        IC_MODULATION_MODE_4_V_MODE_RESET = 0x0
        IC_MODULATION_MODE_4_I_MODE = 0x2
        IC_MODULATION_MODE_4_I_MODE_OFFSET = 1
        IC_MODULATION_MODE_4_I_MODE_RESET = 0x0
        # Definitions for System_System::IC_POWER_SUPPLY_4
        IC_POWER_SUPPLY_4 = 0x1a0090
        IC_POWER_SUPPLY_4_P36V_ON = 0x1
        IC_POWER_SUPPLY_4_P36V_ON_OFFSET = 0
        IC_POWER_SUPPLY_4_P36V_ON_RESET = 0x0
        IC_POWER_SUPPLY_4_P72V_ON = 0x2
        IC_POWER_SUPPLY_4_P72V_ON_OFFSET = 1
        IC_POWER_SUPPLY_4_P72V_ON_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_READ_4
        IC_KELVIN_READ_4 = 0x1a0094
        IC_KELVIN_READ_4_KEL_HI_READ = 0x1
        IC_KELVIN_READ_4_KEL_HI_READ_OFFSET = 0
        IC_KELVIN_READ_4_KEL_HI_READ_RESET = 0x0
        IC_KELVIN_READ_4_KEL_LO_READ = 0x2
        IC_KELVIN_READ_4_KEL_LO_READ_OFFSET = 1
        IC_KELVIN_READ_4_KEL_LO_READ_RESET = 0x0
        # Definitions for System_System::IC_COMP_READ_4
        IC_COMP_READ_4 = 0x1a0098
        IC_COMP_READ_4_COMP_V1 = 0x1
        IC_COMP_READ_4_COMP_V1_OFFSET = 0
        IC_COMP_READ_4_COMP_V1_RESET = 0x0
        IC_COMP_READ_4_COMP_V2 = 0x2
        IC_COMP_READ_4_COMP_V2_OFFSET = 1
        IC_COMP_READ_4_COMP_V2_RESET = 0x0
        IC_COMP_READ_4_COMP_I1 = 0x4
        IC_COMP_READ_4_COMP_I1_OFFSET = 2
        IC_COMP_READ_4_COMP_I1_RESET = 0x0
        IC_COMP_READ_4_COMP_I2 = 0x8
        IC_COMP_READ_4_COMP_I2_OFFSET = 3
        IC_COMP_READ_4_COMP_I2_RESET = 0x0
        IC_COMP_READ_4_COMP_V_HYST = 0x10
        IC_COMP_READ_4_COMP_V_HYST_OFFSET = 4
        IC_COMP_READ_4_COMP_V_HYST_RESET = 0x0
        IC_COMP_READ_4_COMP_I_HYST = 0x20
        IC_COMP_READ_4_COMP_I_HYST_OFFSET = 5
        IC_COMP_READ_4_COMP_I_HYST_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_LATCH_4
        IC_KELVIN_LATCH_4 = 0x1a009c
        IC_KELVIN_LATCH_4_KEL_HI_LATCH = 0x1
        IC_KELVIN_LATCH_4_KEL_HI_LATCH_OFFSET = 0
        IC_KELVIN_LATCH_4_KEL_HI_LATCH_RESET = 0x0
        IC_KELVIN_LATCH_4_KEL_LO_LATCH = 0x2
        IC_KELVIN_LATCH_4_KEL_LO_LATCH_OFFSET = 1
        IC_KELVIN_LATCH_4_KEL_LO_LATCH_RESET = 0x0
        # Definitions for System_System::IC_SOURCE_VALUE_DAC_4
        IC_SOURCE_VALUE_DAC_4 = 0x1a00a0
        IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC = 0xffff
        IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC_OFFSET = 0
        IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_POS_DAC_4
        IC_CLAMP_POS_DAC_4 = 0x1a00a4
        IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC = 0xffff
        IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC_OFFSET = 0
        IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_NEG_DAC_4
        IC_CLAMP_NEG_DAC_4 = 0x1a00a8
        IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC = 0xffff
        IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC_OFFSET = 0
        IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC_RESET = 0x0
        # Definitions for System_System::IC_SOURCE_VALUE_TARGET_4
        IC_SOURCE_VALUE_TARGET_4 = 0x1a00b0
        IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET = 0xffff
        IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET_OFFSET = 0
        IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_POS_TARGET_4
        IC_CLAMP_POS_TARGET_4 = 0x1a00b4
        IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET = 0xffff
        IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET_OFFSET = 0
        IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_NEG_TARGET_4
        IC_CLAMP_NEG_TARGET_4 = 0x1a00b8
        IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET = 0xffff
        IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET_OFFSET = 0
        IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_RX_CNT_LO_4
        IC_SERBUS_RX_CNT_LO_4 = 0x1a00e0
        IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO = 0xffff
        IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO_OFFSET = 0
        IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_RX_CNT_HI_4
        IC_SERBUS_RX_CNT_HI_4 = 0x1a00e4
        IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI = 0xffff
        IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI_OFFSET = 0
        IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI_RESET = 0x0
        # Definitions for System_System::IC_PLD_BUILD_4
        IC_PLD_BUILD_4 = 0x1a00ec
        IC_PLD_BUILD_4_IC_PLD_BUILD = 0xffff
        IC_PLD_BUILD_4_IC_PLD_BUILD_OFFSET = 0
        IC_PLD_BUILD_4_IC_PLD_BUILD_RESET = 0x0
        # Definitions for System_System::IC_SV_OUT_OF_RANGE_4
        IC_SV_OUT_OF_RANGE_4 = 0x1a00f0
        IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW = 0x1
        IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW_OFFSET = 0
        IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW_RESET = 0x0
        IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW = 0x2
        IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW_OFFSET = 1
        IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_SV_OUT_4
        IC_SV_OUT_4 = 0x1a00f4
        IC_SV_OUT_4_IC_SV_OUT = 0xffff
        IC_SV_OUT_4_IC_SV_OUT_OFFSET = 0
        IC_SV_OUT_4_IC_SV_OUT_RESET = 0x0
        # Definitions for System_System::IC_CL_OUT_OF_RANGE_4
        IC_CL_OUT_OF_RANGE_4 = 0x1a00f8
        IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW = 0x1
        IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW_OFFSET = 0
        IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW = 0x2
        IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW_OFFSET = 1
        IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW = 0x4
        IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW_OFFSET = 2
        IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW = 0x8
        IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW_OFFSET = 3
        IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_CL_OUT_4
        IC_CL_OUT_4 = 0x1a00fc
        IC_CL_OUT_4_IC_CL_OUT = 0xffff
        IC_CL_OUT_4_IC_CL_OUT_OFFSET = 0
        IC_CL_OUT_4_IC_CL_OUT_RESET = 0x0
        # Definitions for System_System::IC_SOFT_TRIGGER_4
        IC_SOFT_TRIGGER_4 = 0x1a0200
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT = 0x1
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT_OFFSET = 0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT_RESET = 0x0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT = 0x2
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT_OFFSET = 1
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT_RESET = 0x0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT = 0x4
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT_OFFSET = 2
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT_RESET = 0x0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL = 0x8
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL_OFFSET = 3
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL_RESET = 0x0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH = 0x10
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH_OFFSET = 4
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH_RESET = 0x0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG = 0x20
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG_OFFSET = 5
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG_RESET = 0x0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG = 0x40
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG_OFFSET = 6
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG_RESET = 0x0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL = 0x80
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL_OFFSET = 7
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL_RESET = 0x0
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU = 0x100
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU_OFFSET = 8
        IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU_RESET = 0x0
        # Definitions for System_System::IC_SOFT_STOP_4
        IC_SOFT_STOP_4 = 0x1a0204
        IC_SOFT_STOP_4_SOFT_STOP_SGT = 0x1
        IC_SOFT_STOP_4_SOFT_STOP_SGT_OFFSET = 0
        IC_SOFT_STOP_4_SOFT_STOP_SGT_RESET = 0x0
        IC_SOFT_STOP_4_SOFT_STOP_CGT = 0x2
        IC_SOFT_STOP_4_SOFT_STOP_CGT_OFFSET = 1
        IC_SOFT_STOP_4_SOFT_STOP_CGT_RESET = 0x0
        IC_SOFT_STOP_4_SOFT_STOP_MGT = 0x4
        IC_SOFT_STOP_4_SOFT_STOP_MGT_OFFSET = 2
        IC_SOFT_STOP_4_SOFT_STOP_MGT_RESET = 0x0
        IC_SOFT_STOP_4_SOFT_STOP_OGTL = 0x8
        IC_SOFT_STOP_4_SOFT_STOP_OGTL_OFFSET = 3
        IC_SOFT_STOP_4_SOFT_STOP_OGTL_RESET = 0x0
        IC_SOFT_STOP_4_SOFT_STOP_OGTH = 0x10
        IC_SOFT_STOP_4_SOFT_STOP_OGTH_OFFSET = 4
        IC_SOFT_STOP_4_SOFT_STOP_OGTH_RESET = 0x0
        IC_SOFT_STOP_4_SOFT_STOP_GTRIG = 0x20
        IC_SOFT_STOP_4_SOFT_STOP_GTRIG_OFFSET = 5
        IC_SOFT_STOP_4_SOFT_STOP_GTRIG_RESET = 0x0
        IC_SOFT_STOP_4_SOFT_STOP_RES = 0x40
        IC_SOFT_STOP_4_SOFT_STOP_RES_OFFSET = 6
        IC_SOFT_STOP_4_SOFT_STOP_RES_RESET = 0x0
        IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL = 0x80
        IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL_OFFSET = 7
        IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL_RESET = 0x0
        IC_SOFT_STOP_4_SOFT_STOP_TMU = 0x100
        IC_SOFT_STOP_4_SOFT_STOP_TMU_OFFSET = 8
        IC_SOFT_STOP_4_SOFT_STOP_TMU_RESET = 0x0
        # Definitions for System_System::IC_OGT_SELFTEST_4
        IC_OGT_SELFTEST_4 = 0x1a0208
        IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA = 0x1
        IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA_OFFSET = 0
        IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA_RESET = 0x0
        IC_OGT_SELFTEST_4_OGT_HIGH_FORCE = 0x2
        IC_OGT_SELFTEST_4_OGT_HIGH_FORCE_OFFSET = 1
        IC_OGT_SELFTEST_4_OGT_HIGH_FORCE_RESET = 0x0
        IC_OGT_SELFTEST_4_OGT_HIGH_SENSE = 0x4
        IC_OGT_SELFTEST_4_OGT_HIGH_SENSE_OFFSET = 2
        IC_OGT_SELFTEST_4_OGT_HIGH_SENSE_RESET = 0x0
        IC_OGT_SELFTEST_4_GUARD = 0x8
        IC_OGT_SELFTEST_4_GUARD_OFFSET = 3
        IC_OGT_SELFTEST_4_GUARD_RESET = 0x0
        IC_OGT_SELFTEST_4_OGT_LOW_SENSE = 0x10
        IC_OGT_SELFTEST_4_OGT_LOW_SENSE_OFFSET = 4
        IC_OGT_SELFTEST_4_OGT_LOW_SENSE_RESET = 0x0
        # Definitions for System_System::IC_TIMER_STATUS_4
        IC_TIMER_STATUS_4 = 0x1a020c
        IC_TIMER_STATUS_4_IC_TIMER_STATUS = 0x7f
        IC_TIMER_STATUS_4_IC_TIMER_STATUS_OFFSET = 0
        IC_TIMER_STATUS_4_IC_TIMER_STATUS_RESET = 0x0
        # Definitions for System_System::IC_TIMER_RESET_4
        IC_TIMER_RESET_4 = 0x1a0210
        IC_TIMER_RESET_4_SOFT_STOP_SGT = 0x1
        IC_TIMER_RESET_4_SOFT_STOP_SGT_OFFSET = 0
        IC_TIMER_RESET_4_SOFT_STOP_SGT_RESET = 0x0
        IC_TIMER_RESET_4_SOFT_STOP_CGT = 0x2
        IC_TIMER_RESET_4_SOFT_STOP_CGT_OFFSET = 1
        IC_TIMER_RESET_4_SOFT_STOP_CGT_RESET = 0x0
        IC_TIMER_RESET_4_SOFT_STOP_MGT = 0x4
        IC_TIMER_RESET_4_SOFT_STOP_MGT_OFFSET = 2
        IC_TIMER_RESET_4_SOFT_STOP_MGT_RESET = 0x0
        IC_TIMER_RESET_4_SOFT_STOP_OGTL = 0x8
        IC_TIMER_RESET_4_SOFT_STOP_OGTL_OFFSET = 3
        IC_TIMER_RESET_4_SOFT_STOP_OGTL_RESET = 0x0
        IC_TIMER_RESET_4_SOFT_STOP_OGTH = 0x10
        IC_TIMER_RESET_4_SOFT_STOP_OGTH_OFFSET = 4
        IC_TIMER_RESET_4_SOFT_STOP_OGTH_RESET = 0x0
        IC_TIMER_RESET_4_SOFT_STOP_GTRIG = 0x20
        IC_TIMER_RESET_4_SOFT_STOP_GTRIG_OFFSET = 5
        IC_TIMER_RESET_4_SOFT_STOP_GTRIG_RESET = 0x0
        IC_TIMER_RESET_4_NONAME = 0x40
        IC_TIMER_RESET_4_NONAME_OFFSET = 6
        IC_TIMER_RESET_4_NONAME_RESET = 0x0
        IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL = 0x80
        IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL_OFFSET = 7
        IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL_RESET = 0x0
        IC_TIMER_RESET_4_SOFT_STOP_TMU = 0x100
        IC_TIMER_RESET_4_SOFT_STOP_TMU_OFFSET = 8
        IC_TIMER_RESET_4_SOFT_STOP_TMU_RESET = 0x0
        # Definitions for System_System::IC_MEAS_DATA_LOW_4
        IC_MEAS_DATA_LOW_4 = 0x1a0300
        IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW = 0xffff
        IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW_OFFSET = 0
        IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW_RESET = 0x0
        # Definitions for System_System::IC_MEAS_DATA_HIGH_4
        IC_MEAS_DATA_HIGH_4 = 0x1a0304
        IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH = 0xffff
        IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH_OFFSET = 0
        IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH_RESET = 0x0
        # Definitions for System_System::IC_ADC_IN_SELECT_4
        IC_ADC_IN_SELECT_4 = 0x1a0308
        IC_ADC_IN_SELECT_4_ADC_IN_SEL0 = 0x1
        IC_ADC_IN_SELECT_4_ADC_IN_SEL0_OFFSET = 0
        IC_ADC_IN_SELECT_4_ADC_IN_SEL0_RESET = 0x0
        IC_ADC_IN_SELECT_4_ADC_IN_SEL1 = 0x2
        IC_ADC_IN_SELECT_4_ADC_IN_SEL1_OFFSET = 1
        IC_ADC_IN_SELECT_4_ADC_IN_SEL1_RESET = 0x0
        # Definitions for System_System::IC_FILTER_SEL_4
        IC_FILTER_SEL_4 = 0x1a030c
        IC_FILTER_SEL_4_FILTER_SEL0 = 0x1
        IC_FILTER_SEL_4_FILTER_SEL0_OFFSET = 0
        IC_FILTER_SEL_4_FILTER_SEL0_RESET = 0x0
        IC_FILTER_SEL_4_FILTER_SEL1 = 0x2
        IC_FILTER_SEL_4_FILTER_SEL1_OFFSET = 1
        IC_FILTER_SEL_4_FILTER_SEL1_RESET = 0x0
        # Definitions for System_System::IC_NUM_SAMPLES_4
        IC_NUM_SAMPLES_4 = 0x1a0310
        IC_NUM_SAMPLES_4_IC_NUM_SAMPLES = 0xffff
        IC_NUM_SAMPLES_4_IC_NUM_SAMPLES_OFFSET = 0
        IC_NUM_SAMPLES_4_IC_NUM_SAMPLES_RESET = 0x0
        # Definitions for System_System::IC_DIGITIZER_MODE_4
        IC_DIGITIZER_MODE_4 = 0x1a0314
        IC_DIGITIZER_MODE_4_BUSY = 0x1
        IC_DIGITIZER_MODE_4_BUSY_OFFSET = 0
        IC_DIGITIZER_MODE_4_BUSY_RESET = 0x0
        IC_DIGITIZER_MODE_4_UNDERFLOW = 0x2
        IC_DIGITIZER_MODE_4_UNDERFLOW_OFFSET = 1
        IC_DIGITIZER_MODE_4_UNDERFLOW_RESET = 0x0
        IC_DIGITIZER_MODE_4_OVERFLOW = 0x4
        IC_DIGITIZER_MODE_4_OVERFLOW_OFFSET = 2
        IC_DIGITIZER_MODE_4_OVERFLOW_RESET = 0x0
        IC_DIGITIZER_MODE_4_ADDR_RST_MODE = 0x8
        IC_DIGITIZER_MODE_4_ADDR_RST_MODE_OFFSET = 3
        IC_DIGITIZER_MODE_4_ADDR_RST_MODE_RESET = 0x0
        IC_DIGITIZER_MODE_4_TRIGGER_LATCH = 0x10
        IC_DIGITIZER_MODE_4_TRIGGER_LATCH_OFFSET = 4
        IC_DIGITIZER_MODE_4_TRIGGER_LATCH_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_FREQ_LOW_4
        IC_SAMPLE_FREQ_LOW_4 = 0x1a0318
        IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW = 0xffff
        IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW_OFFSET = 0
        IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_FREQ_HIGH_4
        IC_SAMPLE_FREQ_HIGH_4 = 0x1a031c
        IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH = 0x7f
        IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH_OFFSET = 0
        IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_COUNT_4
        IC_SAMPLE_COUNT_4 = 0x1a0320
        IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT = 0xffff
        IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT_OFFSET = 0
        IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT_RESET = 0x0
        # Definitions for System_System::IC_RESET_RAM_ADDR_4
        IC_RESET_RAM_ADDR_4 = 0x1a0324
        IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR = 0x1
        IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR_OFFSET = 0
        IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR_RESET = 0x0
        IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR = 0x2
        IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR_OFFSET = 1
        IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR_RESET = 0x0
        IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH = 0x4
        IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH_OFFSET = 2
        IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH_RESET = 0x0
        # Definitions for System_System::IC_MEAS_RAM_ADDR_4
        IC_MEAS_RAM_ADDR_4 = 0x1a0328
        IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR = 0x1fff
        IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_OFFSET = 0
        IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_RESET = 0x0
        IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID = 0x2000
        IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID_OFFSET = 13
        IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID_RESET = 0x0
        # Definitions for System_System::IC_DIG_RAM_POS_4
        IC_DIG_RAM_POS_4 = 0x1a032c
        IC_DIG_RAM_POS_4_IC_DIG_RAM_POS = 0x3fff
        IC_DIG_RAM_POS_4_IC_DIG_RAM_POS_OFFSET = 0
        IC_DIG_RAM_POS_4_IC_DIG_RAM_POS_RESET = 0x0
        # Definitions for System_System::IC_ADC_VALUE_4
        IC_ADC_VALUE_4 = 0x1a0330
        IC_ADC_VALUE_4_IC_ADC_VALUE = 0xffff
        IC_ADC_VALUE_4_IC_ADC_VALUE_OFFSET = 0
        IC_ADC_VALUE_4_IC_ADC_VALUE_RESET = 0x0
        # Definitions for System_System::IC_ADC_TESTREG2_4
        IC_ADC_TESTREG2_4 = 0x1a0334
        IC_ADC_TESTREG2_4_IC_ADC_TESTREG2 = 0xffff
        IC_ADC_TESTREG2_4_IC_ADC_TESTREG2_OFFSET = 0
        IC_ADC_TESTREG2_4_IC_ADC_TESTREG2_RESET = 0x0
        # Definitions for System_System::IC_DA_TEST_REG_4
        IC_DA_TEST_REG_4 = 0x1a0338
        IC_DA_TEST_REG_4_IC_DA_TEST_REG = 0xff
        IC_DA_TEST_REG_4_IC_DA_TEST_REG_OFFSET = 0
        IC_DA_TEST_REG_4_IC_DA_TEST_REG_RESET = 0x0
        # Definitions for System_System::IC_DIFF_AMP_RANGE_4
        IC_DIFF_AMP_RANGE_4 = 0x1a0340
        IC_DIFF_AMP_RANGE_4_RANGE0 = 0x1
        IC_DIFF_AMP_RANGE_4_RANGE0_OFFSET = 0
        IC_DIFF_AMP_RANGE_4_RANGE0_RESET = 0x0
        IC_DIFF_AMP_RANGE_4_RANGE1 = 0x2
        IC_DIFF_AMP_RANGE_4_RANGE1_OFFSET = 1
        IC_DIFF_AMP_RANGE_4_RANGE1_RESET = 0x0
        IC_DIFF_AMP_RANGE_4_EXT_SEL = 0x1f
        IC_DIFF_AMP_RANGE_4_EXT_SEL_OFFSET = 0
        IC_DIFF_AMP_RANGE_4_EXT_SEL_RESET = 0x0
        IC_DIFF_AMP_RANGE_4_EXT_INVERT = 0x20
        IC_DIFF_AMP_RANGE_4_EXT_INVERT_OFFSET = 5
        IC_DIFF_AMP_RANGE_4_EXT_INVERT_RESET = 0x0
 
        #class VIS16_IC : #System
        # Definitions for System_System::IC_PLD_VER_8
        IC_PLD_VER_8 = 0x1c0034
        IC_PLD_VER_8_IC_PLD_VER_SEL = 0x7
        IC_PLD_VER_8_IC_PLD_VER_SEL_OFFSET = 0
        IC_PLD_VER_8_IC_PLD_VER_SEL_RESET = 0x0
        IC_PLD_VER_8_IC_PLD_VER_RB = 0xffff
        IC_PLD_VER_8_IC_PLD_VER_RB_OFFSET = 0
        IC_PLD_VER_8_IC_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::IC_REG_TEST_8
        IC_REG_TEST_8 = 0x1c0038
        IC_REG_TEST_8_IC_REG_TEST = 0xffff
        IC_REG_TEST_8_IC_REG_TEST_OFFSET = 0
        IC_REG_TEST_8_IC_REG_TEST_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_RLYS_8
        IC_KELVIN_RLYS_8 = 0x1c003c
        IC_KELVIN_RLYS_8_IC_KELVIN_RLYS = 0x1
        IC_KELVIN_RLYS_8_IC_KELVIN_RLYS_OFFSET = 0
        IC_KELVIN_RLYS_8_IC_KELVIN_RLYS_RESET = 0x0
        # Definitions for System_System::IC_REG_ST_8
        IC_REG_ST_8 = 0x1c0044
        IC_REG_ST_8_IC_REG_ST = 0x3
        IC_REG_ST_8_IC_REG_ST_OFFSET = 0
        IC_REG_ST_8_IC_REG_ST_RESET = 0x0
        # Definitions for System_System::IC_CAL_HI_GUARD_8
        IC_CAL_HI_GUARD_8 = 0x1c0048
        IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD = 0x1
        IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD_OFFSET = 0
        IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD_RESET = 0x0
        # Definitions for System_System::IC_REG_SR_8
        IC_REG_SR_8 = 0x1c004c
        IC_REG_SR_8_IC_REG_SR = 0x1
        IC_REG_SR_8_IC_REG_SR_OFFSET = 0
        IC_REG_SR_8_IC_REG_SR_RESET = 0x0
        # Definitions for System_System::IC_FS_CLAMP_REG_8
        IC_FS_CLAMP_REG_8 = 0x1c0050
        IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG = 0x1
        IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG_OFFSET = 0
        IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG_RESET = 0x0
        # Definitions for System_System::IC_HI_LO_S_SHORT_8
        IC_HI_LO_S_SHORT_8 = 0x1c0054
        IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT = 0xf
        IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT_OFFSET = 0
        IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT_RESET = 0x0
        # Definitions for System_System::IC_FORCE_SECURITY_ALARM_8
        IC_FORCE_SECURITY_ALARM_8 = 0x1c0058
        IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM = 0x1
        IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM_OFFSET = 0
        IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_FORCE_ALARMS_8
        IC_FORCE_ALARMS_8 = 0x1c005c
        IC_FORCE_ALARMS_8_CLP = 0x1
        IC_FORCE_ALARMS_8_CLP_OFFSET = 0
        IC_FORCE_ALARMS_8_CLP_RESET = 0x0
        IC_FORCE_ALARMS_8_CLN = 0x2
        IC_FORCE_ALARMS_8_CLN_OFFSET = 1
        IC_FORCE_ALARMS_8_CLN_RESET = 0x0
        IC_FORCE_ALARMS_8_SNRD = 0x4
        IC_FORCE_ALARMS_8_SNRD_OFFSET = 2
        IC_FORCE_ALARMS_8_SNRD_RESET = 0x0
        IC_FORCE_ALARMS_8_TOV_AMP = 0x8
        IC_FORCE_ALARMS_8_TOV_AMP_OFFSET = 3
        IC_FORCE_ALARMS_8_TOV_AMP_RESET = 0x0
        IC_FORCE_ALARMS_8_ADC_OVERFLOW = 0x10
        IC_FORCE_ALARMS_8_ADC_OVERFLOW_OFFSET = 4
        IC_FORCE_ALARMS_8_ADC_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_8_ADC_UNDERFLOW = 0x20
        IC_FORCE_ALARMS_8_ADC_UNDERFLOW_OFFSET = 5
        IC_FORCE_ALARMS_8_ADC_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_8_SV_OVERFLOW = 0x40
        IC_FORCE_ALARMS_8_SV_OVERFLOW_OFFSET = 6
        IC_FORCE_ALARMS_8_SV_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_8_SV_UNDERFLOW = 0x80
        IC_FORCE_ALARMS_8_SV_UNDERFLOW_OFFSET = 7
        IC_FORCE_ALARMS_8_SV_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_8_CP_OVERFLOW = 0x100
        IC_FORCE_ALARMS_8_CP_OVERFLOW_OFFSET = 8
        IC_FORCE_ALARMS_8_CP_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_8_CP_UNDERFLOW = 0x200
        IC_FORCE_ALARMS_8_CP_UNDERFLOW_OFFSET = 9
        IC_FORCE_ALARMS_8_CP_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_8_CN_OVERFLOW = 0x400
        IC_FORCE_ALARMS_8_CN_OVERFLOW_OFFSET = 10
        IC_FORCE_ALARMS_8_CN_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_8_CN_UNDERFLOW = 0x800
        IC_FORCE_ALARMS_8_CN_UNDERFLOW_OFFSET = 11
        IC_FORCE_ALARMS_8_CN_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_8_SECURITY_ALARM = 0x1000
        IC_FORCE_ALARMS_8_SECURITY_ALARM_OFFSET = 12
        IC_FORCE_ALARMS_8_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_READ_ALARM_8
        IC_READ_ALARM_8 = 0x1c0060
        IC_READ_ALARM_8_CLP = 0x1
        IC_READ_ALARM_8_CLP_OFFSET = 0
        IC_READ_ALARM_8_CLP_RESET = 0x0
        IC_READ_ALARM_8_CLN = 0x2
        IC_READ_ALARM_8_CLN_OFFSET = 1
        IC_READ_ALARM_8_CLN_RESET = 0x0
        IC_READ_ALARM_8_SNRD = 0x4
        IC_READ_ALARM_8_SNRD_OFFSET = 2
        IC_READ_ALARM_8_SNRD_RESET = 0x0
        IC_READ_ALARM_8_TOV_AMP = 0x8
        IC_READ_ALARM_8_TOV_AMP_OFFSET = 3
        IC_READ_ALARM_8_TOV_AMP_RESET = 0x0
        IC_READ_ALARM_8_ADC_OVERFLOW = 0x10
        IC_READ_ALARM_8_ADC_OVERFLOW_OFFSET = 4
        IC_READ_ALARM_8_ADC_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_8_ADC_UNDERFLOW = 0x20
        IC_READ_ALARM_8_ADC_UNDERFLOW_OFFSET = 5
        IC_READ_ALARM_8_ADC_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_8_SV_OVERFLOW = 0x40
        IC_READ_ALARM_8_SV_OVERFLOW_OFFSET = 6
        IC_READ_ALARM_8_SV_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_8_SV_UNDERFLOW = 0x80
        IC_READ_ALARM_8_SV_UNDERFLOW_OFFSET = 7
        IC_READ_ALARM_8_SV_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_8_CP_OVERFLOW = 0x100
        IC_READ_ALARM_8_CP_OVERFLOW_OFFSET = 8
        IC_READ_ALARM_8_CP_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_8_CP_UNDERFLOW = 0x200
        IC_READ_ALARM_8_CP_UNDERFLOW_OFFSET = 9
        IC_READ_ALARM_8_CP_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_8_CN_OVERFLOW = 0x400
        IC_READ_ALARM_8_CN_OVERFLOW_OFFSET = 10
        IC_READ_ALARM_8_CN_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_8_CN_UNDERFLOW = 0x800
        IC_READ_ALARM_8_CN_UNDERFLOW_OFFSET = 11
        IC_READ_ALARM_8_CN_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_8_SECURITY_ALARM = 0x1000
        IC_READ_ALARM_8_SECURITY_ALARM_OFFSET = 12
        IC_READ_ALARM_8_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_READ_STORED_ALARM_8
        IC_READ_STORED_ALARM_8 = 0x1c0064
        IC_READ_STORED_ALARM_8_CLP = 0x1
        IC_READ_STORED_ALARM_8_CLP_OFFSET = 0
        IC_READ_STORED_ALARM_8_CLP_RESET = 0x0
        IC_READ_STORED_ALARM_8_CLN = 0x2
        IC_READ_STORED_ALARM_8_CLN_OFFSET = 1
        IC_READ_STORED_ALARM_8_CLN_RESET = 0x0
        IC_READ_STORED_ALARM_8_SNRD = 0x4
        IC_READ_STORED_ALARM_8_SNRD_OFFSET = 2
        IC_READ_STORED_ALARM_8_SNRD_RESET = 0x0
        IC_READ_STORED_ALARM_8_TOV_AMP = 0x8
        IC_READ_STORED_ALARM_8_TOV_AMP_OFFSET = 3
        IC_READ_STORED_ALARM_8_TOV_AMP_RESET = 0x0
        IC_READ_STORED_ALARM_8_TURNED_OFF_GATES = 0x10
        IC_READ_STORED_ALARM_8_TURNED_OFF_GATES_OFFSET = 4
        IC_READ_STORED_ALARM_8_TURNED_OFF_GATES_RESET = 0x0
        IC_READ_STORED_ALARM_8_ADC_OVERFLOW = 0x10
        IC_READ_STORED_ALARM_8_ADC_OVERFLOW_OFFSET = 4
        IC_READ_STORED_ALARM_8_ADC_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_8_ADC_UNDERFLOW = 0x20
        IC_READ_STORED_ALARM_8_ADC_UNDERFLOW_OFFSET = 5
        IC_READ_STORED_ALARM_8_ADC_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_8_SV_OVERFLOW = 0x40
        IC_READ_STORED_ALARM_8_SV_OVERFLOW_OFFSET = 6
        IC_READ_STORED_ALARM_8_SV_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_8_SV_UNDERFLOW = 0x80
        IC_READ_STORED_ALARM_8_SV_UNDERFLOW_OFFSET = 7
        IC_READ_STORED_ALARM_8_SV_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_8_CP_OVERFLOW = 0x100
        IC_READ_STORED_ALARM_8_CP_OVERFLOW_OFFSET = 8
        IC_READ_STORED_ALARM_8_CP_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_8_CP_UNDERFLOW = 0x200
        IC_READ_STORED_ALARM_8_CP_UNDERFLOW_OFFSET = 9
        IC_READ_STORED_ALARM_8_CP_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_8_CN_OVERFLOW = 0x400
        IC_READ_STORED_ALARM_8_CN_OVERFLOW_OFFSET = 10
        IC_READ_STORED_ALARM_8_CN_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_8_CN_UNDERFLOW = 0x800
        IC_READ_STORED_ALARM_8_CN_UNDERFLOW_OFFSET = 11
        IC_READ_STORED_ALARM_8_CN_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_SUM_ALARM_ENABLE_8
        IC_SUM_ALARM_ENABLE_8 = 0x1c0068
        IC_SUM_ALARM_ENABLE_8_CLP = 0x1
        IC_SUM_ALARM_ENABLE_8_CLP_OFFSET = 0
        IC_SUM_ALARM_ENABLE_8_CLP_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_CLN = 0x2
        IC_SUM_ALARM_ENABLE_8_CLN_OFFSET = 1
        IC_SUM_ALARM_ENABLE_8_CLN_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_SNRD = 0x4
        IC_SUM_ALARM_ENABLE_8_SNRD_OFFSET = 2
        IC_SUM_ALARM_ENABLE_8_SNRD_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_TOV_AMP = 0x8
        IC_SUM_ALARM_ENABLE_8_TOV_AMP_OFFSET = 3
        IC_SUM_ALARM_ENABLE_8_TOV_AMP_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW = 0x10
        IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW_OFFSET = 4
        IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW = 0x20
        IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5
        IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW = 0x40
        IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW_OFFSET = 6
        IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW = 0x80
        IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW_OFFSET = 7
        IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW = 0x100
        IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW_OFFSET = 8
        IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW = 0x200
        IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW_OFFSET = 9
        IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW = 0x400
        IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW_OFFSET = 10
        IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW = 0x800
        IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW_OFFSET = 11
        IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM = 0x1000
        IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM_OFFSET = 12
        IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_SUM_STORE_ENABLE_8
        IC_SUM_STORE_ENABLE_8 = 0x1c006c
        IC_SUM_STORE_ENABLE_8_CLP = 0x1
        IC_SUM_STORE_ENABLE_8_CLP_OFFSET = 0
        IC_SUM_STORE_ENABLE_8_CLP_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_CLN = 0x2
        IC_SUM_STORE_ENABLE_8_CLN_OFFSET = 1
        IC_SUM_STORE_ENABLE_8_CLN_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_SNRD = 0x4
        IC_SUM_STORE_ENABLE_8_SNRD_OFFSET = 2
        IC_SUM_STORE_ENABLE_8_SNRD_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_TOV_AMP = 0x8
        IC_SUM_STORE_ENABLE_8_TOV_AMP_OFFSET = 3
        IC_SUM_STORE_ENABLE_8_TOV_AMP_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW = 0x10
        IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW_OFFSET = 4
        IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW = 0x20
        IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5
        IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_SV_OVERFLOW = 0x40
        IC_SUM_STORE_ENABLE_8_SV_OVERFLOW_OFFSET = 6
        IC_SUM_STORE_ENABLE_8_SV_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW = 0x80
        IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW_OFFSET = 7
        IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_CP_OVERFLOW = 0x100
        IC_SUM_STORE_ENABLE_8_CP_OVERFLOW_OFFSET = 8
        IC_SUM_STORE_ENABLE_8_CP_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW = 0x200
        IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW_OFFSET = 9
        IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_CN_OVERFLOW = 0x400
        IC_SUM_STORE_ENABLE_8_CN_OVERFLOW_OFFSET = 10
        IC_SUM_STORE_ENABLE_8_CN_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW = 0x800
        IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW_OFFSET = 11
        IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_8_SECURITY_ALARM = 0x1000
        IC_SUM_STORE_ENABLE_8_SECURITY_ALARM_OFFSET = 12
        IC_SUM_STORE_ENABLE_8_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_STORE_ALARM_ENABLE_8
        IC_STORE_ALARM_ENABLE_8 = 0x1c0070
        IC_STORE_ALARM_ENABLE_8_CLP = 0x1
        IC_STORE_ALARM_ENABLE_8_CLP_OFFSET = 0
        IC_STORE_ALARM_ENABLE_8_CLP_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_CLN = 0x2
        IC_STORE_ALARM_ENABLE_8_CLN_OFFSET = 1
        IC_STORE_ALARM_ENABLE_8_CLN_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_SNRD = 0x4
        IC_STORE_ALARM_ENABLE_8_SNRD_OFFSET = 2
        IC_STORE_ALARM_ENABLE_8_SNRD_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_TOV_AMP = 0x8
        IC_STORE_ALARM_ENABLE_8_TOV_AMP_OFFSET = 3
        IC_STORE_ALARM_ENABLE_8_TOV_AMP_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW = 0x10
        IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW_OFFSET = 4
        IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW = 0x20
        IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5
        IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW = 0x40
        IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW_OFFSET = 6
        IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW = 0x80
        IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW_OFFSET = 7
        IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW = 0x100
        IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW_OFFSET = 8
        IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW = 0x200
        IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW_OFFSET = 9
        IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW = 0x400
        IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW_OFFSET = 10
        IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW = 0x800
        IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW_OFFSET = 11
        IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM = 0x1000
        IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM_OFFSET = 12
        IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_CLEAR_ALARMS_8
        IC_CLEAR_ALARMS_8 = 0x1c0074
        IC_CLEAR_ALARMS_8_CLEAR = 0x1
        IC_CLEAR_ALARMS_8_CLEAR_OFFSET = 0
        IC_CLEAR_ALARMS_8_CLEAR_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_TX_CNT_LO_8
        IC_SERBUS_TX_CNT_LO_8 = 0x1c0078
        IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO = 0xffff
        IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO_OFFSET = 0
        IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_TX_CNT_HI_8
        IC_SERBUS_TX_CNT_HI_8 = 0x1c007c
        IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI = 0xffff
        IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI_OFFSET = 0
        IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI_RESET = 0x0
        # Definitions for System_System::IC_I_RANGE_8
        IC_I_RANGE_8 = 0x1c0080
        IC_I_RANGE_8_IC_I_RANGE = 0x3ff
        IC_I_RANGE_8_IC_I_RANGE_OFFSET = 0
        IC_I_RANGE_8_IC_I_RANGE_RESET = 0x0
        # Definitions for System_System::IC_V_RANGE_8
        IC_V_RANGE_8 = 0x1c0084
        IC_V_RANGE_8_IC_V_RANGE = 0xf
        IC_V_RANGE_8_IC_V_RANGE_OFFSET = 0
        IC_V_RANGE_8_IC_V_RANGE_RESET = 0x0
        # Definitions for System_System::IC_HOLD_REGISTER_8
        IC_HOLD_REGISTER_8 = 0x1c0088
        IC_HOLD_REGISTER_8_SOURCE_HOLD = 0x1
        IC_HOLD_REGISTER_8_SOURCE_HOLD_OFFSET = 0
        IC_HOLD_REGISTER_8_SOURCE_HOLD_RESET = 0x0
        # Definitions for System_System::IC_MODULATION_MODE_8
        IC_MODULATION_MODE_8 = 0x1c008c
        IC_MODULATION_MODE_8_V_MODE = 0x1
        IC_MODULATION_MODE_8_V_MODE_OFFSET = 0
        IC_MODULATION_MODE_8_V_MODE_RESET = 0x0
        IC_MODULATION_MODE_8_I_MODE = 0x2
        IC_MODULATION_MODE_8_I_MODE_OFFSET = 1
        IC_MODULATION_MODE_8_I_MODE_RESET = 0x0
        # Definitions for System_System::IC_POWER_SUPPLY_8
        IC_POWER_SUPPLY_8 = 0x1c0090
        IC_POWER_SUPPLY_8_P36V_ON = 0x1
        IC_POWER_SUPPLY_8_P36V_ON_OFFSET = 0
        IC_POWER_SUPPLY_8_P36V_ON_RESET = 0x0
        IC_POWER_SUPPLY_8_P72V_ON = 0x2
        IC_POWER_SUPPLY_8_P72V_ON_OFFSET = 1
        IC_POWER_SUPPLY_8_P72V_ON_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_READ_8
        IC_KELVIN_READ_8 = 0x1c0094
        IC_KELVIN_READ_8_KEL_HI_READ = 0x1
        IC_KELVIN_READ_8_KEL_HI_READ_OFFSET = 0
        IC_KELVIN_READ_8_KEL_HI_READ_RESET = 0x0
        IC_KELVIN_READ_8_KEL_LO_READ = 0x2
        IC_KELVIN_READ_8_KEL_LO_READ_OFFSET = 1
        IC_KELVIN_READ_8_KEL_LO_READ_RESET = 0x0
        # Definitions for System_System::IC_COMP_READ_8
        IC_COMP_READ_8 = 0x1c0098
        IC_COMP_READ_8_COMP_V1 = 0x1
        IC_COMP_READ_8_COMP_V1_OFFSET = 0
        IC_COMP_READ_8_COMP_V1_RESET = 0x0
        IC_COMP_READ_8_COMP_V2 = 0x2
        IC_COMP_READ_8_COMP_V2_OFFSET = 1
        IC_COMP_READ_8_COMP_V2_RESET = 0x0
        IC_COMP_READ_8_COMP_I1 = 0x4
        IC_COMP_READ_8_COMP_I1_OFFSET = 2
        IC_COMP_READ_8_COMP_I1_RESET = 0x0
        IC_COMP_READ_8_COMP_I2 = 0x8
        IC_COMP_READ_8_COMP_I2_OFFSET = 3
        IC_COMP_READ_8_COMP_I2_RESET = 0x0
        IC_COMP_READ_8_COMP_V_HYST = 0x10
        IC_COMP_READ_8_COMP_V_HYST_OFFSET = 4
        IC_COMP_READ_8_COMP_V_HYST_RESET = 0x0
        IC_COMP_READ_8_COMP_I_HYST = 0x20
        IC_COMP_READ_8_COMP_I_HYST_OFFSET = 5
        IC_COMP_READ_8_COMP_I_HYST_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_LATCH_8
        IC_KELVIN_LATCH_8 = 0x1c009c
        IC_KELVIN_LATCH_8_KEL_HI_LATCH = 0x1
        IC_KELVIN_LATCH_8_KEL_HI_LATCH_OFFSET = 0
        IC_KELVIN_LATCH_8_KEL_HI_LATCH_RESET = 0x0
        IC_KELVIN_LATCH_8_KEL_LO_LATCH = 0x2
        IC_KELVIN_LATCH_8_KEL_LO_LATCH_OFFSET = 1
        IC_KELVIN_LATCH_8_KEL_LO_LATCH_RESET = 0x0
        # Definitions for System_System::IC_SOURCE_VALUE_DAC_8
        IC_SOURCE_VALUE_DAC_8 = 0x1c00a0
        IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC = 0xffff
        IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC_OFFSET = 0
        IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_POS_DAC_8
        IC_CLAMP_POS_DAC_8 = 0x1c00a4
        IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC = 0xffff
        IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC_OFFSET = 0
        IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_NEG_DAC_8
        IC_CLAMP_NEG_DAC_8 = 0x1c00a8
        IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC = 0xffff
        IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC_OFFSET = 0
        IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC_RESET = 0x0
        # Definitions for System_System::IC_SOURCE_VALUE_TARGET_8
        IC_SOURCE_VALUE_TARGET_8 = 0x1c00b0
        IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET = 0xffff
        IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET_OFFSET = 0
        IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_POS_TARGET_8
        IC_CLAMP_POS_TARGET_8 = 0x1c00b4
        IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET = 0xffff
        IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET_OFFSET = 0
        IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_NEG_TARGET_8
        IC_CLAMP_NEG_TARGET_8 = 0x1c00b8
        IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET = 0xffff
        IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET_OFFSET = 0
        IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_RX_CNT_LO_8
        IC_SERBUS_RX_CNT_LO_8 = 0x1c00e0
        IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO = 0xffff
        IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO_OFFSET = 0
        IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_RX_CNT_HI_8
        IC_SERBUS_RX_CNT_HI_8 = 0x1c00e4
        IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI = 0xffff
        IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI_OFFSET = 0
        IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI_RESET = 0x0
        # Definitions for System_System::IC_PLD_BUILD_8
        IC_PLD_BUILD_8 = 0x1c00ec
        IC_PLD_BUILD_8_IC_PLD_BUILD = 0xffff
        IC_PLD_BUILD_8_IC_PLD_BUILD_OFFSET = 0
        IC_PLD_BUILD_8_IC_PLD_BUILD_RESET = 0x0
        # Definitions for System_System::IC_SV_OUT_OF_RANGE_8
        IC_SV_OUT_OF_RANGE_8 = 0x1c00f0
        IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW = 0x1
        IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW_OFFSET = 0
        IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW_RESET = 0x0
        IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW = 0x2
        IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW_OFFSET = 1
        IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_SV_OUT_8
        IC_SV_OUT_8 = 0x1c00f4
        IC_SV_OUT_8_IC_SV_OUT = 0xffff
        IC_SV_OUT_8_IC_SV_OUT_OFFSET = 0
        IC_SV_OUT_8_IC_SV_OUT_RESET = 0x0
        # Definitions for System_System::IC_CL_OUT_OF_RANGE_8
        IC_CL_OUT_OF_RANGE_8 = 0x1c00f8
        IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW = 0x1
        IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW_OFFSET = 0
        IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW = 0x2
        IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW_OFFSET = 1
        IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW = 0x4
        IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW_OFFSET = 2
        IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW = 0x8
        IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW_OFFSET = 3
        IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_CL_OUT_8
        IC_CL_OUT_8 = 0x1c00fc
        IC_CL_OUT_8_IC_CL_OUT = 0xffff
        IC_CL_OUT_8_IC_CL_OUT_OFFSET = 0
        IC_CL_OUT_8_IC_CL_OUT_RESET = 0x0
        # Definitions for System_System::IC_SOFT_TRIGGER_8
        IC_SOFT_TRIGGER_8 = 0x1c0200
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT = 0x1
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT_OFFSET = 0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT_RESET = 0x0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT = 0x2
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT_OFFSET = 1
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT_RESET = 0x0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT = 0x4
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT_OFFSET = 2
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT_RESET = 0x0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL = 0x8
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL_OFFSET = 3
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL_RESET = 0x0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH = 0x10
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH_OFFSET = 4
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH_RESET = 0x0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG = 0x20
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG_OFFSET = 5
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG_RESET = 0x0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG = 0x40
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG_OFFSET = 6
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG_RESET = 0x0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL = 0x80
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL_OFFSET = 7
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL_RESET = 0x0
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU = 0x100
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU_OFFSET = 8
        IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU_RESET = 0x0
        # Definitions for System_System::IC_SOFT_STOP_8
        IC_SOFT_STOP_8 = 0x1c0204
        IC_SOFT_STOP_8_SOFT_STOP_SGT = 0x1
        IC_SOFT_STOP_8_SOFT_STOP_SGT_OFFSET = 0
        IC_SOFT_STOP_8_SOFT_STOP_SGT_RESET = 0x0
        IC_SOFT_STOP_8_SOFT_STOP_CGT = 0x2
        IC_SOFT_STOP_8_SOFT_STOP_CGT_OFFSET = 1
        IC_SOFT_STOP_8_SOFT_STOP_CGT_RESET = 0x0
        IC_SOFT_STOP_8_SOFT_STOP_MGT = 0x4
        IC_SOFT_STOP_8_SOFT_STOP_MGT_OFFSET = 2
        IC_SOFT_STOP_8_SOFT_STOP_MGT_RESET = 0x0
        IC_SOFT_STOP_8_SOFT_STOP_OGTL = 0x8
        IC_SOFT_STOP_8_SOFT_STOP_OGTL_OFFSET = 3
        IC_SOFT_STOP_8_SOFT_STOP_OGTL_RESET = 0x0
        IC_SOFT_STOP_8_SOFT_STOP_OGTH = 0x10
        IC_SOFT_STOP_8_SOFT_STOP_OGTH_OFFSET = 4
        IC_SOFT_STOP_8_SOFT_STOP_OGTH_RESET = 0x0
        IC_SOFT_STOP_8_SOFT_STOP_GTRIG = 0x20
        IC_SOFT_STOP_8_SOFT_STOP_GTRIG_OFFSET = 5
        IC_SOFT_STOP_8_SOFT_STOP_GTRIG_RESET = 0x0
        IC_SOFT_STOP_8_SOFT_STOP_RES = 0x40
        IC_SOFT_STOP_8_SOFT_STOP_RES_OFFSET = 6
        IC_SOFT_STOP_8_SOFT_STOP_RES_RESET = 0x0
        IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL = 0x80
        IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL_OFFSET = 7
        IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL_RESET = 0x0
        IC_SOFT_STOP_8_SOFT_STOP_TMU = 0x100
        IC_SOFT_STOP_8_SOFT_STOP_TMU_OFFSET = 8
        IC_SOFT_STOP_8_SOFT_STOP_TMU_RESET = 0x0
        # Definitions for System_System::IC_OGT_SELFTEST_8
        IC_OGT_SELFTEST_8 = 0x1c0208
        IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA = 0x1
        IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA_OFFSET = 0
        IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA_RESET = 0x0
        IC_OGT_SELFTEST_8_OGT_HIGH_FORCE = 0x2
        IC_OGT_SELFTEST_8_OGT_HIGH_FORCE_OFFSET = 1
        IC_OGT_SELFTEST_8_OGT_HIGH_FORCE_RESET = 0x0
        IC_OGT_SELFTEST_8_OGT_HIGH_SENSE = 0x4
        IC_OGT_SELFTEST_8_OGT_HIGH_SENSE_OFFSET = 2
        IC_OGT_SELFTEST_8_OGT_HIGH_SENSE_RESET = 0x0
        IC_OGT_SELFTEST_8_GUARD = 0x8
        IC_OGT_SELFTEST_8_GUARD_OFFSET = 3
        IC_OGT_SELFTEST_8_GUARD_RESET = 0x0
        IC_OGT_SELFTEST_8_OGT_LOW_SENSE = 0x10
        IC_OGT_SELFTEST_8_OGT_LOW_SENSE_OFFSET = 4
        IC_OGT_SELFTEST_8_OGT_LOW_SENSE_RESET = 0x0
        # Definitions for System_System::IC_TIMER_STATUS_8
        IC_TIMER_STATUS_8 = 0x1c020c
        IC_TIMER_STATUS_8_IC_TIMER_STATUS = 0x7f
        IC_TIMER_STATUS_8_IC_TIMER_STATUS_OFFSET = 0
        IC_TIMER_STATUS_8_IC_TIMER_STATUS_RESET = 0x0
        # Definitions for System_System::IC_TIMER_RESET_8
        IC_TIMER_RESET_8 = 0x1c0210
        IC_TIMER_RESET_8_SOFT_STOP_SGT = 0x1
        IC_TIMER_RESET_8_SOFT_STOP_SGT_OFFSET = 0
        IC_TIMER_RESET_8_SOFT_STOP_SGT_RESET = 0x0
        IC_TIMER_RESET_8_SOFT_STOP_CGT = 0x2
        IC_TIMER_RESET_8_SOFT_STOP_CGT_OFFSET = 1
        IC_TIMER_RESET_8_SOFT_STOP_CGT_RESET = 0x0
        IC_TIMER_RESET_8_SOFT_STOP_MGT = 0x4
        IC_TIMER_RESET_8_SOFT_STOP_MGT_OFFSET = 2
        IC_TIMER_RESET_8_SOFT_STOP_MGT_RESET = 0x0
        IC_TIMER_RESET_8_SOFT_STOP_OGTL = 0x8
        IC_TIMER_RESET_8_SOFT_STOP_OGTL_OFFSET = 3
        IC_TIMER_RESET_8_SOFT_STOP_OGTL_RESET = 0x0
        IC_TIMER_RESET_8_SOFT_STOP_OGTH = 0x10
        IC_TIMER_RESET_8_SOFT_STOP_OGTH_OFFSET = 4
        IC_TIMER_RESET_8_SOFT_STOP_OGTH_RESET = 0x0
        IC_TIMER_RESET_8_SOFT_STOP_GTRIG = 0x20
        IC_TIMER_RESET_8_SOFT_STOP_GTRIG_OFFSET = 5
        IC_TIMER_RESET_8_SOFT_STOP_GTRIG_RESET = 0x0
        IC_TIMER_RESET_8_NONAME = 0x40
        IC_TIMER_RESET_8_NONAME_OFFSET = 6
        IC_TIMER_RESET_8_NONAME_RESET = 0x0
        IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL = 0x80
        IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL_OFFSET = 7
        IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL_RESET = 0x0
        IC_TIMER_RESET_8_SOFT_STOP_TMU = 0x100
        IC_TIMER_RESET_8_SOFT_STOP_TMU_OFFSET = 8
        IC_TIMER_RESET_8_SOFT_STOP_TMU_RESET = 0x0
        # Definitions for System_System::IC_MEAS_DATA_LOW_8
        IC_MEAS_DATA_LOW_8 = 0x1c0300
        IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW = 0xffff
        IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW_OFFSET = 0
        IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW_RESET = 0x0
        # Definitions for System_System::IC_MEAS_DATA_HIGH_8
        IC_MEAS_DATA_HIGH_8 = 0x1c0304
        IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH = 0xffff
        IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH_OFFSET = 0
        IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH_RESET = 0x0
        # Definitions for System_System::IC_ADC_IN_SELECT_8
        IC_ADC_IN_SELECT_8 = 0x1c0308
        IC_ADC_IN_SELECT_8_ADC_IN_SEL0 = 0x1
        IC_ADC_IN_SELECT_8_ADC_IN_SEL0_OFFSET = 0
        IC_ADC_IN_SELECT_8_ADC_IN_SEL0_RESET = 0x0
        IC_ADC_IN_SELECT_8_ADC_IN_SEL1 = 0x2
        IC_ADC_IN_SELECT_8_ADC_IN_SEL1_OFFSET = 1
        IC_ADC_IN_SELECT_8_ADC_IN_SEL1_RESET = 0x0
        # Definitions for System_System::IC_FILTER_SEL_8
        IC_FILTER_SEL_8 = 0x1c030c
        IC_FILTER_SEL_8_FILTER_SEL0 = 0x1
        IC_FILTER_SEL_8_FILTER_SEL0_OFFSET = 0
        IC_FILTER_SEL_8_FILTER_SEL0_RESET = 0x0
        IC_FILTER_SEL_8_FILTER_SEL1 = 0x2
        IC_FILTER_SEL_8_FILTER_SEL1_OFFSET = 1
        IC_FILTER_SEL_8_FILTER_SEL1_RESET = 0x0
        # Definitions for System_System::IC_NUM_SAMPLES_8
        IC_NUM_SAMPLES_8 = 0x1c0310
        IC_NUM_SAMPLES_8_IC_NUM_SAMPLES = 0xffff
        IC_NUM_SAMPLES_8_IC_NUM_SAMPLES_OFFSET = 0
        IC_NUM_SAMPLES_8_IC_NUM_SAMPLES_RESET = 0x0
        # Definitions for System_System::IC_DIGITIZER_MODE_8
        IC_DIGITIZER_MODE_8 = 0x1c0314
        IC_DIGITIZER_MODE_8_BUSY = 0x1
        IC_DIGITIZER_MODE_8_BUSY_OFFSET = 0
        IC_DIGITIZER_MODE_8_BUSY_RESET = 0x0
        IC_DIGITIZER_MODE_8_UNDERFLOW = 0x2
        IC_DIGITIZER_MODE_8_UNDERFLOW_OFFSET = 1
        IC_DIGITIZER_MODE_8_UNDERFLOW_RESET = 0x0
        IC_DIGITIZER_MODE_8_OVERFLOW = 0x4
        IC_DIGITIZER_MODE_8_OVERFLOW_OFFSET = 2
        IC_DIGITIZER_MODE_8_OVERFLOW_RESET = 0x0
        IC_DIGITIZER_MODE_8_ADDR_RST_MODE = 0x8
        IC_DIGITIZER_MODE_8_ADDR_RST_MODE_OFFSET = 3
        IC_DIGITIZER_MODE_8_ADDR_RST_MODE_RESET = 0x0
        IC_DIGITIZER_MODE_8_TRIGGER_LATCH = 0x10
        IC_DIGITIZER_MODE_8_TRIGGER_LATCH_OFFSET = 4
        IC_DIGITIZER_MODE_8_TRIGGER_LATCH_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_FREQ_LOW_8
        IC_SAMPLE_FREQ_LOW_8 = 0x1c0318
        IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW = 0xffff
        IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW_OFFSET = 0
        IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_FREQ_HIGH_8
        IC_SAMPLE_FREQ_HIGH_8 = 0x1c031c
        IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH = 0x7f
        IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH_OFFSET = 0
        IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_COUNT_8
        IC_SAMPLE_COUNT_8 = 0x1c0320
        IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT = 0xffff
        IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT_OFFSET = 0
        IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT_RESET = 0x0
        # Definitions for System_System::IC_RESET_RAM_ADDR_8
        IC_RESET_RAM_ADDR_8 = 0x1c0324
        IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR = 0x1
        IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR_OFFSET = 0
        IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR_RESET = 0x0
        IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR = 0x2
        IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR_OFFSET = 1
        IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR_RESET = 0x0
        IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH = 0x4
        IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH_OFFSET = 2
        IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH_RESET = 0x0
        # Definitions for System_System::IC_MEAS_RAM_ADDR_8
        IC_MEAS_RAM_ADDR_8 = 0x1c0328
        IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR = 0x1fff
        IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_OFFSET = 0
        IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_RESET = 0x0
        IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID = 0x2000
        IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID_OFFSET = 13
        IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID_RESET = 0x0
        # Definitions for System_System::IC_DIG_RAM_POS_8
        IC_DIG_RAM_POS_8 = 0x1c032c
        IC_DIG_RAM_POS_8_IC_DIG_RAM_POS = 0x3fff
        IC_DIG_RAM_POS_8_IC_DIG_RAM_POS_OFFSET = 0
        IC_DIG_RAM_POS_8_IC_DIG_RAM_POS_RESET = 0x0
        # Definitions for System_System::IC_ADC_VALUE_8
        IC_ADC_VALUE_8 = 0x1c0330
        IC_ADC_VALUE_8_IC_ADC_VALUE = 0xffff
        IC_ADC_VALUE_8_IC_ADC_VALUE_OFFSET = 0
        IC_ADC_VALUE_8_IC_ADC_VALUE_RESET = 0x0
        # Definitions for System_System::IC_ADC_TESTREG2_8
        IC_ADC_TESTREG2_8 = 0x1c0334
        IC_ADC_TESTREG2_8_IC_ADC_TESTREG2 = 0xffff
        IC_ADC_TESTREG2_8_IC_ADC_TESTREG2_OFFSET = 0
        IC_ADC_TESTREG2_8_IC_ADC_TESTREG2_RESET = 0x0
        # Definitions for System_System::IC_DA_TEST_REG_8
        IC_DA_TEST_REG_8 = 0x1c0338
        IC_DA_TEST_REG_8_IC_DA_TEST_REG = 0xff
        IC_DA_TEST_REG_8_IC_DA_TEST_REG_OFFSET = 0
        IC_DA_TEST_REG_8_IC_DA_TEST_REG_RESET = 0x0
        # Definitions for System_System::IC_DIFF_AMP_RANGE_8
        IC_DIFF_AMP_RANGE_8 = 0x1c0340
        IC_DIFF_AMP_RANGE_8_RANGE0 = 0x1
        IC_DIFF_AMP_RANGE_8_RANGE0_OFFSET = 0
        IC_DIFF_AMP_RANGE_8_RANGE0_RESET = 0x0
        IC_DIFF_AMP_RANGE_8_RANGE1 = 0x2
        IC_DIFF_AMP_RANGE_8_RANGE1_OFFSET = 1
        IC_DIFF_AMP_RANGE_8_RANGE1_RESET = 0x0
        IC_DIFF_AMP_RANGE_8_EXT_SEL = 0x1f
        IC_DIFF_AMP_RANGE_8_EXT_SEL_OFFSET = 0
        IC_DIFF_AMP_RANGE_8_EXT_SEL_RESET = 0x0
        IC_DIFF_AMP_RANGE_8_EXT_INVERT = 0x20
        IC_DIFF_AMP_RANGE_8_EXT_INVERT_OFFSET = 5
        IC_DIFF_AMP_RANGE_8_EXT_INVERT_RESET = 0x0
 
        #class VIS16_IC : #System
        # Definitions for System_System::IC_PLD_VER_12
        IC_PLD_VER_12 = 0x1e0034
        IC_PLD_VER_12_IC_PLD_VER_SEL = 0x7
        IC_PLD_VER_12_IC_PLD_VER_SEL_OFFSET = 0
        IC_PLD_VER_12_IC_PLD_VER_SEL_RESET = 0x0
        IC_PLD_VER_12_IC_PLD_VER_RB = 0xffff
        IC_PLD_VER_12_IC_PLD_VER_RB_OFFSET = 0
        IC_PLD_VER_12_IC_PLD_VER_RB_RESET = 0x0
        # Definitions for System_System::IC_REG_TEST_12
        IC_REG_TEST_12 = 0x1e0038
        IC_REG_TEST_12_IC_REG_TEST = 0xffff
        IC_REG_TEST_12_IC_REG_TEST_OFFSET = 0
        IC_REG_TEST_12_IC_REG_TEST_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_RLYS_12
        IC_KELVIN_RLYS_12 = 0x1e003c
        IC_KELVIN_RLYS_12_IC_KELVIN_RLYS = 0x1
        IC_KELVIN_RLYS_12_IC_KELVIN_RLYS_OFFSET = 0
        IC_KELVIN_RLYS_12_IC_KELVIN_RLYS_RESET = 0x0
        # Definitions for System_System::IC_REG_ST_12
        IC_REG_ST_12 = 0x1e0044
        IC_REG_ST_12_IC_REG_ST = 0x3
        IC_REG_ST_12_IC_REG_ST_OFFSET = 0
        IC_REG_ST_12_IC_REG_ST_RESET = 0x0
        # Definitions for System_System::IC_CAL_HI_GUARD_12
        IC_CAL_HI_GUARD_12 = 0x1e0048
        IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD = 0x1
        IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD_OFFSET = 0
        IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD_RESET = 0x0
        # Definitions for System_System::IC_REG_SR_12
        IC_REG_SR_12 = 0x1e004c
        IC_REG_SR_12_IC_REG_SR = 0x1
        IC_REG_SR_12_IC_REG_SR_OFFSET = 0
        IC_REG_SR_12_IC_REG_SR_RESET = 0x0
        # Definitions for System_System::IC_FS_CLAMP_REG_12
        IC_FS_CLAMP_REG_12 = 0x1e0050
        IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG = 0x1
        IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG_OFFSET = 0
        IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG_RESET = 0x0
        # Definitions for System_System::IC_HI_LO_S_SHORT_12
        IC_HI_LO_S_SHORT_12 = 0x1e0054
        IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT = 0xf
        IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT_OFFSET = 0
        IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT_RESET = 0x0
        # Definitions for System_System::IC_FORCE_SECURITY_ALARM_12
        IC_FORCE_SECURITY_ALARM_12 = 0x1e0058
        IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM = 0x1
        IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM_OFFSET = 0
        IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_FORCE_ALARMS_12
        IC_FORCE_ALARMS_12 = 0x1e005c
        IC_FORCE_ALARMS_12_CLP = 0x1
        IC_FORCE_ALARMS_12_CLP_OFFSET = 0
        IC_FORCE_ALARMS_12_CLP_RESET = 0x0
        IC_FORCE_ALARMS_12_CLN = 0x2
        IC_FORCE_ALARMS_12_CLN_OFFSET = 1
        IC_FORCE_ALARMS_12_CLN_RESET = 0x0
        IC_FORCE_ALARMS_12_SNRD = 0x4
        IC_FORCE_ALARMS_12_SNRD_OFFSET = 2
        IC_FORCE_ALARMS_12_SNRD_RESET = 0x0
        IC_FORCE_ALARMS_12_TOV_AMP = 0x8
        IC_FORCE_ALARMS_12_TOV_AMP_OFFSET = 3
        IC_FORCE_ALARMS_12_TOV_AMP_RESET = 0x0
        IC_FORCE_ALARMS_12_ADC_OVERFLOW = 0x10
        IC_FORCE_ALARMS_12_ADC_OVERFLOW_OFFSET = 4
        IC_FORCE_ALARMS_12_ADC_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_12_ADC_UNDERFLOW = 0x20
        IC_FORCE_ALARMS_12_ADC_UNDERFLOW_OFFSET = 5
        IC_FORCE_ALARMS_12_ADC_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_12_SV_OVERFLOW = 0x40
        IC_FORCE_ALARMS_12_SV_OVERFLOW_OFFSET = 6
        IC_FORCE_ALARMS_12_SV_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_12_SV_UNDERFLOW = 0x80
        IC_FORCE_ALARMS_12_SV_UNDERFLOW_OFFSET = 7
        IC_FORCE_ALARMS_12_SV_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_12_CP_OVERFLOW = 0x100
        IC_FORCE_ALARMS_12_CP_OVERFLOW_OFFSET = 8
        IC_FORCE_ALARMS_12_CP_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_12_CP_UNDERFLOW = 0x200
        IC_FORCE_ALARMS_12_CP_UNDERFLOW_OFFSET = 9
        IC_FORCE_ALARMS_12_CP_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_12_CN_OVERFLOW = 0x400
        IC_FORCE_ALARMS_12_CN_OVERFLOW_OFFSET = 10
        IC_FORCE_ALARMS_12_CN_OVERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_12_CN_UNDERFLOW = 0x800
        IC_FORCE_ALARMS_12_CN_UNDERFLOW_OFFSET = 11
        IC_FORCE_ALARMS_12_CN_UNDERFLOW_RESET = 0x0
        IC_FORCE_ALARMS_12_SECURITY_ALARM = 0x1000
        IC_FORCE_ALARMS_12_SECURITY_ALARM_OFFSET = 12
        IC_FORCE_ALARMS_12_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_READ_ALARM_12
        IC_READ_ALARM_12 = 0x1e0060
        IC_READ_ALARM_12_CLP = 0x1
        IC_READ_ALARM_12_CLP_OFFSET = 0
        IC_READ_ALARM_12_CLP_RESET = 0x0
        IC_READ_ALARM_12_CLN = 0x2
        IC_READ_ALARM_12_CLN_OFFSET = 1
        IC_READ_ALARM_12_CLN_RESET = 0x0
        IC_READ_ALARM_12_SNRD = 0x4
        IC_READ_ALARM_12_SNRD_OFFSET = 2
        IC_READ_ALARM_12_SNRD_RESET = 0x0
        IC_READ_ALARM_12_TOV_AMP = 0x8
        IC_READ_ALARM_12_TOV_AMP_OFFSET = 3
        IC_READ_ALARM_12_TOV_AMP_RESET = 0x0
        IC_READ_ALARM_12_ADC_OVERFLOW = 0x10
        IC_READ_ALARM_12_ADC_OVERFLOW_OFFSET = 4
        IC_READ_ALARM_12_ADC_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_12_ADC_UNDERFLOW = 0x20
        IC_READ_ALARM_12_ADC_UNDERFLOW_OFFSET = 5
        IC_READ_ALARM_12_ADC_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_12_SV_OVERFLOW = 0x40
        IC_READ_ALARM_12_SV_OVERFLOW_OFFSET = 6
        IC_READ_ALARM_12_SV_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_12_SV_UNDERFLOW = 0x80
        IC_READ_ALARM_12_SV_UNDERFLOW_OFFSET = 7
        IC_READ_ALARM_12_SV_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_12_CP_OVERFLOW = 0x100
        IC_READ_ALARM_12_CP_OVERFLOW_OFFSET = 8
        IC_READ_ALARM_12_CP_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_12_CP_UNDERFLOW = 0x200
        IC_READ_ALARM_12_CP_UNDERFLOW_OFFSET = 9
        IC_READ_ALARM_12_CP_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_12_CN_OVERFLOW = 0x400
        IC_READ_ALARM_12_CN_OVERFLOW_OFFSET = 10
        IC_READ_ALARM_12_CN_OVERFLOW_RESET = 0x0
        IC_READ_ALARM_12_CN_UNDERFLOW = 0x800
        IC_READ_ALARM_12_CN_UNDERFLOW_OFFSET = 11
        IC_READ_ALARM_12_CN_UNDERFLOW_RESET = 0x0
        IC_READ_ALARM_12_SECURITY_ALARM = 0x1000
        IC_READ_ALARM_12_SECURITY_ALARM_OFFSET = 12
        IC_READ_ALARM_12_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_READ_STORED_ALARM_12
        IC_READ_STORED_ALARM_12 = 0x1e0064
        IC_READ_STORED_ALARM_12_CLP = 0x1
        IC_READ_STORED_ALARM_12_CLP_OFFSET = 0
        IC_READ_STORED_ALARM_12_CLP_RESET = 0x0
        IC_READ_STORED_ALARM_12_CLN = 0x2
        IC_READ_STORED_ALARM_12_CLN_OFFSET = 1
        IC_READ_STORED_ALARM_12_CLN_RESET = 0x0
        IC_READ_STORED_ALARM_12_SNRD = 0x4
        IC_READ_STORED_ALARM_12_SNRD_OFFSET = 2
        IC_READ_STORED_ALARM_12_SNRD_RESET = 0x0
        IC_READ_STORED_ALARM_12_TOV_AMP = 0x8
        IC_READ_STORED_ALARM_12_TOV_AMP_OFFSET = 3
        IC_READ_STORED_ALARM_12_TOV_AMP_RESET = 0x0
        IC_READ_STORED_ALARM_12_TURNED_OFF_GATES = 0x10
        IC_READ_STORED_ALARM_12_TURNED_OFF_GATES_OFFSET = 4
        IC_READ_STORED_ALARM_12_TURNED_OFF_GATES_RESET = 0x0
        IC_READ_STORED_ALARM_12_ADC_OVERFLOW = 0x10
        IC_READ_STORED_ALARM_12_ADC_OVERFLOW_OFFSET = 4
        IC_READ_STORED_ALARM_12_ADC_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_12_ADC_UNDERFLOW = 0x20
        IC_READ_STORED_ALARM_12_ADC_UNDERFLOW_OFFSET = 5
        IC_READ_STORED_ALARM_12_ADC_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_12_SV_OVERFLOW = 0x40
        IC_READ_STORED_ALARM_12_SV_OVERFLOW_OFFSET = 6
        IC_READ_STORED_ALARM_12_SV_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_12_SV_UNDERFLOW = 0x80
        IC_READ_STORED_ALARM_12_SV_UNDERFLOW_OFFSET = 7
        IC_READ_STORED_ALARM_12_SV_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_12_CP_OVERFLOW = 0x100
        IC_READ_STORED_ALARM_12_CP_OVERFLOW_OFFSET = 8
        IC_READ_STORED_ALARM_12_CP_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_12_CP_UNDERFLOW = 0x200
        IC_READ_STORED_ALARM_12_CP_UNDERFLOW_OFFSET = 9
        IC_READ_STORED_ALARM_12_CP_UNDERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_12_CN_OVERFLOW = 0x400
        IC_READ_STORED_ALARM_12_CN_OVERFLOW_OFFSET = 10
        IC_READ_STORED_ALARM_12_CN_OVERFLOW_RESET = 0x0
        IC_READ_STORED_ALARM_12_CN_UNDERFLOW = 0x800
        IC_READ_STORED_ALARM_12_CN_UNDERFLOW_OFFSET = 11
        IC_READ_STORED_ALARM_12_CN_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_SUM_ALARM_ENABLE_12
        IC_SUM_ALARM_ENABLE_12 = 0x1e0068
        IC_SUM_ALARM_ENABLE_12_CLP = 0x1
        IC_SUM_ALARM_ENABLE_12_CLP_OFFSET = 0
        IC_SUM_ALARM_ENABLE_12_CLP_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_CLN = 0x2
        IC_SUM_ALARM_ENABLE_12_CLN_OFFSET = 1
        IC_SUM_ALARM_ENABLE_12_CLN_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_SNRD = 0x4
        IC_SUM_ALARM_ENABLE_12_SNRD_OFFSET = 2
        IC_SUM_ALARM_ENABLE_12_SNRD_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_TOV_AMP = 0x8
        IC_SUM_ALARM_ENABLE_12_TOV_AMP_OFFSET = 3
        IC_SUM_ALARM_ENABLE_12_TOV_AMP_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW = 0x10
        IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW_OFFSET = 4
        IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW = 0x20
        IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5
        IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW = 0x40
        IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW_OFFSET = 6
        IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW = 0x80
        IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW_OFFSET = 7
        IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW = 0x100
        IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW_OFFSET = 8
        IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW = 0x200
        IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW_OFFSET = 9
        IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW = 0x400
        IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW_OFFSET = 10
        IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW = 0x800
        IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW_OFFSET = 11
        IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW_RESET = 0x0
        IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM = 0x1000
        IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM_OFFSET = 12
        IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_SUM_STORE_ENABLE_12
        IC_SUM_STORE_ENABLE_12 = 0x1e006c
        IC_SUM_STORE_ENABLE_12_CLP = 0x1
        IC_SUM_STORE_ENABLE_12_CLP_OFFSET = 0
        IC_SUM_STORE_ENABLE_12_CLP_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_CLN = 0x2
        IC_SUM_STORE_ENABLE_12_CLN_OFFSET = 1
        IC_SUM_STORE_ENABLE_12_CLN_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_SNRD = 0x4
        IC_SUM_STORE_ENABLE_12_SNRD_OFFSET = 2
        IC_SUM_STORE_ENABLE_12_SNRD_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_TOV_AMP = 0x8
        IC_SUM_STORE_ENABLE_12_TOV_AMP_OFFSET = 3
        IC_SUM_STORE_ENABLE_12_TOV_AMP_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW = 0x10
        IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW_OFFSET = 4
        IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW = 0x20
        IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5
        IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_SV_OVERFLOW = 0x40
        IC_SUM_STORE_ENABLE_12_SV_OVERFLOW_OFFSET = 6
        IC_SUM_STORE_ENABLE_12_SV_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW = 0x80
        IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW_OFFSET = 7
        IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_CP_OVERFLOW = 0x100
        IC_SUM_STORE_ENABLE_12_CP_OVERFLOW_OFFSET = 8
        IC_SUM_STORE_ENABLE_12_CP_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW = 0x200
        IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW_OFFSET = 9
        IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_CN_OVERFLOW = 0x400
        IC_SUM_STORE_ENABLE_12_CN_OVERFLOW_OFFSET = 10
        IC_SUM_STORE_ENABLE_12_CN_OVERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW = 0x800
        IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW_OFFSET = 11
        IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW_RESET = 0x0
        IC_SUM_STORE_ENABLE_12_SECURITY_ALARM = 0x1000
        IC_SUM_STORE_ENABLE_12_SECURITY_ALARM_OFFSET = 12
        IC_SUM_STORE_ENABLE_12_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_STORE_ALARM_ENABLE_12
        IC_STORE_ALARM_ENABLE_12 = 0x1e0070
        IC_STORE_ALARM_ENABLE_12_CLP = 0x1
        IC_STORE_ALARM_ENABLE_12_CLP_OFFSET = 0
        IC_STORE_ALARM_ENABLE_12_CLP_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_CLN = 0x2
        IC_STORE_ALARM_ENABLE_12_CLN_OFFSET = 1
        IC_STORE_ALARM_ENABLE_12_CLN_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_SNRD = 0x4
        IC_STORE_ALARM_ENABLE_12_SNRD_OFFSET = 2
        IC_STORE_ALARM_ENABLE_12_SNRD_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_TOV_AMP = 0x8
        IC_STORE_ALARM_ENABLE_12_TOV_AMP_OFFSET = 3
        IC_STORE_ALARM_ENABLE_12_TOV_AMP_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW = 0x10
        IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW_OFFSET = 4
        IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW = 0x20
        IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5
        IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW = 0x40
        IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW_OFFSET = 6
        IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW = 0x80
        IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW_OFFSET = 7
        IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW = 0x100
        IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW_OFFSET = 8
        IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW = 0x200
        IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW_OFFSET = 9
        IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW = 0x400
        IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW_OFFSET = 10
        IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW = 0x800
        IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW_OFFSET = 11
        IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW_RESET = 0x0
        IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM = 0x1000
        IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM_OFFSET = 12
        IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM_RESET = 0x0
        # Definitions for System_System::IC_CLEAR_ALARMS_12
        IC_CLEAR_ALARMS_12 = 0x1e0074
        IC_CLEAR_ALARMS_12_CLEAR = 0x1
        IC_CLEAR_ALARMS_12_CLEAR_OFFSET = 0
        IC_CLEAR_ALARMS_12_CLEAR_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_TX_CNT_LO_12
        IC_SERBUS_TX_CNT_LO_12 = 0x1e0078
        IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO = 0xffff
        IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO_OFFSET = 0
        IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_TX_CNT_HI_12
        IC_SERBUS_TX_CNT_HI_12 = 0x1e007c
        IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI = 0xffff
        IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI_OFFSET = 0
        IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI_RESET = 0x0
        # Definitions for System_System::IC_I_RANGE_12
        IC_I_RANGE_12 = 0x1e0080
        IC_I_RANGE_12_IC_I_RANGE = 0x3ff
        IC_I_RANGE_12_IC_I_RANGE_OFFSET = 0
        IC_I_RANGE_12_IC_I_RANGE_RESET = 0x0
        # Definitions for System_System::IC_V_RANGE_12
        IC_V_RANGE_12 = 0x1e0084
        IC_V_RANGE_12_IC_V_RANGE = 0xf
        IC_V_RANGE_12_IC_V_RANGE_OFFSET = 0
        IC_V_RANGE_12_IC_V_RANGE_RESET = 0x0
        # Definitions for System_System::IC_HOLD_REGISTER_12
        IC_HOLD_REGISTER_12 = 0x1e0088
        IC_HOLD_REGISTER_12_SOURCE_HOLD = 0x1
        IC_HOLD_REGISTER_12_SOURCE_HOLD_OFFSET = 0
        IC_HOLD_REGISTER_12_SOURCE_HOLD_RESET = 0x0
        # Definitions for System_System::IC_MODULATION_MODE_12
        IC_MODULATION_MODE_12 = 0x1e008c
        IC_MODULATION_MODE_12_V_MODE = 0x1
        IC_MODULATION_MODE_12_V_MODE_OFFSET = 0
        IC_MODULATION_MODE_12_V_MODE_RESET = 0x0
        IC_MODULATION_MODE_12_I_MODE = 0x2
        IC_MODULATION_MODE_12_I_MODE_OFFSET = 1
        IC_MODULATION_MODE_12_I_MODE_RESET = 0x0
        # Definitions for System_System::IC_POWER_SUPPLY_12
        IC_POWER_SUPPLY_12 = 0x1e0090
        IC_POWER_SUPPLY_12_P36V_ON = 0x1
        IC_POWER_SUPPLY_12_P36V_ON_OFFSET = 0
        IC_POWER_SUPPLY_12_P36V_ON_RESET = 0x0
        IC_POWER_SUPPLY_12_P72V_ON = 0x2
        IC_POWER_SUPPLY_12_P72V_ON_OFFSET = 1
        IC_POWER_SUPPLY_12_P72V_ON_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_READ_12
        IC_KELVIN_READ_12 = 0x1e0094
        IC_KELVIN_READ_12_KEL_HI_READ = 0x1
        IC_KELVIN_READ_12_KEL_HI_READ_OFFSET = 0
        IC_KELVIN_READ_12_KEL_HI_READ_RESET = 0x0
        IC_KELVIN_READ_12_KEL_LO_READ = 0x2
        IC_KELVIN_READ_12_KEL_LO_READ_OFFSET = 1
        IC_KELVIN_READ_12_KEL_LO_READ_RESET = 0x0
        # Definitions for System_System::IC_COMP_READ_12
        IC_COMP_READ_12 = 0x1e0098
        IC_COMP_READ_12_COMP_V1 = 0x1
        IC_COMP_READ_12_COMP_V1_OFFSET = 0
        IC_COMP_READ_12_COMP_V1_RESET = 0x0
        IC_COMP_READ_12_COMP_V2 = 0x2
        IC_COMP_READ_12_COMP_V2_OFFSET = 1
        IC_COMP_READ_12_COMP_V2_RESET = 0x0
        IC_COMP_READ_12_COMP_I1 = 0x4
        IC_COMP_READ_12_COMP_I1_OFFSET = 2
        IC_COMP_READ_12_COMP_I1_RESET = 0x0
        IC_COMP_READ_12_COMP_I2 = 0x8
        IC_COMP_READ_12_COMP_I2_OFFSET = 3
        IC_COMP_READ_12_COMP_I2_RESET = 0x0
        IC_COMP_READ_12_COMP_V_HYST = 0x10
        IC_COMP_READ_12_COMP_V_HYST_OFFSET = 4
        IC_COMP_READ_12_COMP_V_HYST_RESET = 0x0
        IC_COMP_READ_12_COMP_I_HYST = 0x20
        IC_COMP_READ_12_COMP_I_HYST_OFFSET = 5
        IC_COMP_READ_12_COMP_I_HYST_RESET = 0x0
        # Definitions for System_System::IC_KELVIN_LATCH_12
        IC_KELVIN_LATCH_12 = 0x1e009c
        IC_KELVIN_LATCH_12_KEL_HI_LATCH = 0x1
        IC_KELVIN_LATCH_12_KEL_HI_LATCH_OFFSET = 0
        IC_KELVIN_LATCH_12_KEL_HI_LATCH_RESET = 0x0
        IC_KELVIN_LATCH_12_KEL_LO_LATCH = 0x2
        IC_KELVIN_LATCH_12_KEL_LO_LATCH_OFFSET = 1
        IC_KELVIN_LATCH_12_KEL_LO_LATCH_RESET = 0x0
        # Definitions for System_System::IC_SOURCE_VALUE_DAC_12
        IC_SOURCE_VALUE_DAC_12 = 0x1e00a0
        IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC = 0xffff
        IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC_OFFSET = 0
        IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_POS_DAC_12
        IC_CLAMP_POS_DAC_12 = 0x1e00a4
        IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC = 0xffff
        IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC_OFFSET = 0
        IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_NEG_DAC_12
        IC_CLAMP_NEG_DAC_12 = 0x1e00a8
        IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC = 0xffff
        IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC_OFFSET = 0
        IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC_RESET = 0x0
        # Definitions for System_System::IC_SOURCE_VALUE_TARGET_12
        IC_SOURCE_VALUE_TARGET_12 = 0x1e00b0
        IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET = 0xffff
        IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET_OFFSET = 0
        IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_POS_TARGET_12
        IC_CLAMP_POS_TARGET_12 = 0x1e00b4
        IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET = 0xffff
        IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET_OFFSET = 0
        IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET_RESET = 0x0
        # Definitions for System_System::IC_CLAMP_NEG_TARGET_12
        IC_CLAMP_NEG_TARGET_12 = 0x1e00b8
        IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET = 0xffff
        IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET_OFFSET = 0
        IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_RX_CNT_LO_12
        IC_SERBUS_RX_CNT_LO_12 = 0x1e00e0
        IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO = 0xffff
        IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO_OFFSET = 0
        IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO_RESET = 0x0
        # Definitions for System_System::IC_SERBUS_RX_CNT_HI_12
        IC_SERBUS_RX_CNT_HI_12 = 0x1e00e4
        IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI = 0xffff
        IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI_OFFSET = 0
        IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI_RESET = 0x0
        # Definitions for System_System::IC_PLD_BUILD_12
        IC_PLD_BUILD_12 = 0x1e00ec
        IC_PLD_BUILD_12_IC_PLD_BUILD = 0xffff
        IC_PLD_BUILD_12_IC_PLD_BUILD_OFFSET = 0
        IC_PLD_BUILD_12_IC_PLD_BUILD_RESET = 0x0
        # Definitions for System_System::IC_SV_OUT_OF_RANGE_12
        IC_SV_OUT_OF_RANGE_12 = 0x1e00f0
        IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW = 0x1
        IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW_OFFSET = 0
        IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW_RESET = 0x0
        IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW = 0x2
        IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW_OFFSET = 1
        IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_SV_OUT_12
        IC_SV_OUT_12 = 0x1e00f4
        IC_SV_OUT_12_IC_SV_OUT = 0xffff
        IC_SV_OUT_12_IC_SV_OUT_OFFSET = 0
        IC_SV_OUT_12_IC_SV_OUT_RESET = 0x0
        # Definitions for System_System::IC_CL_OUT_OF_RANGE_12
        IC_CL_OUT_OF_RANGE_12 = 0x1e00f8
        IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW = 0x1
        IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW_OFFSET = 0
        IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW = 0x2
        IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW_OFFSET = 1
        IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW = 0x4
        IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW_OFFSET = 2
        IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW_RESET = 0x0
        IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW = 0x8
        IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW_OFFSET = 3
        IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW_RESET = 0x0
        # Definitions for System_System::IC_CL_OUT_12
        IC_CL_OUT_12 = 0x1e00fc
        IC_CL_OUT_12_IC_CL_OUT = 0xffff
        IC_CL_OUT_12_IC_CL_OUT_OFFSET = 0
        IC_CL_OUT_12_IC_CL_OUT_RESET = 0x0
        # Definitions for System_System::IC_SOFT_TRIGGER_12
        IC_SOFT_TRIGGER_12 = 0x1e0200
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT = 0x1
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT_OFFSET = 0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT_RESET = 0x0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT = 0x2
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT_OFFSET = 1
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT_RESET = 0x0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT = 0x4
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT_OFFSET = 2
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT_RESET = 0x0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL = 0x8
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL_OFFSET = 3
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL_RESET = 0x0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH = 0x10
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH_OFFSET = 4
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH_RESET = 0x0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG = 0x20
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG_OFFSET = 5
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG_RESET = 0x0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG = 0x40
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG_OFFSET = 6
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG_RESET = 0x0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL = 0x80
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL_OFFSET = 7
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL_RESET = 0x0
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU = 0x100
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU_OFFSET = 8
        IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU_RESET = 0x0
        # Definitions for System_System::IC_SOFT_STOP_12
        IC_SOFT_STOP_12 = 0x1e0204
        IC_SOFT_STOP_12_SOFT_STOP_SGT = 0x1
        IC_SOFT_STOP_12_SOFT_STOP_SGT_OFFSET = 0
        IC_SOFT_STOP_12_SOFT_STOP_SGT_RESET = 0x0
        IC_SOFT_STOP_12_SOFT_STOP_CGT = 0x2
        IC_SOFT_STOP_12_SOFT_STOP_CGT_OFFSET = 1
        IC_SOFT_STOP_12_SOFT_STOP_CGT_RESET = 0x0
        IC_SOFT_STOP_12_SOFT_STOP_MGT = 0x4
        IC_SOFT_STOP_12_SOFT_STOP_MGT_OFFSET = 2
        IC_SOFT_STOP_12_SOFT_STOP_MGT_RESET = 0x0
        IC_SOFT_STOP_12_SOFT_STOP_OGTL = 0x8
        IC_SOFT_STOP_12_SOFT_STOP_OGTL_OFFSET = 3
        IC_SOFT_STOP_12_SOFT_STOP_OGTL_RESET = 0x0
        IC_SOFT_STOP_12_SOFT_STOP_OGTH = 0x10
        IC_SOFT_STOP_12_SOFT_STOP_OGTH_OFFSET = 4
        IC_SOFT_STOP_12_SOFT_STOP_OGTH_RESET = 0x0
        IC_SOFT_STOP_12_SOFT_STOP_GTRIG = 0x20
        IC_SOFT_STOP_12_SOFT_STOP_GTRIG_OFFSET = 5
        IC_SOFT_STOP_12_SOFT_STOP_GTRIG_RESET = 0x0
        IC_SOFT_STOP_12_SOFT_STOP_RES = 0x40
        IC_SOFT_STOP_12_SOFT_STOP_RES_OFFSET = 6
        IC_SOFT_STOP_12_SOFT_STOP_RES_RESET = 0x0
        IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL = 0x80
        IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL_OFFSET = 7
        IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL_RESET = 0x0
        IC_SOFT_STOP_12_SOFT_STOP_TMU = 0x100
        IC_SOFT_STOP_12_SOFT_STOP_TMU_OFFSET = 8
        IC_SOFT_STOP_12_SOFT_STOP_TMU_RESET = 0x0
        # Definitions for System_System::IC_OGT_SELFTEST_12
        IC_OGT_SELFTEST_12 = 0x1e0208
        IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA = 0x1
        IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA_OFFSET = 0
        IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA_RESET = 0x0
        IC_OGT_SELFTEST_12_OGT_HIGH_FORCE = 0x2
        IC_OGT_SELFTEST_12_OGT_HIGH_FORCE_OFFSET = 1
        IC_OGT_SELFTEST_12_OGT_HIGH_FORCE_RESET = 0x0
        IC_OGT_SELFTEST_12_OGT_HIGH_SENSE = 0x4
        IC_OGT_SELFTEST_12_OGT_HIGH_SENSE_OFFSET = 2
        IC_OGT_SELFTEST_12_OGT_HIGH_SENSE_RESET = 0x0
        IC_OGT_SELFTEST_12_GUARD = 0x8
        IC_OGT_SELFTEST_12_GUARD_OFFSET = 3
        IC_OGT_SELFTEST_12_GUARD_RESET = 0x0
        IC_OGT_SELFTEST_12_OGT_LOW_SENSE = 0x10
        IC_OGT_SELFTEST_12_OGT_LOW_SENSE_OFFSET = 4
        IC_OGT_SELFTEST_12_OGT_LOW_SENSE_RESET = 0x0
        # Definitions for System_System::IC_TIMER_STATUS_12
        IC_TIMER_STATUS_12 = 0x1e020c
        IC_TIMER_STATUS_12_IC_TIMER_STATUS = 0x7f
        IC_TIMER_STATUS_12_IC_TIMER_STATUS_OFFSET = 0
        IC_TIMER_STATUS_12_IC_TIMER_STATUS_RESET = 0x0
        # Definitions for System_System::IC_TIMER_RESET_12
        IC_TIMER_RESET_12 = 0x1e0210
        IC_TIMER_RESET_12_SOFT_STOP_SGT = 0x1
        IC_TIMER_RESET_12_SOFT_STOP_SGT_OFFSET = 0
        IC_TIMER_RESET_12_SOFT_STOP_SGT_RESET = 0x0
        IC_TIMER_RESET_12_SOFT_STOP_CGT = 0x2
        IC_TIMER_RESET_12_SOFT_STOP_CGT_OFFSET = 1
        IC_TIMER_RESET_12_SOFT_STOP_CGT_RESET = 0x0
        IC_TIMER_RESET_12_SOFT_STOP_MGT = 0x4
        IC_TIMER_RESET_12_SOFT_STOP_MGT_OFFSET = 2
        IC_TIMER_RESET_12_SOFT_STOP_MGT_RESET = 0x0
        IC_TIMER_RESET_12_SOFT_STOP_OGTL = 0x8
        IC_TIMER_RESET_12_SOFT_STOP_OGTL_OFFSET = 3
        IC_TIMER_RESET_12_SOFT_STOP_OGTL_RESET = 0x0
        IC_TIMER_RESET_12_SOFT_STOP_OGTH = 0x10
        IC_TIMER_RESET_12_SOFT_STOP_OGTH_OFFSET = 4
        IC_TIMER_RESET_12_SOFT_STOP_OGTH_RESET = 0x0
        IC_TIMER_RESET_12_SOFT_STOP_GTRIG = 0x20
        IC_TIMER_RESET_12_SOFT_STOP_GTRIG_OFFSET = 5
        IC_TIMER_RESET_12_SOFT_STOP_GTRIG_RESET = 0x0
        IC_TIMER_RESET_12_NONAME = 0x40
        IC_TIMER_RESET_12_NONAME_OFFSET = 6
        IC_TIMER_RESET_12_NONAME_RESET = 0x0
        IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL = 0x80
        IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL_OFFSET = 7
        IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL_RESET = 0x0
        IC_TIMER_RESET_12_SOFT_STOP_TMU = 0x100
        IC_TIMER_RESET_12_SOFT_STOP_TMU_OFFSET = 8
        IC_TIMER_RESET_12_SOFT_STOP_TMU_RESET = 0x0
        # Definitions for System_System::IC_MEAS_DATA_LOW_12
        IC_MEAS_DATA_LOW_12 = 0x1e0300
        IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW = 0xffff
        IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW_OFFSET = 0
        IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW_RESET = 0x0
        # Definitions for System_System::IC_MEAS_DATA_HIGH_12
        IC_MEAS_DATA_HIGH_12 = 0x1e0304
        IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH = 0xffff
        IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH_OFFSET = 0
        IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH_RESET = 0x0
        # Definitions for System_System::IC_ADC_IN_SELECT_12
        IC_ADC_IN_SELECT_12 = 0x1e0308
        IC_ADC_IN_SELECT_12_ADC_IN_SEL0 = 0x1
        IC_ADC_IN_SELECT_12_ADC_IN_SEL0_OFFSET = 0
        IC_ADC_IN_SELECT_12_ADC_IN_SEL0_RESET = 0x0
        IC_ADC_IN_SELECT_12_ADC_IN_SEL1 = 0x2
        IC_ADC_IN_SELECT_12_ADC_IN_SEL1_OFFSET = 1
        IC_ADC_IN_SELECT_12_ADC_IN_SEL1_RESET = 0x0
        # Definitions for System_System::IC_FILTER_SEL_12
        IC_FILTER_SEL_12 = 0x1e030c
        IC_FILTER_SEL_12_FILTER_SEL0 = 0x1
        IC_FILTER_SEL_12_FILTER_SEL0_OFFSET = 0
        IC_FILTER_SEL_12_FILTER_SEL0_RESET = 0x0
        IC_FILTER_SEL_12_FILTER_SEL1 = 0x2
        IC_FILTER_SEL_12_FILTER_SEL1_OFFSET = 1
        IC_FILTER_SEL_12_FILTER_SEL1_RESET = 0x0
        # Definitions for System_System::IC_NUM_SAMPLES_12
        IC_NUM_SAMPLES_12 = 0x1e0310
        IC_NUM_SAMPLES_12_IC_NUM_SAMPLES = 0xffff
        IC_NUM_SAMPLES_12_IC_NUM_SAMPLES_OFFSET = 0
        IC_NUM_SAMPLES_12_IC_NUM_SAMPLES_RESET = 0x0
        # Definitions for System_System::IC_DIGITIZER_MODE_12
        IC_DIGITIZER_MODE_12 = 0x1e0314
        IC_DIGITIZER_MODE_12_BUSY = 0x1
        IC_DIGITIZER_MODE_12_BUSY_OFFSET = 0
        IC_DIGITIZER_MODE_12_BUSY_RESET = 0x0
        IC_DIGITIZER_MODE_12_UNDERFLOW = 0x2
        IC_DIGITIZER_MODE_12_UNDERFLOW_OFFSET = 1
        IC_DIGITIZER_MODE_12_UNDERFLOW_RESET = 0x0
        IC_DIGITIZER_MODE_12_OVERFLOW = 0x4
        IC_DIGITIZER_MODE_12_OVERFLOW_OFFSET = 2
        IC_DIGITIZER_MODE_12_OVERFLOW_RESET = 0x0
        IC_DIGITIZER_MODE_12_ADDR_RST_MODE = 0x8
        IC_DIGITIZER_MODE_12_ADDR_RST_MODE_OFFSET = 3
        IC_DIGITIZER_MODE_12_ADDR_RST_MODE_RESET = 0x0
        IC_DIGITIZER_MODE_12_TRIGGER_LATCH = 0x10
        IC_DIGITIZER_MODE_12_TRIGGER_LATCH_OFFSET = 4
        IC_DIGITIZER_MODE_12_TRIGGER_LATCH_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_FREQ_LOW_12
        IC_SAMPLE_FREQ_LOW_12 = 0x1e0318
        IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW = 0xffff
        IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW_OFFSET = 0
        IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_FREQ_HIGH_12
        IC_SAMPLE_FREQ_HIGH_12 = 0x1e031c
        IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH = 0x7f
        IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH_OFFSET = 0
        IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH_RESET = 0x0
        # Definitions for System_System::IC_SAMPLE_COUNT_12
        IC_SAMPLE_COUNT_12 = 0x1e0320
        IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT = 0xffff
        IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT_OFFSET = 0
        IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT_RESET = 0x0
        # Definitions for System_System::IC_RESET_RAM_ADDR_12
        IC_RESET_RAM_ADDR_12 = 0x1e0324
        IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR = 0x1
        IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR_OFFSET = 0
        IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR_RESET = 0x0
        IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR = 0x2
        IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR_OFFSET = 1
        IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR_RESET = 0x0
        IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH = 0x4
        IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH_OFFSET = 2
        IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH_RESET = 0x0
        # Definitions for System_System::IC_MEAS_RAM_ADDR_12
        IC_MEAS_RAM_ADDR_12 = 0x1e0328
        IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR = 0x1fff
        IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_OFFSET = 0
        IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_RESET = 0x0
        IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID = 0x2000
        IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID_OFFSET = 13
        IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID_RESET = 0x0
        # Definitions for System_System::IC_DIG_RAM_POS_12
        IC_DIG_RAM_POS_12 = 0x1e032c
        IC_DIG_RAM_POS_12_IC_DIG_RAM_POS = 0x3fff
        IC_DIG_RAM_POS_12_IC_DIG_RAM_POS_OFFSET = 0
        IC_DIG_RAM_POS_12_IC_DIG_RAM_POS_RESET = 0x0
        # Definitions for System_System::IC_ADC_VALUE_12
        IC_ADC_VALUE_12 = 0x1e0330
        IC_ADC_VALUE_12_IC_ADC_VALUE = 0xffff
        IC_ADC_VALUE_12_IC_ADC_VALUE_OFFSET = 0
        IC_ADC_VALUE_12_IC_ADC_VALUE_RESET = 0x0
        # Definitions for System_System::IC_ADC_TESTREG2_12
        IC_ADC_TESTREG2_12 = 0x1e0334
        IC_ADC_TESTREG2_12_IC_ADC_TESTREG2 = 0xffff
        IC_ADC_TESTREG2_12_IC_ADC_TESTREG2_OFFSET = 0
        IC_ADC_TESTREG2_12_IC_ADC_TESTREG2_RESET = 0x0
        # Definitions for System_System::IC_DA_TEST_REG_12
        IC_DA_TEST_REG_12 = 0x1e0338
        IC_DA_TEST_REG_12_IC_DA_TEST_REG = 0xff
        IC_DA_TEST_REG_12_IC_DA_TEST_REG_OFFSET = 0
        IC_DA_TEST_REG_12_IC_DA_TEST_REG_RESET = 0x0
        # Definitions for System_System::IC_DIFF_AMP_RANGE_12
        IC_DIFF_AMP_RANGE_12 = 0x1e0340
        IC_DIFF_AMP_RANGE_12_RANGE0 = 0x1
        IC_DIFF_AMP_RANGE_12_RANGE0_OFFSET = 0
        IC_DIFF_AMP_RANGE_12_RANGE0_RESET = 0x0
        IC_DIFF_AMP_RANGE_12_RANGE1 = 0x2
        IC_DIFF_AMP_RANGE_12_RANGE1_OFFSET = 1
        IC_DIFF_AMP_RANGE_12_RANGE1_RESET = 0x0
        IC_DIFF_AMP_RANGE_12_EXT_SEL = 0x1f
        IC_DIFF_AMP_RANGE_12_EXT_SEL_OFFSET = 0
        IC_DIFF_AMP_RANGE_12_EXT_SEL_RESET = 0x0
        IC_DIFF_AMP_RANGE_12_EXT_INVERT = 0x20
        IC_DIFF_AMP_RANGE_12_EXT_INVERT_OFFSET = 5
        IC_DIFF_AMP_RANGE_12_EXT_INVERT_RESET = 0x0
    class VIS16_LS : #Cal
        # Definitions for Cal_Cal::LS_CAL_RLYS1
        LS_CAL_RLYS1 = 0x178040
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9 = 0x1
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9_OFFSET = 0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9 = 0x2
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9_OFFSET = 1
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9 = 0x4
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9_OFFSET = 2
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10 = 0x8
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10_OFFSET = 3
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10 = 0x10
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10_OFFSET = 4
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10 = 0x20
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10_OFFSET = 5
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11 = 0x40
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11_OFFSET = 6
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11 = 0x80
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11_OFFSET = 7
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6 = 0x100
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6_OFFSET = 8
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6 = 0x200
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6_OFFSET = 9
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7 = 0x400
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7_OFFSET = 10
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7 = 0x800
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7_OFFSET = 11
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7 = 0x1000
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7_OFFSET = 12
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8 = 0x2000
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8_OFFSET = 13
        LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8 = 0x4000
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8_OFFSET = 14
        LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8_RESET = 0x0
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8 = 0x8000
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8_OFFSET = 15
        LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8_RESET = 0x0
        # Definitions for Cal_Cal::LS_CAL_RLYS2
        LS_CAL_RLYS2 = 0x178044
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3 = 0x1
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3_OFFSET = 0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4 = 0x2
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4_OFFSET = 1
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4 = 0x4
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4_OFFSET = 2
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4 = 0x8
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4_OFFSET = 3
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5 = 0x10
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5_OFFSET = 4
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5 = 0x20
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5_OFFSET = 5
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5 = 0x40
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5_OFFSET = 6
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6 = 0x80
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6_OFFSET = 7
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1 = 0x100
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1_OFFSET = 8
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1 = 0x200
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1_OFFSET = 9
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1 = 0x400
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1_OFFSET = 10
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2 = 0x800
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2_OFFSET = 11
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2 = 0x1000
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2_OFFSET = 12
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2 = 0x2000
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2_OFFSET = 13
        LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3 = 0x4000
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3_OFFSET = 14
        LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3_RESET = 0x0
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3 = 0x8000
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3_OFFSET = 15
        LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3_RESET = 0x0
        # Definitions for Cal_Cal::LS_CAL_RLYS3
        LS_CAL_RLYS3 = 0x178048
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12 = 0x1
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12_OFFSET = 0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12 = 0x2
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12_OFFSET = 1
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12 = 0x4
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12_OFFSET = 2
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13 = 0x8
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13_OFFSET = 3
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13 = 0x10
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13_OFFSET = 4
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13 = 0x20
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13_OFFSET = 5
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14 = 0x40
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14_OFFSET = 6
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11 = 0x80
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11_OFFSET = 7
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14 = 0x100
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14_OFFSET = 8
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15 = 0x200
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15_OFFSET = 9
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15 = 0x400
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15_OFFSET = 10
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15 = 0x800
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15_OFFSET = 11
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16 = 0x1000
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16_OFFSET = 12
        LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16 = 0x2000
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16_OFFSET = 13
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16 = 0x4000
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16_OFFSET = 14
        LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16_RESET = 0x0
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14 = 0x8000
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14_OFFSET = 15
        LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14_RESET = 0x0
        # Definitions for Cal_Cal::LS_CAL_LOADS
        LS_CAL_LOADS = 0x17804c
        LS_CAL_LOADS_CAL_LOAD_10R = 0x1
        LS_CAL_LOADS_CAL_LOAD_10R_OFFSET = 0
        LS_CAL_LOADS_CAL_LOAD_10R_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_100R = 0x2
        LS_CAL_LOADS_CAL_LOAD_100R_OFFSET = 1
        LS_CAL_LOADS_CAL_LOAD_100R_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_10K = 0x4
        LS_CAL_LOADS_CAL_LOAD_10K_OFFSET = 2
        LS_CAL_LOADS_CAL_LOAD_10K_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_1M = 0x8
        LS_CAL_LOADS_CAL_LOAD_1M_OFFSET = 3
        LS_CAL_LOADS_CAL_LOAD_1M_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_10M = 0x10
        LS_CAL_LOADS_CAL_LOAD_10M_OFFSET = 4
        LS_CAL_LOADS_CAL_LOAD_10M_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_10R_10K_S = 0x20
        LS_CAL_LOADS_CAL_LOAD_10R_10K_S_OFFSET = 5
        LS_CAL_LOADS_CAL_LOAD_10R_10K_S_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_1M_10M_S = 0x40
        LS_CAL_LOADS_CAL_LOAD_1M_10M_S_OFFSET = 6
        LS_CAL_LOADS_CAL_LOAD_1M_10M_S_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_10R_10K_F = 0x80
        LS_CAL_LOADS_CAL_LOAD_10R_10K_F_OFFSET = 7
        LS_CAL_LOADS_CAL_LOAD_10R_10K_F_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S = 0x100
        LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S_OFFSET = 8
        LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S_RESET = 0x0
        LS_CAL_LOADS_CAL_LOAD_1K = 0x200
        LS_CAL_LOADS_CAL_LOAD_1K_OFFSET = 9
        LS_CAL_LOADS_CAL_LOAD_1K_RESET = 0x0
        # Definitions for Cal_Cal::LS_CAL_GND_RLYS
        LS_CAL_GND_RLYS = 0x178050
        LS_CAL_GND_RLYS_CAL_LO_F_AGND = 0x1
        LS_CAL_GND_RLYS_CAL_LO_F_AGND_OFFSET = 0
        LS_CAL_GND_RLYS_CAL_LO_F_AGND_RESET = 0x0
        LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND = 0x2
        LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND_OFFSET = 1
        LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND_RESET = 0x0
        LS_CAL_GND_RLYS_SPARE = 0x4
        LS_CAL_GND_RLYS_SPARE_OFFSET = 2
        LS_CAL_GND_RLYS_SPARE_RESET = 0x0
        # Definitions for Cal_Cal::LS_CAL_ST_MUX
        LS_CAL_ST_MUX = 0x178060
        LS_CAL_ST_MUX_CAL_GND_SP_LO_S = 0x1
        LS_CAL_ST_MUX_CAL_GND_SP_LO_S_OFFSET = 0
        LS_CAL_ST_MUX_CAL_GND_SP_LO_S_RESET = 0x0
        LS_CAL_ST_MUX_CAL_STMUX_HI_S = 0x2
        LS_CAL_ST_MUX_CAL_STMUX_HI_S_OFFSET = 1
        LS_CAL_ST_MUX_CAL_STMUX_HI_S_RESET = 0x0
 
        #class VIS16_LS : #JTAG
        # Definitions for JTAG_JTAG::LS_JTAG_CSR
        LS_JTAG_CSR = 0x178200
        LS_JTAG_CSR_LS_JTAG_CSR_WAIT = 0x1
        LS_JTAG_CSR_LS_JTAG_CSR_WAIT_OFFSET = 0
        LS_JTAG_CSR_LS_JTAG_CSR_WAIT_RESET = 0x0
        LS_JTAG_CSR_LS_JTAG_CSR_TX = 0x2
        LS_JTAG_CSR_LS_JTAG_CSR_TX_OFFSET = 1
        LS_JTAG_CSR_LS_JTAG_CSR_TX_RESET = 0x0
        LS_JTAG_CSR_LS_JTAG_CSR_EOT = 0x4
        LS_JTAG_CSR_LS_JTAG_CSR_EOT_OFFSET = 2
        LS_JTAG_CSR_LS_JTAG_CSR_EOT_RESET = 0x0
        # Definitions for JTAG_JTAG::LS_JTAG_BIT_CNT
        LS_JTAG_BIT_CNT = 0x178204
        LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT = 0xffff
        LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT_OFFSET = 0
        LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT_RESET = 0x0
        # Definitions for JTAG_JTAG::LS_JTAG_TMS
        LS_JTAG_TMS = 0x178208
        LS_JTAG_TMS_LS_JTAG_TMS = 0xffff
        LS_JTAG_TMS_LS_JTAG_TMS_OFFSET = 0
        LS_JTAG_TMS_LS_JTAG_TMS_RESET = 0x0
        # Definitions for JTAG_JTAG::LS_JTAG_TDI
        LS_JTAG_TDI = 0x17820c
        LS_JTAG_TDI_LS_JTAG_TDI = 0xffff
        LS_JTAG_TDI_LS_JTAG_TDI_OFFSET = 0
        LS_JTAG_TDI_LS_JTAG_TDI_RESET = 0x0
        # Definitions for JTAG_JTAG::LS_JTAG_TDO
        LS_JTAG_TDO = 0x178210
        LS_JTAG_TDO_LS_JTAG_TDO = 0xffff
        LS_JTAG_TDO_LS_JTAG_TDO_OFFSET = 0
        LS_JTAG_TDO_LS_JTAG_TDO_RESET = 0x0
        # Definitions for JTAG_JTAG::LS_JTAG_TCK
        LS_JTAG_TCK = 0x178214
        LS_JTAG_TCK_LS_JTAG_TCK = 0xffff
        LS_JTAG_TCK_LS_JTAG_TCK_OFFSET = 0
        LS_JTAG_TCK_LS_JTAG_TCK_RESET = 0x0
        # Definitions for JTAG_JTAG::LS_JTAG_DIR
        LS_JTAG_DIR = 0x178218
        LS_JTAG_DIR_LS_JTAG_DIR = 0x1
        LS_JTAG_DIR_LS_JTAG_DIR_OFFSET = 0
        LS_JTAG_DIR_LS_JTAG_DIR_RESET = 0x0
        # Definitions for JTAG_JTAG::LS_JTAG_BITCNT
        LS_JTAG_BITCNT = 0x17821c
        LS_JTAG_BITCNT_LS_JTAG_BITCNT = 0x3fff
        LS_JTAG_BITCNT_LS_JTAG_BITCNT_OFFSET = 0
        LS_JTAG_BITCNT_LS_JTAG_BITCNT_RESET = 0x0
 
        #class VIS16_LS : #Localbus
        # Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSIF_LO
        LS_SERBUS_TX_CNT_LSIF_LO = 0x1780a0
        LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO = 0xffff
        LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO_OFFSET = 0
        LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO_RESET = 0x0
        # Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSIF_HI
        LS_SERBUS_TX_CNT_LSIF_HI = 0x1780a4
        LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI = 0xffff
        LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI_OFFSET = 0
        LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI_RESET = 0x0
        # Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSIF_LO
        LS_SERBUS_RX_CNT_LSIF_LO = 0x1780a8
        LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO = 0xffff
        LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO_OFFSET = 0
        LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO_RESET = 0x0
        # Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSIF_HI
        LS_SERBUS_RX_CNT_LSIF_HI = 0x1780ac
        LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI = 0xffff
        LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI_OFFSET = 0
        LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI_RESET = 0x0
        # Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSCH_LO
        LS_SERBUS_TX_CNT_LSCH_LO = 0x1780e0
        LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO = 0xffff
        LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO_OFFSET = 0
        LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO_RESET = 0x0
        # Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSCH_HI
        LS_SERBUS_TX_CNT_LSCH_HI = 0x1780e4
        LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI = 0xffff
        LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI_OFFSET = 0
        LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI_RESET = 0x0
        # Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSCH_LO
        LS_SERBUS_RX_CNT_LSCH_LO = 0x1780f0
        LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO = 0xffff
        LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO_OFFSET = 0
        LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO_RESET = 0x0
        # Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSCH_HI
        LS_SERBUS_RX_CNT_LSCH_HI = 0x1780f4
        LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI = 0xffff
        LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI_OFFSET = 0
        LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI_RESET = 0x0
 
        #class VIS16_LS : #Mux
        # Definitions for Mux_Mux::LS_ST_MUX1
        LS_ST_MUX1 = 0x178064
        LS_ST_MUX1_P3V3 = 0x1
        LS_ST_MUX1_P3V3_OFFSET = 0
        LS_ST_MUX1_P3V3_RESET = 0x0
        LS_ST_MUX1_P2V5 = 0x2
        LS_ST_MUX1_P2V5_OFFSET = 1
        LS_ST_MUX1_P2V5_RESET = 0x0
        LS_ST_MUX1_P1V8 = 0x4
        LS_ST_MUX1_P1V8_OFFSET = 2
        LS_ST_MUX1_P1V8_RESET = 0x0
        LS_ST_MUX1_P1V2 = 0x8
        LS_ST_MUX1_P1V2_OFFSET = 3
        LS_ST_MUX1_P1V2_RESET = 0x0
        LS_ST_MUX1_PCI_GND = 0x10
        LS_ST_MUX1_PCI_GND_OFFSET = 4
        LS_ST_MUX1_PCI_GND_RESET = 0x0
        LS_ST_MUX1_NOT_USED_1 = 0x20
        LS_ST_MUX1_NOT_USED_1_OFFSET = 5
        LS_ST_MUX1_NOT_USED_1_RESET = 0x0
        LS_ST_MUX1_NOT_USED_2 = 0x40
        LS_ST_MUX1_NOT_USED_2_OFFSET = 6
        LS_ST_MUX1_NOT_USED_2_RESET = 0x0
        LS_ST_MUX1_REF3V0 = 0x80
        LS_ST_MUX1_REF3V0_OFFSET = 7
        LS_ST_MUX1_REF3V0_RESET = 0x0
        LS_ST_MUX1_P72V = 0x100
        LS_ST_MUX1_P72V_OFFSET = 8
        LS_ST_MUX1_P72V_RESET = 0x0
        LS_ST_MUX1_P36V = 0x200
        LS_ST_MUX1_P36V_OFFSET = 9
        LS_ST_MUX1_P36V_RESET = 0x0
        LS_ST_MUX1_P24V = 0x400
        LS_ST_MUX1_P24V_OFFSET = 10
        LS_ST_MUX1_P24V_RESET = 0x0
        LS_ST_MUX1_N72V = 0x800
        LS_ST_MUX1_N72V_OFFSET = 11
        LS_ST_MUX1_N72V_RESET = 0x0
        LS_ST_MUX1_N36V = 0x1000
        LS_ST_MUX1_N36V_OFFSET = 12
        LS_ST_MUX1_N36V_RESET = 0x0
        LS_ST_MUX1_N24V = 0x2000
        LS_ST_MUX1_N24V_OFFSET = 13
        LS_ST_MUX1_N24V_RESET = 0x0
        LS_ST_MUX1_P15V0 = 0x4000
        LS_ST_MUX1_P15V0_OFFSET = 14
        LS_ST_MUX1_P15V0_RESET = 0x0
        LS_ST_MUX1_N15V0 = 0x8000
        LS_ST_MUX1_N15V0_OFFSET = 15
        LS_ST_MUX1_N15V0_RESET = 0x0
        # Definitions for Mux_Mux::LS_ST_MUX2
        LS_ST_MUX2 = 0x178068
        LS_ST_MUX2_P6V0 = 0x1
        LS_ST_MUX2_P6V0_OFFSET = 0
        LS_ST_MUX2_P6V0_RESET = 0x0
        LS_ST_MUX2_REF2V5 = 0x2
        LS_ST_MUX2_REF2V5_OFFSET = 1
        LS_ST_MUX2_REF2V5_RESET = 0x0
        LS_ST_MUX2_SPCAL = 0x4
        LS_ST_MUX2_SPCAL_OFFSET = 2
        LS_ST_MUX2_SPCAL_RESET = 0x0
        LS_ST_MUX2_DAC_CH0 = 0x8
        LS_ST_MUX2_DAC_CH0_OFFSET = 3
        LS_ST_MUX2_DAC_CH0_RESET = 0x0
        LS_ST_MUX2_N6V0_CH0_3 = 0x10
        LS_ST_MUX2_N6V0_CH0_3_OFFSET = 4
        LS_ST_MUX2_N6V0_CH0_3_RESET = 0x0
        LS_ST_MUX2_N6V0_CH4_7 = 0x20
        LS_ST_MUX2_N6V0_CH4_7_OFFSET = 5
        LS_ST_MUX2_N6V0_CH4_7_RESET = 0x0
        LS_ST_MUX2_N6V0_CH8_11 = 0x40
        LS_ST_MUX2_N6V0_CH8_11_OFFSET = 6
        LS_ST_MUX2_N6V0_CH8_11_RESET = 0x0
        LS_ST_MUX2_N6V0_CH12_15 = 0x80
        LS_ST_MUX2_N6V0_CH12_15_OFFSET = 7
        LS_ST_MUX2_N6V0_CH12_15_RESET = 0x0
        LS_ST_MUX2_100US = 0x100
        LS_ST_MUX2_100US_OFFSET = 8
        LS_ST_MUX2_100US_RESET = 0x0
 
        #class VIS16_LS : #Status
        # Definitions for Status_Status::LS_TEMP1_SENSOR
        LS_TEMP1_SENSOR = 0x178100
        LS_TEMP1_SENSOR_LS_TEMP1_SENSOR = 0xff80
        LS_TEMP1_SENSOR_LS_TEMP1_SENSOR_OFFSET = 7
        LS_TEMP1_SENSOR_LS_TEMP1_SENSOR_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP1_CFG
        LS_TEMP1_CFG = 0x178104
        LS_TEMP1_CFG_LS_TEMP1_CFG = 0xff
        LS_TEMP1_CFG_LS_TEMP1_CFG_OFFSET = 0
        LS_TEMP1_CFG_LS_TEMP1_CFG_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP1_LOW_LIMIT
        LS_TEMP1_LOW_LIMIT = 0x178108
        LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT = 0xff80
        LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT_OFFSET = 7
        LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP1_HIGH_LIMIT
        LS_TEMP1_HIGH_LIMIT = 0x17810c
        LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT = 0xff80
        LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT_OFFSET = 7
        LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP2_SENSOR
        LS_TEMP2_SENSOR = 0x178110
        LS_TEMP2_SENSOR_LS_TEMP2_SENSOR = 0xff80
        LS_TEMP2_SENSOR_LS_TEMP2_SENSOR_OFFSET = 7
        LS_TEMP2_SENSOR_LS_TEMP2_SENSOR_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP2_CFG
        LS_TEMP2_CFG = 0x178114
        LS_TEMP2_CFG_LS_TEMP2_CFG = 0xff
        LS_TEMP2_CFG_LS_TEMP2_CFG_OFFSET = 0
        LS_TEMP2_CFG_LS_TEMP2_CFG_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP2_LOW_LIMIT
        LS_TEMP2_LOW_LIMIT = 0x178118
        LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT = 0xff80
        LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT_OFFSET = 7
        LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP2_HIGH_LIMIT
        LS_TEMP2_HIGH_LIMIT = 0x17811c
        LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT = 0xff80
        LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT_OFFSET = 7
        LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP3_SENSOR
        LS_TEMP3_SENSOR = 0x178120
        LS_TEMP3_SENSOR_LS_TEMP3_SENSOR = 0xff80
        LS_TEMP3_SENSOR_LS_TEMP3_SENSOR_OFFSET = 7
        LS_TEMP3_SENSOR_LS_TEMP3_SENSOR_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP3_CFG
        LS_TEMP3_CFG = 0x178124
        LS_TEMP3_CFG_LS_TEMP3_CFG = 0xff
        LS_TEMP3_CFG_LS_TEMP3_CFG_OFFSET = 0
        LS_TEMP3_CFG_LS_TEMP3_CFG_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP3_LOW_LIMIT
        LS_TEMP3_LOW_LIMIT = 0x178128
        LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT = 0xff80
        LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT_OFFSET = 7
        LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP3_HIGH_LIMIT
        LS_TEMP3_HIGH_LIMIT = 0x17812c
        LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT = 0xff80
        LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT_OFFSET = 7
        LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP4_SENSOR
        LS_TEMP4_SENSOR = 0x178130
        LS_TEMP4_SENSOR_LS_TEMP4_SENSOR = 0xff80
        LS_TEMP4_SENSOR_LS_TEMP4_SENSOR_OFFSET = 7
        LS_TEMP4_SENSOR_LS_TEMP4_SENSOR_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP4_CFG
        LS_TEMP4_CFG = 0x178134
        LS_TEMP4_CFG_LS_TEMP4_CFG = 0xff
        LS_TEMP4_CFG_LS_TEMP4_CFG_OFFSET = 0
        LS_TEMP4_CFG_LS_TEMP4_CFG_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP4_LOW_LIMIT
        LS_TEMP4_LOW_LIMIT = 0x178138
        LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT = 0xff80
        LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT_OFFSET = 7
        LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT_RESET = 0x0
        # Definitions for Status_Status::LS_TEMP4_HIGH_LIMIT
        LS_TEMP4_HIGH_LIMIT = 0x17813c
        LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT = 0xff80
        LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT_OFFSET = 7
        LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT_RESET = 0x0
        # Definitions for Status_Status::LS_OFS_REG
        LS_OFS_REG = 0x180510
        LS_OFS_REG_LS_OFS_REG = 0xffff
        LS_OFS_REG_LS_OFS_REG_OFFSET = 0
        LS_OFS_REG_LS_OFS_REG_RESET = 0x0
        # Definitions for Status_Status::LS_COMP_TEST_REG
        LS_COMP_TEST_REG = 0x180514
        LS_COMP_TEST_REG_LS_COMP_TEST_REG = 0xffff
        LS_COMP_TEST_REG_LS_COMP_TEST_REG_OFFSET = 0
        LS_COMP_TEST_REG_LS_COMP_TEST_REG_RESET = 0x0
        # Definitions for Status_Status::LS_RAM_OFFSET
        LS_RAM_OFFSET = 0x180900
        LS_RAM_OFFSET_LS_RAM_OFFSET = 0xffff
        LS_RAM_OFFSET_LS_RAM_OFFSET_OFFSET = 0
        LS_RAM_OFFSET_LS_RAM_OFFSET_RESET = 0x0
 
        #class VIS16_LS : #System
        # Definitions for System_System::LS_PLD_VER
        LS_PLD_VER = 0x178034
        LS_PLD_VER_LS_PLD_VER = 0xffff
        LS_PLD_VER_LS_PLD_VER_OFFSET = 0
        LS_PLD_VER_LS_PLD_VER_RESET = 0x0
        # Definitions for System_System::LS_REG_TEST
        LS_REG_TEST = 0x178038
        LS_REG_TEST_LS_REG_TEST = 0xffff
        LS_REG_TEST_LS_REG_TEST_OFFSET = 0
        LS_REG_TEST_LS_REG_TEST_RESET = 0x0
        # Definitions for System_System::LS_SUPPLY_STATUS
        LS_SUPPLY_STATUS = 0x178070
        LS_SUPPLY_STATUS_P6V0_FAIL = 0x1
        LS_SUPPLY_STATUS_P6V0_FAIL_OFFSET = 0
        LS_SUPPLY_STATUS_P6V0_FAIL_RESET = 0x0
        LS_SUPPLY_STATUS_P12V_FAIL = 0x2
        LS_SUPPLY_STATUS_P12V_FAIL_OFFSET = 1
        LS_SUPPLY_STATUS_P12V_FAIL_RESET = 0x0
        LS_SUPPLY_STATUS_P36V_FAIL = 0x4
        LS_SUPPLY_STATUS_P36V_FAIL_OFFSET = 2
        LS_SUPPLY_STATUS_P36V_FAIL_RESET = 0x0
        LS_SUPPLY_STATUS_P72V_FAIL = 0x8
        LS_SUPPLY_STATUS_P72V_FAIL_OFFSET = 3
        LS_SUPPLY_STATUS_P72V_FAIL_RESET = 0x0
        LS_SUPPLY_STATUS_N6V0_CH1_FAIL = 0x10
        LS_SUPPLY_STATUS_N6V0_CH1_FAIL_OFFSET = 4
        LS_SUPPLY_STATUS_N6V0_CH1_FAIL_RESET = 0x0
        LS_SUPPLY_STATUS_N36V_FAIL = 0x20
        LS_SUPPLY_STATUS_N36V_FAIL_OFFSET = 5
        LS_SUPPLY_STATUS_N36V_FAIL_RESET = 0x0
        LS_SUPPLY_STATUS_N72V_FAIL = 0x40
        LS_SUPPLY_STATUS_N72V_FAIL_OFFSET = 6
        LS_SUPPLY_STATUS_N72V_FAIL_RESET = 0x0
        # Definitions for System_System::LS_PLD_BUILD
        LS_PLD_BUILD = 0x1780ec
        LS_PLD_BUILD_LS_PLD_BUILD = 0xffff
        LS_PLD_BUILD_LS_PLD_BUILD_OFFSET = 0
        LS_PLD_BUILD_LS_PLD_BUILD_RESET = 0x0
        # Definitions for System_System::LS_PIN_TEST_CR
        LS_PIN_TEST_CR = 0x1780f8
        LS_PIN_TEST_CR_LS_PIN_TEST_CR = 0xffff
        LS_PIN_TEST_CR_LS_PIN_TEST_CR_OFFSET = 0
        LS_PIN_TEST_CR_LS_PIN_TEST_CR_RESET = 0x0
        # Definitions for System_System::LS_PIN_TEST_TO
        LS_PIN_TEST_TO = 0x1780fc
        LS_PIN_TEST_TO_LS_PIN_TEST_TO = 0xffff
        LS_PIN_TEST_TO_LS_PIN_TEST_TO_OFFSET = 0
        LS_PIN_TEST_TO_LS_PIN_TEST_TO_RESET = 0x0
 
        #class VIS16_LS : #Trigger
        # Definitions for Trigger_Trigger::LS_TRIG_IC_RB
        LS_TRIG_IC_RB = 0x1780b4
        LS_TRIG_IC_RB_LS_TRIG_IC_RB = 0xffff
        LS_TRIG_IC_RB_LS_TRIG_IC_RB_OFFSET = 0
        LS_TRIG_IC_RB_LS_TRIG_IC_RB_RESET = 0x0
        # Definitions for Trigger_Trigger::LS_TRIG_TX_CNT
        LS_TRIG_TX_CNT = 0x1780b8
        LS_TRIG_TX_CNT_LS_TRIG_TX_CNT = 0xffff
        LS_TRIG_TX_CNT_LS_TRIG_TX_CNT_OFFSET = 0
        LS_TRIG_TX_CNT_LS_TRIG_TX_CNT_RESET = 0x0
        # Definitions for Trigger_Trigger::LS_TRIG_RX_CNT
        LS_TRIG_RX_CNT = 0x1780bc
        LS_TRIG_RX_CNT_LS_TRIG_RX_CNT = 0xffff
        LS_TRIG_RX_CNT_LS_TRIG_RX_CNT_OFFSET = 0
        LS_TRIG_RX_CNT_LS_TRIG_RX_CNT_RESET = 0x0
        # Definitions for Trigger_Trigger::LS_TRIG_DIRECT
        LS_TRIG_DIRECT = 0x178a00
        LS_TRIG_DIRECT_TRIGGERX_DIR = 0x7
        LS_TRIG_DIRECT_TRIGGERX_DIR_OFFSET = 0
        LS_TRIG_DIRECT_TRIGGERX_DIR_RESET = 0x0
        LS_TRIG_DIRECT_CH_SELECTION = 0x18
        LS_TRIG_DIRECT_CH_SELECTION_OFFSET = 3
        LS_TRIG_DIRECT_CH_SELECTION_RESET = 0x0
        # Definitions for Trigger_Trigger::LS_TRIG_IN
        LS_TRIG_IN = 0x178a40
        LS_TRIG_IN_LS_TRIG_IN_MUX = 0x7
        LS_TRIG_IN_LS_TRIG_IN_MUX_OFFSET = 0
        LS_TRIG_IN_LS_TRIG_IN_MUX_RESET = 0x0
        LS_TRIG_IN_LS_TRIG_IN_MODE = 0x30
        LS_TRIG_IN_LS_TRIG_IN_MODE_OFFSET = 4
        LS_TRIG_IN_LS_TRIG_IN_MODE_RESET = 0x0
        # Definitions for Trigger_Trigger::LS_TRIG_OUT
        LS_TRIG_OUT = 0x178a80
        LS_TRIG_OUT_LS_TRIG_OUT_MUX = 0xf
        LS_TRIG_OUT_LS_TRIG_OUT_MUX_OFFSET = 0
        LS_TRIG_OUT_LS_TRIG_OUT_MUX_RESET = 0x0
        LS_TRIG_OUT_LS_TRIG_OUT_MODE = 0x30
        LS_TRIG_OUT_LS_TRIG_OUT_MODE_OFFSET = 4
        LS_TRIG_OUT_LS_TRIG_OUT_MODE_RESET = 0x0
