#if !defined(_THCTL_H_)
#define _THCTL_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace THCTL {
    namespace SEG0 {
      namespace CPIN { 
     // Begin Module CPI_Seg0_Page01
        // Definitions for CPI_Seg0_Page01::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000;
        constexpr   int SEG_DIAG_B3_OFFSET = 24;
        constexpr   int SEG_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        constexpr   int SEG_DIAG_B2_OFFSET = 16;
        constexpr   int SEG_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        constexpr   int SEG_DIAG_B1_OFFSET = 8;
        constexpr   int SEG_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        constexpr   int SEG_DIAG_N1_OFFSET = 4;
        constexpr   int SEG_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        constexpr   int SEG_DIAG_N0_OFFSET = 0;
        constexpr   int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_STATL
        constexpr  XDB::REG_ADDR_TYPE SEG0_STATL = 0x8;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_EVC_STAT = 0xff000000;
        constexpr   int SEG0_STATL_EVC_STAT_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_OPA_STAUS = 0xff0000;
        constexpr   int SEG0_STATL_OPA_STAUS_OFFSET = 16;
        constexpr   int SEG0_STATL_OPA_STAUS_RESET = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_IPP_STATUS = 0xff00;
        constexpr   int SEG0_STATL_IPP_STATUS_OFFSET = 8;
        constexpr   int SEG0_STATL_IPP_STATUS_RESET = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_WCHDOG = 0x4;
        constexpr   int SEG0_STATL_WCHDOG_OFFSET = 2;
        constexpr   int SEG0_STATL_WCHDOG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_TIMEOUT_STATUS = 0x2;
        constexpr   int SEG0_STATL_TIMEOUT_STATUS_OFFSET = 1;
        constexpr   int SEG0_STATL_TIMEOUT_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_MSI_TIMEOUT_STATUS = 0x1;
        constexpr   int SEG0_STATL_MSI_TIMEOUT_STATUS_OFFSET = 0;
        constexpr   int SEG0_STATL_MSI_TIMEOUT_STATUS_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG0_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATU_SEG_TAG = 0xff000000;
        constexpr   int SEG0_STATU_SEG_TAG_OFFSET = 24;
        constexpr   int SEG0_STATU_SEG_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATU_SQR_STAT = 0xff;
        constexpr   int SEG0_STATU_SQR_STAT_OFFSET = 0;
        constexpr   int SEG0_STATU_SQR_STAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_CTL
        constexpr  XDB::REG_ADDR_TYPE SEG0_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD_NC_WE = 0x2000;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD_NC = 0x1000;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_OFFSET = 12;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_HVAUTHZD_OVR_WE = 0x800;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_HVAUTHZD_OVR = 0x600;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_OFFSET = 9;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_IC_HVAUTHZD = 0x100;
        constexpr   int SEG0_CTL_IC_HVAUTHZD_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD = 0x80;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_TMO_WE = 0x40;
        constexpr   int SEG0_CTL_TMO_WE_OFFSET = 6;
        constexpr   int SEG0_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_TMO = 0x3f;
        constexpr   int SEG0_CTL_TMO_OFFSET = 0;
        constexpr   int SEG0_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_Seg0_Page01::CKR_RST
        constexpr  XDB::REG_ADDR_TYPE CKR_RST = 0x18;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_PCIE_RST = 0x8;
        constexpr   int CKR_RST_PCIE_RST_OFFSET = 3;
        constexpr   int CKR_RST_PCIE_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_SDR_RST = 0x4;
        constexpr   int CKR_RST_SDR_RST_OFFSET = 2;
        constexpr   int CKR_RST_SDR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_LCL_RST = 0x2;
        constexpr   int CKR_RST_LCL_RST_OFFSET = 1;
        constexpr   int CKR_RST_LCL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_GLBL_RST = 0x1;
        constexpr   int CKR_RST_GLBL_RST_OFFSET = 0;
        constexpr   int CKR_RST_GLBL_RST_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::DCSYNC_CLK
        constexpr  XDB::REG_ADDR_TYPE DCSYNC_CLK = 0x1c;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK_CNT = 0xffff;
        constexpr   int DCSYNC_CLK_CNT_OFFSET = 0;
        constexpr   int DCSYNC_CLK_CNT_RESET = 0x140;
        // Definitions for CPI_Seg0_Page01::CALBUS
        constexpr  XDB::REG_ADDR_TYPE CALBUS = 0x20;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CVAL_WE = 0x80000000;
        constexpr   int CALBUS_CVAL_WE_OFFSET = 31;
        constexpr   int CALBUS_CVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CVAL = 0x7fff0000;
        constexpr   int CALBUS_CVAL_OFFSET = 16;
        constexpr   int CALBUS_CVAL_RESET = 0x1388;
        constexpr   XDB::REG_MASK_TYPE CALBUS_STORE_ALL = 0x1000;
        constexpr   int CALBUS_STORE_ALL_OFFSET = 12;
        constexpr   int CALBUS_STORE_ALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CBRST = 0x800;
        constexpr   int CALBUS_CBRST_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CBUSY = 0x400;
        constexpr   int CALBUS_CBUSY_OFFSET = 10;
        constexpr   int CALBUS_CBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_G_WE = 0x200;
        constexpr   int CALBUS_G_WE_OFFSET = 9;
        constexpr   int CALBUS_G_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_G = 0x100;
        constexpr   int CALBUS_G_OFFSET = 8;
        constexpr   int CALBUS_G_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LS_WE = 0x80;
        constexpr   int CALBUS_LS_WE_OFFSET = 7;
        constexpr   int CALBUS_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LS = 0x40;
        constexpr   int CALBUS_LS_OFFSET = 6;
        constexpr   int CALBUS_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HS_WE = 0x20;
        constexpr   int CALBUS_HS_WE_OFFSET = 5;
        constexpr   int CALBUS_HS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HS = 0x10;
        constexpr   int CALBUS_HS_OFFSET = 4;
        constexpr   int CALBUS_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LF_WE = 0x8;
        constexpr   int CALBUS_LF_WE_OFFSET = 3;
        constexpr   int CALBUS_LF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LF = 0x4;
        constexpr   int CALBUS_LF_OFFSET = 2;
        constexpr   int CALBUS_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HF_WE = 0x2;
        constexpr   int CALBUS_HF_WE_OFFSET = 1;
        constexpr   int CALBUS_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HF = 0x1;
        constexpr   int CALBUS_HF_OFFSET = 0;
        constexpr   int CALBUS_HF_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::DCSYNC_CLK2
        constexpr  XDB::REG_ADDR_TYPE DCSYNC_CLK2 = 0x24;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_MODE = 0x80000000;
        constexpr   int DCSYNC_CLK2_MODE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SWMODE_WE = 0x40000000;
        constexpr   int DCSYNC_CLK2_SWMODE_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SWMODE = 0x20000000;
        constexpr   int DCSYNC_CLK2_SWMODE_OFFSET = 29;
        constexpr   int DCSYNC_CLK2_SWMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SEL_WE = 0x10000000;
        constexpr   int DCSYNC_CLK2_SEL_WE_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SEL = 0xc000000;
        constexpr   int DCSYNC_CLK2_SEL_OFFSET = 26;
        constexpr   int DCSYNC_CLK2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_EN_WE = 0x400000;
        constexpr   int DCSYNC_CLK2_EN_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_EN = 0x200000;
        constexpr   int DCSYNC_CLK2_EN_OFFSET = 21;
        constexpr   int DCSYNC_CLK2_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_RST = 0x100000;
        constexpr   int DCSYNC_CLK2_RST_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_PHASE_WE = 0x80000;
        constexpr   int DCSYNC_CLK2_PHASE_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_PHASE = 0x60000;
        constexpr   int DCSYNC_CLK2_PHASE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_CNT_WE = 0x10000;
        constexpr   int DCSYNC_CLK2_CNT_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_CNT = 0xffff;
        constexpr   int DCSYNC_CLK2_CNT_OFFSET = 0;
        constexpr   int DCSYNC_CLK2_CNT_RESET = 0x50;
        // Definitions for CPI_Seg0_Page01::BRDCST_EN
        constexpr  XDB::REG_ADDR_TYPE BRDCST_EN = 0x28;
        constexpr   XDB::REG_MASK_TYPE BRDCST_EN_SEG_WE = 0x10;
        constexpr   int BRDCST_EN_SEG_WE_OFFSET = 4;
        constexpr   int BRDCST_EN_SEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRDCST_EN_SEG = 0xf;
        constexpr   int BRDCST_EN_SEG_OFFSET = 0;
        constexpr   int BRDCST_EN_SEG_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BRDCST_MRW
        constexpr  XDB::REG_ADDR_TYPE BRDCST_MRW = 0x2c;
        constexpr   XDB::REG_MASK_TYPE BRDCST_MRW_CNT = 0xffff;
        constexpr   int BRDCST_MRW_CNT_OFFSET = 0;
        constexpr   int BRDCST_MRW_CNT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BRDCST_MRR
        constexpr  XDB::REG_ADDR_TYPE BRDCST_MRR = 0x30;
        constexpr   XDB::REG_MASK_TYPE BRDCST_MRR_CNT = 0xffff;
        constexpr   int BRDCST_MRR_CNT_OFFSET = 0;
        constexpr   int BRDCST_MRR_CNT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BAR5_MRR
        constexpr  XDB::REG_ADDR_TYPE BAR5_MRR = 0x34;
        constexpr   XDB::REG_MASK_TYPE BAR5_MRR_DAT = 0xffffffff;
        constexpr   int BAR5_MRR_DAT_OFFSET = 0;
        constexpr   int BAR5_MRR_DAT_RESET = 0xdeadbad0;
        // Definitions for CPI_Seg0_Page01::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
        // Definitions for CPI_Seg0_Page01::ITR_CTL
        constexpr  XDB::REG_ADDR_TYPE ITR_CTL = 0x144;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MSI_INC_WE = 0x20000;
        constexpr   int ITR_CTL_MSI_INC_WE_OFFSET = 17;
        constexpr   int ITR_CTL_MSI_INC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MSI_INC = 0x10000;
        constexpr   int ITR_CTL_MSI_INC_OFFSET = 16;
        constexpr   int ITR_CTL_MSI_INC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_MSI_WE = 0x8000;
        constexpr   int ITR_CTL_INTRPT_MSI_WE_OFFSET = 15;
        constexpr   int ITR_CTL_INTRPT_MSI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_MSI = 0x4000;
        constexpr   int ITR_CTL_INTRPT_MSI_OFFSET = 14;
        constexpr   int ITR_CTL_INTRPT_MSI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_EN_WE = 0x2000;
        constexpr   int ITR_CTL_INTRPT_EN_WE_OFFSET = 13;
        constexpr   int ITR_CTL_INTRPT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_EN = 0x1000;
        constexpr   int ITR_CTL_INTRPT_EN_OFFSET = 12;
        constexpr   int ITR_CTL_INTRPT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MIR_EN_WE = 0x800;
        constexpr   int ITR_CTL_MIR_EN_WE_OFFSET = 11;
        constexpr   int ITR_CTL_MIR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MIR_EN = 0x400;
        constexpr   int ITR_CTL_MIR_EN_OFFSET = 10;
        constexpr   int ITR_CTL_MIR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_CLR_ERR_WE = 0x200;
        constexpr   int ITR_CTL_CLR_ERR_WE_OFFSET = 9;
        constexpr   int ITR_CTL_CLR_ERR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_CLR_ERR = 0x100;
        constexpr   int ITR_CTL_CLR_ERR_OFFSET = 8;
        constexpr   int ITR_CTL_CLR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_HOLD_OFF_WE = 0x80;
        constexpr   int ITR_CTL_HOLD_OFF_WE_OFFSET = 7;
        constexpr   int ITR_CTL_HOLD_OFF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_HOLD_OFF = 0x70;
        constexpr   int ITR_CTL_HOLD_OFF_OFFSET = 4;
        constexpr   int ITR_CTL_HOLD_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_WD_TIMER_WE = 0x8;
        constexpr   int ITR_CTL_WD_TIMER_WE_OFFSET = 3;
        constexpr   int ITR_CTL_WD_TIMER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_WD_TIMER = 0x7;
        constexpr   int ITR_CTL_WD_TIMER_OFFSET = 0;
        constexpr   int ITR_CTL_WD_TIMER_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MIR_CPUL
        constexpr  XDB::REG_ADDR_TYPE MIR_CPUL = 0x148;
        constexpr   XDB::REG_MASK_TYPE MIR_CPUL_ADDR = 0xffffffff;
        constexpr   int MIR_CPUL_ADDR_OFFSET = 0;
        constexpr   int MIR_CPUL_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MIR_CPUU
        constexpr  XDB::REG_ADDR_TYPE MIR_CPUU = 0x14c;
        constexpr   XDB::REG_MASK_TYPE MIR_CPUU_ADDR = 0xffffffff;
        constexpr   int MIR_CPUU_ADDR_OFFSET = 0;
        constexpr   int MIR_CPUU_ADDR_RESET = 0x0;
      // End Module CPI_Seg0_Page01
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S0 = 0x100;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S0_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S0_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S0 = 0x104;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S0_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S0_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S0 = 0x108;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S0_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S0 = 0x10c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S0_DAT = 0xffffff;
        constexpr   int ITR_POLU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S0 = 0x110;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S0_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S0 = 0x114;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S0_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S0 = 0x118;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S0_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S0 = 0x11c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S0_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S0 = 0x120;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S0_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S0 = 0x124;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S0_DAT = 0xffffff;
        constexpr   int ITR_MODU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S0 = 0x128;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S0_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S0 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S0_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S0 = 0x130;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S0_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S0 = 0x134;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S0_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S0 = 0x138;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S0_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S0_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S0 = 0x13c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S0_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S0_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S0 = 0x140;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S0_DAT = 0xffff;
        constexpr   int MIR_CTR_S0_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S0_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Seg0_Event
        // Definitions for CPI_Seg0_Event::ETX_CSR
        constexpr  XDB::REG_ADDR_TYPE ETX_CSR = 0x200;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FDAT_WE = 0x40000000;
        constexpr   int ETX_CSR_FDAT_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FDAT = 0x3f000000;
        constexpr   int ETX_CSR_FDAT_OFFSET = 24;
        constexpr   int ETX_CSR_FDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FLDBG_WE = 0x100;
        constexpr   int ETX_CSR_FLDBG_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FLDBG = 0xc0;
        constexpr   int ETX_CSR_FLDBG_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_TXI_WE = 0x20;
        constexpr   int ETX_CSR_TXI_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_TXI = 0x10;
        constexpr   int ETX_CSR_TXI_OFFSET = 4;
        constexpr   int ETX_CSR_TXI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_PLLCK = 0x8;
        constexpr   int ETX_CSR_PLLCK_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_SRC_WE = 0x4;
        constexpr   int ETX_CSR_SRC_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_SRC = 0x3;
        constexpr   int ETX_CSR_SRC_OFFSET = 0;
        constexpr   int ETX_CSR_SRC_RESET = 0x1;
        // Definitions for CPI_Seg0_Event::ERX_CSR
        constexpr  XDB::REG_ADDR_TYPE ERX_CSR = 0x204;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RXD = 0xfc000000;
        constexpr   int ERX_CSR_RXD_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LP_WE = 0x2000000;
        constexpr   int ERX_CSR_LP_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LP = 0x1000000;
        constexpr   int ERX_CSR_LP_OFFSET = 24;
        constexpr   int ERX_CSR_LP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RPHS_WE = 0x800000;
        constexpr   int ERX_CSR_RPHS_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RPHS = 0x600000;
        constexpr   int ERX_CSR_RPHS_OFFSET = 21;
        constexpr   int ERX_CSR_RPHS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_SM = 0x1f0000;
        constexpr   int ERX_CSR_SM_OFFSET = 16;
        constexpr   int ERX_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_PLLEN_WE = 0x8000;
        constexpr   int ERX_CSR_PLLEN_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_PLLEN = 0x4000;
        constexpr   int ERX_CSR_PLLEN_OFFSET = 14;
        constexpr   int ERX_CSR_PLLEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_EN_WE = 0x2000;
        constexpr   int ERX_CSR_EN_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_EN = 0x1000;
        constexpr   int ERX_CSR_EN_OFFSET = 12;
        constexpr   int ERX_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR_WE = 0x800;
        constexpr   int ERX_CSR_CHKR_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR_SOE = 0x400;
        constexpr   int ERX_CSR_CHKR_SOE_OFFSET = 10;
        constexpr   int ERX_CSR_CHKR_SOE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR = 0x300;
        constexpr   int ERX_CSR_CHKR_OFFSET = 8;
        constexpr   int ERX_CSR_CHKR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKERR = 0x80;
        constexpr   int ERX_CSR_CHKERR_OFFSET = 7;
        constexpr   int ERX_CSR_CHKERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_APEND = 0x40;
        constexpr   int ERX_CSR_APEND_OFFSET = 6;
        constexpr   int ERX_CSR_APEND_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ABUSY = 0x20;
        constexpr   int ERX_CSR_ABUSY_OFFSET = 5;
        constexpr   int ERX_CSR_ABUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ADONE = 0x10;
        constexpr   int ERX_CSR_ADONE_OFFSET = 4;
        constexpr   int ERX_CSR_ADONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_AULCK = 0x8;
        constexpr   int ERX_CSR_AULCK_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ALCK = 0x4;
        constexpr   int ERX_CSR_ALCK_OFFSET = 2;
        constexpr   int ERX_CSR_ALCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_AERR = 0x2;
        constexpr   int ERX_CSR_AERR_OFFSET = 1;
        constexpr   int ERX_CSR_AERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LNKERR = 0x1;
        constexpr   int ERX_CSR_LNKERR_OFFSET = 0;
        constexpr   int ERX_CSR_LNKERR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EMSYNC_OP
        constexpr  XDB::REG_ADDR_TYPE EMSYNC_OP = 0x208;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_LMSYNC = 0x10000000;
        constexpr   int EMSYNC_OP_LMSYNC_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_LAST = 0xfff0000;
        constexpr   int EMSYNC_OP_LAST_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_DAT_WE = 0x1000;
        constexpr   int EMSYNC_OP_DAT_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_DAT = 0xfff;
        constexpr   int EMSYNC_OP_DAT_OFFSET = 0;
        constexpr   int EMSYNC_OP_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_SOC
        constexpr  XDB::REG_ADDR_TYPE ERX_SOC = 0x20c;
        constexpr   XDB::REG_MASK_TYPE ERX_SOC_DAT = 0x3ff;
        constexpr   int ERX_SOC_DAT_OFFSET = 0;
        constexpr   int ERX_SOC_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_ECTR
        constexpr  XDB::REG_ADDR_TYPE ERX_ECTR = 0x210;
        constexpr   XDB::REG_MASK_TYPE ERX_ECTR_OVF = 0x400;
        constexpr   int ERX_ECTR_OVF_OFFSET = 10;
        constexpr   int ERX_ECTR_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_ECTR_DAT = 0x3ff;
        constexpr   int ERX_ECTR_DAT_OFFSET = 0;
        constexpr   int ERX_ECTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_EDAT
        constexpr  XDB::REG_ADDR_TYPE ERX_EDAT = 0x214;
        constexpr   XDB::REG_MASK_TYPE ERX_EDAT_EXP = 0x3ffff000;
        constexpr   int ERX_EDAT_EXP_OFFSET = 12;
        constexpr   int ERX_EDAT_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_EDAT_ACT = 0xff;
        constexpr   int ERX_EDAT_ACT_OFFSET = 0;
        constexpr   int ERX_EDAT_ACT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETST_CSR
        constexpr  XDB::REG_ADDR_TYPE ETST_CSR = 0x218;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_FRC_ERR_WE = 0x8;
        constexpr   int ETST_CSR_FRC_ERR_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_FRC_ERR = 0x4;
        constexpr   int ETST_CSR_FRC_ERR_OFFSET = 2;
        constexpr   int ETST_CSR_FRC_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_START_WE = 0x2;
        constexpr   int ETST_CSR_START_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_START = 0x1;
        constexpr   int ETST_CSR_START_OFFSET = 0;
        constexpr   int ETST_CSR_START_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETPRBS
        constexpr  XDB::REG_ADDR_TYPE ETPRBS = 0x21c;
        constexpr   XDB::REG_MASK_TYPE ETPRBS_PAT = 0x3ffff;
        constexpr   int ETPRBS_PAT_OFFSET = 0;
        constexpr   int ETPRBS_PAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETFRCERR
        constexpr  XDB::REG_ADDR_TYPE ETFRCERR = 0x220;
        constexpr   XDB::REG_MASK_TYPE ETFRCERR_DAT = 0x3ffff;
        constexpr   int ETFRCERR_DAT_OFFSET = 0;
        constexpr   int ETFRCERR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETFRCXOR
        constexpr  XDB::REG_ADDR_TYPE ETFRCXOR = 0x224;
        constexpr   XDB::REG_MASK_TYPE ETFRCXOR_DAT = 0x3ffff;
        constexpr   int ETFRCXOR_DAT_OFFSET = 0;
        constexpr   int ETFRCXOR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ELOGTRG
        constexpr  XDB::REG_ADDR_TYPE ELOGTRG = 0x228;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SHRD_WE = 0x2000000;
        constexpr   int ELOGTRG_SHRD_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SHRD = 0x1000000;
        constexpr   int ELOGTRG_SHRD_OFFSET = 24;
        constexpr   int ELOGTRG_SHRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRG = 0x800000;
        constexpr   int ELOGTRG_TRG_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGT_WE = 0x400000;
        constexpr   int ELOGTRG_TRGT_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGT_EN = 0x200000;
        constexpr   int ELOGTRG_TRGT_EN_OFFSET = 21;
        constexpr   int ELOGTRG_TRGT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGR_EN = 0x100000;
        constexpr   int ELOGTRG_TRGR_EN_OFFSET = 20;
        constexpr   int ELOGTRG_TRGR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_NOP_WE = 0x80000;
        constexpr   int ELOGTRG_NOP_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_NOP = 0x40000;
        constexpr   int ELOGTRG_NOP_OFFSET = 18;
        constexpr   int ELOGTRG_NOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CRC = 0x20000;
        constexpr   int ELOGTRG_CRC_OFFSET = 17;
        constexpr   int ELOGTRG_CRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CP_SZ_WE = 0x10000;
        constexpr   int ELOGTRG_CP_SZ_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CP_SZ = 0x3fe0;
        constexpr   int ELOGTRG_CP_SZ_OFFSET = 5;
        constexpr   int ELOGTRG_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SEL_WE = 0x10;
        constexpr   int ELOGTRG_SEL_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_GBL = 0x8;
        constexpr   int ELOGTRG_GBL_OFFSET = 3;
        constexpr   int ELOGTRG_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SEL = 0x4;
        constexpr   int ELOGTRG_SEL_OFFSET = 2;
        constexpr   int ELOGTRG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_EN_WE = 0x2;
        constexpr   int ELOGTRG_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_EN = 0x1;
        constexpr   int ELOGTRG_EN_OFFSET = 0;
        constexpr   int ELOGTRG_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Event::ELTRG_HO
        constexpr  XDB::REG_ADDR_TYPE ELTRG_HO = 0x230;
        constexpr   XDB::REG_MASK_TYPE ELTRG_HO_TCTR = 0xffff0000;
        constexpr   int ELTRG_HO_TCTR_OFFSET = 16;
        constexpr   int ELTRG_HO_TCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELTRG_HO_TVAL = 0xffff;
        constexpr   int ELTRG_HO_TVAL_OFFSET = 0;
        constexpr   int ELTRG_HO_TVAL_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOG
        constexpr  XDB::REG_ADDR_TYPE ERXLOG = 0x238;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_DAT = 0xffffffff;
        constexpr   int ERXLOG_DAT_OFFSET = 0;
        constexpr   int ERXLOG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOG_P
        constexpr  XDB::REG_ADDR_TYPE ERXLOG_P = 0x23c;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_WADR_WE = 0x80000000;
        constexpr   int ERXLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_WADR = 0x1ff0000;
        constexpr   int ERXLOG_P_WADR_OFFSET = 16;
        constexpr   int ERXLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_ADR_WE = 0x8000;
        constexpr   int ERXLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_ADR = 0x3ff;
        constexpr   int ERXLOG_P_ADR_OFFSET = 0;
        constexpr   int ERXLOG_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOGFTR
        constexpr  XDB::REG_ADDR_TYPE ERXLOGFTR = 0x240;
        constexpr   XDB::REG_MASK_TYPE ERXLOGFTR_DAT = 0x1fffff;
        constexpr   int ERXLOGFTR_DAT_OFFSET = 0;
        constexpr   int ERXLOGFTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLTRG
        constexpr  XDB::REG_ADDR_TYPE ERXLTRG = 0x244;
        constexpr   XDB::REG_MASK_TYPE ERXLTRG_DAT = 0x1fffff;
        constexpr   int ERXLTRG_DAT_OFFSET = 0;
        constexpr   int ERXLTRG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLTMSK
        constexpr  XDB::REG_ADDR_TYPE ERXLTMSK = 0x248;
        constexpr   XDB::REG_MASK_TYPE ERXLTMSK_DAT = 0x1fffff;
        constexpr   int ERXLTMSK_DAT_OFFSET = 0;
        constexpr   int ERXLTMSK_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOG
        constexpr  XDB::REG_ADDR_TYPE ETXLOG = 0x250;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_DAT = 0xffffffff;
        constexpr   int ETXLOG_DAT_OFFSET = 0;
        constexpr   int ETXLOG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOG_P
        constexpr  XDB::REG_ADDR_TYPE ETXLOG_P = 0x254;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_WADR_WE = 0x80000000;
        constexpr   int ETXLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_WADR = 0x1ff0000;
        constexpr   int ETXLOG_P_WADR_OFFSET = 16;
        constexpr   int ETXLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_ADR_WE = 0x8000;
        constexpr   int ETXLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_ADR = 0x3ff;
        constexpr   int ETXLOG_P_ADR_OFFSET = 0;
        constexpr   int ETXLOG_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOGFTR
        constexpr  XDB::REG_ADDR_TYPE ETXLOGFTR = 0x258;
        constexpr   XDB::REG_MASK_TYPE ETXLOGFTR_DAT = 0xfffff;
        constexpr   int ETXLOGFTR_DAT_OFFSET = 0;
        constexpr   int ETXLOGFTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLTRG
        constexpr  XDB::REG_ADDR_TYPE ETXLTRG = 0x25c;
        constexpr   XDB::REG_MASK_TYPE ETXLTRG_DAT = 0xfffff;
        constexpr   int ETXLTRG_DAT_OFFSET = 0;
        constexpr   int ETXLTRG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLTMSK
        constexpr  XDB::REG_ADDR_TYPE ETXLTMSK = 0x260;
        constexpr   XDB::REG_MASK_TYPE ETXLTMSK_DAT = 0xfffff;
        constexpr   int ETXLTMSK_DAT_OFFSET = 0;
        constexpr   int ETXLTMSK_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV1DBG
        constexpr  XDB::REG_ADDR_TYPE EV1DBG = 0x264;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_ALGN_EN = 0x80000000;
        constexpr   int EV1DBG_ALGN_EN_OFFSET = 31;
        constexpr   int EV1DBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FRC_WE = 0x40000000;
        constexpr   int EV1DBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FRC = 0x20000000;
        constexpr   int EV1DBG_FRC_OFFSET = 29;
        constexpr   int EV1DBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_XDAT = 0x1f800000;
        constexpr   int EV1DBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FAIL = 0x300000;
        constexpr   int EV1DBG_FAIL_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_OPC = 0xf0000;
        constexpr   int EV1DBG_OPC_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_OPR = 0xff00;
        constexpr   int EV1DBG_OPR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_EV = 0xff;
        constexpr   int EV1DBG_EV_OFFSET = 0;
        constexpr   int EV1DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV2DBG
        constexpr  XDB::REG_ADDR_TYPE EV2DBG = 0x268;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_ALGN_EN = 0x80000000;
        constexpr   int EV2DBG_ALGN_EN_OFFSET = 31;
        constexpr   int EV2DBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FRC_WE = 0x40000000;
        constexpr   int EV2DBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FRC = 0x20000000;
        constexpr   int EV2DBG_FRC_OFFSET = 29;
        constexpr   int EV2DBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_XDAT = 0x1f800000;
        constexpr   int EV2DBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FAIL = 0x300000;
        constexpr   int EV2DBG_FAIL_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_OPC = 0xf0000;
        constexpr   int EV2DBG_OPC_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_OPR = 0xff00;
        constexpr   int EV2DBG_OPR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_EV = 0xff;
        constexpr   int EV2DBG_EV_OFFSET = 0;
        constexpr   int EV2DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::RTC
        constexpr  XDB::REG_ADDR_TYPE RTC = 0x26c;
        constexpr   XDB::REG_MASK_TYPE RTC_DAT = 0xfffff;
        constexpr   int RTC_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::ERTC
        constexpr  XDB::REG_ADDR_TYPE ERTC = 0x270;
        constexpr   XDB::REG_MASK_TYPE ERTC_DAT = 0x3ffffff;
        constexpr   int ERTC_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EVFRM_DBG
        constexpr  XDB::REG_ADDR_TYPE EVFRM_DBG = 0x274;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF4 = 0xf0000000;
        constexpr   int EVFRM_DBG_ISF4_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF3 = 0xf000000;
        constexpr   int EVFRM_DBG_ISF3_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF2 = 0xf00000;
        constexpr   int EVFRM_DBG_ISF2_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF1 = 0xf0000;
        constexpr   int EVFRM_DBG_ISF1_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID4 = 0xf000;
        constexpr   int EVFRM_DBG_ID4_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID3 = 0xf00;
        constexpr   int EVFRM_DBG_ID3_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID2 = 0xf0;
        constexpr   int EVFRM_DBG_ID2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID1 = 0xf;
        constexpr   int EVFRM_DBG_ID1_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EVDONE_DBG
        constexpr  XDB::REG_ADDR_TYPE EVDONE_DBG = 0x278;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD4 = 0xf0000000;
        constexpr   int EVDONE_DBG_ISD4_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD3 = 0xf000000;
        constexpr   int EVDONE_DBG_ISD3_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD2 = 0xf00000;
        constexpr   int EVDONE_DBG_ISD2_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD1 = 0xf0000;
        constexpr   int EVDONE_DBG_ISD1_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID4 = 0xf000;
        constexpr   int EVDONE_DBG_ID4_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID3 = 0xf00;
        constexpr   int EVDONE_DBG_ID3_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID2 = 0xf0;
        constexpr   int EVDONE_DBG_ID2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID1 = 0xf;
        constexpr   int EVDONE_DBG_ID1_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV1FRMCTR
        constexpr  XDB::REG_ADDR_TYPE EV1FRMCTR = 0x27c;
        constexpr   XDB::REG_MASK_TYPE EV1FRMCTR_DAT = 0xffff;
        constexpr   int EV1FRMCTR_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV2FRMCTR
        constexpr  XDB::REG_ADDR_TYPE EV2FRMCTR = 0x280;
        constexpr   XDB::REG_MASK_TYPE EV2FRMCTR_DAT = 0xffff;
        constexpr   int EV2FRMCTR_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV1RATE0
        constexpr  XDB::REG_ADDR_TYPE EV1RATE0 = 0x284;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_FRC_WE = 0x80;
        constexpr   int EV1RATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_FRC = 0x40;
        constexpr   int EV1RATE0_FRC_OFFSET = 6;
        constexpr   int EV1RATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_XDAT = 0x30;
        constexpr   int EV1RATE0_XDAT_OFFSET = 4;
        constexpr   int EV1RATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_MSYNC_WE = 0x8;
        constexpr   int EV1RATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_MSYNC = 0x4;
        constexpr   int EV1RATE0_MSYNC_OFFSET = 2;
        constexpr   int EV1RATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_EN_WE = 0x2;
        constexpr   int EV1RATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_EN = 0x1;
        constexpr   int EV1RATE0_EN_OFFSET = 0;
        constexpr   int EV1RATE0_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV2RATE0
        constexpr  XDB::REG_ADDR_TYPE EV2RATE0 = 0x298;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_FRC_WE = 0x80;
        constexpr   int EV2RATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_FRC = 0x40;
        constexpr   int EV2RATE0_FRC_OFFSET = 6;
        constexpr   int EV2RATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_XDAT = 0x30;
        constexpr   int EV2RATE0_XDAT_OFFSET = 4;
        constexpr   int EV2RATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_MSYNC_WE = 0x8;
        constexpr   int EV2RATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_MSYNC = 0x4;
        constexpr   int EV2RATE0_MSYNC_OFFSET = 2;
        constexpr   int EV2RATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_EN_WE = 0x2;
        constexpr   int EV2RATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_EN = 0x1;
        constexpr   int EV2RATE0_EN_OFFSET = 0;
        constexpr   int EV2RATE0_EN_RESET = 0x0;
      // End Module CPI_Seg0_Event
      // Begin Module CPI_Seg0_Debug
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK5 = 0x40000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK5_OFFSET = 30;
        constexpr   int IPP_LOG_CSR_BAR_MSK5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK34 = 0x30000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_OFFSET = 28;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK = 0xe000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_OFFSET = 25;
        constexpr   int IPP_LOG_CSR_BAR_MSK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP5 = 0x800000;
        constexpr   int IPP_LOG_CSR_BAR_CMP5_OFFSET = 23;
        constexpr   int IPP_LOG_CSR_BAR_CMP5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP34 = 0x600000;
        constexpr   int IPP_LOG_CSR_BAR_CMP34_OFFSET = 21;
        constexpr   int IPP_LOG_CSR_BAR_CMP34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP = 0x1c0000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_OFFSET = 18;
        constexpr   int IPP_LOG_CSR_BAR_CMP_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int IPP_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int IPP_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int IPP_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int IPP_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int IPP_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int IPP_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_GBL = 0x8;
        constexpr   int IPP_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int IPP_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SEL = 0x4;
        constexpr   int IPP_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int IPP_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_EN_WE = 0x2;
        constexpr   int IPP_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int IPP_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_EN = 0x1;
        constexpr   int IPP_LOG_CSR_EN_OFFSET = 0;
        constexpr   int IPP_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_FILT = 0x304;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR_WE = 0x8000;
        constexpr   int IPP_LOG_FILT_BAR_WE_OFFSET = 15;
        constexpr   int IPP_LOG_FILT_BAR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR5 = 0x4000;
        constexpr   int IPP_LOG_FILT_BAR5_OFFSET = 14;
        constexpr   int IPP_LOG_FILT_BAR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR34 = 0x3000;
        constexpr   int IPP_LOG_FILT_BAR34_OFFSET = 12;
        constexpr   int IPP_LOG_FILT_BAR34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR = 0xe00;
        constexpr   int IPP_LOG_FILT_BAR_OFFSET = 9;
        constexpr   int IPP_LOG_FILT_BAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int IPP_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int IPP_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int IPP_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int IPP_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_CPL_EN = 0x40;
        constexpr   int IPP_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int IPP_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MW64_EN = 0x20;
        constexpr   int IPP_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int IPP_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MW32_EN = 0x10;
        constexpr   int IPP_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int IPP_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MR64_EN = 0x8;
        constexpr   int IPP_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int IPP_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MR32_EN = 0x4;
        constexpr   int IPP_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int IPP_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_EN_WE = 0x2;
        constexpr   int IPP_LOG_FILT_EN_WE_OFFSET = 1;
        constexpr   int IPP_LOG_FILT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_EN = 0x1;
        constexpr   int IPP_LOG_FILT_EN_OFFSET = 0;
        constexpr   int IPP_LOG_FILT_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP0 = 0x308;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP1 = 0x30c;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP2 = 0x310;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP3 = 0x314;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP3_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP3_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK0 = 0x318;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK1 = 0x31c;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK2 = 0x320;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK3 = 0x324;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK3_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK3_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_PTR = 0x328;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int IPP_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_WADR = 0x1ff0000;
        constexpr   int IPP_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int IPP_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int IPP_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_RADR = 0x7ff;
        constexpr   int IPP_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int IPP_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_RDAT = 0x330;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int IPP_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int IPP_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE IPP_PKT_ERR = 0x334;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_BYTE = 0x20;
        constexpr   int IPP_PKT_ERR_BYTE_OFFSET = 5;
        constexpr   int IPP_PKT_ERR_BYTE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_TYPE = 0x10;
        constexpr   int IPP_PKT_ERR_TYPE_OFFSET = 4;
        constexpr   int IPP_PKT_ERR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_POIS = 0x8;
        constexpr   int IPP_PKT_ERR_POIS_OFFSET = 3;
        constexpr   int IPP_PKT_ERR_POIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_LEN = 0x4;
        constexpr   int IPP_PKT_ERR_LEN_OFFSET = 2;
        constexpr   int IPP_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_FRM = 0x2;
        constexpr   int IPP_PKT_ERR_FRM_OFFSET = 1;
        constexpr   int IPP_PKT_ERR_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_PCIE = 0x1;
        constexpr   int IPP_PKT_ERR_PCIE_OFFSET = 0;
        constexpr   int IPP_PKT_ERR_PCIE_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CSR = 0x338;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int OPA_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int OPA_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK5 = 0x40000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK5_OFFSET = 30;
        constexpr   int OPA_LOG_CSR_BAR_MASK5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK34 = 0x30000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_OFFSET = 28;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK = 0xe000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK_OFFSET = 25;
        constexpr   int OPA_LOG_CSR_BAR_MASK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP5 = 0x800000;
        constexpr   int OPA_LOG_CSR_BAR_CMP5_OFFSET = 23;
        constexpr   int OPA_LOG_CSR_BAR_CMP5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP34 = 0x600000;
        constexpr   int OPA_LOG_CSR_BAR_CMP34_OFFSET = 21;
        constexpr   int OPA_LOG_CSR_BAR_CMP34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP = 0x1c0000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_OFFSET = 18;
        constexpr   int OPA_LOG_CSR_BAR_CMP_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int OPA_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int OPA_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int OPA_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int OPA_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int OPA_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int OPA_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_GBL = 0x8;
        constexpr   int OPA_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int OPA_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SEL = 0x4;
        constexpr   int OPA_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int OPA_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_EN_WE = 0x2;
        constexpr   int OPA_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int OPA_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_EN = 0x1;
        constexpr   int OPA_LOG_CSR_EN_OFFSET = 0;
        constexpr   int OPA_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_FILT = 0x33c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR_WE = 0x8000;
        constexpr   int OPA_LOG_FILT_BAR_WE_OFFSET = 15;
        constexpr   int OPA_LOG_FILT_BAR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR5 = 0x4000;
        constexpr   int OPA_LOG_FILT_BAR5_OFFSET = 14;
        constexpr   int OPA_LOG_FILT_BAR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR34 = 0x3000;
        constexpr   int OPA_LOG_FILT_BAR34_OFFSET = 12;
        constexpr   int OPA_LOG_FILT_BAR34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR = 0xe00;
        constexpr   int OPA_LOG_FILT_BAR_OFFSET = 9;
        constexpr   int OPA_LOG_FILT_BAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int OPA_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int OPA_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int OPA_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int OPA_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CPL_EN = 0x40;
        constexpr   int OPA_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int OPA_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MW64_EN = 0x20;
        constexpr   int OPA_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int OPA_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MW32_EN = 0x10;
        constexpr   int OPA_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int OPA_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MR64_EN = 0x8;
        constexpr   int OPA_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int OPA_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MR32_EN = 0x4;
        constexpr   int OPA_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int OPA_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CAP_EN_WE = 0x2;
        constexpr   int OPA_LOG_FILT_CAP_EN_WE_OFFSET = 1;
        constexpr   int OPA_LOG_FILT_CAP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CAP_EN = 0x1;
        constexpr   int OPA_LOG_FILT_CAP_EN_OFFSET = 0;
        constexpr   int OPA_LOG_FILT_CAP_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP0 = 0x340;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP1 = 0x344;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP2 = 0x348;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP3 = 0x34c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP3_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP3_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK0 = 0x350;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK1 = 0x354;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK2 = 0x358;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK3 = 0x35c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK3_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK3_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_PTR = 0x360;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int OPA_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_WADR = 0x1ff0000;
        constexpr   int OPA_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int OPA_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int OPA_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_RADR = 0x7ff;
        constexpr   int OPA_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int OPA_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_RDAT = 0x368;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int OPA_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int OPA_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE OPA_PKT_ERR = 0x36c;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CRDCNT = 0x3ff00;
        constexpr   int OPA_PKT_ERR_CRDCNT_OFFSET = 8;
        constexpr   int OPA_PKT_ERR_CRDCNT_RESET = 0x230;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CRED = 0x8;
        constexpr   int OPA_PKT_ERR_CRED_OFFSET = 3;
        constexpr   int OPA_PKT_ERR_CRED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_LEN = 0x4;
        constexpr   int OPA_PKT_ERR_LEN_OFFSET = 2;
        constexpr   int OPA_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_ARB = 0x2;
        constexpr   int OPA_PKT_ERR_ARB_OFFSET = 1;
        constexpr   int OPA_PKT_ERR_ARB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CMD = 0x1;
        constexpr   int OPA_PKT_ERR_CMD_OFFSET = 0;
        constexpr   int OPA_PKT_ERR_CMD_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_CSR = 0x370;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_ERR = 0x10;
        constexpr   int SQR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int SQR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int SQR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int SQR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int SQR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int SQR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_START = 0x1;
        constexpr   int SQR_BIST_CSR_START_OFFSET = 0;
        constexpr   int SQR_BIST_CSR_START_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_DPTH = 0x374;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_DPTH_DEPTH = 0x3ffffff;
        constexpr   int SQR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int SQR_BIST_DPTH_DEPTH_RESET = 0x3fffffc;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_EADR = 0x378;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_EADR_ADDR = 0x3ffffff;
        constexpr   int SQR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int SQR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_EDAT = 0x37c;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int SQR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int SQR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_ERR
        constexpr  XDB::REG_ADDR_TYPE SQR_ERR = 0x380;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S4_DLY = 0x800;
        constexpr   int SQR_ERR_S4_DLY_OFFSET = 11;
        constexpr   int SQR_ERR_S4_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S3_DLY = 0x400;
        constexpr   int SQR_ERR_S3_DLY_OFFSET = 10;
        constexpr   int SQR_ERR_S3_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S4_TIM = 0x200;
        constexpr   int SQR_ERR_S4_TIM_OFFSET = 9;
        constexpr   int SQR_ERR_S4_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S3_TIM = 0x100;
        constexpr   int SQR_ERR_S3_TIM_OFFSET = 8;
        constexpr   int SQR_ERR_S3_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_PLL_LCK = 0x10;
        constexpr   int SQR_ERR_PLL_LCK_OFFSET = 4;
        constexpr   int SQR_ERR_PLL_LCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S2_DLY = 0x8;
        constexpr   int SQR_ERR_S2_DLY_OFFSET = 3;
        constexpr   int SQR_ERR_S2_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S1_DLY = 0x4;
        constexpr   int SQR_ERR_S1_DLY_OFFSET = 2;
        constexpr   int SQR_ERR_S1_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S2_TIM = 0x2;
        constexpr   int SQR_ERR_S2_TIM_OFFSET = 1;
        constexpr   int SQR_ERR_S2_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S1_TIM = 0x1;
        constexpr   int SQR_ERR_S1_TIM_OFFSET = 0;
        constexpr   int SQR_ERR_S1_TIM_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_CSR_ADR
        constexpr  XDB::REG_ADDR_TYPE SQR_CSR_ADR = 0x384;
        constexpr   XDB::REG_MASK_TYPE SQR_CSR_ADR_ADDR = 0xffff;
        constexpr   int SQR_CSR_ADR_ADDR_OFFSET = 0;
        constexpr   int SQR_CSR_ADR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_CSR_DAT
        constexpr  XDB::REG_ADDR_TYPE SQR_CSR_DAT = 0x388;
        constexpr   XDB::REG_MASK_TYPE SQR_CSR_DAT_BITS = 0xffffffff;
        constexpr   int SQR_CSR_DAT_BITS_OFFSET = 0;
        constexpr   int SQR_CSR_DAT_BITS_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_SG0_DPADR
        constexpr  XDB::REG_ADDR_TYPE SQR_SG0_DPADR = 0x3f0;
        constexpr   XDB::REG_MASK_TYPE SQR_SG0_DPADR_ADR = 0x1ffffff;
        constexpr   int SQR_SG0_DPADR_ADR_OFFSET = 0;
        constexpr   int SQR_SG0_DPADR_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_SG0_DPDAT
        constexpr  XDB::REG_ADDR_TYPE SQR_SG0_DPDAT = 0x3f4;
        constexpr   XDB::REG_MASK_TYPE SQR_SG0_DPDAT_DATA = 0xffffffff;
        constexpr   int SQR_SG0_DPDAT_DATA_OFFSET = 0;
        constexpr   int SQR_SG0_DPDAT_DATA_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::SEG0STATS_MAXIOCTR
        constexpr  XDB::REG_ADDR_TYPE SEG0STATS_MAXIOCTR = 0x3fc;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_RESET = 0x80000000;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RESET_OFFSET = 31;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR = 0x3ff0000;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_OFFSET = 16;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_INFWRDCTR = 0x7ff;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_OFFSET = 0;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_RESET = 0x0;
      // End Module CPI_Seg0_Debug
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S1
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S1 = 0x404;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S1_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S1_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S1 = 0x408;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S1 = 0x40c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S1 = 0x410;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S1 = 0x414;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S1 = 0x420;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S1 = 0x424;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S1 = 0x428;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S1 = 0x430;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S1 = 0x434;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S1 = 0x438;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S1 = 0x43c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S1 = 0x444;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S1 = 0x44c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S1 = 0x458;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S1
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S1 = 0x454;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S1 = 0x460;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S1 = 0x464;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S1 = 0x468;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S1 = 0x46c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S1 = 0x4d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S1_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S1
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S1 = 0x4d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S1_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S1
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S1 = 0x4d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S1_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S1
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S1 = 0x4dc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S1_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Seg0_Serial
        // Definitions for CPI_Seg0_Serial::I2C_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR_S1 = 0x470;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::I2C_WR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_WR_S1 = 0x474;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::I2C_RD_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_RD_S1 = 0x478;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_RD_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::GPIO_S1
        constexpr  XDB::REG_ADDR_TYPE GPIO_S1 = 0x47c;
        constexpr   XDB::REG_MASK_TYPE GPIO_S1_RO_DAT = 0xffffffff;
        constexpr   int GPIO_S1_RO_DAT_OFFSET = 0;
        constexpr   int GPIO_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR_S1 = 0x480;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_WR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_WR_S1 = 0x484;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_RD_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_S1 = 0x48c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_RD_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Serial
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S1 = 0x500;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S1_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S1_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S1 = 0x504;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S1_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S1_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S1 = 0x508;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S1_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S1 = 0x50c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S1_DAT = 0xffffff;
        constexpr   int ITR_POLU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S1 = 0x510;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S1_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S1 = 0x514;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S1_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S1 = 0x518;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S1_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S1 = 0x51c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S1_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S1 = 0x520;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S1_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S1 = 0x524;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S1_DAT = 0xffffff;
        constexpr   int ITR_MODU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S1 = 0x528;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S1_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S1 = 0x52c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S1_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S1 = 0x530;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S1_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S1 = 0x534;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S1_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S1 = 0x538;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S1_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S1_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S1 = 0x53c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S1_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S1_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S1 = 0x540;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S1_DAT = 0xffff;
        constexpr   int MIR_CTR_S1_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S1_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_S1 = 0x708;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_S1_DATA = 0xffffffff;
        constexpr   int SLG_MEM_S1_DATA_OFFSET = 0;
        constexpr   int SLG_MEM_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_P_S1 = 0x70c;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_WADR_WE = 0x80000000;
        constexpr   int SLG_MEM_P_S1_WADR_WE_OFFSET = 31;
        constexpr   int SLG_MEM_P_S1_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_WADR = 0x1ff0000;
        constexpr   int SLG_MEM_P_S1_WADR_OFFSET = 16;
        constexpr   int SLG_MEM_P_S1_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_RADR_WE = 0x8000;
        constexpr   int SLG_MEM_P_S1_RADR_WE_OFFSET = 15;
        constexpr   int SLG_MEM_P_S1_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_RADR = 0x3ff;
        constexpr   int SLG_MEM_P_S1_RADR_OFFSET = 0;
        constexpr   int SLG_MEM_P_S1_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_CSR_S1 = 0x710;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRG = 0x80000000;
        constexpr   int SLG_CSR_S1_TRG_OFFSET = 31;
        constexpr   int SLG_CSR_S1_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGAD = 0x40000000;
        constexpr   int SLG_CSR_S1_TRGAD_OFFSET = 30;
        constexpr   int SLG_CSR_S1_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGRD = 0x20000000;
        constexpr   int SLG_CSR_S1_TRGRD_OFFSET = 29;
        constexpr   int SLG_CSR_S1_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGWR = 0x10000000;
        constexpr   int SLG_CSR_S1_TRGWR_OFFSET = 28;
        constexpr   int SLG_CSR_S1_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRG_EN_WE = 0x4000000;
        constexpr   int SLG_CSR_S1_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLG_CSR_S1_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_RDT_EN = 0x2000000;
        constexpr   int SLG_CSR_S1_RDT_EN_OFFSET = 25;
        constexpr   int SLG_CSR_S1_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_WRT_EN = 0x1000000;
        constexpr   int SLG_CSR_S1_WRT_EN_OFFSET = 24;
        constexpr   int SLG_CSR_S1_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_HDRFLT_WE = 0x80000;
        constexpr   int SLG_CSR_S1_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLG_CSR_S1_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_HDRFLT = 0x40000;
        constexpr   int SLG_CSR_S1_HDRFLT_OFFSET = 18;
        constexpr   int SLG_CSR_S1_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_CP_SZ_WE = 0x20000;
        constexpr   int SLG_CSR_S1_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLG_CSR_S1_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_CP_SZ = 0x3fe0;
        constexpr   int SLG_CSR_S1_CP_SZ_OFFSET = 5;
        constexpr   int SLG_CSR_S1_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRIG_WE = 0x10;
        constexpr   int SLG_CSR_S1_TRIG_WE_OFFSET = 4;
        constexpr   int SLG_CSR_S1_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_GBL = 0x8;
        constexpr   int SLG_CSR_S1_GBL_OFFSET = 3;
        constexpr   int SLG_CSR_S1_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_SEL = 0x4;
        constexpr   int SLG_CSR_S1_SEL_OFFSET = 2;
        constexpr   int SLG_CSR_S1_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_EN_WE = 0x2;
        constexpr   int SLG_CSR_S1_EN_WE_OFFSET = 1;
        constexpr   int SLG_CSR_S1_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_EN = 0x1;
        constexpr   int SLG_CSR_S1_EN_OFFSET = 0;
        constexpr   int SLG_CSR_S1_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_HLDOFF_S1 = 0x714;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S1_TCNT = 0xffff0000;
        constexpr   int SLG_HLDOFF_S1_TCNT_OFFSET = 16;
        constexpr   int SLG_HLDOFF_S1_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S1_TVAL = 0xffff;
        constexpr   int SLG_HLDOFF_S1_TVAL_OFFSET = 0;
        constexpr   int SLG_HLDOFF_S1_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_TADR_S1 = 0x718;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S1_RSRC = 0xffe000;
        constexpr   int SLG_TADR_S1_RSRC_OFFSET = 13;
        constexpr   int SLG_TADR_S1_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S1_FUNC = 0x1fff;
        constexpr   int SLG_TADR_S1_FUNC_OFFSET = 0;
        constexpr   int SLG_TADR_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_AMSK_S1 = 0x71c;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S1_RSRC = 0xffe000;
        constexpr   int SLG_AMSK_S1_RSRC_OFFSET = 13;
        constexpr   int SLG_AMSK_S1_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S1_FUNC = 0x1fff;
        constexpr   int SLG_AMSK_S1_FUNC_OFFSET = 0;
        constexpr   int SLG_AMSK_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_DTRG_S1 = 0x720;
        constexpr   XDB::REG_MASK_TYPE SLG_DTRG_S1_DATA = 0xffffffff;
        constexpr   int SLG_DTRG_S1_DATA_OFFSET = 0;
        constexpr   int SLG_DTRG_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_DMSK_S1 = 0x724;
        constexpr   XDB::REG_MASK_TYPE SLG_DMSK_S1_MASK = 0xffffffff;
        constexpr   int SLG_DMSK_S1_MASK_OFFSET = 0;
        constexpr   int SLG_DMSK_S1_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S1
        constexpr  XDB::REG_ADDR_TYPE SST_MAXIO_S1 = 0x740;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_RST = 0x80000000;
        constexpr   int SST_MAXIO_S1_RST_OFFSET = 31;
        constexpr   int SST_MAXIO_S1_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_RDACNT = 0x3ff0000;
        constexpr   int SST_MAXIO_S1_RDACNT_OFFSET = 16;
        constexpr   int SST_MAXIO_S1_RDACNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_INFCNT = 0x7ff;
        constexpr   int SST_MAXIO_S1_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S1_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S1 = 0x744;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_HTIM = 0x7f0000;
        constexpr   int SST_MAXQ_S1_HTIM_OFFSET = 16;
        constexpr   int SST_MAXQ_S1_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_WCNT = 0x3ff;
        constexpr   int SST_MAXQ_S1_WCNT_OFFSET = 0;
        constexpr   int SST_MAXQ_S1_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QCPU_S1 = 0x750;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S1_OVF = 0x100000;
        constexpr   int SST_QCPU_S1_OVF_OFFSET = 20;
        constexpr   int SST_QCPU_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S1_CTR = 0xfffff;
        constexpr   int SST_QCPU_S1_CTR_OFFSET = 0;
        constexpr   int SST_QCPU_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QDSQ_S1 = 0x754;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S1_OVF = 0x100000;
        constexpr   int SST_QDSQ_S1_OVF_OFFSET = 20;
        constexpr   int SST_QDSQ_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S1_CTR = 0xfffff;
        constexpr   int SST_QDSQ_S1_CTR_OFFSET = 0;
        constexpr   int SST_QDSQ_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QSTP_S1 = 0x758;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S1_OVF = 0x100000;
        constexpr   int SST_QSTP_S1_OVF_OFFSET = 20;
        constexpr   int SST_QSTP_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S1_CTR = 0xfffff;
        constexpr   int SST_QSTP_S1_CTR_OFFSET = 0;
        constexpr   int SST_QSTP_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QDMA_S1 = 0x75c;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S1_OVF = 0x100000;
        constexpr   int SST_QDMA_S1_OVF_OFFSET = 20;
        constexpr   int SST_QDMA_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S1_CTR = 0xfffff;
        constexpr   int SST_QDMA_S1_CTR_OFFSET = 0;
        constexpr   int SST_QDMA_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DCPU_S1 = 0x760;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S1_OVF = 0x100000;
        constexpr   int SST_DCPU_S1_OVF_OFFSET = 20;
        constexpr   int SST_DCPU_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S1_CTR = 0xfffff;
        constexpr   int SST_DCPU_S1_CTR_OFFSET = 0;
        constexpr   int SST_DCPU_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DDSQ_S1 = 0x764;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S1_OVF = 0x100000;
        constexpr   int SST_DDSQ_S1_OVF_OFFSET = 20;
        constexpr   int SST_DDSQ_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S1_CTR = 0xfffff;
        constexpr   int SST_DDSQ_S1_CTR_OFFSET = 0;
        constexpr   int SST_DDSQ_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DDMA_S1 = 0x76c;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S1_OVF = 0x100000;
        constexpr   int SST_DDMA_S1_OVF_OFFSET = 20;
        constexpr   int SST_DDMA_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S1_QCTR = 0xfffff;
        constexpr   int SST_DDMA_S1_QCTR_OFFSET = 0;
        constexpr   int SST_DDMA_S1_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S1 = 0x780;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S1_DATA = 0xffffffff;
        constexpr   int DBG_INF_S1_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S1 = 0x784;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S1_ADR = 0x3ff;
        constexpr   int DBG_INF_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_S1 = 0x788;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_S1_DATA = 0xffffffff;
        constexpr   int DBG_CMQ_S1_DATA_OFFSET = 0;
        constexpr   int DBG_CMQ_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_P_S1 = 0x78c;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_P_S1_ADR = 0x3ff;
        constexpr   int DBG_CMQ_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_CMQ_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_S1 = 0x790;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_S1_DATA = 0xffffffff;
        constexpr   int DBG_RDA_S1_DATA_OFFSET = 0;
        constexpr   int DBG_RDA_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_P_S1 = 0x794;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_P_S1_ADR = 0x3ff;
        constexpr   int DBG_RDA_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_RDA_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_S1 = 0x7a0;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_S1_DATA = 0xffffffff;
        constexpr   int DBG_DSQ_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DSQ_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_P_S1 = 0x7a4;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_P_S1_ADR = 0xff;
        constexpr   int DBG_DSQ_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DSQ_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_S1 = 0x798;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_S1_DATA = 0xffffffff;
        constexpr   int DBG_STP_S1_DATA_OFFSET = 0;
        constexpr   int DBG_STP_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_P_S1 = 0x79c;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_P_S1_ADR = 0x1ff;
        constexpr   int DBG_STP_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_STP_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_S1 = 0x7a8;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_S1_DATA = 0xffffffff;
        constexpr   int DBG_DTA_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DTA_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_P_S1 = 0x7ac;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_P_S1_ADR = 0x3ff;
        constexpr   int DBG_DTA_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DTA_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_S1 = 0x7b0;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_S1_DATA = 0xffffffff;
        constexpr   int DBG_DCPL_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DCPL_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_P_S1 = 0x7b4;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_P_S1_ADR = 0x1fff;
        constexpr   int DBG_DCPL_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DCPL_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_S1 = 0x7b8;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_S1_DATA = 0xffffffff;
        constexpr   int DBG_DMRX_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DMRX_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_P_S1 = 0x7bc;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_P_S1_ADR = 0x3ff;
        constexpr   int DBG_DMRX_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DMRX_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_S1 = 0x7c0;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_S1_DATA = 0xffffffff;
        constexpr   int DBG_ICDC_S1_DATA_OFFSET = 0;
        constexpr   int DBG_ICDC_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_P_S1 = 0x7c4;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_P_S1_ADR = 0x1ff;
        constexpr   int DBG_ICDC_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_ICDC_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_S1 = 0x7c8;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_S1_DATA = 0xffffffff;
        constexpr   int DBG_ISDC_S1_DATA_OFFSET = 0;
        constexpr   int DBG_ISDC_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_P_S1 = 0x7cc;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_P_S1_ADR = 0x1ff;
        constexpr   int DBG_ISDC_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_ISDC_P_S1_ADR_RESET = 0x0;
      // End Module CPI_Dbg_Segment
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S2
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S2 = 0x804;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S2_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S2_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S2
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S2 = 0x808;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S2_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S2_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S2
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S2 = 0x80c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S2_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S2_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S2
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S2 = 0x810;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S2_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S2_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S2
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S2 = 0x814;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S2_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S2_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S2 = 0x820;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S2 = 0x824;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S2 = 0x828;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S2 = 0x830;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S2 = 0x834;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S2 = 0x838;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S2 = 0x83c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S2 = 0x844;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S2 = 0x84c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S2 = 0x858;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S2
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S2 = 0x854;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S2_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S2 = 0x860;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S2 = 0x864;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S2 = 0x868;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S2 = 0x86c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S2 = 0x8d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S2_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S2
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S2 = 0x8d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S2_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S2
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S2 = 0x8d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S2_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S2
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S2 = 0x8dc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S2_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S2_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S2 = 0x900;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S2_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S2_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S2 = 0x904;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S2_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S2_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S2 = 0x908;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S2_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S2 = 0x90c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S2_DAT = 0xffffff;
        constexpr   int ITR_POLU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S2 = 0x910;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S2_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S2 = 0x914;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S2_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S2 = 0x918;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S2_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S2 = 0x91c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S2_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S2 = 0x920;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S2_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S2 = 0x924;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S2_DAT = 0xffffff;
        constexpr   int ITR_MODU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S2 = 0x928;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S2_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S2 = 0x92c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S2_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S2 = 0x930;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S2_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S2 = 0x934;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S2_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S2 = 0x938;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S2_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S2_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S2 = 0x93c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S2_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S2_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S2 = 0x940;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S2_DAT = 0xffff;
        constexpr   int MIR_CTR_S2_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S2_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_S2 = 0xb08;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_S2_DATA = 0xffffffff;
        constexpr   int SLG_MEM_S2_DATA_OFFSET = 0;
        constexpr   int SLG_MEM_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_P_S2 = 0xb0c;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_WADR_WE = 0x80000000;
        constexpr   int SLG_MEM_P_S2_WADR_WE_OFFSET = 31;
        constexpr   int SLG_MEM_P_S2_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_WADR = 0x1ff0000;
        constexpr   int SLG_MEM_P_S2_WADR_OFFSET = 16;
        constexpr   int SLG_MEM_P_S2_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_RADR_WE = 0x8000;
        constexpr   int SLG_MEM_P_S2_RADR_WE_OFFSET = 15;
        constexpr   int SLG_MEM_P_S2_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_RADR = 0x3ff;
        constexpr   int SLG_MEM_P_S2_RADR_OFFSET = 0;
        constexpr   int SLG_MEM_P_S2_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_CSR_S2 = 0xb10;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRG = 0x80000000;
        constexpr   int SLG_CSR_S2_TRG_OFFSET = 31;
        constexpr   int SLG_CSR_S2_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGAD = 0x40000000;
        constexpr   int SLG_CSR_S2_TRGAD_OFFSET = 30;
        constexpr   int SLG_CSR_S2_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGRD = 0x20000000;
        constexpr   int SLG_CSR_S2_TRGRD_OFFSET = 29;
        constexpr   int SLG_CSR_S2_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGWR = 0x10000000;
        constexpr   int SLG_CSR_S2_TRGWR_OFFSET = 28;
        constexpr   int SLG_CSR_S2_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRG_EN_WE = 0x4000000;
        constexpr   int SLG_CSR_S2_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLG_CSR_S2_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_RDT_EN = 0x2000000;
        constexpr   int SLG_CSR_S2_RDT_EN_OFFSET = 25;
        constexpr   int SLG_CSR_S2_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_WRT_EN = 0x1000000;
        constexpr   int SLG_CSR_S2_WRT_EN_OFFSET = 24;
        constexpr   int SLG_CSR_S2_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_HDRFLT_WE = 0x80000;
        constexpr   int SLG_CSR_S2_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLG_CSR_S2_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_HDRFLT = 0x40000;
        constexpr   int SLG_CSR_S2_HDRFLT_OFFSET = 18;
        constexpr   int SLG_CSR_S2_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_CP_SZ_WE = 0x20000;
        constexpr   int SLG_CSR_S2_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLG_CSR_S2_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_CP_SZ = 0x3fe0;
        constexpr   int SLG_CSR_S2_CP_SZ_OFFSET = 5;
        constexpr   int SLG_CSR_S2_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRIG_WE = 0x10;
        constexpr   int SLG_CSR_S2_TRIG_WE_OFFSET = 4;
        constexpr   int SLG_CSR_S2_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_GBL = 0x8;
        constexpr   int SLG_CSR_S2_GBL_OFFSET = 3;
        constexpr   int SLG_CSR_S2_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_SEL = 0x4;
        constexpr   int SLG_CSR_S2_SEL_OFFSET = 2;
        constexpr   int SLG_CSR_S2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_EN_WE = 0x2;
        constexpr   int SLG_CSR_S2_EN_WE_OFFSET = 1;
        constexpr   int SLG_CSR_S2_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_EN = 0x1;
        constexpr   int SLG_CSR_S2_EN_OFFSET = 0;
        constexpr   int SLG_CSR_S2_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_HLDOFF_S2 = 0xb14;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S2_TCNT = 0xffff0000;
        constexpr   int SLG_HLDOFF_S2_TCNT_OFFSET = 16;
        constexpr   int SLG_HLDOFF_S2_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S2_TVAL = 0xffff;
        constexpr   int SLG_HLDOFF_S2_TVAL_OFFSET = 0;
        constexpr   int SLG_HLDOFF_S2_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_TADR_S2 = 0xb18;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S2_RSRC = 0xffe000;
        constexpr   int SLG_TADR_S2_RSRC_OFFSET = 13;
        constexpr   int SLG_TADR_S2_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S2_FUNC = 0x1fff;
        constexpr   int SLG_TADR_S2_FUNC_OFFSET = 0;
        constexpr   int SLG_TADR_S2_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_AMSK_S2 = 0xb1c;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S2_RSRC = 0xffe000;
        constexpr   int SLG_AMSK_S2_RSRC_OFFSET = 13;
        constexpr   int SLG_AMSK_S2_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S2_FUNC = 0x1fff;
        constexpr   int SLG_AMSK_S2_FUNC_OFFSET = 0;
        constexpr   int SLG_AMSK_S2_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_DTRG_S2 = 0xb20;
        constexpr   XDB::REG_MASK_TYPE SLG_DTRG_S2_DATA = 0xffffffff;
        constexpr   int SLG_DTRG_S2_DATA_OFFSET = 0;
        constexpr   int SLG_DTRG_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_DMSK_S2 = 0xb24;
        constexpr   XDB::REG_MASK_TYPE SLG_DMSK_S2_MASK = 0xffffffff;
        constexpr   int SLG_DMSK_S2_MASK_OFFSET = 0;
        constexpr   int SLG_DMSK_S2_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S2
        constexpr  XDB::REG_ADDR_TYPE SST_MAXIO_S2 = 0xb40;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_RST = 0x80000000;
        constexpr   int SST_MAXIO_S2_RST_OFFSET = 31;
        constexpr   int SST_MAXIO_S2_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_RDACNT = 0x3ff0000;
        constexpr   int SST_MAXIO_S2_RDACNT_OFFSET = 16;
        constexpr   int SST_MAXIO_S2_RDACNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_INFCNT = 0x7ff;
        constexpr   int SST_MAXIO_S2_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S2_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S2 = 0xb44;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S2_HTIM = 0x7f0000;
        constexpr   int SST_MAXQ_S2_HTIM_OFFSET = 16;
        constexpr   int SST_MAXQ_S2_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S2_WCNT = 0x3ff;
        constexpr   int SST_MAXQ_S2_WCNT_OFFSET = 0;
        constexpr   int SST_MAXQ_S2_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QCPU_S2 = 0xb50;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S2_OVF = 0x100000;
        constexpr   int SST_QCPU_S2_OVF_OFFSET = 20;
        constexpr   int SST_QCPU_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S2_CTR = 0xfffff;
        constexpr   int SST_QCPU_S2_CTR_OFFSET = 0;
        constexpr   int SST_QCPU_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QDSQ_S2 = 0xb54;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S2_OVF = 0x100000;
        constexpr   int SST_QDSQ_S2_OVF_OFFSET = 20;
        constexpr   int SST_QDSQ_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S2_CTR = 0xfffff;
        constexpr   int SST_QDSQ_S2_CTR_OFFSET = 0;
        constexpr   int SST_QDSQ_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QSTP_S2 = 0xb58;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S2_OVF = 0x100000;
        constexpr   int SST_QSTP_S2_OVF_OFFSET = 20;
        constexpr   int SST_QSTP_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S2_CTR = 0xfffff;
        constexpr   int SST_QSTP_S2_CTR_OFFSET = 0;
        constexpr   int SST_QSTP_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QDMA_S2 = 0xb5c;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S2_OVF = 0x100000;
        constexpr   int SST_QDMA_S2_OVF_OFFSET = 20;
        constexpr   int SST_QDMA_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S2_CTR = 0xfffff;
        constexpr   int SST_QDMA_S2_CTR_OFFSET = 0;
        constexpr   int SST_QDMA_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DCPU_S2 = 0xb60;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S2_OVF = 0x100000;
        constexpr   int SST_DCPU_S2_OVF_OFFSET = 20;
        constexpr   int SST_DCPU_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S2_CTR = 0xfffff;
        constexpr   int SST_DCPU_S2_CTR_OFFSET = 0;
        constexpr   int SST_DCPU_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DDSQ_S2 = 0xb64;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S2_OVF = 0x100000;
        constexpr   int SST_DDSQ_S2_OVF_OFFSET = 20;
        constexpr   int SST_DDSQ_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S2_CTR = 0xfffff;
        constexpr   int SST_DDSQ_S2_CTR_OFFSET = 0;
        constexpr   int SST_DDSQ_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DDMA_S2 = 0xb6c;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S2_OVF = 0x100000;
        constexpr   int SST_DDMA_S2_OVF_OFFSET = 20;
        constexpr   int SST_DDMA_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S2_QCTR = 0xfffff;
        constexpr   int SST_DDMA_S2_QCTR_OFFSET = 0;
        constexpr   int SST_DDMA_S2_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S2 = 0xb80;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S2_DATA = 0xffffffff;
        constexpr   int DBG_INF_S2_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S2 = 0xb84;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S2_ADR = 0x3ff;
        constexpr   int DBG_INF_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_S2 = 0xb88;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_S2_DATA = 0xffffffff;
        constexpr   int DBG_CMQ_S2_DATA_OFFSET = 0;
        constexpr   int DBG_CMQ_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_P_S2 = 0xb8c;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_P_S2_ADR = 0x3ff;
        constexpr   int DBG_CMQ_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_CMQ_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_S2 = 0xb90;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_S2_DATA = 0xffffffff;
        constexpr   int DBG_RDA_S2_DATA_OFFSET = 0;
        constexpr   int DBG_RDA_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_P_S2 = 0xb94;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_P_S2_ADR = 0x3ff;
        constexpr   int DBG_RDA_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_RDA_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_S2 = 0xba0;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_S2_DATA = 0xffffffff;
        constexpr   int DBG_DSQ_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DSQ_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_P_S2 = 0xba4;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_P_S2_ADR = 0xff;
        constexpr   int DBG_DSQ_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DSQ_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_S2 = 0xb98;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_S2_DATA = 0xffffffff;
        constexpr   int DBG_STP_S2_DATA_OFFSET = 0;
        constexpr   int DBG_STP_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_P_S2 = 0xb9c;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_P_S2_ADR = 0x1ff;
        constexpr   int DBG_STP_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_STP_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_S2 = 0xba8;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_S2_DATA = 0xffffffff;
        constexpr   int DBG_DTA_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DTA_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_P_S2 = 0xbac;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_P_S2_ADR = 0x3ff;
        constexpr   int DBG_DTA_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DTA_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_S2 = 0xbb0;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_S2_DATA = 0xffffffff;
        constexpr   int DBG_DCPL_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DCPL_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_P_S2 = 0xbb4;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_P_S2_ADR = 0x1fff;
        constexpr   int DBG_DCPL_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DCPL_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_S2 = 0xbb8;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_S2_DATA = 0xffffffff;
        constexpr   int DBG_DMRX_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DMRX_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_P_S2 = 0xbbc;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_P_S2_ADR = 0x3ff;
        constexpr   int DBG_DMRX_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DMRX_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_S2 = 0xbc0;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_S2_DATA = 0xffffffff;
        constexpr   int DBG_ICDC_S2_DATA_OFFSET = 0;
        constexpr   int DBG_ICDC_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_P_S2 = 0xbc4;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_P_S2_ADR = 0x1ff;
        constexpr   int DBG_ICDC_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_ICDC_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_S2 = 0xbc8;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_S2_DATA = 0xffffffff;
        constexpr   int DBG_ISDC_S2_DATA_OFFSET = 0;
        constexpr   int DBG_ISDC_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_P_S2 = 0xbcc;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_P_S2_ADR = 0x1ff;
        constexpr   int DBG_ISDC_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_ISDC_P_S2_ADR_RESET = 0x0;
        // End Module CPI_Dbg_Segment
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN");
            // Module CPI_Seg0_Page01
            myRegs.add(new XDB::RegisterInfo("BAR5_MRR", BAR5_MRR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BRDCST_EN", BRDCST_EN, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BRDCST_EN_SEG_WE), static_cast<unsigned int>(BRDCST_EN_SEG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BRDCST_MRR", BRDCST_MRR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(BRDCST_MRR_CNT), static_cast<unsigned int>(BRDCST_MRR_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BRDCST_MRW", BRDCST_MRW, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(BRDCST_MRW_CNT), static_cast<unsigned int>(BRDCST_MRW_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CALBUS", CALBUS, 0, 0xffff13ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CALBUS_CVAL_WE), static_cast<unsigned int>(CALBUS_CVAL),
                           "W", static_cast<unsigned int>(CALBUS_STORE_ALL), static_cast<unsigned int>(CALBUS_STORE_ALL),
                           "WE", static_cast<unsigned int>(CALBUS_G_WE), static_cast<unsigned int>(CALBUS_G),
                           "WE", static_cast<unsigned int>(CALBUS_LS_WE), static_cast<unsigned int>(CALBUS_LS),
                           "WE", static_cast<unsigned int>(CALBUS_HS_WE), static_cast<unsigned int>(CALBUS_HS),
                           "WE", static_cast<unsigned int>(CALBUS_LF_WE), static_cast<unsigned int>(CALBUS_LF),
                           "WE", static_cast<unsigned int>(CALBUS_HF_WE), static_cast<unsigned int>(CALBUS_HF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CKR_RST", CKR_RST, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CKR_RST_PCIE_RST), static_cast<unsigned int>(CKR_RST_PCIE_RST),
                           "W", static_cast<unsigned int>(CKR_RST_SDR_RST), static_cast<unsigned int>(CKR_RST_SDR_RST),
                           "W", static_cast<unsigned int>(CKR_RST_LCL_RST), static_cast<unsigned int>(CKR_RST_LCL_RST),
                           "W", static_cast<unsigned int>(CKR_RST_GLBL_RST), static_cast<unsigned int>(CKR_RST_GLBL_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCSYNC_CLK", DCSYNC_CLK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCSYNC_CLK2", DCSYNC_CLK2, 0, 0x7c7fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_SWMODE_WE), static_cast<unsigned int>(DCSYNC_CLK2_SWMODE),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_SEL_WE), static_cast<unsigned int>(DCSYNC_CLK2_SEL),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_EN_WE), static_cast<unsigned int>(DCSYNC_CLK2_EN),
                           "W", static_cast<unsigned int>(DCSYNC_CLK2_RST), static_cast<unsigned int>(DCSYNC_CLK2_RST),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_PHASE_WE), static_cast<unsigned int>(DCSYNC_CLK2_PHASE),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_CNT_WE), static_cast<unsigned int>(DCSYNC_CLK2_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ITR_CTL", ITR_CTL, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITR_CTL_MSI_INC_WE), static_cast<unsigned int>(ITR_CTL_MSI_INC),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_MSI_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_MSI),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_EN_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_MIR_EN_WE), static_cast<unsigned int>(ITR_CTL_MIR_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_CLR_ERR_WE), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "W", static_cast<unsigned int>(ITR_CTL_CLR_ERR), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "WE", static_cast<unsigned int>(ITR_CTL_HOLD_OFF_WE), static_cast<unsigned int>(ITR_CTL_HOLD_OFF),
                           "WE", static_cast<unsigned int>(ITR_CTL_WD_TIMER_WE), static_cast<unsigned int>(ITR_CTL_WD_TIMER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUL", MIR_CPUL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUU", MIR_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG0_CTL", SEG0_CTL, 0, 0x3e7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEG0_CTL_BP_HVAUTHZD_NC_WE), static_cast<unsigned int>(SEG0_CTL_BP_HVAUTHZD_NC),
                           "WE", static_cast<unsigned int>(SEG0_CTL_HVAUTHZD_OVR_WE), static_cast<unsigned int>(SEG0_CTL_HVAUTHZD_OVR),
                           "WE", static_cast<unsigned int>(SEG0_CTL_TMO_WE), static_cast<unsigned int>(SEG0_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATL", SEG0_STATL, 0, 0x3),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SEG0_STATL_TIMEOUT_STATUS), static_cast<unsigned int>(SEG0_STATL_TIMEOUT_STATUS),
                           "RC", static_cast<unsigned int>(SEG0_STATL_MSI_TIMEOUT_STATUS), static_cast<unsigned int>(SEG0_STATL_MSI_TIMEOUT_STATUS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATU", SEG0_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xff000000));
            // Module CPI_Itr_Control_S0
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S0", ITR_CAUSL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S0_DAT), static_cast<unsigned int>(ITR_CAUSL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S0", ITR_CAUSU_S0, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S0_DAT), static_cast<unsigned int>(ITR_CAUSU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S0", ITR_CFALL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S0_DAT), static_cast<unsigned int>(ITR_CFALL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S0", ITR_CFALU_S0, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S0_DAT), static_cast<unsigned int>(ITR_CFALU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S0", ITR_EDGL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S0", ITR_EDGU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S0", ITR_ENAL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S0", ITR_ENAU_S0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S0", ITR_MODL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S0", ITR_MODU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S0", ITR_POLL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S0", ITR_POLU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S0", MIR_ACCL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S0_DAT), static_cast<unsigned int>(MIR_ACCL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S0", MIR_ACCU_S0, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S0_DAT), static_cast<unsigned int>(MIR_ACCU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S0", MIR_CTR_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S0", MIR_MSKL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S0", MIR_MSKU_S0, 0, 0xffffff));
            // Module CPI_Seg0_Event
            myRegs.add(new XDB::RegisterInfo("ELOGTRG", ELOGTRG, 0, 0x37f3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ELOGTRG_SHRD_WE), static_cast<unsigned int>(ELOGTRG_SHRD),
                           "WE", static_cast<unsigned int>(ELOGTRG_TRGT_WE), static_cast<unsigned int>(0x300000),
                           "WE", static_cast<unsigned int>(ELOGTRG_NOP_WE), static_cast<unsigned int>(ELOGTRG_NOP),
                           "WE", static_cast<unsigned int>(ELOGTRG_CP_SZ_WE), static_cast<unsigned int>(ELOGTRG_CP_SZ),
                           "WE", static_cast<unsigned int>(ELOGTRG_SEL_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(ELOGTRG_EN_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ELTRG_HO", ELTRG_HO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("EMSYNC_OP", EMSYNC_OP, 0, 0x10001fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EMSYNC_OP_LMSYNC), static_cast<unsigned int>(EMSYNC_OP_LMSYNC),
                           "WE", static_cast<unsigned int>(EMSYNC_OP_DAT_WE), static_cast<unsigned int>(EMSYNC_OP_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERTC", ERTC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERXLOG", ERXLOG, 0, 0x0),
                       new XDB::MemHydrant(1024,ERXLOG_P,ERXLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ERXLOGFTR", ERXLOGFTR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERXLOG_P", ERXLOG_P, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ERXLOG_P_WADR_WE), static_cast<unsigned int>(ERXLOG_P_WADR),
                           "WE", static_cast<unsigned int>(ERXLOG_P_ADR_WE), static_cast<unsigned int>(ERXLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERXLTMSK", ERXLTMSK, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERXLTRG", ERXLTRG, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERX_CSR", ERX_CSR, 0, 0x3e0ffac),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ERX_CSR_LP_WE), static_cast<unsigned int>(ERX_CSR_LP),
                           "WE", static_cast<unsigned int>(ERX_CSR_RPHS_WE), static_cast<unsigned int>(ERX_CSR_RPHS),
                           "WE", static_cast<unsigned int>(ERX_CSR_PLLEN_WE), static_cast<unsigned int>(ERX_CSR_PLLEN),
                           "WE", static_cast<unsigned int>(ERX_CSR_EN_WE), static_cast<unsigned int>(ERX_CSR_EN),
                           "WE", static_cast<unsigned int>(ERX_CSR_CHKR_WE), static_cast<unsigned int>(0x0),
                           "RC", static_cast<unsigned int>(ERX_CSR_CHKERR), static_cast<unsigned int>(ERX_CSR_CHKERR),
                           "RC", static_cast<unsigned int>(ERX_CSR_AULCK), static_cast<unsigned int>(ERX_CSR_AULCK),
                           "RC", static_cast<unsigned int>(ERX_CSR_ALCK), static_cast<unsigned int>(ERX_CSR_ALCK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERX_ECTR", ERX_ECTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERX_EDAT", ERX_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERX_SOC", ERX_SOC, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("ETFRCERR", ETFRCERR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETFRCXOR", ETFRCXOR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETPRBS", ETPRBS, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETST_CSR", ETST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETST_CSR_FRC_ERR_WE), static_cast<unsigned int>(ETST_CSR_FRC_ERR),
                           "WE", static_cast<unsigned int>(ETST_CSR_START_WE), static_cast<unsigned int>(ETST_CSR_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ETXLOG", ETXLOG, 0, 0x0),
                       new XDB::MemHydrant(1024,ETXLOG_P,ETXLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ETXLOGFTR", ETXLOGFTR, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETXLOG_P", ETXLOG_P, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETXLOG_P_WADR_WE), static_cast<unsigned int>(ETXLOG_P_WADR),
                           "WE", static_cast<unsigned int>(ETXLOG_P_ADR_WE), static_cast<unsigned int>(ETXLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ETXLTMSK", ETXLTMSK, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETXLTRG", ETXLTRG, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETX_CSR", ETX_CSR, 0, 0x7f0001ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETX_CSR_FDAT_WE), static_cast<unsigned int>(ETX_CSR_FDAT),
                           "WE", static_cast<unsigned int>(ETX_CSR_FLDBG_WE), static_cast<unsigned int>(ETX_CSR_FLDBG),
                           "WE", static_cast<unsigned int>(ETX_CSR_TXI_WE), static_cast<unsigned int>(ETX_CSR_TXI),
                           "RC", static_cast<unsigned int>(ETX_CSR_PLLCK), static_cast<unsigned int>(ETX_CSR_PLLCK),
                           "WE", static_cast<unsigned int>(ETX_CSR_SRC_WE), static_cast<unsigned int>(ETX_CSR_SRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV1DBG", EV1DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV1DBG_ALGN_EN), static_cast<unsigned int>(EV1DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV1DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV1DBG_FAIL), static_cast<unsigned int>(EV1DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV1DBG_OPC), static_cast<unsigned int>(EV1DBG_OPC),
                           "RC", static_cast<unsigned int>(EV1DBG_OPR), static_cast<unsigned int>(EV1DBG_OPR),
                           "RC", static_cast<unsigned int>(EV1DBG_EV), static_cast<unsigned int>(EV1DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV1FRMCTR", EV1FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV1RATE0", EV1RATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EV1RATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EV1RATE0_MSYNC_WE), static_cast<unsigned int>(EV1RATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EV1RATE0_EN_WE), static_cast<unsigned int>(EV1RATE0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV2DBG", EV2DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV2DBG_ALGN_EN), static_cast<unsigned int>(EV2DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV2DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV2DBG_FAIL), static_cast<unsigned int>(EV2DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV2DBG_OPC), static_cast<unsigned int>(EV2DBG_OPC),
                           "RC", static_cast<unsigned int>(EV2DBG_OPR), static_cast<unsigned int>(EV2DBG_OPR),
                           "RC", static_cast<unsigned int>(EV2DBG_EV), static_cast<unsigned int>(EV2DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV2FRMCTR", EV2FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV2RATE0", EV2RATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EV2RATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EV2RATE0_MSYNC_WE), static_cast<unsigned int>(EV2RATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EV2RATE0_EN_WE), static_cast<unsigned int>(EV2RATE0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVDONE_DBG", EVDONE_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVFRM_DBG", EVFRM_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RTC", RTC, 0, 0x0));
            // Module CPI_Seg0_Debug
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP0", IPP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP1", IPP_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP2", IPP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP3", IPP_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CSR", IPP_LOG_CSR, 0, 0xfffe1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_EN_WE), static_cast<unsigned int>(IPP_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_FILT", IPP_LOG_FILT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_BAR_WE), static_cast<unsigned int>(IPP_LOG_FILT_BAR),
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_EN_WE), static_cast<unsigned int>(IPP_LOG_FILT_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK0", IPP_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK1", IPP_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK2", IPP_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK3", IPP_LOG_MSK3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_PTR", IPP_LOG_PTR, 0, 0x81ff87ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_PTR_WADR_WE), static_cast<unsigned int>(IPP_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(IPP_LOG_PTR_RADR_WE), static_cast<unsigned int>(IPP_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_RDAT", IPP_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(2048,IPP_LOG_PTR,IPP_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("IPP_PKT_ERR", IPP_PKT_ERR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_BYTE), static_cast<unsigned int>(IPP_PKT_ERR_BYTE),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_TYPE), static_cast<unsigned int>(IPP_PKT_ERR_TYPE),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_POIS), static_cast<unsigned int>(IPP_PKT_ERR_POIS),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_LEN), static_cast<unsigned int>(IPP_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_FRM), static_cast<unsigned int>(IPP_PKT_ERR_FRM),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_PCIE), static_cast<unsigned int>(IPP_PKT_ERR_PCIE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP0", OPA_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP1", OPA_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP2", OPA_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP3", OPA_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CSR", OPA_LOG_CSR, 0, 0xfffe1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(OPA_LOG_CSR_SIZE),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_EN_WE), static_cast<unsigned int>(OPA_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_FILT", OPA_LOG_FILT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_BAR_WE), static_cast<unsigned int>(OPA_LOG_FILT_BAR),
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_CAP_EN_WE), static_cast<unsigned int>(OPA_LOG_FILT_CAP_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK0", OPA_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK1", OPA_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK2", OPA_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK3", OPA_LOG_MSK3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_PTR", OPA_LOG_PTR, 0, 0x81ff87ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_PTR_WADR_WE), static_cast<unsigned int>(OPA_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(OPA_LOG_PTR_RADR_WE), static_cast<unsigned int>(OPA_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_RDAT", OPA_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(2048,OPA_LOG_PTR,OPA_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("OPA_PKT_ERR", OPA_PKT_ERR, 0, 0xf),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_CRED), static_cast<unsigned int>(OPA_PKT_ERR_CRED),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_LEN), static_cast<unsigned int>(OPA_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_ARB), static_cast<unsigned int>(OPA_PKT_ERR_ARB),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_CMD), static_cast<unsigned int>(OPA_PKT_ERR_CMD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0STATS_MAXIOCTR", SEG0STATS_MAXIOCTR, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEG0STATS_MAXIOCTR_SGS_RESET), static_cast<unsigned int>(SEG0STATS_MAXIOCTR_SGS_RESET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_CSR", SQR_BIST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SQR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(SQR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_DPTH", SQR_BIST_DPTH, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_EADR", SQR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_EDAT", SQR_BIST_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SQR_CSR_ADR", SQR_CSR_ADR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SQR_CSR_DAT", SQR_CSR_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_ERR", SQR_ERR, 0, 0xf1f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SQR_ERR_S4_DLY), static_cast<unsigned int>(SQR_ERR_S4_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S3_DLY), static_cast<unsigned int>(SQR_ERR_S3_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S4_TIM), static_cast<unsigned int>(SQR_ERR_S4_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_S3_TIM), static_cast<unsigned int>(SQR_ERR_S3_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_PLL_LCK), static_cast<unsigned int>(SQR_ERR_PLL_LCK),
                           "RC", static_cast<unsigned int>(SQR_ERR_S2_DLY), static_cast<unsigned int>(SQR_ERR_S2_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S1_DLY), static_cast<unsigned int>(SQR_ERR_S1_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S2_TIM), static_cast<unsigned int>(SQR_ERR_S2_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_S1_TIM), static_cast<unsigned int>(SQR_ERR_S1_TIM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPADR", SQR_SG0_DPADR, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPDAT", SQR_SG0_DPDAT, 0, 0x0),
                       new XDB::MemHydrant(1024,SQR_SG0_DPADR,SQR_SG0_DPADR_ADR));
            // Module CPI_Seg0_Pg48_to_SegIF_pg0_S1
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL_S1", DMA_CPUL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU_S1", DMA_CPUU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR_S1", DMA_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE_S1", DSQ_BASE_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL_S1", DSQ_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR_S1", DSQ_MCTR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P_S1", DSQ_MEM_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P_S1", DSQ_MFIFO_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT_S1", DSQ_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ_S1", EVDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVGEN_S1", EVGEN_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVMAP_S1", EVMAP_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY_S1", EVTRG_DLY_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S1", JTAG_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S1", JTAG_RD0_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S1", JTAG_RD1_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S1", JTAG_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S1", SBUS_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S1", SBUS_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S1", SEG_STATL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S1", SEG_STATU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S1", STP_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S1", STP_INSTR_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S1", TAGDELAY_S1, 0, 0x0));
            // Module CPI_Seg0_Serial_S1
            myRegs.add(new XDB::RegisterInfo("GPIO_S1", GPIO_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR_S1", I2C_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD_S1", I2C_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_WR_S1", I2C_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR_S1", SPI_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_S1", SPI_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR_S1", SPI_WR_S1, 0, 0x0));
            // Module CPI_Itr_Control_S1
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S1", ITR_CAUSL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S1_DAT), static_cast<unsigned int>(ITR_CAUSL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S1", ITR_CAUSU_S1, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S1_DAT), static_cast<unsigned int>(ITR_CAUSU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S1", ITR_CFALL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S1_DAT), static_cast<unsigned int>(ITR_CFALL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S1", ITR_CFALU_S1, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S1_DAT), static_cast<unsigned int>(ITR_CFALU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S1", ITR_EDGL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S1", ITR_EDGU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S1", ITR_ENAL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S1", ITR_ENAU_S1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S1", ITR_MODL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S1", ITR_MODU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S1", ITR_POLL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S1", ITR_POLU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S1", MIR_ACCL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S1_DAT), static_cast<unsigned int>(MIR_ACCL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S1", MIR_ACCU_S1, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S1_DAT), static_cast<unsigned int>(MIR_ACCU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S1", MIR_CTR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S1", MIR_MSKL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S1", MIR_MSKU_S1, 0, 0xffffff));
            // Module CPI_Dbg_Segment_S1
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S1", DBG_CMQ_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S1", DBG_CMQ_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S1,DBG_CMQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S1", DBG_DCPL_P_S1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S1", DBG_DCPL_S1, 0, 0x0),
                       new XDB::MemHydrant(8192,DBG_DCPL_P_S1,DBG_DCPL_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_P_S1", DBG_DMRX_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_S1", DBG_DMRX_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DMRX_P_S1,DBG_DMRX_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_P_S1", DBG_DSQ_P_S1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_S1", DBG_DSQ_S1, 0, 0x0),
                       new XDB::MemHydrant(256,DBG_DSQ_P_S1,DBG_DSQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_P_S1", DBG_DTA_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_S1", DBG_DTA_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DTA_P_S1,DBG_DTA_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S1", DBG_ICDC_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S1", DBG_ICDC_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S1,DBG_ICDC_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S1", DBG_INF_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S1", DBG_INF_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S1,DBG_INF_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S1", DBG_ISDC_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S1", DBG_ISDC_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S1,DBG_ISDC_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_P_S1", DBG_RDA_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_S1", DBG_RDA_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_RDA_P_S1,DBG_RDA_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S1", DBG_STP_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S1", DBG_STP_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S1,DBG_STP_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S1", SLG_AMSK_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S1", SLG_CSR_S1, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_TRG_EN_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S1_HDRFLT),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S1_CP_SZ),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_EN_WE), static_cast<unsigned int>(SLG_CSR_S1_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S1", SLG_DMSK_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S1", SLG_DTRG_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S1", SLG_HLDOFF_S1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S1", SLG_MEM_P_S1, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S1_WADR_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S1_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S1_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S1", SLG_MEM_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S1,SLG_MEM_P_S1_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S1", SLG_TADR_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S1", SST_DCPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S1", SST_DDMA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S1", SST_DDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S1", SST_MAXIO_S1, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SST_MAXIO_S1_RST), static_cast<unsigned int>(SST_MAXIO_S1_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S1", SST_MAXQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S1", SST_QCPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S1", SST_QDMA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S1", SST_QDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S1", SST_QSTP_S1, 0, 0x0));
            // Module CPI_Seg0_Pg48_to_SegIF_pg0_S2
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL_S2", DMA_CPUL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU_S2", DMA_CPUU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR_S2", DMA_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE_S2", DSQ_BASE_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL_S2", DSQ_CTL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR_S2", DSQ_MCTR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P_S2", DSQ_MEM_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P_S2", DSQ_MFIFO_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT_S2", DSQ_STAT_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ_S2", EVDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVGEN_S2", EVGEN_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVMAP_S2", EVMAP_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY_S2", EVTRG_DLY_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S2", JTAG_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S2", JTAG_RD0_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S2", JTAG_RD1_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S2", JTAG_WR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S2", SBUS_CTL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S2", SBUS_STAT_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S2", SEG_STATL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S2", SEG_STATU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S2", STP_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S2", STP_INSTR_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S2", TAGDELAY_S2, 0, 0x0));
            // Module CPI_Itr_Control_S2
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S2", ITR_CAUSL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S2_DAT), static_cast<unsigned int>(ITR_CAUSL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S2", ITR_CAUSU_S2, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S2_DAT), static_cast<unsigned int>(ITR_CAUSU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S2", ITR_CFALL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S2_DAT), static_cast<unsigned int>(ITR_CFALL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S2", ITR_CFALU_S2, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S2_DAT), static_cast<unsigned int>(ITR_CFALU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S2", ITR_EDGL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S2", ITR_EDGU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S2", ITR_ENAL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S2", ITR_ENAU_S2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S2", ITR_MODL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S2", ITR_MODU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S2", ITR_POLL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S2", ITR_POLU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S2", MIR_ACCL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S2_DAT), static_cast<unsigned int>(MIR_ACCL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S2", MIR_ACCU_S2, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S2_DAT), static_cast<unsigned int>(MIR_ACCU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S2", MIR_CTR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S2", MIR_MSKL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S2", MIR_MSKU_S2, 0, 0xffffff));
            // Module CPI_Dbg_Segment_S2
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S2", DBG_CMQ_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S2", DBG_CMQ_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S2,DBG_CMQ_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S2", DBG_DCPL_P_S2, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S2", DBG_DCPL_S2, 0, 0x0),
                       new XDB::MemHydrant(8192,DBG_DCPL_P_S2,DBG_DCPL_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_P_S2", DBG_DMRX_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_S2", DBG_DMRX_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DMRX_P_S2,DBG_DMRX_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_P_S2", DBG_DSQ_P_S2, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_S2", DBG_DSQ_S2, 0, 0x0),
                       new XDB::MemHydrant(256,DBG_DSQ_P_S2,DBG_DSQ_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_P_S2", DBG_DTA_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_S2", DBG_DTA_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DTA_P_S2,DBG_DTA_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S2", DBG_ICDC_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S2", DBG_ICDC_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S2,DBG_ICDC_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S2", DBG_INF_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S2", DBG_INF_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S2,DBG_INF_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S2", DBG_ISDC_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S2", DBG_ISDC_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S2,DBG_ISDC_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_P_S2", DBG_RDA_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_S2", DBG_RDA_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_RDA_P_S2,DBG_RDA_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S2", DBG_STP_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S2", DBG_STP_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S2,DBG_STP_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S2", SLG_AMSK_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S2", SLG_CSR_S2, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_TRG_EN_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S2_HDRFLT),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S2_CP_SZ),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_EN_WE), static_cast<unsigned int>(SLG_CSR_S2_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S2", SLG_DMSK_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S2", SLG_DTRG_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S2", SLG_HLDOFF_S2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S2", SLG_MEM_P_S2, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S2_WADR_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S2_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S2_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S2", SLG_MEM_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S2,SLG_MEM_P_S2_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S2", SLG_TADR_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S2", SST_DCPU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S2", SST_DDMA_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S2", SST_DDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S2", SST_MAXIO_S2, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SST_MAXIO_S2_RST), static_cast<unsigned int>(SST_MAXIO_S2_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S2", SST_MAXQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S2", SST_QCPU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S2", SST_QDMA_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S2", SST_QDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S2", SST_QSTP_S2, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG0
    namespace SEG1 {
      namespace CPIN { 
     // Begin Module CPI_SegIF_Page0
        // Definitions for CPI_SegIF_Page0::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000;
        constexpr   int SEG_DIAG_B3_OFFSET = 24;
        constexpr   int SEG_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        constexpr   int SEG_DIAG_B2_OFFSET = 16;
        constexpr   int SEG_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        constexpr   int SEG_DIAG_B1_OFFSET = 8;
        constexpr   int SEG_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        constexpr   int SEG_DIAG_N1_OFFSET = 4;
        constexpr   int SEG_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        constexpr   int SEG_DIAG_N0_OFFSET = 0;
        constexpr   int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_STATL
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL = 0x8;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_PBITS = 0xffff0000;
        constexpr   int SEG_STATL_PBITS_OFFSET = 16;
        constexpr   int SEG_STATL_PBITS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_STP = 0x8000;
        constexpr   int SEG_STATL_STL_STP_OFFSET = 15;
        constexpr   int SEG_STATL_STL_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_DSQ = 0x4000;
        constexpr   int SEG_STATL_STL_DSQ_OFFSET = 14;
        constexpr   int SEG_STATL_STL_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_ERR = 0x2000;
        constexpr   int SEG_STATL_DMA_ERR_OFFSET = 13;
        constexpr   int SEG_STATL_DMA_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_BUSY = 0x1000;
        constexpr   int SEG_STATL_DMA_BUSY_OFFSET = 12;
        constexpr   int SEG_STATL_DMA_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_ERR = 0x800;
        constexpr   int SEG_STATL_STP_ERR_OFFSET = 11;
        constexpr   int SEG_STATL_STP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_BUSY = 0x400;
        constexpr   int SEG_STATL_STP_BUSY_OFFSET = 10;
        constexpr   int SEG_STATL_STP_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SEG_ERR = 0x200;
        constexpr   int SEG_STATL_SEG_ERR_OFFSET = 9;
        constexpr   int SEG_STATL_SEG_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SGB_OFF = 0x100;
        constexpr   int SEG_STATL_SGB_OFF_OFFSET = 8;
        constexpr   int SEG_STATL_SGB_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_ERR = 0x8;
        constexpr   int SEG_STATL_DSQ_ERR_OFFSET = 3;
        constexpr   int SEG_STATL_DSQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_BUSY = 0x4;
        constexpr   int SEG_STATL_DSQ_BUSY_OFFSET = 2;
        constexpr   int SEG_STATL_DSQ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_MF_DATA = 0x2;
        constexpr   int SEG_STATL_MF_DATA_OFFSET = 1;
        constexpr   int SEG_STATL_MF_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DAC_NZ = 0x1;
        constexpr   int SEG_STATL_DAC_NZ_OFFSET = 0;
        constexpr   int SEG_STATL_DAC_NZ_RESET = 0x1;
        // Definitions for CPI_SegIF_Page0::SEG_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000;
        constexpr   int SEG_STATU_TAG_OFFSET = 24;
        constexpr   int SEG_STATU_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        constexpr   int SEG_STATU_PBITS_OFFSET = 0;
        constexpr   int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SBUS_CTL
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000;
        constexpr   int SBUS_CTL_RST_OFFSET = 31;
        constexpr   int SBUS_CTL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE_WE = 0x80000;
        constexpr   int SBUS_CTL_REFRATE_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE = 0x70000;
        constexpr   int SBUS_CTL_REFRATE_OFFSET = 16;
        constexpr   int SBUS_CTL_REFRATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ_WE = 0x8000;
        constexpr   int SBUS_CTL_ST_DSQ_WE_OFFSET = 15;
        constexpr   int SBUS_CTL_ST_DSQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ = 0x4000;
        constexpr   int SBUS_CTL_ST_DSQ_OFFSET = 14;
        constexpr   int SBUS_CTL_ST_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP_WE = 0x2000;
        constexpr   int SBUS_CTL_ST_STP_WE_OFFSET = 13;
        constexpr   int SBUS_CTL_ST_STP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP = 0x1000;
        constexpr   int SBUS_CTL_ST_STP_OFFSET = 12;
        constexpr   int SBUS_CTL_ST_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL_WE = 0x400;
        constexpr   int SBUS_CTL_EEVL_WE_OFFSET = 10;
        constexpr   int SBUS_CTL_EEVL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL = 0x300;
        constexpr   int SBUS_CTL_EEVL_OFFSET = 8;
        constexpr   int SBUS_CTL_EEVL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO_WE = 0x80;
        constexpr   int SBUS_CTL_TMO_WE_OFFSET = 7;
        constexpr   int SBUS_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO = 0x7f;
        constexpr   int SBUS_CTL_TMO_OFFSET = 0;
        constexpr   int SBUS_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_SegIF_Page0::SBUS_STAT
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT = 0x14;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_CMQ_ST = 0xf0000;
        constexpr   int SBUS_STAT_CMQ_ST_OFFSET = 16;
        constexpr   int SBUS_STAT_CMQ_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_REF = 0x800;
        constexpr   int SBUS_STAT_REF_OFFSET = 11;
        constexpr   int SBUS_STAT_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RATE = 0x400;
        constexpr   int SBUS_STAT_RATE_OFFSET = 10;
        constexpr   int SBUS_STAT_RATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RD_TO = 0x40;
        constexpr   int SBUS_STAT_RD_TO_OFFSET = 6;
        constexpr   int SBUS_STAT_RD_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_ERR = 0x20;
        constexpr   int SBUS_STAT_SB_ERR_OFFSET = 5;
        constexpr   int SBUS_STAT_SB_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_HLD = 0x10;
        constexpr   int SBUS_STAT_SB_HLD_OFFSET = 4;
        constexpr   int SBUS_STAT_SB_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_P0_TO = 0x8;
        constexpr   int SBUS_STAT_P0_TO_OFFSET = 3;
        constexpr   int SBUS_STAT_P0_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_TO = 0x4;
        constexpr   int SBUS_STAT_SB_TO_OFFSET = 2;
        constexpr   int SBUS_STAT_SB_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_LFSR_ERR = 0x2;
        constexpr   int SBUS_STAT_LFSR_ERR_OFFSET = 1;
        constexpr   int SBUS_STAT_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_OFF = 0x1;
        constexpr   int SBUS_STAT_SB_OFF_OFFSET = 0;
        constexpr   int SBUS_STAT_SB_OFF_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSR
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffff;
        constexpr   int SEG_LFSR_SEED_OFFSET = 0;
        constexpr   int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffff;
        constexpr   int SEG_LFSRU_SEED_OFFSET = 0;
        constexpr   int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CSR
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR = 0x20;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_DT_P = 0x7fc00000;
        constexpr   int DMA_CSR_DT_P_OFFSET = 22;
        constexpr   int DMA_CSR_DT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_MRX_ERR = 0x200000;
        constexpr   int DMA_CSR_MRX_ERR_OFFSET = 21;
        constexpr   int DMA_CSR_MRX_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_RDR_ERR = 0x100000;
        constexpr   int DMA_CSR_RDR_ERR_OFFSET = 20;
        constexpr   int DMA_CSR_RDR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SPF_ERR = 0x80000;
        constexpr   int DMA_CSR_SPF_ERR_OFFSET = 19;
        constexpr   int DMA_CSR_SPF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_CPL_ERR = 0x40000;
        constexpr   int DMA_CSR_CPL_ERR_OFFSET = 18;
        constexpr   int DMA_CSR_CPL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SEQ_ERR = 0x20000;
        constexpr   int DMA_CSR_SEQ_ERR_OFFSET = 17;
        constexpr   int DMA_CSR_SEQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_BSY = 0x10000;
        constexpr   int DMA_CSR_BSY_OFFSET = 16;
        constexpr   int DMA_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN_WE = 0x2000;
        constexpr   int DMA_CSR_EN_WE_OFFSET = 13;
        constexpr   int DMA_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN = 0x1000;
        constexpr   int DMA_CSR_EN_OFFSET = 12;
        constexpr   int DMA_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ_WE = 0x200;
        constexpr   int DMA_CSR_SZ_WE_OFFSET = 9;
        constexpr   int DMA_CSR_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ = 0x1ff;
        constexpr   int DMA_CSR_SZ_OFFSET = 0;
        constexpr   int DMA_CSR_SZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUL
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffc;
        constexpr   int DMA_CPUL_ADR_OFFSET = 2;
        constexpr   int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUU
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffff;
        constexpr   int DMA_CPUU_ADR_OFFSET = 0;
        constexpr   int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_CTL
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL = 0x30;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_FL_MF = 0x10000000;
        constexpr   int DSQ_CTL_FL_MF_OFFSET = 28;
        constexpr   int DSQ_CTL_FL_MF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN_WE = 0x8000000;
        constexpr   int DSQ_CTL_DMAEN_WE_OFFSET = 27;
        constexpr   int DSQ_CTL_DMAEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN = 0x4000000;
        constexpr   int DSQ_CTL_DMAEN_OFFSET = 26;
        constexpr   int DSQ_CTL_DMAEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN_WE = 0x2000000;
        constexpr   int DSQ_CTL_EN_WE_OFFSET = 25;
        constexpr   int DSQ_CTL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN = 0x1000000;
        constexpr   int DSQ_CTL_EN_OFFSET = 24;
        constexpr   int DSQ_CTL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST_WE = 0x200000;
        constexpr   int DSQ_CTL_OFST_WE_OFFSET = 21;
        constexpr   int DSQ_CTL_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST = 0x1fffff;
        constexpr   int DSQ_CTL_OFST_OFFSET = 0;
        constexpr   int DSQ_CTL_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_STAT
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT = 0x34;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_UF = 0x4000000;
        constexpr   int DSQ_STAT_MF_UF_OFFSET = 26;
        constexpr   int DSQ_STAT_MF_UF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0RD_ER = 0x2000000;
        constexpr   int DSQ_STAT_P0RD_ER_OFFSET = 25;
        constexpr   int DSQ_STAT_P0RD_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0WR_ER = 0x1000000;
        constexpr   int DSQ_STAT_P0WR_ER_OFFSET = 24;
        constexpr   int DSQ_STAT_P0WR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF3 = 0x800000;
        constexpr   int DSQ_STAT_LEF3_OFFSET = 23;
        constexpr   int DSQ_STAT_LEF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF2 = 0x400000;
        constexpr   int DSQ_STAT_LEF2_OFFSET = 22;
        constexpr   int DSQ_STAT_LEF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF1 = 0x200000;
        constexpr   int DSQ_STAT_LEF1_OFFSET = 21;
        constexpr   int DSQ_STAT_LEF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF0 = 0x100000;
        constexpr   int DSQ_STAT_LEF0_OFFSET = 20;
        constexpr   int DSQ_STAT_LEF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF3 = 0x80000;
        constexpr   int DSQ_STAT_EF3_OFFSET = 19;
        constexpr   int DSQ_STAT_EF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF2 = 0x40000;
        constexpr   int DSQ_STAT_EF2_OFFSET = 18;
        constexpr   int DSQ_STAT_EF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF1 = 0x20000;
        constexpr   int DSQ_STAT_EF1_OFFSET = 17;
        constexpr   int DSQ_STAT_EF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF0 = 0x10000;
        constexpr   int DSQ_STAT_EF0_OFFSET = 16;
        constexpr   int DSQ_STAT_EF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_TOST = 0xc000;
        constexpr   int DSQ_STAT_TOST_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_CRST = 0x3000;
        constexpr   int DSQ_STAT_CRST_OFFSET = 12;
        constexpr   int DSQ_STAT_CRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T2ST = 0xc00;
        constexpr   int DSQ_STAT_T2ST_OFFSET = 10;
        constexpr   int DSQ_STAT_T2ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T1ST = 0x300;
        constexpr   int DSQ_STAT_T1ST_OFFSET = 8;
        constexpr   int DSQ_STAT_T1ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_HCND = 0xf0;
        constexpr   int DSQ_STAT_HCND_OFFSET = 4;
        constexpr   int DSQ_STAT_HCND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_SQ_ERR = 0x8;
        constexpr   int DSQ_STAT_SQ_ERR_OFFSET = 3;
        constexpr   int DSQ_STAT_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_OF = 0x4;
        constexpr   int DSQ_STAT_MF_OF_OFFSET = 2;
        constexpr   int DSQ_STAT_MF_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MFC_OF = 0x2;
        constexpr   int DSQ_STAT_MFC_OF_OFFSET = 1;
        constexpr   int DSQ_STAT_MFC_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_BSY = 0x1;
        constexpr   int DSQ_STAT_BSY_OFFSET = 0;
        constexpr   int DSQ_STAT_BSY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_BASE
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE = 0x38;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK_WE = 0x4000000;
        constexpr   int DSQ_BASE_BNK_WE_OFFSET = 26;
        constexpr   int DSQ_BASE_BNK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK = 0x3800000;
        constexpr   int DSQ_BASE_BNK_OFFSET = 23;
        constexpr   int DSQ_BASE_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST_WE = 0x400000;
        constexpr   int DSQ_BASE_OFST_WE_OFFSET = 22;
        constexpr   int DSQ_BASE_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST = 0x3ffffe;
        constexpr   int DSQ_BASE_OFST_OFFSET = 1;
        constexpr   int DSQ_BASE_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MCTR
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        constexpr   int DSQ_MCTR_CNT_OFFSET = 0;
        constexpr   int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        constexpr   int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        constexpr   int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        constexpr   int DSQ_MFIFO_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        constexpr   int DSQ_MEM_P_BNK_OFFSET = 22;
        constexpr   int DSQ_MEM_P_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        constexpr   int DSQ_MEM_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_CSR
        constexpr  XDB::REG_ADDR_TYPE STP_CSR = 0x58;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_CPOS = 0xff0000;
        constexpr   int STP_CSR_CPOS_OFFSET = 16;
        constexpr   int STP_CSR_CPOS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_BSY = 0x8000;
        constexpr   int STP_CSR_BSY_OFFSET = 15;
        constexpr   int STP_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_RD_ERR = 0x4000;
        constexpr   int STP_CSR_RD_ERR_OFFSET = 14;
        constexpr   int STP_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_P0_ERR = 0x2000;
        constexpr   int STP_CSR_P0_ERR_OFFSET = 13;
        constexpr   int STP_CSR_P0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_SQ_ERR = 0x1000;
        constexpr   int STP_CSR_SQ_ERR_OFFSET = 12;
        constexpr   int STP_CSR_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN_WE = 0x800;
        constexpr   int STP_CSR_EN_WE_OFFSET = 11;
        constexpr   int STP_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN = 0x400;
        constexpr   int STP_CSR_EN_OFFSET = 10;
        constexpr   int STP_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ_WE = 0x100;
        constexpr   int STP_CSR_TSZ_WE_OFFSET = 8;
        constexpr   int STP_CSR_TSZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ = 0xff;
        constexpr   int STP_CSR_TSZ_OFFSET = 0;
        constexpr   int STP_CSR_TSZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffff;
        constexpr   int STP_INSTR_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR_P
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        constexpr   int STP_INSTR_P_ADR_OFFSET = 0;
        constexpr   int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR = 0x60;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_BUSY = 0x80000000;
        constexpr   int JTAG_CSR_BUSY_OFFSET = 31;
        constexpr   int JTAG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SM = 0x7000000;
        constexpr   int JTAG_CSR_SM_OFFSET = 24;
        constexpr   int JTAG_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD1_ERR = 0x40000;
        constexpr   int JTAG_CSR_RD1_ERR_OFFSET = 18;
        constexpr   int JTAG_CSR_RD1_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD0_ERR = 0x20000;
        constexpr   int JTAG_CSR_RD0_ERR_OFFSET = 17;
        constexpr   int JTAG_CSR_RD0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_WR_ERR = 0x10000;
        constexpr   int JTAG_CSR_WR_ERR_OFFSET = 16;
        constexpr   int JTAG_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_WE = 0x200;
        constexpr   int JTAG_CSR_GLBL_WE_OFFSET = 9;
        constexpr   int JTAG_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE1 = 0x100;
        constexpr   int JTAG_CSR_GLBL_OE1_OFFSET = 8;
        constexpr   int JTAG_CSR_GLBL_OE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE0 = 0x80;
        constexpr   int JTAG_CSR_GLBL_OE0_OFFSET = 7;
        constexpr   int JTAG_CSR_GLBL_OE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT_WE = 0x40;
        constexpr   int JTAG_CSR_PORT_WE_OFFSET = 6;
        constexpr   int JTAG_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT1_EN = 0x20;
        constexpr   int JTAG_CSR_PORT1_EN_OFFSET = 5;
        constexpr   int JTAG_CSR_PORT1_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT0_EN = 0x10;
        constexpr   int JTAG_CSR_PORT0_EN_OFFSET = 4;
        constexpr   int JTAG_CSR_PORT0_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED_WE = 0x4;
        constexpr   int JTAG_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int JTAG_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED = 0x3;
        constexpr   int JTAG_CSR_SPEED_OFFSET = 0;
        constexpr   int JTAG_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_WR
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR = 0x64;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_SHFT_CNT = 0x70000;
        constexpr   int JTAG_WR_SHFT_CNT_OFFSET = 16;
        constexpr   int JTAG_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TMS = 0xff00;
        constexpr   int JTAG_WR_TMS_OFFSET = 8;
        constexpr   int JTAG_WR_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TDI = 0xff;
        constexpr   int JTAG_WR_TDI_OFFSET = 0;
        constexpr   int JTAG_WR_TDI_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVDSQ
        constexpr  XDB::REG_ADDR_TYPE EVDSQ = 0xd0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR_WE = 0x8000;
        constexpr   int EVDSQ_PTR_WE_OFFSET = 15;
        constexpr   int EVDSQ_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR = 0x6000;
        constexpr   int EVDSQ_PTR_OFFSET = 13;
        constexpr   int EVDSQ_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC_WE = 0x1000;
        constexpr   int EVDSQ_OPC_WE_OFFSET = 12;
        constexpr   int EVDSQ_OPC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC = 0xf00;
        constexpr   int EVDSQ_OPC_OFFSET = 8;
        constexpr   int EVDSQ_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_EV = 0xff;
        constexpr   int EVDSQ_EV_OFFSET = 0;
        constexpr   int EVDSQ_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVMAP
        constexpr  XDB::REG_ADDR_TYPE EVMAP = 0xd4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR_WE = 0x10000000;
        constexpr   int EVMAP_PTR_WE_OFFSET = 28;
        constexpr   int EVMAP_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OUT = 0x8000000;
        constexpr   int EVMAP_OUT_OFFSET = 27;
        constexpr   int EVMAP_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR = 0x7000000;
        constexpr   int EVMAP_PTR_OFFSET = 24;
        constexpr   int EVMAP_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID_WE = 0x100000;
        constexpr   int EVMAP_OPID_WE_OFFSET = 20;
        constexpr   int EVMAP_OPID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID = 0xff000;
        constexpr   int EVMAP_OPID_OFFSET = 12;
        constexpr   int EVMAP_OPID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_SHRID = 0x700;
        constexpr   int EVMAP_SHRID_OFFSET = 8;
        constexpr   int EVMAP_SHRID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV_WE = 0x8;
        constexpr   int EVMAP_EV_WE_OFFSET = 3;
        constexpr   int EVMAP_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV = 0x7;
        constexpr   int EVMAP_EV_OFFSET = 0;
        constexpr   int EVMAP_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVGEN
        constexpr  XDB::REG_ADDR_TYPE EVGEN = 0xd8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM_WE = 0x2000000;
        constexpr   int EVGEN_FRM_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM = 0x1000000;
        constexpr   int EVGEN_FRM_OFFSET = 24;
        constexpr   int EVGEN_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE_WE = 0x800000;
        constexpr   int EVGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE = 0x300000;
        constexpr   int EVGEN_DONE_OFFSET = 20;
        constexpr   int EVGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV_WE = 0x10000;
        constexpr   int EVGEN_EV_WE_OFFSET = 16;
        constexpr   int EVGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_LEV = 0xff00;
        constexpr   int EVGEN_LEV_OFFSET = 8;
        constexpr   int EVGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV = 0xff;
        constexpr   int EVGEN_EV_OFFSET = 0;
        constexpr   int EVGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVTRG_DLY
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY = 0xdc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA_WE = 0x80;
        constexpr   int EVTRG_DLY_ENEVA_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA = 0x40;
        constexpr   int EVTRG_DLY_ENEVA_OFFSET = 6;
        constexpr   int EVTRG_DLY_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY_WE = 0x20;
        constexpr   int EVTRG_DLY_SCDLY_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY = 0x1f;
        constexpr   int EVTRG_DLY_SCDLY_OFFSET = 0;
        constexpr   int EVTRG_DLY_SCDLY_RESET = 0x0;
      // End Module CPI_SegIF_Page0
      // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0::EVRGEN
        constexpr  XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        constexpr   int EVRGEN_FLDBG_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        constexpr   int EVRGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVRGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        constexpr   int EVRGEN_DONE_OFFSET = 20;
        constexpr   int EVRGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        constexpr   int EVRGEN_EV_WE_OFFSET = 16;
        constexpr   int EVRGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        constexpr   int EVRGEN_LEV_OFFSET = 8;
        constexpr   int EVRGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        constexpr   int EVRGEN_EV_OFFSET = 0;
        constexpr   int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::EVRDBG
        constexpr  XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000;
        constexpr   int EVRDBG_ALGN_EN_OFFSET = 31;
        constexpr   int EVRDBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        constexpr   int EVRDBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        constexpr   int EVRDBG_FRC_OFFSET = 29;
        constexpr   int EVRDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        constexpr   int EVRDBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        constexpr   int EVRDBG_FAIL_OFFSET = 20;
        constexpr   int EVRDBG_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        constexpr   int EVRDBG_OPC_OFFSET = 16;
        constexpr   int EVRDBG_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        constexpr   int EVRDBG_OPR_OFFSET = 8;
        constexpr   int EVRDBG_OPR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        constexpr   int EVRDBG_EV_OFFSET = 0;
        constexpr   int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_EXT = 0x7000000;
        constexpr   int RSRC_MSK_P_RM_EXT_OFFSET = 24;
        constexpr   int RSRC_MSK_P_RM_EXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_WR = 0x800000;
        constexpr   int RSRC_MSK_P_RM_WR_OFFSET = 23;
        constexpr   int RSRC_MSK_P_RM_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_RD = 0x400000;
        constexpr   int RSRC_MSK_P_RM_RD_OFFSET = 22;
        constexpr   int RSRC_MSK_P_RM_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        constexpr   int RSRC_MSK_P_CLR_OFFSET = 7;
        constexpr   int RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        constexpr   int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        constexpr   int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        constexpr   int RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000;
        constexpr   int FPGA_DIAG_B3_OFFSET = 24;
        constexpr   int FPGA_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        constexpr   int FPGA_DIAG_B2_OFFSET = 16;
        constexpr   int FPGA_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        constexpr   int FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        constexpr   int FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        constexpr   int FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page0
      // Begin Module CPI_SegIF_Serial
        // Definitions for CPI_SegIF_Serial::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0x70;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_BUSY = 0x80000000;
        constexpr   int I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RSC_BUSY = 0x20000000;
        constexpr   int I2C_CSR_RSC_BUSY_OFFSET = 29;
        constexpr   int I2C_CSR_RSC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SM = 0xf000000;
        constexpr   int I2C_CSR_SM_OFFSET = 24;
        constexpr   int I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_COL_ERR = 0x200000;
        constexpr   int I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_ERR = 0x40000;
        constexpr   int I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_WR_ERR = 0x10000;
        constexpr   int I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY = 0x300;
        constexpr   int I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RST = 0x80;
        constexpr   int I2C_CSR_RST_OFFSET = 7;
        constexpr   int I2C_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT_WE = 0x40;
        constexpr   int I2C_CSR_PORT_WE_OFFSET = 6;
        constexpr   int I2C_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT = 0x30;
        constexpr   int I2C_CSR_PORT_OFFSET = 4;
        constexpr   int I2C_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED_WE = 0x4;
        constexpr   int I2C_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int I2C_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED = 0x3;
        constexpr   int I2C_CSR_SPEED_OFFSET = 0;
        constexpr   int I2C_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_WR
        constexpr  XDB::REG_ADDR_TYPE I2C_WR = 0x74;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_RD_RST = 0x20000000;
        constexpr   int I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_START = 0x10000000;
        constexpr   int I2C_WR_START_OFFSET = 28;
        constexpr   int I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_STOP = 0x8000000;
        constexpr   int I2C_WR_STOP_OFFSET = 27;
        constexpr   int I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_MODE = 0x4000000;
        constexpr   int I2C_WR_MODE_OFFSET = 26;
        constexpr   int I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE2 = 0xff0000;
        constexpr   int I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE1 = 0xff00;
        constexpr   int I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE0 = 0xff;
        constexpr   int I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::GPIO
        constexpr  XDB::REG_ADDR_TYPE GPIO = 0x7c;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RDAT = 0x80000000;
        constexpr   int GPIO_GPIO8_RDAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WE = 0x40000000;
        constexpr   int GPIO_GPIO8_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RX = 0x20000000;
        constexpr   int GPIO_GPIO8_RX_OFFSET = 29;
        constexpr   int GPIO_GPIO8_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WDAT = 0x10000000;
        constexpr   int GPIO_GPIO8_WDAT_OFFSET = 28;
        constexpr   int GPIO_GPIO8_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RDAT = 0x8000000;
        constexpr   int GPIO_GPIO7_RDAT_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WE = 0x4000000;
        constexpr   int GPIO_GPIO7_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RX = 0x2000000;
        constexpr   int GPIO_GPIO7_RX_OFFSET = 25;
        constexpr   int GPIO_GPIO7_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WDAT = 0x1000000;
        constexpr   int GPIO_GPIO7_WDAT_OFFSET = 24;
        constexpr   int GPIO_GPIO7_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RDAT = 0x800000;
        constexpr   int GPIO_GPIO6_RDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WE = 0x400000;
        constexpr   int GPIO_GPIO6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RX = 0x200000;
        constexpr   int GPIO_GPIO6_RX_OFFSET = 21;
        constexpr   int GPIO_GPIO6_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WDAT = 0x100000;
        constexpr   int GPIO_GPIO6_WDAT_OFFSET = 20;
        constexpr   int GPIO_GPIO6_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RDAT = 0x80000;
        constexpr   int GPIO_GPIO5_RDAT_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WE = 0x40000;
        constexpr   int GPIO_GPIO5_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RX = 0x20000;
        constexpr   int GPIO_GPIO5_RX_OFFSET = 17;
        constexpr   int GPIO_GPIO5_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WDAT = 0x10000;
        constexpr   int GPIO_GPIO5_WDAT_OFFSET = 16;
        constexpr   int GPIO_GPIO5_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RDAT = 0x8000;
        constexpr   int GPIO_GPIO4_RDAT_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WE = 0x4000;
        constexpr   int GPIO_GPIO4_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RX = 0x2000;
        constexpr   int GPIO_GPIO4_RX_OFFSET = 13;
        constexpr   int GPIO_GPIO4_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WDAT = 0x1000;
        constexpr   int GPIO_GPIO4_WDAT_OFFSET = 12;
        constexpr   int GPIO_GPIO4_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RDAT = 0x800;
        constexpr   int GPIO_GPIO3_RDAT_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WE = 0x400;
        constexpr   int GPIO_GPIO3_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RX = 0x200;
        constexpr   int GPIO_GPIO3_RX_OFFSET = 9;
        constexpr   int GPIO_GPIO3_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WDAT = 0x100;
        constexpr   int GPIO_GPIO3_WDAT_OFFSET = 8;
        constexpr   int GPIO_GPIO3_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RDAT = 0x80;
        constexpr   int GPIO_GPIO2_RDAT_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WE = 0x40;
        constexpr   int GPIO_GPIO2_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RX = 0x20;
        constexpr   int GPIO_GPIO2_RX_OFFSET = 5;
        constexpr   int GPIO_GPIO2_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WDAT = 0x10;
        constexpr   int GPIO_GPIO2_WDAT_OFFSET = 4;
        constexpr   int GPIO_GPIO2_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RDAT = 0x8;
        constexpr   int GPIO_GPIO1_RDAT_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WE = 0x4;
        constexpr   int GPIO_GPIO1_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RX = 0x2;
        constexpr   int GPIO_GPIO1_RX_OFFSET = 1;
        constexpr   int GPIO_GPIO1_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WDAT = 0x1;
        constexpr   int GPIO_GPIO1_WDAT_OFFSET = 0;
        constexpr   int GPIO_GPIO1_WDAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR = 0x80;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_BUSY = 0x80000000;
        constexpr   int SPI_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SM = 0x7000000;
        constexpr   int SPI_CSR_SM_OFFSET = 24;
        constexpr   int SPI_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_MODE_WE = 0x800;
        constexpr   int SPI_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_MODE = 0x600;
        constexpr   int SPI_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_PORT_WE = 0x40;
        constexpr   int SPI_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_PORT = 0x30;
        constexpr   int SPI_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_HALF_SPEED = 0x8;
        constexpr   int SPI_CSR_HALF_SPEED_OFFSET = 3;
        constexpr   int SPI_CSR_HALF_SPEED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED = 0x3;
        constexpr   int SPI_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_WR = 0x84;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_RD_RST = 0x8000000;
        constexpr   int SPI_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_CS = 0x4000000;
        constexpr   int SPI_WR_CS_OFFSET = 26;
        constexpr   int SPI_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE1 = 0xff00;
        constexpr   int SPI_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE0 = 0xff;
        constexpr   int SPI_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffff;
        constexpr   int SPI_RD_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_RD_DMA_DAT_OFFSET = 0;
        // End Module CPI_SegIF_Serial
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN");
            // Module CPI_SegIF_Page0
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL", DMA_CPUL, 0, 0xfffffffc));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU", DMA_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR", DMA_CSR, 0, 0x3e33ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DMA_CSR_MRX_ERR), static_cast<unsigned int>(DMA_CSR_MRX_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_RDR_ERR), static_cast<unsigned int>(DMA_CSR_RDR_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SPF_ERR), static_cast<unsigned int>(DMA_CSR_SPF_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_CPL_ERR), static_cast<unsigned int>(DMA_CSR_CPL_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SEQ_ERR), static_cast<unsigned int>(DMA_CSR_SEQ_ERR),
                           "WE", static_cast<unsigned int>(DMA_CSR_EN_WE), static_cast<unsigned int>(DMA_CSR_EN),
                           "WE", static_cast<unsigned int>(DMA_CSR_SZ_WE), static_cast<unsigned int>(DMA_CSR_SZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE", DSQ_BASE, 0, 0x7fffffe),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSQ_BASE_BNK_WE), static_cast<unsigned int>(DSQ_BASE_BNK),
                           "WE", static_cast<unsigned int>(DSQ_BASE_OFST_WE), static_cast<unsigned int>(DSQ_BASE_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL", DSQ_CTL, 0, 0x1f3fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DSQ_CTL_FL_MF), static_cast<unsigned int>(DSQ_CTL_FL_MF),
                           "WE", static_cast<unsigned int>(DSQ_CTL_DMAEN_WE), static_cast<unsigned int>(DSQ_CTL_DMAEN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_EN_WE), static_cast<unsigned int>(DSQ_CTL_EN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_OFST_WE), static_cast<unsigned int>(DSQ_CTL_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR", DSQ_MCTR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM", DSQ_MEM, 0, 0xffffffff),
                       new XDB::MemHydrant(32768,DSQ_MEM_P,DSQ_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P", DSQ_MEM_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO", DSQ_MFIFO, 0, 0xffffffff),
                       new XDB::MemHydrant(256,DSQ_MFIFO_P,DSQ_MFIFO_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P", DSQ_MFIFO_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT", DSQ_STAT, 0, 0x7f0000e),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_UF), static_cast<unsigned int>(DSQ_STAT_MF_UF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0RD_ER), static_cast<unsigned int>(DSQ_STAT_P0RD_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0WR_ER), static_cast<unsigned int>(DSQ_STAT_P0WR_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF3), static_cast<unsigned int>(DSQ_STAT_LEF3),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF2), static_cast<unsigned int>(DSQ_STAT_LEF2),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF1), static_cast<unsigned int>(DSQ_STAT_LEF1),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF0), static_cast<unsigned int>(DSQ_STAT_LEF0),
                           "RC", static_cast<unsigned int>(DSQ_STAT_SQ_ERR), static_cast<unsigned int>(DSQ_STAT_SQ_ERR),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_OF), static_cast<unsigned int>(DSQ_STAT_MF_OF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVDSQ", EVDSQ, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVDSQ_PTR_WE), static_cast<unsigned int>(EVDSQ_PTR),
                           "WE", static_cast<unsigned int>(EVDSQ_OPC_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0x3b1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVGEN_FRM_WE), static_cast<unsigned int>(EVGEN_FRM),
                           "WE", static_cast<unsigned int>(EVGEN_DONE_WE), static_cast<unsigned int>(EVGEN_DONE),
                           "WE", static_cast<unsigned int>(EVGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVMAP_PTR_WE), static_cast<unsigned int>(0x18000000),
                           "WE", static_cast<unsigned int>(EVMAP_OPID_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(EVMAP_EV_WE), static_cast<unsigned int>(EVMAP_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY", EVTRG_DLY, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVTRG_DLY_ENEVA_WE), static_cast<unsigned int>(EVTRG_DLY_ENEVA),
                           "WE", static_cast<unsigned int>(EVTRG_DLY_SCDLY_WE), static_cast<unsigned int>(EVTRG_DLY_SCDLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR", JTAG_CSR, 0, 0x703f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD1_ERR), static_cast<unsigned int>(JTAG_CSR_RD1_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD0_ERR), static_cast<unsigned int>(JTAG_CSR_RD0_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_WR_ERR), static_cast<unsigned int>(JTAG_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(JTAG_CSR_GLBL_WE), static_cast<unsigned int>(0x180),
                           "WE", static_cast<unsigned int>(JTAG_CSR_PORT_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(JTAG_CSR_SPEED_WE), static_cast<unsigned int>(JTAG_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0", JTAG_RD0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1", JTAG_RD1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR", JTAG_WR, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x800ff4ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SBUS_CTL_RST), static_cast<unsigned int>(SBUS_CTL_RST),
                           "WE", static_cast<unsigned int>(SBUS_CTL_REFRATE_WE), static_cast<unsigned int>(SBUS_CTL_REFRATE),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_DSQ_WE), static_cast<unsigned int>(SBUS_CTL_ST_DSQ),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_STP_WE), static_cast<unsigned int>(SBUS_CTL_ST_STP),
                           "WE", static_cast<unsigned int>(SBUS_CTL_EEVL_WE), static_cast<unsigned int>(SBUS_CTL_EEVL),
                           "WE", static_cast<unsigned int>(SBUS_CTL_TMO_WE), static_cast<unsigned int>(SBUS_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT", SBUS_STAT, 0, 0x4f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SBUS_STAT_RD_TO), static_cast<unsigned int>(SBUS_STAT_RD_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_P0_TO), static_cast<unsigned int>(SBUS_STAT_P0_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_TO), static_cast<unsigned int>(SBUS_STAT_SB_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_LFSR_ERR), static_cast<unsigned int>(SBUS_STAT_LFSR_ERR),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSR", SEG_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSRU", SEG_LFSRU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL", SEG_STATL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU", SEG_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR", STP_CSR, 0, 0x7dff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(STP_CSR_RD_ERR), static_cast<unsigned int>(STP_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_P0_ERR), static_cast<unsigned int>(STP_CSR_P0_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_SQ_ERR), static_cast<unsigned int>(STP_CSR_SQ_ERR),
                           "WE", static_cast<unsigned int>(STP_CSR_EN_WE), static_cast<unsigned int>(STP_CSR_EN),
                           "WE", static_cast<unsigned int>(STP_CSR_TSZ_WE), static_cast<unsigned int>(STP_CSR_TSZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR", STP_INSTR, 0, 0xffffffff),
                       new XDB::MemHydrant(512,STP_INSTR_P,STP_INSTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P", STP_INSTR_P, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffff));
            // Module CPI_SegRemote_Page0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRDBG_ALGN_EN), static_cast<unsigned int>(EVRDBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EVRDBG_FRC_WE), static_cast<unsigned int>(0x3f800000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRGEN_FLDBG), static_cast<unsigned int>(EVRGEN_FLDBG),
                           "WE", static_cast<unsigned int>(EVRGEN_DONE_WE), static_cast<unsigned int>(EVRGEN_DONE),
                           "WE", static_cast<unsigned int>(EVRGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x7fc00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_WR), static_cast<unsigned int>(RSRC_MSK_P_RM_WR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_RD), static_cast<unsigned int>(RSRC_MSK_P_RM_RD),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(0x180000),
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffff));
            // Module CPI_SegIF_Serial
            myRegs.add(new XDB::RegisterInfo("GPIO", GPIO, 0, 0x77777777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_GPIO8_WE), static_cast<unsigned int>(0x30000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO7_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO6_WE), static_cast<unsigned int>(0x300000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO5_WE), static_cast<unsigned int>(0x30000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO4_WE), static_cast<unsigned int>(0x3000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO3_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(GPIO_GPIO2_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(GPIO_GPIO1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR", I2C_CSR, 0, 0x3d07f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(I2C_CSR_COL_ERR), static_cast<unsigned int>(I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NAK_ERR), static_cast<unsigned int>(I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NSI_ERR), static_cast<unsigned int>(I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_RD_ERR), static_cast<unsigned int>(I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_WR_ERR), static_cast<unsigned int>(I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(I2C_CSR_RST), static_cast<unsigned int>(I2C_CSR_RST),
                           "WE", static_cast<unsigned int>(I2C_CSR_PORT_WE), static_cast<unsigned int>(I2C_CSR_PORT),
                           "WE", static_cast<unsigned int>(I2C_CSR_SPEED_WE), static_cast<unsigned int>(I2C_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_RD", I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("I2C_WR", I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cfff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SPI_CSR_RD_ERR), static_cast<unsigned int>(SPI_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_CSR_WR_ERR), static_cast<unsigned int>(SPI_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_CSR_MODE_WE), static_cast<unsigned int>(SPI_CSR_MODE),
                           "WE", static_cast<unsigned int>(SPI_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_CSR_PORT_WE), static_cast<unsigned int>(SPI_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_CSR_SPEED_WE), static_cast<unsigned int>(SPI_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_RD", SPI_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_DMA", SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR", SPI_WR, 0, 0xfffffff));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace EVS { 
     // Begin Module EVSW_Page1
        // Definitions for EVSW_Page1_EVSW_P1_rev0::EV_STAT
        constexpr  XDB::REG_ADDR_TYPE EV_STAT = 0x100;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_DULCK = 0x800000;
        constexpr   int EV_STAT_DULCK_OFFSET = 23;
        constexpr   int EV_STAT_DULCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_RULCK = 0x400000;
        constexpr   int EV_STAT_RULCK_OFFSET = 22;
        constexpr   int EV_STAT_RULCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_SLT_ABUSY = 0x200000;
        constexpr   int EV_STAT_SLT_ABUSY_OFFSET = 21;
        constexpr   int EV_STAT_SLT_ABUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_SLT_ADONE = 0x100000;
        constexpr   int EV_STAT_SLT_ADONE_OFFSET = 20;
        constexpr   int EV_STAT_SLT_ADONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_SLT_LNKERR = 0x80000;
        constexpr   int EV_STAT_SLT_LNKERR_OFFSET = 19;
        constexpr   int EV_STAT_SLT_LNKERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_IMA_PHYUP = 0x20000;
        constexpr   int EV_STAT_IMA_PHYUP_OFFSET = 17;
        constexpr   int EV_STAT_IMA_PHYUP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_IMA_LNKERR = 0x10000;
        constexpr   int EV_STAT_IMA_LNKERR_OFFSET = 16;
        constexpr   int EV_STAT_IMA_LNKERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_OPERR = 0x400;
        constexpr   int EV_STAT_OPERR_OFFSET = 10;
        constexpr   int EV_STAT_OPERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_OPC_3QFULL = 0x200;
        constexpr   int EV_STAT_OPC_3QFULL_OFFSET = 9;
        constexpr   int EV_STAT_OPC_3QFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_SLAVE = 0x10;
        constexpr   int EV_STAT_SLAVE_OFFSET = 4;
        constexpr   int EV_STAT_SLAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_LOG_OVF = 0x2;
        constexpr   int EV_STAT_LOG_OVF_OFFSET = 1;
        constexpr   int EV_STAT_LOG_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV_STAT_LOG_DAV = 0x1;
        constexpr   int EV_STAT_LOG_DAV_OFFSET = 0;
        constexpr   int EV_STAT_LOG_DAV_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::OPC_CSR
        constexpr  XDB::REG_ADDR_TYPE OPC_CSR = 0x104;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_DUN_OVF = 0x80000000;
        constexpr   int OPC_CSR_DUN_OVF_OFFSET = 31;
        constexpr   int OPC_CSR_DUN_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_DUN_3QFULL = 0x40000000;
        constexpr   int OPC_CSR_DUN_3QFULL_OFFSET = 30;
        constexpr   int OPC_CSR_DUN_3QFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_DUN_1QFULL = 0x20000000;
        constexpr   int OPC_CSR_DUN_1QFULL_OFFSET = 29;
        constexpr   int OPC_CSR_DUN_1QFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_DUN_EMPTY = 0x10000000;
        constexpr   int OPC_CSR_DUN_EMPTY_OFFSET = 28;
        constexpr   int OPC_CSR_DUN_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_OPC_OVF = 0x8000000;
        constexpr   int OPC_CSR_OPC_OVF_OFFSET = 27;
        constexpr   int OPC_CSR_OPC_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_OPC_3QFULL = 0x4000000;
        constexpr   int OPC_CSR_OPC_3QFULL_OFFSET = 26;
        constexpr   int OPC_CSR_OPC_3QFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_OPC_1QFULL = 0x2000000;
        constexpr   int OPC_CSR_OPC_1QFULL_OFFSET = 25;
        constexpr   int OPC_CSR_OPC_1QFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_OPC_EMPTY = 0x1000000;
        constexpr   int OPC_CSR_OPC_EMPTY_OFFSET = 24;
        constexpr   int OPC_CSR_OPC_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_FRM_OVF = 0x800000;
        constexpr   int OPC_CSR_FRM_OVF_OFFSET = 23;
        constexpr   int OPC_CSR_FRM_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_FRM_3QFULL = 0x400000;
        constexpr   int OPC_CSR_FRM_3QFULL_OFFSET = 22;
        constexpr   int OPC_CSR_FRM_3QFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_FRM_EMPTY = 0x200000;
        constexpr   int OPC_CSR_FRM_EMPTY_OFFSET = 21;
        constexpr   int OPC_CSR_FRM_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_CRC_INT_WE = 0x80000;
        constexpr   int OPC_CSR_CRC_INT_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_CRC_INT = 0x70000;
        constexpr   int OPC_CSR_CRC_INT_OFFSET = 16;
        constexpr   int OPC_CSR_CRC_INT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_OPC_WE = 0x8000;
        constexpr   int OPC_CSR_OPC_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_GMSYNC = 0x4000;
        constexpr   int OPC_CSR_GMSYNC_OFFSET = 14;
        constexpr   int OPC_CSR_GMSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_GSYNC10 = 0x2000;
        constexpr   int OPC_CSR_GSYNC10_OFFSET = 13;
        constexpr   int OPC_CSR_GSYNC10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_WSYNC10 = 0x1000;
        constexpr   int OPC_CSR_WSYNC10_OFFSET = 12;
        constexpr   int OPC_CSR_WSYNC10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_OPC = 0xf00;
        constexpr   int OPC_CSR_OPC_OFFSET = 8;
        constexpr   int OPC_CSR_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPC_CSR_OPERAND = 0xff;
        constexpr   int OPC_CSR_OPERAND_OFFSET = 0;
        constexpr   int OPC_CSR_OPERAND_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::SL_EVNT
        constexpr  XDB::REG_ADDR_TYPE SL_EVNT = 0x110;
        constexpr   XDB::REG_MASK_TYPE SL_EVNT_SEL = 0xff;
        constexpr   int SL_EVNT_SEL_OFFSET = 0;
        constexpr   int SL_EVNT_SEL_RESET = 0xff;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::SL_EVNT_P
        constexpr  XDB::REG_ADDR_TYPE SL_EVNT_P = 0x114;
        constexpr   XDB::REG_MASK_TYPE SL_EVNT_P_ADR = 0x3f;
        constexpr   int SL_EVNT_P_ADR_OFFSET = 0;
        constexpr   int SL_EVNT_P_ADR_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::MR_EVNT
        constexpr  XDB::REG_ADDR_TYPE MR_EVNT = 0x118;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E15_WE = 0x80000000;
        constexpr   int MR_EVNT_E15_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E15 = 0x40000000;
        constexpr   int MR_EVNT_E15_OFFSET = 30;
        constexpr   int MR_EVNT_E15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E14_WE = 0x20000000;
        constexpr   int MR_EVNT_E14_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E14 = 0x10000000;
        constexpr   int MR_EVNT_E14_OFFSET = 28;
        constexpr   int MR_EVNT_E14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E13_WE = 0x8000000;
        constexpr   int MR_EVNT_E13_WE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E13 = 0x4000000;
        constexpr   int MR_EVNT_E13_OFFSET = 26;
        constexpr   int MR_EVNT_E13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E12_WE = 0x2000000;
        constexpr   int MR_EVNT_E12_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E12 = 0x1000000;
        constexpr   int MR_EVNT_E12_OFFSET = 24;
        constexpr   int MR_EVNT_E12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E11_WE = 0x800000;
        constexpr   int MR_EVNT_E11_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E11 = 0x400000;
        constexpr   int MR_EVNT_E11_OFFSET = 22;
        constexpr   int MR_EVNT_E11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E10_WE = 0x200000;
        constexpr   int MR_EVNT_E10_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E10 = 0x100000;
        constexpr   int MR_EVNT_E10_OFFSET = 20;
        constexpr   int MR_EVNT_E10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E9_WE = 0x80000;
        constexpr   int MR_EVNT_E9_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E9 = 0x40000;
        constexpr   int MR_EVNT_E9_OFFSET = 18;
        constexpr   int MR_EVNT_E9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E8_WE = 0x20000;
        constexpr   int MR_EVNT_E8_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E8 = 0x10000;
        constexpr   int MR_EVNT_E8_OFFSET = 16;
        constexpr   int MR_EVNT_E8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E7_WE = 0x8000;
        constexpr   int MR_EVNT_E7_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E7 = 0x4000;
        constexpr   int MR_EVNT_E7_OFFSET = 14;
        constexpr   int MR_EVNT_E7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E6_WE = 0x2000;
        constexpr   int MR_EVNT_E6_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E6 = 0x1000;
        constexpr   int MR_EVNT_E6_OFFSET = 12;
        constexpr   int MR_EVNT_E6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E5_WE = 0x800;
        constexpr   int MR_EVNT_E5_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E5 = 0x400;
        constexpr   int MR_EVNT_E5_OFFSET = 10;
        constexpr   int MR_EVNT_E5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E4_WE = 0x200;
        constexpr   int MR_EVNT_E4_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E4 = 0x100;
        constexpr   int MR_EVNT_E4_OFFSET = 8;
        constexpr   int MR_EVNT_E4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E3_WE = 0x80;
        constexpr   int MR_EVNT_E3_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E3 = 0x40;
        constexpr   int MR_EVNT_E3_OFFSET = 6;
        constexpr   int MR_EVNT_E3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E2_WE = 0x20;
        constexpr   int MR_EVNT_E2_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E2 = 0x10;
        constexpr   int MR_EVNT_E2_OFFSET = 4;
        constexpr   int MR_EVNT_E2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E1_WE = 0x8;
        constexpr   int MR_EVNT_E1_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E1 = 0x4;
        constexpr   int MR_EVNT_E1_OFFSET = 2;
        constexpr   int MR_EVNT_E1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E0_WE = 0x2;
        constexpr   int MR_EVNT_E0_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_E0 = 0x1;
        constexpr   int MR_EVNT_E0_OFFSET = 0;
        constexpr   int MR_EVNT_E0_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::MR_EVNT_P
        constexpr  XDB::REG_ADDR_TYPE MR_EVNT_P = 0x11c;
        constexpr   XDB::REG_MASK_TYPE MR_EVNT_P_ADR = 0x3;
        constexpr   int MR_EVNT_P_ADR_OFFSET = 0;
        constexpr   int MR_EVNT_P_ADR_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::MR_GEN
        constexpr  XDB::REG_ADDR_TYPE MR_GEN = 0x120;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E7_WE = 0x80000000;
        constexpr   int MR_GEN_E7_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E7 = 0x70000000;
        constexpr   int MR_GEN_E7_OFFSET = 28;
        constexpr   int MR_GEN_E7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E6_WE = 0x8000000;
        constexpr   int MR_GEN_E6_WE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E6 = 0x7000000;
        constexpr   int MR_GEN_E6_OFFSET = 24;
        constexpr   int MR_GEN_E6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E5_WE = 0x800000;
        constexpr   int MR_GEN_E5_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E5 = 0x700000;
        constexpr   int MR_GEN_E5_OFFSET = 20;
        constexpr   int MR_GEN_E5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E4_WE = 0x80000;
        constexpr   int MR_GEN_E4_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E4 = 0x70000;
        constexpr   int MR_GEN_E4_OFFSET = 16;
        constexpr   int MR_GEN_E4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E3_WE = 0x8000;
        constexpr   int MR_GEN_E3_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E3 = 0x7000;
        constexpr   int MR_GEN_E3_OFFSET = 12;
        constexpr   int MR_GEN_E3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E2_WE = 0x800;
        constexpr   int MR_GEN_E2_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E2 = 0x700;
        constexpr   int MR_GEN_E2_OFFSET = 8;
        constexpr   int MR_GEN_E2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E1_WE = 0x80;
        constexpr   int MR_GEN_E1_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E1 = 0x70;
        constexpr   int MR_GEN_E1_OFFSET = 4;
        constexpr   int MR_GEN_E1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E0_WE = 0x8;
        constexpr   int MR_GEN_E0_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_E0 = 0x7;
        constexpr   int MR_GEN_E0_OFFSET = 0;
        constexpr   int MR_GEN_E0_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::MR_GEN_P
        constexpr  XDB::REG_ADDR_TYPE MR_GEN_P = 0x128;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_P_GENEV_WE = 0x8000;
        constexpr   int MR_GEN_P_GENEV_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_P_GEN = 0x4000;
        constexpr   int MR_GEN_P_GEN_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_P_EV = 0x3f00;
        constexpr   int MR_GEN_P_EV_OFFSET = 8;
        constexpr   int MR_GEN_P_EV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_P_XFR = 0x10;
        constexpr   int MR_GEN_P_XFR_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_P_ADR_WE = 0x8;
        constexpr   int MR_GEN_P_ADR_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE MR_GEN_P_ADR = 0x7;
        constexpr   int MR_GEN_P_ADR_OFFSET = 0;
        constexpr   int MR_GEN_P_ADR_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::EVLOG
        constexpr  XDB::REG_ADDR_TYPE EVLOG = 0x12c;
        constexpr   XDB::REG_MASK_TYPE EVLOG_DAT = 0xffffffff;
        constexpr   int EVLOG_DAT_OFFSET = 0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::EVLOG_FTR
        constexpr  XDB::REG_ADDR_TYPE EVLOG_FTR = 0x130;
        constexpr   XDB::REG_MASK_TYPE EVLOG_FTR_DAT = 0xffffffff;
        constexpr   int EVLOG_FTR_DAT_OFFSET = 0;
        constexpr   int EVLOG_FTR_DAT_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::EVLOG_CSR
        constexpr  XDB::REG_ADDR_TYPE EVLOG_CSR = 0x134;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_OVF = 0x80000000;
        constexpr   int EVLOG_CSR_OVF_OFFSET = 31;
        constexpr   int EVLOG_CSR_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_UNF = 0x40000000;
        constexpr   int EVLOG_CSR_UNF_OFFSET = 30;
        constexpr   int EVLOG_CSR_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_OPCLEN_WE = 0x10000;
        constexpr   int EVLOG_CSR_OPCLEN_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_OPCLEN = 0xff00;
        constexpr   int EVLOG_CSR_OPCLEN_OFFSET = 8;
        constexpr   int EVLOG_CSR_OPCLEN_RESET = 0xcf;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_OFTR_WE = 0x80;
        constexpr   int EVLOG_CSR_OFTR_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_OFTR = 0x60;
        constexpr   int EVLOG_CSR_OFTR_OFFSET = 5;
        constexpr   int EVLOG_CSR_OFTR_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_CLR = 0x10;
        constexpr   int EVLOG_CSR_CLR_OFFSET = 4;
        constexpr   int EVLOG_CSR_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_ADR_WE = 0x8;
        constexpr   int EVLOG_CSR_ADR_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EVLOG_CSR_ADR = 0x7;
        constexpr   int EVLOG_CSR_ADR_OFFSET = 0;
        constexpr   int EVLOG_CSR_ADR_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::DONE_CSR
        constexpr  XDB::REG_ADDR_TYPE DONE_CSR = 0x140;
        constexpr   XDB::REG_MASK_TYPE DONE_CSR_POLL_WE = 0x80000;
        constexpr   int DONE_CSR_POLL_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE DONE_CSR_POLL = 0x40000;
        constexpr   int DONE_CSR_POLL_OFFSET = 18;
        constexpr   int DONE_CSR_POLL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DONE_CSR_POLL1 = 0x20000;
        constexpr   int DONE_CSR_POLL1_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DONE_CSR_CLR = 0x10000;
        constexpr   int DONE_CSR_CLR_OFFSET = 16;
        constexpr   int DONE_CSR_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DONE_CSR_CLR1 = 0x8000;
        constexpr   int DONE_CSR_CLR1_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DONE_CSR_ADR_WE = 0x100;
        constexpr   int DONE_CSR_ADR_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DONE_CSR_ADR = 0xff;
        constexpr   int DONE_CSR_ADR_OFFSET = 0;
        constexpr   int DONE_CSR_ADR_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::DONE_MSK
        constexpr  XDB::REG_ADDR_TYPE DONE_MSK = 0x13c;
        constexpr   XDB::REG_MASK_TYPE DONE_MSK_TYPE = 0x80000000;
        constexpr   int DONE_MSK_TYPE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DONE_MSK_EN = 0x3fffff;
        constexpr   int DONE_MSK_EN_OFFSET = 0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::DONE_OPC
        constexpr  XDB::REG_ADDR_TYPE DONE_OPC = 0x138;
        constexpr   XDB::REG_MASK_TYPE DONE_OPC_OPC_WE = 0x20000;
        constexpr   int DONE_OPC_OPC_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DONE_OPC_ACL = 0x10000;
        constexpr   int DONE_OPC_ACL_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DONE_OPC_OPC = 0xf000;
        constexpr   int DONE_OPC_OPC_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DONE_OPC_ID_WE = 0x100;
        constexpr   int DONE_OPC_ID_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DONE_OPC_ID = 0xff;
        constexpr   int DONE_OPC_ID_OFFSET = 0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::COIN_CSR
        constexpr  XDB::REG_ADDR_TYPE COIN_CSR = 0x144;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_SCTR_CLR = 0x80000000;
        constexpr   int COIN_CSR_SCTR_CLR_OFFSET = 31;
        constexpr   int COIN_CSR_SCTR_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_MPHASE_WE = 0x10000000;
        constexpr   int COIN_CSR_MPHASE_WE_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_MPHASE = 0xf000000;
        constexpr   int COIN_CSR_MPHASE_OFFSET = 24;
        constexpr   int COIN_CSR_MPHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_PHASE = 0xf00000;
        constexpr   int COIN_CSR_PHASE_OFFSET = 20;
        constexpr   int COIN_CSR_PHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_SRC_WE = 0x80;
        constexpr   int COIN_CSR_SRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_SRC = 0x40;
        constexpr   int COIN_CSR_SRC_OFFSET = 6;
        constexpr   int COIN_CSR_SRC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_WAIT_WE = 0x20;
        constexpr   int COIN_CSR_WAIT_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_WAIT = 0x10;
        constexpr   int COIN_CSR_WAIT_OFFSET = 4;
        constexpr   int COIN_CSR_WAIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_R = 0x4;
        constexpr   int COIN_CSR_R_OFFSET = 2;
        constexpr   int COIN_CSR_R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_EN_WE = 0x2;
        constexpr   int COIN_CSR_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE COIN_CSR_EN = 0x1;
        constexpr   int COIN_CSR_EN_OFFSET = 0;
        constexpr   int COIN_CSR_EN_RESET = 0x1;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::COIN_TDU
        constexpr  XDB::REG_ADDR_TYPE COIN_TDU = 0x14c;
        constexpr   XDB::REG_MASK_TYPE COIN_TDU_DAT = 0xfff;
        constexpr   int COIN_TDU_DAT_OFFSET = 0;
        constexpr   int COIN_TDU_DAT_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::COIN_TDL
        constexpr  XDB::REG_ADDR_TYPE COIN_TDL = 0x148;
        constexpr   XDB::REG_MASK_TYPE COIN_TDL_DAT = 0xffffffff;
        constexpr   int COIN_TDL_DAT_OFFSET = 0;
        constexpr   int COIN_TDL_DAT_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::MSYNC_DLY
        constexpr  XDB::REG_ADDR_TYPE MSYNC_DLY = 0x15c;
        constexpr   XDB::REG_MASK_TYPE MSYNC_DLY_DAT = 0xff;
        constexpr   int MSYNC_DLY_DAT_OFFSET = 0;
        constexpr   int MSYNC_DLY_DAT_RESET = 0x5;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::MSYNC_CSR
        constexpr  XDB::REG_ADDR_TYPE MSYNC_CSR = 0x150;
        constexpr   XDB::REG_MASK_TYPE MSYNC_CSR_SLERR = 0x200;
        constexpr   int MSYNC_CSR_SLERR_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE MSYNC_CSR_PEND = 0x100;
        constexpr   int MSYNC_CSR_PEND_OFFSET = 8;
        constexpr   int MSYNC_CSR_PEND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSYNC_CSR_OPSEL_WE = 0x8;
        constexpr   int MSYNC_CSR_OPSEL_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE MSYNC_CSR_OPSEL = 0x4;
        constexpr   int MSYNC_CSR_OPSEL_OFFSET = 2;
        constexpr   int MSYNC_CSR_OPSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSYNC_CSR_GEN_WE = 0x2;
        constexpr   int MSYNC_CSR_GEN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE MSYNC_CSR_GEN = 0x1;
        constexpr   int MSYNC_CSR_GEN_OFFSET = 0;
        constexpr   int MSYNC_CSR_GEN_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::MSYNC_OP
        constexpr  XDB::REG_ADDR_TYPE MSYNC_OP = 0x158;
        constexpr   XDB::REG_MASK_TYPE MSYNC_OP_LAST = 0xfff0000;
        constexpr   int MSYNC_OP_LAST_OFFSET = 16;
        constexpr   int MSYNC_OP_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSYNC_OP_DAT_WE = 0x1000;
        constexpr   int MSYNC_OP_DAT_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE MSYNC_OP_DAT = 0xfff;
        constexpr   int MSYNC_OP_DAT_OFFSET = 0;
        constexpr   int MSYNC_OP_DAT_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::ERTC
        constexpr  XDB::REG_ADDR_TYPE ERTC = 0x160;
        constexpr   XDB::REG_MASK_TYPE ERTC_DAT = 0x3ffffff;
        constexpr   int ERTC_DAT_OFFSET = 0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::EVLATCH0
        constexpr  XDB::REG_ADDR_TYPE EVLATCH0 = 0x168;
        constexpr   XDB::REG_MASK_TYPE EVLATCH0_DAT = 0xffffffff;
        constexpr   int EVLATCH0_DAT_OFFSET = 0;
        constexpr   int EVLATCH0_DAT_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::EVLATCH1
        constexpr  XDB::REG_ADDR_TYPE EVLATCH1 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE EVLATCH1_DAT = 0xffffffff;
        constexpr   int EVLATCH1_DAT_OFFSET = 0;
        constexpr   int EVLATCH1_DAT_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::FRAME_CSR
        constexpr  XDB::REG_ADDR_TYPE FRAME_CSR = 0x178;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_HO_WE = 0x8000000;
        constexpr   int FRAME_CSR_HO_WE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_HO = 0x7f00000;
        constexpr   int FRAME_CSR_HO_OFFSET = 20;
        constexpr   int FRAME_CSR_HO_RESET = 0x18;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_POLL_WE = 0x80000;
        constexpr   int FRAME_CSR_POLL_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_POLL = 0x40000;
        constexpr   int FRAME_CSR_POLL_OFFSET = 18;
        constexpr   int FRAME_CSR_POLL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_POLL1 = 0x20000;
        constexpr   int FRAME_CSR_POLL1_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_CLR = 0x10000;
        constexpr   int FRAME_CSR_CLR_OFFSET = 16;
        constexpr   int FRAME_CSR_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_CLR1 = 0x8000;
        constexpr   int FRAME_CSR_CLR1_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_ADR_WE = 0x100;
        constexpr   int FRAME_CSR_ADR_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FRAME_CSR_ADR = 0x3f;
        constexpr   int FRAME_CSR_ADR_OFFSET = 0;
        constexpr   int FRAME_CSR_ADR_RESET = 0x0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::FRAME_MSK
        constexpr  XDB::REG_ADDR_TYPE FRAME_MSK = 0x174;
        constexpr   XDB::REG_MASK_TYPE FRAME_MSK_TYPE = 0x80000000;
        constexpr   int FRAME_MSK_TYPE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE FRAME_MSK_EN = 0x3fffff;
        constexpr   int FRAME_MSK_EN_OFFSET = 0;
        // Definitions for EVSW_Page1_EVSW_P1_rev0::FRAME_OPC
        constexpr  XDB::REG_ADDR_TYPE FRAME_OPC = 0x170;
        constexpr   XDB::REG_MASK_TYPE FRAME_OPC_OPC_WE = 0x4;
        constexpr   int FRAME_OPC_OPC_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE FRAME_OPC_ACL = 0x2;
        constexpr   int FRAME_OPC_ACL_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE FRAME_OPC_OPC = 0x1;
        constexpr   int FRAME_OPC_OPC_OFFSET = 0;
        constexpr   int FRAME_OPC_OPC_RESET = 0x0;
      // End Module EVSW_Page1
      // Begin Module EVS_Page2
        // Definitions for EVS_Page2_EVS_P2_rev0::SLT_EVNT
        constexpr  XDB::REG_ADDR_TYPE SLT_EVNT = 0x200;
        XDB__REG_STRING_TYPE  SLT_EVNT_RESOURCES = "0-20";
        constexpr   XDB::REG_MASK_TYPE SLT_EVNT_EN = 0x100;
        constexpr   int SLT_EVNT_EN_OFFSET = 8;
        constexpr   int SLT_EVNT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLT_EVNT_SEL = 0x3f;
        constexpr   int SLT_EVNT_SEL_OFFSET = 0;
        constexpr   int SLT_EVNT_SEL_RESET = 0x0;
        // Definitions for EVS_Page2_EVS_P2_rev0::SLT_EVNT_P
        constexpr  XDB::REG_ADDR_TYPE SLT_EVNT_P = 0x204;
        constexpr   XDB::REG_MASK_TYPE SLT_EVNT_P_ADR_WE = 0x100;
        constexpr   int SLT_EVNT_P_ADR_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SLT_EVNT_P_ADR = 0x7;
        constexpr   int SLT_EVNT_P_ADR_OFFSET = 0;
        constexpr   int SLT_EVNT_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page2_EVS_P2_rev0::F0_MASK0
        constexpr  XDB::REG_ADDR_TYPE F0_MASK0 = 0x208;
        XDB__REG_STRING_TYPE  F0_MASK0_RESOURCES = "0-19";
        constexpr   XDB::REG_MASK_TYPE F0_MASK0_DAT = 0xfffff;
        constexpr   int F0_MASK0_DAT_OFFSET = 0;
        constexpr   int F0_MASK0_DAT_RESET = 0x0;
        // Definitions for EVS_Page2_EVS_P2_rev0::F0_MASK1
        constexpr  XDB::REG_ADDR_TYPE F0_MASK1 = 0x20c;
        XDB__REG_STRING_TYPE  F0_MASK1_RESOURCES = "0-19";
        constexpr   XDB::REG_MASK_TYPE F0_MASK1_DAT = 0xfffff;
        constexpr   int F0_MASK1_DAT_OFFSET = 0;
        constexpr   int F0_MASK1_DAT_RESET = 0x0;
        // Definitions for EVS_Page2_EVS_P2_rev0::F1_MASK0
        constexpr  XDB::REG_ADDR_TYPE F1_MASK0 = 0x210;
        XDB__REG_STRING_TYPE  F1_MASK0_RESOURCES = "0-19";
        constexpr   XDB::REG_MASK_TYPE F1_MASK0_DAT = 0xfffff;
        constexpr   int F1_MASK0_DAT_OFFSET = 0;
        constexpr   int F1_MASK0_DAT_RESET = 0x0;
        // Definitions for EVS_Page2_EVS_P2_rev0::F1_MASK1
        constexpr  XDB::REG_ADDR_TYPE F1_MASK1 = 0x214;
        XDB__REG_STRING_TYPE  F1_MASK1_RESOURCES = "0-19";
        constexpr   XDB::REG_MASK_TYPE F1_MASK1_DAT = 0xfffff;
        constexpr   int F1_MASK1_DAT_OFFSET = 0;
        constexpr   int F1_MASK1_DAT_RESET = 0x0;
      // End Module EVS_Page2
      // Begin Module EVS_Page3
        // Definitions for EVS_Page3_EVS_P3_rev0::FLOG
        constexpr  XDB::REG_ADDR_TYPE FLOG = 0x300;
        constexpr   XDB::REG_MASK_TYPE FLOG_DAT = 0xffffffff;
        constexpr   int FLOG_DAT_OFFSET = 0;
        // Definitions for EVS_Page3_EVS_P3_rev0::FLOG_P
        constexpr  XDB::REG_ADDR_TYPE FLOG_P = 0x304;
        constexpr   XDB::REG_MASK_TYPE FLOG_P_WADR_WE = 0x80000000;
        constexpr   int FLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE FLOG_P_WADR = 0x7ff0000;
        constexpr   int FLOG_P_WADR_OFFSET = 16;
        constexpr   int FLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLOG_P_ADR_WE = 0x8000;
        constexpr   int FLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE FLOG_P_ADR = 0x7ff;
        constexpr   int FLOG_P_ADR_OFFSET = 0;
        constexpr   int FLOG_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::FLOGFTR
        constexpr  XDB::REG_ADDR_TYPE FLOGFTR = 0x308;
        constexpr   XDB::REG_MASK_TYPE FLOGFTR_DAT = 0xffffffff;
        constexpr   int FLOGFTR_DAT_OFFSET = 0;
        constexpr   int FLOGFTR_DAT_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::FLOGFTR_P
        constexpr  XDB::REG_ADDR_TYPE FLOGFTR_P = 0x30c;
        constexpr   XDB::REG_MASK_TYPE FLOGFTR_P_ADR = 0x1;
        constexpr   int FLOGFTR_P_ADR_OFFSET = 0;
        constexpr   int FLOGFTR_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::SLOG
        constexpr  XDB::REG_ADDR_TYPE SLOG = 0x310;
        constexpr   XDB::REG_MASK_TYPE SLOG_DAT = 0xffffffff;
        constexpr   int SLOG_DAT_OFFSET = 0;
        // Definitions for EVS_Page3_EVS_P3_rev0::SLOG_P
        constexpr  XDB::REG_ADDR_TYPE SLOG_P = 0x314;
        constexpr   XDB::REG_MASK_TYPE SLOG_P_WADR_WE = 0x80000000;
        constexpr   int SLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE SLOG_P_WADR = 0x7ff0000;
        constexpr   int SLOG_P_WADR_OFFSET = 16;
        constexpr   int SLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLOG_P_ADR_WE = 0x8000;
        constexpr   int SLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE SLOG_P_ADR = 0x7ff;
        constexpr   int SLOG_P_ADR_OFFSET = 0;
        constexpr   int SLOG_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::SLOGFTR
        constexpr  XDB::REG_ADDR_TYPE SLOGFTR = 0x318;
        constexpr   XDB::REG_MASK_TYPE SLOGFTR_DAT = 0xffffffff;
        constexpr   int SLOGFTR_DAT_OFFSET = 0;
        constexpr   int SLOGFTR_DAT_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::SLOGFTR_P
        constexpr  XDB::REG_ADDR_TYPE SLOGFTR_P = 0x31c;
        constexpr   XDB::REG_MASK_TYPE SLOGFTR_P_ADR = 0x3;
        constexpr   int SLOGFTR_P_ADR_OFFSET = 0;
        constexpr   int SLOGFTR_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::MLOG
        constexpr  XDB::REG_ADDR_TYPE MLOG = 0x320;
        constexpr   XDB::REG_MASK_TYPE MLOG_DAT = 0xffffffff;
        constexpr   int MLOG_DAT_OFFSET = 0;
        // Definitions for EVS_Page3_EVS_P3_rev0::MLOG_P
        constexpr  XDB::REG_ADDR_TYPE MLOG_P = 0x324;
        constexpr   XDB::REG_MASK_TYPE MLOG_P_WADR_WE = 0x80000000;
        constexpr   int MLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE MLOG_P_WADR = 0x7ff0000;
        constexpr   int MLOG_P_WADR_OFFSET = 16;
        constexpr   int MLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MLOG_P_ADR_WE = 0x8000;
        constexpr   int MLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE MLOG_P_ADR = 0x7ff;
        constexpr   int MLOG_P_ADR_OFFSET = 0;
        constexpr   int MLOG_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::DONE_FLAG
        constexpr  XDB::REG_ADDR_TYPE DONE_FLAG = 0x330;
        constexpr   XDB::REG_MASK_TYPE DONE_FLAG_DAT = 0x3fffff;
        constexpr   int DONE_FLAG_DAT_OFFSET = 0;
        // Definitions for EVS_Page3_EVS_P3_rev0::DONE_FLAG_P
        constexpr  XDB::REG_ADDR_TYPE DONE_FLAG_P = 0x334;
        constexpr   XDB::REG_MASK_TYPE DONE_FLAG_P_ADR = 0xff;
        constexpr   int DONE_FLAG_P_ADR_OFFSET = 0;
        constexpr   int DONE_FLAG_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::MLOGFTR
        constexpr  XDB::REG_ADDR_TYPE MLOGFTR = 0x328;
        constexpr   XDB::REG_MASK_TYPE MLOGFTR_DAT = 0xffffffff;
        constexpr   int MLOGFTR_DAT_OFFSET = 0;
        constexpr   int MLOGFTR_DAT_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::MLOGFTR_P
        constexpr  XDB::REG_ADDR_TYPE MLOGFTR_P = 0x32c;
        constexpr   XDB::REG_MASK_TYPE MLOGFTR_P_ADR = 0x3;
        constexpr   int MLOGFTR_P_ADR_OFFSET = 0;
        constexpr   int MLOGFTR_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_CSR
        constexpr  XDB::REG_ADDR_TYPE LTRG_CSR = 0x338;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRIGGERED = 0x80000000;
        constexpr   int LTRG_CSR_TRIGGERED_OFFSET = 31;
        constexpr   int LTRG_CSR_TRIGGERED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRIGA = 0x40000000;
        constexpr   int LTRG_CSR_TRIGA_OFFSET = 30;
        constexpr   int LTRG_CSR_TRIGA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRIGMC = 0x20000000;
        constexpr   int LTRG_CSR_TRIGMC_OFFSET = 29;
        constexpr   int LTRG_CSR_TRIGMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRIGM = 0x10000000;
        constexpr   int LTRG_CSR_TRIGM_OFFSET = 28;
        constexpr   int LTRG_CSR_TRIGM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRIGC = 0x8000000;
        constexpr   int LTRG_CSR_TRIGC_OFFSET = 27;
        constexpr   int LTRG_CSR_TRIGC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRIGE = 0x4000000;
        constexpr   int LTRG_CSR_TRIGE_OFFSET = 26;
        constexpr   int LTRG_CSR_TRIGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRIGF = 0x2000000;
        constexpr   int LTRG_CSR_TRIGF_OFFSET = 25;
        constexpr   int LTRG_CSR_TRIGF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRG_TYP_WE = 0x800000;
        constexpr   int LTRG_CSR_TRG_TYP_WE_OFFSET = 23;
        constexpr   int LTRG_CSR_TRG_TYP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRG_AEN = 0x400000;
        constexpr   int LTRG_CSR_TRG_AEN_OFFSET = 22;
        constexpr   int LTRG_CSR_TRG_AEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRG_MCEN = 0x200000;
        constexpr   int LTRG_CSR_TRG_MCEN_OFFSET = 21;
        constexpr   int LTRG_CSR_TRG_MCEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRG_MEN = 0x100000;
        constexpr   int LTRG_CSR_TRG_MEN_OFFSET = 20;
        constexpr   int LTRG_CSR_TRG_MEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRG_CEN = 0x80000;
        constexpr   int LTRG_CSR_TRG_CEN_OFFSET = 19;
        constexpr   int LTRG_CSR_TRG_CEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRG_EEN = 0x40000;
        constexpr   int LTRG_CSR_TRG_EEN_OFFSET = 18;
        constexpr   int LTRG_CSR_TRG_EEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_TRG_FEN = 0x20000;
        constexpr   int LTRG_CSR_TRG_FEN_OFFSET = 17;
        constexpr   int LTRG_CSR_TRG_FEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_CAP_SIZE_WE = 0x10000;
        constexpr   int LTRG_CSR_CAP_SIZE_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_CAP_SIZE = 0x1ff0;
        constexpr   int LTRG_CSR_CAP_SIZE_OFFSET = 4;
        constexpr   int LTRG_CSR_CAP_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_LOG_EN_WE = 0x2;
        constexpr   int LTRG_CSR_LOG_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE LTRG_CSR_LOG_EN = 0x1;
        constexpr   int LTRG_CSR_LOG_EN_OFFSET = 0;
        constexpr   int LTRG_CSR_LOG_EN_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_HO
        constexpr  XDB::REG_ADDR_TYPE LTRG_HO = 0x33c;
        constexpr   XDB::REG_MASK_TYPE LTRG_HO_TRG_COUNT = 0xffff0000;
        constexpr   int LTRG_HO_TRG_COUNT_OFFSET = 16;
        constexpr   int LTRG_HO_TRG_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_HO_TRG_HOLD_OFF = 0xffff;
        constexpr   int LTRG_HO_TRG_HOLD_OFF_OFFSET = 0;
        constexpr   int LTRG_HO_TRG_HOLD_OFF_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_FMSK
        constexpr  XDB::REG_ADDR_TYPE LTRG_FMSK = 0x340;
        constexpr   XDB::REG_MASK_TYPE LTRG_FMSK_EN = 0x1f00;
        constexpr   int LTRG_FMSK_EN_OFFSET = 8;
        constexpr   int LTRG_FMSK_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_FMSK_MSK = 0x3;
        constexpr   int LTRG_FMSK_MSK_OFFSET = 0;
        constexpr   int LTRG_FMSK_MSK_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_EMSK
        constexpr  XDB::REG_ADDR_TYPE LTRG_EMSK = 0x344;
        constexpr   XDB::REG_MASK_TYPE LTRG_EMSK_MSK = 0xff;
        constexpr   int LTRG_EMSK_MSK_OFFSET = 0;
        constexpr   int LTRG_EMSK_MSK_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_CMSK
        constexpr  XDB::REG_ADDR_TYPE LTRG_CMSK = 0x348;
        constexpr   XDB::REG_MASK_TYPE LTRG_CMSK_MSK = 0xfff0000;
        constexpr   int LTRG_CMSK_MSK_OFFSET = 16;
        constexpr   int LTRG_CMSK_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_CMSK_VAL = 0xfff;
        constexpr   int LTRG_CMSK_VAL_OFFSET = 0;
        constexpr   int LTRG_CMSK_VAL_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_MMSK
        constexpr  XDB::REG_ADDR_TYPE LTRG_MMSK = 0x350;
        constexpr   XDB::REG_MASK_TYPE LTRG_MMSK_MSK = 0xffff0000;
        constexpr   int LTRG_MMSK_MSK_OFFSET = 16;
        constexpr   int LTRG_MMSK_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_MMSK_VAL = 0xffff;
        constexpr   int LTRG_MMSK_VAL_OFFSET = 0;
        constexpr   int LTRG_MMSK_VAL_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_MMSK_P
        constexpr  XDB::REG_ADDR_TYPE LTRG_MMSK_P = 0x354;
        constexpr   XDB::REG_MASK_TYPE LTRG_MMSK_P_ADR = 0x3;
        constexpr   int LTRG_MMSK_P_ADR_OFFSET = 0;
        constexpr   int LTRG_MMSK_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_MCMSK
        constexpr  XDB::REG_ADDR_TYPE LTRG_MCMSK = 0x34c;
        constexpr   XDB::REG_MASK_TYPE LTRG_MCMSK_MSK = 0xfff0000;
        constexpr   int LTRG_MCMSK_MSK_OFFSET = 16;
        constexpr   int LTRG_MCMSK_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LTRG_MCMSK_VAL = 0xfff;
        constexpr   int LTRG_MCMSK_VAL_OFFSET = 0;
        constexpr   int LTRG_MCMSK_VAL_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::LTRG_SMSK
        constexpr  XDB::REG_ADDR_TYPE LTRG_SMSK = 0x358;
        constexpr   XDB::REG_MASK_TYPE LTRG_SMSK_MSK = 0xffffffff;
        constexpr   int LTRG_SMSK_MSK_OFFSET = 0;
        constexpr   int LTRG_SMSK_MSK_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::COIN_DBG
        constexpr  XDB::REG_ADDR_TYPE COIN_DBG = 0x35c;
        constexpr   XDB::REG_MASK_TYPE COIN_DBG_SCTR = 0xffff0000;
        constexpr   int COIN_DBG_SCTR_OFFSET = 16;
        constexpr   int COIN_DBG_SCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE COIN_DBG_JCTR = 0xffff;
        constexpr   int COIN_DBG_JCTR_OFFSET = 0;
        constexpr   int COIN_DBG_JCTR_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::STEST_CSR
        constexpr  XDB::REG_ADDR_TYPE STEST_CSR = 0x360;
        constexpr   XDB::REG_MASK_TYPE STEST_CSR_FRC_ERR_WE = 0x8;
        constexpr   int STEST_CSR_FRC_ERR_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE STEST_CSR_FRC_ERR = 0x4;
        constexpr   int STEST_CSR_FRC_ERR_OFFSET = 2;
        constexpr   int STEST_CSR_FRC_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STEST_CSR_START_WE = 0x2;
        constexpr   int STEST_CSR_START_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE STEST_CSR_START = 0x1;
        constexpr   int STEST_CSR_START_OFFSET = 0;
        constexpr   int STEST_CSR_START_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::STPRBS
        constexpr  XDB::REG_ADDR_TYPE STPRBS = 0x364;
        constexpr   XDB::REG_MASK_TYPE STPRBS_PAT = 0x3ffff;
        constexpr   int STPRBS_PAT_OFFSET = 0;
        constexpr   int STPRBS_PAT_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::STFRCERR
        constexpr  XDB::REG_ADDR_TYPE STFRCERR = 0x368;
        constexpr   XDB::REG_MASK_TYPE STFRCERR_DAT = 0x3ffff;
        constexpr   int STFRCERR_DAT_OFFSET = 0;
        constexpr   int STFRCERR_DAT_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::STFRCXOR
        constexpr  XDB::REG_ADDR_TYPE STFRCXOR = 0x370;
        constexpr   XDB::REG_MASK_TYPE STFRCXOR_DAT = 0x3ffff;
        constexpr   int STFRCXOR_DAT_OFFSET = 0;
        constexpr   int STFRCXOR_DAT_RESET = 0x0;
        // Definitions for EVS_Page3_EVS_P3_rev0::FRAME_FLAG
        constexpr  XDB::REG_ADDR_TYPE FRAME_FLAG = 0x378;
        constexpr   XDB::REG_MASK_TYPE FRAME_FLAG_DAT = 0x3fffff;
        constexpr   int FRAME_FLAG_DAT_OFFSET = 0;
        // Definitions for EVS_Page3_EVS_P3_rev0::FRAME_FLAG_P
        constexpr  XDB::REG_ADDR_TYPE FRAME_FLAG_P = 0x37c;
        constexpr   XDB::REG_MASK_TYPE FRAME_FLAG_P_ADR = 0xff;
        constexpr   int FRAME_FLAG_P_ADR_OFFSET = 0;
        constexpr   int FRAME_FLAG_P_ADR_RESET = 0x0;
      // End Module EVS_Page3
      // Begin Module EVS_Page4
        // Definitions for EVS_Page4_EVS_P4_rev0::IMA_CSR0
        constexpr  XDB::REG_ADDR_TYPE IMA_CSR0 = 0x400;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_TXSYNC = 0x2000000;
        constexpr   int IMA_CSR0_TXSYNC_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_DLY_MATCH_WE = 0x1000000;
        constexpr   int IMA_CSR0_DLY_MATCH_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_DLY_MATCH = 0xfc0000;
        constexpr   int IMA_CSR0_DLY_MATCH_OFFSET = 18;
        constexpr   int IMA_CSR0_DLY_MATCH_RESET = 0xa;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_GTP_RST = 0x200;
        constexpr   int IMA_CSR0_GTP_RST_OFFSET = 9;
        constexpr   int IMA_CSR0_GTP_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_PLL_LCK = 0x100;
        constexpr   int IMA_CSR0_PLL_LCK_OFFSET = 8;
        constexpr   int IMA_CSR0_PLL_LCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_PHYUP_WE = 0x40;
        constexpr   int IMA_CSR0_PHYUP_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_PHYUP = 0x20;
        constexpr   int IMA_CSR0_PHYUP_OFFSET = 5;
        constexpr   int IMA_CSR0_PHYUP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_ENSTAT_WE = 0x4;
        constexpr   int IMA_CSR0_ENSTAT_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_ENSTAT = 0x2;
        constexpr   int IMA_CSR0_ENSTAT_OFFSET = 1;
        constexpr   int IMA_CSR0_ENSTAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR0_LNKERR = 0x1;
        constexpr   int IMA_CSR0_LNKERR_OFFSET = 0;
        constexpr   int IMA_CSR0_LNKERR_RESET = 0x0;
        // Definitions for EVS_Page4_EVS_P4_rev0::IMA_CSR1
        constexpr  XDB::REG_ADDR_TYPE IMA_CSR1 = 0x404;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_LPBK_WE = 0x40000000;
        constexpr   int IMA_CSR1_LPBK_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_LPBK = 0x20000000;
        constexpr   int IMA_CSR1_LPBK_OFFSET = 29;
        constexpr   int IMA_CSR1_LPBK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_FFR_RDLY_WE = 0x10000000;
        constexpr   int IMA_CSR1_FFR_RDLY_WE_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_FFR_RDLY = 0xf000000;
        constexpr   int IMA_CSR1_FFR_RDLY_OFFSET = 24;
        constexpr   int IMA_CSR1_FFR_RDLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_FFR_MDLY_WE = 0x800000;
        constexpr   int IMA_CSR1_FFR_MDLY_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_FFR_MDLY = 0x7c0000;
        constexpr   int IMA_CSR1_FFR_MDLY_OFFSET = 18;
        constexpr   int IMA_CSR1_FFR_MDLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_FFRST_WE = 0x10000;
        constexpr   int IMA_CSR1_FFRST_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_FFRST = 0x8000;
        constexpr   int IMA_CSR1_FFRST_OFFSET = 15;
        constexpr   int IMA_CSR1_FFRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_TXSM = 0x7800;
        constexpr   int IMA_CSR1_TXSM_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_RXSM = 0x780;
        constexpr   int IMA_CSR1_RXSM_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_RXD_ERR = 0x40;
        constexpr   int IMA_CSR1_RXD_ERR_OFFSET = 6;
        constexpr   int IMA_CSR1_RXD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_TX_OVF_ERR = 0x20;
        constexpr   int IMA_CSR1_TX_OVF_ERR_OFFSET = 5;
        constexpr   int IMA_CSR1_TX_OVF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_RX_OVF_ERR = 0x10;
        constexpr   int IMA_CSR1_RX_OVF_ERR_OFFSET = 4;
        constexpr   int IMA_CSR1_RX_OVF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_RX_UDF_ERR = 0x8;
        constexpr   int IMA_CSR1_RX_UDF_ERR_OFFSET = 3;
        constexpr   int IMA_CSR1_RX_UDF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IMA_CSR1_RX_PTY_ERR = 0x7;
        constexpr   int IMA_CSR1_RX_PTY_ERR_OFFSET = 0;
        constexpr   int IMA_CSR1_RX_PTY_ERR_RESET = 0x0;
        // Definitions for EVS_Page4_EVS_P4_rev0::ITX_PHY0
        constexpr  XDB::REG_ADDR_TYPE ITX_PHY0 = 0x408;
        XDB__REG_STRING_TYPE  ITX_PHY0_RESOURCES = "0-1";
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_TXRST = 0x40000;
        constexpr   int ITX_PHY0_TXRST_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_LPBK_WE = 0x20000;
        constexpr   int ITX_PHY0_LPBK_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_LPBK = 0x1c000;
        constexpr   int ITX_PHY0_LPBK_OFFSET = 14;
        constexpr   int ITX_PHY0_LPBK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_INH_WE = 0x2000;
        constexpr   int ITX_PHY0_INH_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_INH = 0x1000;
        constexpr   int ITX_PHY0_INH_OFFSET = 12;
        constexpr   int ITX_PHY0_INH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_DFC_WE = 0x800;
        constexpr   int ITX_PHY0_DFC_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_DFC = 0x700;
        constexpr   int ITX_PHY0_DFC_OFFSET = 8;
        constexpr   int ITX_PHY0_DFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_PRE_WE = 0x80;
        constexpr   int ITX_PHY0_PRE_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_PRE = 0x70;
        constexpr   int ITX_PHY0_PRE_OFFSET = 4;
        constexpr   int ITX_PHY0_PRE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_PRBS_WE = 0x4;
        constexpr   int ITX_PHY0_PRBS_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY0_PRBS = 0x3;
        constexpr   int ITX_PHY0_PRBS_OFFSET = 0;
        constexpr   int ITX_PHY0_PRBS_RESET = 0x0;
        // Definitions for EVS_Page4_EVS_P4_rev0::ITX_PHY1
        constexpr  XDB::REG_ADDR_TYPE ITX_PHY1 = 0x40c;
        XDB__REG_STRING_TYPE  ITX_PHY1_RESOURCES = "0-1";
        constexpr   XDB::REG_MASK_TYPE ITX_PHY1_FRC_WE = 0x200000;
        constexpr   int ITX_PHY1_FRC_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY1_FRC = 0x100000;
        constexpr   int ITX_PHY1_FRC_OFFSET = 20;
        constexpr   int ITX_PHY1_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY1_DAT_WE = 0x40000;
        constexpr   int ITX_PHY1_DAT_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY1_ISK = 0x30000;
        constexpr   int ITX_PHY1_ISK_OFFSET = 16;
        constexpr   int ITX_PHY1_ISK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITX_PHY1_DAT = 0xffff;
        constexpr   int ITX_PHY1_DAT_OFFSET = 0;
        constexpr   int ITX_PHY1_DAT_RESET = 0x0;
        // Definitions for EVS_Page4_EVS_P4_rev0::IRX_PHY0
        constexpr  XDB::REG_ADDR_TYPE IRX_PHY0 = 0x410;
        XDB__REG_STRING_TYPE  IRX_PHY0_RESOURCES = "0-1";
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_INV_WE = 0x10000000;
        constexpr   int IRX_PHY0_INV_WE_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_INV = 0x8000000;
        constexpr   int IRX_PHY0_INV_OFFSET = 27;
        constexpr   int IRX_PHY0_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CDRST = 0x4000000;
        constexpr   int IRX_PHY0_CDRST_OFFSET = 26;
        constexpr   int IRX_PHY0_CDRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_RST = 0x2000000;
        constexpr   int IRX_PHY0_RST_OFFSET = 25;
        constexpr   int IRX_PHY0_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_LOS = 0x1000000;
        constexpr   int IRX_PHY0_LOS_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CDR_LCK = 0x800000;
        constexpr   int IRX_PHY0_CDR_LCK_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CHNA = 0x400000;
        constexpr   int IRX_PHY0_CHNA_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CHNRA = 0x200000;
        constexpr   int IRX_PHY0_CHNRA_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_PRBS_ERR = 0x100000;
        constexpr   int IRX_PHY0_PRBS_ERR_OFFSET = 20;
        constexpr   int IRX_PHY0_PRBS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_PRBS_WE = 0x80000;
        constexpr   int IRX_PHY0_PRBS_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_PRBS = 0x60000;
        constexpr   int IRX_PHY0_PRBS_OFFSET = 17;
        constexpr   int IRX_PHY0_PRBS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CMD_EN_WE = 0x10000;
        constexpr   int IRX_PHY0_CMD_EN_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CMD_EN = 0xc000;
        constexpr   int IRX_PHY0_CMD_EN_OFFSET = 14;
        constexpr   int IRX_PHY0_CMD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CMA_DET = 0x2000;
        constexpr   int IRX_PHY0_CMA_DET_OFFSET = 13;
        constexpr   int IRX_PHY0_CMA_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_BYTE_RA = 0x1000;
        constexpr   int IRX_PHY0_BYTE_RA_OFFSET = 12;
        constexpr   int IRX_PHY0_BYTE_RA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_BYTE = 0x800;
        constexpr   int IRX_PHY0_BYTE_OFFSET = 11;
        constexpr   int IRX_PHY0_BYTE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CBND_EN_WE = 0x400;
        constexpr   int IRX_PHY0_CBND_EN_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CBND_EN = 0x200;
        constexpr   int IRX_PHY0_CBND_EN_OFFSET = 9;
        constexpr   int IRX_PHY0_CBND_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_CBND = 0x100;
        constexpr   int IRX_PHY0_CBND_OFFSET = 8;
        constexpr   int IRX_PHY0_CBND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_SYM_ERR = 0xc0;
        constexpr   int IRX_PHY0_SYM_ERR_OFFSET = 6;
        constexpr   int IRX_PHY0_SYM_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_DISP_ERR = 0x30;
        constexpr   int IRX_PHY0_DISP_ERR_OFFSET = 4;
        constexpr   int IRX_PHY0_DISP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY0_LNKERR = 0x1;
        constexpr   int IRX_PHY0_LNKERR_OFFSET = 0;
        constexpr   int IRX_PHY0_LNKERR_RESET = 0x0;
        // Definitions for EVS_Page4_EVS_P4_rev0::IRX_PHY1
        constexpr  XDB::REG_ADDR_TYPE IRX_PHY1 = 0x414;
        XDB__REG_STRING_TYPE  IRX_PHY1_RESOURCES = "0-1";
        constexpr   XDB::REG_MASK_TYPE IRX_PHY1_STAT = 0x3800;
        constexpr   int IRX_PHY1_STAT_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY1_BSTAT = 0x700;
        constexpr   int IRX_PHY1_BSTAT_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY1_EQMIX_WE = 0x80;
        constexpr   int IRX_PHY1_EQMIX_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY1_EQMIX = 0x60;
        constexpr   int IRX_PHY1_EQMIX_OFFSET = 5;
        constexpr   int IRX_PHY1_EQMIX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY1_EQPOLE_WE = 0x10;
        constexpr   int IRX_PHY1_EQPOLE_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY1_EQPOLE = 0xf;
        constexpr   int IRX_PHY1_EQPOLE_OFFSET = 0;
        constexpr   int IRX_PHY1_EQPOLE_RESET = 0x8;
        // Definitions for EVS_Page4_EVS_P4_rev0::IRX_PHY2
        constexpr  XDB::REG_ADDR_TYPE IRX_PHY2 = 0x418;
        XDB__REG_STRING_TYPE  IRX_PHY2_RESOURCES = "0-1";
        constexpr   XDB::REG_MASK_TYPE IRX_PHY2_RXBS_WE = 0x200000;
        constexpr   int IRX_PHY2_RXBS_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY2_RXBS = 0x100000;
        constexpr   int IRX_PHY2_RXBS_OFFSET = 20;
        constexpr   int IRX_PHY2_RXBS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY2_CMA = 0xc0000;
        constexpr   int IRX_PHY2_CMA_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY2_ISK = 0x30000;
        constexpr   int IRX_PHY2_ISK_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE IRX_PHY2_DAT = 0xffff;
        constexpr   int IRX_PHY2_DAT_OFFSET = 0;
        // Definitions for EVS_Page4_EVS_P4_rev0::GTP_DRP0
        constexpr  XDB::REG_ADDR_TYPE GTP_DRP0 = 0x41c;
        constexpr   XDB::REG_MASK_TYPE GTP_DRP0_BUSY = 0x80000000;
        constexpr   int GTP_DRP0_BUSY_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE GTP_DRP0_EN = 0x2000000;
        constexpr   int GTP_DRP0_EN_OFFSET = 25;
        constexpr   int GTP_DRP0_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GTP_DRP0_WR = 0x1000000;
        constexpr   int GTP_DRP0_WR_OFFSET = 24;
        constexpr   int GTP_DRP0_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GTP_DRP0_A = 0x7f0000;
        constexpr   int GTP_DRP0_A_OFFSET = 16;
        constexpr   int GTP_DRP0_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GTP_DRP0_WD = 0xffff;
        constexpr   int GTP_DRP0_WD_OFFSET = 0;
        constexpr   int GTP_DRP0_WD_RESET = 0x0;
        // Definitions for EVS_Page4_EVS_P4_rev0::GTP_DRP1
        constexpr  XDB::REG_ADDR_TYPE GTP_DRP1 = 0x420;
        constexpr   XDB::REG_MASK_TYPE GTP_DRP1_BUSY = 0x80000000;
        constexpr   int GTP_DRP1_BUSY_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE GTP_DRP1_RD = 0xffff;
        constexpr   int GTP_DRP1_RD_OFFSET = 0;
        // Definitions for EVS_Page4_EVS_P4_rev0::ITX_BOND
        constexpr  XDB::REG_ADDR_TYPE ITX_BOND = 0x428;
        XDB__REG_STRING_TYPE  ITX_BOND_RESOURCES = "0-1";
        constexpr   XDB::REG_MASK_TYPE ITX_BOND_FRC_WE = 0x1000000;
        constexpr   int ITX_BOND_FRC_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE ITX_BOND_FRC = 0x800000;
        constexpr   int ITX_BOND_FRC_OFFSET = 23;
        constexpr   int ITX_BOND_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITX_BOND_PTR_WE = 0x400000;
        constexpr   int ITX_BOND_PTR_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE ITX_BOND_PTR = 0x300000;
        constexpr   int ITX_BOND_PTR_OFFSET = 20;
        constexpr   int ITX_BOND_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITX_BOND_DAT_WE = 0x40000;
        constexpr   int ITX_BOND_DAT_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE ITX_BOND_ISK = 0x30000;
        constexpr   int ITX_BOND_ISK_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE ITX_BOND_DAT = 0xffff;
        constexpr   int ITX_BOND_DAT_OFFSET = 0;
      // End Module EVS_Page4
      // Begin Module EVS_Page5
        // Definitions for EVS_Page5_EVS_P5_rev0::STX_CSR
        constexpr  XDB::REG_ADDR_TYPE STX_CSR = 0x500;
        XDB__REG_STRING_TYPE  STX_CSR_RESOURCES = "0-20";
        constexpr   XDB::REG_MASK_TYPE STX_CSR_FDAT_WE = 0x40000000;
        constexpr   int STX_CSR_FDAT_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE STX_CSR_FDAT = 0x3f000000;
        constexpr   int STX_CSR_FDAT_OFFSET = 24;
        constexpr   int STX_CSR_FDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STX_CSR_SRCA = 0x30;
        constexpr   int STX_CSR_SRCA_OFFSET = 4;
        constexpr   int STX_CSR_SRCA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STX_CSR_SRC_WE = 0x4;
        constexpr   int STX_CSR_SRC_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE STX_CSR_SRC = 0x3;
        constexpr   int STX_CSR_SRC_OFFSET = 0;
        constexpr   int STX_CSR_SRC_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_CSR
        constexpr  XDB::REG_ADDR_TYPE SRX_CSR = 0x504;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_INH_TDRST_WE = 0x1000000;
        constexpr   int SRX_CSR_INH_TDRST_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_INH_TDRST = 0x800000;
        constexpr   int SRX_CSR_INH_TDRST_OFFSET = 23;
        constexpr   int SRX_CSR_INH_TDRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_INH_PLLRST_WE = 0x400000;
        constexpr   int SRX_CSR_INH_PLLRST_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_INH_PLLRST = 0x200000;
        constexpr   int SRX_CSR_INH_PLLRST_OFFSET = 21;
        constexpr   int SRX_CSR_INH_PLLRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_DRST = 0x100000;
        constexpr   int SRX_CSR_DRST_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_DULCK = 0x80000;
        constexpr   int SRX_CSR_DULCK_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_DLCK = 0x40000;
        constexpr   int SRX_CSR_DLCK_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_RULCK = 0x20000;
        constexpr   int SRX_CSR_RULCK_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_RLCK = 0x10000;
        constexpr   int SRX_CSR_RLCK_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_DLRDY = 0x8000;
        constexpr   int SRX_CSR_DLRDY_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_PHASE_WE = 0x4000;
        constexpr   int SRX_CSR_PHASE_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_PHASE = 0x3000;
        constexpr   int SRX_CSR_PHASE_OFFSET = 12;
        constexpr   int SRX_CSR_PHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_CHKR_WE = 0x800;
        constexpr   int SRX_CSR_CHKR_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_CHKR_SOE = 0x400;
        constexpr   int SRX_CSR_CHKR_SOE_OFFSET = 10;
        constexpr   int SRX_CSR_CHKR_SOE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_CHKR = 0x300;
        constexpr   int SRX_CSR_CHKR_OFFSET = 8;
        constexpr   int SRX_CSR_CHKR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_CHKERR = 0x40;
        constexpr   int SRX_CSR_CHKERR_OFFSET = 6;
        constexpr   int SRX_CSR_CHKERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_APEND = 0x20;
        constexpr   int SRX_CSR_APEND_OFFSET = 5;
        constexpr   int SRX_CSR_APEND_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_ABUSY = 0x10;
        constexpr   int SRX_CSR_ABUSY_OFFSET = 4;
        constexpr   int SRX_CSR_ABUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_ADONE = 0x8;
        constexpr   int SRX_CSR_ADONE_OFFSET = 3;
        constexpr   int SRX_CSR_ADONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_AERR = 0x4;
        constexpr   int SRX_CSR_AERR_OFFSET = 2;
        constexpr   int SRX_CSR_AERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_CSR_LNKERR = 0x1;
        constexpr   int SRX_CSR_LNKERR_OFFSET = 0;
        constexpr   int SRX_CSR_LNKERR_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_MCR
        constexpr  XDB::REG_ADDR_TYPE SRX_MCR = 0x508;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_BITSLIP = 0x80000000;
        constexpr   int SRX_MCR_BITSLIP_OFFSET = 31;
        constexpr   int SRX_MCR_BITSLIP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_INC = 0x40000000;
        constexpr   int SRX_MCR_INC_OFFSET = 30;
        constexpr   int SRX_MCR_INC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_SSMD_WE = 0x20000000;
        constexpr   int SRX_MCR_SSMD_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_SSMD = 0x10000000;
        constexpr   int SRX_MCR_SSMD_OFFSET = 28;
        constexpr   int SRX_MCR_SSMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_STEP = 0x8000000;
        constexpr   int SRX_MCR_STEP_OFFSET = 27;
        constexpr   int SRX_MCR_STEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_SM_WE = 0x4000000;
        constexpr   int SRX_MCR_SM_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_SM = 0x3e00000;
        constexpr   int SRX_MCR_SM_OFFSET = 21;
        constexpr   int SRX_MCR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_SMR = 0x7c0;
        constexpr   int SRX_MCR_SMR_OFFSET = 6;
        constexpr   int SRX_MCR_SMR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_SLT_WE = 0x20;
        constexpr   int SRX_MCR_SLT_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE SRX_MCR_SLT = 0x1f;
        constexpr   int SRX_MCR_SLT_OFFSET = 0;
        constexpr   int SRX_MCR_SLT_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_MSR
        constexpr  XDB::REG_ADDR_TYPE SRX_MSR = 0x50c;
        constexpr   XDB::REG_MASK_TYPE SRX_MSR_SLT = 0xf8000000;
        constexpr   int SRX_MSR_SLT_OFFSET = 27;
        constexpr   int SRX_MSR_SLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MSR_ERR = 0x7000000;
        constexpr   int SRX_MSR_ERR_OFFSET = 24;
        constexpr   int SRX_MSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MSR_EYECTR = 0xfc0000;
        constexpr   int SRX_MSR_EYECTR_OFFSET = 18;
        constexpr   int SRX_MSR_EYECTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MSR_TRCTR = 0x3f000;
        constexpr   int SRX_MSR_TRCTR_OFFSET = 12;
        constexpr   int SRX_MSR_TRCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MSR_SAMPL = 0xfc0;
        constexpr   int SRX_MSR_SAMPL_OFFSET = 6;
        constexpr   int SRX_MSR_SAMPL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MSR_FSMPL = 0x3f;
        constexpr   int SRX_MSR_FSMPL_OFFSET = 0;
        constexpr   int SRX_MSR_FSMPL_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_ALGN
        constexpr  XDB::REG_ADDR_TYPE SRX_ALGN = 0x510;
        constexpr   XDB::REG_MASK_TYPE SRX_ALGN_ERR = 0x7000;
        constexpr   int SRX_ALGN_ERR_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE SRX_ALGN_EYE = 0xfc0;
        constexpr   int SRX_ALGN_EYE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE SRX_ALGN_TR1 = 0x3f;
        constexpr   int SRX_ALGN_TR1_OFFSET = 0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_ALGN_P
        constexpr  XDB::REG_ADDR_TYPE SRX_ALGN_P = 0x514;
        constexpr   XDB::REG_MASK_TYPE SRX_ALGN_P_ADR = 0x1f;
        constexpr   int SRX_ALGN_P_ADR_OFFSET = 0;
        constexpr   int SRX_ALGN_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_LCSR
        constexpr  XDB::REG_ADDR_TYPE SRX_LCSR = 0x520;
        constexpr   XDB::REG_MASK_TYPE SRX_LCSR_RP = 0xff000000;
        constexpr   int SRX_LCSR_RP_OFFSET = 24;
        constexpr   int SRX_LCSR_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_LCSR_SM = 0xe00000;
        constexpr   int SRX_LCSR_SM_OFFSET = 21;
        constexpr   int SRX_LCSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_LCSR_MAX_WE = 0x100000;
        constexpr   int SRX_LCSR_MAX_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE SRX_LCSR_MAX = 0xff000;
        constexpr   int SRX_LCSR_MAX_OFFSET = 12;
        constexpr   int SRX_LCSR_MAX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_LCSR_PHASE = 0x8;
        constexpr   int SRX_LCSR_PHASE_OFFSET = 3;
        constexpr   int SRX_LCSR_PHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_LCSR_PEND = 0x4;
        constexpr   int SRX_LCSR_PEND_OFFSET = 2;
        constexpr   int SRX_LCSR_PEND_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SRX_LCSR_PHY_UP = 0x2;
        constexpr   int SRX_LCSR_PHY_UP_OFFSET = 1;
        constexpr   int SRX_LCSR_PHY_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_LCSR_LNK_UP = 0x1;
        constexpr   int SRX_LCSR_LNK_UP_OFFSET = 0;
        constexpr   int SRX_LCSR_LNK_UP_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_MCOD
        constexpr  XDB::REG_ADDR_TYPE SRX_MCOD = 0x518;
        constexpr   XDB::REG_MASK_TYPE SRX_MCOD_SYNC = 0x40;
        constexpr   int SRX_MCOD_SYNC_OFFSET = 6;
        constexpr   int SRX_MCOD_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_MCOD_DAT = 0x3f;
        constexpr   int SRX_MCOD_DAT_OFFSET = 0;
        constexpr   int SRX_MCOD_DAT_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_MCOD_P
        constexpr  XDB::REG_ADDR_TYPE SRX_MCOD_P = 0x51c;
        constexpr   XDB::REG_MASK_TYPE SRX_MCOD_P_ADR = 0xff;
        constexpr   int SRX_MCOD_P_ADR_OFFSET = 0;
        constexpr   int SRX_MCOD_P_ADR_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_LRTC
        constexpr  XDB::REG_ADDR_TYPE SRX_LRTC = 0x524;
        XDB__REG_STRING_TYPE  SRX_LRTC_RESOURCES = "0-20";
        constexpr   XDB::REG_MASK_TYPE SRX_LRTC_PHASE = 0x3000000;
        constexpr   int SRX_LRTC_PHASE_OFFSET = 24;
        constexpr   int SRX_LRTC_PHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_LRTC_RXD = 0x3f0000;
        constexpr   int SRX_LRTC_RXD_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SRX_LRTC_DAT = 0xff;
        constexpr   int SRX_LRTC_DAT_OFFSET = 0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_PHYUP
        constexpr  XDB::REG_ADDR_TYPE SRX_PHYUP = 0x528;
        constexpr   XDB::REG_MASK_TYPE SRX_PHYUP_DAT = 0x1fffff;
        constexpr   int SRX_PHYUP_DAT_OFFSET = 0;
        constexpr   int SRX_PHYUP_DAT_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_SLOT
        constexpr  XDB::REG_ADDR_TYPE SRX_SLOT = 0x52c;
        constexpr   XDB::REG_MASK_TYPE SRX_SLOT_EN = 0x1fffff;
        constexpr   int SRX_SLOT_EN_OFFSET = 0;
        constexpr   int SRX_SLOT_EN_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_ERR
        constexpr  XDB::REG_ADDR_TYPE SRX_ERR = 0x530;
        constexpr   XDB::REG_MASK_TYPE SRX_ERR_DAT = 0x1fffff;
        constexpr   int SRX_ERR_DAT_OFFSET = 0;
        constexpr   int SRX_ERR_DAT_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_ECTR
        constexpr  XDB::REG_ADDR_TYPE SRX_ECTR = 0x538;
        constexpr   XDB::REG_MASK_TYPE SRX_ECTR_OVF = 0x400;
        constexpr   int SRX_ECTR_OVF_OFFSET = 10;
        constexpr   int SRX_ECTR_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_ECTR_DAT = 0x3ff;
        constexpr   int SRX_ECTR_DAT_OFFSET = 0;
        constexpr   int SRX_ECTR_DAT_RESET = 0x0;
        // Definitions for EVS_Page5_EVS_P5_rev0::SRX_EDAT
        constexpr  XDB::REG_ADDR_TYPE SRX_EDAT = 0x53c;
        XDB__REG_STRING_TYPE  SRX_EDAT_RESOURCES = "0-20";
        constexpr   XDB::REG_MASK_TYPE SRX_EDAT_EXP = 0x3ffff00;
        constexpr   int SRX_EDAT_EXP_OFFSET = 8;
        constexpr   int SRX_EDAT_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRX_EDAT_ACT = 0xff;
        constexpr   int SRX_EDAT_ACT_OFFSET = 0;
        constexpr   int SRX_EDAT_ACT_RESET = 0x0;
        // End Module EVS_Page5
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("EVS");
            // Module EVSW_Page1
            myRegs.add(new XDB::RegisterInfo("COIN_CSR", COIN_CSR, 0, 0x9f0000f7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(COIN_CSR_SCTR_CLR), static_cast<unsigned int>(COIN_CSR_SCTR_CLR),
                           "WE", static_cast<unsigned int>(COIN_CSR_MPHASE_WE), static_cast<unsigned int>(COIN_CSR_MPHASE),
                           "WE", static_cast<unsigned int>(COIN_CSR_SRC_WE), static_cast<unsigned int>(COIN_CSR_SRC),
                           "WE", static_cast<unsigned int>(COIN_CSR_WAIT_WE), static_cast<unsigned int>(COIN_CSR_WAIT),
                           "W", static_cast<unsigned int>(COIN_CSR_R), static_cast<unsigned int>(COIN_CSR_R),
                           "WE", static_cast<unsigned int>(COIN_CSR_EN_WE), static_cast<unsigned int>(COIN_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("COIN_TDL", COIN_TDL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("COIN_TDU", COIN_TDU, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("DONE_CSR", DONE_CSR, 0, 0xf81ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DONE_CSR_POLL_WE), static_cast<unsigned int>(DONE_CSR_POLL),
                           "W", static_cast<unsigned int>(DONE_CSR_POLL1), static_cast<unsigned int>(DONE_CSR_POLL1),
                           "W", static_cast<unsigned int>(DONE_CSR_CLR1), static_cast<unsigned int>(DONE_CSR_CLR1),
                           "WE", static_cast<unsigned int>(DONE_CSR_ADR_WE), static_cast<unsigned int>(DONE_CSR_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DONE_MSK", DONE_MSK, 0, 0x803fffff),
                       new XDB::MemHydrant(256,DONE_CSR,DONE_CSR_ADR));
            myRegs.add(new XDB::RegisterInfo("DONE_OPC", DONE_OPC, 0, 0x3f1ff),
                       new XDB::MemHydrant(256,DONE_CSR,DONE_CSR_ADR),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DONE_OPC_OPC_WE), static_cast<unsigned int>(0x1f000),
                           "WE", static_cast<unsigned int>(DONE_OPC_ID_WE), static_cast<unsigned int>(0xff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERTC", ERTC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVLATCH0", EVLATCH0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(EVLATCH0_DAT), static_cast<unsigned int>(EVLATCH0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVLATCH1", EVLATCH1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(EVLATCH1_DAT), static_cast<unsigned int>(EVLATCH1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVLOG", EVLOG, 0, 0x0),
                       new XDB::MemHydrant(8,EVLOG_CSR,EVLOG_CSR_ADR));
            myRegs.add(new XDB::RegisterInfo("EVLOG_CSR", EVLOG_CSR, 0, 0xc000ff77),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(EVLOG_CSR_OVF), static_cast<unsigned int>(EVLOG_CSR_OVF),
                           "RC", static_cast<unsigned int>(EVLOG_CSR_UNF), static_cast<unsigned int>(EVLOG_CSR_UNF),
                           "RC", static_cast<unsigned int>(EVLOG_CSR_CLR), static_cast<unsigned int>(EVLOG_CSR_CLR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVLOG_FTR", EVLOG_FTR, 0, 0xffffffff),
                       new XDB::MemHydrant(8,EVLOG_CSR,EVLOG_CSR_ADR));
            myRegs.add(new XDB::RegisterInfo("EV_STAT", EV_STAT, 0, 0x10));
            myRegs.add(new XDB::RegisterInfo("FRAME_CSR", FRAME_CSR, 0, 0xfff813f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FRAME_CSR_HO_WE), static_cast<unsigned int>(FRAME_CSR_HO),
                           "WE", static_cast<unsigned int>(FRAME_CSR_POLL_WE), static_cast<unsigned int>(FRAME_CSR_POLL),
                           "W", static_cast<unsigned int>(FRAME_CSR_POLL1), static_cast<unsigned int>(FRAME_CSR_POLL1),
                           "W", static_cast<unsigned int>(FRAME_CSR_CLR1), static_cast<unsigned int>(FRAME_CSR_CLR1),
                           "WE", static_cast<unsigned int>(FRAME_CSR_ADR_WE), static_cast<unsigned int>(FRAME_CSR_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FRAME_MSK", FRAME_MSK, 0, 0x803fffff),
                       new XDB::MemHydrant(64,FRAME_CSR,FRAME_CSR_ADR));
            myRegs.add(new XDB::RegisterInfo("FRAME_OPC", FRAME_OPC, 0, 0x7),
                       new XDB::MemHydrant(64,FRAME_CSR,FRAME_CSR_ADR),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FRAME_OPC_OPC_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MR_EVNT", MR_EVNT, 0, 0xffffffff),
                       new XDB::MemHydrant(4,MR_EVNT_P,MR_EVNT_P_ADR),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MR_EVNT_E15_WE), static_cast<unsigned int>(MR_EVNT_E15),
                           "WE", static_cast<unsigned int>(MR_EVNT_E14_WE), static_cast<unsigned int>(MR_EVNT_E14),
                           "WE", static_cast<unsigned int>(MR_EVNT_E13_WE), static_cast<unsigned int>(MR_EVNT_E13),
                           "WE", static_cast<unsigned int>(MR_EVNT_E12_WE), static_cast<unsigned int>(MR_EVNT_E12),
                           "WE", static_cast<unsigned int>(MR_EVNT_E11_WE), static_cast<unsigned int>(MR_EVNT_E11),
                           "WE", static_cast<unsigned int>(MR_EVNT_E10_WE), static_cast<unsigned int>(MR_EVNT_E10),
                           "WE", static_cast<unsigned int>(MR_EVNT_E9_WE), static_cast<unsigned int>(MR_EVNT_E9),
                           "WE", static_cast<unsigned int>(MR_EVNT_E8_WE), static_cast<unsigned int>(MR_EVNT_E8),
                           "WE", static_cast<unsigned int>(MR_EVNT_E7_WE), static_cast<unsigned int>(MR_EVNT_E7),
                           "WE", static_cast<unsigned int>(MR_EVNT_E6_WE), static_cast<unsigned int>(MR_EVNT_E6),
                           "WE", static_cast<unsigned int>(MR_EVNT_E5_WE), static_cast<unsigned int>(MR_EVNT_E5),
                           "WE", static_cast<unsigned int>(MR_EVNT_E4_WE), static_cast<unsigned int>(MR_EVNT_E4),
                           "WE", static_cast<unsigned int>(MR_EVNT_E3_WE), static_cast<unsigned int>(MR_EVNT_E3),
                           "WE", static_cast<unsigned int>(MR_EVNT_E2_WE), static_cast<unsigned int>(MR_EVNT_E2),
                           "WE", static_cast<unsigned int>(MR_EVNT_E1_WE), static_cast<unsigned int>(MR_EVNT_E1),
                           "WE", static_cast<unsigned int>(MR_EVNT_E0_WE), static_cast<unsigned int>(MR_EVNT_E0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MR_EVNT_P", MR_EVNT_P, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MR_GEN", MR_GEN, 0, 0xffffffff),
                       new XDB::MemHydrant(8,MR_GEN_P,MR_GEN_P_ADR),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MR_GEN_E7_WE), static_cast<unsigned int>(MR_GEN_E7),
                           "WE", static_cast<unsigned int>(MR_GEN_E6_WE), static_cast<unsigned int>(MR_GEN_E6),
                           "WE", static_cast<unsigned int>(MR_GEN_E5_WE), static_cast<unsigned int>(MR_GEN_E5),
                           "WE", static_cast<unsigned int>(MR_GEN_E4_WE), static_cast<unsigned int>(MR_GEN_E4),
                           "WE", static_cast<unsigned int>(MR_GEN_E3_WE), static_cast<unsigned int>(MR_GEN_E3),
                           "WE", static_cast<unsigned int>(MR_GEN_E2_WE), static_cast<unsigned int>(MR_GEN_E2),
                           "WE", static_cast<unsigned int>(MR_GEN_E1_WE), static_cast<unsigned int>(MR_GEN_E1),
                           "WE", static_cast<unsigned int>(MR_GEN_E0_WE), static_cast<unsigned int>(MR_GEN_E0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MR_GEN_P", MR_GEN_P, 0, 0xff1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MR_GEN_P_GENEV_WE), static_cast<unsigned int>(0x0),
                           "W", static_cast<unsigned int>(MR_GEN_P_GEN), static_cast<unsigned int>(MR_GEN_P_GEN),
                           "W", static_cast<unsigned int>(MR_GEN_P_XFR), static_cast<unsigned int>(MR_GEN_P_XFR),
                           "WE", static_cast<unsigned int>(MR_GEN_P_ADR_WE), static_cast<unsigned int>(MR_GEN_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MSYNC_CSR", MSYNC_CSR, 0, 0x20f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MSYNC_CSR_SLERR), static_cast<unsigned int>(MSYNC_CSR_SLERR),
                           "WE", static_cast<unsigned int>(MSYNC_CSR_OPSEL_WE), static_cast<unsigned int>(MSYNC_CSR_OPSEL),
                           "WE", static_cast<unsigned int>(MSYNC_CSR_GEN_WE), static_cast<unsigned int>(MSYNC_CSR_GEN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MSYNC_DLY", MSYNC_DLY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("MSYNC_OP", MSYNC_OP, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MSYNC_OP_DAT_WE), static_cast<unsigned int>(MSYNC_OP_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPC_CSR", OPC_CSR, 0, 0x888fffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(OPC_CSR_DUN_OVF), static_cast<unsigned int>(OPC_CSR_DUN_OVF),
                           "RC", static_cast<unsigned int>(OPC_CSR_OPC_OVF), static_cast<unsigned int>(OPC_CSR_OPC_OVF),
                           "RC", static_cast<unsigned int>(OPC_CSR_FRM_OVF), static_cast<unsigned int>(OPC_CSR_FRM_OVF),
                           "WE", static_cast<unsigned int>(OPC_CSR_CRC_INT_WE), static_cast<unsigned int>(OPC_CSR_CRC_INT),
                           "WE", static_cast<unsigned int>(OPC_CSR_OPC_WE), static_cast<unsigned int>(0x7fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SL_EVNT", SL_EVNT, 0, 0xff),
                       new XDB::MemHydrant(64,SL_EVNT_P,SL_EVNT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("SL_EVNT_P", SL_EVNT_P, 0, 0x3f));
            // Module EVS_Page2
            myRegs.add(new XDB::RegisterInfo("F0_MASK0", F0_MASK0, "0-19", 0xfffff));
            myRegs.add(new XDB::RegisterInfo("F0_MASK1", F0_MASK1, "0-19", 0xfffff));
            myRegs.add(new XDB::RegisterInfo("F1_MASK0", F1_MASK0, "0-19", 0xfffff));
            myRegs.add(new XDB::RegisterInfo("F1_MASK1", F1_MASK1, "0-19", 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SLT_EVNT", SLT_EVNT, "0-20", 0x13f),
                       new XDB::MemHydrant(8,SLT_EVNT_P,SLT_EVNT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("SLT_EVNT_P", SLT_EVNT_P, 0, 0x107),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLT_EVNT_P_ADR_WE), static_cast<unsigned int>(SLT_EVNT_P_ADR), static_cast<const char*>(0)));
            // Module EVS_Page3
            myRegs.add(new XDB::RegisterInfo("COIN_DBG", COIN_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DONE_FLAG", DONE_FLAG, 0, 0x3fffff),
                       new XDB::MemHydrant(256,DONE_FLAG_P,DONE_FLAG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DONE_FLAG_P", DONE_FLAG_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("FLOG", FLOG, 0, 0xffffffff),
                       new XDB::MemHydrant(2048,FLOG_P,FLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("FLOGFTR", FLOGFTR, 0, 0xffffffff),
                       new XDB::MemHydrant(2,FLOGFTR_P,FLOGFTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("FLOGFTR_P", FLOGFTR_P, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("FLOG_P", FLOG_P, 0, 0x800087ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FLOG_P_WADR_WE), static_cast<unsigned int>(FLOG_P_WADR),
                           "WE", static_cast<unsigned int>(FLOG_P_ADR_WE), static_cast<unsigned int>(FLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FRAME_FLAG", FRAME_FLAG, 0, 0x3fffff),
                       new XDB::MemHydrant(256,FRAME_FLAG_P,FRAME_FLAG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("FRAME_FLAG_P", FRAME_FLAG_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LTRG_CMSK", LTRG_CMSK, 0, 0xfff0fff));
            myRegs.add(new XDB::RegisterInfo("LTRG_CSR", LTRG_CSR, 0, 0xff1ff3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LTRG_CSR_TRG_TYP_WE), static_cast<unsigned int>(0x7e0000),
                           "WE", static_cast<unsigned int>(LTRG_CSR_CAP_SIZE_WE), static_cast<unsigned int>(LTRG_CSR_CAP_SIZE),
                           "WE", static_cast<unsigned int>(LTRG_CSR_LOG_EN_WE), static_cast<unsigned int>(LTRG_CSR_LOG_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LTRG_EMSK", LTRG_EMSK, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LTRG_FMSK", LTRG_FMSK, 0, 0x1f03));
            myRegs.add(new XDB::RegisterInfo("LTRG_HO", LTRG_HO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LTRG_MCMSK", LTRG_MCMSK, 0, 0xfff0fff));
            myRegs.add(new XDB::RegisterInfo("LTRG_MMSK", LTRG_MMSK, 0, 0xffffffff),
                       new XDB::MemHydrant(4,LTRG_MMSK_P,LTRG_MMSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("LTRG_MMSK_P", LTRG_MMSK_P, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("LTRG_SMSK", LTRG_SMSK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MLOG", MLOG, 0, 0xffffffff),
                       new XDB::MemHydrant(2048,MLOG_P,MLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("MLOGFTR", MLOGFTR, 0, 0xffffffff),
                       new XDB::MemHydrant(3,MLOGFTR_P,MLOGFTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("MLOGFTR_P", MLOGFTR_P, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MLOG_P", MLOG_P, 0, 0x87ff87ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MLOG_P_WADR_WE), static_cast<unsigned int>(MLOG_P_WADR),
                           "WE", static_cast<unsigned int>(MLOG_P_ADR_WE), static_cast<unsigned int>(MLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLOG", SLOG, 0, 0xffffffff),
                       new XDB::MemHydrant(2048,SLOG_P,SLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("SLOGFTR", SLOGFTR, 0, 0xffffffff),
                       new XDB::MemHydrant(3,SLOGFTR_P,SLOGFTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("SLOGFTR_P", SLOGFTR_P, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("SLOG_P", SLOG_P, 0, 0x87ff87ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLOG_P_WADR_WE), static_cast<unsigned int>(SLOG_P_WADR),
                           "WE", static_cast<unsigned int>(SLOG_P_ADR_WE), static_cast<unsigned int>(SLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STEST_CSR", STEST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(STEST_CSR_FRC_ERR_WE), static_cast<unsigned int>(STEST_CSR_FRC_ERR),
                           "WE", static_cast<unsigned int>(STEST_CSR_START_WE), static_cast<unsigned int>(STEST_CSR_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STFRCERR", STFRCERR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("STFRCXOR", STFRCXOR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("STPRBS", STPRBS, 0, 0x3ffff));
            // Module EVS_Page4
            myRegs.add(new XDB::RegisterInfo("GTP_DRP0", GTP_DRP0, 0, 0x37fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(GTP_DRP0_EN), static_cast<unsigned int>(GTP_DRP0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("GTP_DRP1", GTP_DRP1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IMA_CSR0", IMA_CSR0, 0, 0x3fc0267),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(IMA_CSR0_TXSYNC), static_cast<unsigned int>(IMA_CSR0_TXSYNC),
                           "WE", static_cast<unsigned int>(IMA_CSR0_DLY_MATCH_WE), static_cast<unsigned int>(IMA_CSR0_DLY_MATCH),
                           "W", static_cast<unsigned int>(IMA_CSR0_GTP_RST), static_cast<unsigned int>(IMA_CSR0_GTP_RST),
                           "WE", static_cast<unsigned int>(IMA_CSR0_PHYUP_WE), static_cast<unsigned int>(IMA_CSR0_PHYUP),
                           "WE", static_cast<unsigned int>(IMA_CSR0_ENSTAT_WE), static_cast<unsigned int>(IMA_CSR0_ENSTAT),
                           "RC", static_cast<unsigned int>(IMA_CSR0_LNKERR), static_cast<unsigned int>(IMA_CSR0_LNKERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IMA_CSR1", IMA_CSR1, 0, 0x7ffd807f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IMA_CSR1_LPBK_WE), static_cast<unsigned int>(IMA_CSR1_LPBK),
                           "WE", static_cast<unsigned int>(IMA_CSR1_FFR_RDLY_WE), static_cast<unsigned int>(IMA_CSR1_FFR_RDLY),
                           "WE", static_cast<unsigned int>(IMA_CSR1_FFR_MDLY_WE), static_cast<unsigned int>(IMA_CSR1_FFR_MDLY),
                           "WE", static_cast<unsigned int>(IMA_CSR1_FFRST_WE), static_cast<unsigned int>(IMA_CSR1_FFRST),
                           "RC", static_cast<unsigned int>(IMA_CSR1_RXD_ERR), static_cast<unsigned int>(IMA_CSR1_RXD_ERR),
                           "RC", static_cast<unsigned int>(IMA_CSR1_TX_OVF_ERR), static_cast<unsigned int>(IMA_CSR1_TX_OVF_ERR),
                           "RC", static_cast<unsigned int>(IMA_CSR1_RX_OVF_ERR), static_cast<unsigned int>(IMA_CSR1_RX_OVF_ERR),
                           "RC", static_cast<unsigned int>(IMA_CSR1_RX_UDF_ERR), static_cast<unsigned int>(IMA_CSR1_RX_UDF_ERR),
                           "RC", static_cast<unsigned int>(IMA_CSR1_RX_PTY_ERR), static_cast<unsigned int>(IMA_CSR1_RX_PTY_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IRX_PHY0", IRX_PHY0, "0-1", 0x1ffff7f0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IRX_PHY0_INV_WE), static_cast<unsigned int>(IRX_PHY0_INV),
                           "W", static_cast<unsigned int>(IRX_PHY0_CDRST), static_cast<unsigned int>(IRX_PHY0_CDRST),
                           "W", static_cast<unsigned int>(IRX_PHY0_RST), static_cast<unsigned int>(IRX_PHY0_RST),
                           "RC", static_cast<unsigned int>(IRX_PHY0_LOS), static_cast<unsigned int>(IRX_PHY0_LOS),
                           "RC", static_cast<unsigned int>(IRX_PHY0_CDR_LCK), static_cast<unsigned int>(IRX_PHY0_CDR_LCK),
                           "RC", static_cast<unsigned int>(IRX_PHY0_CHNA), static_cast<unsigned int>(IRX_PHY0_CHNA),
                           "RC", static_cast<unsigned int>(IRX_PHY0_CHNRA), static_cast<unsigned int>(IRX_PHY0_CHNRA),
                           "RC", static_cast<unsigned int>(IRX_PHY0_PRBS_ERR), static_cast<unsigned int>(IRX_PHY0_PRBS_ERR),
                           "WE", static_cast<unsigned int>(IRX_PHY0_PRBS_WE), static_cast<unsigned int>(IRX_PHY0_PRBS),
                           "WE", static_cast<unsigned int>(IRX_PHY0_CMD_EN_WE), static_cast<unsigned int>(IRX_PHY0_CMD_EN),
                           "RC", static_cast<unsigned int>(IRX_PHY0_CMA_DET), static_cast<unsigned int>(IRX_PHY0_CMA_DET),
                           "RC", static_cast<unsigned int>(IRX_PHY0_BYTE_RA), static_cast<unsigned int>(IRX_PHY0_BYTE_RA),
                           "WE", static_cast<unsigned int>(IRX_PHY0_CBND_EN_WE), static_cast<unsigned int>(IRX_PHY0_CBND_EN),
                           "RC", static_cast<unsigned int>(IRX_PHY0_CBND), static_cast<unsigned int>(IRX_PHY0_CBND),
                           "RC", static_cast<unsigned int>(IRX_PHY0_SYM_ERR), static_cast<unsigned int>(IRX_PHY0_SYM_ERR),
                           "RC", static_cast<unsigned int>(IRX_PHY0_DISP_ERR), static_cast<unsigned int>(IRX_PHY0_DISP_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IRX_PHY1", IRX_PHY1, "0-1", 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IRX_PHY1_EQMIX_WE), static_cast<unsigned int>(IRX_PHY1_EQMIX),
                           "WE", static_cast<unsigned int>(IRX_PHY1_EQPOLE_WE), static_cast<unsigned int>(IRX_PHY1_EQPOLE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IRX_PHY2", IRX_PHY2, "0-1", 0x300000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IRX_PHY2_RXBS_WE), static_cast<unsigned int>(IRX_PHY2_RXBS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITX_BOND", ITX_BOND, "0-1", 0x1f7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITX_BOND_FRC_WE), static_cast<unsigned int>(ITX_BOND_FRC),
                           "WE", static_cast<unsigned int>(ITX_BOND_PTR_WE), static_cast<unsigned int>(ITX_BOND_PTR),
                           "WE", static_cast<unsigned int>(ITX_BOND_DAT_WE), static_cast<unsigned int>(0x3ffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITX_PHY0", ITX_PHY0, "0-1", 0x7fff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(ITX_PHY0_TXRST), static_cast<unsigned int>(ITX_PHY0_TXRST),
                           "WE", static_cast<unsigned int>(ITX_PHY0_LPBK_WE), static_cast<unsigned int>(ITX_PHY0_LPBK),
                           "WE", static_cast<unsigned int>(ITX_PHY0_INH_WE), static_cast<unsigned int>(ITX_PHY0_INH),
                           "WE", static_cast<unsigned int>(ITX_PHY0_DFC_WE), static_cast<unsigned int>(ITX_PHY0_DFC),
                           "WE", static_cast<unsigned int>(ITX_PHY0_PRE_WE), static_cast<unsigned int>(ITX_PHY0_PRE),
                           "WE", static_cast<unsigned int>(ITX_PHY0_PRBS_WE), static_cast<unsigned int>(ITX_PHY0_PRBS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITX_PHY1", ITX_PHY1, "0-1", 0x37ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITX_PHY1_FRC_WE), static_cast<unsigned int>(ITX_PHY1_FRC),
                           "WE", static_cast<unsigned int>(ITX_PHY1_DAT_WE), static_cast<unsigned int>(0x3ffff), static_cast<const char*>(0)));
            // Module EVS_Page5
            myRegs.add(new XDB::RegisterInfo("SRX_ALGN", SRX_ALGN, 0, 0x0),
                       new XDB::MemHydrant(32,SRX_ALGN_P,SRX_ALGN_P_ADR));
            myRegs.add(new XDB::RegisterInfo("SRX_ALGN_P", SRX_ALGN_P, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("SRX_CSR", SRX_CSR, 0, 0x15a7f50),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SRX_CSR_INH_TDRST_WE), static_cast<unsigned int>(SRX_CSR_INH_TDRST),
                           "WE", static_cast<unsigned int>(SRX_CSR_INH_PLLRST_WE), static_cast<unsigned int>(SRX_CSR_INH_PLLRST),
                           "W", static_cast<unsigned int>(SRX_CSR_DRST), static_cast<unsigned int>(SRX_CSR_DRST),
                           "RC", static_cast<unsigned int>(SRX_CSR_DULCK), static_cast<unsigned int>(SRX_CSR_DULCK),
                           "RC", static_cast<unsigned int>(SRX_CSR_RULCK), static_cast<unsigned int>(SRX_CSR_RULCK),
                           "WE", static_cast<unsigned int>(SRX_CSR_PHASE_WE), static_cast<unsigned int>(SRX_CSR_PHASE),
                           "WE", static_cast<unsigned int>(SRX_CSR_CHKR_WE), static_cast<unsigned int>(0x0),
                           "RC", static_cast<unsigned int>(SRX_CSR_CHKERR), static_cast<unsigned int>(SRX_CSR_CHKERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRX_ECTR", SRX_ECTR, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("SRX_EDAT", SRX_EDAT, "0-20", 0x0));
            myRegs.add(new XDB::RegisterInfo("SRX_ERR", SRX_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SRX_LCSR", SRX_LCSR, 0, 0x1ff000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SRX_LCSR_MAX_WE), static_cast<unsigned int>(SRX_LCSR_MAX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRX_LRTC", SRX_LRTC, "0-20", 0xff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SRX_LRTC_DAT), static_cast<unsigned int>(SRX_LRTC_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRX_MCOD", SRX_MCOD, 0, 0x7f),
                       new XDB::MemHydrant(256,SRX_MCOD_P,SRX_MCOD_P_ADR));
            myRegs.add(new XDB::RegisterInfo("SRX_MCOD_P", SRX_MCOD_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SRX_MCR", SRX_MCR, 0, 0xffe0003f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SRX_MCR_BITSLIP), static_cast<unsigned int>(SRX_MCR_BITSLIP),
                           "W", static_cast<unsigned int>(SRX_MCR_INC), static_cast<unsigned int>(SRX_MCR_INC),
                           "WE", static_cast<unsigned int>(SRX_MCR_SSMD_WE), static_cast<unsigned int>(SRX_MCR_SSMD),
                           "W", static_cast<unsigned int>(SRX_MCR_STEP), static_cast<unsigned int>(SRX_MCR_STEP),
                           "WE", static_cast<unsigned int>(SRX_MCR_SM_WE), static_cast<unsigned int>(SRX_MCR_SM),
                           "WE", static_cast<unsigned int>(SRX_MCR_SLT_WE), static_cast<unsigned int>(SRX_MCR_SLT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRX_MSR", SRX_MSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SRX_PHYUP", SRX_PHYUP, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("SRX_SLOT", SRX_SLOT, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("STX_CSR", STX_CSR, "0-20", 0x7f000007),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(STX_CSR_FDAT_WE), static_cast<unsigned int>(STX_CSR_FDAT),
                           "WE", static_cast<unsigned int>(STX_CSR_SRC_WE), static_cast<unsigned int>(STX_CSR_SRC), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End EVS

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        EVS::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
    namespace SEG2 {
      namespace CPIN { 
     // Begin Module CPI_SegIF_Page0
        // Definitions for CPI_SegIF_Page0::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000;
        constexpr   int SEG_DIAG_B3_OFFSET = 24;
        constexpr   int SEG_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        constexpr   int SEG_DIAG_B2_OFFSET = 16;
        constexpr   int SEG_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        constexpr   int SEG_DIAG_B1_OFFSET = 8;
        constexpr   int SEG_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        constexpr   int SEG_DIAG_N1_OFFSET = 4;
        constexpr   int SEG_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        constexpr   int SEG_DIAG_N0_OFFSET = 0;
        constexpr   int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_STATL
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL = 0x8;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_PBITS = 0xffff0000;
        constexpr   int SEG_STATL_PBITS_OFFSET = 16;
        constexpr   int SEG_STATL_PBITS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_STP = 0x8000;
        constexpr   int SEG_STATL_STL_STP_OFFSET = 15;
        constexpr   int SEG_STATL_STL_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_DSQ = 0x4000;
        constexpr   int SEG_STATL_STL_DSQ_OFFSET = 14;
        constexpr   int SEG_STATL_STL_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_ERR = 0x2000;
        constexpr   int SEG_STATL_DMA_ERR_OFFSET = 13;
        constexpr   int SEG_STATL_DMA_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_BUSY = 0x1000;
        constexpr   int SEG_STATL_DMA_BUSY_OFFSET = 12;
        constexpr   int SEG_STATL_DMA_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_ERR = 0x800;
        constexpr   int SEG_STATL_STP_ERR_OFFSET = 11;
        constexpr   int SEG_STATL_STP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_BUSY = 0x400;
        constexpr   int SEG_STATL_STP_BUSY_OFFSET = 10;
        constexpr   int SEG_STATL_STP_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SEG_ERR = 0x200;
        constexpr   int SEG_STATL_SEG_ERR_OFFSET = 9;
        constexpr   int SEG_STATL_SEG_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SGB_OFF = 0x100;
        constexpr   int SEG_STATL_SGB_OFF_OFFSET = 8;
        constexpr   int SEG_STATL_SGB_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_ERR = 0x8;
        constexpr   int SEG_STATL_DSQ_ERR_OFFSET = 3;
        constexpr   int SEG_STATL_DSQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_BUSY = 0x4;
        constexpr   int SEG_STATL_DSQ_BUSY_OFFSET = 2;
        constexpr   int SEG_STATL_DSQ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_MF_DATA = 0x2;
        constexpr   int SEG_STATL_MF_DATA_OFFSET = 1;
        constexpr   int SEG_STATL_MF_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DAC_NZ = 0x1;
        constexpr   int SEG_STATL_DAC_NZ_OFFSET = 0;
        constexpr   int SEG_STATL_DAC_NZ_RESET = 0x1;
        // Definitions for CPI_SegIF_Page0::SEG_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000;
        constexpr   int SEG_STATU_TAG_OFFSET = 24;
        constexpr   int SEG_STATU_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        constexpr   int SEG_STATU_PBITS_OFFSET = 0;
        constexpr   int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SBUS_CTL
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000;
        constexpr   int SBUS_CTL_RST_OFFSET = 31;
        constexpr   int SBUS_CTL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE_WE = 0x80000;
        constexpr   int SBUS_CTL_REFRATE_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE = 0x70000;
        constexpr   int SBUS_CTL_REFRATE_OFFSET = 16;
        constexpr   int SBUS_CTL_REFRATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ_WE = 0x8000;
        constexpr   int SBUS_CTL_ST_DSQ_WE_OFFSET = 15;
        constexpr   int SBUS_CTL_ST_DSQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ = 0x4000;
        constexpr   int SBUS_CTL_ST_DSQ_OFFSET = 14;
        constexpr   int SBUS_CTL_ST_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP_WE = 0x2000;
        constexpr   int SBUS_CTL_ST_STP_WE_OFFSET = 13;
        constexpr   int SBUS_CTL_ST_STP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP = 0x1000;
        constexpr   int SBUS_CTL_ST_STP_OFFSET = 12;
        constexpr   int SBUS_CTL_ST_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL_WE = 0x400;
        constexpr   int SBUS_CTL_EEVL_WE_OFFSET = 10;
        constexpr   int SBUS_CTL_EEVL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL = 0x300;
        constexpr   int SBUS_CTL_EEVL_OFFSET = 8;
        constexpr   int SBUS_CTL_EEVL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO_WE = 0x80;
        constexpr   int SBUS_CTL_TMO_WE_OFFSET = 7;
        constexpr   int SBUS_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO = 0x7f;
        constexpr   int SBUS_CTL_TMO_OFFSET = 0;
        constexpr   int SBUS_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_SegIF_Page0::SBUS_STAT
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT = 0x14;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_CMQ_ST = 0xf0000;
        constexpr   int SBUS_STAT_CMQ_ST_OFFSET = 16;
        constexpr   int SBUS_STAT_CMQ_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_REF = 0x800;
        constexpr   int SBUS_STAT_REF_OFFSET = 11;
        constexpr   int SBUS_STAT_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RATE = 0x400;
        constexpr   int SBUS_STAT_RATE_OFFSET = 10;
        constexpr   int SBUS_STAT_RATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RD_TO = 0x40;
        constexpr   int SBUS_STAT_RD_TO_OFFSET = 6;
        constexpr   int SBUS_STAT_RD_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_ERR = 0x20;
        constexpr   int SBUS_STAT_SB_ERR_OFFSET = 5;
        constexpr   int SBUS_STAT_SB_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_HLD = 0x10;
        constexpr   int SBUS_STAT_SB_HLD_OFFSET = 4;
        constexpr   int SBUS_STAT_SB_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_P0_TO = 0x8;
        constexpr   int SBUS_STAT_P0_TO_OFFSET = 3;
        constexpr   int SBUS_STAT_P0_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_TO = 0x4;
        constexpr   int SBUS_STAT_SB_TO_OFFSET = 2;
        constexpr   int SBUS_STAT_SB_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_LFSR_ERR = 0x2;
        constexpr   int SBUS_STAT_LFSR_ERR_OFFSET = 1;
        constexpr   int SBUS_STAT_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_OFF = 0x1;
        constexpr   int SBUS_STAT_SB_OFF_OFFSET = 0;
        constexpr   int SBUS_STAT_SB_OFF_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSR
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffff;
        constexpr   int SEG_LFSR_SEED_OFFSET = 0;
        constexpr   int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffff;
        constexpr   int SEG_LFSRU_SEED_OFFSET = 0;
        constexpr   int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CSR
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR = 0x20;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_DT_P = 0x7fc00000;
        constexpr   int DMA_CSR_DT_P_OFFSET = 22;
        constexpr   int DMA_CSR_DT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_MRX_ERR = 0x200000;
        constexpr   int DMA_CSR_MRX_ERR_OFFSET = 21;
        constexpr   int DMA_CSR_MRX_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_RDR_ERR = 0x100000;
        constexpr   int DMA_CSR_RDR_ERR_OFFSET = 20;
        constexpr   int DMA_CSR_RDR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SPF_ERR = 0x80000;
        constexpr   int DMA_CSR_SPF_ERR_OFFSET = 19;
        constexpr   int DMA_CSR_SPF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_CPL_ERR = 0x40000;
        constexpr   int DMA_CSR_CPL_ERR_OFFSET = 18;
        constexpr   int DMA_CSR_CPL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SEQ_ERR = 0x20000;
        constexpr   int DMA_CSR_SEQ_ERR_OFFSET = 17;
        constexpr   int DMA_CSR_SEQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_BSY = 0x10000;
        constexpr   int DMA_CSR_BSY_OFFSET = 16;
        constexpr   int DMA_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN_WE = 0x2000;
        constexpr   int DMA_CSR_EN_WE_OFFSET = 13;
        constexpr   int DMA_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN = 0x1000;
        constexpr   int DMA_CSR_EN_OFFSET = 12;
        constexpr   int DMA_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ_WE = 0x200;
        constexpr   int DMA_CSR_SZ_WE_OFFSET = 9;
        constexpr   int DMA_CSR_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ = 0x1ff;
        constexpr   int DMA_CSR_SZ_OFFSET = 0;
        constexpr   int DMA_CSR_SZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUL
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffc;
        constexpr   int DMA_CPUL_ADR_OFFSET = 2;
        constexpr   int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUU
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffff;
        constexpr   int DMA_CPUU_ADR_OFFSET = 0;
        constexpr   int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_CTL
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL = 0x30;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_FL_MF = 0x10000000;
        constexpr   int DSQ_CTL_FL_MF_OFFSET = 28;
        constexpr   int DSQ_CTL_FL_MF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN_WE = 0x8000000;
        constexpr   int DSQ_CTL_DMAEN_WE_OFFSET = 27;
        constexpr   int DSQ_CTL_DMAEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN = 0x4000000;
        constexpr   int DSQ_CTL_DMAEN_OFFSET = 26;
        constexpr   int DSQ_CTL_DMAEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN_WE = 0x2000000;
        constexpr   int DSQ_CTL_EN_WE_OFFSET = 25;
        constexpr   int DSQ_CTL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN = 0x1000000;
        constexpr   int DSQ_CTL_EN_OFFSET = 24;
        constexpr   int DSQ_CTL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST_WE = 0x200000;
        constexpr   int DSQ_CTL_OFST_WE_OFFSET = 21;
        constexpr   int DSQ_CTL_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST = 0x1fffff;
        constexpr   int DSQ_CTL_OFST_OFFSET = 0;
        constexpr   int DSQ_CTL_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_STAT
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT = 0x34;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_UF = 0x4000000;
        constexpr   int DSQ_STAT_MF_UF_OFFSET = 26;
        constexpr   int DSQ_STAT_MF_UF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0RD_ER = 0x2000000;
        constexpr   int DSQ_STAT_P0RD_ER_OFFSET = 25;
        constexpr   int DSQ_STAT_P0RD_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0WR_ER = 0x1000000;
        constexpr   int DSQ_STAT_P0WR_ER_OFFSET = 24;
        constexpr   int DSQ_STAT_P0WR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF3 = 0x800000;
        constexpr   int DSQ_STAT_LEF3_OFFSET = 23;
        constexpr   int DSQ_STAT_LEF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF2 = 0x400000;
        constexpr   int DSQ_STAT_LEF2_OFFSET = 22;
        constexpr   int DSQ_STAT_LEF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF1 = 0x200000;
        constexpr   int DSQ_STAT_LEF1_OFFSET = 21;
        constexpr   int DSQ_STAT_LEF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF0 = 0x100000;
        constexpr   int DSQ_STAT_LEF0_OFFSET = 20;
        constexpr   int DSQ_STAT_LEF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF3 = 0x80000;
        constexpr   int DSQ_STAT_EF3_OFFSET = 19;
        constexpr   int DSQ_STAT_EF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF2 = 0x40000;
        constexpr   int DSQ_STAT_EF2_OFFSET = 18;
        constexpr   int DSQ_STAT_EF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF1 = 0x20000;
        constexpr   int DSQ_STAT_EF1_OFFSET = 17;
        constexpr   int DSQ_STAT_EF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF0 = 0x10000;
        constexpr   int DSQ_STAT_EF0_OFFSET = 16;
        constexpr   int DSQ_STAT_EF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_TOST = 0xc000;
        constexpr   int DSQ_STAT_TOST_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_CRST = 0x3000;
        constexpr   int DSQ_STAT_CRST_OFFSET = 12;
        constexpr   int DSQ_STAT_CRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T2ST = 0xc00;
        constexpr   int DSQ_STAT_T2ST_OFFSET = 10;
        constexpr   int DSQ_STAT_T2ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T1ST = 0x300;
        constexpr   int DSQ_STAT_T1ST_OFFSET = 8;
        constexpr   int DSQ_STAT_T1ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_HCND = 0xf0;
        constexpr   int DSQ_STAT_HCND_OFFSET = 4;
        constexpr   int DSQ_STAT_HCND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_SQ_ERR = 0x8;
        constexpr   int DSQ_STAT_SQ_ERR_OFFSET = 3;
        constexpr   int DSQ_STAT_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_OF = 0x4;
        constexpr   int DSQ_STAT_MF_OF_OFFSET = 2;
        constexpr   int DSQ_STAT_MF_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MFC_OF = 0x2;
        constexpr   int DSQ_STAT_MFC_OF_OFFSET = 1;
        constexpr   int DSQ_STAT_MFC_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_BSY = 0x1;
        constexpr   int DSQ_STAT_BSY_OFFSET = 0;
        constexpr   int DSQ_STAT_BSY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_BASE
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE = 0x38;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK_WE = 0x4000000;
        constexpr   int DSQ_BASE_BNK_WE_OFFSET = 26;
        constexpr   int DSQ_BASE_BNK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK = 0x3800000;
        constexpr   int DSQ_BASE_BNK_OFFSET = 23;
        constexpr   int DSQ_BASE_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST_WE = 0x400000;
        constexpr   int DSQ_BASE_OFST_WE_OFFSET = 22;
        constexpr   int DSQ_BASE_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST = 0x3ffffe;
        constexpr   int DSQ_BASE_OFST_OFFSET = 1;
        constexpr   int DSQ_BASE_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MCTR
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        constexpr   int DSQ_MCTR_CNT_OFFSET = 0;
        constexpr   int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        constexpr   int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        constexpr   int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        constexpr   int DSQ_MFIFO_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        constexpr   int DSQ_MEM_P_BNK_OFFSET = 22;
        constexpr   int DSQ_MEM_P_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        constexpr   int DSQ_MEM_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_CSR
        constexpr  XDB::REG_ADDR_TYPE STP_CSR = 0x58;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_CPOS = 0xff0000;
        constexpr   int STP_CSR_CPOS_OFFSET = 16;
        constexpr   int STP_CSR_CPOS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_BSY = 0x8000;
        constexpr   int STP_CSR_BSY_OFFSET = 15;
        constexpr   int STP_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_RD_ERR = 0x4000;
        constexpr   int STP_CSR_RD_ERR_OFFSET = 14;
        constexpr   int STP_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_P0_ERR = 0x2000;
        constexpr   int STP_CSR_P0_ERR_OFFSET = 13;
        constexpr   int STP_CSR_P0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_SQ_ERR = 0x1000;
        constexpr   int STP_CSR_SQ_ERR_OFFSET = 12;
        constexpr   int STP_CSR_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN_WE = 0x800;
        constexpr   int STP_CSR_EN_WE_OFFSET = 11;
        constexpr   int STP_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN = 0x400;
        constexpr   int STP_CSR_EN_OFFSET = 10;
        constexpr   int STP_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ_WE = 0x100;
        constexpr   int STP_CSR_TSZ_WE_OFFSET = 8;
        constexpr   int STP_CSR_TSZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ = 0xff;
        constexpr   int STP_CSR_TSZ_OFFSET = 0;
        constexpr   int STP_CSR_TSZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffff;
        constexpr   int STP_INSTR_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR_P
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        constexpr   int STP_INSTR_P_ADR_OFFSET = 0;
        constexpr   int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR = 0x60;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_BUSY = 0x80000000;
        constexpr   int JTAG_CSR_BUSY_OFFSET = 31;
        constexpr   int JTAG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SM = 0x7000000;
        constexpr   int JTAG_CSR_SM_OFFSET = 24;
        constexpr   int JTAG_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD1_ERR = 0x40000;
        constexpr   int JTAG_CSR_RD1_ERR_OFFSET = 18;
        constexpr   int JTAG_CSR_RD1_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD0_ERR = 0x20000;
        constexpr   int JTAG_CSR_RD0_ERR_OFFSET = 17;
        constexpr   int JTAG_CSR_RD0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_WR_ERR = 0x10000;
        constexpr   int JTAG_CSR_WR_ERR_OFFSET = 16;
        constexpr   int JTAG_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_WE = 0x200;
        constexpr   int JTAG_CSR_GLBL_WE_OFFSET = 9;
        constexpr   int JTAG_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE1 = 0x100;
        constexpr   int JTAG_CSR_GLBL_OE1_OFFSET = 8;
        constexpr   int JTAG_CSR_GLBL_OE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE0 = 0x80;
        constexpr   int JTAG_CSR_GLBL_OE0_OFFSET = 7;
        constexpr   int JTAG_CSR_GLBL_OE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT_WE = 0x40;
        constexpr   int JTAG_CSR_PORT_WE_OFFSET = 6;
        constexpr   int JTAG_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT1_EN = 0x20;
        constexpr   int JTAG_CSR_PORT1_EN_OFFSET = 5;
        constexpr   int JTAG_CSR_PORT1_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT0_EN = 0x10;
        constexpr   int JTAG_CSR_PORT0_EN_OFFSET = 4;
        constexpr   int JTAG_CSR_PORT0_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED_WE = 0x4;
        constexpr   int JTAG_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int JTAG_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED = 0x3;
        constexpr   int JTAG_CSR_SPEED_OFFSET = 0;
        constexpr   int JTAG_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_WR
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR = 0x64;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_SHFT_CNT = 0x70000;
        constexpr   int JTAG_WR_SHFT_CNT_OFFSET = 16;
        constexpr   int JTAG_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TMS = 0xff00;
        constexpr   int JTAG_WR_TMS_OFFSET = 8;
        constexpr   int JTAG_WR_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TDI = 0xff;
        constexpr   int JTAG_WR_TDI_OFFSET = 0;
        constexpr   int JTAG_WR_TDI_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVDSQ
        constexpr  XDB::REG_ADDR_TYPE EVDSQ = 0xd0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR_WE = 0x8000;
        constexpr   int EVDSQ_PTR_WE_OFFSET = 15;
        constexpr   int EVDSQ_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR = 0x6000;
        constexpr   int EVDSQ_PTR_OFFSET = 13;
        constexpr   int EVDSQ_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC_WE = 0x1000;
        constexpr   int EVDSQ_OPC_WE_OFFSET = 12;
        constexpr   int EVDSQ_OPC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC = 0xf00;
        constexpr   int EVDSQ_OPC_OFFSET = 8;
        constexpr   int EVDSQ_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_EV = 0xff;
        constexpr   int EVDSQ_EV_OFFSET = 0;
        constexpr   int EVDSQ_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVMAP
        constexpr  XDB::REG_ADDR_TYPE EVMAP = 0xd4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR_WE = 0x10000000;
        constexpr   int EVMAP_PTR_WE_OFFSET = 28;
        constexpr   int EVMAP_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OUT = 0x8000000;
        constexpr   int EVMAP_OUT_OFFSET = 27;
        constexpr   int EVMAP_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR = 0x7000000;
        constexpr   int EVMAP_PTR_OFFSET = 24;
        constexpr   int EVMAP_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID_WE = 0x100000;
        constexpr   int EVMAP_OPID_WE_OFFSET = 20;
        constexpr   int EVMAP_OPID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID = 0xff000;
        constexpr   int EVMAP_OPID_OFFSET = 12;
        constexpr   int EVMAP_OPID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_SHRID = 0x700;
        constexpr   int EVMAP_SHRID_OFFSET = 8;
        constexpr   int EVMAP_SHRID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV_WE = 0x8;
        constexpr   int EVMAP_EV_WE_OFFSET = 3;
        constexpr   int EVMAP_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV = 0x7;
        constexpr   int EVMAP_EV_OFFSET = 0;
        constexpr   int EVMAP_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVGEN
        constexpr  XDB::REG_ADDR_TYPE EVGEN = 0xd8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM_WE = 0x2000000;
        constexpr   int EVGEN_FRM_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM = 0x1000000;
        constexpr   int EVGEN_FRM_OFFSET = 24;
        constexpr   int EVGEN_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE_WE = 0x800000;
        constexpr   int EVGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE = 0x300000;
        constexpr   int EVGEN_DONE_OFFSET = 20;
        constexpr   int EVGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV_WE = 0x10000;
        constexpr   int EVGEN_EV_WE_OFFSET = 16;
        constexpr   int EVGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_LEV = 0xff00;
        constexpr   int EVGEN_LEV_OFFSET = 8;
        constexpr   int EVGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV = 0xff;
        constexpr   int EVGEN_EV_OFFSET = 0;
        constexpr   int EVGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVTRG_DLY
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY = 0xdc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA_WE = 0x80;
        constexpr   int EVTRG_DLY_ENEVA_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA = 0x40;
        constexpr   int EVTRG_DLY_ENEVA_OFFSET = 6;
        constexpr   int EVTRG_DLY_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY_WE = 0x20;
        constexpr   int EVTRG_DLY_SCDLY_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY = 0x1f;
        constexpr   int EVTRG_DLY_SCDLY_OFFSET = 0;
        constexpr   int EVTRG_DLY_SCDLY_RESET = 0x0;
      // End Module CPI_SegIF_Page0
      // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0::EVRGEN
        constexpr  XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        constexpr   int EVRGEN_FLDBG_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        constexpr   int EVRGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVRGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        constexpr   int EVRGEN_DONE_OFFSET = 20;
        constexpr   int EVRGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        constexpr   int EVRGEN_EV_WE_OFFSET = 16;
        constexpr   int EVRGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        constexpr   int EVRGEN_LEV_OFFSET = 8;
        constexpr   int EVRGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        constexpr   int EVRGEN_EV_OFFSET = 0;
        constexpr   int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::EVRDBG
        constexpr  XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000;
        constexpr   int EVRDBG_ALGN_EN_OFFSET = 31;
        constexpr   int EVRDBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        constexpr   int EVRDBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        constexpr   int EVRDBG_FRC_OFFSET = 29;
        constexpr   int EVRDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        constexpr   int EVRDBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        constexpr   int EVRDBG_FAIL_OFFSET = 20;
        constexpr   int EVRDBG_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        constexpr   int EVRDBG_OPC_OFFSET = 16;
        constexpr   int EVRDBG_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        constexpr   int EVRDBG_OPR_OFFSET = 8;
        constexpr   int EVRDBG_OPR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        constexpr   int EVRDBG_EV_OFFSET = 0;
        constexpr   int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_EXT = 0x7000000;
        constexpr   int RSRC_MSK_P_RM_EXT_OFFSET = 24;
        constexpr   int RSRC_MSK_P_RM_EXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_WR = 0x800000;
        constexpr   int RSRC_MSK_P_RM_WR_OFFSET = 23;
        constexpr   int RSRC_MSK_P_RM_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_RD = 0x400000;
        constexpr   int RSRC_MSK_P_RM_RD_OFFSET = 22;
        constexpr   int RSRC_MSK_P_RM_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        constexpr   int RSRC_MSK_P_CLR_OFFSET = 7;
        constexpr   int RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        constexpr   int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        constexpr   int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        constexpr   int RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000;
        constexpr   int FPGA_DIAG_B3_OFFSET = 24;
        constexpr   int FPGA_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        constexpr   int FPGA_DIAG_B2_OFFSET = 16;
        constexpr   int FPGA_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        constexpr   int FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        constexpr   int FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        constexpr   int FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
        // End Module CPI_SegRemote_Page0
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN");
            // Module CPI_SegIF_Page0
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL", DMA_CPUL, 0, 0xfffffffc));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU", DMA_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR", DMA_CSR, 0, 0x3e33ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DMA_CSR_MRX_ERR), static_cast<unsigned int>(DMA_CSR_MRX_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_RDR_ERR), static_cast<unsigned int>(DMA_CSR_RDR_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SPF_ERR), static_cast<unsigned int>(DMA_CSR_SPF_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_CPL_ERR), static_cast<unsigned int>(DMA_CSR_CPL_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SEQ_ERR), static_cast<unsigned int>(DMA_CSR_SEQ_ERR),
                           "WE", static_cast<unsigned int>(DMA_CSR_EN_WE), static_cast<unsigned int>(DMA_CSR_EN),
                           "WE", static_cast<unsigned int>(DMA_CSR_SZ_WE), static_cast<unsigned int>(DMA_CSR_SZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE", DSQ_BASE, 0, 0x7fffffe),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSQ_BASE_BNK_WE), static_cast<unsigned int>(DSQ_BASE_BNK),
                           "WE", static_cast<unsigned int>(DSQ_BASE_OFST_WE), static_cast<unsigned int>(DSQ_BASE_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL", DSQ_CTL, 0, 0x1f3fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DSQ_CTL_FL_MF), static_cast<unsigned int>(DSQ_CTL_FL_MF),
                           "WE", static_cast<unsigned int>(DSQ_CTL_DMAEN_WE), static_cast<unsigned int>(DSQ_CTL_DMAEN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_EN_WE), static_cast<unsigned int>(DSQ_CTL_EN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_OFST_WE), static_cast<unsigned int>(DSQ_CTL_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR", DSQ_MCTR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM", DSQ_MEM, 0, 0xffffffff),
                       new XDB::MemHydrant(32768,DSQ_MEM_P,DSQ_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P", DSQ_MEM_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO", DSQ_MFIFO, 0, 0xffffffff),
                       new XDB::MemHydrant(256,DSQ_MFIFO_P,DSQ_MFIFO_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P", DSQ_MFIFO_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT", DSQ_STAT, 0, 0x7f0000e),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_UF), static_cast<unsigned int>(DSQ_STAT_MF_UF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0RD_ER), static_cast<unsigned int>(DSQ_STAT_P0RD_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0WR_ER), static_cast<unsigned int>(DSQ_STAT_P0WR_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF3), static_cast<unsigned int>(DSQ_STAT_LEF3),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF2), static_cast<unsigned int>(DSQ_STAT_LEF2),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF1), static_cast<unsigned int>(DSQ_STAT_LEF1),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF0), static_cast<unsigned int>(DSQ_STAT_LEF0),
                           "RC", static_cast<unsigned int>(DSQ_STAT_SQ_ERR), static_cast<unsigned int>(DSQ_STAT_SQ_ERR),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_OF), static_cast<unsigned int>(DSQ_STAT_MF_OF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVDSQ", EVDSQ, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVDSQ_PTR_WE), static_cast<unsigned int>(EVDSQ_PTR),
                           "WE", static_cast<unsigned int>(EVDSQ_OPC_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0x3b1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVGEN_FRM_WE), static_cast<unsigned int>(EVGEN_FRM),
                           "WE", static_cast<unsigned int>(EVGEN_DONE_WE), static_cast<unsigned int>(EVGEN_DONE),
                           "WE", static_cast<unsigned int>(EVGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVMAP_PTR_WE), static_cast<unsigned int>(0x18000000),
                           "WE", static_cast<unsigned int>(EVMAP_OPID_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(EVMAP_EV_WE), static_cast<unsigned int>(EVMAP_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY", EVTRG_DLY, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVTRG_DLY_ENEVA_WE), static_cast<unsigned int>(EVTRG_DLY_ENEVA),
                           "WE", static_cast<unsigned int>(EVTRG_DLY_SCDLY_WE), static_cast<unsigned int>(EVTRG_DLY_SCDLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR", JTAG_CSR, 0, 0x703f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD1_ERR), static_cast<unsigned int>(JTAG_CSR_RD1_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD0_ERR), static_cast<unsigned int>(JTAG_CSR_RD0_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_WR_ERR), static_cast<unsigned int>(JTAG_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(JTAG_CSR_GLBL_WE), static_cast<unsigned int>(0x180),
                           "WE", static_cast<unsigned int>(JTAG_CSR_PORT_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(JTAG_CSR_SPEED_WE), static_cast<unsigned int>(JTAG_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0", JTAG_RD0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1", JTAG_RD1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR", JTAG_WR, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x800ff4ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SBUS_CTL_RST), static_cast<unsigned int>(SBUS_CTL_RST),
                           "WE", static_cast<unsigned int>(SBUS_CTL_REFRATE_WE), static_cast<unsigned int>(SBUS_CTL_REFRATE),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_DSQ_WE), static_cast<unsigned int>(SBUS_CTL_ST_DSQ),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_STP_WE), static_cast<unsigned int>(SBUS_CTL_ST_STP),
                           "WE", static_cast<unsigned int>(SBUS_CTL_EEVL_WE), static_cast<unsigned int>(SBUS_CTL_EEVL),
                           "WE", static_cast<unsigned int>(SBUS_CTL_TMO_WE), static_cast<unsigned int>(SBUS_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT", SBUS_STAT, 0, 0x4f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SBUS_STAT_RD_TO), static_cast<unsigned int>(SBUS_STAT_RD_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_P0_TO), static_cast<unsigned int>(SBUS_STAT_P0_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_TO), static_cast<unsigned int>(SBUS_STAT_SB_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_LFSR_ERR), static_cast<unsigned int>(SBUS_STAT_LFSR_ERR),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSR", SEG_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSRU", SEG_LFSRU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL", SEG_STATL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU", SEG_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR", STP_CSR, 0, 0x7dff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(STP_CSR_RD_ERR), static_cast<unsigned int>(STP_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_P0_ERR), static_cast<unsigned int>(STP_CSR_P0_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_SQ_ERR), static_cast<unsigned int>(STP_CSR_SQ_ERR),
                           "WE", static_cast<unsigned int>(STP_CSR_EN_WE), static_cast<unsigned int>(STP_CSR_EN),
                           "WE", static_cast<unsigned int>(STP_CSR_TSZ_WE), static_cast<unsigned int>(STP_CSR_TSZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR", STP_INSTR, 0, 0xffffffff),
                       new XDB::MemHydrant(512,STP_INSTR_P,STP_INSTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P", STP_INSTR_P, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffff));
            // Module CPI_SegRemote_Page0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRDBG_ALGN_EN), static_cast<unsigned int>(EVRDBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EVRDBG_FRC_WE), static_cast<unsigned int>(0x3f800000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRGEN_FLDBG), static_cast<unsigned int>(EVRGEN_FLDBG),
                           "WE", static_cast<unsigned int>(EVRGEN_DONE_WE), static_cast<unsigned int>(EVRGEN_DONE),
                           "WE", static_cast<unsigned int>(EVRGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x7fc00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_WR), static_cast<unsigned int>(RSRC_MSK_P_RM_WR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_RD), static_cast<unsigned int>(RSRC_MSK_P_RM_RD),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(0x180000),
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffff));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace THC { 
     // Begin Module THC_Page1
        // Definitions for THC_Page1_THC_P1::TH_CSR
        constexpr  XDB::REG_ADDR_TYPE TH_CSR = 0x100;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR8 = 0x1000000;
        constexpr   int TH_CSR_ERR8_OFFSET = 24;
        constexpr   int TH_CSR_ERR8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR7 = 0x800000;
        constexpr   int TH_CSR_ERR7_OFFSET = 23;
        constexpr   int TH_CSR_ERR7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR6 = 0x400000;
        constexpr   int TH_CSR_ERR6_OFFSET = 22;
        constexpr   int TH_CSR_ERR6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR5 = 0x200000;
        constexpr   int TH_CSR_ERR5_OFFSET = 21;
        constexpr   int TH_CSR_ERR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR4 = 0x100000;
        constexpr   int TH_CSR_ERR4_OFFSET = 20;
        constexpr   int TH_CSR_ERR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR3 = 0x80000;
        constexpr   int TH_CSR_ERR3_OFFSET = 19;
        constexpr   int TH_CSR_ERR3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR2 = 0x40000;
        constexpr   int TH_CSR_ERR2_OFFSET = 18;
        constexpr   int TH_CSR_ERR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR1 = 0x20000;
        constexpr   int TH_CSR_ERR1_OFFSET = 17;
        constexpr   int TH_CSR_ERR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_ERR0 = 0x10000;
        constexpr   int TH_CSR_ERR0_OFFSET = 16;
        constexpr   int TH_CSR_ERR0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY9 = 0x200;
        constexpr   int TH_CSR_BSY9_OFFSET = 9;
        constexpr   int TH_CSR_BSY9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY8 = 0x100;
        constexpr   int TH_CSR_BSY8_OFFSET = 8;
        constexpr   int TH_CSR_BSY8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY7 = 0x80;
        constexpr   int TH_CSR_BSY7_OFFSET = 7;
        constexpr   int TH_CSR_BSY7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY6 = 0x40;
        constexpr   int TH_CSR_BSY6_OFFSET = 6;
        constexpr   int TH_CSR_BSY6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY5 = 0x20;
        constexpr   int TH_CSR_BSY5_OFFSET = 5;
        constexpr   int TH_CSR_BSY5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY4 = 0x10;
        constexpr   int TH_CSR_BSY4_OFFSET = 4;
        constexpr   int TH_CSR_BSY4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY3 = 0x8;
        constexpr   int TH_CSR_BSY3_OFFSET = 3;
        constexpr   int TH_CSR_BSY3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY2 = 0x4;
        constexpr   int TH_CSR_BSY2_OFFSET = 2;
        constexpr   int TH_CSR_BSY2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY1 = 0x2;
        constexpr   int TH_CSR_BSY1_OFFSET = 1;
        constexpr   int TH_CSR_BSY1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_CSR_BSY0 = 0x1;
        constexpr   int TH_CSR_BSY0_OFFSET = 0;
        constexpr   int TH_CSR_BSY0_RESET = 0x0;
        // Definitions for THC_Page1_THC_P1::TH_MISC
        constexpr  XDB::REG_ADDR_TYPE TH_MISC = 0x110;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_CALBUSRST_BSY = 0x80000000;
        constexpr   int TH_MISC_CALBUSRST_BSY_OFFSET = 31;
        constexpr   int TH_MISC_CALBUSRST_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_RST_WE = 0x200;
        constexpr   int TH_MISC_RST_WE_OFFSET = 9;
        constexpr   int TH_MISC_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_RST = 0x100;
        constexpr   int TH_MISC_RST_OFFSET = 8;
        constexpr   int TH_MISC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_THCTRL_WE = 0x80;
        constexpr   int TH_MISC_THCTRL_WE_OFFSET = 7;
        constexpr   int TH_MISC_THCTRL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_THCTRL_RDY_OVR = 0x40;
        constexpr   int TH_MISC_THCTRL_RDY_OVR_OFFSET = 6;
        constexpr   int TH_MISC_THCTRL_RDY_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_THRDY = 0x20;
        constexpr   int TH_MISC_THRDY_OFFSET = 5;
        constexpr   int TH_MISC_THRDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_CALBUSRST_WE = 0x10;
        constexpr   int TH_MISC_CALBUSRST_WE_OFFSET = 4;
        constexpr   int TH_MISC_CALBUSRST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_CALBUSRST = 0x8;
        constexpr   int TH_MISC_CALBUSRST_OFFSET = 3;
        constexpr   int TH_MISC_CALBUSRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_HV_AUTHZD = 0x4;
        constexpr   int TH_MISC_HV_AUTHZD_OFFSET = 2;
        constexpr   int TH_MISC_HV_AUTHZD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_CLK_SEL = 0x2;
        constexpr   int TH_MISC_CLK_SEL_OFFSET = 1;
        constexpr   int TH_MISC_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_MISC_DUT_ON = 0x1;
        constexpr   int TH_MISC_DUT_ON_OFFSET = 0;
        constexpr   int TH_MISC_DUT_ON_RESET = 0x0;
        // Definitions for THC_Page1_THC_P1::TH_CLKDCSYNC
        constexpr  XDB::REG_ADDR_TYPE TH_CLKDCSYNC = 0x114;
        constexpr   XDB::REG_MASK_TYPE TH_CLKDCSYNC_CNT = 0xffff;
        constexpr   int TH_CLKDCSYNC_CNT_OFFSET = 0;
        constexpr   int TH_CLKDCSYNC_CNT_RESET = 0x140;
        // Definitions for THC_Page1_THC_P1::TH_SPI
        constexpr  XDB::REG_ADDR_TYPE TH_SPI = 0x118;
        constexpr   XDB::REG_MASK_TYPE TH_SPI_EEACC_WE = 0x2000000;
        constexpr   int TH_SPI_EEACC_WE_OFFSET = 25;
        constexpr   int TH_SPI_EEACC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_SPI_EEACC = 0x1000000;
        constexpr   int TH_SPI_EEACC_OFFSET = 24;
        constexpr   int TH_SPI_EEACC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_SPI_INTRN_WE = 0x400000;
        constexpr   int TH_SPI_INTRN_WE_OFFSET = 22;
        constexpr   int TH_SPI_INTRN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_SPI_INTRN = 0x200000;
        constexpr   int TH_SPI_INTRN_OFFSET = 21;
        constexpr   int TH_SPI_INTRN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_SPI_SLOT_WE = 0x100000;
        constexpr   int TH_SPI_SLOT_WE_OFFSET = 20;
        constexpr   int TH_SPI_SLOT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_SPI_SLOT = 0xfffff;
        constexpr   int TH_SPI_SLOT_OFFSET = 0;
        constexpr   int TH_SPI_SLOT_RESET = 0x0;
        // Definitions for THC_Page1_THC_P1::TH_EVNT
        constexpr  XDB::REG_ADDR_TYPE TH_EVNT = 0x11c;
        constexpr   XDB::REG_MASK_TYPE TH_EVNT_REQ_WE = 0x80000000;
        constexpr   int TH_EVNT_REQ_WE_OFFSET = 31;
        constexpr   int TH_EVNT_REQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVNT_REQ = 0x70000000;
        constexpr   int TH_EVNT_REQ_OFFSET = 28;
        constexpr   int TH_EVNT_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVNT_CLR_WE = 0x8000000;
        constexpr   int TH_EVNT_CLR_WE_OFFSET = 27;
        constexpr   int TH_EVNT_CLR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVNT_CLR = 0x7000000;
        constexpr   int TH_EVNT_CLR_OFFSET = 24;
        constexpr   int TH_EVNT_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVNT_CNT2 = 0xff0000;
        constexpr   int TH_EVNT_CNT2_OFFSET = 16;
        constexpr   int TH_EVNT_CNT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVNT_CNT1 = 0xff00;
        constexpr   int TH_EVNT_CNT1_OFFSET = 8;
        constexpr   int TH_EVNT_CNT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVNT_CNT0 = 0xff;
        constexpr   int TH_EVNT_CNT0_OFFSET = 0;
        constexpr   int TH_EVNT_CNT0_RESET = 0x0;
      // End Module THC_Page1
      // Begin Module THC_Page2
        // Definitions for THC_Page2_THC_P2::TH_FAN_PER
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_PER = 0x200;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_PER_DAT = 0xffff;
        constexpr   int TH_FAN_PER_DAT_OFFSET = 0;
        constexpr   int TH_FAN_PER_DAT_RESET = 0x100;
        // Definitions for THC_Page2_THC_P2::TH_FAN_LIMLO
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_LIMLO = 0x204;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_LIMLO_DAT = 0xffff;
        constexpr   int TH_FAN_LIMLO_DAT_OFFSET = 0;
        constexpr   int TH_FAN_LIMLO_DAT_RESET = 0x1c;
        // Definitions for THC_Page2_THC_P2::TH_FAN_DELTA
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_DELTA = 0x208;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_DELTA_DAT = 0xffff;
        constexpr   int TH_FAN_DELTA_DAT_OFFSET = 0;
        constexpr   int TH_FAN_DELTA_DAT_RESET = 0xa;
        // Definitions for THC_Page2_THC_P2::TH_FAN_SOAK
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_SOAK = 0x20c;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_SOAK_DAT = 0xffff;
        constexpr   int TH_FAN_SOAK_DAT_OFFSET = 0;
        constexpr   int TH_FAN_SOAK_DAT_RESET = 0x5a;
        // Definitions for THC_Page2_THC_P2::TH_FAN_DELAY
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_DELAY = 0x210;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_DELAY_DAT = 0xffff;
        constexpr   int TH_FAN_DELAY_DAT_OFFSET = 0;
        constexpr   int TH_FAN_DELAY_DAT_RESET = 0x7;
        // Definitions for THC_Page2_THC_P2::TH_FAN_CSR
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_CSR = 0x214;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_RSTFAIL = 0x80000000;
        constexpr   int TH_FAN_CSR_RSTFAIL_OFFSET = 31;
        constexpr   int TH_FAN_CSR_RSTFAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL9 = 0x40000000;
        constexpr   int TH_FAN_CSR_TFAIL9_OFFSET = 30;
        constexpr   int TH_FAN_CSR_TFAIL9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL8 = 0x20000000;
        constexpr   int TH_FAN_CSR_TFAIL8_OFFSET = 29;
        constexpr   int TH_FAN_CSR_TFAIL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL7 = 0x10000000;
        constexpr   int TH_FAN_CSR_TFAIL7_OFFSET = 28;
        constexpr   int TH_FAN_CSR_TFAIL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL6 = 0x8000000;
        constexpr   int TH_FAN_CSR_TFAIL6_OFFSET = 27;
        constexpr   int TH_FAN_CSR_TFAIL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL5 = 0x4000000;
        constexpr   int TH_FAN_CSR_TFAIL5_OFFSET = 26;
        constexpr   int TH_FAN_CSR_TFAIL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL4 = 0x2000000;
        constexpr   int TH_FAN_CSR_TFAIL4_OFFSET = 25;
        constexpr   int TH_FAN_CSR_TFAIL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL3 = 0x1000000;
        constexpr   int TH_FAN_CSR_TFAIL3_OFFSET = 24;
        constexpr   int TH_FAN_CSR_TFAIL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL2 = 0x800000;
        constexpr   int TH_FAN_CSR_TFAIL2_OFFSET = 23;
        constexpr   int TH_FAN_CSR_TFAIL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL1 = 0x400000;
        constexpr   int TH_FAN_CSR_TFAIL1_OFFSET = 22;
        constexpr   int TH_FAN_CSR_TFAIL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TFAIL0 = 0x200000;
        constexpr   int TH_FAN_CSR_TFAIL0_OFFSET = 21;
        constexpr   int TH_FAN_CSR_TFAIL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_FFAIL = 0x100000;
        constexpr   int TH_FAN_CSR_FFAIL_OFFSET = 20;
        constexpr   int TH_FAN_CSR_FFAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_TI2CF = 0x80000;
        constexpr   int TH_FAN_CSR_TI2CF_OFFSET = 19;
        constexpr   int TH_FAN_CSR_TI2CF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_SOVR_WE = 0x40000;
        constexpr   int TH_FAN_CSR_SOVR_WE_OFFSET = 18;
        constexpr   int TH_FAN_CSR_SOVR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_SOVR = 0x20000;
        constexpr   int TH_FAN_CSR_SOVR_OFFSET = 17;
        constexpr   int TH_FAN_CSR_SOVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_PWVAL_WE = 0x10000;
        constexpr   int TH_FAN_CSR_PWVAL_WE_OFFSET = 16;
        constexpr   int TH_FAN_CSR_PWVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_CSR_PWVAL = 0xffff;
        constexpr   int TH_FAN_CSR_PWVAL_OFFSET = 0;
        constexpr   int TH_FAN_CSR_PWVAL_RESET = 0x58;
        // Definitions for THC_Page2_THC_P2::TH_FAN_TACHV
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_TACHV = 0x218;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHV_EN = 0x80000000;
        constexpr   int TH_FAN_TACHV_EN_OFFSET = 31;
        constexpr   int TH_FAN_TACHV_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHV_REQ_RPM_WE = 0x80000;
        constexpr   int TH_FAN_TACHV_REQ_RPM_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHV_REQ_RPM = 0x70000;
        constexpr   int TH_FAN_TACHV_REQ_RPM_OFFSET = 16;
        constexpr   int TH_FAN_TACHV_REQ_RPM_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHV_DAT = 0xffff;
        constexpr   int TH_FAN_TACHV_DAT_OFFSET = 0;
        constexpr   int TH_FAN_TACHV_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_FAN_TACHCALC
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_TACHCALC = 0x21c;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHCALC_MAX = 0xffff0000;
        constexpr   int TH_FAN_TACHCALC_MAX_OFFSET = 16;
        constexpr   int TH_FAN_TACHCALC_MAX_RESET = 0x10d;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHCALC_MIN = 0xffff;
        constexpr   int TH_FAN_TACHCALC_MIN_OFFSET = 0;
        constexpr   int TH_FAN_TACHCALC_MIN_RESET = 0x8a;
        // Definitions for THC_Page2_THC_P2::TH_FAN_TACHMEM
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_TACHMEM = 0x220;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHMEM_WR = 0x2000000;
        constexpr   int TH_FAN_TACHMEM_WR_OFFSET = 25;
        constexpr   int TH_FAN_TACHMEM_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHMEM_ADR_WE = 0x1000000;
        constexpr   int TH_FAN_TACHMEM_ADR_WE_OFFSET = 24;
        constexpr   int TH_FAN_TACHMEM_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHMEM_ADR = 0xf00000;
        constexpr   int TH_FAN_TACHMEM_ADR_OFFSET = 20;
        constexpr   int TH_FAN_TACHMEM_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHMEM_DATH_WE = 0x80000;
        constexpr   int TH_FAN_TACHMEM_DATH_WE_OFFSET = 19;
        constexpr   int TH_FAN_TACHMEM_DATH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHMEM_DATH = 0x7fc00;
        constexpr   int TH_FAN_TACHMEM_DATH_OFFSET = 10;
        constexpr   int TH_FAN_TACHMEM_DATH_RESET = 0xbe;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHMEM_DATL_WE = 0x200;
        constexpr   int TH_FAN_TACHMEM_DATL_WE_OFFSET = 9;
        constexpr   int TH_FAN_TACHMEM_DATL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHMEM_DATL = 0x1ff;
        constexpr   int TH_FAN_TACHMEM_DATL_OFFSET = 0;
        constexpr   int TH_FAN_TACHMEM_DATL_RESET = 0x60;
        // Definitions for THC_Page2_THC_P2::TH_AIR_LIMHI
        constexpr  XDB::REG_ADDR_TYPE TH_AIR_LIMHI = 0x224;
        constexpr   XDB::REG_MASK_TYPE TH_AIR_LIMHI_DAT = 0xffff;
        constexpr   int TH_AIR_LIMHI_DAT_OFFSET = 0;
        constexpr   int TH_AIR_LIMHI_DAT_RESET = 0x158;
        // Definitions for THC_Page2_THC_P2::TH_AIR_LIMLO
        constexpr  XDB::REG_ADDR_TYPE TH_AIR_LIMLO = 0x228;
        constexpr   XDB::REG_MASK_TYPE TH_AIR_LIMLO_DAT = 0xffff;
        constexpr   int TH_AIR_LIMLO_DAT_OFFSET = 0;
        constexpr   int TH_AIR_LIMLO_DAT_RESET = 0x150;
        // Definitions for THC_Page2_THC_P2::TH_AIR_KILL
        constexpr  XDB::REG_ADDR_TYPE TH_AIR_KILL = 0x22c;
        constexpr   XDB::REG_MASK_TYPE TH_AIR_KILL_DAT = 0xffff;
        constexpr   int TH_AIR_KILL_DAT_OFFSET = 0;
        constexpr   int TH_AIR_KILL_DAT_RESET = 0x1d0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP9
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP9 = 0x230;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP9_DAT = 0xffff;
        constexpr   int TH_AIRTMP9_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP9_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP8
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP8 = 0x234;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP8_DAT = 0xffff;
        constexpr   int TH_AIRTMP8_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP8_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP7
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP7 = 0x238;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP7_DAT = 0xffff;
        constexpr   int TH_AIRTMP7_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP7_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP6
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP6 = 0x23c;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP6_DAT = 0xffff;
        constexpr   int TH_AIRTMP6_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP6_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP5
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP5 = 0x240;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP5_DAT = 0xffff;
        constexpr   int TH_AIRTMP5_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP5_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP4
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP4 = 0x244;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP4_DAT = 0xffff;
        constexpr   int TH_AIRTMP4_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP4_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP3
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP3 = 0x248;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP3_DAT = 0xffff;
        constexpr   int TH_AIRTMP3_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP3_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP2
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP2 = 0x24c;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP2_DAT = 0xffff;
        constexpr   int TH_AIRTMP2_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP2_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP1
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP1 = 0x250;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP1_DAT = 0xffff;
        constexpr   int TH_AIRTMP1_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP1_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_AIRTMP0
        constexpr  XDB::REG_ADDR_TYPE TH_AIRTMP0 = 0x254;
        constexpr   XDB::REG_MASK_TYPE TH_AIRTMP0_DAT = 0xffff;
        constexpr   int TH_AIRTMP0_DAT_OFFSET = 0;
        constexpr   int TH_AIRTMP0_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_48SHTDWN
        constexpr  XDB::REG_ADDR_TYPE TH_48SHTDWN = 0x258;
        constexpr   XDB::REG_MASK_TYPE TH_48SHTDWN_KILL = 0xffffffff;
        constexpr   int TH_48SHTDWN_KILL_OFFSET = 0;
        constexpr   int TH_48SHTDWN_KILL_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_DCV
        constexpr  XDB::REG_ADDR_TYPE TH_DCV = 0x25c;
        constexpr   XDB::REG_MASK_TYPE TH_DCV_ON_WE = 0x2;
        constexpr   int TH_DCV_ON_WE_OFFSET = 1;
        constexpr   int TH_DCV_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DCV_ON = 0x1;
        constexpr   int TH_DCV_ON_OFFSET = 0;
        constexpr   int TH_DCV_ON_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_I2CFAILCNT
        constexpr  XDB::REG_ADDR_TYPE TH_I2CFAILCNT = 0x260;
        constexpr   XDB::REG_MASK_TYPE TH_I2CFAILCNT_DAT = 0xffffffff;
        constexpr   int TH_I2CFAILCNT_DAT_OFFSET = 0;
        constexpr   int TH_I2CFAILCNT_DAT_RESET = 0x0;
        // Definitions for THC_Page2_THC_P2::TH_FAN_TACHVI
        constexpr  XDB::REG_ADDR_TYPE TH_FAN_TACHVI = 0x264;
        constexpr   XDB::REG_MASK_TYPE TH_FAN_TACHVI_DAT = 0xffff;
        constexpr   int TH_FAN_TACHVI_DAT_OFFSET = 0;
        constexpr   int TH_FAN_TACHVI_DAT_RESET = 0x0;
      // End Module THC_Page2
      // Begin Module THC_Page3
        // Definitions for THC_Page3_THC_P3::DDSCSR
        constexpr  XDB::REG_ADDR_TYPE DDSCSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE DDSCSR_BSYI = 0x400;
        constexpr   int DDSCSR_BSYI_OFFSET = 10;
        constexpr   int DDSCSR_BSYI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSCSR_BSYM = 0x200;
        constexpr   int DDSCSR_BSYM_OFFSET = 9;
        constexpr   int DDSCSR_BSYM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSCSR_BSYR = 0x100;
        constexpr   int DDSCSR_BSYR_OFFSET = 8;
        constexpr   int DDSCSR_BSYR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSCSR_RST = 0x10;
        constexpr   int DDSCSR_RST_OFFSET = 4;
        constexpr   int DDSCSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSCSR_EN_WE = 0x4;
        constexpr   int DDSCSR_EN_WE_OFFSET = 2;
        constexpr   int DDSCSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSCSR_EN = 0x2;
        constexpr   int DDSCSR_EN_OFFSET = 1;
        constexpr   int DDSCSR_EN_RESET = 0x0;
        // Definitions for THC_Page3_THC_P3::DDSINST
        constexpr  XDB::REG_ADDR_TYPE DDSINST = 0x304;
        constexpr   XDB::REG_MASK_TYPE DDSINST_SEL_WE = 0x800;
        constexpr   int DDSINST_SEL_WE_OFFSET = 11;
        constexpr   int DDSINST_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSINST_SEL = 0x200;
        constexpr   int DDSINST_SEL_OFFSET = 9;
        constexpr   int DDSINST_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSINST_INST_WE = 0x100;
        constexpr   int DDSINST_INST_WE_OFFSET = 8;
        constexpr   int DDSINST_INST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSINST_RW = 0x80;
        constexpr   int DDSINST_RW_OFFSET = 7;
        constexpr   int DDSINST_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDSINST_INST = 0x7f;
        constexpr   int DDSINST_INST_OFFSET = 0;
        constexpr   int DDSINST_INST_RESET = 0x0;
        // Definitions for THC_Page3_THC_P3::DDSDAT0
        constexpr  XDB::REG_ADDR_TYPE DDSDAT0 = 0x308;
        constexpr   XDB::REG_MASK_TYPE DDSDAT0_DAT = 0xffffffff;
        constexpr   int DDSDAT0_DAT_OFFSET = 0;
        constexpr   int DDSDAT0_DAT_RESET = 0x0;
        // Definitions for THC_Page3_THC_P3::DDSDAT1
        constexpr  XDB::REG_ADDR_TYPE DDSDAT1 = 0x30c;
        constexpr   XDB::REG_MASK_TYPE DDSDAT1_DAT = 0xffffffff;
        constexpr   int DDSDAT1_DAT_OFFSET = 0;
        constexpr   int DDSDAT1_DAT_RESET = 0x0;
        // Definitions for THC_Page3_THC_P3::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0x310;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_BUSY = 0x80000000;
        constexpr   int I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SM = 0xf000000;
        constexpr   int I2C_CSR_SM_OFFSET = 24;
        constexpr   int I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_COL_ERR = 0x200000;
        constexpr   int I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_ERR = 0x40000;
        constexpr   int I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_WR_ERR = 0x10000;
        constexpr   int I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY = 0x300;
        constexpr   int I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RST = 0x80;
        constexpr   int I2C_CSR_RST_OFFSET = 7;
        constexpr   int I2C_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT_WE = 0x40;
        constexpr   int I2C_CSR_PORT_WE_OFFSET = 6;
        constexpr   int I2C_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT = 0x30;
        constexpr   int I2C_CSR_PORT_OFFSET = 4;
        constexpr   int I2C_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED_WE = 0x4;
        constexpr   int I2C_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int I2C_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED = 0x3;
        constexpr   int I2C_CSR_SPEED_OFFSET = 0;
        constexpr   int I2C_CSR_SPEED_RESET = 0x0;
        // Definitions for THC_Page3_THC_P3::I2C_WR
        constexpr  XDB::REG_ADDR_TYPE I2C_WR = 0x314;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_RD_RST = 0x20000000;
        constexpr   int I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_START = 0x10000000;
        constexpr   int I2C_WR_START_OFFSET = 28;
        constexpr   int I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_STOP = 0x8000000;
        constexpr   int I2C_WR_STOP_OFFSET = 27;
        constexpr   int I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_MODE = 0x4000000;
        constexpr   int I2C_WR_MODE_OFFSET = 26;
        constexpr   int I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE2 = 0xff0000;
        constexpr   int I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE1 = 0xff00;
        constexpr   int I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE0 = 0xff;
        constexpr   int I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for THC_Page3_THC_P3::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x318;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
      // End Module THC_Page3
      // Begin Module THC_Page4
        // Definitions for THC_Page4_THC_P4::TH_DC_CSR
        constexpr  XDB::REG_ADDR_TYPE TH_DC_CSR = 0x400;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_BSY_DAC = 0x80000000;
        constexpr   int TH_DC_CSR_BSY_DAC_OFFSET = 31;
        constexpr   int TH_DC_CSR_BSY_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_BSY_ADC = 0x40000000;
        constexpr   int TH_DC_CSR_BSY_ADC_OFFSET = 30;
        constexpr   int TH_DC_CSR_BSY_ADC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_BSY_NSQ = 0x20000000;
        constexpr   int TH_DC_CSR_BSY_NSQ_OFFSET = 29;
        constexpr   int TH_DC_CSR_BSY_NSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_BSY_SEQ0 = 0x10000000;
        constexpr   int TH_DC_CSR_BSY_SEQ0_OFFSET = 28;
        constexpr   int TH_DC_CSR_BSY_SEQ0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_BSY_SEQ1 = 0x8000000;
        constexpr   int TH_DC_CSR_BSY_SEQ1_OFFSET = 27;
        constexpr   int TH_DC_CSR_BSY_SEQ1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_BSY_SEQ2 = 0x4000000;
        constexpr   int TH_DC_CSR_BSY_SEQ2_OFFSET = 26;
        constexpr   int TH_DC_CSR_BSY_SEQ2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_BSY_SEQ3 = 0x2000000;
        constexpr   int TH_DC_CSR_BSY_SEQ3_OFFSET = 25;
        constexpr   int TH_DC_CSR_BSY_SEQ3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_BSY_SEQ4 = 0x1000000;
        constexpr   int TH_DC_CSR_BSY_SEQ4_OFFSET = 24;
        constexpr   int TH_DC_CSR_BSY_SEQ4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_SEQERR1 = 0x8000;
        constexpr   int TH_DC_CSR_SEQERR1_OFFSET = 15;
        constexpr   int TH_DC_CSR_SEQERR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_SEQERR2 = 0x4000;
        constexpr   int TH_DC_CSR_SEQERR2_OFFSET = 14;
        constexpr   int TH_DC_CSR_SEQERR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_SEQERR_CLR = 0x2000;
        constexpr   int TH_DC_CSR_SEQERR_CLR_OFFSET = 13;
        constexpr   int TH_DC_CSR_SEQERR_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_NSDEL_WE = 0x80;
        constexpr   int TH_DC_CSR_NSDEL_WE_OFFSET = 7;
        constexpr   int TH_DC_CSR_NSDEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_CSR_NSDEL = 0x7f;
        constexpr   int TH_DC_CSR_NSDEL_OFFSET = 0;
        constexpr   int TH_DC_CSR_NSDEL_RESET = 0x32;
        // Definitions for THC_Page4_THC_P4::TH_DC_DAC
        constexpr  XDB::REG_ADDR_TYPE TH_DC_DAC = 0x404;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DAC_DAT = 0xffff0000;
        constexpr   int TH_DC_DAC_DAT_OFFSET = 16;
        constexpr   int TH_DC_DAC_DAT_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_ADC
        constexpr  XDB::REG_ADDR_TYPE TH_DC_ADC = 0x408;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_CFG_WE = 0x20000000;
        constexpr   int TH_DC_ADC_CFG_WE_OFFSET = 29;
        constexpr   int TH_DC_ADC_CFG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_CFG = 0x10000000;
        constexpr   int TH_DC_ADC_CFG_OFFSET = 28;
        constexpr   int TH_DC_ADC_CFG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_STRT_WE = 0x8000000;
        constexpr   int TH_DC_ADC_STRT_WE_OFFSET = 27;
        constexpr   int TH_DC_ADC_STRT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_STRT = 0x4000000;
        constexpr   int TH_DC_ADC_STRT_OFFSET = 26;
        constexpr   int TH_DC_ADC_STRT_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_RNG_WE = 0x2000000;
        constexpr   int TH_DC_ADC_RNG_WE_OFFSET = 25;
        constexpr   int TH_DC_ADC_RNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_RNG = 0x1800000;
        constexpr   int TH_DC_ADC_RNG_OFFSET = 23;
        constexpr   int TH_DC_ADC_RNG_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_PD_WE = 0x400000;
        constexpr   int TH_DC_ADC_PD_WE_OFFSET = 22;
        constexpr   int TH_DC_ADC_PD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_PD = 0x200000;
        constexpr   int TH_DC_ADC_PD_OFFSET = 21;
        constexpr   int TH_DC_ADC_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_BIN_WE = 0x100000;
        constexpr   int TH_DC_ADC_BIN_WE_OFFSET = 20;
        constexpr   int TH_DC_ADC_BIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_BIN = 0x80000;
        constexpr   int TH_DC_ADC_BIN_OFFSET = 19;
        constexpr   int TH_DC_ADC_BIN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_CVT = 0x20000;
        constexpr   int TH_DC_ADC_CVT_OFFSET = 17;
        constexpr   int TH_DC_ADC_CVT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ADC_DAT = 0xffff;
        constexpr   int TH_DC_ADC_DAT_OFFSET = 0;
        constexpr   int TH_DC_ADC_DAT_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_DMM
        constexpr  XDB::REG_ADDR_TYPE TH_DC_DMM = 0x40c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BLS_DLF_WE = 0x80000;
        constexpr   int TH_DC_DMM_O_BLS_DLF_WE_OFFSET = 19;
        constexpr   int TH_DC_DMM_O_BLS_DLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BLS_DLF = 0x40000;
        constexpr   int TH_DC_DMM_O_BLS_DLF_OFFSET = 18;
        constexpr   int TH_DC_DMM_O_BLS_DLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BHS_DHF_WE = 0x20000;
        constexpr   int TH_DC_DMM_O_BHS_DHF_WE_OFFSET = 17;
        constexpr   int TH_DC_DMM_O_BHS_DHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BHS_DHF = 0x10000;
        constexpr   int TH_DC_DMM_O_BHS_DHF_OFFSET = 16;
        constexpr   int TH_DC_DMM_O_BHS_DHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_R_BHG_DHG_WE = 0x8000;
        constexpr   int TH_DC_DMM_R_BHG_DHG_WE_OFFSET = 15;
        constexpr   int TH_DC_DMM_R_BHG_DHG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_R_BHG_DHG = 0x4000;
        constexpr   int TH_DC_DMM_R_BHG_DHG_OFFSET = 14;
        constexpr   int TH_DC_DMM_R_BHG_DHG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_R_BHF_DHI_WE = 0x2000;
        constexpr   int TH_DC_DMM_R_BHF_DHI_WE_OFFSET = 13;
        constexpr   int TH_DC_DMM_R_BHF_DHI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_R_BHF_DHI = 0x1000;
        constexpr   int TH_DC_DMM_R_BHF_DHI_OFFSET = 12;
        constexpr   int TH_DC_DMM_R_BHF_DHI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BLF_DLF_WE = 0x800;
        constexpr   int TH_DC_DMM_O_BLF_DLF_WE_OFFSET = 11;
        constexpr   int TH_DC_DMM_O_BLF_DLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BLF_DLF = 0x400;
        constexpr   int TH_DC_DMM_O_BLF_DLF_OFFSET = 10;
        constexpr   int TH_DC_DMM_O_BLF_DLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BHF_DHF_WE = 0x200;
        constexpr   int TH_DC_DMM_O_BHF_DHF_WE_OFFSET = 9;
        constexpr   int TH_DC_DMM_O_BHF_DHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BHF_DHF = 0x100;
        constexpr   int TH_DC_DMM_O_BHF_DHF_OFFSET = 8;
        constexpr   int TH_DC_DMM_O_BHF_DHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_R_BLF_DLF_WE = 0x80;
        constexpr   int TH_DC_DMM_R_BLF_DLF_WE_OFFSET = 7;
        constexpr   int TH_DC_DMM_R_BLF_DLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_R_BLF_DLF = 0x40;
        constexpr   int TH_DC_DMM_R_BLF_DLF_OFFSET = 6;
        constexpr   int TH_DC_DMM_R_BLF_DLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_R_BHF_DHF_WE = 0x20;
        constexpr   int TH_DC_DMM_R_BHF_DHF_WE_OFFSET = 5;
        constexpr   int TH_DC_DMM_R_BHF_DHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_R_BHF_DHF = 0x10;
        constexpr   int TH_DC_DMM_R_BHF_DHF_OFFSET = 4;
        constexpr   int TH_DC_DMM_R_BHF_DHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BLS_DLS_WE = 0x8;
        constexpr   int TH_DC_DMM_O_BLS_DLS_WE_OFFSET = 3;
        constexpr   int TH_DC_DMM_O_BLS_DLS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BLS_DLS = 0x4;
        constexpr   int TH_DC_DMM_O_BLS_DLS_OFFSET = 2;
        constexpr   int TH_DC_DMM_O_BLS_DLS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BHS_DHS_WE = 0x2;
        constexpr   int TH_DC_DMM_O_BHS_DHS_WE_OFFSET = 1;
        constexpr   int TH_DC_DMM_O_BHS_DHS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_DMM_O_BHS_DHS = 0x1;
        constexpr   int TH_DC_DMM_O_BHS_DHS_OFFSET = 0;
        constexpr   int TH_DC_DMM_O_BHS_DHS_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_GLBL
        constexpr  XDB::REG_ADDR_TYPE TH_DC_GLBL = 0x410;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHF_200K_WE = 0x20000;
        constexpr   int TH_DC_GLBL_R_BHF_200K_WE_OFFSET = 17;
        constexpr   int TH_DC_GLBL_R_BHF_200K_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHF_200K = 0x10000;
        constexpr   int TH_DC_GLBL_R_BHF_200K_OFFSET = 16;
        constexpr   int TH_DC_GLBL_R_BHF_200K_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHF_20K_WE = 0x8000;
        constexpr   int TH_DC_GLBL_R_BHF_20K_WE_OFFSET = 15;
        constexpr   int TH_DC_GLBL_R_BHF_20K_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHF_20K = 0x4000;
        constexpr   int TH_DC_GLBL_R_BHF_20K_OFFSET = 14;
        constexpr   int TH_DC_GLBL_R_BHF_20K_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BLS_BLF_WE = 0x2000;
        constexpr   int TH_DC_GLBL_R_BLS_BLF_WE_OFFSET = 13;
        constexpr   int TH_DC_GLBL_R_BLS_BLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BLS_BLF = 0x1000;
        constexpr   int TH_DC_GLBL_R_BLS_BLF_OFFSET = 12;
        constexpr   int TH_DC_GLBL_R_BLS_BLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHS_BHF_WE = 0x800;
        constexpr   int TH_DC_GLBL_R_BHS_BHF_WE_OFFSET = 11;
        constexpr   int TH_DC_GLBL_R_BHS_BHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHS_BHF = 0x400;
        constexpr   int TH_DC_GLBL_R_BHS_BHF_OFFSET = 10;
        constexpr   int TH_DC_GLBL_R_BHS_BHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_O_BHF_BLF_WE = 0x200;
        constexpr   int TH_DC_GLBL_O_BHF_BLF_WE_OFFSET = 9;
        constexpr   int TH_DC_GLBL_O_BHF_BLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_O_BHF_BLF = 0x100;
        constexpr   int TH_DC_GLBL_O_BHF_BLF_OFFSET = 8;
        constexpr   int TH_DC_GLBL_O_BHF_BLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHF_BLF_WE = 0x80;
        constexpr   int TH_DC_GLBL_R_BHF_BLF_WE_OFFSET = 7;
        constexpr   int TH_DC_GLBL_R_BHF_BLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHF_BLF = 0x40;
        constexpr   int TH_DC_GLBL_R_BHF_BLF_OFFSET = 6;
        constexpr   int TH_DC_GLBL_R_BHF_BLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHG_GND_WE = 0x20;
        constexpr   int TH_DC_GLBL_R_BHG_GND_WE_OFFSET = 5;
        constexpr   int TH_DC_GLBL_R_BHG_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BHG_GND = 0x10;
        constexpr   int TH_DC_GLBL_R_BHG_GND_OFFSET = 4;
        constexpr   int TH_DC_GLBL_R_BHG_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BLS_GND_WE = 0x8;
        constexpr   int TH_DC_GLBL_R_BLS_GND_WE_OFFSET = 3;
        constexpr   int TH_DC_GLBL_R_BLS_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BLS_GND = 0x4;
        constexpr   int TH_DC_GLBL_R_BLS_GND_OFFSET = 2;
        constexpr   int TH_DC_GLBL_R_BLS_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BLF_GND_WE = 0x2;
        constexpr   int TH_DC_GLBL_R_BLF_GND_WE_OFFSET = 1;
        constexpr   int TH_DC_GLBL_R_BLF_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_GLBL_R_BLF_GND = 0x1;
        constexpr   int TH_DC_GLBL_R_BLF_GND_OFFSET = 0;
        constexpr   int TH_DC_GLBL_R_BLF_GND_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_ABUS
        constexpr  XDB::REG_ADDR_TYPE TH_DC_ABUS = 0x414;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BAB4_DAB4_WE = 0x80000;
        constexpr   int TH_DC_ABUS_R_BAB4_DAB4_WE_OFFSET = 19;
        constexpr   int TH_DC_ABUS_R_BAB4_DAB4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BAB4_DAB4 = 0x40000;
        constexpr   int TH_DC_ABUS_R_BAB4_DAB4_OFFSET = 18;
        constexpr   int TH_DC_ABUS_R_BAB4_DAB4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BAB3_DAB3_WE = 0x20000;
        constexpr   int TH_DC_ABUS_R_BAB3_DAB3_WE_OFFSET = 17;
        constexpr   int TH_DC_ABUS_R_BAB3_DAB3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BAB3_DAB3 = 0x10000;
        constexpr   int TH_DC_ABUS_R_BAB3_DAB3_OFFSET = 16;
        constexpr   int TH_DC_ABUS_R_BAB3_DAB3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BAB2_DAB2_WE = 0x8000;
        constexpr   int TH_DC_ABUS_R_BAB2_DAB2_WE_OFFSET = 15;
        constexpr   int TH_DC_ABUS_R_BAB2_DAB2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BAB2_DAB2 = 0x4000;
        constexpr   int TH_DC_ABUS_R_BAB2_DAB2_OFFSET = 14;
        constexpr   int TH_DC_ABUS_R_BAB2_DAB2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BAB1_DAB1_WE = 0x2000;
        constexpr   int TH_DC_ABUS_R_BAB1_DAB1_WE_OFFSET = 13;
        constexpr   int TH_DC_ABUS_R_BAB1_DAB1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BAB1_DAB1 = 0x1000;
        constexpr   int TH_DC_ABUS_R_BAB1_DAB1_OFFSET = 12;
        constexpr   int TH_DC_ABUS_R_BAB1_DAB1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BHS_BAB4_WE = 0x800;
        constexpr   int TH_DC_ABUS_R_BHS_BAB4_WE_OFFSET = 11;
        constexpr   int TH_DC_ABUS_R_BHS_BAB4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BHS_BAB4 = 0x400;
        constexpr   int TH_DC_ABUS_R_BHS_BAB4_OFFSET = 10;
        constexpr   int TH_DC_ABUS_R_BHS_BAB4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BHF_BAB3_WE = 0x200;
        constexpr   int TH_DC_ABUS_R_BHF_BAB3_WE_OFFSET = 9;
        constexpr   int TH_DC_ABUS_R_BHF_BAB3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BHF_BAB3 = 0x100;
        constexpr   int TH_DC_ABUS_R_BHF_BAB3_OFFSET = 8;
        constexpr   int TH_DC_ABUS_R_BHF_BAB3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BLS_BAB2_WE = 0x80;
        constexpr   int TH_DC_ABUS_R_BLS_BAB2_WE_OFFSET = 7;
        constexpr   int TH_DC_ABUS_R_BLS_BAB2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BLS_BAB2 = 0x40;
        constexpr   int TH_DC_ABUS_R_BLS_BAB2_OFFSET = 6;
        constexpr   int TH_DC_ABUS_R_BLS_BAB2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BHS_BAB2_WE = 0x20;
        constexpr   int TH_DC_ABUS_R_BHS_BAB2_WE_OFFSET = 5;
        constexpr   int TH_DC_ABUS_R_BHS_BAB2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BHS_BAB2 = 0x10;
        constexpr   int TH_DC_ABUS_R_BHS_BAB2_OFFSET = 4;
        constexpr   int TH_DC_ABUS_R_BHS_BAB2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BHF_BAB1_WE = 0x8;
        constexpr   int TH_DC_ABUS_R_BHF_BAB1_WE_OFFSET = 3;
        constexpr   int TH_DC_ABUS_R_BHF_BAB1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BHF_BAB1 = 0x4;
        constexpr   int TH_DC_ABUS_R_BHF_BAB1_OFFSET = 2;
        constexpr   int TH_DC_ABUS_R_BHF_BAB1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BLF_BAB1_WE = 0x2;
        constexpr   int TH_DC_ABUS_R_BLF_BAB1_WE_OFFSET = 1;
        constexpr   int TH_DC_ABUS_R_BLF_BAB1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ABUS_R_BLF_BAB1 = 0x1;
        constexpr   int TH_DC_ABUS_R_BLF_BAB1_OFFSET = 0;
        constexpr   int TH_DC_ABUS_R_BLF_BAB1_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_VSRC
        constexpr  XDB::REG_ADDR_TYPE TH_DC_VSRC = 0x418;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_S_VPOLARITY_WE = 0x8000;
        constexpr   int TH_DC_VSRC_S_VPOLARITY_WE_OFFSET = 15;
        constexpr   int TH_DC_VSRC_S_VPOLARITY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_S_VPOLARITY = 0x4000;
        constexpr   int TH_DC_VSRC_S_VPOLARITY_OFFSET = 14;
        constexpr   int TH_DC_VSRC_S_VPOLARITY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_R_VLF_GND_WE = 0x2000;
        constexpr   int TH_DC_VSRC_R_VLF_GND_WE_OFFSET = 13;
        constexpr   int TH_DC_VSRC_R_VLF_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_R_VLF_GND = 0x1000;
        constexpr   int TH_DC_VSRC_R_VLF_GND_OFFSET = 12;
        constexpr   int TH_DC_VSRC_R_VLF_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_O_VLS_VLF_WE = 0x800;
        constexpr   int TH_DC_VSRC_O_VLS_VLF_WE_OFFSET = 11;
        constexpr   int TH_DC_VSRC_O_VLS_VLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_O_VLS_VLF = 0x400;
        constexpr   int TH_DC_VSRC_O_VLS_VLF_OFFSET = 10;
        constexpr   int TH_DC_VSRC_O_VLS_VLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_R_VLF_BLF_WE = 0x80;
        constexpr   int TH_DC_VSRC_R_VLF_BLF_WE_OFFSET = 7;
        constexpr   int TH_DC_VSRC_R_VLF_BLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_R_VLF_BLF = 0x40;
        constexpr   int TH_DC_VSRC_R_VLF_BLF_OFFSET = 6;
        constexpr   int TH_DC_VSRC_R_VLF_BLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_O_VLS_BLS_WE = 0x8;
        constexpr   int TH_DC_VSRC_O_VLS_BLS_WE_OFFSET = 3;
        constexpr   int TH_DC_VSRC_O_VLS_BLS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VSRC_O_VLS_BLS = 0x4;
        constexpr   int TH_DC_VSRC_O_VLS_BLS_OFFSET = 2;
        constexpr   int TH_DC_VSRC_O_VLS_BLS_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_ISRC
        constexpr  XDB::REG_ADDR_TYPE TH_DC_ISRC = 0x41c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ISRC_O_IHG_BHG_WE = 0x8;
        constexpr   int TH_DC_ISRC_O_IHG_BHG_WE_OFFSET = 3;
        constexpr   int TH_DC_ISRC_O_IHG_BHG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_ISRC_O_IHG_BHG = 0x4;
        constexpr   int TH_DC_ISRC_O_IHG_BHG_OFFSET = 2;
        constexpr   int TH_DC_ISRC_O_IHG_BHG_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_REFR
        constexpr  XDB::REG_ADDR_TYPE TH_DC_REFR = 0x420;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_S_RES_VMTR_WE = 0x8000;
        constexpr   int TH_DC_REFR_S_RES_VMTR_WE_OFFSET = 15;
        constexpr   int TH_DC_REFR_S_RES_VMTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_S_RES_VMTR = 0x4000;
        constexpr   int TH_DC_REFR_S_RES_VMTR_OFFSET = 14;
        constexpr   int TH_DC_REFR_S_RES_VMTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_M_REFR_WE = 0x2000;
        constexpr   int TH_DC_REFR_M_REFR_WE_OFFSET = 13;
        constexpr   int TH_DC_REFR_M_REFR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_M_REFR = 0x1c00;
        constexpr   int TH_DC_REFR_M_REFR_OFFSET = 10;
        constexpr   int TH_DC_REFR_M_REFR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_O_RHG_BHG_WE = 0x200;
        constexpr   int TH_DC_REFR_O_RHG_BHG_WE_OFFSET = 9;
        constexpr   int TH_DC_REFR_O_RHG_BHG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_O_RHG_BHG = 0x100;
        constexpr   int TH_DC_REFR_O_RHG_BHG_OFFSET = 8;
        constexpr   int TH_DC_REFR_O_RHG_BHG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_R_RLF_BLF_WE = 0x80;
        constexpr   int TH_DC_REFR_R_RLF_BLF_WE_OFFSET = 7;
        constexpr   int TH_DC_REFR_R_RLF_BLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_R_RLF_BLF = 0x40;
        constexpr   int TH_DC_REFR_R_RLF_BLF_OFFSET = 6;
        constexpr   int TH_DC_REFR_R_RLF_BLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_R_RHF_BHF_WE = 0x20;
        constexpr   int TH_DC_REFR_R_RHF_BHF_WE_OFFSET = 5;
        constexpr   int TH_DC_REFR_R_RHF_BHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_R_RHF_BHF = 0x10;
        constexpr   int TH_DC_REFR_R_RHF_BHF_OFFSET = 4;
        constexpr   int TH_DC_REFR_R_RHF_BHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_O_RLS_BLS_WE = 0x8;
        constexpr   int TH_DC_REFR_O_RLS_BLS_WE_OFFSET = 3;
        constexpr   int TH_DC_REFR_O_RLS_BLS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_O_RLS_BLS = 0x4;
        constexpr   int TH_DC_REFR_O_RLS_BLS_OFFSET = 2;
        constexpr   int TH_DC_REFR_O_RLS_BLS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_O_RHS_BHS_WE = 0x2;
        constexpr   int TH_DC_REFR_O_RHS_BHS_WE_OFFSET = 1;
        constexpr   int TH_DC_REFR_O_RHS_BHS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_REFR_O_RHS_BHS = 0x1;
        constexpr   int TH_DC_REFR_O_RHS_BHS_OFFSET = 0;
        constexpr   int TH_DC_REFR_O_RHS_BHS_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_VMTR
        constexpr  XDB::REG_ADDR_TYPE TH_DC_VMTR = 0x424;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MHF_BHG_WE = 0x200;
        constexpr   int TH_DC_VMTR_O_MHF_BHG_WE_OFFSET = 9;
        constexpr   int TH_DC_VMTR_O_MHF_BHG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MHF_BHG = 0x100;
        constexpr   int TH_DC_VMTR_O_MHF_BHG_OFFSET = 8;
        constexpr   int TH_DC_VMTR_O_MHF_BHG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MLF_GND_WE = 0x80;
        constexpr   int TH_DC_VMTR_O_MLF_GND_WE_OFFSET = 7;
        constexpr   int TH_DC_VMTR_O_MLF_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MLF_GND = 0x40;
        constexpr   int TH_DC_VMTR_O_MLF_GND_OFFSET = 6;
        constexpr   int TH_DC_VMTR_O_MLF_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MHF_GND_WE = 0x20;
        constexpr   int TH_DC_VMTR_O_MHF_GND_WE_OFFSET = 5;
        constexpr   int TH_DC_VMTR_O_MHF_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MHF_GND = 0x10;
        constexpr   int TH_DC_VMTR_O_MHF_GND_OFFSET = 4;
        constexpr   int TH_DC_VMTR_O_MHF_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MLF_BLF_WE = 0x8;
        constexpr   int TH_DC_VMTR_O_MLF_BLF_WE_OFFSET = 3;
        constexpr   int TH_DC_VMTR_O_MLF_BLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MLF_BLF = 0x4;
        constexpr   int TH_DC_VMTR_O_MLF_BLF_OFFSET = 2;
        constexpr   int TH_DC_VMTR_O_MLF_BLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MHF_BHF_WE = 0x2;
        constexpr   int TH_DC_VMTR_O_MHF_BHF_WE_OFFSET = 1;
        constexpr   int TH_DC_VMTR_O_MHF_BHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_VMTR_O_MHF_BHF = 0x1;
        constexpr   int TH_DC_VMTR_O_MHF_BHF_OFFSET = 0;
        constexpr   int TH_DC_VMTR_O_MHF_BHF_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_S0CSR
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S0CSR = 0x428;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0CSR_DATCUR = 0x3000000;
        constexpr   int TH_DC_S0CSR_DATCUR_OFFSET = 24;
        constexpr   int TH_DC_S0CSR_DATCUR_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0CSR_CFGCUR = 0x300000;
        constexpr   int TH_DC_S0CSR_CFGCUR_OFFSET = 20;
        constexpr   int TH_DC_S0CSR_CFGCUR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0CSR_CFGREQ_WE = 0x4000;
        constexpr   int TH_DC_S0CSR_CFGREQ_WE_OFFSET = 14;
        constexpr   int TH_DC_S0CSR_CFGREQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0CSR_CFGREQ = 0x3000;
        constexpr   int TH_DC_S0CSR_CFGREQ_OFFSET = 12;
        constexpr   int TH_DC_S0CSR_CFGREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0CSR_DATFRC_WE = 0x4;
        constexpr   int TH_DC_S0CSR_DATFRC_WE_OFFSET = 2;
        constexpr   int TH_DC_S0CSR_DATFRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0CSR_DATFRC = 0x3;
        constexpr   int TH_DC_S0CSR_DATFRC_OFFSET = 0;
        constexpr   int TH_DC_S0CSR_DATFRC_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_S0C01
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S0C01 = 0x42c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C01_C01_WE = 0x2000000;
        constexpr   int TH_DC_S0C01_C01_WE_OFFSET = 25;
        constexpr   int TH_DC_S0C01_C01_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C01_C01VAL = 0x1800000;
        constexpr   int TH_DC_S0C01_C01VAL_OFFSET = 23;
        constexpr   int TH_DC_S0C01_C01VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C01_C01DEL = 0x7f0000;
        constexpr   int TH_DC_S0C01_C01DEL_OFFSET = 16;
        constexpr   int TH_DC_S0C01_C01DEL_RESET = 0x64;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C01_C12_WE = 0x200;
        constexpr   int TH_DC_S0C01_C12_WE_OFFSET = 9;
        constexpr   int TH_DC_S0C01_C12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C01_C12VAL = 0x180;
        constexpr   int TH_DC_S0C01_C12VAL_OFFSET = 7;
        constexpr   int TH_DC_S0C01_C12VAL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C01_C12DEL = 0x7f;
        constexpr   int TH_DC_S0C01_C12DEL_OFFSET = 0;
        constexpr   int TH_DC_S0C01_C12DEL_RESET = 0x32;
        // Definitions for THC_Page4_THC_P4::TH_DC_S0C23
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S0C23 = 0x430;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C23_C23_WE = 0x2000000;
        constexpr   int TH_DC_S0C23_C23_WE_OFFSET = 25;
        constexpr   int TH_DC_S0C23_C23_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C23_C23VAL = 0x1800000;
        constexpr   int TH_DC_S0C23_C23VAL_OFFSET = 23;
        constexpr   int TH_DC_S0C23_C23VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C23_C23DEL = 0x7f0000;
        constexpr   int TH_DC_S0C23_C23DEL_OFFSET = 16;
        constexpr   int TH_DC_S0C23_C23DEL_RESET = 0x64;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C23_C30_WE = 0x200;
        constexpr   int TH_DC_S0C23_C30_WE_OFFSET = 9;
        constexpr   int TH_DC_S0C23_C30_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C23_C30VAL = 0x180;
        constexpr   int TH_DC_S0C23_C30VAL_OFFSET = 7;
        constexpr   int TH_DC_S0C23_C30VAL_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S0C23_C30DEL = 0x7f;
        constexpr   int TH_DC_S0C23_C30DEL_OFFSET = 0;
        constexpr   int TH_DC_S0C23_C30DEL_RESET = 0x32;
        // Definitions for THC_Page4_THC_P4::TH_DC_S1CSR
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S1CSR = 0x434;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1CSR_DATCUR = 0x1f000000;
        constexpr   int TH_DC_S1CSR_DATCUR_OFFSET = 24;
        constexpr   int TH_DC_S1CSR_DATCUR_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1CSR_CFGCUR = 0x700000;
        constexpr   int TH_DC_S1CSR_CFGCUR_OFFSET = 20;
        constexpr   int TH_DC_S1CSR_CFGCUR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1CSR_CFGREQ_WE = 0x8000;
        constexpr   int TH_DC_S1CSR_CFGREQ_WE_OFFSET = 15;
        constexpr   int TH_DC_S1CSR_CFGREQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1CSR_CFGREQ = 0x7000;
        constexpr   int TH_DC_S1CSR_CFGREQ_OFFSET = 12;
        constexpr   int TH_DC_S1CSR_CFGREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1CSR_DATFRC_WE = 0x20;
        constexpr   int TH_DC_S1CSR_DATFRC_WE_OFFSET = 5;
        constexpr   int TH_DC_S1CSR_DATFRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1CSR_DATFRC = 0x1f;
        constexpr   int TH_DC_S1CSR_DATFRC_OFFSET = 0;
        constexpr   int TH_DC_S1CSR_DATFRC_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_S1C01
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S1C01 = 0x438;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C01_C01_WE = 0x10000000;
        constexpr   int TH_DC_S1C01_C01_WE_OFFSET = 28;
        constexpr   int TH_DC_S1C01_C01_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C01_C01VAL = 0xf800000;
        constexpr   int TH_DC_S1C01_C01VAL_OFFSET = 23;
        constexpr   int TH_DC_S1C01_C01VAL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C01_C01DEL = 0x7f0000;
        constexpr   int TH_DC_S1C01_C01DEL_OFFSET = 16;
        constexpr   int TH_DC_S1C01_C01DEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C01_C12_WE = 0x1000;
        constexpr   int TH_DC_S1C01_C12_WE_OFFSET = 12;
        constexpr   int TH_DC_S1C01_C12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C01_C12VAL = 0xf80;
        constexpr   int TH_DC_S1C01_C12VAL_OFFSET = 7;
        constexpr   int TH_DC_S1C01_C12VAL_RESET = 0x1d;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C01_C12DEL = 0x7f;
        constexpr   int TH_DC_S1C01_C12DEL_OFFSET = 0;
        constexpr   int TH_DC_S1C01_C12DEL_RESET = 0x32;
        // Definitions for THC_Page4_THC_P4::TH_DC_S1C23
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S1C23 = 0x43c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C23_C23_WE = 0x10000000;
        constexpr   int TH_DC_S1C23_C23_WE_OFFSET = 28;
        constexpr   int TH_DC_S1C23_C23_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C23_C23VAL = 0xf800000;
        constexpr   int TH_DC_S1C23_C23VAL_OFFSET = 23;
        constexpr   int TH_DC_S1C23_C23VAL_RESET = 0x1c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C23_C23DEL = 0x7f0000;
        constexpr   int TH_DC_S1C23_C23DEL_OFFSET = 16;
        constexpr   int TH_DC_S1C23_C23DEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C23_C34_WE = 0x1000;
        constexpr   int TH_DC_S1C23_C34_WE_OFFSET = 12;
        constexpr   int TH_DC_S1C23_C34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C23_C34VAL = 0xf80;
        constexpr   int TH_DC_S1C23_C34VAL_OFFSET = 7;
        constexpr   int TH_DC_S1C23_C34VAL_RESET = 0x1c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C23_C34DEL = 0x7f;
        constexpr   int TH_DC_S1C23_C34DEL_OFFSET = 0;
        constexpr   int TH_DC_S1C23_C34DEL_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_S1C45
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S1C45 = 0x440;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C45_C45_WE = 0x10000000;
        constexpr   int TH_DC_S1C45_C45_WE_OFFSET = 28;
        constexpr   int TH_DC_S1C45_C45_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C45_C45VAL = 0xf800000;
        constexpr   int TH_DC_S1C45_C45VAL_OFFSET = 23;
        constexpr   int TH_DC_S1C45_C45VAL_RESET = 0x1d;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C45_C45DEL = 0x7f0000;
        constexpr   int TH_DC_S1C45_C45DEL_OFFSET = 16;
        constexpr   int TH_DC_S1C45_C45DEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C45_C56_WE = 0x1000;
        constexpr   int TH_DC_S1C45_C56_WE_OFFSET = 12;
        constexpr   int TH_DC_S1C45_C56_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C45_C56VAL = 0xf80;
        constexpr   int TH_DC_S1C45_C56VAL_OFFSET = 7;
        constexpr   int TH_DC_S1C45_C56VAL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C45_C56DEL = 0x7f;
        constexpr   int TH_DC_S1C45_C56DEL_OFFSET = 0;
        constexpr   int TH_DC_S1C45_C56DEL_RESET = 0x32;
        // Definitions for THC_Page4_THC_P4::TH_DC_S1C67
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S1C67 = 0x444;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C67_C67_WE = 0x10000000;
        constexpr   int TH_DC_S1C67_C67_WE_OFFSET = 28;
        constexpr   int TH_DC_S1C67_C67_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C67_C67VAL = 0xf800000;
        constexpr   int TH_DC_S1C67_C67VAL_OFFSET = 23;
        constexpr   int TH_DC_S1C67_C67VAL_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C67_C67DEL = 0x7f0000;
        constexpr   int TH_DC_S1C67_C67DEL_OFFSET = 16;
        constexpr   int TH_DC_S1C67_C67DEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C67_C70_WE = 0x1000;
        constexpr   int TH_DC_S1C67_C70_WE_OFFSET = 12;
        constexpr   int TH_DC_S1C67_C70_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C67_C70VAL = 0xf80;
        constexpr   int TH_DC_S1C67_C70VAL_OFFSET = 7;
        constexpr   int TH_DC_S1C67_C70VAL_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S1C67_C70DEL = 0x7f;
        constexpr   int TH_DC_S1C67_C70DEL_OFFSET = 0;
        constexpr   int TH_DC_S1C67_C70DEL_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_S2CSR
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S2CSR = 0x448;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2CSR_DATCUR = 0x1f000000;
        constexpr   int TH_DC_S2CSR_DATCUR_OFFSET = 24;
        constexpr   int TH_DC_S2CSR_DATCUR_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2CSR_CFGCUR = 0x700000;
        constexpr   int TH_DC_S2CSR_CFGCUR_OFFSET = 20;
        constexpr   int TH_DC_S2CSR_CFGCUR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2CSR_CFGREQ_WE = 0x8000;
        constexpr   int TH_DC_S2CSR_CFGREQ_WE_OFFSET = 15;
        constexpr   int TH_DC_S2CSR_CFGREQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2CSR_CFGREQ = 0x7000;
        constexpr   int TH_DC_S2CSR_CFGREQ_OFFSET = 12;
        constexpr   int TH_DC_S2CSR_CFGREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2CSR_DATFRC_WE = 0x20;
        constexpr   int TH_DC_S2CSR_DATFRC_WE_OFFSET = 5;
        constexpr   int TH_DC_S2CSR_DATFRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2CSR_DATFRC = 0x1f;
        constexpr   int TH_DC_S2CSR_DATFRC_OFFSET = 0;
        constexpr   int TH_DC_S2CSR_DATFRC_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_S2C01
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S2C01 = 0x44c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C01_C01_WE = 0x10000000;
        constexpr   int TH_DC_S2C01_C01_WE_OFFSET = 28;
        constexpr   int TH_DC_S2C01_C01_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C01_C01VAL = 0xf800000;
        constexpr   int TH_DC_S2C01_C01VAL_OFFSET = 23;
        constexpr   int TH_DC_S2C01_C01VAL_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C01_C01DEL = 0x7f0000;
        constexpr   int TH_DC_S2C01_C01DEL_OFFSET = 16;
        constexpr   int TH_DC_S2C01_C01DEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C01_C12_WE = 0x1000;
        constexpr   int TH_DC_S2C01_C12_WE_OFFSET = 12;
        constexpr   int TH_DC_S2C01_C12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C01_C12VAL = 0xf80;
        constexpr   int TH_DC_S2C01_C12VAL_OFFSET = 7;
        constexpr   int TH_DC_S2C01_C12VAL_RESET = 0x11;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C01_C12DEL = 0x7f;
        constexpr   int TH_DC_S2C01_C12DEL_OFFSET = 0;
        constexpr   int TH_DC_S2C01_C12DEL_RESET = 0xa;
        // Definitions for THC_Page4_THC_P4::TH_DC_S2C23
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S2C23 = 0x450;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C23_C23_WE = 0x10000000;
        constexpr   int TH_DC_S2C23_C23_WE_OFFSET = 28;
        constexpr   int TH_DC_S2C23_C23_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C23_C23VAL = 0xf800000;
        constexpr   int TH_DC_S2C23_C23VAL_OFFSET = 23;
        constexpr   int TH_DC_S2C23_C23VAL_RESET = 0x5;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C23_C23DEL = 0x7f0000;
        constexpr   int TH_DC_S2C23_C23DEL_OFFSET = 16;
        constexpr   int TH_DC_S2C23_C23DEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C23_C34_WE = 0x1000;
        constexpr   int TH_DC_S2C23_C34_WE_OFFSET = 12;
        constexpr   int TH_DC_S2C23_C34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C23_C34VAL = 0xf80;
        constexpr   int TH_DC_S2C23_C34VAL_OFFSET = 7;
        constexpr   int TH_DC_S2C23_C34VAL_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C23_C34DEL = 0x7f;
        constexpr   int TH_DC_S2C23_C34DEL_OFFSET = 0;
        constexpr   int TH_DC_S2C23_C34DEL_RESET = 0x1;
        // Definitions for THC_Page4_THC_P4::TH_DC_S2C45
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S2C45 = 0x454;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C45_C45_WE = 0x10000000;
        constexpr   int TH_DC_S2C45_C45_WE_OFFSET = 28;
        constexpr   int TH_DC_S2C45_C45_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C45_C45VAL = 0xf800000;
        constexpr   int TH_DC_S2C45_C45VAL_OFFSET = 23;
        constexpr   int TH_DC_S2C45_C45VAL_RESET = 0x5;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C45_C45DEL = 0x7f0000;
        constexpr   int TH_DC_S2C45_C45DEL_OFFSET = 16;
        constexpr   int TH_DC_S2C45_C45DEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C45_C56_WE = 0x1000;
        constexpr   int TH_DC_S2C45_C56_WE_OFFSET = 12;
        constexpr   int TH_DC_S2C45_C56_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C45_C56VAL = 0xf80;
        constexpr   int TH_DC_S2C45_C56VAL_OFFSET = 7;
        constexpr   int TH_DC_S2C45_C56VAL_RESET = 0x9;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C45_C56DEL = 0x7f;
        constexpr   int TH_DC_S2C45_C56DEL_OFFSET = 0;
        constexpr   int TH_DC_S2C45_C56DEL_RESET = 0xa;
        // Definitions for THC_Page4_THC_P4::TH_DC_S2C67
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S2C67 = 0x458;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C67_C67_WE = 0x10000000;
        constexpr   int TH_DC_S2C67_C67_WE_OFFSET = 28;
        constexpr   int TH_DC_S2C67_C67_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C67_C67VAL = 0xf800000;
        constexpr   int TH_DC_S2C67_C67VAL_OFFSET = 23;
        constexpr   int TH_DC_S2C67_C67VAL_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C67_C67DEL = 0x7f0000;
        constexpr   int TH_DC_S2C67_C67DEL_OFFSET = 16;
        constexpr   int TH_DC_S2C67_C67DEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C67_C70_WE = 0x1000;
        constexpr   int TH_DC_S2C67_C70_WE_OFFSET = 12;
        constexpr   int TH_DC_S2C67_C70_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C67_C70VAL = 0xf80;
        constexpr   int TH_DC_S2C67_C70VAL_OFFSET = 7;
        constexpr   int TH_DC_S2C67_C70VAL_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S2C67_C70DEL = 0x7f;
        constexpr   int TH_DC_S2C67_C70DEL_OFFSET = 0;
        constexpr   int TH_DC_S2C67_C70DEL_RESET = 0x1;
        // Definitions for THC_Page4_THC_P4::TH_DC_S3CSR
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S3CSR = 0x45c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S3CSR_DATCUR = 0xf000000;
        constexpr   int TH_DC_S3CSR_DATCUR_OFFSET = 24;
        constexpr   int TH_DC_S3CSR_DATCUR_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S3CSR_CFGCUR = 0x700000;
        constexpr   int TH_DC_S3CSR_CFGCUR_OFFSET = 20;
        constexpr   int TH_DC_S3CSR_CFGCUR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S3CSR_CFGREQ_WE = 0x8000;
        constexpr   int TH_DC_S3CSR_CFGREQ_WE_OFFSET = 15;
        constexpr   int TH_DC_S3CSR_CFGREQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S3CSR_CFGREQ = 0x7000;
        constexpr   int TH_DC_S3CSR_CFGREQ_OFFSET = 12;
        constexpr   int TH_DC_S3CSR_CFGREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S3CSR_DATFRC_WE = 0x10;
        constexpr   int TH_DC_S3CSR_DATFRC_WE_OFFSET = 4;
        constexpr   int TH_DC_S3CSR_DATFRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S3CSR_DATFRC = 0xf;
        constexpr   int TH_DC_S3CSR_DATFRC_OFFSET = 0;
        constexpr   int TH_DC_S3CSR_DATFRC_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_S3CFG
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S3CFG = 0x460;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S3CFG_C_WE = 0x80;
        constexpr   int TH_DC_S3CFG_C_WE_OFFSET = 7;
        constexpr   int TH_DC_S3CFG_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S3CFG_CDEL = 0x7f;
        constexpr   int TH_DC_S3CFG_CDEL_OFFSET = 0;
        constexpr   int TH_DC_S3CFG_CDEL_RESET = 0x1;
        // Definitions for THC_Page4_THC_P4::TH_DC_S4CSR
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S4CSR = 0x464;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_DATCUR = 0x7000000;
        constexpr   int TH_DC_S4CSR_DATCUR_OFFSET = 24;
        constexpr   int TH_DC_S4CSR_DATCUR_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_CFGCUR = 0x300000;
        constexpr   int TH_DC_S4CSR_CFGCUR_OFFSET = 20;
        constexpr   int TH_DC_S4CSR_CFGCUR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_VHF_BHF_WE = 0x20000;
        constexpr   int TH_DC_S4CSR_VHF_BHF_WE_OFFSET = 17;
        constexpr   int TH_DC_S4CSR_VHF_BHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_VHF_BHF = 0x10000;
        constexpr   int TH_DC_S4CSR_VHF_BHF_OFFSET = 16;
        constexpr   int TH_DC_S4CSR_VHF_BHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_VHS_BHS_WE = 0x8000;
        constexpr   int TH_DC_S4CSR_VHS_BHS_WE_OFFSET = 15;
        constexpr   int TH_DC_S4CSR_VHS_BHS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_VHS_BHS = 0x4000;
        constexpr   int TH_DC_S4CSR_VHS_BHS_OFFSET = 14;
        constexpr   int TH_DC_S4CSR_VHS_BHS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_VHS_VHF_WE = 0x2000;
        constexpr   int TH_DC_S4CSR_VHS_VHF_WE_OFFSET = 13;
        constexpr   int TH_DC_S4CSR_VHS_VHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_VHS_VHF = 0x1000;
        constexpr   int TH_DC_S4CSR_VHS_VHF_OFFSET = 12;
        constexpr   int TH_DC_S4CSR_VHS_VHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_DATFRC_WE = 0x8;
        constexpr   int TH_DC_S4CSR_DATFRC_WE_OFFSET = 3;
        constexpr   int TH_DC_S4CSR_DATFRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4CSR_DATFRC = 0x7;
        constexpr   int TH_DC_S4CSR_DATFRC_OFFSET = 0;
        constexpr   int TH_DC_S4CSR_DATFRC_RESET = 0x0;
        // Definitions for THC_Page4_THC_P4::TH_DC_S4C01
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S4C01 = 0x468;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C01_C01_WE = 0x4000000;
        constexpr   int TH_DC_S4C01_C01_WE_OFFSET = 26;
        constexpr   int TH_DC_S4C01_C01_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C01_C01VAL = 0x3800000;
        constexpr   int TH_DC_S4C01_C01VAL_OFFSET = 23;
        constexpr   int TH_DC_S4C01_C01VAL_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C01_C01DEL = 0x7f0000;
        constexpr   int TH_DC_S4C01_C01DEL_OFFSET = 16;
        constexpr   int TH_DC_S4C01_C01DEL_RESET = 0x32;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C01_C12_WE = 0x400;
        constexpr   int TH_DC_S4C01_C12_WE_OFFSET = 10;
        constexpr   int TH_DC_S4C01_C12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C01_C12VAL = 0x380;
        constexpr   int TH_DC_S4C01_C12VAL_OFFSET = 7;
        constexpr   int TH_DC_S4C01_C12VAL_RESET = 0x6;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C01_C12DEL = 0x7f;
        constexpr   int TH_DC_S4C01_C12DEL_OFFSET = 0;
        constexpr   int TH_DC_S4C01_C12DEL_RESET = 0x32;
        // Definitions for THC_Page4_THC_P4::TH_DC_S4C23
        constexpr  XDB::REG_ADDR_TYPE TH_DC_S4C23 = 0x46c;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C23_C23_WE = 0x4000000;
        constexpr   int TH_DC_S4C23_C23_WE_OFFSET = 26;
        constexpr   int TH_DC_S4C23_C23_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C23_C23VAL = 0x3800000;
        constexpr   int TH_DC_S4C23_C23VAL_OFFSET = 23;
        constexpr   int TH_DC_S4C23_C23VAL_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C23_C23DEL = 0x7f0000;
        constexpr   int TH_DC_S4C23_C23DEL_OFFSET = 16;
        constexpr   int TH_DC_S4C23_C23DEL_RESET = 0x32;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C23_C30_WE = 0x100;
        constexpr   int TH_DC_S4C23_C30_WE_OFFSET = 8;
        constexpr   int TH_DC_S4C23_C30_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C23_C30VAL = 0x80;
        constexpr   int TH_DC_S4C23_C30VAL_OFFSET = 7;
        constexpr   int TH_DC_S4C23_C30VAL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TH_DC_S4C23_C30DEL = 0x7f;
        constexpr   int TH_DC_S4C23_C30DEL_OFFSET = 0;
        constexpr   int TH_DC_S4C23_C30DEL_RESET = 0x32;
      // End Module THC_Page4
      // Begin Module THC_Page5
        // Definitions for THC_Page5_THC_P5::TH_TMU_CSR
        constexpr  XDB::REG_ADDR_TYPE TH_TMU_CSR = 0x500;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_ARMO_WE = 0x4000000;
        constexpr   int TH_TMU_CSR_ARMO_WE_OFFSET = 26;
        constexpr   int TH_TMU_CSR_ARMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_ARMO = 0x2000000;
        constexpr   int TH_TMU_CSR_ARMO_OFFSET = 25;
        constexpr   int TH_TMU_CSR_ARMO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_ARMP = 0x1000000;
        constexpr   int TH_TMU_CSR_ARMP_OFFSET = 24;
        constexpr   int TH_TMU_CSR_ARMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_STOPO_WE = 0x800000;
        constexpr   int TH_TMU_CSR_STOPO_WE_OFFSET = 23;
        constexpr   int TH_TMU_CSR_STOPO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_STOPO = 0x400000;
        constexpr   int TH_TMU_CSR_STOPO_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_STOPP = 0x200000;
        constexpr   int TH_TMU_CSR_STOPP_OFFSET = 21;
        constexpr   int TH_TMU_CSR_STOPP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_STRTO_WE = 0x100000;
        constexpr   int TH_TMU_CSR_STRTO_WE_OFFSET = 20;
        constexpr   int TH_TMU_CSR_STRTO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_STRTO = 0x80000;
        constexpr   int TH_TMU_CSR_STRTO_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_STRTP = 0x40000;
        constexpr   int TH_TMU_CSR_STRTP_OFFSET = 18;
        constexpr   int TH_TMU_CSR_STRTP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_RST_WE = 0x20000;
        constexpr   int TH_TMU_CSR_RST_WE_OFFSET = 17;
        constexpr   int TH_TMU_CSR_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_RST = 0x10000;
        constexpr   int TH_TMU_CSR_RST_OFFSET = 16;
        constexpr   int TH_TMU_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_ARMI = 0x8;
        constexpr   int TH_TMU_CSR_ARMI_OFFSET = 3;
        constexpr   int TH_TMU_CSR_ARMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_STOPI = 0x4;
        constexpr   int TH_TMU_CSR_STOPI_OFFSET = 2;
        constexpr   int TH_TMU_CSR_STOPI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_STRTI = 0x2;
        constexpr   int TH_TMU_CSR_STRTI_OFFSET = 1;
        constexpr   int TH_TMU_CSR_STRTI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_CSR_PRSNT = 0x1;
        constexpr   int TH_TMU_CSR_PRSNT_OFFSET = 0;
        constexpr   int TH_TMU_CSR_PRSNT_RESET = 0x0;
        // Definitions for THC_Page5_THC_P5::TH_TMU_MXCTL
        constexpr  XDB::REG_ADDR_TYPE TH_TMU_MXCTL = 0x504;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_MXCTL_ARM_WE = 0x800000;
        constexpr   int TH_TMU_MXCTL_ARM_WE_OFFSET = 23;
        constexpr   int TH_TMU_MXCTL_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_MXCTL_ARM = 0x7f0000;
        constexpr   int TH_TMU_MXCTL_ARM_OFFSET = 16;
        constexpr   int TH_TMU_MXCTL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_MXCTL_STOP_WE = 0x8000;
        constexpr   int TH_TMU_MXCTL_STOP_WE_OFFSET = 15;
        constexpr   int TH_TMU_MXCTL_STOP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_MXCTL_STOP = 0x7f00;
        constexpr   int TH_TMU_MXCTL_STOP_OFFSET = 8;
        constexpr   int TH_TMU_MXCTL_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_MXCTL_STRT_WE = 0x80;
        constexpr   int TH_TMU_MXCTL_STRT_WE_OFFSET = 7;
        constexpr   int TH_TMU_MXCTL_STRT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_MXCTL_STRT = 0x7f;
        constexpr   int TH_TMU_MXCTL_STRT_OFFSET = 0;
        constexpr   int TH_TMU_MXCTL_STRT_RESET = 0x0;
        // Definitions for THC_Page5_THC_P5::TH_TMU_PSCL
        constexpr  XDB::REG_ADDR_TYPE TH_TMU_PSCL = 0x508;
        constexpr   XDB::REG_MASK_TYPE TH_TMU_PSCL_VAL = 0xf;
        constexpr   int TH_TMU_PSCL_VAL_OFFSET = 0;
        constexpr   int TH_TMU_PSCL_VAL_RESET = 0x0;
      // End Module THC_Page5
      // Begin Module THC_Page6
        // Definitions for THC_Page6_THC_P6::THT_BDID
        constexpr  XDB::REG_ADDR_TYPE THT_BDID = 0x600;
        constexpr   XDB::REG_MASK_TYPE THT_BDID_LTX = 0x4000;
        constexpr   int THT_BDID_LTX_OFFSET = 14;
        constexpr   int THT_BDID_LTX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDID_PARTNUM = 0x3fff;
        constexpr   int THT_BDID_PARTNUM_OFFSET = 0;
        constexpr   int THT_BDID_PARTNUM_RESET = 0x3f3;
        // Definitions for THC_Page6_THC_P6::THT_IRQENB
        constexpr  XDB::REG_ADDR_TYPE THT_IRQENB = 0x604;
        constexpr   XDB::REG_MASK_TYPE THT_IRQENB_IS4 = 0x1000;
        constexpr   int THT_IRQENB_IS4_OFFSET = 12;
        constexpr   int THT_IRQENB_IS4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQENB_IS3 = 0x800;
        constexpr   int THT_IRQENB_IS3_OFFSET = 11;
        constexpr   int THT_IRQENB_IS3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQENB_IS2 = 0x400;
        constexpr   int THT_IRQENB_IS2_OFFSET = 10;
        constexpr   int THT_IRQENB_IS2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQENB_IS1 = 0x200;
        constexpr   int THT_IRQENB_IS1_OFFSET = 9;
        constexpr   int THT_IRQENB_IS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQENB_IE4 = 0x10;
        constexpr   int THT_IRQENB_IE4_OFFSET = 4;
        constexpr   int THT_IRQENB_IE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQENB_IE3 = 0x8;
        constexpr   int THT_IRQENB_IE3_OFFSET = 3;
        constexpr   int THT_IRQENB_IE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQENB_IE2 = 0x4;
        constexpr   int THT_IRQENB_IE2_OFFSET = 2;
        constexpr   int THT_IRQENB_IE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQENB_IE1 = 0x2;
        constexpr   int THT_IRQENB_IE1_OFFSET = 1;
        constexpr   int THT_IRQENB_IE1_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_IRQR
        constexpr  XDB::REG_ADDR_TYPE THT_IRQR = 0x608;
        constexpr   XDB::REG_MASK_TYPE THT_IRQR_IR4 = 0x10;
        constexpr   int THT_IRQR_IR4_OFFSET = 4;
        constexpr   int THT_IRQR_IR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQR_IR3 = 0x8;
        constexpr   int THT_IRQR_IR3_OFFSET = 3;
        constexpr   int THT_IRQR_IR3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQR_IR2 = 0x4;
        constexpr   int THT_IRQR_IR2_OFFSET = 2;
        constexpr   int THT_IRQR_IR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQR_IR1 = 0x2;
        constexpr   int THT_IRQR_IR1_OFFSET = 1;
        constexpr   int THT_IRQR_IR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_IRQR_BIR = 0x1;
        constexpr   int THT_IRQR_BIR_OFFSET = 0;
        constexpr   int THT_IRQR_BIR_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_EEPRM
        constexpr  XDB::REG_ADDR_TYPE THT_EEPRM = 0x60c;
        constexpr   XDB::REG_MASK_TYPE THT_EEPRM_EREL = 0xff00;
        constexpr   int THT_EEPRM_EREL_OFFSET = 8;
        constexpr   int THT_EEPRM_EREL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_EEPRM_ERD = 0x80;
        constexpr   int THT_EEPRM_ERD_OFFSET = 7;
        constexpr   int THT_EEPRM_ERD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_EEPRM_EWRE = 0x4;
        constexpr   int THT_EEPRM_EWRE_OFFSET = 2;
        constexpr   int THT_EEPRM_EWRE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_EEPRM_ECLK = 0x2;
        constexpr   int THT_EEPRM_ECLK_OFFSET = 1;
        constexpr   int THT_EEPRM_ECLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_EEPRM_EWD = 0x1;
        constexpr   int THT_EEPRM_EWD_OFFSET = 0;
        constexpr   int THT_EEPRM_EWD_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_REV
        constexpr  XDB::REG_ADDR_TYPE THT_REV = 0x610;
        constexpr   XDB::REG_MASK_TYPE THT_REV_SJREV = 0xff00;
        constexpr   int THT_REV_SJREV_OFFSET = 8;
        constexpr   int THT_REV_SJREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_REV_WWREV = 0xff;
        constexpr   int THT_REV_WWREV_OFFSET = 0;
        constexpr   int THT_REV_WWREV_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_JTAG
        constexpr  XDB::REG_ADDR_TYPE THT_JTAG = 0x614;
        constexpr   XDB::REG_MASK_TYPE THT_JTAG_JTAG_TDO = 0x10;
        constexpr   int THT_JTAG_JTAG_TDO_OFFSET = 4;
        constexpr   int THT_JTAG_JTAG_TDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_JTAG_JTAG_OE = 0x8;
        constexpr   int THT_JTAG_JTAG_OE_OFFSET = 3;
        constexpr   int THT_JTAG_JTAG_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_JTAG_JTAG_TDI = 0x4;
        constexpr   int THT_JTAG_JTAG_TDI_OFFSET = 2;
        constexpr   int THT_JTAG_JTAG_TDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_JTAG_JTAG_TMS = 0x2;
        constexpr   int THT_JTAG_JTAG_TMS_OFFSET = 1;
        constexpr   int THT_JTAG_JTAG_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_JTAG_JTAG_TCK = 0x1;
        constexpr   int THT_JTAG_JTAG_TCK_OFFSET = 0;
        constexpr   int THT_JTAG_JTAG_TCK_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_TEST
        constexpr  XDB::REG_ADDR_TYPE THT_TEST = 0x618;
        constexpr   XDB::REG_MASK_TYPE THT_TEST_TEST = 0xffffffff;
        constexpr   int THT_TEST_TEST_OFFSET = 0;
        constexpr   int THT_TEST_TEST_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_TSTBR
        constexpr  XDB::REG_ADDR_TYPE THT_TSTBR = 0x61c;
        constexpr   XDB::REG_MASK_TYPE THT_TSTBR_TESTBURST = 0xffffffff;
        constexpr   int THT_TSTBR_TESTBURST_OFFSET = 0;
        constexpr   int THT_TSTBR_TESTBURST_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_TSTCNT
        constexpr  XDB::REG_ADDR_TYPE THT_TSTCNT = 0x620;
        constexpr   XDB::REG_MASK_TYPE THT_TSTCNT_TEST_COUNT = 0xffffffff;
        constexpr   int THT_TSTCNT_TEST_COUNT_OFFSET = 0;
        constexpr   int THT_TSTCNT_TEST_COUNT_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_LED
        constexpr  XDB::REG_ADDR_TYPE THT_LED = 0x624;
        constexpr   XDB::REG_MASK_TYPE THT_LED_LED3_WE = 0x80;
        constexpr   int THT_LED_LED3_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE THT_LED_LED3 = 0x40;
        constexpr   int THT_LED_LED3_OFFSET = 6;
        constexpr   int THT_LED_LED3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_LED_LED2_WE = 0x20;
        constexpr   int THT_LED_LED2_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE THT_LED_LED2 = 0x10;
        constexpr   int THT_LED_LED2_OFFSET = 4;
        constexpr   int THT_LED_LED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_LED_LED1_WE = 0x8;
        constexpr   int THT_LED_LED1_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE THT_LED_LED1 = 0x4;
        constexpr   int THT_LED_LED1_OFFSET = 2;
        constexpr   int THT_LED_LED1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_LED_LED0_WE = 0x2;
        constexpr   int THT_LED_LED0_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE THT_LED_LED0 = 0x1;
        constexpr   int THT_LED_LED0_OFFSET = 0;
        constexpr   int THT_LED_LED0_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_VADDR
        constexpr  XDB::REG_ADDR_TYPE THT_VADDR = 0x628;
        constexpr   XDB::REG_MASK_TYPE THT_VADDR_VADDR = 0xf8;
        constexpr   int THT_VADDR_VADDR_OFFSET = 3;
        constexpr   int THT_VADDR_VADDR_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_RESET
        constexpr  XDB::REG_ADDR_TYPE THT_RESET = 0x62c;
        constexpr   XDB::REG_MASK_TYPE THT_RESET_R_R40 = 0x2000000;
        constexpr   int THT_RESET_R_R40_OFFSET = 25;
        constexpr   int THT_RESET_R_R40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_RESET_R_PU = 0x4;
        constexpr   int THT_RESET_R_PU_OFFSET = 2;
        constexpr   int THT_RESET_R_PU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_RESET_R_SC = 0x2;
        constexpr   int THT_RESET_R_SC_OFFSET = 1;
        constexpr   int THT_RESET_R_SC_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_TURESET
        constexpr  XDB::REG_ADDR_TYPE THT_TURESET = 0x630;
        constexpr   XDB::REG_MASK_TYPE THT_TURESET_R_R40 = 0x2000000;
        constexpr   int THT_TURESET_R_R40_OFFSET = 25;
        constexpr   int THT_TURESET_R_R40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TURESET_R_PU = 0x4;
        constexpr   int THT_TURESET_R_PU_OFFSET = 2;
        constexpr   int THT_TURESET_R_PU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TURESET_R_SC = 0x2;
        constexpr   int THT_TURESET_R_SC_OFFSET = 1;
        constexpr   int THT_TURESET_R_SC_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_BDCTL
        constexpr  XDB::REG_ADDR_TYPE THT_BDCTL = 0x634;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_MI1_WE = 0x200000;
        constexpr   int THT_BDCTL_B_MI1_WE_OFFSET = 21;
        constexpr   int THT_BDCTL_B_MI1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_MI1 = 0x100000;
        constexpr   int THT_BDCTL_B_MI1_OFFSET = 20;
        constexpr   int THT_BDCTL_B_MI1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_MI0_WE = 0x80000;
        constexpr   int THT_BDCTL_B_MI0_WE_OFFSET = 19;
        constexpr   int THT_BDCTL_B_MI0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_MI0 = 0x40000;
        constexpr   int THT_BDCTL_B_MI0_OFFSET = 18;
        constexpr   int THT_BDCTL_B_MI0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_DT1_WE = 0x2000;
        constexpr   int THT_BDCTL_B_DT1_WE_OFFSET = 13;
        constexpr   int THT_BDCTL_B_DT1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_DT1 = 0x1000;
        constexpr   int THT_BDCTL_B_DT1_OFFSET = 12;
        constexpr   int THT_BDCTL_B_DT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_DT0_WE = 0x800;
        constexpr   int THT_BDCTL_B_DT0_WE_OFFSET = 11;
        constexpr   int THT_BDCTL_B_DT0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_DT0 = 0x400;
        constexpr   int THT_BDCTL_B_DT0_OFFSET = 10;
        constexpr   int THT_BDCTL_B_DT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_PR_WE = 0x200;
        constexpr   int THT_BDCTL_B_PR_WE_OFFSET = 9;
        constexpr   int THT_BDCTL_B_PR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_PR = 0x100;
        constexpr   int THT_BDCTL_B_PR_OFFSET = 8;
        constexpr   int THT_BDCTL_B_PR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_TI_WE = 0x80;
        constexpr   int THT_BDCTL_B_TI_WE_OFFSET = 7;
        constexpr   int THT_BDCTL_B_TI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_TI = 0x40;
        constexpr   int THT_BDCTL_B_TI_OFFSET = 6;
        constexpr   int THT_BDCTL_B_TI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_TDC_WE = 0x20;
        constexpr   int THT_BDCTL_B_TDC_WE_OFFSET = 5;
        constexpr   int THT_BDCTL_B_TDC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_TDC = 0x10;
        constexpr   int THT_BDCTL_B_TDC_OFFSET = 4;
        constexpr   int THT_BDCTL_B_TDC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_MI_WE = 0x8;
        constexpr   int THT_BDCTL_B_MI_WE_OFFSET = 3;
        constexpr   int THT_BDCTL_B_MI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_MI = 0x4;
        constexpr   int THT_BDCTL_B_MI_OFFSET = 2;
        constexpr   int THT_BDCTL_B_MI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_S40_WE = 0x2;
        constexpr   int THT_BDCTL_B_S40_WE_OFFSET = 1;
        constexpr   int THT_BDCTL_B_S40_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_BDCTL_B_S40 = 0x1;
        constexpr   int THT_BDCTL_B_S40_OFFSET = 0;
        constexpr   int THT_BDCTL_B_S40_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_CPUBLKSIZE
        constexpr  XDB::REG_ADDR_TYPE THT_CPUBLKSIZE = 0x638;
        constexpr   XDB::REG_MASK_TYPE THT_CPUBLKSIZE_BLKSIZE = 0xffffff;
        constexpr   int THT_CPUBLKSIZE_BLKSIZE_OFFSET = 0;
        constexpr   int THT_CPUBLKSIZE_BLKSIZE_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_CAPADDR
        constexpr  XDB::REG_ADDR_TYPE THT_CAPADDR = 0x63c;
        constexpr   XDB::REG_MASK_TYPE THT_CAPADDR_DIAG_WE = 0x80000000;
        constexpr   int THT_CAPADDR_DIAG_WE_OFFSET = 31;
        constexpr   int THT_CAPADDR_DIAG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CAPADDR_DIAG = 0x40000000;
        constexpr   int THT_CAPADDR_DIAG_OFFSET = 30;
        constexpr   int THT_CAPADDR_DIAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CAPADDR_CAPADDR_WE = 0x1000000;
        constexpr   int THT_CAPADDR_CAPADDR_WE_OFFSET = 24;
        constexpr   int THT_CAPADDR_CAPADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CAPADDR_CAPADDR = 0xffffff;
        constexpr   int THT_CAPADDR_CAPADDR_OFFSET = 0;
        constexpr   int THT_CAPADDR_CAPADDR_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_CAPDAT
        constexpr  XDB::REG_ADDR_TYPE THT_CAPDAT = 0x640;
        constexpr   XDB::REG_MASK_TYPE THT_CAPDAT_CAP_DATA = 0xffffffff;
        constexpr   int THT_CAPDAT_CAP_DATA_OFFSET = 0;
        constexpr   int THT_CAPDAT_CAP_DATA_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_CAPMST
        constexpr  XDB::REG_ADDR_TYPE THT_CAPMST = 0x644;
        constexpr   XDB::REG_MASK_TYPE THT_CAPMST_CE160 = 0x8000;
        constexpr   int THT_CAPMST_CE160_OFFSET = 15;
        constexpr   int THT_CAPMST_CE160_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CAPMST_E160 = 0x4000;
        constexpr   int THT_CAPMST_E160_OFFSET = 14;
        constexpr   int THT_CAPMST_E160_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CAPMST_CE33 = 0x2000;
        constexpr   int THT_CAPMST_CE33_OFFSET = 13;
        constexpr   int THT_CAPMST_CE33_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CAPMST_E33 = 0x1000;
        constexpr   int THT_CAPMST_E33_OFFSET = 12;
        constexpr   int THT_CAPMST_E33_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CAPMST_CCNT = 0x800;
        constexpr   int THT_CAPMST_CCNT_OFFSET = 11;
        constexpr   int THT_CAPMST_CCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CAPMST_NUM_WD_LEFT = 0x7ff;
        constexpr   int THT_CAPMST_NUM_WD_LEFT_OFFSET = 0;
        constexpr   int THT_CAPMST_NUM_WD_LEFT_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_DDR0TAP
        constexpr  XDB::REG_ADDR_TYPE THT_DDR0TAP = 0x648;
        constexpr   XDB::REG_MASK_TYPE THT_DDR0TAP_DQS1_0_WE = 0x8000;
        constexpr   int THT_DDR0TAP_DQS1_0_WE_OFFSET = 15;
        constexpr   int THT_DDR0TAP_DQS1_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR0TAP_CMDDQS1_0 = 0x4000;
        constexpr   int THT_DDR0TAP_CMDDQS1_0_OFFSET = 14;
        constexpr   int THT_DDR0TAP_CMDDQS1_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR0TAP_DLYDQS1_0 = 0x3f00;
        constexpr   int THT_DDR0TAP_DLYDQS1_0_OFFSET = 8;
        constexpr   int THT_DDR0TAP_DLYDQS1_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR0TAP_DQS0_0_WE = 0x80;
        constexpr   int THT_DDR0TAP_DQS0_0_WE_OFFSET = 7;
        constexpr   int THT_DDR0TAP_DQS0_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR0TAP_CMDDQS0_0 = 0x40;
        constexpr   int THT_DDR0TAP_CMDDQS0_0_OFFSET = 6;
        constexpr   int THT_DDR0TAP_CMDDQS0_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR0TAP_DLYDQS0_0 = 0x3f;
        constexpr   int THT_DDR0TAP_DLYDQS0_0_OFFSET = 0;
        constexpr   int THT_DDR0TAP_DLYDQS0_0_RESET = 0x0;
        // Definitions for THC_Page6_THC_P6::THT_DDR1TAP
        constexpr  XDB::REG_ADDR_TYPE THT_DDR1TAP = 0x64c;
        constexpr   XDB::REG_MASK_TYPE THT_DDR1TAP_DQS1_1_WE = 0x8000;
        constexpr   int THT_DDR1TAP_DQS1_1_WE_OFFSET = 15;
        constexpr   int THT_DDR1TAP_DQS1_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR1TAP_CMDDQS1_1 = 0x4000;
        constexpr   int THT_DDR1TAP_CMDDQS1_1_OFFSET = 14;
        constexpr   int THT_DDR1TAP_CMDDQS1_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR1TAP_DLYDQS1_1 = 0x3f00;
        constexpr   int THT_DDR1TAP_DLYDQS1_1_OFFSET = 8;
        constexpr   int THT_DDR1TAP_DLYDQS1_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR1TAP_DQS0_1_WE = 0x80;
        constexpr   int THT_DDR1TAP_DQS0_1_WE_OFFSET = 7;
        constexpr   int THT_DDR1TAP_DQS0_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR1TAP_CMDDQS0_1 = 0x40;
        constexpr   int THT_DDR1TAP_CMDDQS0_1_OFFSET = 6;
        constexpr   int THT_DDR1TAP_CMDDQS0_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_DDR1TAP_DLYDQS0_1 = 0x3f;
        constexpr   int THT_DDR1TAP_DLYDQS0_1_OFFSET = 0;
        constexpr   int THT_DDR1TAP_DLYDQS0_1_RESET = 0x0;
      // End Module THC_Page6
      // Begin Module THC_Page7
        // Definitions for THC_Page7_THC_P7::THT_CH0MEAS
        constexpr  XDB::REG_ADDR_TYPE THT_CH0MEAS = 0x700;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MFM_0_WE = 0x100000;
        constexpr   int THT_CH0MEAS_MFM_0_WE_OFFSET = 20;
        constexpr   int THT_CH0MEAS_MFM_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MFM_0 = 0x80000;
        constexpr   int THT_CH0MEAS_MFM_0_OFFSET = 19;
        constexpr   int THT_CH0MEAS_MFM_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MCT_0_WE = 0x40000;
        constexpr   int THT_CH0MEAS_MCT_0_WE_OFFSET = 18;
        constexpr   int THT_CH0MEAS_MCT_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MCT_0 = 0x20000;
        constexpr   int THT_CH0MEAS_MCT_0_OFFSET = 17;
        constexpr   int THT_CH0MEAS_MCT_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MF1D_0_WE = 0x10000;
        constexpr   int THT_CH0MEAS_MF1D_0_WE_OFFSET = 16;
        constexpr   int THT_CH0MEAS_MF1D_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MF1D_0 = 0x8000;
        constexpr   int THT_CH0MEAS_MF1D_0_OFFSET = 15;
        constexpr   int THT_CH0MEAS_MF1D_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MF0D_0_WE = 0x4000;
        constexpr   int THT_CH0MEAS_MF0D_0_WE_OFFSET = 14;
        constexpr   int THT_CH0MEAS_MF0D_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MF0D_0 = 0x2000;
        constexpr   int THT_CH0MEAS_MF0D_0_OFFSET = 13;
        constexpr   int THT_CH0MEAS_MF0D_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MTIM_0_WE = 0x1000;
        constexpr   int THT_CH0MEAS_MTIM_0_WE_OFFSET = 12;
        constexpr   int THT_CH0MEAS_MTIM_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MTIM_0 = 0x800;
        constexpr   int THT_CH0MEAS_MTIM_0_OFFSET = 11;
        constexpr   int THT_CH0MEAS_MTIM_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MEVT_0_WE = 0x400;
        constexpr   int THT_CH0MEAS_MEVT_0_WE_OFFSET = 10;
        constexpr   int THT_CH0MEAS_MEVT_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MEVT_0 = 0x200;
        constexpr   int THT_CH0MEAS_MEVT_0_OFFSET = 9;
        constexpr   int THT_CH0MEAS_MEVT_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MWIN_0_WE = 0x100;
        constexpr   int THT_CH0MEAS_MWIN_0_WE_OFFSET = 8;
        constexpr   int THT_CH0MEAS_MWIN_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MWIN_0 = 0x80;
        constexpr   int THT_CH0MEAS_MWIN_0_OFFSET = 7;
        constexpr   int THT_CH0MEAS_MWIN_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MAUT_0_WE = 0x40;
        constexpr   int THT_CH0MEAS_MAUT_0_WE_OFFSET = 6;
        constexpr   int THT_CH0MEAS_MAUT_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MAUT_0 = 0x20;
        constexpr   int THT_CH0MEAS_MAUT_0_OFFSET = 5;
        constexpr   int THT_CH0MEAS_MAUT_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MTYP_0_WE = 0x10;
        constexpr   int THT_CH0MEAS_MTYP_0_WE_OFFSET = 4;
        constexpr   int THT_CH0MEAS_MTYP_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0MEAS_MTYP_0 = 0xf;
        constexpr   int THT_CH0MEAS_MTYP_0_OFFSET = 0;
        constexpr   int THT_CH0MEAS_MTYP_0_RESET = 0xf;
        // Definitions for THC_Page7_THC_P7::THT_CH0TISKP
        constexpr  XDB::REG_ADDR_TYPE THT_CH0TISKP = 0x704;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TISKP_TIME2SKIP_0_WE = 0x10000000;
        constexpr   int THT_CH0TISKP_TIME2SKIP_0_WE_OFFSET = 28;
        constexpr   int THT_CH0TISKP_TIME2SKIP_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TISKP_TIME2SKIP_0 = 0xfffffff;
        constexpr   int THT_CH0TISKP_TIME2SKIP_0_OFFSET = 0;
        constexpr   int THT_CH0TISKP_TIME2SKIP_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0EVSKP
        constexpr  XDB::REG_ADDR_TYPE THT_CH0EVSKP = 0x708;
        constexpr   XDB::REG_MASK_TYPE THT_CH0EVSKP_EVSKP_0_WE = 0x10000;
        constexpr   int THT_CH0EVSKP_EVSKP_0_WE_OFFSET = 16;
        constexpr   int THT_CH0EVSKP_EVSKP_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0EVSKP_EVSKP_0 = 0xffff;
        constexpr   int THT_CH0EVSKP_EVSKP_0_OFFSET = 0;
        constexpr   int THT_CH0EVSKP_EVSKP_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0STDLY
        constexpr  XDB::REG_ADDR_TYPE THT_CH0STDLY = 0x70c;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STDLY_STRT_DEL_WE = 0x400;
        constexpr   int THT_CH0STDLY_STRT_DEL_WE_OFFSET = 10;
        constexpr   int THT_CH0STDLY_STRT_DEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STDLY_STRT_DEL = 0x3ff;
        constexpr   int THT_CH0STDLY_STRT_DEL_OFFSET = 0;
        constexpr   int THT_CH0STDLY_STRT_DEL_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0SPDLY
        constexpr  XDB::REG_ADDR_TYPE THT_CH0SPDLY = 0x710;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SPDLY_STOP_DEL_WE = 0x400;
        constexpr   int THT_CH0SPDLY_STOP_DEL_WE_OFFSET = 10;
        constexpr   int THT_CH0SPDLY_STOP_DEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SPDLY_STOP_DEL = 0x3ff;
        constexpr   int THT_CH0SPDLY_STOP_DEL_OFFSET = 0;
        constexpr   int THT_CH0SPDLY_STOP_DEL_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0TRDLY
        constexpr  XDB::REG_ADDR_TYPE THT_CH0TRDLY = 0x714;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TRDLY_TRIG_DEL_WE = 0x400;
        constexpr   int THT_CH0TRDLY_TRIG_DEL_WE_OFFSET = 10;
        constexpr   int THT_CH0TRDLY_TRIG_DEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TRDLY_TRIG_DEL = 0x3ff;
        constexpr   int THT_CH0TRDLY_TRIG_DEL_OFFSET = 0;
        constexpr   int THT_CH0TRDLY_TRIG_DEL_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0STAT
        constexpr  XDB::REG_ADDR_TYPE THT_CH0STAT = 0x718;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_BSY0 = 0x80000000;
        constexpr   int THT_CH0STAT_STAT_BSY0_OFFSET = 31;
        constexpr   int THT_CH0STAT_STAT_BSY0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_DEBUG = 0xff00;
        constexpr   int THT_CH0STAT_STAT_DEBUG_OFFSET = 8;
        constexpr   int THT_CH0STAT_STAT_DEBUG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_STSP = 0x40;
        constexpr   int THT_CH0STAT_STAT_STSP_OFFSET = 6;
        constexpr   int THT_CH0STAT_STAT_STSP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_STST = 0x20;
        constexpr   int THT_CH0STAT_STAT_STST_OFFSET = 5;
        constexpr   int THT_CH0STAT_STAT_STST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_STTR = 0x10;
        constexpr   int THT_CH0STAT_STAT_STTR_OFFSET = 4;
        constexpr   int THT_CH0STAT_STAT_STTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_STER = 0x8;
        constexpr   int THT_CH0STAT_STAT_STER_OFFSET = 3;
        constexpr   int THT_CH0STAT_STAT_STER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_SSSP = 0x4;
        constexpr   int THT_CH0STAT_STAT_SSSP_OFFSET = 2;
        constexpr   int THT_CH0STAT_STAT_SSSP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_SSST = 0x2;
        constexpr   int THT_CH0STAT_STAT_SSST_OFFSET = 1;
        constexpr   int THT_CH0STAT_STAT_SSST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STAT_STAT_SSTR = 0x1;
        constexpr   int THT_CH0STAT_STAT_SSTR_OFFSET = 0;
        constexpr   int THT_CH0STAT_STAT_SSTR_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0SSAVG
        constexpr  XDB::REG_ADDR_TYPE THT_CH0SSAVG = 0x71c;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SSAVG_SSHOT_NUMMEAS_0 = 0xffffffff;
        constexpr   int THT_CH0SSAVG_SSHOT_NUMMEAS_0_OFFSET = 0;
        constexpr   int THT_CH0SSAVG_SSHOT_NUMMEAS_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0TDEVT
        constexpr  XDB::REG_ADDR_TYPE THT_CH0TDEVT = 0x720;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TDEVT_NUM_EVENT_0 = 0x7fffff;
        constexpr   int THT_CH0TDEVT_NUM_EVENT_0_OFFSET = 0;
        constexpr   int THT_CH0TDEVT_NUM_EVENT_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0EVCNT
        constexpr  XDB::REG_ADDR_TYPE THT_CH0EVCNT = 0x724;
        constexpr   XDB::REG_MASK_TYPE THT_CH0EVCNT_CNT_EVENT_0 = 0x7fffff;
        constexpr   int THT_CH0EVCNT_CNT_EVENT_0_OFFSET = 0;
        constexpr   int THT_CH0EVCNT_CNT_EVENT_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0CTRL
        constexpr  XDB::REG_ADDR_TYPE THT_CH0CTRL = 0x728;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_DSL_WE = 0x800000;
        constexpr   int THT_CH0CTRL_C_DSL_WE_OFFSET = 23;
        constexpr   int THT_CH0CTRL_C_DSL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_DSL = 0x400000;
        constexpr   int THT_CH0CTRL_C_DSL_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_TROS_WE = 0x200000;
        constexpr   int THT_CH0CTRL_C_TROS_WE_OFFSET = 21;
        constexpr   int THT_CH0CTRL_C_TROS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_TROS = 0x100000;
        constexpr   int THT_CH0CTRL_C_TROS_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_SSOS_WE = 0x80000;
        constexpr   int THT_CH0CTRL_C_SSOS_WE_OFFSET = 19;
        constexpr   int THT_CH0CTRL_C_SSOS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_SSOS = 0x40000;
        constexpr   int THT_CH0CTRL_C_SSOS_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_TRSL_WE = 0x20000;
        constexpr   int THT_CH0CTRL_C_TRSL_WE_OFFSET = 17;
        constexpr   int THT_CH0CTRL_C_TRSL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_TRSL = 0x10000;
        constexpr   int THT_CH0CTRL_C_TRSL_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_SPSL_WE = 0x8000;
        constexpr   int THT_CH0CTRL_C_SPSL_WE_OFFSET = 15;
        constexpr   int THT_CH0CTRL_C_SPSL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_SPSL = 0x4000;
        constexpr   int THT_CH0CTRL_C_SPSL_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_STSL_WE = 0x2000;
        constexpr   int THT_CH0CTRL_C_STSL_WE_OFFSET = 13;
        constexpr   int THT_CH0CTRL_C_STSL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_STSL = 0x1000;
        constexpr   int THT_CH0CTRL_C_STSL_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_TGS_WE = 0x800;
        constexpr   int THT_CH0CTRL_C_TGS_WE_OFFSET = 11;
        constexpr   int THT_CH0CTRL_C_TGS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_TGS = 0x700;
        constexpr   int THT_CH0CTRL_C_TGS_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_SPS_WE = 0x80;
        constexpr   int THT_CH0CTRL_C_SPS_WE_OFFSET = 7;
        constexpr   int THT_CH0CTRL_C_SPS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_SPS = 0x60;
        constexpr   int THT_CH0CTRL_C_SPS_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_STS_WE = 0x10;
        constexpr   int THT_CH0CTRL_C_STS_WE_OFFSET = 4;
        constexpr   int THT_CH0CTRL_C_STS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_STS = 0xc;
        constexpr   int THT_CH0CTRL_C_STS_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_SS01_WE = 0x2;
        constexpr   int THT_CH0CTRL_C_SS01_WE_OFFSET = 1;
        constexpr   int THT_CH0CTRL_C_SS01_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0CTRL_C_SS01 = 0x1;
        constexpr   int THT_CH0CTRL_C_SS01_OFFSET = 0;
        // Definitions for THC_Page7_THC_P7::THT_CH0STTHD
        constexpr  XDB::REG_ADDR_TYPE THT_CH0STTHD = 0x72c;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STTHD_STTHD_0_WE = 0x1000;
        constexpr   int THT_CH0STTHD_STTHD_0_WE_OFFSET = 12;
        constexpr   int THT_CH0STTHD_STTHD_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STTHD_STTHD_0 = 0xfff;
        constexpr   int THT_CH0STTHD_STTHD_0_OFFSET = 0;
        constexpr   int THT_CH0STTHD_STTHD_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0STHYA
        constexpr  XDB::REG_ADDR_TYPE THT_CH0STHYA = 0x730;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STHYA_ST_HYSA_0_WE = 0x1000;
        constexpr   int THT_CH0STHYA_ST_HYSA_0_WE_OFFSET = 12;
        constexpr   int THT_CH0STHYA_ST_HYSA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STHYA_ST_HYSA_0 = 0xfff;
        constexpr   int THT_CH0STHYA_ST_HYSA_0_OFFSET = 0;
        constexpr   int THT_CH0STHYA_ST_HYSA_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0STHYB
        constexpr  XDB::REG_ADDR_TYPE THT_CH0STHYB = 0x734;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STHYB_ST_HYSB_0_WE = 0x1000;
        constexpr   int THT_CH0STHYB_ST_HYSB_0_WE_OFFSET = 12;
        constexpr   int THT_CH0STHYB_ST_HYSB_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0STHYB_ST_HYSB_0 = 0xfff;
        constexpr   int THT_CH0STHYB_ST_HYSB_0_OFFSET = 0;
        constexpr   int THT_CH0STHYB_ST_HYSB_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0SPTHD
        constexpr  XDB::REG_ADDR_TYPE THT_CH0SPTHD = 0x738;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SPTHD_SPTHD_0_WE = 0x1000;
        constexpr   int THT_CH0SPTHD_SPTHD_0_WE_OFFSET = 12;
        constexpr   int THT_CH0SPTHD_SPTHD_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SPTHD_SPTHD_0 = 0xfff;
        constexpr   int THT_CH0SPTHD_SPTHD_0_OFFSET = 0;
        constexpr   int THT_CH0SPTHD_SPTHD_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0SPHYA
        constexpr  XDB::REG_ADDR_TYPE THT_CH0SPHYA = 0x73c;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SPHYA_SP_HYSA_0_WE = 0x1000;
        constexpr   int THT_CH0SPHYA_SP_HYSA_0_WE_OFFSET = 12;
        constexpr   int THT_CH0SPHYA_SP_HYSA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SPHYA_SP_HYSA_0 = 0xfff;
        constexpr   int THT_CH0SPHYA_SP_HYSA_0_OFFSET = 0;
        constexpr   int THT_CH0SPHYA_SP_HYSA_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0SPHYB
        constexpr  XDB::REG_ADDR_TYPE THT_CH0SPHYB = 0x740;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SPHYB_SP_HYSB_0_WE = 0x1000;
        constexpr   int THT_CH0SPHYB_SP_HYSB_0_WE_OFFSET = 12;
        constexpr   int THT_CH0SPHYB_SP_HYSB_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0SPHYB_SP_HYSB_0 = 0xfff;
        constexpr   int THT_CH0SPHYB_SP_HYSB_0_OFFSET = 0;
        constexpr   int THT_CH0SPHYB_SP_HYSB_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0TRTHD
        constexpr  XDB::REG_ADDR_TYPE THT_CH0TRTHD = 0x744;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TRTHD_TRTHD_0_WE = 0x1000;
        constexpr   int THT_CH0TRTHD_TRTHD_0_WE_OFFSET = 12;
        constexpr   int THT_CH0TRTHD_TRTHD_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TRTHD_TRTHD_0 = 0xfff;
        constexpr   int THT_CH0TRTHD_TRTHD_0_OFFSET = 0;
        constexpr   int THT_CH0TRTHD_TRTHD_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0TRHYS
        constexpr  XDB::REG_ADDR_TYPE THT_CH0TRHYS = 0x748;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TRHYS_TR_HYS_0_WE = 0x1000;
        constexpr   int THT_CH0TRHYS_TR_HYS_0_WE_OFFSET = 12;
        constexpr   int THT_CH0TRHYS_TR_HYS_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TRHYS_TR_HYS_0 = 0xfff;
        constexpr   int THT_CH0TRHYS_TR_HYS_0_OFFSET = 0;
        constexpr   int THT_CH0TRHYS_TR_HYS_0_RESET = 0x0;
        // Definitions for THC_Page7_THC_P7::THT_CH0TDCTL
        constexpr  XDB::REG_ADDR_TYPE THT_CH0TDCTL = 0x74c;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TDCTL_TED_CTRL_WE = 0x8;
        constexpr   int THT_CH0TDCTL_TED_CTRL_WE_OFFSET = 3;
        constexpr   int THT_CH0TDCTL_TED_CTRL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_CH0TDCTL_TED_CTRL = 0x7;
        constexpr   int THT_CH0TDCTL_TED_CTRL_OFFSET = 0;
        constexpr   int THT_CH0TDCTL_TED_CTRL_RESET = 0x0;
      // End Module THC_Page7
      // Begin Module THC_Page8
        // Definitions for THC_Page8_THC_P8::THT_CH0DAT
        constexpr  XDB::REG_ADDR_TYPE THT_CH0DAT = 0x800;
        constexpr   XDB::REG_MASK_TYPE THT_CH0DAT_VAL00 = 0x80000000;
        constexpr   int THT_CH0DAT_VAL00_OFFSET = 31;
        constexpr   int THT_CH0DAT_VAL00_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE THT_CH0DAT_TIDAT = 0x7fffffff;
        constexpr   int THT_CH0DAT_TIDAT_OFFSET = 0;
        constexpr   int THT_CH0DAT_TIDAT_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_CH0RST
        constexpr  XDB::REG_ADDR_TYPE THT_CH0RST = 0x804;
        constexpr   XDB::REG_MASK_TYPE THT_CH0RST_RSTCNT_0 = 0xffffffff;
        constexpr   int THT_CH0RST_RSTCNT_0_OFFSET = 0;
        constexpr   int THT_CH0RST_RSTCNT_0_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_MEMADDR
        constexpr  XDB::REG_ADDR_TYPE THT_MEMADDR = 0x808;
        constexpr   XDB::REG_MASK_TYPE THT_MEMADDR_EMCMD_WE = 0x20000000;
        constexpr   int THT_MEMADDR_EMCMD_WE_OFFSET = 29;
        constexpr   int THT_MEMADDR_EMCMD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_MEMADDR_EMCMD = 0x10000000;
        constexpr   int THT_MEMADDR_EMCMD_OFFSET = 28;
        constexpr   int THT_MEMADDR_EMCMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_MEMADDR_EMADR_WE = 0x1000000;
        constexpr   int THT_MEMADDR_EMADR_WE_OFFSET = 24;
        constexpr   int THT_MEMADDR_EMADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_MEMADDR_EMADR = 0xfffffc;
        constexpr   int THT_MEMADDR_EMADR_OFFSET = 2;
        constexpr   int THT_MEMADDR_EMADR_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_MEMDAT0
        constexpr  XDB::REG_ADDR_TYPE THT_MEMDAT0 = 0x80c;
        constexpr   XDB::REG_MASK_TYPE THT_MEMDAT0_EMDAT0 = 0xffffffff;
        constexpr   int THT_MEMDAT0_EMDAT0_OFFSET = 0;
        constexpr   int THT_MEMDAT0_EMDAT0_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_MEMDAT1
        constexpr  XDB::REG_ADDR_TYPE THT_MEMDAT1 = 0x810;
        constexpr   XDB::REG_MASK_TYPE THT_MEMDAT1_EMDAT1 = 0xffffffff;
        constexpr   int THT_MEMDAT1_EMDAT1_OFFSET = 0;
        constexpr   int THT_MEMDAT1_EMDAT1_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_MEMDAT2
        constexpr  XDB::REG_ADDR_TYPE THT_MEMDAT2 = 0x814;
        constexpr   XDB::REG_MASK_TYPE THT_MEMDAT2_EMDAT2 = 0xffffffff;
        constexpr   int THT_MEMDAT2_EMDAT2_OFFSET = 0;
        constexpr   int THT_MEMDAT2_EMDAT2_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_MEMDAT3
        constexpr  XDB::REG_ADDR_TYPE THT_MEMDAT3 = 0x818;
        constexpr   XDB::REG_MASK_TYPE THT_MEMDAT3_EMDAT3 = 0xffffffff;
        constexpr   int THT_MEMDAT3_EMDAT3_OFFSET = 0;
        constexpr   int THT_MEMDAT3_EMDAT3_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC0SP
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0SP = 0x820;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0SP_VAL02 = 0x80000000;
        constexpr   int THT_TDC0SP_VAL02_OFFSET = 31;
        constexpr   int THT_TDC0SP_VAL02_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0SP_TDC0_STOP = 0xfffffff;
        constexpr   int THT_TDC0SP_TDC0_STOP_OFFSET = 0;
        constexpr   int THT_TDC0SP_TDC0_STOP_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC1SP
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1SP = 0x828;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1SP_VAL04 = 0x80000000;
        constexpr   int THT_TDC1SP_VAL04_OFFSET = 31;
        constexpr   int THT_TDC1SP_VAL04_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1SP_TDC1_STOP = 0xfffffff;
        constexpr   int THT_TDC1SP_TDC1_STOP_OFFSET = 0;
        constexpr   int THT_TDC1SP_TDC1_STOP_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC01CNT
        constexpr  XDB::REG_ADDR_TYPE THT_TDC01CNT = 0x82c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC01CNT_VAL05 = 0x80000000;
        constexpr   int THT_TDC01CNT_VAL05_OFFSET = 31;
        constexpr   int THT_TDC01CNT_VAL05_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE THT_TDC01CNT_TDC01NEG = 0x2000000;
        constexpr   int THT_TDC01CNT_TDC01NEG_OFFSET = 25;
        constexpr   int THT_TDC01CNT_TDC01NEG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC01CNT_TDC01CNT = 0x1ffffff;
        constexpr   int THT_TDC01CNT_TDC01CNT_OFFSET = 0;
        constexpr   int THT_TDC01CNT_TDC01CNT_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC2SP
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2SP = 0x834;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2SP_VAL07 = 0x80000000;
        constexpr   int THT_TDC2SP_VAL07_OFFSET = 31;
        constexpr   int THT_TDC2SP_VAL07_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2SP_TDC2_STOP = 0xfffffff;
        constexpr   int THT_TDC2SP_TDC2_STOP_OFFSET = 0;
        constexpr   int THT_TDC2SP_TDC2_STOP_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC3SP
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3SP = 0x83c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3SP_VAL09 = 0x80000000;
        constexpr   int THT_TDC3SP_VAL09_OFFSET = 31;
        constexpr   int THT_TDC3SP_VAL09_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3SP_TDC3_STOP = 0xfffffff;
        constexpr   int THT_TDC3SP_TDC3_STOP_OFFSET = 0;
        constexpr   int THT_TDC3SP_TDC3_STOP_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC23CNT
        constexpr  XDB::REG_ADDR_TYPE THT_TDC23CNT = 0x840;
        constexpr   XDB::REG_MASK_TYPE THT_TDC23CNT_VAL10 = 0x80000000;
        constexpr   int THT_TDC23CNT_VAL10_OFFSET = 31;
        constexpr   int THT_TDC23CNT_VAL10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE THT_TDC23CNT_TDC23NEG = 0x2000000;
        constexpr   int THT_TDC23CNT_TDC23NEG_OFFSET = 25;
        constexpr   int THT_TDC23CNT_TDC23NEG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC23CNT_TDC23CNT = 0x1ffffff;
        constexpr   int THT_TDC23CNT_TDC23CNT_OFFSET = 0;
        constexpr   int THT_TDC23CNT_TDC23CNT_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC1TD0
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1TD0 = 0x844;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1TD0_TID = 0x1ffff;
        constexpr   int THT_TDC1TD0_TID_OFFSET = 0;
        constexpr   int THT_TDC1TD0_TID_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC1ST0
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1ST0 = 0x848;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1ST0_RSTCNT = 0x3ffff;
        constexpr   int THT_TDC1ST0_RSTCNT_OFFSET = 0;
        constexpr   int THT_TDC1ST0_RSTCNT_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC1TD1
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1TD1 = 0x84c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1TD1_TID = 0x1ffff;
        constexpr   int THT_TDC1TD1_TID_OFFSET = 0;
        constexpr   int THT_TDC1TD1_TID_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC1ST1
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1ST1 = 0x850;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1ST1_RSTCNT = 0x3ffff;
        constexpr   int THT_TDC1ST1_RSTCNT_OFFSET = 0;
        constexpr   int THT_TDC1ST1_RSTCNT_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC3TD0
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3TD0 = 0x854;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3TD0_TID = 0x1ffff;
        constexpr   int THT_TDC3TD0_TID_OFFSET = 0;
        constexpr   int THT_TDC3TD0_TID_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC3ST0
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3ST0 = 0x858;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3ST0_RSTCNT = 0x3ffff;
        constexpr   int THT_TDC3ST0_RSTCNT_OFFSET = 0;
        constexpr   int THT_TDC3ST0_RSTCNT_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC3TD1
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3TD1 = 0x85c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3TD1_TID = 0x1ffff;
        constexpr   int THT_TDC3TD1_TID_OFFSET = 0;
        constexpr   int THT_TDC3TD1_TID_RESET = 0x0;
        // Definitions for THC_Page8_THC_P8::THT_TDC3ST1
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3ST1 = 0x860;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3ST1_RSTCNT = 0x3ffff;
        constexpr   int THT_TDC3ST1_RSTCNT_OFFSET = 0;
        constexpr   int THT_TDC3ST1_RSTCNT_RESET = 0x0;
      // End Module THC_Page8
      // Begin Module THC_Page9
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD0
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD0 = 0x900;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_TFALLEN = 0xff80000;
        constexpr   int THT_TDC0AD0_TFALLEN_OFFSET = 19;
        constexpr   int THT_TDC0AD0_TFALLEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_TRISEEN = 0x7fc00;
        constexpr   int THT_TDC0AD0_TRISEEN_OFFSET = 10;
        constexpr   int THT_TDC0AD0_TRISEEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_HQSEL = 0x380;
        constexpr   int THT_TDC0AD0_HQSEL_OFFSET = 7;
        constexpr   int THT_TDC0AD0_HQSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_FALLEN2 = 0x40;
        constexpr   int THT_TDC0AD0_FALLEN2_OFFSET = 6;
        constexpr   int THT_TDC0AD0_FALLEN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_RISEEN2 = 0x20;
        constexpr   int THT_TDC0AD0_RISEEN2_OFFSET = 5;
        constexpr   int THT_TDC0AD0_RISEEN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_FALLEN1 = 0x10;
        constexpr   int THT_TDC0AD0_FALLEN1_OFFSET = 4;
        constexpr   int THT_TDC0AD0_FALLEN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_RISEEN1 = 0x8;
        constexpr   int THT_TDC0AD0_RISEEN1_OFFSET = 3;
        constexpr   int THT_TDC0AD0_RISEEN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_FALLEN0 = 0x4;
        constexpr   int THT_TDC0AD0_FALLEN0_OFFSET = 2;
        constexpr   int THT_TDC0AD0_FALLEN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_RISEEN0 = 0x2;
        constexpr   int THT_TDC0AD0_RISEEN0_OFFSET = 1;
        constexpr   int THT_TDC0AD0_RISEEN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD0_R0SC = 0x1;
        constexpr   int THT_TDC0AD0_R0SC_OFFSET = 0;
        constexpr   int THT_TDC0AD0_R0SC_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD1
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD1 = 0x904;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD1_CA6 = 0xf000000;
        constexpr   int THT_TDC0AD1_CA6_OFFSET = 24;
        constexpr   int THT_TDC0AD1_CA6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD1_CA5 = 0xf00000;
        constexpr   int THT_TDC0AD1_CA5_OFFSET = 20;
        constexpr   int THT_TDC0AD1_CA5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD1_CA4 = 0xf0000;
        constexpr   int THT_TDC0AD1_CA4_OFFSET = 16;
        constexpr   int THT_TDC0AD1_CA4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD1_CA3 = 0xf000;
        constexpr   int THT_TDC0AD1_CA3_OFFSET = 12;
        constexpr   int THT_TDC0AD1_CA3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD1_CA2 = 0xf00;
        constexpr   int THT_TDC0AD1_CA2_OFFSET = 8;
        constexpr   int THT_TDC0AD1_CA2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD1_CA1 = 0xf0;
        constexpr   int THT_TDC0AD1_CA1_OFFSET = 4;
        constexpr   int THT_TDC0AD1_CA1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD1_CA0 = 0xf;
        constexpr   int THT_TDC0AD1_CA0_OFFSET = 0;
        constexpr   int THT_TDC0AD1_CA0_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD2
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD2 = 0x908;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_DF2 = 0xc000000;
        constexpr   int THT_TDC0AD2_DF2_OFFSET = 26;
        constexpr   int THT_TDC0AD2_DF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_DR2 = 0x3000000;
        constexpr   int THT_TDC0AD2_DR2_OFFSET = 24;
        constexpr   int THT_TDC0AD2_DR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_DF1 = 0xc00000;
        constexpr   int THT_TDC0AD2_DF1_OFFSET = 22;
        constexpr   int THT_TDC0AD2_DF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_DR1 = 0x300000;
        constexpr   int THT_TDC0AD2_DR1_OFFSET = 20;
        constexpr   int THT_TDC0AD2_DR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_CA8 = 0xf0000;
        constexpr   int THT_TDC0AD2_CA8_OFFSET = 16;
        constexpr   int THT_TDC0AD2_CA8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_CA7 = 0xf000;
        constexpr   int THT_TDC0AD2_CA7_OFFSET = 12;
        constexpr   int THT_TDC0AD2_CA7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_DISABLE = 0xff8;
        constexpr   int THT_TDC0AD2_DISABLE_OFFSET = 3;
        constexpr   int THT_TDC0AD2_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_RMODE = 0x4;
        constexpr   int THT_TDC0AD2_RMODE_OFFSET = 2;
        constexpr   int THT_TDC0AD2_RMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD2_IMODE = 0x2;
        constexpr   int THT_TDC0AD2_IMODE_OFFSET = 1;
        constexpr   int THT_TDC0AD2_IMODE_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD3
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD3 = 0x90c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_GTEST = 0x8000000;
        constexpr   int THT_TDC0AD3_GTEST_OFFSET = 27;
        constexpr   int THT_TDC0AD3_GTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_RASPEED2 = 0x6000000;
        constexpr   int THT_TDC0AD3_RASPEED2_OFFSET = 25;
        constexpr   int THT_TDC0AD3_RASPEED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_RASPEED1 = 0x1800000;
        constexpr   int THT_TDC0AD3_RASPEED1_OFFSET = 23;
        constexpr   int THT_TDC0AD3_RASPEED1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_RASPEED0 = 0x600000;
        constexpr   int THT_TDC0AD3_RASPEED0_OFFSET = 21;
        constexpr   int THT_TDC0AD3_RASPEED0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_DELT8 = 0x180000;
        constexpr   int THT_TDC0AD3_DELT8_OFFSET = 19;
        constexpr   int THT_TDC0AD3_DELT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_DELT7 = 0x60000;
        constexpr   int THT_TDC0AD3_DELT7_OFFSET = 17;
        constexpr   int THT_TDC0AD3_DELT7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_DELT6 = 0x18000;
        constexpr   int THT_TDC0AD3_DELT6_OFFSET = 15;
        constexpr   int THT_TDC0AD3_DELT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_DELT5 = 0x6000;
        constexpr   int THT_TDC0AD3_DELT5_OFFSET = 13;
        constexpr   int THT_TDC0AD3_DELT5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_DELT4 = 0x1800;
        constexpr   int THT_TDC0AD3_DELT4_OFFSET = 11;
        constexpr   int THT_TDC0AD3_DELT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_DELT3 = 0x600;
        constexpr   int THT_TDC0AD3_DELT3_OFFSET = 9;
        constexpr   int THT_TDC0AD3_DELT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_DELT2 = 0x180;
        constexpr   int THT_TDC0AD3_DELT2_OFFSET = 7;
        constexpr   int THT_TDC0AD3_DELT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD3_DELT1 = 0x60;
        constexpr   int THT_TDC0AD3_DELT1_OFFSET = 5;
        constexpr   int THT_TDC0AD3_DELT1_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD4
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD4 = 0x910;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_MTMRSTOP = 0x8000000;
        constexpr   int THT_TDC0AD4_MTMRSTOP_OFFSET = 27;
        constexpr   int THT_TDC0AD4_MTMRSTOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_MTMRSTRT = 0x4000000;
        constexpr   int THT_TDC0AD4_MTMRSTRT_OFFSET = 26;
        constexpr   int THT_TDC0AD4_MTMRSTRT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_EFLAGHIZN = 0x2000000;
        constexpr   int THT_TDC0AD4_EFLAGHIZN_OFFSET = 25;
        constexpr   int THT_TDC0AD4_EFLAGHIZN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_ATS = 0x1000000;
        constexpr   int THT_TDC0AD4_ATS_OFFSET = 24;
        constexpr   int THT_TDC0AD4_ATS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_PRST = 0x800000;
        constexpr   int THT_TDC0AD4_PRST_OFFSET = 23;
        constexpr   int THT_TDC0AD4_PRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_MRST = 0x400000;
        constexpr   int THT_TDC0AD4_MRST_OFFSET = 22;
        constexpr   int THT_TDC0AD4_MRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_RASPEED8 = 0x300000;
        constexpr   int THT_TDC0AD4_RASPEED8_OFFSET = 20;
        constexpr   int THT_TDC0AD4_RASPEED8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_RASPEED7 = 0xc0000;
        constexpr   int THT_TDC0AD4_RASPEED7_OFFSET = 18;
        constexpr   int THT_TDC0AD4_RASPEED7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_RASPEED6 = 0x30000;
        constexpr   int THT_TDC0AD4_RASPEED6_OFFSET = 16;
        constexpr   int THT_TDC0AD4_RASPEED6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_RASPEED5 = 0xc000;
        constexpr   int THT_TDC0AD4_RASPEED5_OFFSET = 14;
        constexpr   int THT_TDC0AD4_RASPEED5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_RASPEED4 = 0x3000;
        constexpr   int THT_TDC0AD4_RASPEED4_OFFSET = 12;
        constexpr   int THT_TDC0AD4_RASPEED4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_RASPEED3 = 0xc00;
        constexpr   int THT_TDC0AD4_RASPEED3_OFFSET = 10;
        constexpr   int THT_TDC0AD4_RASPEED3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_QUIET = 0x100;
        constexpr   int THT_TDC0AD4_QUIET_OFFSET = 8;
        constexpr   int THT_TDC0AD4_QUIET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD4_STARTTIMER = 0xff;
        constexpr   int THT_TDC0AD4_STARTTIMER_OFFSET = 0;
        constexpr   int THT_TDC0AD4_STARTTIMER_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD5
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD5 = 0x914;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD5_STRT_RETRIG = 0x8000000;
        constexpr   int THT_TDC0AD5_STRT_RETRIG_OFFSET = 27;
        constexpr   int THT_TDC0AD5_STRT_RETRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD5_POENTRIG = 0x4000000;
        constexpr   int THT_TDC0AD5_POENTRIG_OFFSET = 26;
        constexpr   int THT_TDC0AD5_POENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD5_MOENTRIG = 0x2000000;
        constexpr   int THT_TDC0AD5_MOENTRIG_OFFSET = 25;
        constexpr   int THT_TDC0AD5_MOENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD5_PALUTRIG = 0x1000000;
        constexpr   int THT_TDC0AD5_PALUTRIG_OFFSET = 24;
        constexpr   int THT_TDC0AD5_PALUTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD5_MALUTRIG = 0x800000;
        constexpr   int THT_TDC0AD5_MALUTRIG_OFFSET = 23;
        constexpr   int THT_TDC0AD5_MALUTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD5_STRTDIS = 0x400000;
        constexpr   int THT_TDC0AD5_STRTDIS_OFFSET = 22;
        constexpr   int THT_TDC0AD5_STRTDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD5_STOPDIS = 0x200000;
        constexpr   int THT_TDC0AD5_STOPDIS_OFFSET = 21;
        constexpr   int THT_TDC0AD5_STOPDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD5_STRTOFF = 0x3ffff;
        constexpr   int THT_TDC0AD5_STRTOFF_OFFSET = 0;
        constexpr   int THT_TDC0AD5_STRTOFF_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD6
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD6 = 0x918;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD6_POWERONECL = 0x8000000;
        constexpr   int THT_TDC0AD6_POWERONECL_OFFSET = 27;
        constexpr   int THT_TDC0AD6_POWERONECL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD6_INSELECL = 0x4000000;
        constexpr   int THT_TDC0AD6_INSELECL_OFFSET = 26;
        constexpr   int THT_TDC0AD6_INSELECL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD6_FILL = 0xff;
        constexpr   int THT_TDC0AD6_FILL_OFFSET = 0;
        constexpr   int THT_TDC0AD6_FILL_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD7
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD7 = 0x91c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD7_MTIMER = 0xfff8000;
        constexpr   int THT_TDC0AD7_MTIMER_OFFSET = 15;
        constexpr   int THT_TDC0AD7_MTIMER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD7_SERVICE = 0x4000;
        constexpr   int THT_TDC0AD7_SERVICE_OFFSET = 14;
        constexpr   int THT_TDC0AD7_SERVICE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD7_TRACK = 0x2000;
        constexpr   int THT_TDC0AD7_TRACK_OFFSET = 13;
        constexpr   int THT_TDC0AD7_TRACK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD7_NEGPHASE = 0x1000;
        constexpr   int THT_TDC0AD7_NEGPHASE_OFFSET = 12;
        constexpr   int THT_TDC0AD7_NEGPHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD7_RESADJ = 0x800;
        constexpr   int THT_TDC0AD7_RESADJ_OFFSET = 11;
        constexpr   int THT_TDC0AD7_RESADJ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD7_REFCLKDIV = 0x700;
        constexpr   int THT_TDC0AD7_REFCLKDIV_OFFSET = 8;
        constexpr   int THT_TDC0AD7_REFCLKDIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD7_HSDIV = 0xff;
        constexpr   int THT_TDC0AD7_HSDIV_OFFSET = 0;
        constexpr   int THT_TDC0AD7_HSDIV_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD8R
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD8R = 0x920;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD8R_IFIFO1 = 0x7fffff;
        constexpr   int THT_TDC0AD8R_IFIFO1_OFFSET = 0;
        constexpr   int THT_TDC0AD8R_IFIFO1_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD8I
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD8I = 0x924;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD8I_CC1 = 0xc000000;
        constexpr   int THT_TDC0AD8I_CC1_OFFSET = 26;
        constexpr   int THT_TDC0AD8I_CC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD8I_STRT1 = 0x3fc0000;
        constexpr   int THT_TDC0AD8I_STRT1_OFFSET = 18;
        constexpr   int THT_TDC0AD8I_STRT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD8I_SLOP1 = 0x20000;
        constexpr   int THT_TDC0AD8I_SLOP1_OFFSET = 17;
        constexpr   int THT_TDC0AD8I_SLOP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD8I_IFIFO1 = 0x1ffff;
        constexpr   int THT_TDC0AD8I_IFIFO1_OFFSET = 0;
        constexpr   int THT_TDC0AD8I_IFIFO1_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD9R
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD9R = 0x928;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD9R_IFIFO2 = 0x7fffff;
        constexpr   int THT_TDC0AD9R_IFIFO2_OFFSET = 0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD9I
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD9I = 0x92c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD9I_CHACODE2 = 0xc000000;
        constexpr   int THT_TDC0AD9I_CHACODE2_OFFSET = 26;
        constexpr   int THT_TDC0AD9I_CHACODE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD9I_START2 = 0x3fc0000;
        constexpr   int THT_TDC0AD9I_START2_OFFSET = 18;
        constexpr   int THT_TDC0AD9I_START2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD9I_SLOP2 = 0x20000;
        constexpr   int THT_TDC0AD9I_SLOP2_OFFSET = 17;
        constexpr   int THT_TDC0AD9I_SLOP2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD9I_IFIFO2 = 0x1ffff;
        constexpr   int THT_TDC0AD9I_IFIFO2_OFFSET = 0;
        constexpr   int THT_TDC0AD9I_IFIFO2_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD10
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD10 = 0x930;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD10_STRT = 0x1ffff;
        constexpr   int THT_TDC0AD10_STRT_OFFSET = 0;
        constexpr   int THT_TDC0AD10_STRT_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD11
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD11 = 0x934;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD11_NOTLOCKERRU = 0x4000000;
        constexpr   int THT_TDC0AD11_NOTLOCKERRU_OFFSET = 26;
        constexpr   int THT_TDC0AD11_NOTLOCKERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD11_IFIFOERRU = 0x3000000;
        constexpr   int THT_TDC0AD11_IFIFOERRU_OFFSET = 24;
        constexpr   int THT_TDC0AD11_IFIFOERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD11_HFIFOERRU = 0xff0000;
        constexpr   int THT_TDC0AD11_HFIFOERRU_OFFSET = 16;
        constexpr   int THT_TDC0AD11_HFIFOERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD11_STOPCOUNTER1 = 0xff00;
        constexpr   int THT_TDC0AD11_STOPCOUNTER1_OFFSET = 8;
        constexpr   int THT_TDC0AD11_STOPCOUNTER1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD11_STOPCOUNTER0 = 0xff;
        constexpr   int THT_TDC0AD11_STOPCOUNTER0_OFFSET = 0;
        constexpr   int THT_TDC0AD11_STOPCOUNTER0_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD12
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD12 = 0x938;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_SERVICE = 0x8000000;
        constexpr   int THT_TDC0AD12_SERVICE_OFFSET = 27;
        constexpr   int THT_TDC0AD12_SERVICE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_START_U = 0x4000000;
        constexpr   int THT_TDC0AD12_START_U_OFFSET = 26;
        constexpr   int THT_TDC0AD12_START_U_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_TIMERFLAGU = 0x2000000;
        constexpr   int THT_TDC0AD12_TIMERFLAGU_OFFSET = 25;
        constexpr   int THT_TDC0AD12_TIMERFLAGU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_HFIFOEU = 0x1000000;
        constexpr   int THT_TDC0AD12_HFIFOEU_OFFSET = 24;
        constexpr   int THT_TDC0AD12_HFIFOEU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_NOTLOCKLNTU = 0x800000;
        constexpr   int THT_TDC0AD12_NOTLOCKLNTU_OFFSET = 23;
        constexpr   int THT_TDC0AD12_NOTLOCKLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_IFIFOLNTU = 0x600000;
        constexpr   int THT_TDC0AD12_IFIFOLNTU_OFFSET = 21;
        constexpr   int THT_TDC0AD12_IFIFOLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_HFIFOLNTU = 0x1fe000;
        constexpr   int THT_TDC0AD12_HFIFOLNTU_OFFSET = 13;
        constexpr   int THT_TDC0AD12_HFIFOLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_TIMERFLAG = 0x1000;
        constexpr   int THT_TDC0AD12_TIMERFLAG_OFFSET = 12;
        constexpr   int THT_TDC0AD12_TIMERFLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_HFIFOE = 0x800;
        constexpr   int THT_TDC0AD12_HFIFOE_OFFSET = 11;
        constexpr   int THT_TDC0AD12_HFIFOE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_NOTLOCKED = 0x400;
        constexpr   int THT_TDC0AD12_NOTLOCKED_OFFSET = 10;
        constexpr   int THT_TDC0AD12_NOTLOCKED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_IFIFOFULL = 0x300;
        constexpr   int THT_TDC0AD12_IFIFOFULL_OFFSET = 8;
        constexpr   int THT_TDC0AD12_IFIFOFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD12_HFIFOFULL = 0xff;
        constexpr   int THT_TDC0AD12_HFIFOFULL_OFFSET = 0;
        constexpr   int THT_TDC0AD12_HFIFOFULL_RESET = 0x0;
        // Definitions for THC_Page9_THC_P9::THT_TDC0AD14
        constexpr  XDB::REG_ADDR_TYPE THT_TDC0AD14 = 0x93c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD14_WRITE0 = 0xfffffe0;
        constexpr   int THT_TDC0AD14_WRITE0_OFFSET = 5;
        constexpr   int THT_TDC0AD14_WRITE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD14_BM = 0x10;
        constexpr   int THT_TDC0AD14_BM_OFFSET = 4;
        constexpr   int THT_TDC0AD14_BM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC0AD14_SERVICE = 0xf;
        constexpr   int THT_TDC0AD14_SERVICE_OFFSET = 0;
        constexpr   int THT_TDC0AD14_SERVICE_RESET = 0x0;
      // End Module THC_Page9
      // Begin Module THC_PageA
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD0
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD0 = 0xa00;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_TFALLEN = 0xff80000;
        constexpr   int THT_TDC1AD0_TFALLEN_OFFSET = 19;
        constexpr   int THT_TDC1AD0_TFALLEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_TRISEEN = 0x7fc00;
        constexpr   int THT_TDC1AD0_TRISEEN_OFFSET = 10;
        constexpr   int THT_TDC1AD0_TRISEEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_HQSEL = 0x380;
        constexpr   int THT_TDC1AD0_HQSEL_OFFSET = 7;
        constexpr   int THT_TDC1AD0_HQSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_FALLEN2 = 0x40;
        constexpr   int THT_TDC1AD0_FALLEN2_OFFSET = 6;
        constexpr   int THT_TDC1AD0_FALLEN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_RISEEN2 = 0x20;
        constexpr   int THT_TDC1AD0_RISEEN2_OFFSET = 5;
        constexpr   int THT_TDC1AD0_RISEEN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_FALLEN1 = 0x10;
        constexpr   int THT_TDC1AD0_FALLEN1_OFFSET = 4;
        constexpr   int THT_TDC1AD0_FALLEN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_RISEEN1 = 0x8;
        constexpr   int THT_TDC1AD0_RISEEN1_OFFSET = 3;
        constexpr   int THT_TDC1AD0_RISEEN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_FALLEN0 = 0x4;
        constexpr   int THT_TDC1AD0_FALLEN0_OFFSET = 2;
        constexpr   int THT_TDC1AD0_FALLEN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_RISEEN0 = 0x2;
        constexpr   int THT_TDC1AD0_RISEEN0_OFFSET = 1;
        constexpr   int THT_TDC1AD0_RISEEN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD0_R0SC = 0x1;
        constexpr   int THT_TDC1AD0_R0SC_OFFSET = 0;
        constexpr   int THT_TDC1AD0_R0SC_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD1
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD1 = 0xa04;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD1_CA6 = 0xf000000;
        constexpr   int THT_TDC1AD1_CA6_OFFSET = 24;
        constexpr   int THT_TDC1AD1_CA6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD1_CA5 = 0xf00000;
        constexpr   int THT_TDC1AD1_CA5_OFFSET = 20;
        constexpr   int THT_TDC1AD1_CA5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD1_CA4 = 0xf0000;
        constexpr   int THT_TDC1AD1_CA4_OFFSET = 16;
        constexpr   int THT_TDC1AD1_CA4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD1_CA3 = 0xf000;
        constexpr   int THT_TDC1AD1_CA3_OFFSET = 12;
        constexpr   int THT_TDC1AD1_CA3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD1_CA2 = 0xf00;
        constexpr   int THT_TDC1AD1_CA2_OFFSET = 8;
        constexpr   int THT_TDC1AD1_CA2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD1_CA1 = 0xf0;
        constexpr   int THT_TDC1AD1_CA1_OFFSET = 4;
        constexpr   int THT_TDC1AD1_CA1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD1_CA0 = 0xf;
        constexpr   int THT_TDC1AD1_CA0_OFFSET = 0;
        constexpr   int THT_TDC1AD1_CA0_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD2
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD2 = 0xa08;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_DF2 = 0xc000000;
        constexpr   int THT_TDC1AD2_DF2_OFFSET = 26;
        constexpr   int THT_TDC1AD2_DF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_DR2 = 0x3000000;
        constexpr   int THT_TDC1AD2_DR2_OFFSET = 24;
        constexpr   int THT_TDC1AD2_DR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_DF1 = 0xc00000;
        constexpr   int THT_TDC1AD2_DF1_OFFSET = 22;
        constexpr   int THT_TDC1AD2_DF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_DR1 = 0x300000;
        constexpr   int THT_TDC1AD2_DR1_OFFSET = 20;
        constexpr   int THT_TDC1AD2_DR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_CA8 = 0xf0000;
        constexpr   int THT_TDC1AD2_CA8_OFFSET = 16;
        constexpr   int THT_TDC1AD2_CA8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_CA7 = 0xf000;
        constexpr   int THT_TDC1AD2_CA7_OFFSET = 12;
        constexpr   int THT_TDC1AD2_CA7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_DISABLE = 0xff8;
        constexpr   int THT_TDC1AD2_DISABLE_OFFSET = 3;
        constexpr   int THT_TDC1AD2_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_RMODE = 0x4;
        constexpr   int THT_TDC1AD2_RMODE_OFFSET = 2;
        constexpr   int THT_TDC1AD2_RMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD2_IMODE = 0x2;
        constexpr   int THT_TDC1AD2_IMODE_OFFSET = 1;
        constexpr   int THT_TDC1AD2_IMODE_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD3
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD3 = 0xa0c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_GTEST = 0x8000000;
        constexpr   int THT_TDC1AD3_GTEST_OFFSET = 27;
        constexpr   int THT_TDC1AD3_GTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_RASPEED2 = 0x6000000;
        constexpr   int THT_TDC1AD3_RASPEED2_OFFSET = 25;
        constexpr   int THT_TDC1AD3_RASPEED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_RASPEED1 = 0x1800000;
        constexpr   int THT_TDC1AD3_RASPEED1_OFFSET = 23;
        constexpr   int THT_TDC1AD3_RASPEED1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_RASPEED0 = 0x600000;
        constexpr   int THT_TDC1AD3_RASPEED0_OFFSET = 21;
        constexpr   int THT_TDC1AD3_RASPEED0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_DELT8 = 0x180000;
        constexpr   int THT_TDC1AD3_DELT8_OFFSET = 19;
        constexpr   int THT_TDC1AD3_DELT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_DELT7 = 0x60000;
        constexpr   int THT_TDC1AD3_DELT7_OFFSET = 17;
        constexpr   int THT_TDC1AD3_DELT7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_DELT6 = 0x18000;
        constexpr   int THT_TDC1AD3_DELT6_OFFSET = 15;
        constexpr   int THT_TDC1AD3_DELT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_DELT5 = 0x6000;
        constexpr   int THT_TDC1AD3_DELT5_OFFSET = 13;
        constexpr   int THT_TDC1AD3_DELT5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_DELT4 = 0x1800;
        constexpr   int THT_TDC1AD3_DELT4_OFFSET = 11;
        constexpr   int THT_TDC1AD3_DELT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_DELT3 = 0x600;
        constexpr   int THT_TDC1AD3_DELT3_OFFSET = 9;
        constexpr   int THT_TDC1AD3_DELT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_DELT2 = 0x180;
        constexpr   int THT_TDC1AD3_DELT2_OFFSET = 7;
        constexpr   int THT_TDC1AD3_DELT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD3_DELT1 = 0x60;
        constexpr   int THT_TDC1AD3_DELT1_OFFSET = 5;
        constexpr   int THT_TDC1AD3_DELT1_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD4
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD4 = 0xa10;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_MTMRSTOP = 0x8000000;
        constexpr   int THT_TDC1AD4_MTMRSTOP_OFFSET = 27;
        constexpr   int THT_TDC1AD4_MTMRSTOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_MTMRSTRT = 0x4000000;
        constexpr   int THT_TDC1AD4_MTMRSTRT_OFFSET = 26;
        constexpr   int THT_TDC1AD4_MTMRSTRT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_EFLAGHIZN = 0x2000000;
        constexpr   int THT_TDC1AD4_EFLAGHIZN_OFFSET = 25;
        constexpr   int THT_TDC1AD4_EFLAGHIZN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_ATS = 0x1000000;
        constexpr   int THT_TDC1AD4_ATS_OFFSET = 24;
        constexpr   int THT_TDC1AD4_ATS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_PRST = 0x800000;
        constexpr   int THT_TDC1AD4_PRST_OFFSET = 23;
        constexpr   int THT_TDC1AD4_PRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_MRST = 0x400000;
        constexpr   int THT_TDC1AD4_MRST_OFFSET = 22;
        constexpr   int THT_TDC1AD4_MRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_RASPEED8 = 0x300000;
        constexpr   int THT_TDC1AD4_RASPEED8_OFFSET = 20;
        constexpr   int THT_TDC1AD4_RASPEED8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_RASPEED7 = 0xc0000;
        constexpr   int THT_TDC1AD4_RASPEED7_OFFSET = 18;
        constexpr   int THT_TDC1AD4_RASPEED7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_RASPEED6 = 0x30000;
        constexpr   int THT_TDC1AD4_RASPEED6_OFFSET = 16;
        constexpr   int THT_TDC1AD4_RASPEED6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_RASPEED5 = 0xc000;
        constexpr   int THT_TDC1AD4_RASPEED5_OFFSET = 14;
        constexpr   int THT_TDC1AD4_RASPEED5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_RASPEED4 = 0x3000;
        constexpr   int THT_TDC1AD4_RASPEED4_OFFSET = 12;
        constexpr   int THT_TDC1AD4_RASPEED4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_RASPEED3 = 0xc00;
        constexpr   int THT_TDC1AD4_RASPEED3_OFFSET = 10;
        constexpr   int THT_TDC1AD4_RASPEED3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_QUIET = 0x100;
        constexpr   int THT_TDC1AD4_QUIET_OFFSET = 8;
        constexpr   int THT_TDC1AD4_QUIET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD4_STARTTIMER = 0xff;
        constexpr   int THT_TDC1AD4_STARTTIMER_OFFSET = 0;
        constexpr   int THT_TDC1AD4_STARTTIMER_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD5
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD5 = 0xa14;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD5_STRT_RETRIG = 0x8000000;
        constexpr   int THT_TDC1AD5_STRT_RETRIG_OFFSET = 27;
        constexpr   int THT_TDC1AD5_STRT_RETRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD5_POENTRIG = 0x4000000;
        constexpr   int THT_TDC1AD5_POENTRIG_OFFSET = 26;
        constexpr   int THT_TDC1AD5_POENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD5_MOENTRIG = 0x2000000;
        constexpr   int THT_TDC1AD5_MOENTRIG_OFFSET = 25;
        constexpr   int THT_TDC1AD5_MOENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD5_PALUTRIG = 0x1000000;
        constexpr   int THT_TDC1AD5_PALUTRIG_OFFSET = 24;
        constexpr   int THT_TDC1AD5_PALUTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD5_MALUTRIG = 0x800000;
        constexpr   int THT_TDC1AD5_MALUTRIG_OFFSET = 23;
        constexpr   int THT_TDC1AD5_MALUTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD5_STRTDIS = 0x400000;
        constexpr   int THT_TDC1AD5_STRTDIS_OFFSET = 22;
        constexpr   int THT_TDC1AD5_STRTDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD5_STOPDIS = 0x200000;
        constexpr   int THT_TDC1AD5_STOPDIS_OFFSET = 21;
        constexpr   int THT_TDC1AD5_STOPDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD5_STRTOFF = 0x3ffff;
        constexpr   int THT_TDC1AD5_STRTOFF_OFFSET = 0;
        constexpr   int THT_TDC1AD5_STRTOFF_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD6
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD6 = 0xa18;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD6_POWERONECL = 0x8000000;
        constexpr   int THT_TDC1AD6_POWERONECL_OFFSET = 27;
        constexpr   int THT_TDC1AD6_POWERONECL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD6_INSELECL = 0x4000000;
        constexpr   int THT_TDC1AD6_INSELECL_OFFSET = 26;
        constexpr   int THT_TDC1AD6_INSELECL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD6_FILL = 0xff;
        constexpr   int THT_TDC1AD6_FILL_OFFSET = 0;
        constexpr   int THT_TDC1AD6_FILL_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD7
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD7 = 0xa1c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD7_MTIMER = 0xfff8000;
        constexpr   int THT_TDC1AD7_MTIMER_OFFSET = 15;
        constexpr   int THT_TDC1AD7_MTIMER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD7_SERVICE = 0x4000;
        constexpr   int THT_TDC1AD7_SERVICE_OFFSET = 14;
        constexpr   int THT_TDC1AD7_SERVICE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD7_TRACK = 0x2000;
        constexpr   int THT_TDC1AD7_TRACK_OFFSET = 13;
        constexpr   int THT_TDC1AD7_TRACK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD7_NEGPHASE = 0x1000;
        constexpr   int THT_TDC1AD7_NEGPHASE_OFFSET = 12;
        constexpr   int THT_TDC1AD7_NEGPHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD7_RESADJ = 0x800;
        constexpr   int THT_TDC1AD7_RESADJ_OFFSET = 11;
        constexpr   int THT_TDC1AD7_RESADJ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD7_REFCLKDIV = 0x700;
        constexpr   int THT_TDC1AD7_REFCLKDIV_OFFSET = 8;
        constexpr   int THT_TDC1AD7_REFCLKDIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD7_HSDIV = 0xff;
        constexpr   int THT_TDC1AD7_HSDIV_OFFSET = 0;
        constexpr   int THT_TDC1AD7_HSDIV_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD8R
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD8R = 0xa20;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD8R_IFIFO1 = 0x7fffff;
        constexpr   int THT_TDC1AD8R_IFIFO1_OFFSET = 0;
        constexpr   int THT_TDC1AD8R_IFIFO1_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD8I
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD8I = 0xa24;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD8I_CC1 = 0xc000000;
        constexpr   int THT_TDC1AD8I_CC1_OFFSET = 26;
        constexpr   int THT_TDC1AD8I_CC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD8I_STRT1 = 0x3fc0000;
        constexpr   int THT_TDC1AD8I_STRT1_OFFSET = 18;
        constexpr   int THT_TDC1AD8I_STRT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD8I_SLOP1 = 0x20000;
        constexpr   int THT_TDC1AD8I_SLOP1_OFFSET = 17;
        constexpr   int THT_TDC1AD8I_SLOP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD8I_IFIFO1 = 0x1ffff;
        constexpr   int THT_TDC1AD8I_IFIFO1_OFFSET = 0;
        constexpr   int THT_TDC1AD8I_IFIFO1_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD9R
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD9R = 0xa28;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD9R_IFIFO2 = 0x7fffff;
        constexpr   int THT_TDC1AD9R_IFIFO2_OFFSET = 0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD9I
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD9I = 0xa2c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD9I_CHACODE2 = 0xc000000;
        constexpr   int THT_TDC1AD9I_CHACODE2_OFFSET = 26;
        constexpr   int THT_TDC1AD9I_CHACODE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD9I_START2 = 0x3fc0000;
        constexpr   int THT_TDC1AD9I_START2_OFFSET = 18;
        constexpr   int THT_TDC1AD9I_START2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD9I_SLOP2 = 0x20000;
        constexpr   int THT_TDC1AD9I_SLOP2_OFFSET = 17;
        constexpr   int THT_TDC1AD9I_SLOP2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD9I_IFIFO2 = 0x1ffff;
        constexpr   int THT_TDC1AD9I_IFIFO2_OFFSET = 0;
        constexpr   int THT_TDC1AD9I_IFIFO2_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD10
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD10 = 0xa30;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD10_STRT = 0x1ffff;
        constexpr   int THT_TDC1AD10_STRT_OFFSET = 0;
        constexpr   int THT_TDC1AD10_STRT_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD11
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD11 = 0xa34;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD11_NOTLOCKERRU = 0x4000000;
        constexpr   int THT_TDC1AD11_NOTLOCKERRU_OFFSET = 26;
        constexpr   int THT_TDC1AD11_NOTLOCKERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD11_IFIFOERRU = 0x3000000;
        constexpr   int THT_TDC1AD11_IFIFOERRU_OFFSET = 24;
        constexpr   int THT_TDC1AD11_IFIFOERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD11_HFIFOERRU = 0xff0000;
        constexpr   int THT_TDC1AD11_HFIFOERRU_OFFSET = 16;
        constexpr   int THT_TDC1AD11_HFIFOERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD11_STOPCOUNTER1 = 0xff00;
        constexpr   int THT_TDC1AD11_STOPCOUNTER1_OFFSET = 8;
        constexpr   int THT_TDC1AD11_STOPCOUNTER1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD11_STOPCOUNTER0 = 0xff;
        constexpr   int THT_TDC1AD11_STOPCOUNTER0_OFFSET = 0;
        constexpr   int THT_TDC1AD11_STOPCOUNTER0_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD12
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD12 = 0xa38;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_SERVICE = 0x8000000;
        constexpr   int THT_TDC1AD12_SERVICE_OFFSET = 27;
        constexpr   int THT_TDC1AD12_SERVICE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_START_U = 0x4000000;
        constexpr   int THT_TDC1AD12_START_U_OFFSET = 26;
        constexpr   int THT_TDC1AD12_START_U_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_TIMERFLAGU = 0x2000000;
        constexpr   int THT_TDC1AD12_TIMERFLAGU_OFFSET = 25;
        constexpr   int THT_TDC1AD12_TIMERFLAGU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_HFIFOEU = 0x1000000;
        constexpr   int THT_TDC1AD12_HFIFOEU_OFFSET = 24;
        constexpr   int THT_TDC1AD12_HFIFOEU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_NOTLOCKLNTU = 0x800000;
        constexpr   int THT_TDC1AD12_NOTLOCKLNTU_OFFSET = 23;
        constexpr   int THT_TDC1AD12_NOTLOCKLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_IFIFOLNTU = 0x600000;
        constexpr   int THT_TDC1AD12_IFIFOLNTU_OFFSET = 21;
        constexpr   int THT_TDC1AD12_IFIFOLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_HFIFOLNTU = 0x1fe000;
        constexpr   int THT_TDC1AD12_HFIFOLNTU_OFFSET = 13;
        constexpr   int THT_TDC1AD12_HFIFOLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_TIMERFLAG = 0x1000;
        constexpr   int THT_TDC1AD12_TIMERFLAG_OFFSET = 12;
        constexpr   int THT_TDC1AD12_TIMERFLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_HFIFOE = 0x800;
        constexpr   int THT_TDC1AD12_HFIFOE_OFFSET = 11;
        constexpr   int THT_TDC1AD12_HFIFOE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_NOTLOCKED = 0x400;
        constexpr   int THT_TDC1AD12_NOTLOCKED_OFFSET = 10;
        constexpr   int THT_TDC1AD12_NOTLOCKED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_IFIFOFULL = 0x300;
        constexpr   int THT_TDC1AD12_IFIFOFULL_OFFSET = 8;
        constexpr   int THT_TDC1AD12_IFIFOFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD12_HFIFOFULL = 0xff;
        constexpr   int THT_TDC1AD12_HFIFOFULL_OFFSET = 0;
        constexpr   int THT_TDC1AD12_HFIFOFULL_RESET = 0x0;
        // Definitions for THC_PageA_THC_PA::THT_TDC1AD14
        constexpr  XDB::REG_ADDR_TYPE THT_TDC1AD14 = 0xa3c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD14_WRITE0 = 0xfffffe0;
        constexpr   int THT_TDC1AD14_WRITE0_OFFSET = 5;
        constexpr   int THT_TDC1AD14_WRITE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD14_BM = 0x10;
        constexpr   int THT_TDC1AD14_BM_OFFSET = 4;
        constexpr   int THT_TDC1AD14_BM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC1AD14_SERVICE = 0xf;
        constexpr   int THT_TDC1AD14_SERVICE_OFFSET = 0;
        constexpr   int THT_TDC1AD14_SERVICE_RESET = 0x0;
      // End Module THC_PageA
      // Begin Module THC_PageB
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD0
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD0 = 0xb00;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_TFALLEN = 0xff80000;
        constexpr   int THT_TDC2AD0_TFALLEN_OFFSET = 19;
        constexpr   int THT_TDC2AD0_TFALLEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_TRISEEN = 0x7fc00;
        constexpr   int THT_TDC2AD0_TRISEEN_OFFSET = 10;
        constexpr   int THT_TDC2AD0_TRISEEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_HQSEL = 0x380;
        constexpr   int THT_TDC2AD0_HQSEL_OFFSET = 7;
        constexpr   int THT_TDC2AD0_HQSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_FALLEN2 = 0x40;
        constexpr   int THT_TDC2AD0_FALLEN2_OFFSET = 6;
        constexpr   int THT_TDC2AD0_FALLEN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_RISEEN2 = 0x20;
        constexpr   int THT_TDC2AD0_RISEEN2_OFFSET = 5;
        constexpr   int THT_TDC2AD0_RISEEN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_FALLEN1 = 0x10;
        constexpr   int THT_TDC2AD0_FALLEN1_OFFSET = 4;
        constexpr   int THT_TDC2AD0_FALLEN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_RISEEN1 = 0x8;
        constexpr   int THT_TDC2AD0_RISEEN1_OFFSET = 3;
        constexpr   int THT_TDC2AD0_RISEEN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_FALLEN0 = 0x4;
        constexpr   int THT_TDC2AD0_FALLEN0_OFFSET = 2;
        constexpr   int THT_TDC2AD0_FALLEN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_RISEEN0 = 0x2;
        constexpr   int THT_TDC2AD0_RISEEN0_OFFSET = 1;
        constexpr   int THT_TDC2AD0_RISEEN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD0_R0SC = 0x1;
        constexpr   int THT_TDC2AD0_R0SC_OFFSET = 0;
        constexpr   int THT_TDC2AD0_R0SC_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD1
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD1 = 0xb04;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD1_CA6 = 0xf000000;
        constexpr   int THT_TDC2AD1_CA6_OFFSET = 24;
        constexpr   int THT_TDC2AD1_CA6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD1_CA5 = 0xf00000;
        constexpr   int THT_TDC2AD1_CA5_OFFSET = 20;
        constexpr   int THT_TDC2AD1_CA5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD1_CA4 = 0xf0000;
        constexpr   int THT_TDC2AD1_CA4_OFFSET = 16;
        constexpr   int THT_TDC2AD1_CA4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD1_CA3 = 0xf000;
        constexpr   int THT_TDC2AD1_CA3_OFFSET = 12;
        constexpr   int THT_TDC2AD1_CA3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD1_CA2 = 0xf00;
        constexpr   int THT_TDC2AD1_CA2_OFFSET = 8;
        constexpr   int THT_TDC2AD1_CA2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD1_CA1 = 0xf0;
        constexpr   int THT_TDC2AD1_CA1_OFFSET = 4;
        constexpr   int THT_TDC2AD1_CA1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD1_CA0 = 0xf;
        constexpr   int THT_TDC2AD1_CA0_OFFSET = 0;
        constexpr   int THT_TDC2AD1_CA0_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD2
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD2 = 0xb08;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_DF2 = 0xc000000;
        constexpr   int THT_TDC2AD2_DF2_OFFSET = 26;
        constexpr   int THT_TDC2AD2_DF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_DR2 = 0x3000000;
        constexpr   int THT_TDC2AD2_DR2_OFFSET = 24;
        constexpr   int THT_TDC2AD2_DR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_DF1 = 0xc00000;
        constexpr   int THT_TDC2AD2_DF1_OFFSET = 22;
        constexpr   int THT_TDC2AD2_DF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_DR1 = 0x300000;
        constexpr   int THT_TDC2AD2_DR1_OFFSET = 20;
        constexpr   int THT_TDC2AD2_DR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_CA8 = 0xf0000;
        constexpr   int THT_TDC2AD2_CA8_OFFSET = 16;
        constexpr   int THT_TDC2AD2_CA8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_CA7 = 0xf000;
        constexpr   int THT_TDC2AD2_CA7_OFFSET = 12;
        constexpr   int THT_TDC2AD2_CA7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_DISABLE = 0xff8;
        constexpr   int THT_TDC2AD2_DISABLE_OFFSET = 3;
        constexpr   int THT_TDC2AD2_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_RMODE = 0x4;
        constexpr   int THT_TDC2AD2_RMODE_OFFSET = 2;
        constexpr   int THT_TDC2AD2_RMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD2_IMODE = 0x2;
        constexpr   int THT_TDC2AD2_IMODE_OFFSET = 1;
        constexpr   int THT_TDC2AD2_IMODE_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD3
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD3 = 0xb0c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_GTEST = 0x8000000;
        constexpr   int THT_TDC2AD3_GTEST_OFFSET = 27;
        constexpr   int THT_TDC2AD3_GTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_RASPEED2 = 0x6000000;
        constexpr   int THT_TDC2AD3_RASPEED2_OFFSET = 25;
        constexpr   int THT_TDC2AD3_RASPEED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_RASPEED1 = 0x1800000;
        constexpr   int THT_TDC2AD3_RASPEED1_OFFSET = 23;
        constexpr   int THT_TDC2AD3_RASPEED1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_RASPEED0 = 0x600000;
        constexpr   int THT_TDC2AD3_RASPEED0_OFFSET = 21;
        constexpr   int THT_TDC2AD3_RASPEED0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_DELT8 = 0x180000;
        constexpr   int THT_TDC2AD3_DELT8_OFFSET = 19;
        constexpr   int THT_TDC2AD3_DELT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_DELT7 = 0x60000;
        constexpr   int THT_TDC2AD3_DELT7_OFFSET = 17;
        constexpr   int THT_TDC2AD3_DELT7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_DELT6 = 0x18000;
        constexpr   int THT_TDC2AD3_DELT6_OFFSET = 15;
        constexpr   int THT_TDC2AD3_DELT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_DELT5 = 0x6000;
        constexpr   int THT_TDC2AD3_DELT5_OFFSET = 13;
        constexpr   int THT_TDC2AD3_DELT5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_DELT4 = 0x1800;
        constexpr   int THT_TDC2AD3_DELT4_OFFSET = 11;
        constexpr   int THT_TDC2AD3_DELT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_DELT3 = 0x600;
        constexpr   int THT_TDC2AD3_DELT3_OFFSET = 9;
        constexpr   int THT_TDC2AD3_DELT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_DELT2 = 0x180;
        constexpr   int THT_TDC2AD3_DELT2_OFFSET = 7;
        constexpr   int THT_TDC2AD3_DELT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD3_DELT1 = 0x60;
        constexpr   int THT_TDC2AD3_DELT1_OFFSET = 5;
        constexpr   int THT_TDC2AD3_DELT1_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD4
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD4 = 0xb10;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_MTMRSTOP = 0x8000000;
        constexpr   int THT_TDC2AD4_MTMRSTOP_OFFSET = 27;
        constexpr   int THT_TDC2AD4_MTMRSTOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_MTMRSTRT = 0x4000000;
        constexpr   int THT_TDC2AD4_MTMRSTRT_OFFSET = 26;
        constexpr   int THT_TDC2AD4_MTMRSTRT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_EFLAGHIZN = 0x2000000;
        constexpr   int THT_TDC2AD4_EFLAGHIZN_OFFSET = 25;
        constexpr   int THT_TDC2AD4_EFLAGHIZN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_ATS = 0x1000000;
        constexpr   int THT_TDC2AD4_ATS_OFFSET = 24;
        constexpr   int THT_TDC2AD4_ATS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_PRST = 0x800000;
        constexpr   int THT_TDC2AD4_PRST_OFFSET = 23;
        constexpr   int THT_TDC2AD4_PRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_MRST = 0x400000;
        constexpr   int THT_TDC2AD4_MRST_OFFSET = 22;
        constexpr   int THT_TDC2AD4_MRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_RASPEED8 = 0x300000;
        constexpr   int THT_TDC2AD4_RASPEED8_OFFSET = 20;
        constexpr   int THT_TDC2AD4_RASPEED8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_RASPEED7 = 0xc0000;
        constexpr   int THT_TDC2AD4_RASPEED7_OFFSET = 18;
        constexpr   int THT_TDC2AD4_RASPEED7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_RASPEED6 = 0x30000;
        constexpr   int THT_TDC2AD4_RASPEED6_OFFSET = 16;
        constexpr   int THT_TDC2AD4_RASPEED6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_RASPEED5 = 0xc000;
        constexpr   int THT_TDC2AD4_RASPEED5_OFFSET = 14;
        constexpr   int THT_TDC2AD4_RASPEED5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_RASPEED4 = 0x3000;
        constexpr   int THT_TDC2AD4_RASPEED4_OFFSET = 12;
        constexpr   int THT_TDC2AD4_RASPEED4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_RASPEED3 = 0xc00;
        constexpr   int THT_TDC2AD4_RASPEED3_OFFSET = 10;
        constexpr   int THT_TDC2AD4_RASPEED3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_QUIET = 0x100;
        constexpr   int THT_TDC2AD4_QUIET_OFFSET = 8;
        constexpr   int THT_TDC2AD4_QUIET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD4_STARTTIMER = 0xff;
        constexpr   int THT_TDC2AD4_STARTTIMER_OFFSET = 0;
        constexpr   int THT_TDC2AD4_STARTTIMER_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD5
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD5 = 0xb14;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD5_STRT_RETRIG = 0x8000000;
        constexpr   int THT_TDC2AD5_STRT_RETRIG_OFFSET = 27;
        constexpr   int THT_TDC2AD5_STRT_RETRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD5_POENTRIG = 0x4000000;
        constexpr   int THT_TDC2AD5_POENTRIG_OFFSET = 26;
        constexpr   int THT_TDC2AD5_POENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD5_MOENTRIG = 0x2000000;
        constexpr   int THT_TDC2AD5_MOENTRIG_OFFSET = 25;
        constexpr   int THT_TDC2AD5_MOENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD5_PALUTRIG = 0x1000000;
        constexpr   int THT_TDC2AD5_PALUTRIG_OFFSET = 24;
        constexpr   int THT_TDC2AD5_PALUTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD5_MALUTRIG = 0x800000;
        constexpr   int THT_TDC2AD5_MALUTRIG_OFFSET = 23;
        constexpr   int THT_TDC2AD5_MALUTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD5_STRTDIS = 0x400000;
        constexpr   int THT_TDC2AD5_STRTDIS_OFFSET = 22;
        constexpr   int THT_TDC2AD5_STRTDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD5_STOPDIS = 0x200000;
        constexpr   int THT_TDC2AD5_STOPDIS_OFFSET = 21;
        constexpr   int THT_TDC2AD5_STOPDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD5_STRTOFF = 0x3ffff;
        constexpr   int THT_TDC2AD5_STRTOFF_OFFSET = 0;
        constexpr   int THT_TDC2AD5_STRTOFF_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD6
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD6 = 0xb18;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD6_POWERONECL = 0x8000000;
        constexpr   int THT_TDC2AD6_POWERONECL_OFFSET = 27;
        constexpr   int THT_TDC2AD6_POWERONECL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD6_INSELECL = 0x4000000;
        constexpr   int THT_TDC2AD6_INSELECL_OFFSET = 26;
        constexpr   int THT_TDC2AD6_INSELECL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD6_FILL = 0xff;
        constexpr   int THT_TDC2AD6_FILL_OFFSET = 0;
        constexpr   int THT_TDC2AD6_FILL_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD7
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD7 = 0xb1c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD7_MTIMER = 0xfff8000;
        constexpr   int THT_TDC2AD7_MTIMER_OFFSET = 15;
        constexpr   int THT_TDC2AD7_MTIMER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD7_SERVICE = 0x4000;
        constexpr   int THT_TDC2AD7_SERVICE_OFFSET = 14;
        constexpr   int THT_TDC2AD7_SERVICE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD7_TRACK = 0x2000;
        constexpr   int THT_TDC2AD7_TRACK_OFFSET = 13;
        constexpr   int THT_TDC2AD7_TRACK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD7_NEGPHASE = 0x1000;
        constexpr   int THT_TDC2AD7_NEGPHASE_OFFSET = 12;
        constexpr   int THT_TDC2AD7_NEGPHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD7_RESADJ = 0x800;
        constexpr   int THT_TDC2AD7_RESADJ_OFFSET = 11;
        constexpr   int THT_TDC2AD7_RESADJ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD7_REFCLKDIV = 0x700;
        constexpr   int THT_TDC2AD7_REFCLKDIV_OFFSET = 8;
        constexpr   int THT_TDC2AD7_REFCLKDIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD7_HSDIV = 0xff;
        constexpr   int THT_TDC2AD7_HSDIV_OFFSET = 0;
        constexpr   int THT_TDC2AD7_HSDIV_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD8R
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD8R = 0xb20;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD8R_IFIFO1 = 0x7fffff;
        constexpr   int THT_TDC2AD8R_IFIFO1_OFFSET = 0;
        constexpr   int THT_TDC2AD8R_IFIFO1_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD8I
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD8I = 0xb24;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD8I_CC1 = 0xc000000;
        constexpr   int THT_TDC2AD8I_CC1_OFFSET = 26;
        constexpr   int THT_TDC2AD8I_CC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD8I_STRT1 = 0x3fc0000;
        constexpr   int THT_TDC2AD8I_STRT1_OFFSET = 18;
        constexpr   int THT_TDC2AD8I_STRT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD8I_SLOP1 = 0x20000;
        constexpr   int THT_TDC2AD8I_SLOP1_OFFSET = 17;
        constexpr   int THT_TDC2AD8I_SLOP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD8I_IFIFO1 = 0x1ffff;
        constexpr   int THT_TDC2AD8I_IFIFO1_OFFSET = 0;
        constexpr   int THT_TDC2AD8I_IFIFO1_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD9R
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD9R = 0xb28;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD9R_IFIFO2 = 0x7fffff;
        constexpr   int THT_TDC2AD9R_IFIFO2_OFFSET = 0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD9I
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD9I = 0xb2c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD9I_CHACODE2 = 0xc000000;
        constexpr   int THT_TDC2AD9I_CHACODE2_OFFSET = 26;
        constexpr   int THT_TDC2AD9I_CHACODE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD9I_START2 = 0x3fc0000;
        constexpr   int THT_TDC2AD9I_START2_OFFSET = 18;
        constexpr   int THT_TDC2AD9I_START2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD9I_SLOP2 = 0x20000;
        constexpr   int THT_TDC2AD9I_SLOP2_OFFSET = 17;
        constexpr   int THT_TDC2AD9I_SLOP2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD9I_IFIFO2 = 0x1ffff;
        constexpr   int THT_TDC2AD9I_IFIFO2_OFFSET = 0;
        constexpr   int THT_TDC2AD9I_IFIFO2_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD10
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD10 = 0xb30;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD10_STRT = 0x1ffff;
        constexpr   int THT_TDC2AD10_STRT_OFFSET = 0;
        constexpr   int THT_TDC2AD10_STRT_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD11
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD11 = 0xb34;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD11_NOTLOCKERRU = 0x4000000;
        constexpr   int THT_TDC2AD11_NOTLOCKERRU_OFFSET = 26;
        constexpr   int THT_TDC2AD11_NOTLOCKERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD11_IFIFOERRU = 0x3000000;
        constexpr   int THT_TDC2AD11_IFIFOERRU_OFFSET = 24;
        constexpr   int THT_TDC2AD11_IFIFOERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD11_HFIFOERRU = 0xff0000;
        constexpr   int THT_TDC2AD11_HFIFOERRU_OFFSET = 16;
        constexpr   int THT_TDC2AD11_HFIFOERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD11_STOPCOUNTER1 = 0xff00;
        constexpr   int THT_TDC2AD11_STOPCOUNTER1_OFFSET = 8;
        constexpr   int THT_TDC2AD11_STOPCOUNTER1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD11_STOPCOUNTER0 = 0xff;
        constexpr   int THT_TDC2AD11_STOPCOUNTER0_OFFSET = 0;
        constexpr   int THT_TDC2AD11_STOPCOUNTER0_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD12
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD12 = 0xb38;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_SERVICE = 0x8000000;
        constexpr   int THT_TDC2AD12_SERVICE_OFFSET = 27;
        constexpr   int THT_TDC2AD12_SERVICE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_START_U = 0x4000000;
        constexpr   int THT_TDC2AD12_START_U_OFFSET = 26;
        constexpr   int THT_TDC2AD12_START_U_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_TIMERFLAGU = 0x2000000;
        constexpr   int THT_TDC2AD12_TIMERFLAGU_OFFSET = 25;
        constexpr   int THT_TDC2AD12_TIMERFLAGU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_HFIFOEU = 0x1000000;
        constexpr   int THT_TDC2AD12_HFIFOEU_OFFSET = 24;
        constexpr   int THT_TDC2AD12_HFIFOEU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_NOTLOCKLNTU = 0x800000;
        constexpr   int THT_TDC2AD12_NOTLOCKLNTU_OFFSET = 23;
        constexpr   int THT_TDC2AD12_NOTLOCKLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_IFIFOLNTU = 0x600000;
        constexpr   int THT_TDC2AD12_IFIFOLNTU_OFFSET = 21;
        constexpr   int THT_TDC2AD12_IFIFOLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_HFIFOLNTU = 0x1fe000;
        constexpr   int THT_TDC2AD12_HFIFOLNTU_OFFSET = 13;
        constexpr   int THT_TDC2AD12_HFIFOLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_TIMERFLAG = 0x1000;
        constexpr   int THT_TDC2AD12_TIMERFLAG_OFFSET = 12;
        constexpr   int THT_TDC2AD12_TIMERFLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_HFIFOE = 0x800;
        constexpr   int THT_TDC2AD12_HFIFOE_OFFSET = 11;
        constexpr   int THT_TDC2AD12_HFIFOE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_NOTLOCKED = 0x400;
        constexpr   int THT_TDC2AD12_NOTLOCKED_OFFSET = 10;
        constexpr   int THT_TDC2AD12_NOTLOCKED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_IFIFOFULL = 0x300;
        constexpr   int THT_TDC2AD12_IFIFOFULL_OFFSET = 8;
        constexpr   int THT_TDC2AD12_IFIFOFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD12_HFIFOFULL = 0xff;
        constexpr   int THT_TDC2AD12_HFIFOFULL_OFFSET = 0;
        constexpr   int THT_TDC2AD12_HFIFOFULL_RESET = 0x0;
        // Definitions for THC_PageB_THC_PB::THT_TDC2AD14
        constexpr  XDB::REG_ADDR_TYPE THT_TDC2AD14 = 0xb3c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD14_WRITE0 = 0xfffffe0;
        constexpr   int THT_TDC2AD14_WRITE0_OFFSET = 5;
        constexpr   int THT_TDC2AD14_WRITE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD14_BM = 0x10;
        constexpr   int THT_TDC2AD14_BM_OFFSET = 4;
        constexpr   int THT_TDC2AD14_BM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC2AD14_SERVICE = 0xf;
        constexpr   int THT_TDC2AD14_SERVICE_OFFSET = 0;
        constexpr   int THT_TDC2AD14_SERVICE_RESET = 0x0;
      // End Module THC_PageB
      // Begin Module THC_PageC
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD0
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD0 = 0xc00;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_TFALLEN = 0xff80000;
        constexpr   int THT_TDC3AD0_TFALLEN_OFFSET = 19;
        constexpr   int THT_TDC3AD0_TFALLEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_TRISEEN = 0x7fc00;
        constexpr   int THT_TDC3AD0_TRISEEN_OFFSET = 10;
        constexpr   int THT_TDC3AD0_TRISEEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_HQSEL = 0x380;
        constexpr   int THT_TDC3AD0_HQSEL_OFFSET = 7;
        constexpr   int THT_TDC3AD0_HQSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_FALLEN2 = 0x40;
        constexpr   int THT_TDC3AD0_FALLEN2_OFFSET = 6;
        constexpr   int THT_TDC3AD0_FALLEN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_RISEEN2 = 0x20;
        constexpr   int THT_TDC3AD0_RISEEN2_OFFSET = 5;
        constexpr   int THT_TDC3AD0_RISEEN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_FALLEN1 = 0x10;
        constexpr   int THT_TDC3AD0_FALLEN1_OFFSET = 4;
        constexpr   int THT_TDC3AD0_FALLEN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_RISEEN1 = 0x8;
        constexpr   int THT_TDC3AD0_RISEEN1_OFFSET = 3;
        constexpr   int THT_TDC3AD0_RISEEN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_FALLEN0 = 0x4;
        constexpr   int THT_TDC3AD0_FALLEN0_OFFSET = 2;
        constexpr   int THT_TDC3AD0_FALLEN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_RISEEN0 = 0x2;
        constexpr   int THT_TDC3AD0_RISEEN0_OFFSET = 1;
        constexpr   int THT_TDC3AD0_RISEEN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD0_R0SC = 0x1;
        constexpr   int THT_TDC3AD0_R0SC_OFFSET = 0;
        constexpr   int THT_TDC3AD0_R0SC_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD1
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD1 = 0xc04;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD1_CA6 = 0xf000000;
        constexpr   int THT_TDC3AD1_CA6_OFFSET = 24;
        constexpr   int THT_TDC3AD1_CA6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD1_CA5 = 0xf00000;
        constexpr   int THT_TDC3AD1_CA5_OFFSET = 20;
        constexpr   int THT_TDC3AD1_CA5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD1_CA4 = 0xf0000;
        constexpr   int THT_TDC3AD1_CA4_OFFSET = 16;
        constexpr   int THT_TDC3AD1_CA4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD1_CA3 = 0xf000;
        constexpr   int THT_TDC3AD1_CA3_OFFSET = 12;
        constexpr   int THT_TDC3AD1_CA3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD1_CA2 = 0xf00;
        constexpr   int THT_TDC3AD1_CA2_OFFSET = 8;
        constexpr   int THT_TDC3AD1_CA2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD1_CA1 = 0xf0;
        constexpr   int THT_TDC3AD1_CA1_OFFSET = 4;
        constexpr   int THT_TDC3AD1_CA1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD1_CA0 = 0xf;
        constexpr   int THT_TDC3AD1_CA0_OFFSET = 0;
        constexpr   int THT_TDC3AD1_CA0_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD2
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD2 = 0xc08;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_DF2 = 0xc000000;
        constexpr   int THT_TDC3AD2_DF2_OFFSET = 26;
        constexpr   int THT_TDC3AD2_DF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_DR2 = 0x3000000;
        constexpr   int THT_TDC3AD2_DR2_OFFSET = 24;
        constexpr   int THT_TDC3AD2_DR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_DF1 = 0xc00000;
        constexpr   int THT_TDC3AD2_DF1_OFFSET = 22;
        constexpr   int THT_TDC3AD2_DF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_DR1 = 0x300000;
        constexpr   int THT_TDC3AD2_DR1_OFFSET = 20;
        constexpr   int THT_TDC3AD2_DR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_CA8 = 0xf0000;
        constexpr   int THT_TDC3AD2_CA8_OFFSET = 16;
        constexpr   int THT_TDC3AD2_CA8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_CA7 = 0xf000;
        constexpr   int THT_TDC3AD2_CA7_OFFSET = 12;
        constexpr   int THT_TDC3AD2_CA7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_DISABLE = 0xff8;
        constexpr   int THT_TDC3AD2_DISABLE_OFFSET = 3;
        constexpr   int THT_TDC3AD2_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_RMODE = 0x4;
        constexpr   int THT_TDC3AD2_RMODE_OFFSET = 2;
        constexpr   int THT_TDC3AD2_RMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD2_IMODE = 0x2;
        constexpr   int THT_TDC3AD2_IMODE_OFFSET = 1;
        constexpr   int THT_TDC3AD2_IMODE_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD3
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD3 = 0xc0c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_GTEST = 0x8000000;
        constexpr   int THT_TDC3AD3_GTEST_OFFSET = 27;
        constexpr   int THT_TDC3AD3_GTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_RASPEED2 = 0x6000000;
        constexpr   int THT_TDC3AD3_RASPEED2_OFFSET = 25;
        constexpr   int THT_TDC3AD3_RASPEED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_RASPEED1 = 0x1800000;
        constexpr   int THT_TDC3AD3_RASPEED1_OFFSET = 23;
        constexpr   int THT_TDC3AD3_RASPEED1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_RASPEED0 = 0x600000;
        constexpr   int THT_TDC3AD3_RASPEED0_OFFSET = 21;
        constexpr   int THT_TDC3AD3_RASPEED0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_DELT8 = 0x180000;
        constexpr   int THT_TDC3AD3_DELT8_OFFSET = 19;
        constexpr   int THT_TDC3AD3_DELT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_DELT7 = 0x60000;
        constexpr   int THT_TDC3AD3_DELT7_OFFSET = 17;
        constexpr   int THT_TDC3AD3_DELT7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_DELT6 = 0x18000;
        constexpr   int THT_TDC3AD3_DELT6_OFFSET = 15;
        constexpr   int THT_TDC3AD3_DELT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_DELT5 = 0x6000;
        constexpr   int THT_TDC3AD3_DELT5_OFFSET = 13;
        constexpr   int THT_TDC3AD3_DELT5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_DELT4 = 0x1800;
        constexpr   int THT_TDC3AD3_DELT4_OFFSET = 11;
        constexpr   int THT_TDC3AD3_DELT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_DELT3 = 0x600;
        constexpr   int THT_TDC3AD3_DELT3_OFFSET = 9;
        constexpr   int THT_TDC3AD3_DELT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_DELT2 = 0x180;
        constexpr   int THT_TDC3AD3_DELT2_OFFSET = 7;
        constexpr   int THT_TDC3AD3_DELT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD3_DELT1 = 0x60;
        constexpr   int THT_TDC3AD3_DELT1_OFFSET = 5;
        constexpr   int THT_TDC3AD3_DELT1_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD4
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD4 = 0xc10;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_MTMRSTOP = 0x8000000;
        constexpr   int THT_TDC3AD4_MTMRSTOP_OFFSET = 27;
        constexpr   int THT_TDC3AD4_MTMRSTOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_MTMRSTRT = 0x4000000;
        constexpr   int THT_TDC3AD4_MTMRSTRT_OFFSET = 26;
        constexpr   int THT_TDC3AD4_MTMRSTRT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_EFLAGHIZN = 0x2000000;
        constexpr   int THT_TDC3AD4_EFLAGHIZN_OFFSET = 25;
        constexpr   int THT_TDC3AD4_EFLAGHIZN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_ATS = 0x1000000;
        constexpr   int THT_TDC3AD4_ATS_OFFSET = 24;
        constexpr   int THT_TDC3AD4_ATS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_PRST = 0x800000;
        constexpr   int THT_TDC3AD4_PRST_OFFSET = 23;
        constexpr   int THT_TDC3AD4_PRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_MRST = 0x400000;
        constexpr   int THT_TDC3AD4_MRST_OFFSET = 22;
        constexpr   int THT_TDC3AD4_MRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_RASPEED8 = 0x300000;
        constexpr   int THT_TDC3AD4_RASPEED8_OFFSET = 20;
        constexpr   int THT_TDC3AD4_RASPEED8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_RASPEED7 = 0xc0000;
        constexpr   int THT_TDC3AD4_RASPEED7_OFFSET = 18;
        constexpr   int THT_TDC3AD4_RASPEED7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_RASPEED6 = 0x30000;
        constexpr   int THT_TDC3AD4_RASPEED6_OFFSET = 16;
        constexpr   int THT_TDC3AD4_RASPEED6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_RASPEED5 = 0xc000;
        constexpr   int THT_TDC3AD4_RASPEED5_OFFSET = 14;
        constexpr   int THT_TDC3AD4_RASPEED5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_RASPEED4 = 0x3000;
        constexpr   int THT_TDC3AD4_RASPEED4_OFFSET = 12;
        constexpr   int THT_TDC3AD4_RASPEED4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_RASPEED3 = 0xc00;
        constexpr   int THT_TDC3AD4_RASPEED3_OFFSET = 10;
        constexpr   int THT_TDC3AD4_RASPEED3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_QUIET = 0x100;
        constexpr   int THT_TDC3AD4_QUIET_OFFSET = 8;
        constexpr   int THT_TDC3AD4_QUIET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD4_STARTTIMER = 0xff;
        constexpr   int THT_TDC3AD4_STARTTIMER_OFFSET = 0;
        constexpr   int THT_TDC3AD4_STARTTIMER_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD5
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD5 = 0xc14;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD5_STRT_RETRIG = 0x8000000;
        constexpr   int THT_TDC3AD5_STRT_RETRIG_OFFSET = 27;
        constexpr   int THT_TDC3AD5_STRT_RETRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD5_POENTRIG = 0x4000000;
        constexpr   int THT_TDC3AD5_POENTRIG_OFFSET = 26;
        constexpr   int THT_TDC3AD5_POENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD5_MOENTRIG = 0x2000000;
        constexpr   int THT_TDC3AD5_MOENTRIG_OFFSET = 25;
        constexpr   int THT_TDC3AD5_MOENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD5_PALUTRIG = 0x1000000;
        constexpr   int THT_TDC3AD5_PALUTRIG_OFFSET = 24;
        constexpr   int THT_TDC3AD5_PALUTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD5_MALUTRIG = 0x800000;
        constexpr   int THT_TDC3AD5_MALUTRIG_OFFSET = 23;
        constexpr   int THT_TDC3AD5_MALUTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD5_STRTDIS = 0x400000;
        constexpr   int THT_TDC3AD5_STRTDIS_OFFSET = 22;
        constexpr   int THT_TDC3AD5_STRTDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD5_STOPDIS = 0x200000;
        constexpr   int THT_TDC3AD5_STOPDIS_OFFSET = 21;
        constexpr   int THT_TDC3AD5_STOPDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD5_STRTOFF = 0x3ffff;
        constexpr   int THT_TDC3AD5_STRTOFF_OFFSET = 0;
        constexpr   int THT_TDC3AD5_STRTOFF_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD6
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD6 = 0xc18;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD6_POWERONECL = 0x8000000;
        constexpr   int THT_TDC3AD6_POWERONECL_OFFSET = 27;
        constexpr   int THT_TDC3AD6_POWERONECL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD6_INSELECL = 0x4000000;
        constexpr   int THT_TDC3AD6_INSELECL_OFFSET = 26;
        constexpr   int THT_TDC3AD6_INSELECL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD6_FILL = 0xff;
        constexpr   int THT_TDC3AD6_FILL_OFFSET = 0;
        constexpr   int THT_TDC3AD6_FILL_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD7
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD7 = 0xc1c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD7_MTIMER = 0xfff8000;
        constexpr   int THT_TDC3AD7_MTIMER_OFFSET = 15;
        constexpr   int THT_TDC3AD7_MTIMER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD7_SERVICE = 0x4000;
        constexpr   int THT_TDC3AD7_SERVICE_OFFSET = 14;
        constexpr   int THT_TDC3AD7_SERVICE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD7_TRACK = 0x2000;
        constexpr   int THT_TDC3AD7_TRACK_OFFSET = 13;
        constexpr   int THT_TDC3AD7_TRACK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD7_NEGPHASE = 0x1000;
        constexpr   int THT_TDC3AD7_NEGPHASE_OFFSET = 12;
        constexpr   int THT_TDC3AD7_NEGPHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD7_RESADJ = 0x800;
        constexpr   int THT_TDC3AD7_RESADJ_OFFSET = 11;
        constexpr   int THT_TDC3AD7_RESADJ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD7_REFCLKDIV = 0x700;
        constexpr   int THT_TDC3AD7_REFCLKDIV_OFFSET = 8;
        constexpr   int THT_TDC3AD7_REFCLKDIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD7_HSDIV = 0xff;
        constexpr   int THT_TDC3AD7_HSDIV_OFFSET = 0;
        constexpr   int THT_TDC3AD7_HSDIV_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD8R
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD8R = 0xc20;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD8R_IFIFO1 = 0x7fffff;
        constexpr   int THT_TDC3AD8R_IFIFO1_OFFSET = 0;
        constexpr   int THT_TDC3AD8R_IFIFO1_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD8I
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD8I = 0xc24;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD8I_CC1 = 0xc000000;
        constexpr   int THT_TDC3AD8I_CC1_OFFSET = 26;
        constexpr   int THT_TDC3AD8I_CC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD8I_STRT1 = 0x3fc0000;
        constexpr   int THT_TDC3AD8I_STRT1_OFFSET = 18;
        constexpr   int THT_TDC3AD8I_STRT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD8I_SLOP1 = 0x20000;
        constexpr   int THT_TDC3AD8I_SLOP1_OFFSET = 17;
        constexpr   int THT_TDC3AD8I_SLOP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD8I_IFIFO1 = 0x1ffff;
        constexpr   int THT_TDC3AD8I_IFIFO1_OFFSET = 0;
        constexpr   int THT_TDC3AD8I_IFIFO1_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD9R
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD9R = 0xc28;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD9R_IFIFO2 = 0x7fffff;
        constexpr   int THT_TDC3AD9R_IFIFO2_OFFSET = 0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD9I
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD9I = 0xc2c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD9I_CHACODE2 = 0xc000000;
        constexpr   int THT_TDC3AD9I_CHACODE2_OFFSET = 26;
        constexpr   int THT_TDC3AD9I_CHACODE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD9I_START2 = 0x3fc0000;
        constexpr   int THT_TDC3AD9I_START2_OFFSET = 18;
        constexpr   int THT_TDC3AD9I_START2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD9I_SLOP2 = 0x20000;
        constexpr   int THT_TDC3AD9I_SLOP2_OFFSET = 17;
        constexpr   int THT_TDC3AD9I_SLOP2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD9I_IFIFO2 = 0x1ffff;
        constexpr   int THT_TDC3AD9I_IFIFO2_OFFSET = 0;
        constexpr   int THT_TDC3AD9I_IFIFO2_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD10
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD10 = 0xc30;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD10_STRT = 0x1ffff;
        constexpr   int THT_TDC3AD10_STRT_OFFSET = 0;
        constexpr   int THT_TDC3AD10_STRT_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD11
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD11 = 0xc34;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD11_NOTLOCKERRU = 0x4000000;
        constexpr   int THT_TDC3AD11_NOTLOCKERRU_OFFSET = 26;
        constexpr   int THT_TDC3AD11_NOTLOCKERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD11_IFIFOERRU = 0x3000000;
        constexpr   int THT_TDC3AD11_IFIFOERRU_OFFSET = 24;
        constexpr   int THT_TDC3AD11_IFIFOERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD11_HFIFOERRU = 0xff0000;
        constexpr   int THT_TDC3AD11_HFIFOERRU_OFFSET = 16;
        constexpr   int THT_TDC3AD11_HFIFOERRU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD11_STOPCOUNTER1 = 0xff00;
        constexpr   int THT_TDC3AD11_STOPCOUNTER1_OFFSET = 8;
        constexpr   int THT_TDC3AD11_STOPCOUNTER1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD11_STOPCOUNTER0 = 0xff;
        constexpr   int THT_TDC3AD11_STOPCOUNTER0_OFFSET = 0;
        constexpr   int THT_TDC3AD11_STOPCOUNTER0_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD12
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD12 = 0xc38;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_SERVICE = 0x8000000;
        constexpr   int THT_TDC3AD12_SERVICE_OFFSET = 27;
        constexpr   int THT_TDC3AD12_SERVICE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_START_U = 0x4000000;
        constexpr   int THT_TDC3AD12_START_U_OFFSET = 26;
        constexpr   int THT_TDC3AD12_START_U_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_TIMERFLAGU = 0x2000000;
        constexpr   int THT_TDC3AD12_TIMERFLAGU_OFFSET = 25;
        constexpr   int THT_TDC3AD12_TIMERFLAGU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_HFIFOEU = 0x1000000;
        constexpr   int THT_TDC3AD12_HFIFOEU_OFFSET = 24;
        constexpr   int THT_TDC3AD12_HFIFOEU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_NOTLOCKLNTU = 0x800000;
        constexpr   int THT_TDC3AD12_NOTLOCKLNTU_OFFSET = 23;
        constexpr   int THT_TDC3AD12_NOTLOCKLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_IFIFOLNTU = 0x600000;
        constexpr   int THT_TDC3AD12_IFIFOLNTU_OFFSET = 21;
        constexpr   int THT_TDC3AD12_IFIFOLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_HFIFOLNTU = 0x1fe000;
        constexpr   int THT_TDC3AD12_HFIFOLNTU_OFFSET = 13;
        constexpr   int THT_TDC3AD12_HFIFOLNTU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_TIMERFLAG = 0x1000;
        constexpr   int THT_TDC3AD12_TIMERFLAG_OFFSET = 12;
        constexpr   int THT_TDC3AD12_TIMERFLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_HFIFOE = 0x800;
        constexpr   int THT_TDC3AD12_HFIFOE_OFFSET = 11;
        constexpr   int THT_TDC3AD12_HFIFOE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_NOTLOCKED = 0x400;
        constexpr   int THT_TDC3AD12_NOTLOCKED_OFFSET = 10;
        constexpr   int THT_TDC3AD12_NOTLOCKED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_IFIFOFULL = 0x300;
        constexpr   int THT_TDC3AD12_IFIFOFULL_OFFSET = 8;
        constexpr   int THT_TDC3AD12_IFIFOFULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD12_HFIFOFULL = 0xff;
        constexpr   int THT_TDC3AD12_HFIFOFULL_OFFSET = 0;
        constexpr   int THT_TDC3AD12_HFIFOFULL_RESET = 0x0;
        // Definitions for THC_PageC_THC_PC::THT_TDC3AD14
        constexpr  XDB::REG_ADDR_TYPE THT_TDC3AD14 = 0xc3c;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD14_WRITE0 = 0xfffffe0;
        constexpr   int THT_TDC3AD14_WRITE0_OFFSET = 5;
        constexpr   int THT_TDC3AD14_WRITE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD14_BM = 0x10;
        constexpr   int THT_TDC3AD14_BM_OFFSET = 4;
        constexpr   int THT_TDC3AD14_BM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE THT_TDC3AD14_SERVICE = 0xf;
        constexpr   int THT_TDC3AD14_SERVICE_OFFSET = 0;
        constexpr   int THT_TDC3AD14_SERVICE_RESET = 0x0;
        // End Module THC_PageC
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("THC");
            // Module THC_Page1
            myRegs.add(new XDB::RegisterInfo("TH_CLKDCSYNC", TH_CLKDCSYNC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TH_CSR", TH_CSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_EVNT", TH_EVNT, 0, 0xff000000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_EVNT_REQ_WE), static_cast<unsigned int>(TH_EVNT_REQ),
                           "W", static_cast<unsigned int>(TH_EVNT_REQ), static_cast<unsigned int>(TH_EVNT_REQ),
                           "WE", static_cast<unsigned int>(TH_EVNT_CLR_WE), static_cast<unsigned int>(TH_EVNT_CLR),
                           "W", static_cast<unsigned int>(TH_EVNT_CLR), static_cast<unsigned int>(TH_EVNT_CLR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_MISC", TH_MISC, 0, 0x3f8),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_MISC_RST_WE), static_cast<unsigned int>(TH_MISC_RST),
                           "W", static_cast<unsigned int>(TH_MISC_RST), static_cast<unsigned int>(TH_MISC_RST),
                           "WE", static_cast<unsigned int>(TH_MISC_THCTRL_WE), static_cast<unsigned int>(0x60),
                           "WE", static_cast<unsigned int>(TH_MISC_CALBUSRST_WE), static_cast<unsigned int>(TH_MISC_CALBUSRST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_SPI", TH_SPI, 0, 0x37fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_SPI_EEACC_WE), static_cast<unsigned int>(TH_SPI_EEACC),
                           "WE", static_cast<unsigned int>(TH_SPI_INTRN_WE), static_cast<unsigned int>(TH_SPI_INTRN),
                           "WE", static_cast<unsigned int>(TH_SPI_SLOT_WE), static_cast<unsigned int>(TH_SPI_SLOT), static_cast<const char*>(0)));
            // Module THC_Page2
            myRegs.add(new XDB::RegisterInfo("TH_48SHTDWN", TH_48SHTDWN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP0", TH_AIRTMP0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP1", TH_AIRTMP1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP2", TH_AIRTMP2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP3", TH_AIRTMP3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP4", TH_AIRTMP4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP5", TH_AIRTMP5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP6", TH_AIRTMP6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP7", TH_AIRTMP7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP8", TH_AIRTMP8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIRTMP9", TH_AIRTMP9, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_AIR_KILL", TH_AIR_KILL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TH_AIR_LIMHI", TH_AIR_LIMHI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TH_AIR_LIMLO", TH_AIR_LIMLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TH_DCV", TH_DCV, 0, 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DCV_ON_WE), static_cast<unsigned int>(TH_DCV_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_CSR", TH_FAN_CSR, 0, 0x800fffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(TH_FAN_CSR_RSTFAIL), static_cast<unsigned int>(TH_FAN_CSR_RSTFAIL),
                           "WE", static_cast<unsigned int>(TH_FAN_CSR_SOVR_WE), static_cast<unsigned int>(TH_FAN_CSR_SOVR),
                           "WE", static_cast<unsigned int>(TH_FAN_CSR_PWVAL_WE), static_cast<unsigned int>(TH_FAN_CSR_PWVAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_DELAY", TH_FAN_DELAY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_DELTA", TH_FAN_DELTA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_LIMLO", TH_FAN_LIMLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_PER", TH_FAN_PER, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_SOAK", TH_FAN_SOAK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_TACHCALC", TH_FAN_TACHCALC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_TACHMEM", TH_FAN_TACHMEM, 0, 0x3ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_FAN_TACHMEM_ADR_WE), static_cast<unsigned int>(TH_FAN_TACHMEM_ADR),
                           "WE", static_cast<unsigned int>(TH_FAN_TACHMEM_DATH_WE), static_cast<unsigned int>(TH_FAN_TACHMEM_DATH),
                           "WE", static_cast<unsigned int>(TH_FAN_TACHMEM_DATL_WE), static_cast<unsigned int>(TH_FAN_TACHMEM_DATL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_TACHV", TH_FAN_TACHV, 0, 0xf0000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_FAN_TACHV_REQ_RPM_WE), static_cast<unsigned int>(TH_FAN_TACHV_REQ_RPM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_FAN_TACHVI", TH_FAN_TACHVI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_I2CFAILCNT", TH_I2CFAILCNT, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(TH_I2CFAILCNT_DAT), static_cast<unsigned int>(TH_I2CFAILCNT_DAT), static_cast<const char*>(0)));
            // Module THC_Page3
            myRegs.add(new XDB::RegisterInfo("DDSCSR", DDSCSR, 0, 0x16),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DDSCSR_RST), static_cast<unsigned int>(DDSCSR_RST),
                           "WE", static_cast<unsigned int>(DDSCSR_EN_WE), static_cast<unsigned int>(DDSCSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDSDAT0", DDSDAT0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DDSDAT1", DDSDAT1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DDSINST", DDSINST, 0, 0xbff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DDSINST_SEL_WE), static_cast<unsigned int>(DDSINST_SEL),
                           "WE", static_cast<unsigned int>(DDSINST_INST_WE), static_cast<unsigned int>(0xff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR", I2C_CSR, 0, 0x3d07f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(I2C_CSR_COL_ERR), static_cast<unsigned int>(I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NAK_ERR), static_cast<unsigned int>(I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NSI_ERR), static_cast<unsigned int>(I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_RD_ERR), static_cast<unsigned int>(I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_WR_ERR), static_cast<unsigned int>(I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(I2C_CSR_SDA_DLY),
                           "WE", static_cast<unsigned int>(I2C_CSR_PORT_WE), static_cast<unsigned int>(I2C_CSR_PORT),
                           "WE", static_cast<unsigned int>(I2C_CSR_SPEED_WE), static_cast<unsigned int>(I2C_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_RD", I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("I2C_WR", I2C_WR, 0, 0x3fffffff));
            // Module THC_Page4
            myRegs.add(new XDB::RegisterInfo("TH_DC_ABUS", TH_DC_ABUS, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BAB4_DAB4_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BAB4_DAB4),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BAB3_DAB3_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BAB3_DAB3),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BAB2_DAB2_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BAB2_DAB2),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BAB1_DAB1_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BAB1_DAB1),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BHS_BAB4_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BHS_BAB4),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BHF_BAB3_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BHF_BAB3),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BLS_BAB2_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BLS_BAB2),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BHS_BAB2_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BHS_BAB2),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BHF_BAB1_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BHF_BAB1),
                           "WE", static_cast<unsigned int>(TH_DC_ABUS_R_BLF_BAB1_WE), static_cast<unsigned int>(TH_DC_ABUS_R_BLF_BAB1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_ADC", TH_DC_ADC, 0, 0x3ffa0000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_ADC_CFG_WE), static_cast<unsigned int>(TH_DC_ADC_CFG),
                           "W", static_cast<unsigned int>(TH_DC_ADC_CFG), static_cast<unsigned int>(TH_DC_ADC_CFG),
                           "WE", static_cast<unsigned int>(TH_DC_ADC_STRT_WE), static_cast<unsigned int>(TH_DC_ADC_STRT),
                           "WE", static_cast<unsigned int>(TH_DC_ADC_RNG_WE), static_cast<unsigned int>(TH_DC_ADC_RNG),
                           "WE", static_cast<unsigned int>(TH_DC_ADC_PD_WE), static_cast<unsigned int>(TH_DC_ADC_PD),
                           "WE", static_cast<unsigned int>(TH_DC_ADC_BIN_WE), static_cast<unsigned int>(TH_DC_ADC_BIN),
                           "W", static_cast<unsigned int>(TH_DC_ADC_CVT), static_cast<unsigned int>(TH_DC_ADC_CVT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_CSR", TH_DC_CSR, 0, 0x20ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TH_DC_CSR_SEQERR_CLR), static_cast<unsigned int>(TH_DC_CSR_SEQERR_CLR),
                           "WE", static_cast<unsigned int>(TH_DC_CSR_NSDEL_WE), static_cast<unsigned int>(TH_DC_CSR_NSDEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_DAC", TH_DC_DAC, 0, 0xffff0000));
            myRegs.add(new XDB::RegisterInfo("TH_DC_DMM", TH_DC_DMM, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_DMM_O_BLS_DLF_WE), static_cast<unsigned int>(TH_DC_DMM_O_BLS_DLF),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_O_BHS_DHF_WE), static_cast<unsigned int>(TH_DC_DMM_O_BHS_DHF),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_R_BHG_DHG_WE), static_cast<unsigned int>(TH_DC_DMM_R_BHG_DHG),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_R_BHF_DHI_WE), static_cast<unsigned int>(TH_DC_DMM_R_BHF_DHI),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_O_BLF_DLF_WE), static_cast<unsigned int>(TH_DC_DMM_O_BLF_DLF),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_O_BHF_DHF_WE), static_cast<unsigned int>(TH_DC_DMM_O_BHF_DHF),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_R_BLF_DLF_WE), static_cast<unsigned int>(TH_DC_DMM_R_BLF_DLF),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_R_BHF_DHF_WE), static_cast<unsigned int>(TH_DC_DMM_R_BHF_DHF),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_O_BLS_DLS_WE), static_cast<unsigned int>(TH_DC_DMM_O_BLS_DLS),
                           "WE", static_cast<unsigned int>(TH_DC_DMM_O_BHS_DHS_WE), static_cast<unsigned int>(TH_DC_DMM_O_BHS_DHS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_GLBL", TH_DC_GLBL, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_R_BHF_200K_WE), static_cast<unsigned int>(TH_DC_GLBL_R_BHF_200K),
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_R_BHF_20K_WE), static_cast<unsigned int>(TH_DC_GLBL_R_BHF_20K),
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_R_BLS_BLF_WE), static_cast<unsigned int>(TH_DC_GLBL_R_BLS_BLF),
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_R_BHS_BHF_WE), static_cast<unsigned int>(TH_DC_GLBL_R_BHS_BHF),
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_O_BHF_BLF_WE), static_cast<unsigned int>(TH_DC_GLBL_O_BHF_BLF),
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_R_BHF_BLF_WE), static_cast<unsigned int>(TH_DC_GLBL_R_BHF_BLF),
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_R_BHG_GND_WE), static_cast<unsigned int>(TH_DC_GLBL_R_BHG_GND),
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_R_BLS_GND_WE), static_cast<unsigned int>(TH_DC_GLBL_R_BLS_GND),
                           "WE", static_cast<unsigned int>(TH_DC_GLBL_R_BLF_GND_WE), static_cast<unsigned int>(TH_DC_GLBL_R_BLF_GND), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_ISRC", TH_DC_ISRC, 0, 0xc),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_ISRC_O_IHG_BHG_WE), static_cast<unsigned int>(TH_DC_ISRC_O_IHG_BHG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_REFR", TH_DC_REFR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_REFR_S_RES_VMTR_WE), static_cast<unsigned int>(TH_DC_REFR_S_RES_VMTR),
                           "WE", static_cast<unsigned int>(TH_DC_REFR_M_REFR_WE), static_cast<unsigned int>(TH_DC_REFR_M_REFR),
                           "WE", static_cast<unsigned int>(TH_DC_REFR_O_RHG_BHG_WE), static_cast<unsigned int>(TH_DC_REFR_O_RHG_BHG),
                           "WE", static_cast<unsigned int>(TH_DC_REFR_R_RLF_BLF_WE), static_cast<unsigned int>(TH_DC_REFR_R_RLF_BLF),
                           "WE", static_cast<unsigned int>(TH_DC_REFR_R_RHF_BHF_WE), static_cast<unsigned int>(TH_DC_REFR_R_RHF_BHF),
                           "WE", static_cast<unsigned int>(TH_DC_REFR_O_RLS_BLS_WE), static_cast<unsigned int>(TH_DC_REFR_O_RLS_BLS),
                           "WE", static_cast<unsigned int>(TH_DC_REFR_O_RHS_BHS_WE), static_cast<unsigned int>(TH_DC_REFR_O_RHS_BHS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S0C01", TH_DC_S0C01, 0, 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S0C01_C01_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S0C01_C12_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S0C23", TH_DC_S0C23, 0, 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S0C23_C23_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S0C23_C30_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S0CSR", TH_DC_S0CSR, 0, 0x7007),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S0CSR_CFGREQ_WE), static_cast<unsigned int>(TH_DC_S0CSR_CFGREQ),
                           "WE", static_cast<unsigned int>(TH_DC_S0CSR_DATFRC_WE), static_cast<unsigned int>(TH_DC_S0CSR_DATFRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S1C01", TH_DC_S1C01, 0, 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S1C01_C01_WE), static_cast<unsigned int>(0xfff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S1C01_C12_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S1C23", TH_DC_S1C23, 0, 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S1C23_C23_WE), static_cast<unsigned int>(0xfff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S1C23_C34_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S1C45", TH_DC_S1C45, 0, 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S1C45_C45_WE), static_cast<unsigned int>(0xfff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S1C45_C56_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S1C67", TH_DC_S1C67, 0, 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S1C67_C67_WE), static_cast<unsigned int>(0xfff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S1C67_C70_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S1CSR", TH_DC_S1CSR, 0, 0xf03f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S1CSR_CFGREQ_WE), static_cast<unsigned int>(TH_DC_S1CSR_CFGREQ),
                           "WE", static_cast<unsigned int>(TH_DC_S1CSR_DATFRC_WE), static_cast<unsigned int>(TH_DC_S1CSR_DATFRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S2C01", TH_DC_S2C01, 0, 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S2C01_C01_WE), static_cast<unsigned int>(0xfff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S2C01_C12_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S2C23", TH_DC_S2C23, 0, 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S2C23_C23_WE), static_cast<unsigned int>(0xfff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S2C23_C34_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S2C45", TH_DC_S2C45, 0, 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S2C45_C45_WE), static_cast<unsigned int>(0xfff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S2C45_C56_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S2C67", TH_DC_S2C67, 0, 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S2C67_C67_WE), static_cast<unsigned int>(0xfff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S2C67_C70_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S2CSR", TH_DC_S2CSR, 0, 0xf03f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S2CSR_CFGREQ_WE), static_cast<unsigned int>(TH_DC_S2CSR_CFGREQ),
                           "WE", static_cast<unsigned int>(TH_DC_S2CSR_DATFRC_WE), static_cast<unsigned int>(TH_DC_S2CSR_DATFRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S3CFG", TH_DC_S3CFG, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S3CFG_C_WE), static_cast<unsigned int>(0x7f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S3CSR", TH_DC_S3CSR, 0, 0xf01f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S3CSR_CFGREQ_WE), static_cast<unsigned int>(TH_DC_S3CSR_CFGREQ),
                           "WE", static_cast<unsigned int>(TH_DC_S3CSR_DATFRC_WE), static_cast<unsigned int>(TH_DC_S3CSR_DATFRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S4C01", TH_DC_S4C01, 0, 0x7ff07ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S4C01_C01_WE), static_cast<unsigned int>(0x3ff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S4C01_C12_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S4C23", TH_DC_S4C23, 0, 0x7ff01ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S4C23_C23_WE), static_cast<unsigned int>(0x3ff0000),
                           "WE", static_cast<unsigned int>(TH_DC_S4C23_C30_WE), static_cast<unsigned int>(0xff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_S4CSR", TH_DC_S4CSR, 0, 0x3f00f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_S4CSR_VHF_BHF_WE), static_cast<unsigned int>(TH_DC_S4CSR_VHF_BHF),
                           "WE", static_cast<unsigned int>(TH_DC_S4CSR_VHS_BHS_WE), static_cast<unsigned int>(TH_DC_S4CSR_VHS_BHS),
                           "WE", static_cast<unsigned int>(TH_DC_S4CSR_VHS_VHF_WE), static_cast<unsigned int>(TH_DC_S4CSR_VHS_VHF),
                           "WE", static_cast<unsigned int>(TH_DC_S4CSR_DATFRC_WE), static_cast<unsigned int>(TH_DC_S4CSR_DATFRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_VMTR", TH_DC_VMTR, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_VMTR_O_MHF_BHG_WE), static_cast<unsigned int>(TH_DC_VMTR_O_MHF_BHG),
                           "WE", static_cast<unsigned int>(TH_DC_VMTR_O_MLF_GND_WE), static_cast<unsigned int>(TH_DC_VMTR_O_MLF_GND),
                           "WE", static_cast<unsigned int>(TH_DC_VMTR_O_MHF_GND_WE), static_cast<unsigned int>(TH_DC_VMTR_O_MHF_GND),
                           "WE", static_cast<unsigned int>(TH_DC_VMTR_O_MLF_BLF_WE), static_cast<unsigned int>(TH_DC_VMTR_O_MLF_BLF),
                           "WE", static_cast<unsigned int>(TH_DC_VMTR_O_MHF_BHF_WE), static_cast<unsigned int>(TH_DC_VMTR_O_MHF_BHF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_DC_VSRC", TH_DC_VSRC, 0, 0xfccc),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_DC_VSRC_S_VPOLARITY_WE), static_cast<unsigned int>(TH_DC_VSRC_S_VPOLARITY),
                           "WE", static_cast<unsigned int>(TH_DC_VSRC_R_VLF_GND_WE), static_cast<unsigned int>(TH_DC_VSRC_R_VLF_GND),
                           "WE", static_cast<unsigned int>(TH_DC_VSRC_O_VLS_VLF_WE), static_cast<unsigned int>(TH_DC_VSRC_O_VLS_VLF),
                           "WE", static_cast<unsigned int>(TH_DC_VSRC_R_VLF_BLF_WE), static_cast<unsigned int>(TH_DC_VSRC_R_VLF_BLF),
                           "WE", static_cast<unsigned int>(TH_DC_VSRC_O_VLS_BLS_WE), static_cast<unsigned int>(TH_DC_VSRC_O_VLS_BLS), static_cast<const char*>(0)));
            // Module THC_Page5
            myRegs.add(new XDB::RegisterInfo("TH_TMU_CSR", TH_TMU_CSR, 0, 0x7ff0000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_TMU_CSR_ARMO_WE), static_cast<unsigned int>(TH_TMU_CSR_ARMO),
                           "WE", static_cast<unsigned int>(TH_TMU_CSR_STOPO_WE), static_cast<unsigned int>(TH_TMU_CSR_STOPO),
                           "WE", static_cast<unsigned int>(TH_TMU_CSR_STRTO_WE), static_cast<unsigned int>(TH_TMU_CSR_STRTO),
                           "WE", static_cast<unsigned int>(TH_TMU_CSR_RST_WE), static_cast<unsigned int>(TH_TMU_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_TMU_MXCTL", TH_TMU_MXCTL, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TH_TMU_MXCTL_ARM_WE), static_cast<unsigned int>(TH_TMU_MXCTL_ARM),
                           "WE", static_cast<unsigned int>(TH_TMU_MXCTL_STOP_WE), static_cast<unsigned int>(TH_TMU_MXCTL_STOP),
                           "WE", static_cast<unsigned int>(TH_TMU_MXCTL_STRT_WE), static_cast<unsigned int>(TH_TMU_MXCTL_STRT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_TMU_PSCL", TH_TMU_PSCL, 0, 0xf));
            // Module THC_Page6
            myRegs.add(new XDB::RegisterInfo("THT_BDCTL", THT_BDCTL, 0, 0x3c3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_MI1_WE), static_cast<unsigned int>(THT_BDCTL_B_MI1),
                           "W", static_cast<unsigned int>(THT_BDCTL_B_MI1), static_cast<unsigned int>(THT_BDCTL_B_MI1),
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_MI0_WE), static_cast<unsigned int>(THT_BDCTL_B_MI0),
                           "W", static_cast<unsigned int>(THT_BDCTL_B_MI0), static_cast<unsigned int>(THT_BDCTL_B_MI0),
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_DT1_WE), static_cast<unsigned int>(THT_BDCTL_B_DT1),
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_DT0_WE), static_cast<unsigned int>(THT_BDCTL_B_DT0),
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_PR_WE), static_cast<unsigned int>(THT_BDCTL_B_PR),
                           "W", static_cast<unsigned int>(THT_BDCTL_B_PR), static_cast<unsigned int>(THT_BDCTL_B_PR),
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_TI_WE), static_cast<unsigned int>(THT_BDCTL_B_TI),
                           "W", static_cast<unsigned int>(THT_BDCTL_B_TI), static_cast<unsigned int>(THT_BDCTL_B_TI),
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_TDC_WE), static_cast<unsigned int>(THT_BDCTL_B_TDC),
                           "W", static_cast<unsigned int>(THT_BDCTL_B_TDC), static_cast<unsigned int>(THT_BDCTL_B_TDC),
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_MI_WE), static_cast<unsigned int>(THT_BDCTL_B_MI),
                           "W", static_cast<unsigned int>(THT_BDCTL_B_MI), static_cast<unsigned int>(THT_BDCTL_B_MI),
                           "WE", static_cast<unsigned int>(THT_BDCTL_B_S40_WE), static_cast<unsigned int>(THT_BDCTL_B_S40), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_BDID", THT_BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_CAPADDR", THT_CAPADDR, 0, 0xc1ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CAPADDR_DIAG_WE), static_cast<unsigned int>(THT_CAPADDR_DIAG),
                           "WE", static_cast<unsigned int>(THT_CAPADDR_CAPADDR_WE), static_cast<unsigned int>(THT_CAPADDR_CAPADDR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CAPDAT", THT_CAPDAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("THT_CAPMST", THT_CAPMST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(THT_CAPMST_CE160), static_cast<unsigned int>(THT_CAPMST_CE160),
                           "W", static_cast<unsigned int>(THT_CAPMST_E160), static_cast<unsigned int>(THT_CAPMST_E160),
                           "W", static_cast<unsigned int>(THT_CAPMST_CE33), static_cast<unsigned int>(THT_CAPMST_CE33),
                           "W", static_cast<unsigned int>(THT_CAPMST_E33), static_cast<unsigned int>(THT_CAPMST_E33),
                           "W", static_cast<unsigned int>(THT_CAPMST_CCNT), static_cast<unsigned int>(THT_CAPMST_CCNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CPUBLKSIZE", THT_CPUBLKSIZE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("THT_DDR0TAP", THT_DDR0TAP, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_DDR0TAP_DQS1_0_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(THT_DDR0TAP_DQS0_0_WE), static_cast<unsigned int>(0x7f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_DDR1TAP", THT_DDR1TAP, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(THT_DDR1TAP_DQS1_1_WE), static_cast<unsigned int>(THT_DDR1TAP_DQS1_1_WE),
                           "W", static_cast<unsigned int>(THT_DDR1TAP_DQS0_1_WE), static_cast<unsigned int>(THT_DDR1TAP_DQS0_1_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_EEPRM", THT_EEPRM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("THT_IRQENB", THT_IRQENB, 0, 0x1e1e));
            myRegs.add(new XDB::RegisterInfo("THT_IRQR", THT_IRQR, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("THT_JTAG", THT_JTAG, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("THT_LED", THT_LED, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_LED_LED3_WE), static_cast<unsigned int>(THT_LED_LED3),
                           "WE", static_cast<unsigned int>(THT_LED_LED2_WE), static_cast<unsigned int>(THT_LED_LED2),
                           "WE", static_cast<unsigned int>(THT_LED_LED1_WE), static_cast<unsigned int>(THT_LED_LED1),
                           "WE", static_cast<unsigned int>(THT_LED_LED0_WE), static_cast<unsigned int>(THT_LED_LED0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_RESET", THT_RESET, 0, 0x2000006),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(THT_RESET_R_R40), static_cast<unsigned int>(THT_RESET_R_R40),
                           "W", static_cast<unsigned int>(THT_RESET_R_PU), static_cast<unsigned int>(THT_RESET_R_PU),
                           "W", static_cast<unsigned int>(THT_RESET_R_SC), static_cast<unsigned int>(THT_RESET_R_SC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_REV", THT_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TEST", THT_TEST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TSTBR", THT_TSTBR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TSTCNT", THT_TSTCNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TURESET", THT_TURESET, 0, 0x2000006),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(THT_TURESET_R_R40), static_cast<unsigned int>(THT_TURESET_R_R40),
                           "W", static_cast<unsigned int>(THT_TURESET_R_PU), static_cast<unsigned int>(THT_TURESET_R_PU),
                           "W", static_cast<unsigned int>(THT_TURESET_R_SC), static_cast<unsigned int>(THT_TURESET_R_SC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_VADDR", THT_VADDR, 0, 0xf8));
            // Module THC_Page7
            myRegs.add(new XDB::RegisterInfo("THT_CH0CTRL", THT_CH0CTRL, 0, 0xaaa892),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_DSL_WE), static_cast<unsigned int>(THT_CH0CTRL_C_DSL),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_TROS_WE), static_cast<unsigned int>(THT_CH0CTRL_C_TROS),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_SSOS_WE), static_cast<unsigned int>(THT_CH0CTRL_C_SSOS),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_TRSL_WE), static_cast<unsigned int>(THT_CH0CTRL_C_TRSL),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_SPSL_WE), static_cast<unsigned int>(THT_CH0CTRL_C_SPSL),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_STSL_WE), static_cast<unsigned int>(THT_CH0CTRL_C_STSL),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_TGS_WE), static_cast<unsigned int>(THT_CH0CTRL_C_TGS),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_SPS_WE), static_cast<unsigned int>(THT_CH0CTRL_C_SPS),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_STS_WE), static_cast<unsigned int>(THT_CH0CTRL_C_STS),
                           "WE", static_cast<unsigned int>(THT_CH0CTRL_C_SS01_WE), static_cast<unsigned int>(THT_CH0CTRL_C_SS01), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0EVCNT", THT_CH0EVCNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_CH0EVSKP", THT_CH0EVSKP, 0, 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0EVSKP_EVSKP_0_WE), static_cast<unsigned int>(THT_CH0EVSKP_EVSKP_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0MEAS", THT_CH0MEAS, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MFM_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MFM_0),
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MCT_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MCT_0),
                           "W", static_cast<unsigned int>(THT_CH0MEAS_MCT_0), static_cast<unsigned int>(THT_CH0MEAS_MCT_0),
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MF1D_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MF1D_0),
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MF0D_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MF0D_0),
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MTIM_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MTIM_0),
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MEVT_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MEVT_0),
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MWIN_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MWIN_0),
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MAUT_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MAUT_0),
                           "WE", static_cast<unsigned int>(THT_CH0MEAS_MTYP_0_WE), static_cast<unsigned int>(THT_CH0MEAS_MTYP_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0SPDLY", THT_CH0SPDLY, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0SPDLY_STOP_DEL_WE), static_cast<unsigned int>(THT_CH0SPDLY_STOP_DEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0SPHYA", THT_CH0SPHYA, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0SPHYA_SP_HYSA_0_WE), static_cast<unsigned int>(THT_CH0SPHYA_SP_HYSA_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0SPHYB", THT_CH0SPHYB, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0SPHYB_SP_HYSB_0_WE), static_cast<unsigned int>(THT_CH0SPHYB_SP_HYSB_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0SPTHD", THT_CH0SPTHD, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0SPTHD_SPTHD_0_WE), static_cast<unsigned int>(THT_CH0SPTHD_SPTHD_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0SSAVG", THT_CH0SSAVG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("THT_CH0STAT", THT_CH0STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_CH0STDLY", THT_CH0STDLY, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0STDLY_STRT_DEL_WE), static_cast<unsigned int>(THT_CH0STDLY_STRT_DEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0STHYA", THT_CH0STHYA, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0STHYA_ST_HYSA_0_WE), static_cast<unsigned int>(THT_CH0STHYA_ST_HYSA_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0STHYB", THT_CH0STHYB, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0STHYB_ST_HYSB_0_WE), static_cast<unsigned int>(THT_CH0STHYB_ST_HYSB_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0STTHD", THT_CH0STTHD, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0STTHD_STTHD_0_WE), static_cast<unsigned int>(THT_CH0STTHD_STTHD_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0TDCTL", THT_CH0TDCTL, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0TDCTL_TED_CTRL_WE), static_cast<unsigned int>(THT_CH0TDCTL_TED_CTRL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0TDEVT", THT_CH0TDEVT, 0, 0x7fffff));
            myRegs.add(new XDB::RegisterInfo("THT_CH0TISKP", THT_CH0TISKP, 0, 0x1fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0TISKP_TIME2SKIP_0_WE), static_cast<unsigned int>(THT_CH0TISKP_TIME2SKIP_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0TRDLY", THT_CH0TRDLY, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0TRDLY_TRIG_DEL_WE), static_cast<unsigned int>(THT_CH0TRDLY_TRIG_DEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0TRHYS", THT_CH0TRHYS, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0TRHYS_TR_HYS_0_WE), static_cast<unsigned int>(THT_CH0TRHYS_TR_HYS_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_CH0TRTHD", THT_CH0TRTHD, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_CH0TRTHD_TRTHD_0_WE), static_cast<unsigned int>(THT_CH0TRTHD_TRTHD_0), static_cast<const char*>(0)));
            // Module THC_Page8
            myRegs.add(new XDB::RegisterInfo("THT_CH0DAT", THT_CH0DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_CH0RST", THT_CH0RST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_MEMADDR", THT_MEMADDR, 0, 0x31fffffc),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(THT_MEMADDR_EMCMD_WE), static_cast<unsigned int>(THT_MEMADDR_EMCMD),
                           "WE", static_cast<unsigned int>(THT_MEMADDR_EMADR_WE), static_cast<unsigned int>(THT_MEMADDR_EMADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("THT_MEMDAT0", THT_MEMDAT0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("THT_MEMDAT1", THT_MEMDAT1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("THT_MEMDAT2", THT_MEMDAT2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("THT_MEMDAT3", THT_MEMDAT3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC01CNT", THT_TDC01CNT, 0, 0x83ffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0SP", THT_TDC0SP, 0, 0x8fffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1SP", THT_TDC1SP, 0, 0x8fffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1ST0", THT_TDC1ST0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1ST1", THT_TDC1ST1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1TD0", THT_TDC1TD0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1TD1", THT_TDC1TD1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC23CNT", THT_TDC23CNT, 0, 0x83ffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2SP", THT_TDC2SP, 0, 0x8fffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3SP", THT_TDC3SP, 0, 0x8fffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3ST0", THT_TDC3ST0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3ST1", THT_TDC3ST1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3TD0", THT_TDC3TD0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3TD1", THT_TDC3TD1, 0, 0x0));
            // Module THC_Page9
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD0", THT_TDC0AD0, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD1", THT_TDC0AD1, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD10", THT_TDC0AD10, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD11", THT_TDC0AD11, 0, 0x7ff0000));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD12", THT_TDC0AD12, 0, 0xfffe3ff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD14", THT_TDC0AD14, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD2", THT_TDC0AD2, 0, 0xffffffe));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD3", THT_TDC0AD3, 0, 0xfffffe0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD4", THT_TDC0AD4, 0, 0xffffdff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD5", THT_TDC0AD5, 0, 0xfe3ffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD6", THT_TDC0AD6, 0, 0xc0000ff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD7", THT_TDC0AD7, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD8I", THT_TDC0AD8I, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD8R", THT_TDC0AD8R, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD9I", THT_TDC0AD9I, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC0AD9R", THT_TDC0AD9R, 0, 0x0));
            // Module THC_PageA
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD0", THT_TDC1AD0, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD1", THT_TDC1AD1, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD10", THT_TDC1AD10, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD11", THT_TDC1AD11, 0, 0x7ff0000));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD12", THT_TDC1AD12, 0, 0xfffe3ff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD14", THT_TDC1AD14, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD2", THT_TDC1AD2, 0, 0xffffffe));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD3", THT_TDC1AD3, 0, 0xfffffe0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD4", THT_TDC1AD4, 0, 0xffffdff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD5", THT_TDC1AD5, 0, 0xfe3ffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD6", THT_TDC1AD6, 0, 0xc0000ff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD7", THT_TDC1AD7, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD8I", THT_TDC1AD8I, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD8R", THT_TDC1AD8R, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD9I", THT_TDC1AD9I, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC1AD9R", THT_TDC1AD9R, 0, 0x0));
            // Module THC_PageB
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD0", THT_TDC2AD0, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD1", THT_TDC2AD1, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD10", THT_TDC2AD10, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD11", THT_TDC2AD11, 0, 0x7ff0000));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD12", THT_TDC2AD12, 0, 0xfffe3ff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD14", THT_TDC2AD14, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD2", THT_TDC2AD2, 0, 0xffffffe));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD3", THT_TDC2AD3, 0, 0xfffffe0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD4", THT_TDC2AD4, 0, 0xffffdff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD5", THT_TDC2AD5, 0, 0xfe3ffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD6", THT_TDC2AD6, 0, 0xc0000ff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD7", THT_TDC2AD7, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD8I", THT_TDC2AD8I, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD8R", THT_TDC2AD8R, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD9I", THT_TDC2AD9I, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC2AD9R", THT_TDC2AD9R, 0, 0x0));
            // Module THC_PageC
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD0", THT_TDC3AD0, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD1", THT_TDC3AD1, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD10", THT_TDC3AD10, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD11", THT_TDC3AD11, 0, 0x7ff0000));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD12", THT_TDC3AD12, 0, 0xfffe3ff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD14", THT_TDC3AD14, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD2", THT_TDC3AD2, 0, 0xffffffe));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD3", THT_TDC3AD3, 0, 0xfffffe0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD4", THT_TDC3AD4, 0, 0xffffdff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD5", THT_TDC3AD5, 0, 0xfe3ffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD6", THT_TDC3AD6, 0, 0xc0000ff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD7", THT_TDC3AD7, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD8I", THT_TDC3AD8I, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD8R", THT_TDC3AD8R, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD9I", THT_TDC3AD9I, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("THT_TDC3AD9R", THT_TDC3AD9R, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End THC

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        THC::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG2
  } // namespace THCTL
} // namespace LTXC

#endif   // end of file
