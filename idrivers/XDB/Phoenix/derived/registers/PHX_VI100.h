#if !defined(_PHX_VI100_H_)
#define _PHX_VI100_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_VI100 {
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
      namespace VIC { 
     // Begin Module AWG
        // Definitions for AWG_rev0::AWG_CSR
        constexpr  XDB::REG_ADDR_TYPE AWG_CSR = 0xb00;
        XDB__REG_STRING_TYPE  AWG_CSR_EXCLUDE = "'ARM RUN PRIME'";
        XDB__REG_STRING_TYPE  AWG_CSR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_DBG = 0xfff00000;
        constexpr   int AWG_CSR_DBG_OFFSET = 20;
        constexpr   int AWG_CSR_DBG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_PRIME = 0x80000;
        constexpr   int AWG_CSR_PRIME_OFFSET = 19;
        constexpr   int AWG_CSR_PRIME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_ERR = 0x60000;
        constexpr   int AWG_CSR_TR_ERR_OFFSET = 17;
        constexpr   int AWG_CSR_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_BUSY = 0x10000;
        constexpr   int AWG_CSR_BUSY_OFFSET = 16;
        constexpr   int AWG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_NUM_LOOPS_EN_WE = 0x8000;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_WE_OFFSET = 15;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_NUM_LOOPS_EN = 0x4000;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_OFFSET = 14;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_WE = 0x2000;
        constexpr   int AWG_CSR_TR_WE_OFFSET = 13;
        constexpr   int AWG_CSR_TR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR = 0x1c00;
        constexpr   int AWG_CSR_TR_OFFSET = 10;
        constexpr   int AWG_CSR_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TYPE_WE = 0x200;
        constexpr   int AWG_CSR_TYPE_WE_OFFSET = 9;
        constexpr   int AWG_CSR_TYPE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TYPE = 0x180;
        constexpr   int AWG_CSR_TYPE_OFFSET = 7;
        constexpr   int AWG_CSR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_SRC_WE = 0x40;
        constexpr   int AWG_CSR_TR_SRC_WE_OFFSET = 6;
        constexpr   int AWG_CSR_TR_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_SRC = 0x30;
        constexpr   int AWG_CSR_TR_SRC_OFFSET = 4;
        constexpr   int AWG_CSR_TR_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_ARM_WE = 0x8;
        constexpr   int AWG_CSR_ARM_WE_OFFSET = 3;
        constexpr   int AWG_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_ARM = 0x4;
        constexpr   int AWG_CSR_ARM_OFFSET = 2;
        constexpr   int AWG_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_RUN_WE = 0x2;
        constexpr   int AWG_CSR_RUN_WE_OFFSET = 1;
        constexpr   int AWG_CSR_RUN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_RUN = 0x1;
        constexpr   int AWG_CSR_RUN_OFFSET = 0;
        constexpr   int AWG_CSR_RUN_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_TRG_TIMER
        constexpr  XDB::REG_ADDR_TYPE AWG_TRG_TIMER = 0xb04;
        XDB__REG_STRING_TYPE  AWG_TRG_TIMER_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_TRG_TIMER_VAL_WE = 0x1000000;
        constexpr   int AWG_TRG_TIMER_VAL_WE_OFFSET = 24;
        constexpr   int AWG_TRG_TIMER_VAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_TRG_TIMER_VAL = 0xffffff;
        constexpr   int AWG_TRG_TIMER_VAL_OFFSET = 0;
        constexpr   int AWG_TRG_TIMER_VAL_RESET = 0x0;
        constexpr   double AWG_TRG_TIMER_VAL_LSB = 10e-9;
        // Definitions for AWG_rev0::AWG_START
        constexpr  XDB::REG_ADDR_TYPE AWG_START = 0xb08;
        XDB__REG_STRING_TYPE  AWG_START_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_START_VAL = 0x3fffff;
        constexpr   int AWG_START_VAL_OFFSET = 0;
        constexpr   int AWG_START_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_START_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE AWG_START_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double AWG_START_VAL_LSB = 79.3469139e-6;
        constexpr   double AWG_START_VAL_LSB_arr[] = {79.3469139e-6, 158.693828e-6, 317.387655e-6, 793.540558e-6, 1.58708112e-3, 3.17416223e-3, 16.069356e-12, 160.69352e-12, 1.6069304e-9, 16.068827e-9, 160.64055e-9, 1.6016497e-6, 16.230051e-6};
        // Definitions for AWG_rev0::AWG_END
        constexpr  XDB::REG_ADDR_TYPE AWG_END = 0xb0c;
        XDB__REG_STRING_TYPE  AWG_END_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_END_VAL = 0x3fffff;
        constexpr   int AWG_END_VAL_OFFSET = 0;
        constexpr   int AWG_END_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_END_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE AWG_END_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double AWG_END_VAL_LSB = 79.3469139e-6;
        constexpr   double AWG_END_VAL_LSB_arr[] = {79.3469139e-6, 158.693828e-6, 317.387655e-6, 793.540558e-6, 1.58708112e-3, 3.17416223e-3, 16.069356e-12, 160.69352e-12, 1.6069304e-9, 16.068827e-9, 160.64055e-9, 1.6016497e-6, 16.230051e-6};
        // Definitions for AWG_rev0::AWG_STEP_SZ
        constexpr  XDB::REG_ADDR_TYPE AWG_STEP_SZ = 0xb10;
        XDB__REG_STRING_TYPE  AWG_STEP_SZ_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_STEP_SZ_VAL = 0xffffffff;
        constexpr   int AWG_STEP_SZ_VAL_OFFSET = 0;
        constexpr   int AWG_STEP_SZ_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_STEP_SZ_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE AWG_STEP_SZ_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double AWG_STEP_SZ_VAL_LSB = 1.21073782196045e-09;
        constexpr   double AWG_STEP_SZ_VAL_LSB_arr[] = {1.21073782196045e-09, 2.42147564697266e-09, 4.84295127868652e-09, 1.21084679870605e-08, 2.42169360351562e-08, 4.84338719177246e-08, 2.45198913574219e-16, 2.45198852539063e-15, 2.45198120117188e-14, 2.45190841674805e-13, 2.45118026733398e-12, 2.44392349243164e-11, 2.47650924682617e-10};
        // Definitions for AWG_rev0::AWG_NUM_POINTS
        constexpr  XDB::REG_ADDR_TYPE AWG_NUM_POINTS = 0xb14;
        XDB__REG_STRING_TYPE  AWG_NUM_POINTS_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_POINTS_POINTS_WE = 0x20000;
        constexpr   int AWG_NUM_POINTS_POINTS_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_POINTS_POINTS = 0x1ffff;
        constexpr   int AWG_NUM_POINTS_POINTS_OFFSET = 0;
        constexpr   int AWG_NUM_POINTS_POINTS_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_NUM_LOOPS
        constexpr  XDB::REG_ADDR_TYPE AWG_NUM_LOOPS = 0xb18;
        XDB__REG_STRING_TYPE  AWG_NUM_LOOPS_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_LOOPS_LOOPS_WE = 0x80000;
        constexpr   int AWG_NUM_LOOPS_LOOPS_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_LOOPS_LOOPS = 0x7ffff;
        constexpr   int AWG_NUM_LOOPS_LOOPS_OFFSET = 0;
        constexpr   int AWG_NUM_LOOPS_LOOPS_RESET = 0x0;
        // Definitions for AWG_rev0::DBG_AWG_OUTPUT
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_OUTPUT = 0xbf8;
        XDB__REG_STRING_TYPE  DBG_AWG_OUTPUT_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_OUTPUT_VAL = 0xffffffff;
        constexpr   int DBG_AWG_OUTPUT_VAL_OFFSET = 0;
        constexpr   int DBG_AWG_OUTPUT_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE DBG_AWG_OUTPUT_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DBG_AWG_OUTPUT_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double DBG_AWG_OUTPUT_VAL_LSB = 1.21073782196045e-09;
        constexpr   double DBG_AWG_OUTPUT_VAL_LSB_arr[] = {1.21073782196045e-09, 2.42147564697266e-09, 4.84295127868652e-09, 1.21084679870605e-08, 2.42169360351562e-08, 4.84338719177246e-08, 2.45198913574219e-16, 2.45198852539063e-15, 2.45198120117188e-14, 2.45190841674805e-13, 2.45118026733398e-12, 2.44392349243164e-11, 2.47650924682617e-10};
        // Definitions for AWG_rev0::DBG_AWG_STATE
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_STATE = 0xbfc;
        constexpr   int  DBG_AWG_STATE_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_AWG_STATE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_CURR_OFF = 0xff000000;
        constexpr   int DBG_AWG_STATE_CURR_OFF_OFFSET = 24;
        constexpr   int DBG_AWG_STATE_CURR_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_DP_STATE = 0xe00000;
        constexpr   int DBG_AWG_STATE_DP_STATE_OFFSET = 21;
        constexpr   int DBG_AWG_STATE_DP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_FILL = 0x1ff000;
        constexpr   int DBG_AWG_STATE_FILL_OFFSET = 12;
        constexpr   int DBG_AWG_STATE_FILL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_WSZ_GT128 = 0x800;
        constexpr   int DBG_AWG_STATE_WSZ_GT128_OFFSET = 11;
        constexpr   int DBG_AWG_STATE_WSZ_GT128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_WSZ = 0x7f0;
        constexpr   int DBG_AWG_STATE_WSZ_OFFSET = 4;
        constexpr   int DBG_AWG_STATE_WSZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_STATE = 0xf;
        constexpr   int DBG_AWG_STATE_STATE_OFFSET = 0;
        constexpr   int DBG_AWG_STATE_STATE_RESET = 0x0;
        // Definitions for AWG_rev0::DBG_AWG_ARB
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_ARB = 0xbf4;
        constexpr   int  DBG_AWG_ARB_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_AWG_ARB_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_END_OFF = 0xff000000;
        constexpr   int DBG_AWG_ARB_END_OFF_OFFSET = 24;
        constexpr   int DBG_AWG_ARB_END_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LAST_CURR_OFF = 0xff0000;
        constexpr   int DBG_AWG_ARB_LAST_CURR_OFF_OFFSET = 16;
        constexpr   int DBG_AWG_ARB_LAST_CURR_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LAST_END_OFF = 0xff00;
        constexpr   int DBG_AWG_ARB_LAST_END_OFF_OFFSET = 8;
        constexpr   int DBG_AWG_ARB_LAST_END_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LAST_LOOP_CNT = 0xf0;
        constexpr   int DBG_AWG_ARB_LAST_LOOP_CNT_OFFSET = 4;
        constexpr   int DBG_AWG_ARB_LAST_LOOP_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_ARB_DONE = 0x4;
        constexpr   int DBG_AWG_ARB_ARB_DONE_OFFSET = 2;
        constexpr   int DBG_AWG_ARB_ARB_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LAST_LOOP = 0x2;
        constexpr   int DBG_AWG_ARB_LAST_LOOP_OFFSET = 1;
        constexpr   int DBG_AWG_ARB_LAST_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LOOP_EN = 0x1;
        constexpr   int DBG_AWG_ARB_LOOP_EN_OFFSET = 0;
        constexpr   int DBG_AWG_ARB_LOOP_EN_RESET = 0x0;
      // End Module AWG
      // Begin Module CPI_SegIF_Pg0
        // Definitions for CPI_SegIF_Pg0_rev0::EVRGEN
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
        // Definitions for CPI_SegIF_Pg0_rev0::EVRDBG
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
        // Definitions for CPI_SegIF_Pg0_rev0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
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
        // Definitions for CPI_SegIF_Pg0_rev0::FPGA_DIAG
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
        // Definitions for CPI_SegIF_Pg0_rev0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegIF_Pg0
      // Begin Module CPI_SegRemote_Page31
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR = 0x1fd8;
        constexpr   int  ITRG_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRB = 0x80000000;
        constexpr   int ITRG_CSR_ERRB_OFFSET = 31;
        constexpr   int ITRG_CSR_ERRB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRA = 0x40000000;
        constexpr   int ITRG_CSR_ERRA_OFFSET = 30;
        constexpr   int ITRG_CSR_ERRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLYIP = 0x20000000;
        constexpr   int ITRG_CSR_DLYIP_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ARMED = 0x10000000;
        constexpr   int ITRG_CSR_ARMED_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_BUSY = 0x8000000;
        constexpr   int ITRG_CSR_BUSY_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR_WE = 0x4000000;
        constexpr   int ITRG_CSR_CTR_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTRM = 0x2000000;
        constexpr   int ITRG_CSR_CTRM_OFFSET = 25;
        constexpr   int ITRG_CSR_CTRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR = 0x1e00000;
        constexpr   int ITRG_CSR_CTR_OFFSET = 21;
        constexpr   int ITRG_CSR_CTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY_WE = 0x100000;
        constexpr   int ITRG_CSR_DLY_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY = 0xfffff;
        constexpr   int ITRG_CSR_DLY_OFFSET = 0;
        constexpr   int ITRG_CSR_DLY_RESET = 0xa;
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR_P
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR_P = 0x1fdc;
        constexpr   int  ITRG_CSR_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_MAX = 0xf00;
        constexpr   int ITRG_CSR_P_MAX_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA_WE = 0x40;
        constexpr   int ITRG_CSR_P_ENEVA_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA = 0x20;
        constexpr   int ITRG_CSR_P_ENEVA_OFFSET = 5;
        constexpr   int ITRG_CSR_P_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM_WE = 0x10;
        constexpr   int ITRG_CSR_P_NUM_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM = 0x7;
        constexpr   int ITRG_CSR_P_NUM_OFFSET = 0;
        constexpr   int ITRG_CSR_P_NUM_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page31_rev0::SBSLV_REV
        constexpr  XDB::REG_ADDR_TYPE SBSLV_REV = 0x1ffc;
        constexpr   int  SBSLV_REV_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MAJOR = 0xff0000;
        constexpr   int SBSLV_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MINOR = 0xff00;
        constexpr   int SBSLV_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_REV = 0xff;
        constexpr   int SBSLV_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page31
      // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::VIC_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_STAT = 0x100;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_PRIME_BSY = 0x40000000;
        constexpr   int VIC_STAT_PRIME_BSY_OFFSET = 30;
        constexpr   int VIC_STAT_PRIME_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_HOTSWITCH_ERR = 0x20000000;
        constexpr   int VIC_STAT_HOTSWITCH_ERR_OFFSET = 29;
        constexpr   int VIC_STAT_HOTSWITCH_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_SETTLE_CAP_BSY = 0x10000000;
        constexpr   int VIC_STAT_SETTLE_CAP_BSY_OFFSET = 28;
        constexpr   int VIC_STAT_SETTLE_CAP_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_HVAUTHZD_ERR = 0x8000000;
        constexpr   int VIC_STAT_HVAUTHZD_ERR_OFFSET = 27;
        constexpr   int VIC_STAT_HVAUTHZD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_LB_PRESENT = 0x4000000;
        constexpr   int VIC_STAT_LB_PRESENT_OFFSET = 26;
        constexpr   int VIC_STAT_LB_PRESENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_LB_PRESENT_ERR = 0x2000000;
        constexpr   int VIC_STAT_LB_PRESENT_ERR_OFFSET = 25;
        constexpr   int VIC_STAT_LB_PRESENT_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_ICL_ALM = 0x1000000;
        constexpr   int VIC_STAT_ICL_ALM_OFFSET = 24;
        constexpr   int VIC_STAT_ICL_ALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_VCL_ALM = 0x800000;
        constexpr   int VIC_STAT_VCL_ALM_OFFSET = 23;
        constexpr   int VIC_STAT_VCL_ALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_FASTCLP = 0x400000;
        constexpr   int VIC_STAT_FASTCLP_OFFSET = 22;
        constexpr   int VIC_STAT_FASTCLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_FCM_PAGE_ERR = 0x200000;
        constexpr   int VIC_STAT_FCM_PAGE_ERR_OFFSET = 21;
        constexpr   int VIC_STAT_FCM_PAGE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_AWG_TR_ERR = 0x100000;
        constexpr   int VIC_STAT_AWG_TR_ERR_OFFSET = 20;
        constexpr   int VIC_STAT_AWG_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_AWG_BUSY = 0x80000;
        constexpr   int VIC_STAT_AWG_BUSY_OFFSET = 19;
        constexpr   int VIC_STAT_AWG_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_DIG_TR_ERR = 0x40000;
        constexpr   int VIC_STAT_DIG_TR_ERR_OFFSET = 18;
        constexpr   int VIC_STAT_DIG_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_UPD_INV = 0x20000;
        constexpr   int VIC_STAT_UPD_INV_OFFSET = 17;
        constexpr   int VIC_STAT_UPD_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_CON_FIFO_AFUL = 0x10000;
        constexpr   int VIC_STAT_CON_FIFO_AFUL_OFFSET = 16;
        constexpr   int VIC_STAT_CON_FIFO_AFUL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_TIMEOUT = 0x8000;
        constexpr   int VIC_STAT_TIMEOUT_OFFSET = 15;
        constexpr   int VIC_STAT_TIMEOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_RAIL_OVF_UNF = 0x4000;
        constexpr   int VIC_STAT_RAIL_OVF_UNF_OFFSET = 14;
        constexpr   int VIC_STAT_RAIL_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_RAIL_BSY = 0x2000;
        constexpr   int VIC_STAT_RAIL_BSY_OFFSET = 13;
        constexpr   int VIC_STAT_RAIL_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_PLL_LOCK = 0x1000;
        constexpr   int VIC_STAT_PLL_LOCK_OFFSET = 12;
        constexpr   int VIC_STAT_PLL_LOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_OVERPOWER = 0x800;
        constexpr   int VIC_STAT_OVERPOWER_OFFSET = 11;
        constexpr   int VIC_STAT_OVERPOWER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_OVF_UNF = 0x400;
        constexpr   int VIC_STAT_OVF_UNF_OFFSET = 10;
        constexpr   int VIC_STAT_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_HVAUTHZD = 0x200;
        constexpr   int VIC_STAT_HVAUTHZD_OFFSET = 9;
        constexpr   int VIC_STAT_HVAUTHZD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_CON_BSY = 0x100;
        constexpr   int VIC_STAT_CON_BSY_OFFSET = 8;
        constexpr   int VIC_STAT_CON_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_CAPTURE_BSY = 0x80;
        constexpr   int VIC_STAT_CAPTURE_BSY_OFFSET = 7;
        constexpr   int VIC_STAT_CAPTURE_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_DDR_INIT = 0x40;
        constexpr   int VIC_STAT_DDR_INIT_OFFSET = 6;
        constexpr   int VIC_STAT_DDR_INIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_BIST_ERR = 0x20;
        constexpr   int VIC_STAT_BIST_ERR_OFFSET = 5;
        constexpr   int VIC_STAT_BIST_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_TD_TRANSIENT = 0x10;
        constexpr   int VIC_STAT_TD_TRANSIENT_OFFSET = 4;
        constexpr   int VIC_STAT_TD_TRANSIENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_CONVERT_BSY = 0x8;
        constexpr   int VIC_STAT_CONVERT_BSY_OFFSET = 3;
        constexpr   int VIC_STAT_CONVERT_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_TMR_BSY = 0x4;
        constexpr   int VIC_STAT_TMR_BSY_OFFSET = 2;
        constexpr   int VIC_STAT_TMR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_FRW_ERR = 0x2;
        constexpr   int VIC_STAT_FRW_ERR_OFFSET = 1;
        constexpr   int VIC_STAT_FRW_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_BUSY = 0x1;
        constexpr   int VIC_STAT_BUSY_OFFSET = 0;
        constexpr   int VIC_STAT_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_GCSR
        constexpr  XDB::REG_ADDR_TYPE VIC_GCSR = 0x104;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_PULSE_BUSY = 0x40;
        constexpr   int VIC_GCSR_PULSE_BUSY_OFFSET = 6;
        constexpr   int VIC_GCSR_PULSE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_LB_PRESENT_OVR_WE = 0x20;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_WE_OFFSET = 5;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_LB_PRESENT_OVR = 0x10;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_OFFSET = 4;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_LB_PRESENT_OVR_VAL_WE = 0x8;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_VAL_WE_OFFSET = 3;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_VAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_LB_PRESENT_OVR_VAL = 0x4;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_VAL_OFFSET = 2;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_FCM_PAGE_ERR_EN_WE = 0x2;
        constexpr   int VIC_GCSR_FCM_PAGE_ERR_EN_WE_OFFSET = 1;
        constexpr   int VIC_GCSR_FCM_PAGE_ERR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_FCM_PAGE_ERR_EN = 0x1;
        constexpr   int VIC_GCSR_FCM_PAGE_ERR_EN_OFFSET = 0;
        constexpr   int VIC_GCSR_FCM_PAGE_ERR_EN_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_CAPTURE_TD_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_CAPTURE_TD_STAT = 0x108;
        constexpr   XDB::REG_MASK_TYPE VIC_CAPTURE_TD_STAT_CAPTURE_BSY = 0xffff;
        constexpr   int VIC_CAPTURE_TD_STAT_CAPTURE_BSY_OFFSET = 0;
        constexpr   int VIC_CAPTURE_TD_STAT_CAPTURE_BSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_OVF_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_OVF_STAT = 0x10c;
        constexpr   XDB::REG_MASK_TYPE VIC_OVF_STAT_OVF_UNF = 0xffff;
        constexpr   int VIC_OVF_STAT_OVF_UNF_OFFSET = 0;
        constexpr   int VIC_OVF_STAT_OVF_UNF_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_CHAN_BSY
        constexpr  XDB::REG_ADDR_TYPE VIC_CHAN_BSY = 0x110;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH16_BSY = 0xc0000000;
        constexpr   int VIC_CHAN_BSY_CH16_BSY_OFFSET = 30;
        constexpr   int VIC_CHAN_BSY_CH16_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH15_BSY = 0x30000000;
        constexpr   int VIC_CHAN_BSY_CH15_BSY_OFFSET = 28;
        constexpr   int VIC_CHAN_BSY_CH15_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH14_BSY = 0xc000000;
        constexpr   int VIC_CHAN_BSY_CH14_BSY_OFFSET = 26;
        constexpr   int VIC_CHAN_BSY_CH14_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH13_BSY = 0x3000000;
        constexpr   int VIC_CHAN_BSY_CH13_BSY_OFFSET = 24;
        constexpr   int VIC_CHAN_BSY_CH13_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH12_BSY = 0xc00000;
        constexpr   int VIC_CHAN_BSY_CH12_BSY_OFFSET = 22;
        constexpr   int VIC_CHAN_BSY_CH12_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH11_BSY = 0x300000;
        constexpr   int VIC_CHAN_BSY_CH11_BSY_OFFSET = 20;
        constexpr   int VIC_CHAN_BSY_CH11_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH10_BSY = 0xc0000;
        constexpr   int VIC_CHAN_BSY_CH10_BSY_OFFSET = 18;
        constexpr   int VIC_CHAN_BSY_CH10_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH9_BSY = 0x30000;
        constexpr   int VIC_CHAN_BSY_CH9_BSY_OFFSET = 16;
        constexpr   int VIC_CHAN_BSY_CH9_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH8_BSY = 0xc000;
        constexpr   int VIC_CHAN_BSY_CH8_BSY_OFFSET = 14;
        constexpr   int VIC_CHAN_BSY_CH8_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH7_BSY = 0x3000;
        constexpr   int VIC_CHAN_BSY_CH7_BSY_OFFSET = 12;
        constexpr   int VIC_CHAN_BSY_CH7_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH6_BSY = 0xc00;
        constexpr   int VIC_CHAN_BSY_CH6_BSY_OFFSET = 10;
        constexpr   int VIC_CHAN_BSY_CH6_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH5_BSY = 0x300;
        constexpr   int VIC_CHAN_BSY_CH5_BSY_OFFSET = 8;
        constexpr   int VIC_CHAN_BSY_CH5_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH4_BSY = 0xc0;
        constexpr   int VIC_CHAN_BSY_CH4_BSY_OFFSET = 6;
        constexpr   int VIC_CHAN_BSY_CH4_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH3_BSY = 0x30;
        constexpr   int VIC_CHAN_BSY_CH3_BSY_OFFSET = 4;
        constexpr   int VIC_CHAN_BSY_CH3_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH2_BSY = 0xc;
        constexpr   int VIC_CHAN_BSY_CH2_BSY_OFFSET = 2;
        constexpr   int VIC_CHAN_BSY_CH2_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH1_BSY = 0x3;
        constexpr   int VIC_CHAN_BSY_CH1_BSY_OFFSET = 0;
        constexpr   int VIC_CHAN_BSY_CH1_BSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_DIG_TR_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_DIG_TR_STAT = 0x114;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH16_ERR = 0xc0000000;
        constexpr   int VIC_DIG_TR_STAT_CH16_ERR_OFFSET = 30;
        constexpr   int VIC_DIG_TR_STAT_CH16_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH15_ERR = 0x30000000;
        constexpr   int VIC_DIG_TR_STAT_CH15_ERR_OFFSET = 28;
        constexpr   int VIC_DIG_TR_STAT_CH15_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH14_ERR = 0xc000000;
        constexpr   int VIC_DIG_TR_STAT_CH14_ERR_OFFSET = 26;
        constexpr   int VIC_DIG_TR_STAT_CH14_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH13_ERR = 0x3000000;
        constexpr   int VIC_DIG_TR_STAT_CH13_ERR_OFFSET = 24;
        constexpr   int VIC_DIG_TR_STAT_CH13_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH12_ERR = 0xc00000;
        constexpr   int VIC_DIG_TR_STAT_CH12_ERR_OFFSET = 22;
        constexpr   int VIC_DIG_TR_STAT_CH12_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH11_ERR = 0x300000;
        constexpr   int VIC_DIG_TR_STAT_CH11_ERR_OFFSET = 20;
        constexpr   int VIC_DIG_TR_STAT_CH11_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH10_ERR = 0xc0000;
        constexpr   int VIC_DIG_TR_STAT_CH10_ERR_OFFSET = 18;
        constexpr   int VIC_DIG_TR_STAT_CH10_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH9_ERR = 0x30000;
        constexpr   int VIC_DIG_TR_STAT_CH9_ERR_OFFSET = 16;
        constexpr   int VIC_DIG_TR_STAT_CH9_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH8_ERR = 0xc000;
        constexpr   int VIC_DIG_TR_STAT_CH8_ERR_OFFSET = 14;
        constexpr   int VIC_DIG_TR_STAT_CH8_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH7_ERR = 0x3000;
        constexpr   int VIC_DIG_TR_STAT_CH7_ERR_OFFSET = 12;
        constexpr   int VIC_DIG_TR_STAT_CH7_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH6_ERR = 0xc00;
        constexpr   int VIC_DIG_TR_STAT_CH6_ERR_OFFSET = 10;
        constexpr   int VIC_DIG_TR_STAT_CH6_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH5_ERR = 0x300;
        constexpr   int VIC_DIG_TR_STAT_CH5_ERR_OFFSET = 8;
        constexpr   int VIC_DIG_TR_STAT_CH5_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH4_ERR = 0xc0;
        constexpr   int VIC_DIG_TR_STAT_CH4_ERR_OFFSET = 6;
        constexpr   int VIC_DIG_TR_STAT_CH4_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH3_ERR = 0x30;
        constexpr   int VIC_DIG_TR_STAT_CH3_ERR_OFFSET = 4;
        constexpr   int VIC_DIG_TR_STAT_CH3_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH2_ERR = 0xc;
        constexpr   int VIC_DIG_TR_STAT_CH2_ERR_OFFSET = 2;
        constexpr   int VIC_DIG_TR_STAT_CH2_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH1_ERR = 0x3;
        constexpr   int VIC_DIG_TR_STAT_CH1_ERR_OFFSET = 0;
        constexpr   int VIC_DIG_TR_STAT_CH1_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_AWG_BSY
        constexpr  XDB::REG_ADDR_TYPE VIC_AWG_BSY = 0x118;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH16_BSY = 0x8000;
        constexpr   int VIC_AWG_BSY_CH16_BSY_OFFSET = 15;
        constexpr   int VIC_AWG_BSY_CH16_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH15_BSY = 0x4000;
        constexpr   int VIC_AWG_BSY_CH15_BSY_OFFSET = 14;
        constexpr   int VIC_AWG_BSY_CH15_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH14_BSY = 0x2000;
        constexpr   int VIC_AWG_BSY_CH14_BSY_OFFSET = 13;
        constexpr   int VIC_AWG_BSY_CH14_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH13_BSY = 0x1000;
        constexpr   int VIC_AWG_BSY_CH13_BSY_OFFSET = 12;
        constexpr   int VIC_AWG_BSY_CH13_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH12_BSY = 0x800;
        constexpr   int VIC_AWG_BSY_CH12_BSY_OFFSET = 11;
        constexpr   int VIC_AWG_BSY_CH12_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH11_BSY = 0x400;
        constexpr   int VIC_AWG_BSY_CH11_BSY_OFFSET = 10;
        constexpr   int VIC_AWG_BSY_CH11_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH10_BSY = 0x200;
        constexpr   int VIC_AWG_BSY_CH10_BSY_OFFSET = 9;
        constexpr   int VIC_AWG_BSY_CH10_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH9_BSY = 0x100;
        constexpr   int VIC_AWG_BSY_CH9_BSY_OFFSET = 8;
        constexpr   int VIC_AWG_BSY_CH9_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH8_BSY = 0x80;
        constexpr   int VIC_AWG_BSY_CH8_BSY_OFFSET = 7;
        constexpr   int VIC_AWG_BSY_CH8_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH7_BSY = 0x40;
        constexpr   int VIC_AWG_BSY_CH7_BSY_OFFSET = 6;
        constexpr   int VIC_AWG_BSY_CH7_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH6_BSY = 0x20;
        constexpr   int VIC_AWG_BSY_CH6_BSY_OFFSET = 5;
        constexpr   int VIC_AWG_BSY_CH6_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH5_BSY = 0x10;
        constexpr   int VIC_AWG_BSY_CH5_BSY_OFFSET = 4;
        constexpr   int VIC_AWG_BSY_CH5_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH4_BSY = 0x8;
        constexpr   int VIC_AWG_BSY_CH4_BSY_OFFSET = 3;
        constexpr   int VIC_AWG_BSY_CH4_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH3_BSY = 0x4;
        constexpr   int VIC_AWG_BSY_CH3_BSY_OFFSET = 2;
        constexpr   int VIC_AWG_BSY_CH3_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH2_BSY = 0x2;
        constexpr   int VIC_AWG_BSY_CH2_BSY_OFFSET = 1;
        constexpr   int VIC_AWG_BSY_CH2_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH1_BSY = 0x1;
        constexpr   int VIC_AWG_BSY_CH1_BSY_OFFSET = 0;
        constexpr   int VIC_AWG_BSY_CH1_BSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_AWG_TR_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_AWG_TR_STAT = 0x11c;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH16_ERR = 0xc0000000;
        constexpr   int VIC_AWG_TR_STAT_CH16_ERR_OFFSET = 30;
        constexpr   int VIC_AWG_TR_STAT_CH16_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH15_ERR = 0x30000000;
        constexpr   int VIC_AWG_TR_STAT_CH15_ERR_OFFSET = 28;
        constexpr   int VIC_AWG_TR_STAT_CH15_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH14_ERR = 0xc000000;
        constexpr   int VIC_AWG_TR_STAT_CH14_ERR_OFFSET = 26;
        constexpr   int VIC_AWG_TR_STAT_CH14_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH13_ERR = 0x3000000;
        constexpr   int VIC_AWG_TR_STAT_CH13_ERR_OFFSET = 24;
        constexpr   int VIC_AWG_TR_STAT_CH13_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH12_ERR = 0xc00000;
        constexpr   int VIC_AWG_TR_STAT_CH12_ERR_OFFSET = 22;
        constexpr   int VIC_AWG_TR_STAT_CH12_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH11_ERR = 0x300000;
        constexpr   int VIC_AWG_TR_STAT_CH11_ERR_OFFSET = 20;
        constexpr   int VIC_AWG_TR_STAT_CH11_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH10_ERR = 0xc0000;
        constexpr   int VIC_AWG_TR_STAT_CH10_ERR_OFFSET = 18;
        constexpr   int VIC_AWG_TR_STAT_CH10_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH9_ERR = 0x30000;
        constexpr   int VIC_AWG_TR_STAT_CH9_ERR_OFFSET = 16;
        constexpr   int VIC_AWG_TR_STAT_CH9_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH8_ERR = 0xc000;
        constexpr   int VIC_AWG_TR_STAT_CH8_ERR_OFFSET = 14;
        constexpr   int VIC_AWG_TR_STAT_CH8_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH7_ERR = 0x3000;
        constexpr   int VIC_AWG_TR_STAT_CH7_ERR_OFFSET = 12;
        constexpr   int VIC_AWG_TR_STAT_CH7_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH6_ERR = 0xc00;
        constexpr   int VIC_AWG_TR_STAT_CH6_ERR_OFFSET = 10;
        constexpr   int VIC_AWG_TR_STAT_CH6_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH5_ERR = 0x300;
        constexpr   int VIC_AWG_TR_STAT_CH5_ERR_OFFSET = 8;
        constexpr   int VIC_AWG_TR_STAT_CH5_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH4_ERR = 0xc0;
        constexpr   int VIC_AWG_TR_STAT_CH4_ERR_OFFSET = 6;
        constexpr   int VIC_AWG_TR_STAT_CH4_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH3_ERR = 0x30;
        constexpr   int VIC_AWG_TR_STAT_CH3_ERR_OFFSET = 4;
        constexpr   int VIC_AWG_TR_STAT_CH3_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH2_ERR = 0xc;
        constexpr   int VIC_AWG_TR_STAT_CH2_ERR_OFFSET = 2;
        constexpr   int VIC_AWG_TR_STAT_CH2_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH1_ERR = 0x3;
        constexpr   int VIC_AWG_TR_STAT_CH1_ERR_OFFSET = 0;
        constexpr   int VIC_AWG_TR_STAT_CH1_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_FASTCLP_FCM_ERR
        constexpr  XDB::REG_ADDR_TYPE VIC_FASTCLP_FCM_ERR = 0x120;
        constexpr   XDB::REG_MASK_TYPE VIC_FASTCLP_FCM_ERR_FASTCLP = 0xffff0000;
        constexpr   int VIC_FASTCLP_FCM_ERR_FASTCLP_OFFSET = 16;
        constexpr   int VIC_FASTCLP_FCM_ERR_FASTCLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR = 0xffff;
        constexpr   int VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR_OFFSET = 0;
        constexpr   int VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_ICL_ALM
        constexpr  XDB::REG_ADDR_TYPE VIC_ICL_ALM = 0x124;
        constexpr   XDB::REG_MASK_TYPE VIC_ICL_ALM_SRC = 0xffff0000;
        constexpr   int VIC_ICL_ALM_SRC_OFFSET = 16;
        constexpr   int VIC_ICL_ALM_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_ICL_ALM_SNK = 0xffff;
        constexpr   int VIC_ICL_ALM_SNK_OFFSET = 0;
        constexpr   int VIC_ICL_ALM_SNK_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_VCL_ALM
        constexpr  XDB::REG_ADDR_TYPE VIC_VCL_ALM = 0x128;
        constexpr   XDB::REG_MASK_TYPE VIC_VCL_ALM_HIGH = 0xffff0000;
        constexpr   int VIC_VCL_ALM_HIGH_OFFSET = 16;
        constexpr   int VIC_VCL_ALM_HIGH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_VCL_ALM_LOW = 0xffff;
        constexpr   int VIC_VCL_ALM_LOW_OFFSET = 0;
        constexpr   int VIC_VCL_ALM_LOW_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_SAFETY
        constexpr  XDB::REG_ADDR_TYPE VIC_SAFETY = 0x12c;
        constexpr   XDB::REG_MASK_TYPE VIC_SAFETY_LB_PRESENT_ERR = 0xffff;
        constexpr   int VIC_SAFETY_LB_PRESENT_ERR_OFFSET = 0;
        constexpr   int VIC_SAFETY_LB_PRESENT_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::HOTSWITCH_CHK
        constexpr  XDB::REG_ADDR_TYPE HOTSWITCH_CHK = 0x130;
        constexpr   XDB::REG_MASK_TYPE HOTSWITCH_CHK_OPEN_ERR = 0xffff0000;
        constexpr   int HOTSWITCH_CHK_OPEN_ERR_OFFSET = 16;
        constexpr   int HOTSWITCH_CHK_OPEN_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HOTSWITCH_CHK_CLOSE_ERR = 0xffff;
        constexpr   int HOTSWITCH_CHK_CLOSE_ERR_OFFSET = 0;
        constexpr   int HOTSWITCH_CHK_CLOSE_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::PULSE_STAT
        constexpr  XDB::REG_ADDR_TYPE PULSE_STAT = 0x134;
        constexpr   XDB::REG_MASK_TYPE PULSE_STAT_BUSY = 0xffff;
        constexpr   int PULSE_STAT_BUSY_OFFSET = 0;
        constexpr   int PULSE_STAT_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_SETTLE
        constexpr  XDB::REG_ADDR_TYPE VIC_SETTLE = 0x138;
        constexpr   XDB::REG_MASK_TYPE VIC_SETTLE_TIMEOUT = 0xffff0000;
        constexpr   int VIC_SETTLE_TIMEOUT_OFFSET = 16;
        constexpr   int VIC_SETTLE_TIMEOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_SETTLE_BUSY = 0xffff;
        constexpr   int VIC_SETTLE_BUSY_OFFSET = 0;
        constexpr   int VIC_SETTLE_BUSY_RESET = 0x0;
      // End Module GLOBAL
      // Begin Module FCM
        // Definitions for FCM_rev0::FCM_CSR
        constexpr  XDB::REG_ADDR_TYPE FCM_CSR = 0x200;
        constexpr   int  FCM_CSR_N_RSRC = 1;
        constexpr   int  FCM_CSR_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  FCM_CSR_EXCLUDE = "'FV_RNG IRNG FV_MODE GANG'";
        XDB__REG_STRING_TYPE  FCM_CSR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_TMR_BSY = 0x80000000;
        constexpr   int FCM_CSR_TMR_BSY_OFFSET = 31;
        constexpr   int FCM_CSR_TMR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_BW_WE = 0x8000000;
        constexpr   int FCM_CSR_BW_WE_OFFSET = 27;
        constexpr   int FCM_CSR_BW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_BW = 0x7000000;
        constexpr   int FCM_CSR_BW_OFFSET = 24;
        constexpr   int FCM_CSR_BW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_CAL_BYPASS_WE = 0x800000;
        constexpr   int FCM_CSR_CAL_BYPASS_WE_OFFSET = 23;
        constexpr   int FCM_CSR_CAL_BYPASS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_CAL_BYPASS = 0x400000;
        constexpr   int FCM_CSR_CAL_BYPASS_OFFSET = 22;
        constexpr   int FCM_CSR_CAL_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_GANG_WE = 0x200000;
        constexpr   int FCM_CSR_GANG_WE_OFFSET = 21;
        constexpr   int FCM_CSR_GANG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_GANG = 0x180000;
        constexpr   int FCM_CSR_GANG_OFFSET = 19;
        constexpr   int FCM_CSR_GANG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_AMC_WE = 0x40000;
        constexpr   int FCM_CSR_AMC_WE_OFFSET = 18;
        constexpr   int FCM_CSR_AMC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_AMC = 0x20000;
        constexpr   int FCM_CSR_AMC_OFFSET = 17;
        constexpr   int FCM_CSR_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_FV_RNG_WE = 0x10000;
        constexpr   int FCM_CSR_FV_RNG_WE_OFFSET = 16;
        constexpr   int FCM_CSR_FV_RNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_FV_RNG = 0xe000;
        constexpr   int FCM_CSR_FV_RNG_OFFSET = 13;
        constexpr   int FCM_CSR_FV_RNG_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_MVD_RNG_WE = 0x1000;
        constexpr   int FCM_CSR_MVD_RNG_WE_OFFSET = 12;
        constexpr   int FCM_CSR_MVD_RNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_MVD_RNG = 0xc00;
        constexpr   int FCM_CSR_MVD_RNG_OFFSET = 10;
        constexpr   int FCM_CSR_MVD_RNG_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_MV_RNG_WE = 0x200;
        constexpr   int FCM_CSR_MV_RNG_WE_OFFSET = 9;
        constexpr   int FCM_CSR_MV_RNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_MV_RNG = 0x1c0;
        constexpr   int FCM_CSR_MV_RNG_OFFSET = 6;
        constexpr   int FCM_CSR_MV_RNG_RESET = 0x6;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_IRNG_WE = 0x20;
        constexpr   int FCM_CSR_IRNG_WE_OFFSET = 5;
        constexpr   int FCM_CSR_IRNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_IRNG = 0x1c;
        constexpr   int FCM_CSR_IRNG_OFFSET = 2;
        constexpr   int FCM_CSR_IRNG_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_FV_MODE_WE = 0x2;
        constexpr   int FCM_CSR_FV_MODE_WE_OFFSET = 1;
        constexpr   int FCM_CSR_FV_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_FV_MODE = 0x1;
        constexpr   int FCM_CSR_FV_MODE_OFFSET = 0;
        constexpr   int FCM_CSR_FV_MODE_RESET = 0x1;
        // Definitions for FCM_rev0::FV_REF
        constexpr  XDB::REG_ADDR_TYPE FV_REF = 0x204;
        constexpr   int  FV_REF_RTLGEN = 0;
        constexpr   int  FV_REF_N_RSRC = 1;
        constexpr   int  FV_REF_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  FV_REF_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FV_REF_SET_VAL = 0xffff;
        constexpr   int FV_REF_SET_VAL_OFFSET = 0;
        constexpr   int FV_REF_SET_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE FV_REF_SET_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE FV_REF_SET_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", 0};
        constexpr   double FV_REF_SET_VAL_LSB = 79.3469139e-6;
        constexpr   double FV_REF_SET_VAL_LSB_arr[] = {79.3469139e-6, 158.693828e-6, 317.387655e-6, 793.540558e-6, 1.58708112e-3, 3.17416223e-3};
        // Definitions for FCM_rev0::FI_REF
        constexpr  XDB::REG_ADDR_TYPE FI_REF = 0x208;
        constexpr   int  FI_REF_RTLGEN = 0;
        constexpr   int  FI_REF_N_RSRC = 1;
        constexpr   int  FI_REF_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  FI_REF_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FI_REF_SET_VAL = 0xffff;
        constexpr   int FI_REF_SET_VAL_OFFSET = 0;
        constexpr   int FI_REF_SET_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE FI_REF_SET_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE FI_REF_SET_VAL_RANGE[] = {"I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double FI_REF_SET_VAL_LSB = 16.069356e-12;
        constexpr   double FI_REF_SET_VAL_LSB_arr[] = {16.069356e-12, 160.69352e-12, 1.6069304e-9, 16.068827e-9, 160.64055e-9, 1.6016497e-6, 16.230051e-6};
        // Definitions for FCM_rev0::ICL_REF
        constexpr  XDB::REG_ADDR_TYPE ICL_REF = 0x20c;
        constexpr   int  ICL_REF_N_RSRC = 1;
        constexpr   int  ICL_REF_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  ICL_REF_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE ICL_REF_SNK_WE = 0x40000000;
        constexpr   int ICL_REF_SNK_WE_OFFSET = 30;
        constexpr   int ICL_REF_SNK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ICL_REF_SNK = 0x3fff0000;
        constexpr   int ICL_REF_SNK_OFFSET = 16;
        constexpr   int ICL_REF_SNK_RESET = 0x30d0;
        XDB__REG_STRING_TYPE ICL_REF_SNK_MODE = "Straight";
        XDB__REG_STRING_TYPE ICL_REF_SNK_RANGE[] = {"C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double ICL_REF_SNK_LSB = -40.2872305e-12;
        constexpr   double ICL_REF_SNK_LSB_arr[] = {-40.2872305e-12, -0.40287219e-9, -4.02870989e-9, -40.2859023e-9, -0.4027394e-6, -4.01547081e-6, -40.6901042e-6};
        constexpr   XDB::REG_MASK_TYPE ICL_REF_SRC_WE = 0x4000;
        constexpr   int ICL_REF_SRC_WE_OFFSET = 14;
        constexpr   int ICL_REF_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ICL_REF_SRC = 0x3fff;
        constexpr   int ICL_REF_SRC_OFFSET = 0;
        constexpr   int ICL_REF_SRC_RESET = 0x30d0;
        XDB__REG_STRING_TYPE ICL_REF_SRC_MODE = "Straight";
        XDB__REG_STRING_TYPE ICL_REF_SRC_RANGE[] = {"C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double ICL_REF_SRC_LSB = 40.2872305e-12;
        constexpr   double ICL_REF_SRC_LSB_arr[] = {40.2872305e-12, 0.40287219e-9, 4.02870989e-9, 40.2859023e-9, 0.4027394e-6, 4.01547081e-6, 40.6901042e-6};
        // Definitions for FCM_rev0::VCL_REF
        constexpr  XDB::REG_ADDR_TYPE VCL_REF = 0x210;
        constexpr   int  VCL_REF_N_RSRC = 1;
        constexpr   int  VCL_REF_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  VCL_REF_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE VCL_REF_LO_WE = 0x40000000;
        constexpr   int VCL_REF_LO_WE_OFFSET = 30;
        constexpr   int VCL_REF_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VCL_REF_LO = 0x3fff0000;
        constexpr   int VCL_REF_LO_OFFSET = 16;
        constexpr   int VCL_REF_LO_RESET = 0x1ad;
        XDB__REG_STRING_TYPE VCL_REF_LO_MODE = "Straight";
        XDB__REG_STRING_TYPE VCL_REF_LO_RANGE[] = {"C100V", 0};
        constexpr   double VCL_REF_LO_LSB = -6.424753e-3;
        constexpr   XDB::REG_MASK_TYPE VCL_REF_HI_WE = 0x4000;
        constexpr   int VCL_REF_HI_WE_OFFSET = 14;
        constexpr   int VCL_REF_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VCL_REF_HI = 0x3fff;
        constexpr   int VCL_REF_HI_OFFSET = 0;
        constexpr   int VCL_REF_HI_RESET = 0x1ad;
        XDB__REG_STRING_TYPE VCL_REF_HI_MODE = "Straight";
        XDB__REG_STRING_TYPE VCL_REF_HI_RANGE[] = {"C100V", 0};
        constexpr   double VCL_REF_HI_LSB = 6.424753e-3;
        // Definitions for FCM_rev0::COEFF_CAL
        constexpr  XDB::REG_ADDR_TYPE COEFF_CAL = 0x214;
        constexpr   int  COEFF_CAL_RTLGEN = 0;
        XDB__REG_STRING_TYPE  COEFF_CAL_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE COEFF_CAL_CALDAT = 0x3ffff;
        constexpr   int COEFF_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE COEFF_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE COEFF_CAL_CALDAT_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", "M1P25V", "M2P5V", "M5V", "M10V", "M25V", "M50V", "M100V", "MU3V", "M3V", "M6V", "M500NA", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", "C100V", "C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double COEFF_CAL_CALDAT_LSB = 19.83672847e-6;
        constexpr   double COEFF_CAL_CALDAT_LSB_arr[] = {19.83672847e-6, 39.67345693e-6, 79.34691386e-6, 198.3851395e-6, 396.770279e-6, 793.540558e-6, 4.017339e-12, 40.17338e-12, 401.7326e-12, 4.01720675e-9, 40.1601375e-9, 400.412425e-9, 4.05751275e-6, 12.15935e-6, 24.31870e-6, 48.63739e-6, 97.27478e-6, 242.91371e-6, 485.82741e-6, 971.65483e-6, 12.15934753e-6, 24.31869507e-6, 48.63739014e-6, 4.815583023e-12, 48.15581593e-12, 481.55673e-12, 4.815424258e-9, 48.13994405e-9, 479.974245e-9, 4.863739013e-6, 6.424753e-3, 40.2872305e-12, 0.40287219e-9, 4.02870989e-9, 40.2859023e-9, 0.4027394e-6, 4.01547081e-6, 40.6901042e-6};
        // Definitions for FCM_rev0::COEFF_CAL_P
        constexpr  XDB::REG_ADDR_TYPE COEFF_CAL_P = 0x218;
        constexpr   int  COEFF_CAL_P_N_RSRC = 1;
        constexpr   int  COEFF_CAL_P_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  COEFF_CAL_P_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE COEFF_CAL_P_PTR = 0x1ff;
        constexpr   int COEFF_CAL_P_PTR_OFFSET = 0;
        constexpr   int COEFF_CAL_P_PTR_RESET = 0x0;
        // Definitions for FCM_rev0::FV_COR
        constexpr  XDB::REG_ADDR_TYPE FV_COR = 0x21c;
        constexpr   int  FV_COR_N_RSRC = 1;
        constexpr   int  FV_COR_N_RSRC_PER = 2;
        constexpr   int  FV_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FV_COR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FV_COR_OVF_UNF = 0x80000000;
        constexpr   int FV_COR_OVF_UNF_OFFSET = 31;
        constexpr   int FV_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FV_COR_VAL = 0xffff;
        constexpr   int FV_COR_VAL_OFFSET = 0;
        constexpr   int FV_COR_VAL_RESET = 0x8000;
        XDB__REG_STRING_TYPE FV_COR_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE FV_COR_VAL_RANGE[] = {"F2P5V", "F5V", "F10V", "F25V", "F50V", "F100V", 0};
        constexpr   double FV_COR_VAL_LSB = 79.3469139e-6;
        constexpr   double FV_COR_VAL_LSB_arr[] = {79.3469139e-6, 158.693828e-6, 317.387655e-6, 793.540558e-6, 1.58708112e-3, 3.17416223e-3};
        // Definitions for FCM_rev0::FI_COR
        constexpr  XDB::REG_ADDR_TYPE FI_COR = 0x220;
        constexpr   int  FI_COR_N_RSRC = 1;
        constexpr   int  FI_COR_N_RSRC_PER = 2;
        constexpr   int  FI_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FI_COR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FI_COR_OVF_UNF = 0x80000000;
        constexpr   int FI_COR_OVF_UNF_OFFSET = 31;
        constexpr   int FI_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FI_COR_VAL = 0xffff;
        constexpr   int FI_COR_VAL_OFFSET = 0;
        constexpr   int FI_COR_VAL_RESET = 0x8000;
        XDB__REG_STRING_TYPE FI_COR_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE FI_COR_VAL_RANGE[] = {"I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double FI_COR_VAL_LSB = 16.069356e-12;
        constexpr   double FI_COR_VAL_LSB_arr[] = {16.069356e-12, 160.69352e-12, 1.6069304e-9, 16.068827e-9, 160.64055e-9, 1.6016497e-6, 16.230051e-6};
        // Definitions for FCM_rev0::ICL_COR
        constexpr  XDB::REG_ADDR_TYPE ICL_COR = 0x224;
        constexpr   int  ICL_COR_N_RSRC = 1;
        constexpr   int  ICL_COR_N_RSRC_PER = 2;
        constexpr   int  ICL_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  ICL_COR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE ICL_COR_OVF_UNF = 0x80000000;
        constexpr   int ICL_COR_OVF_UNF_OFFSET = 31;
        constexpr   int ICL_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ICL_COR_SNK = 0x3fff0000;
        constexpr   int ICL_COR_SNK_OFFSET = 16;
        constexpr   int ICL_COR_SNK_RESET = 0x30d0;
        XDB__REG_STRING_TYPE ICL_COR_SNK_MODE = "Straight";
        XDB__REG_STRING_TYPE ICL_COR_SNK_RANGE[] = {"C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double ICL_COR_SNK_LSB = -40.2872305e-12;
        constexpr   double ICL_COR_SNK_LSB_arr[] = {-40.2872305e-12, -0.40287219e-9, -4.02870989e-9, -40.2859023e-9, -0.4027394e-6, -4.01547081e-6, -40.6901042e-6};
        constexpr   XDB::REG_MASK_TYPE ICL_COR_SRC = 0x3fff;
        constexpr   int ICL_COR_SRC_OFFSET = 0;
        constexpr   int ICL_COR_SRC_RESET = 0x30d0;
        XDB__REG_STRING_TYPE ICL_COR_SRC_MODE = "Straight";
        XDB__REG_STRING_TYPE ICL_COR_SRC_RANGE[] = {"C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double ICL_COR_SRC_LSB = 40.2872305e-12;
        constexpr   double ICL_COR_SRC_LSB_arr[] = {40.2872305e-12, 0.40287219e-9, 4.02870989e-9, 40.2859023e-9, 0.4027394e-6, 4.01547081e-6, 40.6901042e-6};
        // Definitions for FCM_rev0::VCL_COR
        constexpr  XDB::REG_ADDR_TYPE VCL_COR = 0x228;
        constexpr   int  VCL_COR_N_RSRC = 1;
        constexpr   int  VCL_COR_N_RSRC_PER = 2;
        constexpr   int  VCL_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  VCL_COR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE VCL_COR_OVF_UNF = 0x80000000;
        constexpr   int VCL_COR_OVF_UNF_OFFSET = 31;
        constexpr   int VCL_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VCL_COR_LO = 0x3fff0000;
        constexpr   int VCL_COR_LO_OFFSET = 16;
        constexpr   int VCL_COR_LO_RESET = 0x1ad;
        XDB__REG_STRING_TYPE VCL_COR_LO_MODE = "Straight";
        XDB__REG_STRING_TYPE VCL_COR_LO_RANGE[] = {"C100V", 0};
        constexpr   double VCL_COR_LO_LSB = -6.424753e-3;
        constexpr   XDB::REG_MASK_TYPE VCL_COR_HI = 0x3fff;
        constexpr   int VCL_COR_HI_OFFSET = 0;
        constexpr   int VCL_COR_HI_RESET = 0x1ad;
        XDB__REG_STRING_TYPE VCL_COR_HI_MODE = "Straight";
        XDB__REG_STRING_TYPE VCL_COR_HI_RANGE[] = {"C100V", 0};
        constexpr   double VCL_COR_HI_LSB = 6.424753e-3;
        // Definitions for FCM_rev0::DIG_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_CSR = 0x22c;
        constexpr   int  DIG_CSR_N_RSRC = 1;
        constexpr   int  DIG_CSR_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_CSR_EXCLUDE = "'ARM EN'";
        XDB__REG_STRING_TYPE  DIG_CSR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_CLR_SAMPLE_CNT = 0x80000000;
        constexpr   int DIG_CSR_CLR_SAMPLE_CNT_OFFSET = 31;
        constexpr   int DIG_CSR_CLR_SAMPLE_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_ARM_WE = 0x40000000;
        constexpr   int DIG_CSR_ARM_WE_OFFSET = 30;
        constexpr   int DIG_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_ARM = 0x20000000;
        constexpr   int DIG_CSR_ARM_OFFSET = 29;
        constexpr   int DIG_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_EN_WE = 0x10000000;
        constexpr   int DIG_CSR_EN_WE_OFFSET = 28;
        constexpr   int DIG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_EN = 0xe000000;
        constexpr   int DIG_CSR_EN_OFFSET = 25;
        constexpr   int DIG_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TR_WE = 0x1000000;
        constexpr   int DIG_CSR_TR_WE_OFFSET = 24;
        constexpr   int DIG_CSR_TR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TRE = 0x800000;
        constexpr   int DIG_CSR_TRE_OFFSET = 23;
        constexpr   int DIG_CSR_TRE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TR = 0x700000;
        constexpr   int DIG_CSR_TR_OFFSET = 20;
        constexpr   int DIG_CSR_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_COUNT_WE = 0x40000;
        constexpr   int DIG_CSR_COUNT_WE_OFFSET = 18;
        constexpr   int DIG_CSR_COUNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_COUNT = 0x3ffff;
        constexpr   int DIG_CSR_COUNT_OFFSET = 0;
        constexpr   int DIG_CSR_COUNT_RESET = 0x1;
        // Definitions for FCM_rev0::DIG_START
        constexpr  XDB::REG_ADDR_TYPE DIG_START = 0x230;
        constexpr   int  DIG_START_N_RSRC = 1;
        constexpr   int  DIG_START_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_START_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_START_DLY = 0x3ffff;
        constexpr   int DIG_START_DLY_OFFSET = 0;
        constexpr   int DIG_START_DLY_RESET = 0x0;
        // Definitions for FCM_rev0::DIG_STEP
        constexpr  XDB::REG_ADDR_TYPE DIG_STEP = 0x234;
        constexpr   int  DIG_STEP_N_RSRC = 1;
        constexpr   int  DIG_STEP_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_STEP_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_STEP_WE = 0x800000;
        constexpr   int DIG_STEP_STEP_WE_OFFSET = 23;
        constexpr   int DIG_STEP_STEP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_STEP = 0x400000;
        constexpr   int DIG_STEP_STEP_OFFSET = 22;
        constexpr   int DIG_STEP_STEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_DLY_WE = 0x200000;
        constexpr   int DIG_STEP_DLY_WE_OFFSET = 21;
        constexpr   int DIG_STEP_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_DLY = 0x1fffff;
        constexpr   int DIG_STEP_DLY_OFFSET = 0;
        constexpr   int DIG_STEP_DLY_RESET = 0x0;
        // Definitions for FCM_rev0::DIG_AVG
        constexpr  XDB::REG_ADDR_TYPE DIG_AVG = 0x238;
        constexpr   int  DIG_AVG_N_RSRC = 1;
        constexpr   int  DIG_AVG_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_AVG_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_AVG_COUNT = 0xfff;
        constexpr   int DIG_AVG_COUNT_OFFSET = 0;
        constexpr   int DIG_AVG_COUNT_RESET = 0x0;
        // Definitions for FCM_rev0::DIG_MV_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_MV_DATA = 0x23c;
        constexpr   int  DIG_MV_DATA_N_RSRC = 1;
        constexpr   int  DIG_MV_DATA_N_RSRC_PER = 2;
        constexpr   int  DIG_MV_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MV_DATA_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_OVF_UNF = 0x80000000;
        constexpr   int DIG_MV_DATA_OVF_UNF_OFFSET = 31;
        constexpr   int DIG_MV_DATA_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_DATA = 0x7fffffff;
        constexpr   int DIG_MV_DATA_DATA_OFFSET = 0;
        constexpr   int DIG_MV_DATA_DATA_RESET = 0x0;
        XDB__REG_STRING_TYPE DIG_MV_DATA_DATA_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DIG_MV_DATA_DATA_RANGE[] = {"M1P25V", "M2P5V", "M5V", "M10V", "M25V", "M50V", "M100V", "MU3V", "M3V", "M6V", 0};
        constexpr   double DIG_MV_DATA_DATA_LSB = 48.63739014e-6;
        constexpr   double DIG_MV_DATA_DATA_LSB_arr[] = {48.63739014e-6, 97.27478027e-6, 194.54956055e-6, 389.09912109e-6, 971.65482768e-6, 1.94330965535e-3, 3.88661931070e-3, 12.15934753e-6, 24.31869507e-6, 48.63739014e-6};
        // Definitions for FCM_rev0::DIG_MI_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_MI_DATA = 0x240;
        constexpr   int  DIG_MI_DATA_N_RSRC = 1;
        constexpr   int  DIG_MI_DATA_N_RSRC_PER = 2;
        constexpr   int  DIG_MI_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MI_DATA_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_OVF_UNF = 0x80000000;
        constexpr   int DIG_MI_DATA_OVF_UNF_OFFSET = 31;
        constexpr   int DIG_MI_DATA_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_DATA = 0x7fffffff;
        constexpr   int DIG_MI_DATA_DATA_OFFSET = 0;
        constexpr   int DIG_MI_DATA_DATA_RESET = 0x0;
        XDB__REG_STRING_TYPE DIG_MI_DATA_DATA_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DIG_MI_DATA_DATA_RANGE[] = {"M500NA", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", 0};
        constexpr   double DIG_MI_DATA_DATA_LSB = 19.26233209e-12;
        constexpr   double DIG_MI_DATA_DATA_LSB_arr[] = {19.26233209e-12, 192.623263726e-12, 1.92622692e-9, 19.26169703e-9, 192.55977619e-9, 1.91989698e-6, 19.45495605e-6};
        // Definitions for FCM_rev0::SAMPLE_CNT
        constexpr  XDB::REG_ADDR_TYPE SAMPLE_CNT = 0x244;
        constexpr   int  SAMPLE_CNT_N_RSRC = 1;
        constexpr   int  SAMPLE_CNT_N_RSRC_PER = 2;
        constexpr   int  SAMPLE_CNT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  SAMPLE_CNT_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE SAMPLE_CNT_DIG_TR_ERR = 0xc0000000;
        constexpr   int SAMPLE_CNT_DIG_TR_ERR_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE SAMPLE_CNT_VAL = 0x7ffff;
        constexpr   int SAMPLE_CNT_VAL_OFFSET = 0;
        constexpr   int SAMPLE_CNT_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DIG_ID
        constexpr  XDB::REG_ADDR_TYPE DIG_ID = 0x248;
        constexpr   int  DIG_ID_N_RSRC = 1;
        constexpr   int  DIG_ID_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_ID_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_ID_ID = 0xfffff;
        constexpr   int DIG_ID_ID_OFFSET = 0;
        constexpr   int DIG_ID_ID_RESET = 0x0;
        // Definitions for FCM_rev0::ACT_SETTLE
        constexpr  XDB::REG_ADDR_TYPE ACT_SETTLE = 0x24c;
        constexpr   int  ACT_SETTLE_N_RSRC = 1;
        constexpr   int  ACT_SETTLE_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  ACT_SETTLE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE ACT_SETTLE_TIMEOUT = 0x80000000;
        constexpr   int ACT_SETTLE_TIMEOUT_OFFSET = 31;
        constexpr   int ACT_SETTLE_TIMEOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ACT_SETTLE_VAL = 0x3fff;
        constexpr   int ACT_SETTLE_VAL_OFFSET = 0;
        constexpr   int ACT_SETTLE_VAL_RESET = 0x14;
        // Definitions for FCM_rev0::SETTLE_CTL
        constexpr  XDB::REG_ADDR_TYPE SETTLE_CTL = 0x250;
        constexpr   int  SETTLE_CTL_N_RSRC = 1;
        constexpr   int  SETTLE_CTL_N_RSRC_PER = 2;
        constexpr   int  SETTLE_CTL_RTLGEN = 0;
        XDB__REG_STRING_TYPE  SETTLE_CTL_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_EN_WE = 0x80000000;
        constexpr   int SETTLE_CTL_CAPTURE_EN_WE_OFFSET = 31;
        constexpr   int SETTLE_CTL_CAPTURE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_EN = 0x40000000;
        constexpr   int SETTLE_CTL_CAPTURE_EN_OFFSET = 30;
        constexpr   int SETTLE_CTL_CAPTURE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_RANGE_ERR = 0x2000;
        constexpr   int SETTLE_CTL_RANGE_ERR_OFFSET = 13;
        constexpr   int SETTLE_CTL_RANGE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_NWPS = 0x1ffe;
        constexpr   int SETTLE_CTL_NWPS_OFFSET = 1;
        constexpr   int SETTLE_CTL_NWPS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_COMPLETE = 0x1;
        constexpr   int SETTLE_CTL_CAPTURE_COMPLETE_OFFSET = 0;
        constexpr   int SETTLE_CTL_CAPTURE_COMPLETE_RESET = 0x0;
        // Definitions for FCM_rev0::INT_DISCON_CTL
        constexpr  XDB::REG_ADDR_TYPE INT_DISCON_CTL = 0x254;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_FV_RNG_TMR_WE = 0x100000;
        constexpr   int INT_DISCON_CTL_FV_RNG_TMR_WE_OFFSET = 20;
        constexpr   int INT_DISCON_CTL_FV_RNG_TMR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_FV_RNG_TMR = 0xfc000;
        constexpr   int INT_DISCON_CTL_FV_RNG_TMR_OFFSET = 14;
        constexpr   int INT_DISCON_CTL_FV_RNG_TMR_RESET = 0x18;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_FV_MODE_TMR_WE = 0x2000;
        constexpr   int INT_DISCON_CTL_FV_MODE_TMR_WE_OFFSET = 13;
        constexpr   int INT_DISCON_CTL_FV_MODE_TMR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_FV_MODE_TMR = 0x1f80;
        constexpr   int INT_DISCON_CTL_FV_MODE_TMR_OFFSET = 7;
        constexpr   int INT_DISCON_CTL_FV_MODE_TMR_RESET = 0x18;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_IRNG_TMR_WE = 0x40;
        constexpr   int INT_DISCON_CTL_IRNG_TMR_WE_OFFSET = 6;
        constexpr   int INT_DISCON_CTL_IRNG_TMR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_IRNG_TMR = 0x3f;
        constexpr   int INT_DISCON_CTL_IRNG_TMR_OFFSET = 0;
        constexpr   int INT_DISCON_CTL_IRNG_TMR_RESET = 0x7;
        // Definitions for FCM_rev0::DBG_SETTLE_MODE_ERR
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE_MODE_ERR = 0x2d4;
        constexpr   int  DBG_SETTLE_MODE_ERR_N_RSRC = 1;
        constexpr   int  DBG_SETTLE_MODE_ERR_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_SETTLE_MODE_ERR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_MODE_ERR_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_MODE_ERR_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_MODE_ERR_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::TM_CMPH
        constexpr  XDB::REG_ADDR_TYPE TM_CMPH = 0x258;
        constexpr   int  TM_CMPH_N_RSRC = 1;
        constexpr   int  TM_CMPH_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  TM_CMPH_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_MVMI_WE = 0x40000;
        constexpr   int TM_CMPH_MVMI_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_MVMI = 0x20000;
        constexpr   int TM_CMPH_MVMI_OFFSET = 17;
        constexpr   int TM_CMPH_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_VAL_WE = 0x10000;
        constexpr   int TM_CMPH_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_VAL = 0xffff;
        constexpr   int TM_CMPH_VAL_OFFSET = 0;
        constexpr   int TM_CMPH_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE TM_CMPH_VAL_MODE = "2s-comp";
        XDB__REG_STRING_TYPE TM_CMPH_VAL_RANGE[] = {"M1P25V", "M2P5V", "M5V", "M10V", "M25V", "M50V", "M100V M500NA", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", 0};
        constexpr   double TM_CMPH_VAL_LSB = 48.63739014e-6;
        constexpr   double TM_CMPH_VAL_LSB_arr[] = {48.63739014e-6, 97.27478027e-6, 194.54956055e-6, 389.09912109e-6, 971.65482768e-6, 1.94330965535e-3, 3.88661931070e-3, 19.26233209e-12, 192.623263726e-12, 1.92622692e-9, 19.26169703e-9, 192.55977619e-9, 1.91989698e-6, 19.45495605e-6};
        // Definitions for FCM_rev0::TM_CMPL
        constexpr  XDB::REG_ADDR_TYPE TM_CMPL = 0x25c;
        constexpr   int  TM_CMPL_N_RSRC = 1;
        constexpr   int  TM_CMPL_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  TM_CMPL_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_MVMI_WE = 0x40000;
        constexpr   int TM_CMPL_MVMI_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_MVMI = 0x20000;
        constexpr   int TM_CMPL_MVMI_OFFSET = 17;
        constexpr   int TM_CMPL_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_VAL_WE = 0x10000;
        constexpr   int TM_CMPL_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_VAL = 0xffff;
        constexpr   int TM_CMPL_VAL_OFFSET = 0;
        constexpr   int TM_CMPL_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE TM_CMPL_VAL_MODE = "2s-comp";
        XDB__REG_STRING_TYPE TM_CMPL_VAL_RANGE[] = {"M1P25V", "M2P5V", "M5V", "M10V", "M25V", "M50V", "M100V M500NA", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", 0};
        constexpr   double TM_CMPL_VAL_LSB = 48.63739014e-6;
        constexpr   double TM_CMPL_VAL_LSB_arr[] = {48.63739014e-6, 97.27478027e-6, 194.54956055e-6, 389.09912109e-6, 971.65482768e-6, 1.94330965535e-3, 3.88661931070e-3, 19.26233209e-12, 192.623263726e-12, 1.92622692e-9, 19.26169703e-9, 192.55977619e-9, 1.91989698e-6, 19.45495605e-6};
        // Definitions for FCM_rev0::DBG_SETTLE_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE_PREV = 0x2cc;
        constexpr   int  DBG_SETTLE_PREV_N_RSRC = 1;
        constexpr   int  DBG_SETTLE_PREV_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_SETTLE_PREV_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_PREV_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_PREV_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_PREV_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_PULSE
        constexpr  XDB::REG_ADDR_TYPE DBG_PULSE = 0x2d0;
        constexpr   int  DBG_PULSE_N_RSRC = 1;
        constexpr   int  DBG_PULSE_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_PULSE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_PULSE_VAL = 0xffffffff;
        constexpr   int DBG_PULSE_VAL_OFFSET = 0;
        constexpr   int DBG_PULSE_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_SETTLE
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE = 0x2d8;
        constexpr   int  DBG_SETTLE_N_RSRC = 1;
        constexpr   int  DBG_SETTLE_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_SETTLE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_MEAS_UNF_OVF
        constexpr  XDB::REG_ADDR_TYPE DBG_MEAS_UNF_OVF = 0x2dc;
        constexpr   int  DBG_MEAS_UNF_OVF_N_RSRC = 1;
        constexpr   int  DBG_MEAS_UNF_OVF_N_RSRC_PER = 2;
        constexpr   int  DBG_MEAS_UNF_OVF_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_MEAS_UNF_OVF_RESOURCES = "0,2-31";
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_COUNT = 0xffff0000;
        constexpr   int DBG_MEAS_UNF_OVF_COUNT_OFFSET = 16;
        constexpr   int DBG_MEAS_UNF_OVF_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_PER_SAMPLE_WE = 0x8000;
        constexpr   int DBG_MEAS_UNF_OVF_PER_SAMPLE_WE_OFFSET = 15;
        constexpr   int DBG_MEAS_UNF_OVF_PER_SAMPLE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_PER_SAMPLE = 0x4000;
        constexpr   int DBG_MEAS_UNF_OVF_PER_SAMPLE_OFFSET = 14;
        constexpr   int DBG_MEAS_UNF_OVF_PER_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_MVD_STAT = 0xfc0;
        constexpr   int DBG_MEAS_UNF_OVF_MVD_STAT_OFFSET = 6;
        constexpr   int DBG_MEAS_UNF_OVF_MVD_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_MI_STAT = 0x38;
        constexpr   int DBG_MEAS_UNF_OVF_MI_STAT_OFFSET = 3;
        constexpr   int DBG_MEAS_UNF_OVF_MI_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_MV_STAT = 0x7;
        constexpr   int DBG_MEAS_UNF_OVF_MV_STAT_OFFSET = 0;
        constexpr   int DBG_MEAS_UNF_OVF_MV_STAT_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_MVD_DATA
        constexpr  XDB::REG_ADDR_TYPE DBG_MVD_DATA = 0x2e0;
        constexpr   int  DBG_MVD_DATA_N_RSRC = 1;
        constexpr   int  DBG_MVD_DATA_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_MVD_DATA_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_DATA_VALID = 0x80000000;
        constexpr   int DBG_MVD_DATA_VALID_OFFSET = 31;
        constexpr   int DBG_MVD_DATA_VALID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_DATA_DATA = 0x3ffff;
        constexpr   int DBG_MVD_DATA_DATA_OFFSET = 0;
        constexpr   int DBG_MVD_DATA_DATA_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_SCRATCH
        constexpr  XDB::REG_ADDR_TYPE DBG_SCRATCH = 0x2e4;
        constexpr   int  DBG_SCRATCH_N_RSRC = 1;
        constexpr   int  DBG_SCRATCH_N_RSRC_PER = 2;
        constexpr   int  DBG_SCRATCH_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_SCRATCH_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_SCRATCH_VAL = 0xffffffff;
        constexpr   int DBG_SCRATCH_VAL_OFFSET = 0;
        constexpr   int DBG_SCRATCH_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_PEND_RANGE
        constexpr  XDB::REG_ADDR_TYPE DBG_PEND_RANGE = 0x2e8;
        constexpr   int  DBG_PEND_RANGE_N_RSRC = 1;
        constexpr   int  DBG_PEND_RANGE_N_RSRC_PER = 2;
        constexpr   int  DBG_PEND_RANGE_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_PEND_RANGE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_RNG_BUSY = 0x80000000;
        constexpr   int DBG_PEND_RANGE_RNG_BUSY_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_FV_RNG_PEND = 0x80;
        constexpr   int DBG_PEND_RANGE_FV_RNG_PEND_OFFSET = 7;
        constexpr   int DBG_PEND_RANGE_FV_RNG_PEND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_FV_RNG = 0x70;
        constexpr   int DBG_PEND_RANGE_FV_RNG_OFFSET = 4;
        constexpr   int DBG_PEND_RANGE_FV_RNG_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_IRNG_PEND = 0x8;
        constexpr   int DBG_PEND_RANGE_IRNG_PEND_OFFSET = 3;
        constexpr   int DBG_PEND_RANGE_IRNG_PEND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_IRNG = 0x7;
        constexpr   int DBG_PEND_RANGE_IRNG_OFFSET = 0;
        constexpr   int DBG_PEND_RANGE_IRNG_RESET = 0x4;
        // Definitions for FCM_rev0::DBG_POWER_CHK
        constexpr  XDB::REG_ADDR_TYPE DBG_POWER_CHK = 0x2ec;
        constexpr   int  DBG_POWER_CHK_N_RSRC = 1;
        constexpr   int  DBG_POWER_CHK_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_POWER_CHK_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_OVERPOWER = 0x80000000;
        constexpr   int DBG_POWER_CHK_OVERPOWER_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_CHECK2_FAIL = 0x40000000;
        constexpr   int DBG_POWER_CHK_CHECK2_FAIL_OFFSET = 30;
        constexpr   int DBG_POWER_CHK_CHECK2_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_CHECK1_FAIL = 0x20000000;
        constexpr   int DBG_POWER_CHK_CHECK1_FAIL_OFFSET = 29;
        constexpr   int DBG_POWER_CHK_CHECK1_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_OVERCURRENT = 0x10000000;
        constexpr   int DBG_POWER_CHK_OVERCURRENT_OFFSET = 28;
        constexpr   int DBG_POWER_CHK_OVERCURRENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_CHK2_POWER = 0xfffc000;
        constexpr   int DBG_POWER_CHK_CHK2_POWER_OFFSET = 14;
        constexpr   int DBG_POWER_CHK_CHK2_POWER_RESET = 0x0;
        constexpr   double DBG_POWER_CHK_CHK2_POWER_LSB = 2.1654e-3;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_CHK1_POWER = 0x3fff;
        constexpr   int DBG_POWER_CHK_CHK1_POWER_OFFSET = 0;
        constexpr   int DBG_POWER_CHK_CHK1_POWER_RESET = 0x0;
        constexpr   double DBG_POWER_CHK_CHK1_POWER_LSB = 2.1654e-3;
        // Definitions for FCM_rev0::DBG_CHAN_SE
        constexpr  XDB::REG_ADDR_TYPE DBG_CHAN_SE = 0x2f0;
        constexpr   int  DBG_CHAN_SE_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_CHAN_SE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_BUSY = 0x80000000;
        constexpr   int DBG_CHAN_SE_BUSY_OFFSET = 31;
        constexpr   int DBG_CHAN_SE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_WE = 0x10000000;
        constexpr   int DBG_CHAN_SE_CLP_WE_OFFSET = 28;
        constexpr   int DBG_CHAN_SE_CLP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_PI = 0x8000000;
        constexpr   int DBG_CHAN_SE_CLP_PI_OFFSET = 27;
        constexpr   int DBG_CHAN_SE_CLP_PI_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_PV = 0x4000000;
        constexpr   int DBG_CHAN_SE_CLP_PV_OFFSET = 26;
        constexpr   int DBG_CHAN_SE_CLP_PV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_NI = 0x2000000;
        constexpr   int DBG_CHAN_SE_CLP_NI_OFFSET = 25;
        constexpr   int DBG_CHAN_SE_CLP_NI_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_NV = 0x1000000;
        constexpr   int DBG_CHAN_SE_CLP_NV_OFFSET = 24;
        constexpr   int DBG_CHAN_SE_CLP_NV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_BW_SEL_WE = 0x800000;
        constexpr   int DBG_CHAN_SE_BW_SEL_WE_OFFSET = 23;
        constexpr   int DBG_CHAN_SE_BW_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_BW_SEL = 0x700000;
        constexpr   int DBG_CHAN_SE_BW_SEL_OFFSET = 20;
        constexpr   int DBG_CHAN_SE_BW_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FORCE_WE = 0x80000;
        constexpr   int DBG_CHAN_SE_FORCE_WE_OFFSET = 19;
        constexpr   int DBG_CHAN_SE_FORCE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FI = 0x40000;
        constexpr   int DBG_CHAN_SE_FI_OFFSET = 18;
        constexpr   int DBG_CHAN_SE_FI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FMODE = 0x30000;
        constexpr   int DBG_CHAN_SE_FMODE_OFFSET = 16;
        constexpr   int DBG_CHAN_SE_FMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_MV_DIV_WE = 0x8000;
        constexpr   int DBG_CHAN_SE_MV_DIV_WE_OFFSET = 15;
        constexpr   int DBG_CHAN_SE_MV_DIV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_MV_DIV = 0x4000;
        constexpr   int DBG_CHAN_SE_MV_DIV_OFFSET = 14;
        constexpr   int DBG_CHAN_SE_MV_DIV_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FV_WE = 0x2000;
        constexpr   int DBG_CHAN_SE_FV_WE_OFFSET = 13;
        constexpr   int DBG_CHAN_SE_FV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FV = 0x1000;
        constexpr   int DBG_CHAN_SE_FV_OFFSET = 12;
        constexpr   int DBG_CHAN_SE_FV_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_KELVIN_WE = 0x800;
        constexpr   int DBG_CHAN_SE_KELVIN_WE_OFFSET = 11;
        constexpr   int DBG_CHAN_SE_KELVIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_LS_GND_L = 0x400;
        constexpr   int DBG_CHAN_SE_LS_GND_L_OFFSET = 10;
        constexpr   int DBG_CHAN_SE_LS_GND_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_HS_LCL = 0x200;
        constexpr   int DBG_CHAN_SE_HS_LCL_OFFSET = 9;
        constexpr   int DBG_CHAN_SE_HS_LCL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_HS_LS_L = 0x100;
        constexpr   int DBG_CHAN_SE_HS_LS_L_OFFSET = 8;
        constexpr   int DBG_CHAN_SE_HS_LS_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_PDWN_WE = 0x80;
        constexpr   int DBG_CHAN_SE_PDWN_WE_OFFSET = 7;
        constexpr   int DBG_CHAN_SE_PDWN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_PDWN = 0x40;
        constexpr   int DBG_CHAN_SE_PDWN_OFFSET = 6;
        constexpr   int DBG_CHAN_SE_PDWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_AMMETER_COMP_WE = 0x20;
        constexpr   int DBG_CHAN_SE_AMMETER_COMP_WE_OFFSET = 5;
        constexpr   int DBG_CHAN_SE_AMMETER_COMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_AMMETER_COMP = 0x10;
        constexpr   int DBG_CHAN_SE_AMMETER_COMP_OFFSET = 4;
        constexpr   int DBG_CHAN_SE_AMMETER_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_VRNG_WE = 0x8;
        constexpr   int DBG_CHAN_SE_VRNG_WE_OFFSET = 3;
        constexpr   int DBG_CHAN_SE_VRNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_VRNG = 0x7;
        constexpr   int DBG_CHAN_SE_VRNG_OFFSET = 0;
        constexpr   int DBG_CHAN_SE_VRNG_RESET = 0x6;
        // Definitions for FCM_rev0::DBG_CHAN_SE_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_CHAN_SE_PREV = 0x2f4;
        constexpr   int  DBG_CHAN_SE_PREV_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_PREV_VAL = 0x3ff;
        constexpr   int DBG_CHAN_SE_PREV_VAL_OFFSET = 0;
        constexpr   int DBG_CHAN_SE_PREV_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_CHAN_SE_PREV_P
        constexpr  XDB::REG_ADDR_TYPE DBG_CHAN_SE_PREV_P = 0x2f8;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_PREV_P_PTR = 0x3f;
        constexpr   int DBG_CHAN_SE_PREV_P_PTR_OFFSET = 0;
        constexpr   int DBG_CHAN_SE_PREV_P_PTR_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_PA_RNG
        constexpr  XDB::REG_ADDR_TYPE DBG_PA_RNG = 0x2fc;
        constexpr   int  DBG_PA_RNG_N_RSRC = 1;
        constexpr   int  DBG_PA_RNG_N_RSRC_PER = 2;
        constexpr   int  DBG_PA_RNG_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_PA_RNG_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_RNG_BUSY = 0x80000000;
        constexpr   int DBG_PA_RNG_RNG_BUSY_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_PA_OCFLG_L = 0x40;
        constexpr   int DBG_PA_RNG_PA_OCFLG_L_OFFSET = 6;
        constexpr   int DBG_PA_RNG_PA_OCFLG_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_FV_HRNG_WE = 0x20;
        constexpr   int DBG_PA_RNG_FV_HRNG_WE_OFFSET = 5;
        constexpr   int DBG_PA_RNG_FV_HRNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_FV_HRNG = 0x10;
        constexpr   int DBG_PA_RNG_FV_HRNG_OFFSET = 4;
        constexpr   int DBG_PA_RNG_FV_HRNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_IRANGE_WE = 0x8;
        constexpr   int DBG_PA_RNG_IRANGE_WE_OFFSET = 3;
        constexpr   int DBG_PA_RNG_IRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_IRANGE = 0x7;
        constexpr   int DBG_PA_RNG_IRANGE_OFFSET = 0;
        constexpr   int DBG_PA_RNG_IRANGE_RESET = 0x7;
      // End Module FCM
      // Begin Module RAIL
        // Definitions for RAIL_rev0::RAIL_CSR
        constexpr  XDB::REG_ADDR_TYPE RAIL_CSR = 0x300;
        XDB__REG_STRING_TYPE  RAIL_CSR_EXCLUDE = "'HVAUTHZD_ERR1 HVAUTHZD_ERR2 HVAUTHZD_ERR3 HVAUTHZD_ERR4'";
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_HVAUTHZD_ERR4 = 0x800;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR4_OFFSET = 11;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_HVAUTHZD_ERR3 = 0x400;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR3_OFFSET = 10;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_HVAUTHZD_ERR2 = 0x200;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR2_OFFSET = 9;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_HVAUTHZD_ERR1 = 0x100;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR1_OFFSET = 8;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_RAIL_CAL_EN_WE = 0x80;
        constexpr   int RAIL_CSR_RAIL_CAL_EN_WE_OFFSET = 7;
        constexpr   int RAIL_CSR_RAIL_CAL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_RAIL_CAL_EN = 0x40;
        constexpr   int RAIL_CSR_RAIL_CAL_EN_OFFSET = 6;
        constexpr   int RAIL_CSR_RAIL_CAL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_RAIL_SETTLE_BSY = 0x20;
        constexpr   int RAIL_CSR_RAIL_SETTLE_BSY_OFFSET = 5;
        constexpr   int RAIL_CSR_RAIL_SETTLE_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_SLOW_SPI_WE = 0x10;
        constexpr   int RAIL_CSR_SLOW_SPI_WE_OFFSET = 4;
        constexpr   int RAIL_CSR_SLOW_SPI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_SLOW_SPI = 0x8;
        constexpr   int RAIL_CSR_SLOW_SPI_OFFSET = 3;
        constexpr   int RAIL_CSR_SLOW_SPI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_BYPASS_WE = 0x4;
        constexpr   int RAIL_CSR_BYPASS_WE_OFFSET = 2;
        constexpr   int RAIL_CSR_BYPASS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_BYPASS = 0x2;
        constexpr   int RAIL_CSR_BYPASS_OFFSET = 1;
        constexpr   int RAIL_CSR_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_RAIL_BSY = 0x1;
        constexpr   int RAIL_CSR_RAIL_BSY_OFFSET = 0;
        constexpr   int RAIL_CSR_RAIL_BSY_RESET = 0x0;
        // Definitions for RAIL_rev0::RAIL_REF
        constexpr  XDB::REG_ADDR_TYPE RAIL_REF = 0x304;
        constexpr   int  RAIL_REF_RTLGEN = 0;
        XDB__REG_STRING_TYPE  RAIL_REF_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_EN100_WE = 0x80000000;
        constexpr   int RAIL_REF_EN100_WE_OFFSET = 31;
        constexpr   int RAIL_REF_EN100_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_EN100 = 0x40000000;
        constexpr   int RAIL_REF_EN100_OFFSET = 30;
        constexpr   int RAIL_REF_EN100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_POS_WE = 0x20000000;
        constexpr   int RAIL_REF_POS_WE_OFFSET = 29;
        constexpr   int RAIL_REF_POS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_POS = 0x1fff8000;
        constexpr   int RAIL_REF_POS_OFFSET = 15;
        constexpr   int RAIL_REF_POS_RESET = 0x1706;
        constexpr   double RAIL_REF_POS_LSB = 4.071605e-3;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_NEG_WE = 0x4000;
        constexpr   int RAIL_REF_NEG_WE_OFFSET = 14;
        constexpr   int RAIL_REF_NEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_NEG = 0x3fff;
        constexpr   int RAIL_REF_NEG_OFFSET = 0;
        constexpr   int RAIL_REF_NEG_RESET = 0x316d;
        constexpr   double RAIL_REF_NEG_LSB = -3.976652e-3;
        // Definitions for RAIL_rev0::RAIL_COR
        constexpr  XDB::REG_ADDR_TYPE RAIL_COR = 0x308;
        constexpr   int  RAIL_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  RAIL_COR_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE RAIL_COR_OVF_UNF = 0x80000000;
        constexpr   int RAIL_COR_OVF_UNF_OFFSET = 31;
        constexpr   int RAIL_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_COR_POS = 0x3fff0000;
        constexpr   int RAIL_COR_POS_OFFSET = 16;
        constexpr   int RAIL_COR_POS_RESET = 0x1935;
        constexpr   double RAIL_COR_POS_LSB = 4.071605e-3;
        constexpr   XDB::REG_MASK_TYPE RAIL_COR_NEG = 0x3fff;
        constexpr   int RAIL_COR_NEG_OFFSET = 0;
        constexpr   int RAIL_COR_NEG_RESET = 0x0;
        constexpr   double RAIL_COR_NEG_LSB = -3.976652e-3;
        // Definitions for RAIL_rev0::RAIL_POS_COEFF
        constexpr  XDB::REG_ADDR_TYPE RAIL_POS_COEFF = 0x30c;
        XDB__REG_STRING_TYPE  RAIL_POS_COEFF_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE RAIL_POS_COEFF_GAIN_WE = 0x80000000;
        constexpr   int RAIL_POS_COEFF_GAIN_WE_OFFSET = 31;
        constexpr   int RAIL_POS_COEFF_GAIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_POS_COEFF_GAIN = 0x7fff8000;
        constexpr   int RAIL_POS_COEFF_GAIN_OFFSET = 15;
        constexpr   int RAIL_POS_COEFF_GAIN_RESET = 0xc000;
        constexpr   XDB::REG_MASK_TYPE RAIL_POS_COEFF_OFFSET_WE = 0x4000;
        constexpr   int RAIL_POS_COEFF_OFFSET_WE_OFFSET = 14;
        constexpr   int RAIL_POS_COEFF_OFFSET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_POS_COEFF_OFFSET = 0x3fff;
        constexpr   int RAIL_POS_COEFF_OFFSET_OFFSET = 0;
        constexpr   int RAIL_POS_COEFF_OFFSET_RESET = 0x303b;
        // Definitions for RAIL_rev0::RAIL_NEG_COEFF
        constexpr  XDB::REG_ADDR_TYPE RAIL_NEG_COEFF = 0x310;
        XDB__REG_STRING_TYPE  RAIL_NEG_COEFF_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE RAIL_NEG_COEFF_GAIN_WE = 0x80000000;
        constexpr   int RAIL_NEG_COEFF_GAIN_WE_OFFSET = 31;
        constexpr   int RAIL_NEG_COEFF_GAIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_NEG_COEFF_GAIN = 0x7fff8000;
        constexpr   int RAIL_NEG_COEFF_GAIN_OFFSET = 15;
        constexpr   int RAIL_NEG_COEFF_GAIN_RESET = 0xc000;
        constexpr   XDB::REG_MASK_TYPE RAIL_NEG_COEFF_OFFSET_WE = 0x4000;
        constexpr   int RAIL_NEG_COEFF_OFFSET_WE_OFFSET = 14;
        constexpr   int RAIL_NEG_COEFF_OFFSET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_NEG_COEFF_OFFSET = 0x3fff;
        constexpr   int RAIL_NEG_COEFF_OFFSET_OFFSET = 0;
        constexpr   int RAIL_NEG_COEFF_OFFSET_RESET = 0x316d;
        // Definitions for RAIL_rev0::RAIL_TIMERS
        constexpr  XDB::REG_ADDR_TYPE RAIL_TIMERS = 0x314;
        constexpr   XDB::REG_MASK_TYPE RAIL_TIMERS_RAMP_WE = 0x200000;
        constexpr   int RAIL_TIMERS_RAMP_WE_OFFSET = 21;
        constexpr   int RAIL_TIMERS_RAMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_TIMERS_RAMP = 0x1ffc00;
        constexpr   int RAIL_TIMERS_RAMP_OFFSET = 10;
        constexpr   int RAIL_TIMERS_RAMP_RESET = 0x1ff;
        constexpr   XDB::REG_MASK_TYPE RAIL_TIMERS_HOLDOFF_WE = 0x200;
        constexpr   int RAIL_TIMERS_HOLDOFF_WE_OFFSET = 9;
        constexpr   int RAIL_TIMERS_HOLDOFF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_TIMERS_HOLDOFF = 0x1ff;
        constexpr   int RAIL_TIMERS_HOLDOFF_OFFSET = 0;
        constexpr   int RAIL_TIMERS_HOLDOFF_RESET = 0x0;
        // Definitions for RAIL_rev0::CH_MAX
        constexpr  XDB::REG_ADDR_TYPE CH_MAX = 0x318;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_FIXED_RAIL_WE = 0x80000000;
        constexpr   int CH_MAX_FIXED_RAIL_WE_OFFSET = 31;
        constexpr   int CH_MAX_FIXED_RAIL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_FIXED_RAIL = 0x40000000;
        constexpr   int CH_MAX_FIXED_RAIL_OFFSET = 30;
        constexpr   int CH_MAX_FIXED_RAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_EN100_AMP = 0xfff0000;
        constexpr   int CH_MAX_EN100_AMP_OFFSET = 16;
        constexpr   int CH_MAX_EN100_AMP_RESET = 0x57f;
        constexpr   double CH_MAX_EN100_AMP_LSB = 16.230051e-6;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_POWER_WE = 0x1000;
        constexpr   int CH_MAX_POWER_WE_OFFSET = 12;
        constexpr   int CH_MAX_POWER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_POWER = 0xfff;
        constexpr   int CH_MAX_POWER_OFFSET = 0;
        constexpr   int CH_MAX_POWER_RESET = 0x650;
        constexpr   double CH_MAX_POWER_LSB = 2.1654e-3;
        // Definitions for RAIL_rev0::RAIL_IQ
        constexpr  XDB::REG_ADDR_TYPE RAIL_IQ = 0x31c;
        constexpr   XDB::REG_MASK_TYPE RAIL_IQ_IQ2_WE = 0x4000000;
        constexpr   int RAIL_IQ_IQ2_WE_OFFSET = 26;
        constexpr   int RAIL_IQ_IQ2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_IQ_IQ2 = 0x3ff0000;
        constexpr   int RAIL_IQ_IQ2_OFFSET = 16;
        constexpr   int RAIL_IQ_IQ2_RESET = 0xfb;
        constexpr   double RAIL_IQ_IQ2_LSB = 16.230051e-6;
        constexpr   XDB::REG_MASK_TYPE RAIL_IQ_IQ1_WE = 0x400;
        constexpr   int RAIL_IQ_IQ1_WE_OFFSET = 10;
        constexpr   int RAIL_IQ_IQ1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_IQ_IQ1 = 0x3ff;
        constexpr   int RAIL_IQ_IQ1_OFFSET = 0;
        constexpr   int RAIL_IQ_IQ1_RESET = 0x3f;
        constexpr   double RAIL_IQ_IQ1_LSB = 16.230051e-6;
        // Definitions for RAIL_rev0::RAIL_VBOOST
        constexpr  XDB::REG_ADDR_TYPE RAIL_VBOOST = 0x320;
        constexpr   XDB::REG_MASK_TYPE RAIL_VBOOST_VAL = 0x3fff;
        constexpr   int RAIL_VBOOST_VAL_OFFSET = 0;
        constexpr   int RAIL_VBOOST_VAL_RESET = 0x1709;
        // Definitions for RAIL_rev0::RAIL_OVF_LIM
        constexpr  XDB::REG_ADDR_TYPE RAIL_OVF_LIM = 0x324;
        constexpr   XDB::REG_MASK_TYPE RAIL_OVF_LIM_POS = 0x3fff0000;
        constexpr   int RAIL_OVF_LIM_POS_OFFSET = 16;
        constexpr   int RAIL_OVF_LIM_POS_RESET = 0x2e1;
        constexpr   XDB::REG_MASK_TYPE RAIL_OVF_LIM_NEG = 0x3fff;
        constexpr   int RAIL_OVF_LIM_NEG_OFFSET = 0;
        constexpr   int RAIL_OVF_LIM_NEG_RESET = 0x2e7;
        // Definitions for RAIL_rev0::RAIL_DCSYNC_POS
        constexpr  XDB::REG_ADDR_TYPE RAIL_DCSYNC_POS = 0x328;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_POS_HI_WE = 0x4000000;
        constexpr   int RAIL_DCSYNC_POS_HI_WE_OFFSET = 26;
        constexpr   int RAIL_DCSYNC_POS_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_POS_HI = 0x3ff0000;
        constexpr   int RAIL_DCSYNC_POS_HI_OFFSET = 16;
        constexpr   int RAIL_DCSYNC_POS_HI_RESET = 0x14c;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_POS_LO_WE = 0x400;
        constexpr   int RAIL_DCSYNC_POS_LO_WE_OFFSET = 10;
        constexpr   int RAIL_DCSYNC_POS_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_POS_LO = 0x3ff;
        constexpr   int RAIL_DCSYNC_POS_LO_OFFSET = 0;
        constexpr   int RAIL_DCSYNC_POS_LO_RESET = 0x1c6;
        // Definitions for RAIL_rev0::RAIL_DCSYNC_NEG
        constexpr  XDB::REG_ADDR_TYPE RAIL_DCSYNC_NEG = 0x32c;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_NEG_HI_WE = 0x4000000;
        constexpr   int RAIL_DCSYNC_NEG_HI_WE_OFFSET = 26;
        constexpr   int RAIL_DCSYNC_NEG_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_NEG_HI = 0x3ff0000;
        constexpr   int RAIL_DCSYNC_NEG_HI_OFFSET = 16;
        constexpr   int RAIL_DCSYNC_NEG_HI_RESET = 0x14c;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_NEG_LO_WE = 0x400;
        constexpr   int RAIL_DCSYNC_NEG_LO_WE_OFFSET = 10;
        constexpr   int RAIL_DCSYNC_NEG_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_NEG_LO = 0x3ff;
        constexpr   int RAIL_DCSYNC_NEG_LO_OFFSET = 0;
        constexpr   int RAIL_DCSYNC_NEG_LO_RESET = 0x20e;
        // Definitions for RAIL_rev0::RAIL_DCSYNC_CMP
        constexpr  XDB::REG_ADDR_TYPE RAIL_DCSYNC_CMP = 0x330;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_CMP_POS_WE = 0x40000000;
        constexpr   int RAIL_DCSYNC_CMP_POS_WE_OFFSET = 30;
        constexpr   int RAIL_DCSYNC_CMP_POS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_CMP_POS = 0x3fff0000;
        constexpr   int RAIL_DCSYNC_CMP_POS_OFFSET = 16;
        constexpr   int RAIL_DCSYNC_CMP_POS_RESET = 0x2b6f;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_CMP_NEG_WE = 0x4000;
        constexpr   int RAIL_DCSYNC_CMP_NEG_WE_OFFSET = 14;
        constexpr   int RAIL_DCSYNC_CMP_NEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_CMP_NEG = 0x3fff;
        constexpr   int RAIL_DCSYNC_CMP_NEG_OFFSET = 0;
        constexpr   int RAIL_DCSYNC_CMP_NEG_RESET = 0x2c84;
        // Definitions for RAIL_rev0::RAIL_DCSYNC_RAMP
        constexpr  XDB::REG_ADDR_TYPE RAIL_DCSYNC_RAMP = 0x334;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_RAMP_STEP_WE = 0x100;
        constexpr   int RAIL_DCSYNC_RAMP_STEP_WE_OFFSET = 8;
        constexpr   int RAIL_DCSYNC_RAMP_STEP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_RAMP_STEP = 0xf0;
        constexpr   int RAIL_DCSYNC_RAMP_STEP_OFFSET = 4;
        constexpr   int RAIL_DCSYNC_RAMP_STEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_RAMP_SKIP_WE = 0x8;
        constexpr   int RAIL_DCSYNC_RAMP_SKIP_WE_OFFSET = 3;
        constexpr   int RAIL_DCSYNC_RAMP_SKIP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_RAMP_SKIP = 0x7;
        constexpr   int RAIL_DCSYNC_RAMP_SKIP_OFFSET = 0;
        constexpr   int RAIL_DCSYNC_RAMP_SKIP_RESET = 0x0;
        // Definitions for RAIL_rev0::DBG_QUIESCENT
        constexpr  XDB::REG_ADDR_TYPE DBG_QUIESCENT = 0x3f4;
        constexpr   int  DBG_QUIESCENT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_QUIESCENT_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_QUIESCENT_CH_ALLOW_PWR = 0xfff000;
        constexpr   int DBG_QUIESCENT_CH_ALLOW_PWR_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DBG_QUIESCENT_POWER_CHK = 0xfff;
        constexpr   int DBG_QUIESCENT_POWER_CHK_OFFSET = 0;
        // Definitions for RAIL_rev0::DBG_RAIL_DAC
        constexpr  XDB::REG_ADDR_TYPE DBG_RAIL_DAC = 0x3f8;
        constexpr   int  DBG_RAIL_DAC_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_RAIL_DAC_RESOURCES = "0,8..15";
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_CMD = 0xf00000;
        constexpr   int DBG_RAIL_DAC_CMD_OFFSET = 20;
        constexpr   int DBG_RAIL_DAC_CMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_ADDR = 0xf0000;
        constexpr   int DBG_RAIL_DAC_ADDR_OFFSET = 16;
        constexpr   int DBG_RAIL_DAC_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_DATA = 0xffff;
        constexpr   int DBG_RAIL_DAC_DATA_OFFSET = 0;
        constexpr   int DBG_RAIL_DAC_DATA_RESET = 0x0;
        // Definitions for RAIL_rev0::DBG_RAIL_DAC_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_RAIL_DAC_PREV = 0x3fc;
        constexpr   int  DBG_RAIL_DAC_PREV_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_RAIL_DAC_PREV_RESOURCES = "0,8..15";
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_PREV_CMD = 0xf00000;
        constexpr   int DBG_RAIL_DAC_PREV_CMD_OFFSET = 20;
        constexpr   int DBG_RAIL_DAC_PREV_CMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_PREV_ADDR = 0xf0000;
        constexpr   int DBG_RAIL_DAC_PREV_ADDR_OFFSET = 16;
        constexpr   int DBG_RAIL_DAC_PREV_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_PREV_DATA = 0xffff;
        constexpr   int DBG_RAIL_DAC_PREV_DATA_OFFSET = 0;
        constexpr   int DBG_RAIL_DAC_PREV_DATA_RESET = 0x0;
      // End Module RAIL
      // Begin Module CONNECT
        // Definitions for CONNECT_rev0::CONNECT_CSR
        constexpr  XDB::REG_ADDR_TYPE CONNECT_CSR = 0x400;
        XDB__REG_STRING_TYPE  CONNECT_CSR_FWRITE = "POWER_SAVE";
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_CON_BSY = 0x80000000;
        constexpr   int CONNECT_CSR_CON_BSY_OFFSET = 31;
        constexpr   int CONNECT_CSR_CON_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_CON_FSM = 0x7c000000;
        constexpr   int CONNECT_CSR_CON_FSM_OFFSET = 26;
        constexpr   int CONNECT_CSR_CON_FSM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_PS_DLY_WE = 0x400;
        constexpr   int CONNECT_CSR_PS_DLY_WE_OFFSET = 10;
        constexpr   int CONNECT_CSR_PS_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_PS_DLY = 0x3f0;
        constexpr   int CONNECT_CSR_PS_DLY_OFFSET = 4;
        constexpr   int CONNECT_CSR_PS_DLY_RESET = 0x20;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_POWER_SAVE_WE = 0x8;
        constexpr   int CONNECT_CSR_POWER_SAVE_WE_OFFSET = 3;
        constexpr   int CONNECT_CSR_POWER_SAVE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_POWER_SAVE = 0x7;
        constexpr   int CONNECT_CSR_POWER_SAVE_OFFSET = 0;
        constexpr   int CONNECT_CSR_POWER_SAVE_RESET = 0x0;
        // Definitions for CONNECT_rev0::DUT_CONNECT
        constexpr  XDB::REG_ADDR_TYPE DUT_CONNECT = 0x404;
        XDB__REG_STRING_TYPE  DUT_CONNECT_EXCLUDE = "'CON_H CON_L GATE GATE_MODE UPD_INV KELVIN_TEST_EN'";
        XDB__REG_STRING_TYPE  DUT_CONNECT_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_UPD_INV = 0x80000000;
        constexpr   int DUT_CONNECT_UPD_INV_OFFSET = 31;
        constexpr   int DUT_CONNECT_UPD_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_KELVIN_TEST_EN_WE = 0x4000;
        constexpr   int DUT_CONNECT_KELVIN_TEST_EN_WE_OFFSET = 14;
        constexpr   int DUT_CONNECT_KELVIN_TEST_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_KELVIN_TEST_EN = 0x3800;
        constexpr   int DUT_CONNECT_KELVIN_TEST_EN_OFFSET = 11;
        constexpr   int DUT_CONNECT_KELVIN_TEST_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_MODE_WE = 0x400;
        constexpr   int DUT_CONNECT_MODE_WE_OFFSET = 10;
        constexpr   int DUT_CONNECT_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_MODE = 0x200;
        constexpr   int DUT_CONNECT_MODE_OFFSET = 9;
        constexpr   int DUT_CONNECT_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_GATE_MODE_WE = 0x100;
        constexpr   int DUT_CONNECT_GATE_MODE_WE_OFFSET = 8;
        constexpr   int DUT_CONNECT_GATE_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_GATE_MODE = 0x80;
        constexpr   int DUT_CONNECT_GATE_MODE_OFFSET = 7;
        constexpr   int DUT_CONNECT_GATE_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_GATE_WE = 0x40;
        constexpr   int DUT_CONNECT_GATE_WE_OFFSET = 6;
        constexpr   int DUT_CONNECT_GATE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_GATE = 0x20;
        constexpr   int DUT_CONNECT_GATE_OFFSET = 5;
        constexpr   int DUT_CONNECT_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_CON_H_WE = 0x10;
        constexpr   int DUT_CONNECT_CON_H_WE_OFFSET = 4;
        constexpr   int DUT_CONNECT_CON_H_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_CON_H = 0xc;
        constexpr   int DUT_CONNECT_CON_H_OFFSET = 2;
        constexpr   int DUT_CONNECT_CON_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_CON_L_WE = 0x2;
        constexpr   int DUT_CONNECT_CON_L_WE_OFFSET = 1;
        constexpr   int DUT_CONNECT_CON_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_CON_L = 0x1;
        constexpr   int DUT_CONNECT_CON_L_OFFSET = 0;
        constexpr   int DUT_CONNECT_CON_L_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_CON_TIME
        constexpr  XDB::REG_ADDR_TYPE DBG_CON_TIME = 0x4ec;
        constexpr   int  DBG_CON_TIME_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CON_H_WE = 0x40000000;
        constexpr   int DBG_CON_TIME_CON_H_WE_OFFSET = 30;
        constexpr   int DBG_CON_TIME_CON_H_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CON_H = 0x30000000;
        constexpr   int DBG_CON_TIME_CON_H_OFFSET = 28;
        constexpr   int DBG_CON_TIME_CON_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CON_L_WE = 0x8000000;
        constexpr   int DBG_CON_TIME_CON_L_WE_OFFSET = 27;
        constexpr   int DBG_CON_TIME_CON_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CON_L = 0x4000000;
        constexpr   int DBG_CON_TIME_CON_L_OFFSET = 26;
        constexpr   int DBG_CON_TIME_CON_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CNT = 0xfffff;
        constexpr   int DBG_CON_TIME_CNT_OFFSET = 0;
        constexpr   int DBG_CON_TIME_CNT_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_GATE0
        constexpr  XDB::REG_ADDR_TYPE DBG_GATE0 = 0x4f0;
        constexpr   int  DBG_GATE0_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_ACTIVE = 0x80000000;
        constexpr   int DBG_GATE0_ACTIVE_OFFSET = 31;
        constexpr   int DBG_GATE0_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CON_H_WE = 0x40000000;
        constexpr   int DBG_GATE0_CON_H_WE_OFFSET = 30;
        constexpr   int DBG_GATE0_CON_H_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CON_H = 0x30000000;
        constexpr   int DBG_GATE0_CON_H_OFFSET = 28;
        constexpr   int DBG_GATE0_CON_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CON_L_WE = 0x8000000;
        constexpr   int DBG_GATE0_CON_L_WE_OFFSET = 27;
        constexpr   int DBG_GATE0_CON_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CON_L = 0x4000000;
        constexpr   int DBG_GATE0_CON_L_OFFSET = 26;
        constexpr   int DBG_GATE0_CON_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CNT = 0x7ffff;
        constexpr   int DBG_GATE0_CNT_OFFSET = 0;
        constexpr   int DBG_GATE0_CNT_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_GATE1
        constexpr  XDB::REG_ADDR_TYPE DBG_GATE1 = 0x4f4;
        constexpr   int  DBG_GATE1_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_ACTIVE = 0x80000000;
        constexpr   int DBG_GATE1_ACTIVE_OFFSET = 31;
        constexpr   int DBG_GATE1_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CON_H_WE = 0x40000000;
        constexpr   int DBG_GATE1_CON_H_WE_OFFSET = 30;
        constexpr   int DBG_GATE1_CON_H_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CON_H = 0x30000000;
        constexpr   int DBG_GATE1_CON_H_OFFSET = 28;
        constexpr   int DBG_GATE1_CON_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CON_L_WE = 0x8000000;
        constexpr   int DBG_GATE1_CON_L_WE_OFFSET = 27;
        constexpr   int DBG_GATE1_CON_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CON_L = 0x4000000;
        constexpr   int DBG_GATE1_CON_L_OFFSET = 26;
        constexpr   int DBG_GATE1_CON_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CNT = 0x7ffff;
        constexpr   int DBG_GATE1_CNT_OFFSET = 0;
        constexpr   int DBG_GATE1_CNT_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_RSRC
        constexpr  XDB::REG_ADDR_TYPE DBG_RSRC = 0x4f8;
        constexpr   int  DBG_RSRC_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_RSRC_RSRC = 0xffffffff;
        constexpr   int DBG_RSRC_RSRC_OFFSET = 0;
        constexpr   int DBG_RSRC_RSRC_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_CON
        constexpr  XDB::REG_ADDR_TYPE DBG_CON = 0x4fc;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_OC = 0xffff0000;
        constexpr   int DBG_CON_OC_OFFSET = 16;
        constexpr   int DBG_CON_OC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_CNT = 0xffff;
        constexpr   int DBG_CON_CNT_OFFSET = 0;
        constexpr   int DBG_CON_CNT_RESET = 0x0;
      // End Module CONNECT
      // Begin Module CNV_CTL
        // Definitions for CNV_CTL_rev0::CONVERTER_STAT
        constexpr  XDB::REG_ADDR_TYPE CONVERTER_STAT = 0x500;
        constexpr   XDB::REG_MASK_TYPE CONVERTER_STAT_CDAC_BSY = 0x1e0;
        constexpr   int CONVERTER_STAT_CDAC_BSY_OFFSET = 5;
        constexpr   int CONVERTER_STAT_CDAC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONVERTER_STAT_FDAC_BSY = 0x1e;
        constexpr   int CONVERTER_STAT_FDAC_BSY_OFFSET = 1;
        constexpr   int CONVERTER_STAT_FDAC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONVERTER_STAT_MVD_ADC_BSY = 0x1;
        constexpr   int CONVERTER_STAT_MVD_ADC_BSY_OFFSET = 0;
        constexpr   int CONVERTER_STAT_MVD_ADC_BSY_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::VI_ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE VI_ADC_CSR = 0x504;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_CSR_CNV_DLY_WE = 0x800;
        constexpr   int VI_ADC_CSR_CNV_DLY_WE_OFFSET = 11;
        constexpr   int VI_ADC_CSR_CNV_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_CSR_CNV_DLY = 0x7f8;
        constexpr   int VI_ADC_CSR_CNV_DLY_OFFSET = 3;
        constexpr   int VI_ADC_CSR_CNV_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_CSR_EN_CH_ADC_CVT_WE = 0x4;
        constexpr   int VI_ADC_CSR_EN_CH_ADC_CVT_WE_OFFSET = 2;
        constexpr   int VI_ADC_CSR_EN_CH_ADC_CVT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_CSR_EN_CH_ADC_CVT = 0x3;
        constexpr   int VI_ADC_CSR_EN_CH_ADC_CVT_OFFSET = 0;
        constexpr   int VI_ADC_CSR_EN_CH_ADC_CVT_RESET = 0x3;
        // Definitions for CNV_CTL_rev0::MVD_ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE MVD_ADC_CSR = 0x508;
        constexpr   XDB::REG_MASK_TYPE MVD_ADC_CSR_MVD_ADC_ACT_WE = 0x8000;
        constexpr   int MVD_ADC_CSR_MVD_ADC_ACT_WE_OFFSET = 15;
        constexpr   int MVD_ADC_CSR_MVD_ADC_ACT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MVD_ADC_CSR_MVD2_ADC_ACT = 0x7f80;
        constexpr   int MVD_ADC_CSR_MVD2_ADC_ACT_OFFSET = 7;
        constexpr   int MVD_ADC_CSR_MVD2_ADC_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MVD_ADC_CSR_MVD1_ADC_ACT = 0x7f;
        constexpr   int MVD_ADC_CSR_MVD1_ADC_ACT_OFFSET = 0;
        constexpr   int MVD_ADC_CSR_MVD1_ADC_ACT_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::VI_ADC_DATA
        constexpr  XDB::REG_ADDR_TYPE VI_ADC_DATA = 0x50c;
        constexpr   int  VI_ADC_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  VI_ADC_DATA_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE VI_ADC_DATA_VDATA = 0xffff0000;
        constexpr   int VI_ADC_DATA_VDATA_OFFSET = 16;
        constexpr   int VI_ADC_DATA_VDATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_DATA_IDATA = 0xffff;
        constexpr   int VI_ADC_DATA_IDATA_OFFSET = 0;
        constexpr   int VI_ADC_DATA_IDATA_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::MVD_SAMPLE_INT
        constexpr  XDB::REG_ADDR_TYPE MVD_SAMPLE_INT = 0x510;
        constexpr   XDB::REG_MASK_TYPE MVD_SAMPLE_INT_VAL_WE = 0x20000;
        constexpr   int MVD_SAMPLE_INT_VAL_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE MVD_SAMPLE_INT_VAL = 0x1ffff;
        constexpr   int MVD_SAMPLE_INT_VAL_OFFSET = 0;
        constexpr   int MVD_SAMPLE_INT_VAL_RESET = 0x1f4;
        // Definitions for CNV_CTL_rev0::DAC_CSR
        constexpr  XDB::REG_ADDR_TYPE DAC_CSR = 0x51c;
        constexpr   XDB::REG_MASK_TYPE DAC_CSR_SLOW_SPI_WE = 0x400;
        constexpr   int DAC_CSR_SLOW_SPI_WE_OFFSET = 10;
        constexpr   int DAC_CSR_SLOW_SPI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DAC_CSR_SLOW_SPI = 0x200;
        constexpr   int DAC_CSR_SLOW_SPI_OFFSET = 9;
        constexpr   int DAC_CSR_SLOW_SPI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DAC_CSR_LDAC_DLY_WE = 0x100;
        constexpr   int DAC_CSR_LDAC_DLY_WE_OFFSET = 8;
        constexpr   int DAC_CSR_LDAC_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DAC_CSR_LDAC_DLY = 0xff;
        constexpr   int DAC_CSR_LDAC_DLY_OFFSET = 0;
        constexpr   int DAC_CSR_LDAC_DLY_RESET = 0xb4;
        // Definitions for CNV_CTL_rev0::FORCE_DAC_CSR
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_CSR = 0x520;
        constexpr   int  FORCE_DAC_CSR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FORCE_DAC_CSR_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_UPDATE_PEND = 0xf0000;
        constexpr   int FORCE_DAC_CSR_UPDATE_PEND_OFFSET = 16;
        constexpr   int FORCE_DAC_CSR_UPDATE_PEND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_SSPAN3 = 0x7000;
        constexpr   int FORCE_DAC_CSR_SSPAN3_OFFSET = 12;
        constexpr   int FORCE_DAC_CSR_SSPAN3_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_SSPAN2 = 0x700;
        constexpr   int FORCE_DAC_CSR_SSPAN2_OFFSET = 8;
        constexpr   int FORCE_DAC_CSR_SSPAN2_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_SSPAN1 = 0x70;
        constexpr   int FORCE_DAC_CSR_SSPAN1_OFFSET = 4;
        constexpr   int FORCE_DAC_CSR_SSPAN1_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_SSPAN0 = 0x7;
        constexpr   int FORCE_DAC_CSR_SSPAN0_OFFSET = 0;
        constexpr   int FORCE_DAC_CSR_SSPAN0_RESET = 0x4;
        // Definitions for CNV_CTL_rev0::DBG_CDAC_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_CDAC_PREV = 0x5e8;
        constexpr   int  DBG_CDAC_PREV_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_CDAC_PREV_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_PREV_READ_WRITE = 0x800000;
        constexpr   int DBG_CDAC_PREV_READ_WRITE_OFFSET = 23;
        constexpr   int DBG_CDAC_PREV_READ_WRITE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_PREV_ADDRESS = 0xf0000;
        constexpr   int DBG_CDAC_PREV_ADDRESS_OFFSET = 16;
        constexpr   int DBG_CDAC_PREV_ADDRESS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_PREV_DATA = 0xffff;
        constexpr   int DBG_CDAC_PREV_DATA_OFFSET = 0;
        constexpr   int DBG_CDAC_PREV_DATA_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::DBG_MVD_SSPAN
        constexpr  XDB::REG_ADDR_TYPE DBG_MVD_SSPAN = 0x5ec;
        XDB__REG_STRING_TYPE  DBG_MVD_SSPAN_RESOURCES = "0,16..31";
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH8 = 0x70000000;
        constexpr   int DBG_MVD_SSPAN_SSCH8_OFFSET = 28;
        constexpr   int DBG_MVD_SSPAN_SSCH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH7 = 0x7000000;
        constexpr   int DBG_MVD_SSPAN_SSCH7_OFFSET = 24;
        constexpr   int DBG_MVD_SSPAN_SSCH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH6 = 0x700000;
        constexpr   int DBG_MVD_SSPAN_SSCH6_OFFSET = 20;
        constexpr   int DBG_MVD_SSPAN_SSCH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH5 = 0x70000;
        constexpr   int DBG_MVD_SSPAN_SSCH5_OFFSET = 16;
        constexpr   int DBG_MVD_SSPAN_SSCH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH4 = 0x7000;
        constexpr   int DBG_MVD_SSPAN_SSCH4_OFFSET = 12;
        constexpr   int DBG_MVD_SSPAN_SSCH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH3 = 0x700;
        constexpr   int DBG_MVD_SSPAN_SSCH3_OFFSET = 8;
        constexpr   int DBG_MVD_SSPAN_SSCH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH2 = 0x70;
        constexpr   int DBG_MVD_SSPAN_SSCH2_OFFSET = 4;
        constexpr   int DBG_MVD_SSPAN_SSCH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH1 = 0x7;
        constexpr   int DBG_MVD_SSPAN_SSCH1_OFFSET = 0;
        constexpr   int DBG_MVD_SSPAN_SSCH1_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::DBG_ADC_IDLY
        constexpr  XDB::REG_ADDR_TYPE DBG_ADC_IDLY = 0x5f0;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY16 = 0xc0000000;
        constexpr   int DBG_ADC_IDLY_DLY16_OFFSET = 30;
        constexpr   int DBG_ADC_IDLY_DLY16_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY15 = 0x30000000;
        constexpr   int DBG_ADC_IDLY_DLY15_OFFSET = 28;
        constexpr   int DBG_ADC_IDLY_DLY15_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY14 = 0xc000000;
        constexpr   int DBG_ADC_IDLY_DLY14_OFFSET = 26;
        constexpr   int DBG_ADC_IDLY_DLY14_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY13 = 0x3000000;
        constexpr   int DBG_ADC_IDLY_DLY13_OFFSET = 24;
        constexpr   int DBG_ADC_IDLY_DLY13_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY12 = 0xc00000;
        constexpr   int DBG_ADC_IDLY_DLY12_OFFSET = 22;
        constexpr   int DBG_ADC_IDLY_DLY12_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY11 = 0x300000;
        constexpr   int DBG_ADC_IDLY_DLY11_OFFSET = 20;
        constexpr   int DBG_ADC_IDLY_DLY11_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY10 = 0xc0000;
        constexpr   int DBG_ADC_IDLY_DLY10_OFFSET = 18;
        constexpr   int DBG_ADC_IDLY_DLY10_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY9 = 0x30000;
        constexpr   int DBG_ADC_IDLY_DLY9_OFFSET = 16;
        constexpr   int DBG_ADC_IDLY_DLY9_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY8 = 0xc000;
        constexpr   int DBG_ADC_IDLY_DLY8_OFFSET = 14;
        constexpr   int DBG_ADC_IDLY_DLY8_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY7 = 0x3000;
        constexpr   int DBG_ADC_IDLY_DLY7_OFFSET = 12;
        constexpr   int DBG_ADC_IDLY_DLY7_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY6 = 0xc00;
        constexpr   int DBG_ADC_IDLY_DLY6_OFFSET = 10;
        constexpr   int DBG_ADC_IDLY_DLY6_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY5 = 0x300;
        constexpr   int DBG_ADC_IDLY_DLY5_OFFSET = 8;
        constexpr   int DBG_ADC_IDLY_DLY5_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY4 = 0xc0;
        constexpr   int DBG_ADC_IDLY_DLY4_OFFSET = 6;
        constexpr   int DBG_ADC_IDLY_DLY4_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY3 = 0x30;
        constexpr   int DBG_ADC_IDLY_DLY3_OFFSET = 4;
        constexpr   int DBG_ADC_IDLY_DLY3_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY2 = 0xc;
        constexpr   int DBG_ADC_IDLY_DLY2_OFFSET = 2;
        constexpr   int DBG_ADC_IDLY_DLY2_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY1 = 0x3;
        constexpr   int DBG_ADC_IDLY_DLY1_OFFSET = 0;
        constexpr   int DBG_ADC_IDLY_DLY1_RESET = 0x2;
        // Definitions for CNV_CTL_rev0::DBG_FDAC_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_FDAC_PREV = 0x5f4;
        constexpr   int  DBG_FDAC_PREV_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_FDAC_PREV_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_PREV_COMMAND = 0xf00000;
        constexpr   int DBG_FDAC_PREV_COMMAND_OFFSET = 20;
        constexpr   int DBG_FDAC_PREV_COMMAND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_PREV_ADDRESS = 0xf0000;
        constexpr   int DBG_FDAC_PREV_ADDRESS_OFFSET = 16;
        constexpr   int DBG_FDAC_PREV_ADDRESS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_PREV_DATA = 0xffff;
        constexpr   int DBG_FDAC_PREV_DATA_OFFSET = 0;
        constexpr   int DBG_FDAC_PREV_DATA_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::DBG_FDAC
        constexpr  XDB::REG_ADDR_TYPE DBG_FDAC = 0x5f8;
        XDB__REG_STRING_TYPE  DBG_FDAC_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_COMMAND = 0xf00000;
        constexpr   int DBG_FDAC_COMMAND_OFFSET = 20;
        constexpr   int DBG_FDAC_COMMAND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_ADDRESS = 0xf0000;
        constexpr   int DBG_FDAC_ADDRESS_OFFSET = 16;
        constexpr   int DBG_FDAC_ADDRESS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_DATA = 0xffff;
        constexpr   int DBG_FDAC_DATA_OFFSET = 0;
        constexpr   int DBG_FDAC_DATA_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::DBG_CDAC
        constexpr  XDB::REG_ADDR_TYPE DBG_CDAC = 0x5fc;
        XDB__REG_STRING_TYPE  DBG_CDAC_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_READ_WRITE = 0x800000;
        constexpr   int DBG_CDAC_READ_WRITE_OFFSET = 23;
        constexpr   int DBG_CDAC_READ_WRITE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_ADDRESS = 0xf0000;
        constexpr   int DBG_CDAC_ADDRESS_OFFSET = 16;
        constexpr   int DBG_CDAC_ADDRESS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_DATA = 0xffff;
        constexpr   int DBG_CDAC_DATA_OFFSET = 0;
        constexpr   int DBG_CDAC_DATA_RESET = 0x0;
      // End Module CNV_CTL
      // Begin Module TMU
        // Definitions for TMU_rev0::TM_FREQ_CSR
        constexpr  XDB::REG_ADDR_TYPE TM_FREQ_CSR = 0x600;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CSR_EN_WE = 0x10;
        constexpr   int TM_FREQ_CSR_EN_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CSR_EN = 0xc;
        constexpr   int TM_FREQ_CSR_EN_OFFSET = 2;
        constexpr   int TM_FREQ_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CSR_ARMD = 0x2;
        constexpr   int TM_FREQ_CSR_ARMD_OFFSET = 1;
        constexpr   int TM_FREQ_CSR_ARMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CSR_BSY = 0x1;
        constexpr   int TM_FREQ_CSR_BSY_OFFSET = 0;
        constexpr   int TM_FREQ_CSR_BSY_RESET = 0x0;
        // Definitions for TMU_rev0::TM_FREQ_GATE
        constexpr  XDB::REG_ADDR_TYPE TM_FREQ_GATE = 0x604;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_GATE_GATE = 0xffffff;
        constexpr   int TM_FREQ_GATE_GATE_OFFSET = 0;
        constexpr   int TM_FREQ_GATE_GATE_RESET = 0x0;
        constexpr   double TM_FREQ_GATE_GATE_LSB = 500.0e-9;
        // Definitions for TMU_rev0::TM_FREQ_CTR
        constexpr  XDB::REG_ADDR_TYPE TM_FREQ_CTR = 0x608;
        XDB__REG_STRING_TYPE  TM_FREQ_CTR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_EN_WE = 0x100000;
        constexpr   int TM_FREQ_CTR_EN_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_EN = 0x80000;
        constexpr   int TM_FREQ_CTR_EN_OFFSET = 19;
        constexpr   int TM_FREQ_CTR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_CMP_WE = 0x40000;
        constexpr   int TM_FREQ_CTR_CMP_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_CMP = 0x20000;
        constexpr   int TM_FREQ_CTR_CMP_OFFSET = 17;
        constexpr   int TM_FREQ_CTR_CMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_OVF = 0x10000;
        constexpr   int TM_FREQ_CTR_OVF_OFFSET = 16;
        constexpr   int TM_FREQ_CTR_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_CTR = 0xffff;
        constexpr   int TM_FREQ_CTR_CTR_OFFSET = 0;
        constexpr   int TM_FREQ_CTR_CTR_RESET = 0x0;
        // Definitions for TMU_rev0::TM_GATE_DLY
        constexpr  XDB::REG_ADDR_TYPE TM_GATE_DLY = 0x61c;
        XDB__REG_STRING_TYPE  TM_GATE_DLY_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_GATE_DLY_DLY = 0xff;
        constexpr   int TM_GATE_DLY_DLY_OFFSET = 0;
        constexpr   int TM_GATE_DLY_DLY_RESET = 0x0;
        constexpr   double TM_GATE_DLY_DLY_LSB = 500.0e-9;
        // Definitions for TMU_rev0::TM_TSU_CSR
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_CSR = 0x620;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_TRG_WE = 0x200;
        constexpr   int TM_TSU_CSR_TRG_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_TRG = 0x1c0;
        constexpr   int TM_TSU_CSR_TRG_OFFSET = 6;
        constexpr   int TM_TSU_CSR_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_EN_WE = 0x20;
        constexpr   int TM_TSU_CSR_EN_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_EN = 0x1c;
        constexpr   int TM_TSU_CSR_EN_OFFSET = 2;
        constexpr   int TM_TSU_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_WT = 0x2;
        constexpr   int TM_TSU_CSR_WT_OFFSET = 1;
        constexpr   int TM_TSU_CSR_WT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_BSY = 0x1;
        constexpr   int TM_TSU_CSR_BSY_OFFSET = 0;
        constexpr   int TM_TSU_CSR_BSY_RESET = 0x0;
        // Definitions for TMU_rev0::TM_TSU_STMP
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_STMP = 0x624;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_STMP_DAT = 0xffffff;
        constexpr   int TM_TSU_STMP_DAT_OFFSET = 0;
        constexpr   int TM_TSU_STMP_DAT_RESET = 0x0;
        constexpr   double TM_TSU_STMP_DAT_LSB = 500.0e-9;
        // Definitions for TMU_rev0::TM_TSU_MEM
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_MEM = 0x628;
        XDB__REG_STRING_TYPE  TM_TSU_MEM_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_CHR = 0x8000000;
        constexpr   int TM_TSU_MEM_CHR_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_CHF = 0x4000000;
        constexpr   int TM_TSU_MEM_CHF_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_CLR = 0x2000000;
        constexpr   int TM_TSU_MEM_CLR_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_CLF = 0x1000000;
        constexpr   int TM_TSU_MEM_CLF_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_DAT = 0xffffff;
        constexpr   int TM_TSU_MEM_DAT_OFFSET = 0;
        // Definitions for TMU_rev0::TM_TSU_MODE
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_MODE = 0x62c;
        XDB__REG_STRING_TYPE  TM_TSU_MODE_EXCLUDE = "'MAX'";
        XDB__REG_STRING_TYPE  TM_TSU_MODE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_C_WE = 0x80000000;
        constexpr   int TM_TSU_MODE_C_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_CHR = 0x40000000;
        constexpr   int TM_TSU_MODE_CHR_OFFSET = 30;
        constexpr   int TM_TSU_MODE_CHR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_CHF = 0x20000000;
        constexpr   int TM_TSU_MODE_CHF_OFFSET = 29;
        constexpr   int TM_TSU_MODE_CHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_CLR = 0x10000000;
        constexpr   int TM_TSU_MODE_CLR_OFFSET = 28;
        constexpr   int TM_TSU_MODE_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_CLF = 0x8000000;
        constexpr   int TM_TSU_MODE_CLF_OFFSET = 27;
        constexpr   int TM_TSU_MODE_CLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_REC_WE = 0x800000;
        constexpr   int TM_TSU_MODE_REC_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_REC = 0x780000;
        constexpr   int TM_TSU_MODE_REC_OFFSET = 19;
        constexpr   int TM_TSU_MODE_REC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_BUSY = 0x40000;
        constexpr   int TM_TSU_MODE_BUSY_OFFSET = 18;
        constexpr   int TM_TSU_MODE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_REQS_WE = 0x20000;
        constexpr   int TM_TSU_MODE_REQS_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_REQS = 0x1ff80;
        constexpr   int TM_TSU_MODE_REQS_OFFSET = 7;
        constexpr   int TM_TSU_MODE_REQS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_MAX = 0x40;
        constexpr   int TM_TSU_MODE_MAX_OFFSET = 6;
        constexpr   int TM_TSU_MODE_MAX_RESET = 0x0;
        // Definitions for TMU_rev0::TM_TSU_PTR
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_PTR = 0x630;
        constexpr   int  TM_TSU_PTR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  TM_TSU_PTR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_TSU_PTR_ADR = 0x1ff;
        constexpr   int TM_TSU_PTR_ADR_OFFSET = 0;
        constexpr   int TM_TSU_PTR_ADR_RESET = 0x0;
        // Definitions for TMU_rev0::TM_TRIG_CFG
        constexpr  XDB::REG_ADDR_TYPE TM_TRIG_CFG = 0x634;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_C_WE = 0x20000000;
        constexpr   int TM_TRIG_CFG_C_WE_OFFSET = 29;
        constexpr   int TM_TRIG_CFG_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CHR = 0x10000000;
        constexpr   int TM_TRIG_CFG_CHR_OFFSET = 28;
        constexpr   int TM_TRIG_CFG_CHR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CHF = 0x8000000;
        constexpr   int TM_TRIG_CFG_CHF_OFFSET = 27;
        constexpr   int TM_TRIG_CFG_CHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CLR = 0x4000000;
        constexpr   int TM_TRIG_CFG_CLR_OFFSET = 26;
        constexpr   int TM_TRIG_CFG_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CLF = 0x2000000;
        constexpr   int TM_TRIG_CFG_CLF_OFFSET = 25;
        constexpr   int TM_TRIG_CFG_CLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_TR_WE = 0x1000000;
        constexpr   int TM_TRIG_CFG_TR_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_TRE = 0x400000;
        constexpr   int TM_TRIG_CFG_TRE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_TR = 0x380000;
        constexpr   int TM_TRIG_CFG_TR_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CHAN_EN_WE = 0x40000;
        constexpr   int TM_TRIG_CFG_CHAN_EN_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CHAN_EN = 0xffff;
        constexpr   int TM_TRIG_CFG_CHAN_EN_OFFSET = 0;
        // Definitions for TMU_rev0::TM_CMP_STAT
        constexpr  XDB::REG_ADDR_TYPE TM_CMP_STAT = 0x638;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_16 = 0xc0000000;
        constexpr   int TM_CMP_STAT_CHI_CLO_16_OFFSET = 30;
        constexpr   int TM_CMP_STAT_CHI_CLO_16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_15 = 0x30000000;
        constexpr   int TM_CMP_STAT_CHI_CLO_15_OFFSET = 28;
        constexpr   int TM_CMP_STAT_CHI_CLO_15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_14 = 0xc000000;
        constexpr   int TM_CMP_STAT_CHI_CLO_14_OFFSET = 26;
        constexpr   int TM_CMP_STAT_CHI_CLO_14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_13 = 0x3000000;
        constexpr   int TM_CMP_STAT_CHI_CLO_13_OFFSET = 24;
        constexpr   int TM_CMP_STAT_CHI_CLO_13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_12 = 0xc00000;
        constexpr   int TM_CMP_STAT_CHI_CLO_12_OFFSET = 22;
        constexpr   int TM_CMP_STAT_CHI_CLO_12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_11 = 0x300000;
        constexpr   int TM_CMP_STAT_CHI_CLO_11_OFFSET = 20;
        constexpr   int TM_CMP_STAT_CHI_CLO_11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_10 = 0xc0000;
        constexpr   int TM_CMP_STAT_CHI_CLO_10_OFFSET = 18;
        constexpr   int TM_CMP_STAT_CHI_CLO_10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_9 = 0x30000;
        constexpr   int TM_CMP_STAT_CHI_CLO_9_OFFSET = 16;
        constexpr   int TM_CMP_STAT_CHI_CLO_9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_8 = 0xc000;
        constexpr   int TM_CMP_STAT_CHI_CLO_8_OFFSET = 14;
        constexpr   int TM_CMP_STAT_CHI_CLO_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_7 = 0x3000;
        constexpr   int TM_CMP_STAT_CHI_CLO_7_OFFSET = 12;
        constexpr   int TM_CMP_STAT_CHI_CLO_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_6 = 0xc00;
        constexpr   int TM_CMP_STAT_CHI_CLO_6_OFFSET = 10;
        constexpr   int TM_CMP_STAT_CHI_CLO_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_5 = 0x300;
        constexpr   int TM_CMP_STAT_CHI_CLO_5_OFFSET = 8;
        constexpr   int TM_CMP_STAT_CHI_CLO_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_4 = 0xc0;
        constexpr   int TM_CMP_STAT_CHI_CLO_4_OFFSET = 6;
        constexpr   int TM_CMP_STAT_CHI_CLO_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_3 = 0x30;
        constexpr   int TM_CMP_STAT_CHI_CLO_3_OFFSET = 4;
        constexpr   int TM_CMP_STAT_CHI_CLO_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_2 = 0xc;
        constexpr   int TM_CMP_STAT_CHI_CLO_2_OFFSET = 2;
        constexpr   int TM_CMP_STAT_CHI_CLO_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_1 = 0x3;
        constexpr   int TM_CMP_STAT_CHI_CLO_1_OFFSET = 0;
        constexpr   int TM_CMP_STAT_CHI_CLO_1_RESET = 0x0;
      // End Module TMU
      // Begin Module CAL
        // Definitions for CAL_rev0::IORLY_SE
        constexpr  XDB::REG_ADDR_TYPE IORLY_SE = 0x800;
        constexpr   int  IORLY_SE_RTLGEN = 0;
        XDB__REG_STRING_TYPE  IORLY_SE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_BUSY = 0x80000000;
        constexpr   int IORLY_SE_BUSY_OFFSET = 31;
        constexpr   int IORLY_SE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_TEST_SDO = 0x40000000;
        constexpr   int IORLY_SE_TEST_SDO_OFFSET = 30;
        constexpr   int IORLY_SE_TEST_SDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HS_CLS_L_WE = 0x200000;
        constexpr   int IORLY_SE_HS_CLS_L_WE_OFFSET = 21;
        constexpr   int IORLY_SE_HS_CLS_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HS_CLS_L = 0x100000;
        constexpr   int IORLY_SE_HS_CLS_L_OFFSET = 20;
        constexpr   int IORLY_SE_HS_CLS_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HF_CAL_WE = 0x80000;
        constexpr   int IORLY_SE_HF_CAL_WE_OFFSET = 19;
        constexpr   int IORLY_SE_HF_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HF_CAL = 0x40000;
        constexpr   int IORLY_SE_HF_CAL_OFFSET = 18;
        constexpr   int IORLY_SE_HF_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HS_CAL_L_WE = 0x20000;
        constexpr   int IORLY_SE_HS_CAL_L_WE_OFFSET = 17;
        constexpr   int IORLY_SE_HS_CAL_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HS_CAL_L = 0x10000;
        constexpr   int IORLY_SE_HS_CAL_L_OFFSET = 16;
        constexpr   int IORLY_SE_HS_CAL_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_LS_CAL_L_WE = 0x8000;
        constexpr   int IORLY_SE_LS_CAL_L_WE_OFFSET = 15;
        constexpr   int IORLY_SE_LS_CAL_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_LS_CAL_L = 0x4000;
        constexpr   int IORLY_SE_LS_CAL_L_OFFSET = 14;
        constexpr   int IORLY_SE_LS_CAL_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_ALT_WE = 0x2000;
        constexpr   int IORLY_SE_A_ALT_WE_OFFSET = 13;
        constexpr   int IORLY_SE_A_ALT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_ALT = 0x1000;
        constexpr   int IORLY_SE_A_ALT_OFFSET = 12;
        constexpr   int IORLY_SE_A_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_INST_HF_WE = 0x800;
        constexpr   int IORLY_SE_INST_HF_WE_OFFSET = 11;
        constexpr   int IORLY_SE_INST_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_INST_HF = 0x400;
        constexpr   int IORLY_SE_INST_HF_OFFSET = 10;
        constexpr   int IORLY_SE_INST_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_B_HF_WE = 0x200;
        constexpr   int IORLY_SE_B_HF_WE_OFFSET = 9;
        constexpr   int IORLY_SE_B_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_B_HF = 0x100;
        constexpr   int IORLY_SE_B_HF_OFFSET = 8;
        constexpr   int IORLY_SE_B_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_HF_WE = 0x80;
        constexpr   int IORLY_SE_A_HF_WE_OFFSET = 7;
        constexpr   int IORLY_SE_A_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_HF = 0x40;
        constexpr   int IORLY_SE_A_HF_OFFSET = 6;
        constexpr   int IORLY_SE_A_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_B_HS_L_WE = 0x20;
        constexpr   int IORLY_SE_B_HS_L_WE_OFFSET = 5;
        constexpr   int IORLY_SE_B_HS_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_B_HS_L = 0x10;
        constexpr   int IORLY_SE_B_HS_L_OFFSET = 4;
        constexpr   int IORLY_SE_B_HS_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_HS_L_WE = 0x8;
        constexpr   int IORLY_SE_A_HS_L_WE_OFFSET = 3;
        constexpr   int IORLY_SE_A_HS_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_HS_L = 0x4;
        constexpr   int IORLY_SE_A_HS_L_OFFSET = 2;
        constexpr   int IORLY_SE_A_HS_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_LS_L_WE = 0x2;
        constexpr   int IORLY_SE_A_LS_L_WE_OFFSET = 1;
        constexpr   int IORLY_SE_A_LS_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_LS_L = 0x1;
        constexpr   int IORLY_SE_A_LS_L_OFFSET = 0;
        constexpr   int IORLY_SE_A_LS_L_RESET = 0x1;
        // Definitions for CAL_rev0::SW_CAL
        constexpr  XDB::REG_ADDR_TYPE SW_CAL = 0x804;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_0_WE = 0x200;
        constexpr   int SW_CAL_HS_LS_MUX_0_WE_OFFSET = 9;
        constexpr   int SW_CAL_HS_LS_MUX_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_0 = 0x100;
        constexpr   int SW_CAL_HS_LS_MUX_0_OFFSET = 8;
        constexpr   int SW_CAL_HS_LS_MUX_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_1_WE = 0x80;
        constexpr   int SW_CAL_HS_LS_MUX_1_WE_OFFSET = 7;
        constexpr   int SW_CAL_HS_LS_MUX_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_1 = 0x40;
        constexpr   int SW_CAL_HS_LS_MUX_1_OFFSET = 6;
        constexpr   int SW_CAL_HS_LS_MUX_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_2_WE = 0x20;
        constexpr   int SW_CAL_HS_LS_MUX_2_WE_OFFSET = 5;
        constexpr   int SW_CAL_HS_LS_MUX_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_2 = 0x10;
        constexpr   int SW_CAL_HS_LS_MUX_2_OFFSET = 4;
        constexpr   int SW_CAL_HS_LS_MUX_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_CAL_L_WE = 0x8;
        constexpr   int SW_CAL_HS_LS_CAL_L_WE_OFFSET = 3;
        constexpr   int SW_CAL_HS_LS_CAL_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_CAL_L = 0x4;
        constexpr   int SW_CAL_HS_LS_CAL_L_OFFSET = 2;
        constexpr   int SW_CAL_HS_LS_CAL_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HF_LF_CAL_WE = 0x2;
        constexpr   int SW_CAL_HF_LF_CAL_WE_OFFSET = 1;
        constexpr   int SW_CAL_HF_LF_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HF_LF_CAL = 0x1;
        constexpr   int SW_CAL_HF_LF_CAL_OFFSET = 0;
        constexpr   int SW_CAL_HF_LF_CAL_RESET = 0x0;
        // Definitions for CAL_rev0::RLY_CAL
        constexpr  XDB::REG_ADDR_TYPE RLY_CAL = 0x808;
        constexpr   int  RLY_CAL_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_GANGING_WE = 0x80000000;
        constexpr   int RLY_CAL_HS_CAL_GANGING_WE_OFFSET = 31;
        constexpr   int RLY_CAL_HS_CAL_GANGING_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_GANGING = 0x40000000;
        constexpr   int RLY_CAL_HS_CAL_GANGING_OFFSET = 30;
        constexpr   int RLY_CAL_HS_CAL_GANGING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500MA_WE = 0x20000000;
        constexpr   int RLY_CAL_HS_CAL_500MA_WE_OFFSET = 29;
        constexpr   int RLY_CAL_HS_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500MA = 0x10000000;
        constexpr   int RLY_CAL_HS_CAL_500MA_OFFSET = 28;
        constexpr   int RLY_CAL_HS_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_50MA_WE = 0x8000000;
        constexpr   int RLY_CAL_HS_CAL_50MA_WE_OFFSET = 27;
        constexpr   int RLY_CAL_HS_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_50MA = 0x4000000;
        constexpr   int RLY_CAL_HS_CAL_50MA_OFFSET = 26;
        constexpr   int RLY_CAL_HS_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_5MA_WE = 0x2000000;
        constexpr   int RLY_CAL_HS_CAL_5MA_WE_OFFSET = 25;
        constexpr   int RLY_CAL_HS_CAL_5MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_5MA = 0x1000000;
        constexpr   int RLY_CAL_HS_CAL_5MA_OFFSET = 24;
        constexpr   int RLY_CAL_HS_CAL_5MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500UA_WE = 0x800000;
        constexpr   int RLY_CAL_HS_CAL_500UA_WE_OFFSET = 23;
        constexpr   int RLY_CAL_HS_CAL_500UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500UA = 0x400000;
        constexpr   int RLY_CAL_HS_CAL_500UA_OFFSET = 22;
        constexpr   int RLY_CAL_HS_CAL_500UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_50UA_WE = 0x200000;
        constexpr   int RLY_CAL_HS_CAL_50UA_WE_OFFSET = 21;
        constexpr   int RLY_CAL_HS_CAL_50UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_50UA = 0x100000;
        constexpr   int RLY_CAL_HS_CAL_50UA_OFFSET = 20;
        constexpr   int RLY_CAL_HS_CAL_50UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_5UA_WE = 0x80000;
        constexpr   int RLY_CAL_HS_CAL_5UA_WE_OFFSET = 19;
        constexpr   int RLY_CAL_HS_CAL_5UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_5UA = 0x40000;
        constexpr   int RLY_CAL_HS_CAL_5UA_OFFSET = 18;
        constexpr   int RLY_CAL_HS_CAL_5UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500NA_WE = 0x20000;
        constexpr   int RLY_CAL_HS_CAL_500NA_WE_OFFSET = 17;
        constexpr   int RLY_CAL_HS_CAL_500NA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500NA = 0x10000;
        constexpr   int RLY_CAL_HS_CAL_500NA_OFFSET = 16;
        constexpr   int RLY_CAL_HS_CAL_500NA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_GANGING_WE = 0x8000;
        constexpr   int RLY_CAL_HF_CAL_GANGING_WE_OFFSET = 15;
        constexpr   int RLY_CAL_HF_CAL_GANGING_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_GANGING = 0x4000;
        constexpr   int RLY_CAL_HF_CAL_GANGING_OFFSET = 14;
        constexpr   int RLY_CAL_HF_CAL_GANGING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500MA_WE = 0x2000;
        constexpr   int RLY_CAL_HF_CAL_500MA_WE_OFFSET = 13;
        constexpr   int RLY_CAL_HF_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500MA = 0x1000;
        constexpr   int RLY_CAL_HF_CAL_500MA_OFFSET = 12;
        constexpr   int RLY_CAL_HF_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_50MA_WE = 0x800;
        constexpr   int RLY_CAL_HF_CAL_50MA_WE_OFFSET = 11;
        constexpr   int RLY_CAL_HF_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_50MA = 0x400;
        constexpr   int RLY_CAL_HF_CAL_50MA_OFFSET = 10;
        constexpr   int RLY_CAL_HF_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_5MA_WE = 0x200;
        constexpr   int RLY_CAL_HF_CAL_5MA_WE_OFFSET = 9;
        constexpr   int RLY_CAL_HF_CAL_5MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_5MA = 0x100;
        constexpr   int RLY_CAL_HF_CAL_5MA_OFFSET = 8;
        constexpr   int RLY_CAL_HF_CAL_5MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500UA_WE = 0x80;
        constexpr   int RLY_CAL_HF_CAL_500UA_WE_OFFSET = 7;
        constexpr   int RLY_CAL_HF_CAL_500UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500UA = 0x40;
        constexpr   int RLY_CAL_HF_CAL_500UA_OFFSET = 6;
        constexpr   int RLY_CAL_HF_CAL_500UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_50UA_WE = 0x20;
        constexpr   int RLY_CAL_HF_CAL_50UA_WE_OFFSET = 5;
        constexpr   int RLY_CAL_HF_CAL_50UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_50UA = 0x10;
        constexpr   int RLY_CAL_HF_CAL_50UA_OFFSET = 4;
        constexpr   int RLY_CAL_HF_CAL_50UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_5UA_WE = 0x8;
        constexpr   int RLY_CAL_HF_CAL_5UA_WE_OFFSET = 3;
        constexpr   int RLY_CAL_HF_CAL_5UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_5UA = 0x4;
        constexpr   int RLY_CAL_HF_CAL_5UA_OFFSET = 2;
        constexpr   int RLY_CAL_HF_CAL_5UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500NA_WE = 0x2;
        constexpr   int RLY_CAL_HF_CAL_500NA_WE_OFFSET = 1;
        constexpr   int RLY_CAL_HF_CAL_500NA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500NA = 0x1;
        constexpr   int RLY_CAL_HF_CAL_500NA_OFFSET = 0;
        constexpr   int RLY_CAL_HF_CAL_500NA_RESET = 0x0;
        // Definitions for CAL_rev0::IO_PREV
        constexpr  XDB::REG_ADDR_TYPE IO_PREV = 0x80c;
        constexpr   int  IO_PREV_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE IO_PREV_VAL = 0x3ffff;
        constexpr   int IO_PREV_VAL_OFFSET = 0;
        constexpr   int IO_PREV_VAL_RESET = 0x0;
        // Definitions for CAL_rev0::IO_PREV_P
        constexpr  XDB::REG_ADDR_TYPE IO_PREV_P = 0x810;
        constexpr   XDB::REG_MASK_TYPE IO_PREV_P_PTR = 0x7;
        constexpr   int IO_PREV_P_PTR_OFFSET = 0;
        constexpr   int IO_PREV_P_PTR_RESET = 0x0;
      // End Module CAL
      // Begin Module XADC
        // Definitions for XADC_rev0::XADC_CSR
        constexpr  XDB::REG_ADDR_TYPE XADC_CSR = 0x900;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_DBG_AMUX_WE = 0x800;
        constexpr   int XADC_CSR_DBG_AMUX_WE_OFFSET = 11;
        constexpr   int XADC_CSR_DBG_AMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_DBG_AMUX_EN = 0x400;
        constexpr   int XADC_CSR_DBG_AMUX_EN_OFFSET = 10;
        constexpr   int XADC_CSR_DBG_AMUX_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_DBG_AMUX = 0x3c0;
        constexpr   int XADC_CSR_DBG_AMUX_OFFSET = 6;
        constexpr   int XADC_CSR_DBG_AMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_STIME_WE = 0x20;
        constexpr   int XADC_CSR_STIME_WE_OFFSET = 5;
        constexpr   int XADC_CSR_STIME_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_STIME = 0x18;
        constexpr   int XADC_CSR_STIME_OFFSET = 3;
        constexpr   int XADC_CSR_STIME_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_AVG_WE = 0x4;
        constexpr   int XADC_CSR_AVG_WE_OFFSET = 2;
        constexpr   int XADC_CSR_AVG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_AVG = 0x3;
        constexpr   int XADC_CSR_AVG_OFFSET = 0;
        constexpr   int XADC_CSR_AVG_RESET = 0x3;
        // Definitions for XADC_rev0::XADC_READ
        constexpr  XDB::REG_ADDR_TYPE XADC_READ = 0x904;
        constexpr   XDB::REG_MASK_TYPE XADC_READ_VAL = 0xfff;
        constexpr   int XADC_READ_VAL_OFFSET = 0;
        constexpr   int XADC_READ_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE XADC_READ_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE XADC_READ_VAL_RANGE[] = {"PADEGC", "PRAILV", "NRAILV", "FDEGC", "VICDEGC", 0};
        constexpr   double XADC_READ_VAL_LSB = 49.82e-3;
        constexpr   double XADC_READ_VAL_LSB_arr[] = {49.82e-3, 12.91628e-3, -12.45117e-3, -131.97e-3, 123e-3};
        // Definitions for XADC_rev0::XADC_READ_P
        constexpr  XDB::REG_ADDR_TYPE XADC_READ_P = 0x908;
        constexpr   XDB::REG_MASK_TYPE XADC_READ_P_PTR = 0x3f;
        constexpr   int XADC_READ_P_PTR_OFFSET = 0;
        constexpr   int XADC_READ_P_PTR_RESET = 0x0;
      // End Module XADC
      // Begin Module DDRMEM
        // Definitions for DDRMEM_rev0::DDR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_CSR = 0xa00;
        constexpr   int  DDR_BIST_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR_WE = 0x200;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR = 0x180;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_OFFSET = 7;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_ERR = 0x10;
        constexpr   int DDR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int DDR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int DDR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int DDR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int DDR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int DDR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_START = 0x1;
        constexpr   int DDR_BIST_CSR_START_OFFSET = 0;
        constexpr   int DDR_BIST_CSR_START_RESET = 0x1;
        // Definitions for DDRMEM_rev0::DDR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_DPTH = 0xa04;
        constexpr   int  DDR_BIST_DPTH_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_DPTH_DEPTH = 0xfffffff;
        constexpr   int DDR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int DDR_BIST_DPTH_DEPTH_RESET = 0x7fffff8;
        // Definitions for DDRMEM_rev0::DDR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_EADR = 0xa08;
        constexpr   int  DDR_BIST_EADR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_EADR_ADDR = 0xfffffff;
        constexpr   int DDR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int DDR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for DDRMEM_rev0::DDR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_EDAT = 0xa0c;
        constexpr   int  DDR_BIST_EDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int DDR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int DDR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for DDRMEM_rev0::RDSIZE
        constexpr  XDB::REG_ADDR_TYPE RDSIZE = 0xa10;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_ENABLE_WE = 0x80000000;
        constexpr   int RDSIZE_ENABLE_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_ENABLE = 0x40000000;
        constexpr   int RDSIZE_ENABLE_OFFSET = 30;
        constexpr   int RDSIZE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_VAL_WE = 0x20000000;
        constexpr   int RDSIZE_VAL_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_VAL = 0x1fffffff;
        constexpr   int RDSIZE_VAL_OFFSET = 0;
        constexpr   int RDSIZE_VAL_RESET = 0x0;
        // Definitions for DDRMEM_rev0::DDRDAT
        constexpr  XDB::REG_ADDR_TYPE DDRDAT = 0xa14;
        constexpr   int  DDRDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDRDAT_VAL = 0xffffffff;
        constexpr   int DDRDAT_VAL_OFFSET = 0;
        constexpr   int DDRDAT_VAL_RESET = 0x0;
        // Definitions for DDRMEM_rev0::DDRDAT_P
        constexpr  XDB::REG_ADDR_TYPE DDRDAT_P = 0xa18;
        constexpr   int  DDRDAT_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDRDAT_P_ADR = 0x1ffffff;
        constexpr   int DDRDAT_P_ADR_OFFSET = 0;
        constexpr   int DDRDAT_P_ADR_RESET = 0x0;
        // Definitions for DDRMEM_rev0::DDR_CH_OFFSET
        constexpr  XDB::REG_ADDR_TYPE DDR_CH_OFFSET = 0xa1c;
        constexpr   XDB::REG_MASK_TYPE DDR_CH_OFFSET_OFFSET = 0x1ffffff;
        constexpr   int DDR_CH_OFFSET_OFFSET_OFFSET = 0;
        constexpr   int DDR_CH_OFFSET_OFFSET_RESET = 0x1b8000;
        // Definitions for DDRMEM_rev0::DDR_CH_P
        constexpr  XDB::REG_ADDR_TYPE DDR_CH_P = 0xa20;
        XDB__REG_STRING_TYPE  DDR_CH_P_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DDR_CH_P_ADR = 0x1ffffff;
        constexpr   int DDR_CH_P_ADR_OFFSET = 0;
        constexpr   int DDR_CH_P_ADR_RESET = 0x0;
      // End Module DDRMEM
      // Begin Module LBILA
        // Definitions for LBILA_rev0::ILA_CSR
        constexpr  XDB::REG_ADDR_TYPE ILA_CSR = 0x1f00;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DRST = 0x80000000;
        constexpr   int ILA_CSR_DRST_OFFSET = 31;
        constexpr   int ILA_CSR_DRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXB = 0x1f000000;
        constexpr   int ILA_CSR_MXB_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXP = 0xf00000;
        constexpr   int ILA_CSR_MXP_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN_WE = 0x20000;
        constexpr   int ILA_CSR_LEN_WE_OFFSET = 17;
        constexpr   int ILA_CSR_LEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN = 0x1fff0;
        constexpr   int ILA_CSR_LEN_OFFSET = 4;
        constexpr   int ILA_CSR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DONE = 0x8;
        constexpr   int ILA_CSR_DONE_OFFSET = 3;
        constexpr   int ILA_CSR_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_TRGD = 0x4;
        constexpr   int ILA_CSR_TRGD_OFFSET = 2;
        constexpr   int ILA_CSR_TRGD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM_WE = 0x2;
        constexpr   int ILA_CSR_ARM_WE_OFFSET = 1;
        constexpr   int ILA_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM = 0x1;
        constexpr   int ILA_CSR_ARM_OFFSET = 0;
        constexpr   int ILA_CSR_ARM_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT_P
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT_P = 0x1f04;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK_WE = 0x80000;
        constexpr   int ILA_DAT_P_BLOCK_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK = 0x7c000;
        constexpr   int ILA_DAT_P_BLOCK_OFFSET = 14;
        constexpr   int ILA_DAT_P_BLOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR_WE = 0x2000;
        constexpr   int ILA_DAT_P_PTR_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR = 0x1fff;
        constexpr   int ILA_DAT_P_PTR_OFFSET = 0;
        constexpr   int ILA_DAT_P_PTR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT = 0x1f08;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_DAT = 0xffffffff;
        constexpr   int ILA_DAT_DAT_OFFSET = 0;
        constexpr   int ILA_DAT_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_LOC
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_LOC = 0x1f0c;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_LOC_ADR = 0x1fff;
        constexpr   int ILA_TRG_LOC_ADR_OFFSET = 0;
        constexpr   int ILA_TRG_LOC_ADR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_VAL
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_VAL = 0x1f10;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_VAL_DAT = 0xffffffff;
        constexpr   int ILA_TRG_VAL_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_VAL_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_MSK
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_MSK = 0x1f14;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_MSK_DAT = 0xffffffff;
        constexpr   int ILA_TRG_MSK_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_MSK_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_HO
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_HO = 0x1f18;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_MATCHNUM = 0xffff0000;
        constexpr   int ILA_TRG_HO_MATCHNUM_OFFSET = 16;
        constexpr   int ILA_TRG_HO_MATCHNUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_DAT = 0xffff;
        constexpr   int ILA_TRG_HO_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_HO_DAT_RESET = 0x0;
        // End Module LBILA
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VIC");
            // Module AWG
            myRegs.add(new XDB::RegisterInfo("AWG_CSR", AWG_CSR, "0,2..31", 0xeffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(AWG_CSR_TR_ERR), static_cast<unsigned int>(AWG_CSR_TR_ERR),
                           "WE", static_cast<unsigned int>(AWG_CSR_NUM_LOOPS_EN_WE), static_cast<unsigned int>(AWG_CSR_NUM_LOOPS_EN),
                           "WE", static_cast<unsigned int>(AWG_CSR_TR_WE), static_cast<unsigned int>(AWG_CSR_TR),
                           "WE", static_cast<unsigned int>(AWG_CSR_TYPE_WE), static_cast<unsigned int>(AWG_CSR_TYPE),
                           "WE", static_cast<unsigned int>(AWG_CSR_TR_SRC_WE), static_cast<unsigned int>(AWG_CSR_TR_SRC),
                           "WE", static_cast<unsigned int>(AWG_CSR_ARM_WE), static_cast<unsigned int>(AWG_CSR_ARM),
                           "WE", static_cast<unsigned int>(AWG_CSR_RUN_WE), static_cast<unsigned int>(AWG_CSR_RUN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_END", AWG_END, "0,2..31", 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("AWG_NUM_LOOPS", AWG_NUM_LOOPS, "0,2..31", 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_NUM_LOOPS_LOOPS_WE), static_cast<unsigned int>(AWG_NUM_LOOPS_LOOPS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_NUM_POINTS", AWG_NUM_POINTS, "0,2..31", 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_NUM_POINTS_POINTS_WE), static_cast<unsigned int>(AWG_NUM_POINTS_POINTS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_START", AWG_START, "0,2..31", 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("AWG_STEP_SZ", AWG_STEP_SZ, "0,2..31", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("AWG_TRG_TIMER", AWG_TRG_TIMER, "0,2..31", 0x1ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_TRG_TIMER_VAL_WE), static_cast<unsigned int>(AWG_TRG_TIMER_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_ARB", DBG_AWG_ARB, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_OUTPUT", DBG_AWG_OUTPUT, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_STATE", DBG_AWG_STATE, "0,2..31", 0x0));
            // Module CPI_SegIF_Pg0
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
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE),
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffff));
            // Module CPI_SegRemote_Page31
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR", ITRG_CSR, 0, 0xe7ffffff),
                       new XDB::MemHydrant(8,ITRG_CSR_P,ITRG_CSR_P_NUM),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRB), static_cast<unsigned int>(ITRG_CSR_ERRB),
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRA), static_cast<unsigned int>(ITRG_CSR_ERRA),
                           "RC", static_cast<unsigned int>(ITRG_CSR_DLYIP), static_cast<unsigned int>(ITRG_CSR_DLYIP),
                           "WE", static_cast<unsigned int>(ITRG_CSR_CTR_WE), static_cast<unsigned int>(0x3e00000),
                           "WE", static_cast<unsigned int>(ITRG_CSR_DLY_WE), static_cast<unsigned int>(ITRG_CSR_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR_P", ITRG_CSR_P, 0, 0x77),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_ENEVA_WE), static_cast<unsigned int>(ITRG_CSR_P_ENEVA),
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_NUM_WE), static_cast<unsigned int>(ITRG_CSR_P_NUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBSLV_REV", SBSLV_REV, 0, 0x0));
            // Module GLOBAL
            myRegs.add(new XDB::RegisterInfo("HOTSWITCH_CHK", HOTSWITCH_CHK, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PULSE_STAT", PULSE_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_AWG_BSY", VIC_AWG_BSY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_AWG_TR_STAT", VIC_AWG_TR_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_CAPTURE_TD_STAT", VIC_CAPTURE_TD_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_CHAN_BSY", VIC_CHAN_BSY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_DIG_TR_STAT", VIC_DIG_TR_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_FASTCLP_FCM_ERR", VIC_FASTCLP_FCM_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_GCSR", VIC_GCSR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(VIC_GCSR_LB_PRESENT_OVR_WE), static_cast<unsigned int>(VIC_GCSR_LB_PRESENT_OVR),
                           "WE", static_cast<unsigned int>(VIC_GCSR_LB_PRESENT_OVR_VAL_WE), static_cast<unsigned int>(VIC_GCSR_LB_PRESENT_OVR_VAL),
                           "WE", static_cast<unsigned int>(VIC_GCSR_FCM_PAGE_ERR_EN_WE), static_cast<unsigned int>(VIC_GCSR_FCM_PAGE_ERR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VIC_ICL_ALM", VIC_ICL_ALM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_OVF_STAT", VIC_OVF_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_SAFETY", VIC_SAFETY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_SETTLE", VIC_SETTLE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_STAT", VIC_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_VCL_ALM", VIC_VCL_ALM, 0, 0x0));
            // Module FCM
            myRegs.add(new XDB::RegisterInfo("ACT_SETTLE", ACT_SETTLE, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ACT_SETTLE_TIMEOUT), static_cast<unsigned int>(ACT_SETTLE_TIMEOUT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("COEFF_CAL", COEFF_CAL, "0,2..31", 0x3ffff),
                       new XDB::MemHydrant(512,COEFF_CAL_P,COEFF_CAL_P_PTR));
            myRegs.add(new XDB::RegisterInfo("COEFF_CAL_P", COEFF_CAL_P, "0,2..31", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CHAN_SE", DBG_CHAN_SE, "0,2..31", 0x1fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_CLP_WE), static_cast<unsigned int>(0xf000000),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_BW_SEL_WE), static_cast<unsigned int>(DBG_CHAN_SE_BW_SEL),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_FORCE_WE), static_cast<unsigned int>(0x70000),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_MV_DIV_WE), static_cast<unsigned int>(DBG_CHAN_SE_MV_DIV),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_FV_WE), static_cast<unsigned int>(DBG_CHAN_SE_FV),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_KELVIN_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_PDWN_WE), static_cast<unsigned int>(DBG_CHAN_SE_PDWN),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_AMMETER_COMP_WE), static_cast<unsigned int>(DBG_CHAN_SE_AMMETER_COMP),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_VRNG_WE), static_cast<unsigned int>(DBG_CHAN_SE_VRNG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CHAN_SE_PREV", DBG_CHAN_SE_PREV, 0, 0x0),
                       new XDB::MemHydrant(64,DBG_CHAN_SE_PREV_P,DBG_CHAN_SE_PREV_P_PTR));
            myRegs.add(new XDB::RegisterInfo("DBG_CHAN_SE_PREV_P", DBG_CHAN_SE_PREV_P, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("DBG_MEAS_UNF_OVF", DBG_MEAS_UNF_OVF, "0,2-31", 0xc000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_MEAS_UNF_OVF_PER_SAMPLE_WE), static_cast<unsigned int>(DBG_MEAS_UNF_OVF_PER_SAMPLE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_MVD_DATA", DBG_MVD_DATA, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_PA_RNG", DBG_PA_RNG, "0,2..31", 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_PA_RNG_FV_HRNG_WE), static_cast<unsigned int>(DBG_PA_RNG_FV_HRNG),
                           "WE", static_cast<unsigned int>(DBG_PA_RNG_IRANGE_WE), static_cast<unsigned int>(DBG_PA_RNG_IRANGE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_PEND_RANGE", DBG_PEND_RANGE, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_POWER_CHK", DBG_POWER_CHK, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DBG_POWER_CHK_OVERPOWER), static_cast<unsigned int>(DBG_POWER_CHK_OVERPOWER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_PULSE", DBG_PULSE, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_SCRATCH", DBG_SCRATCH, "0,2..31", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE", DBG_SETTLE, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE_MODE_ERR", DBG_SETTLE_MODE_ERR, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE_PREV", DBG_SETTLE_PREV, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_AVG", DIG_AVG, "0,2..31", 0xfff));
            myRegs.add(new XDB::RegisterInfo("DIG_CSR", DIG_CSR, "0,2..31", 0xfff7ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIG_CSR_CLR_SAMPLE_CNT), static_cast<unsigned int>(DIG_CSR_CLR_SAMPLE_CNT),
                           "WE", static_cast<unsigned int>(DIG_CSR_ARM_WE), static_cast<unsigned int>(DIG_CSR_ARM),
                           "WE", static_cast<unsigned int>(DIG_CSR_EN_WE), static_cast<unsigned int>(DIG_CSR_EN),
                           "WE", static_cast<unsigned int>(DIG_CSR_TR_WE), static_cast<unsigned int>(0xf00000),
                           "WE", static_cast<unsigned int>(DIG_CSR_COUNT_WE), static_cast<unsigned int>(DIG_CSR_COUNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_ID", DIG_ID, "0,2..31", 0xfffff));
            myRegs.add(new XDB::RegisterInfo("DIG_MI_DATA", DIG_MI_DATA, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MI_DATA_OVF_UNF), static_cast<unsigned int>(DIG_MI_DATA_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_MV_DATA", DIG_MV_DATA, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MV_DATA_OVF_UNF), static_cast<unsigned int>(DIG_MV_DATA_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_START", DIG_START, "0,2..31", 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("DIG_STEP", DIG_STEP, "0,2..31", 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_STEP_STEP_WE), static_cast<unsigned int>(DIG_STEP_STEP),
                           "WE", static_cast<unsigned int>(DIG_STEP_DLY_WE), static_cast<unsigned int>(DIG_STEP_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FCM_CSR", FCM_CSR, "0,2..31", 0xfffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FCM_CSR_BW_WE), static_cast<unsigned int>(FCM_CSR_BW),
                           "WE", static_cast<unsigned int>(FCM_CSR_CAL_BYPASS_WE), static_cast<unsigned int>(FCM_CSR_CAL_BYPASS),
                           "WE", static_cast<unsigned int>(FCM_CSR_GANG_WE), static_cast<unsigned int>(FCM_CSR_GANG),
                           "WE", static_cast<unsigned int>(FCM_CSR_AMC_WE), static_cast<unsigned int>(FCM_CSR_AMC),
                           "WE", static_cast<unsigned int>(FCM_CSR_FV_RNG_WE), static_cast<unsigned int>(FCM_CSR_FV_RNG),
                           "WE", static_cast<unsigned int>(FCM_CSR_MVD_RNG_WE), static_cast<unsigned int>(FCM_CSR_MVD_RNG),
                           "WE", static_cast<unsigned int>(FCM_CSR_MV_RNG_WE), static_cast<unsigned int>(FCM_CSR_MV_RNG),
                           "WE", static_cast<unsigned int>(FCM_CSR_IRNG_WE), static_cast<unsigned int>(FCM_CSR_IRNG),
                           "WE", static_cast<unsigned int>(FCM_CSR_FV_MODE_WE), static_cast<unsigned int>(FCM_CSR_FV_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FI_COR", FI_COR, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FI_COR_OVF_UNF), static_cast<unsigned int>(FI_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FI_REF", FI_REF, "0,2..31", 0xffff));
            myRegs.add(new XDB::RegisterInfo("FV_COR", FV_COR, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FV_COR_OVF_UNF), static_cast<unsigned int>(FV_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FV_REF", FV_REF, "0,2..31", 0xffff));
            myRegs.add(new XDB::RegisterInfo("ICL_COR", ICL_COR, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ICL_COR_OVF_UNF), static_cast<unsigned int>(ICL_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ICL_REF", ICL_REF, "0,2..31", 0x7fff7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ICL_REF_SNK_WE), static_cast<unsigned int>(ICL_REF_SNK),
                           "WE", static_cast<unsigned int>(ICL_REF_SRC_WE), static_cast<unsigned int>(ICL_REF_SRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INT_DISCON_CTL", INT_DISCON_CTL, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(INT_DISCON_CTL_FV_RNG_TMR_WE), static_cast<unsigned int>(INT_DISCON_CTL_FV_RNG_TMR),
                           "WE", static_cast<unsigned int>(INT_DISCON_CTL_FV_MODE_TMR_WE), static_cast<unsigned int>(INT_DISCON_CTL_FV_MODE_TMR),
                           "WE", static_cast<unsigned int>(INT_DISCON_CTL_IRNG_TMR_WE), static_cast<unsigned int>(INT_DISCON_CTL_IRNG_TMR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAMPLE_CNT", SAMPLE_CNT, "0,2..31", 0xc0000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SAMPLE_CNT_DIG_TR_ERR), static_cast<unsigned int>(SAMPLE_CNT_DIG_TR_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SETTLE_CTL", SETTLE_CTL, "0,2..31", 0xc0002001),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SETTLE_CTL_CAPTURE_EN_WE), static_cast<unsigned int>(SETTLE_CTL_CAPTURE_EN),
                           "RC", static_cast<unsigned int>(SETTLE_CTL_RANGE_ERR), static_cast<unsigned int>(SETTLE_CTL_RANGE_ERR),
                           "RC", static_cast<unsigned int>(SETTLE_CTL_CAPTURE_COMPLETE), static_cast<unsigned int>(SETTLE_CTL_CAPTURE_COMPLETE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_CMPH", TM_CMPH, "0,2..31", 0x7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_CMPH_MVMI_WE), static_cast<unsigned int>(TM_CMPH_MVMI),
                           "WE", static_cast<unsigned int>(TM_CMPH_VAL_WE), static_cast<unsigned int>(TM_CMPH_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_CMPL", TM_CMPL, "0,2..31", 0x7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_CMPL_MVMI_WE), static_cast<unsigned int>(TM_CMPL_MVMI),
                           "WE", static_cast<unsigned int>(TM_CMPL_VAL_WE), static_cast<unsigned int>(TM_CMPL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VCL_COR", VCL_COR, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(VCL_COR_OVF_UNF), static_cast<unsigned int>(VCL_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VCL_REF", VCL_REF, "0,2..31", 0x7fff7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(VCL_REF_LO_WE), static_cast<unsigned int>(VCL_REF_LO),
                           "WE", static_cast<unsigned int>(VCL_REF_HI_WE), static_cast<unsigned int>(VCL_REF_HI), static_cast<const char*>(0)));
            // Module RAIL
            myRegs.add(new XDB::RegisterInfo("CH_MAX", CH_MAX, 0, 0xc0001fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_MAX_FIXED_RAIL_WE), static_cast<unsigned int>(CH_MAX_FIXED_RAIL),
                           "WE", static_cast<unsigned int>(CH_MAX_POWER_WE), static_cast<unsigned int>(CH_MAX_POWER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_QUIESCENT", DBG_QUIESCENT, "0,8..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_RAIL_DAC", DBG_RAIL_DAC, "0,8..15", 0xffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DBG_RAIL_DAC_CMD), static_cast<unsigned int>(DBG_RAIL_DAC_CMD),
                           "W", static_cast<unsigned int>(DBG_RAIL_DAC_ADDR), static_cast<unsigned int>(DBG_RAIL_DAC_ADDR),
                           "W", static_cast<unsigned int>(DBG_RAIL_DAC_DATA), static_cast<unsigned int>(DBG_RAIL_DAC_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_RAIL_DAC_PREV", DBG_RAIL_DAC_PREV, "0,8..15", 0x0));
            myRegs.add(new XDB::RegisterInfo("RAIL_COR", RAIL_COR, "0,8..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RAIL_COR_OVF_UNF), static_cast<unsigned int>(RAIL_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_CSR", RAIL_CSR, 0, 0xfde),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR4), static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR4),
                           "RC", static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR3), static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR3),
                           "RC", static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR2), static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR2),
                           "RC", static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR1), static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR1),
                           "WE", static_cast<unsigned int>(RAIL_CSR_RAIL_CAL_EN_WE), static_cast<unsigned int>(RAIL_CSR_RAIL_CAL_EN),
                           "WE", static_cast<unsigned int>(RAIL_CSR_SLOW_SPI_WE), static_cast<unsigned int>(RAIL_CSR_SLOW_SPI),
                           "WE", static_cast<unsigned int>(RAIL_CSR_BYPASS_WE), static_cast<unsigned int>(RAIL_CSR_BYPASS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_DCSYNC_CMP", RAIL_DCSYNC_CMP, 0, 0x7fff7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_CMP_POS_WE), static_cast<unsigned int>(RAIL_DCSYNC_CMP_POS),
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_CMP_NEG_WE), static_cast<unsigned int>(RAIL_DCSYNC_CMP_NEG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_DCSYNC_NEG", RAIL_DCSYNC_NEG, 0, 0x7ff07ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_NEG_HI_WE), static_cast<unsigned int>(RAIL_DCSYNC_NEG_HI),
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_NEG_LO_WE), static_cast<unsigned int>(RAIL_DCSYNC_NEG_LO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_DCSYNC_POS", RAIL_DCSYNC_POS, 0, 0x7ff07ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_POS_HI_WE), static_cast<unsigned int>(RAIL_DCSYNC_POS_HI),
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_POS_LO_WE), static_cast<unsigned int>(RAIL_DCSYNC_POS_LO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_DCSYNC_RAMP", RAIL_DCSYNC_RAMP, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_RAMP_STEP_WE), static_cast<unsigned int>(RAIL_DCSYNC_RAMP_STEP),
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_RAMP_SKIP_WE), static_cast<unsigned int>(RAIL_DCSYNC_RAMP_SKIP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_IQ", RAIL_IQ, 0, 0x7ff07ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_IQ_IQ2_WE), static_cast<unsigned int>(RAIL_IQ_IQ2),
                           "WE", static_cast<unsigned int>(RAIL_IQ_IQ1_WE), static_cast<unsigned int>(RAIL_IQ_IQ1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_NEG_COEFF", RAIL_NEG_COEFF, "0,8..31", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_NEG_COEFF_GAIN_WE), static_cast<unsigned int>(RAIL_NEG_COEFF_GAIN),
                           "WE", static_cast<unsigned int>(RAIL_NEG_COEFF_OFFSET_WE), static_cast<unsigned int>(RAIL_NEG_COEFF_OFFSET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_OVF_LIM", RAIL_OVF_LIM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RAIL_POS_COEFF", RAIL_POS_COEFF, "0,8..31", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_POS_COEFF_GAIN_WE), static_cast<unsigned int>(RAIL_POS_COEFF_GAIN),
                           "WE", static_cast<unsigned int>(RAIL_POS_COEFF_OFFSET_WE), static_cast<unsigned int>(RAIL_POS_COEFF_OFFSET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_REF", RAIL_REF, "0,8..31", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_REF_EN100_WE), static_cast<unsigned int>(RAIL_REF_EN100),
                           "WE", static_cast<unsigned int>(RAIL_REF_POS_WE), static_cast<unsigned int>(RAIL_REF_POS),
                           "WE", static_cast<unsigned int>(RAIL_REF_NEG_WE), static_cast<unsigned int>(RAIL_REF_NEG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_TIMERS", RAIL_TIMERS, 0, 0x3fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_TIMERS_RAMP_WE), static_cast<unsigned int>(RAIL_TIMERS_RAMP),
                           "WE", static_cast<unsigned int>(RAIL_TIMERS_HOLDOFF_WE), static_cast<unsigned int>(RAIL_TIMERS_HOLDOFF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_VBOOST", RAIL_VBOOST, 0, 0x3fff));
            // Module CONNECT
            myRegs.add(new XDB::RegisterInfo("CONNECT_CSR", CONNECT_CSR, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CONNECT_CSR_PS_DLY_WE), static_cast<unsigned int>(CONNECT_CSR_PS_DLY),
                           "WE", static_cast<unsigned int>(CONNECT_CSR_POWER_SAVE_WE), static_cast<unsigned int>(CONNECT_CSR_POWER_SAVE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CON", DBG_CON, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_CON_TIME", DBG_CON_TIME, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_GATE0", DBG_GATE0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_GATE1", DBG_GATE1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_RSRC", DBG_RSRC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DUT_CONNECT", DUT_CONNECT, "0,2..31", 0x80007fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DUT_CONNECT_UPD_INV), static_cast<unsigned int>(DUT_CONNECT_UPD_INV),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_KELVIN_TEST_EN_WE), static_cast<unsigned int>(DUT_CONNECT_KELVIN_TEST_EN),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_MODE_WE), static_cast<unsigned int>(DUT_CONNECT_MODE),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_GATE_MODE_WE), static_cast<unsigned int>(DUT_CONNECT_GATE_MODE),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_GATE_WE), static_cast<unsigned int>(DUT_CONNECT_GATE),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_CON_H_WE), static_cast<unsigned int>(DUT_CONNECT_CON_H),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_CON_L_WE), static_cast<unsigned int>(DUT_CONNECT_CON_L), static_cast<const char*>(0)));
            // Module CNV_CTL
            myRegs.add(new XDB::RegisterInfo("CONVERTER_STAT", CONVERTER_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DAC_CSR", DAC_CSR, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DAC_CSR_SLOW_SPI_WE), static_cast<unsigned int>(DAC_CSR_SLOW_SPI),
                           "WE", static_cast<unsigned int>(DAC_CSR_LDAC_DLY_WE), static_cast<unsigned int>(DAC_CSR_LDAC_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_ADC_IDLY", DBG_ADC_IDLY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DBG_CDAC", DBG_CDAC, "0,8..31", 0x8fffff));
            myRegs.add(new XDB::RegisterInfo("DBG_CDAC_PREV", DBG_CDAC_PREV, "0,8..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_FDAC", DBG_FDAC, "0,8..31", 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DBG_FDAC_PREV", DBG_FDAC_PREV, "0,8..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_MVD_SSPAN", DBG_MVD_SSPAN, "0,16..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_CSR", FORCE_DAC_CSR, "0,8..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("MVD_ADC_CSR", MVD_ADC_CSR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MVD_ADC_CSR_MVD_ADC_ACT_WE), static_cast<unsigned int>(0x7fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MVD_SAMPLE_INT", MVD_SAMPLE_INT, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MVD_SAMPLE_INT_VAL_WE), static_cast<unsigned int>(MVD_SAMPLE_INT_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VI_ADC_CSR", VI_ADC_CSR, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(VI_ADC_CSR_CNV_DLY_WE), static_cast<unsigned int>(VI_ADC_CSR_CNV_DLY),
                           "WE", static_cast<unsigned int>(VI_ADC_CSR_EN_CH_ADC_CVT_WE), static_cast<unsigned int>(VI_ADC_CSR_EN_CH_ADC_CVT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VI_ADC_DATA", VI_ADC_DATA, "0,2..31", 0x0));
            // Module TMU
            myRegs.add(new XDB::RegisterInfo("TM_CMP_STAT", TM_CMP_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TM_FREQ_CSR", TM_FREQ_CSR, 0, 0x1c),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_FREQ_CSR_EN_WE), static_cast<unsigned int>(TM_FREQ_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_FREQ_CTR", TM_FREQ_CTR, "0,2..31", 0x1e0000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_FREQ_CTR_EN_WE), static_cast<unsigned int>(TM_FREQ_CTR_EN),
                           "WE", static_cast<unsigned int>(TM_FREQ_CTR_CMP_WE), static_cast<unsigned int>(TM_FREQ_CTR_CMP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_FREQ_GATE", TM_FREQ_GATE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TM_GATE_DLY", TM_GATE_DLY, "0,2..31", 0xff));
            myRegs.add(new XDB::RegisterInfo("TM_TRIG_CFG", TM_TRIG_CFG, 0, 0x3f7cffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_TRIG_CFG_C_WE), static_cast<unsigned int>(0x1e000000),
                           "WE", static_cast<unsigned int>(TM_TRIG_CFG_TR_WE), static_cast<unsigned int>(0x780000),
                           "WE", static_cast<unsigned int>(TM_TRIG_CFG_CHAN_EN_WE), static_cast<unsigned int>(TM_TRIG_CFG_CHAN_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_CSR", TM_TSU_CSR, 0, 0x3fc),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_TSU_CSR_TRG_WE), static_cast<unsigned int>(TM_TSU_CSR_TRG),
                           "WE", static_cast<unsigned int>(TM_TSU_CSR_EN_WE), static_cast<unsigned int>(TM_TSU_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_MEM", TM_TSU_MEM, "0,2..31", 0xfffffff),
                       new XDB::MemHydrant(512,TM_TSU_PTR,TM_TSU_PTR_ADR));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_MODE", TM_TSU_MODE, "0,2..31", 0xf8fbffc0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_TSU_MODE_C_WE), static_cast<unsigned int>(0x78000000),
                           "WE", static_cast<unsigned int>(TM_TSU_MODE_REC_WE), static_cast<unsigned int>(0x780000),
                           "WE", static_cast<unsigned int>(TM_TSU_MODE_REQS_WE), static_cast<unsigned int>(TM_TSU_MODE_REQS),
                           "RC", static_cast<unsigned int>(TM_TSU_MODE_MAX), static_cast<unsigned int>(TM_TSU_MODE_MAX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_PTR", TM_TSU_PTR, "0,2..31", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_STMP", TM_TSU_STMP, 0, 0x0));
            // Module CAL
            myRegs.add(new XDB::RegisterInfo("IORLY_SE", IORLY_SE, "0,2..31", 0x403fffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(IORLY_SE_TEST_SDO), static_cast<unsigned int>(IORLY_SE_TEST_SDO),
                           "WE", static_cast<unsigned int>(IORLY_SE_HS_CLS_L_WE), static_cast<unsigned int>(IORLY_SE_HS_CLS_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_HF_CAL_WE), static_cast<unsigned int>(IORLY_SE_HF_CAL),
                           "WE", static_cast<unsigned int>(IORLY_SE_HS_CAL_L_WE), static_cast<unsigned int>(IORLY_SE_HS_CAL_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_LS_CAL_L_WE), static_cast<unsigned int>(IORLY_SE_LS_CAL_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_A_ALT_WE), static_cast<unsigned int>(IORLY_SE_A_ALT),
                           "WE", static_cast<unsigned int>(IORLY_SE_INST_HF_WE), static_cast<unsigned int>(IORLY_SE_INST_HF),
                           "WE", static_cast<unsigned int>(IORLY_SE_B_HF_WE), static_cast<unsigned int>(IORLY_SE_B_HF),
                           "WE", static_cast<unsigned int>(IORLY_SE_A_HF_WE), static_cast<unsigned int>(IORLY_SE_A_HF),
                           "WE", static_cast<unsigned int>(IORLY_SE_B_HS_L_WE), static_cast<unsigned int>(IORLY_SE_B_HS_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_A_HS_L_WE), static_cast<unsigned int>(IORLY_SE_A_HS_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_A_LS_L_WE), static_cast<unsigned int>(IORLY_SE_A_LS_L), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IO_PREV", IO_PREV, 0, 0x0),
                       new XDB::MemHydrant(7,IO_PREV_P,IO_PREV_P_PTR));
            myRegs.add(new XDB::RegisterInfo("IO_PREV_P", IO_PREV_P, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("RLY_CAL", RLY_CAL, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_GANGING_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_GANGING),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_500MA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_500MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_50MA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_50MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_5MA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_5MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_500UA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_500UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_50UA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_50UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_5UA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_5UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_500NA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_500NA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_GANGING_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_GANGING),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_500MA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_500MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_50MA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_50MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_5MA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_5MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_500UA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_500UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_50UA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_50UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_5UA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_5UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_500NA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_500NA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SW_CAL", SW_CAL, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SW_CAL_HS_LS_MUX_0_WE), static_cast<unsigned int>(SW_CAL_HS_LS_MUX_0),
                           "WE", static_cast<unsigned int>(SW_CAL_HS_LS_MUX_1_WE), static_cast<unsigned int>(SW_CAL_HS_LS_MUX_1),
                           "WE", static_cast<unsigned int>(SW_CAL_HS_LS_MUX_2_WE), static_cast<unsigned int>(SW_CAL_HS_LS_MUX_2),
                           "WE", static_cast<unsigned int>(SW_CAL_HS_LS_CAL_L_WE), static_cast<unsigned int>(SW_CAL_HS_LS_CAL_L),
                           "WE", static_cast<unsigned int>(SW_CAL_HF_LF_CAL_WE), static_cast<unsigned int>(SW_CAL_HF_LF_CAL), static_cast<const char*>(0)));
            // Module XADC
            myRegs.add(new XDB::RegisterInfo("XADC_CSR", XADC_CSR, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XADC_CSR_DBG_AMUX_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(XADC_CSR_STIME_WE), static_cast<unsigned int>(XADC_CSR_STIME),
                           "WE", static_cast<unsigned int>(XADC_CSR_AVG_WE), static_cast<unsigned int>(XADC_CSR_AVG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XADC_READ", XADC_READ, 0, 0x0),
                       new XDB::MemHydrant(64,XADC_READ_P,XADC_READ_P_PTR));
            myRegs.add(new XDB::RegisterInfo("XADC_READ_P", XADC_READ_P, 0, 0x3f));
            // Module DDRMEM
            myRegs.add(new XDB::RegisterInfo("DDRDAT", DDRDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(131072,DDRDAT_P,DDRDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DDRDAT_P", DDRDAT_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_CSR", DDR_BIST_CSR, 0, 0x38f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DDR_BIST_CSR_EDAT_PTR_WE), static_cast<unsigned int>(DDR_BIST_CSR_EDAT_PTR),
                           "WE", static_cast<unsigned int>(DDR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(DDR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_DPTH", DDR_BIST_DPTH, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EADR", DDR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EDAT", DDR_BIST_EDAT, 0, 0x0),
                       new XDB::MemHydrant(2,DDR_BIST_CSR,DDR_BIST_CSR_EDAT_PTR));
            myRegs.add(new XDB::RegisterInfo("DDR_CH_OFFSET", DDR_CH_OFFSET, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_CH_P", DDR_CH_P, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("RDSIZE", RDSIZE, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RDSIZE_ENABLE_WE), static_cast<unsigned int>(RDSIZE_ENABLE),
                           "WE", static_cast<unsigned int>(RDSIZE_VAL_WE), static_cast<unsigned int>(RDSIZE_VAL), static_cast<const char*>(0)));
            // Module LBILA
            myRegs.add(new XDB::RegisterInfo("ILA_CSR", ILA_CSR, 0, 0x8003fff3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(ILA_CSR_DRST), static_cast<unsigned int>(ILA_CSR_DRST),
                           "WE", static_cast<unsigned int>(ILA_CSR_LEN_WE), static_cast<unsigned int>(ILA_CSR_LEN),
                           "WE", static_cast<unsigned int>(ILA_CSR_ARM_WE), static_cast<unsigned int>(ILA_CSR_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT", ILA_DAT, 0, 0x0),
                       new XDB::MemHydrant(64,ILA_DAT_P,ILA_DAT_P_PTR));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT_P", ILA_DAT_P, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ILA_DAT_P_BLOCK_WE), static_cast<unsigned int>(ILA_DAT_P_BLOCK),
                           "WE", static_cast<unsigned int>(ILA_DAT_P_PTR_WE), static_cast<unsigned int>(ILA_DAT_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_HO", ILA_TRG_HO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_LOC", ILA_TRG_LOC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_MSK", ILA_TRG_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(32,ILA_DAT_P,ILA_DAT_P_BLOCK));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_VAL", ILA_TRG_VAL, 0, 0xffffffff),
                       new XDB::MemHydrant(32,ILA_DAT_P,ILA_DAT_P_BLOCK));
        }
#endif // INSTALL_REGTABLE
      } // End VIC
      namespace RSC { 
     // Begin Module RSC_CTRL
        // Definitions for RSC_CTRL::RSC_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_CSR = 0x1d00;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_OVF = 0x1000000;
        constexpr   int RSC_CSR_FIFO_OVF_OFFSET = 24;
        constexpr   int RSC_CSR_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_UNF = 0x800000;
        constexpr   int RSC_CSR_FIFO_UNF_OFFSET = 23;
        constexpr   int RSC_CSR_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_FULL = 0x200000;
        constexpr   int RSC_CSR_FIFO_FULL_OFFSET = 21;
        constexpr   int RSC_CSR_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_EMPTY = 0x100000;
        constexpr   int RSC_CSR_FIFO_EMPTY_OFFSET = 20;
        constexpr   int RSC_CSR_FIFO_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_ACCU_BSY = 0x80000;
        constexpr   int RSC_CSR_ACCU_BSY_OFFSET = 19;
        constexpr   int RSC_CSR_ACCU_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_BSY = 0x40000;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_OFFSET = 18;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_BSY = 0x20000;
        constexpr   int RSC_CSR_I2C_BSY_OFFSET = 17;
        constexpr   int RSC_CSR_I2C_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_BSY = 0x10000;
        constexpr   int RSC_CSR_RSC_BSY_OFFSET = 16;
        constexpr   int RSC_CSR_RSC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_RST = 0x20;
        constexpr   int RSC_CSR_I2C_CTRL_RST_OFFSET = 5;
        constexpr   int RSC_CSR_I2C_CTRL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_RST = 0x10;
        constexpr   int RSC_CSR_RSC_RST_OFFSET = 4;
        constexpr   int RSC_CSR_RSC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE_WE = 0x8;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_OFFSET = 3;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE = 0x4;
        constexpr   int RSC_CSR_FACTORY_MODE_OFFSET = 2;
        constexpr   int RSC_CSR_FACTORY_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_STORE_ALL = 0x1;
        constexpr   int RSC_CSR_STORE_ALL_OFFSET = 0;
        constexpr   int RSC_CSR_STORE_ALL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_CPI_FIFO
        constexpr  XDB::REG_ADDR_TYPE RSC_CPI_FIFO = 0x1d04;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_FIFO_WR = 0xfe000000;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_OFFSET = 25;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_STORE_ALL = 0x1e00000;
        constexpr   int RSC_CPI_FIFO_CNT_STORE_ALL_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_DATA = 0x1fffff;
        constexpr   int RSC_CPI_FIFO_DATA_OFFSET = 0;
        constexpr   int RSC_CPI_FIFO_DATA_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT_P = 0x1d08;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_P_ADR = 0xffff;
        constexpr   int RSC_FRAMDAT_P_ADR_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_P_ADR_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT = 0x1d0c;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_VAL = 0xffffffff;
        constexpr   int RSC_FRAMDAT_VAL_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_CSR = 0x1d70;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_BUSY = 0x80000000;
        constexpr   int RSC_I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int RSC_I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SM = 0xf000000;
        constexpr   int RSC_I2C_CSR_SM_OFFSET = 24;
        constexpr   int RSC_I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int RSC_I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int RSC_I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_COL_ERR = 0x200000;
        constexpr   int RSC_I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int RSC_I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int RSC_I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int RSC_I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int RSC_I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int RSC_I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_ERR = 0x40000;
        constexpr   int RSC_I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int RSC_I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_WR_ERR = 0x10000;
        constexpr   int RSC_I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int RSC_I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY = 0x300;
        constexpr   int RSC_I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int RSC_I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RST = 0x80;
        constexpr   int RSC_I2C_CSR_RST_OFFSET = 7;
        constexpr   int RSC_I2C_CSR_RST_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_WR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_WR = 0x1d74;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_RD_RST = 0x20000000;
        constexpr   int RSC_I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int RSC_I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_START = 0x10000000;
        constexpr   int RSC_I2C_WR_START_OFFSET = 28;
        constexpr   int RSC_I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_STOP = 0x8000000;
        constexpr   int RSC_I2C_WR_STOP_OFFSET = 27;
        constexpr   int RSC_I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_MODE = 0x4000000;
        constexpr   int RSC_I2C_WR_MODE_OFFSET = 26;
        constexpr   int RSC_I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int RSC_I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int RSC_I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE2 = 0xff0000;
        constexpr   int RSC_I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int RSC_I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE1 = 0xff00;
        constexpr   int RSC_I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int RSC_I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE0 = 0xff;
        constexpr   int RSC_I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int RSC_I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_RD
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_RD = 0x1d78;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_RD_DAT = 0xffffffff;
        constexpr   int RSC_I2C_RD_DAT_OFFSET = 0;
        constexpr   int RSC_I2C_RD_DAT_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT_P = 0x1df0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_ADR = 0x3ff00;
        constexpr   int DBG_RAMDAT_P_ADR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN_WE = 0x80;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_OFFSET = 7;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN = 0x40;
        constexpr   int DBG_RAMDAT_P_DBG_EN_OFFSET = 6;
        constexpr   int DBG_RAMDAT_P_DBG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_INDEX = 0x3f;
        constexpr   int DBG_RAMDAT_P_INDEX_OFFSET = 0;
        constexpr   int DBG_RAMDAT_P_INDEX_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT = 0x1df4;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_VAL = 0xff;
        constexpr   int DBG_RAMDAT_VAL_OFFSET = 0;
        constexpr   int DBG_RAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::STORAGE_LIMIT
        constexpr  XDB::REG_ADDR_TYPE STORAGE_LIMIT = 0x1df8;
        constexpr   XDB::REG_MASK_TYPE STORAGE_LIMIT_VAL = 0x7fffffff;
        constexpr   int STORAGE_LIMIT_VAL_OFFSET = 0;
        constexpr   int STORAGE_LIMIT_VAL_RESET = 0x2fffffff;
        // End Module RSC_CTRL
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RSC");
            // Module RSC_CTRL
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT", DBG_RAMDAT, 0, 0xff),
                       new XDB::MemHydrant(1024,DBG_RAMDAT_P,DBG_RAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT_P", DBG_RAMDAT_P, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN_WE), static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CPI_FIFO", RSC_CPI_FIFO, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR),
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL),
                           "W", static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CSR", RSC_CSR, 0, 0x180003d),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_OVF), static_cast<unsigned int>(RSC_CSR_FIFO_OVF),
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_UNF), static_cast<unsigned int>(RSC_CSR_FIFO_UNF),
                           "W", static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST), static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST),
                           "W", static_cast<unsigned int>(RSC_CSR_RSC_RST), static_cast<unsigned int>(RSC_CSR_RSC_RST),
                           "WE", static_cast<unsigned int>(RSC_CSR_FACTORY_MODE_WE), static_cast<unsigned int>(RSC_CSR_FACTORY_MODE),
                           "W", static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT", RSC_FRAMDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(8192,RSC_FRAMDAT_P,RSC_FRAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT_P", RSC_FRAMDAT_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_CSR", RSC_I2C_CSR, 0, 0x3d0780),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR), static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR), static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR), static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_RD", RSC_I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_WR", RSC_I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("STORAGE_LIMIT", STORAGE_LIMIT, 0, 0x7fffffff));
        }
#endif // INSTALL_REGTABLE
      } // End RSC

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        VIC::installRegTable(tbl);

        RSC::installRegTable(tbl);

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
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace VIC { 
     // Begin Module AWG
        // Definitions for AWG_rev0::AWG_CSR
        constexpr  XDB::REG_ADDR_TYPE AWG_CSR = 0xb00;
        XDB__REG_STRING_TYPE  AWG_CSR_EXCLUDE = "'ARM RUN PRIME'";
        XDB__REG_STRING_TYPE  AWG_CSR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_DBG = 0xfff00000;
        constexpr   int AWG_CSR_DBG_OFFSET = 20;
        constexpr   int AWG_CSR_DBG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_PRIME = 0x80000;
        constexpr   int AWG_CSR_PRIME_OFFSET = 19;
        constexpr   int AWG_CSR_PRIME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_ERR = 0x60000;
        constexpr   int AWG_CSR_TR_ERR_OFFSET = 17;
        constexpr   int AWG_CSR_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_BUSY = 0x10000;
        constexpr   int AWG_CSR_BUSY_OFFSET = 16;
        constexpr   int AWG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_NUM_LOOPS_EN_WE = 0x8000;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_WE_OFFSET = 15;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_NUM_LOOPS_EN = 0x4000;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_OFFSET = 14;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_WE = 0x2000;
        constexpr   int AWG_CSR_TR_WE_OFFSET = 13;
        constexpr   int AWG_CSR_TR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR = 0x1c00;
        constexpr   int AWG_CSR_TR_OFFSET = 10;
        constexpr   int AWG_CSR_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TYPE_WE = 0x200;
        constexpr   int AWG_CSR_TYPE_WE_OFFSET = 9;
        constexpr   int AWG_CSR_TYPE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TYPE = 0x180;
        constexpr   int AWG_CSR_TYPE_OFFSET = 7;
        constexpr   int AWG_CSR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_SRC_WE = 0x40;
        constexpr   int AWG_CSR_TR_SRC_WE_OFFSET = 6;
        constexpr   int AWG_CSR_TR_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_SRC = 0x30;
        constexpr   int AWG_CSR_TR_SRC_OFFSET = 4;
        constexpr   int AWG_CSR_TR_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_ARM_WE = 0x8;
        constexpr   int AWG_CSR_ARM_WE_OFFSET = 3;
        constexpr   int AWG_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_ARM = 0x4;
        constexpr   int AWG_CSR_ARM_OFFSET = 2;
        constexpr   int AWG_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_RUN_WE = 0x2;
        constexpr   int AWG_CSR_RUN_WE_OFFSET = 1;
        constexpr   int AWG_CSR_RUN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_RUN = 0x1;
        constexpr   int AWG_CSR_RUN_OFFSET = 0;
        constexpr   int AWG_CSR_RUN_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_TRG_TIMER
        constexpr  XDB::REG_ADDR_TYPE AWG_TRG_TIMER = 0xb04;
        XDB__REG_STRING_TYPE  AWG_TRG_TIMER_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_TRG_TIMER_VAL_WE = 0x1000000;
        constexpr   int AWG_TRG_TIMER_VAL_WE_OFFSET = 24;
        constexpr   int AWG_TRG_TIMER_VAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_TRG_TIMER_VAL = 0xffffff;
        constexpr   int AWG_TRG_TIMER_VAL_OFFSET = 0;
        constexpr   int AWG_TRG_TIMER_VAL_RESET = 0x0;
        constexpr   double AWG_TRG_TIMER_VAL_LSB = 10e-9;
        // Definitions for AWG_rev0::AWG_START
        constexpr  XDB::REG_ADDR_TYPE AWG_START = 0xb08;
        XDB__REG_STRING_TYPE  AWG_START_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_START_VAL = 0x3fffff;
        constexpr   int AWG_START_VAL_OFFSET = 0;
        constexpr   int AWG_START_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_START_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE AWG_START_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double AWG_START_VAL_LSB = 79.3469139e-6;
        constexpr   double AWG_START_VAL_LSB_arr[] = {79.3469139e-6, 158.693828e-6, 317.387655e-6, 793.540558e-6, 1.58708112e-3, 3.17416223e-3, 16.069356e-12, 160.69352e-12, 1.6069304e-9, 16.068827e-9, 160.64055e-9, 1.6016497e-6, 16.230051e-6};
        // Definitions for AWG_rev0::AWG_END
        constexpr  XDB::REG_ADDR_TYPE AWG_END = 0xb0c;
        XDB__REG_STRING_TYPE  AWG_END_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_END_VAL = 0x3fffff;
        constexpr   int AWG_END_VAL_OFFSET = 0;
        constexpr   int AWG_END_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_END_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE AWG_END_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double AWG_END_VAL_LSB = 79.3469139e-6;
        constexpr   double AWG_END_VAL_LSB_arr[] = {79.3469139e-6, 158.693828e-6, 317.387655e-6, 793.540558e-6, 1.58708112e-3, 3.17416223e-3, 16.069356e-12, 160.69352e-12, 1.6069304e-9, 16.068827e-9, 160.64055e-9, 1.6016497e-6, 16.230051e-6};
        // Definitions for AWG_rev0::AWG_STEP_SZ
        constexpr  XDB::REG_ADDR_TYPE AWG_STEP_SZ = 0xb10;
        XDB__REG_STRING_TYPE  AWG_STEP_SZ_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_STEP_SZ_VAL = 0xffffffff;
        constexpr   int AWG_STEP_SZ_VAL_OFFSET = 0;
        constexpr   int AWG_STEP_SZ_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_STEP_SZ_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE AWG_STEP_SZ_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double AWG_STEP_SZ_VAL_LSB = 1.21073782196045e-09;
        constexpr   double AWG_STEP_SZ_VAL_LSB_arr[] = {1.21073782196045e-09, 2.42147564697266e-09, 4.84295127868652e-09, 1.21084679870605e-08, 2.42169360351562e-08, 4.84338719177246e-08, 2.45198913574219e-16, 2.45198852539063e-15, 2.45198120117188e-14, 2.45190841674805e-13, 2.45118026733398e-12, 2.44392349243164e-11, 2.47650924682617e-10};
        // Definitions for AWG_rev0::AWG_NUM_POINTS
        constexpr  XDB::REG_ADDR_TYPE AWG_NUM_POINTS = 0xb14;
        XDB__REG_STRING_TYPE  AWG_NUM_POINTS_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_POINTS_POINTS_WE = 0x20000;
        constexpr   int AWG_NUM_POINTS_POINTS_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_POINTS_POINTS = 0x1ffff;
        constexpr   int AWG_NUM_POINTS_POINTS_OFFSET = 0;
        constexpr   int AWG_NUM_POINTS_POINTS_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_NUM_LOOPS
        constexpr  XDB::REG_ADDR_TYPE AWG_NUM_LOOPS = 0xb18;
        XDB__REG_STRING_TYPE  AWG_NUM_LOOPS_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_LOOPS_LOOPS_WE = 0x80000;
        constexpr   int AWG_NUM_LOOPS_LOOPS_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_LOOPS_LOOPS = 0x7ffff;
        constexpr   int AWG_NUM_LOOPS_LOOPS_OFFSET = 0;
        constexpr   int AWG_NUM_LOOPS_LOOPS_RESET = 0x0;
        // Definitions for AWG_rev0::DBG_AWG_OUTPUT
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_OUTPUT = 0xbf8;
        XDB__REG_STRING_TYPE  DBG_AWG_OUTPUT_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_OUTPUT_VAL = 0xffffffff;
        constexpr   int DBG_AWG_OUTPUT_VAL_OFFSET = 0;
        constexpr   int DBG_AWG_OUTPUT_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE DBG_AWG_OUTPUT_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DBG_AWG_OUTPUT_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double DBG_AWG_OUTPUT_VAL_LSB = 1.21073782196045e-09;
        constexpr   double DBG_AWG_OUTPUT_VAL_LSB_arr[] = {1.21073782196045e-09, 2.42147564697266e-09, 4.84295127868652e-09, 1.21084679870605e-08, 2.42169360351562e-08, 4.84338719177246e-08, 2.45198913574219e-16, 2.45198852539063e-15, 2.45198120117188e-14, 2.45190841674805e-13, 2.45118026733398e-12, 2.44392349243164e-11, 2.47650924682617e-10};
        // Definitions for AWG_rev0::DBG_AWG_STATE
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_STATE = 0xbfc;
        constexpr   int  DBG_AWG_STATE_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_AWG_STATE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_CURR_OFF = 0xff000000;
        constexpr   int DBG_AWG_STATE_CURR_OFF_OFFSET = 24;
        constexpr   int DBG_AWG_STATE_CURR_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_DP_STATE = 0xe00000;
        constexpr   int DBG_AWG_STATE_DP_STATE_OFFSET = 21;
        constexpr   int DBG_AWG_STATE_DP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_FILL = 0x1ff000;
        constexpr   int DBG_AWG_STATE_FILL_OFFSET = 12;
        constexpr   int DBG_AWG_STATE_FILL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_WSZ_GT128 = 0x800;
        constexpr   int DBG_AWG_STATE_WSZ_GT128_OFFSET = 11;
        constexpr   int DBG_AWG_STATE_WSZ_GT128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_WSZ = 0x7f0;
        constexpr   int DBG_AWG_STATE_WSZ_OFFSET = 4;
        constexpr   int DBG_AWG_STATE_WSZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_STATE_STATE = 0xf;
        constexpr   int DBG_AWG_STATE_STATE_OFFSET = 0;
        constexpr   int DBG_AWG_STATE_STATE_RESET = 0x0;
        // Definitions for AWG_rev0::DBG_AWG_ARB
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_ARB = 0xbf4;
        constexpr   int  DBG_AWG_ARB_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_AWG_ARB_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_END_OFF = 0xff000000;
        constexpr   int DBG_AWG_ARB_END_OFF_OFFSET = 24;
        constexpr   int DBG_AWG_ARB_END_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LAST_CURR_OFF = 0xff0000;
        constexpr   int DBG_AWG_ARB_LAST_CURR_OFF_OFFSET = 16;
        constexpr   int DBG_AWG_ARB_LAST_CURR_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LAST_END_OFF = 0xff00;
        constexpr   int DBG_AWG_ARB_LAST_END_OFF_OFFSET = 8;
        constexpr   int DBG_AWG_ARB_LAST_END_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LAST_LOOP_CNT = 0xf0;
        constexpr   int DBG_AWG_ARB_LAST_LOOP_CNT_OFFSET = 4;
        constexpr   int DBG_AWG_ARB_LAST_LOOP_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_ARB_DONE = 0x4;
        constexpr   int DBG_AWG_ARB_ARB_DONE_OFFSET = 2;
        constexpr   int DBG_AWG_ARB_ARB_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LAST_LOOP = 0x2;
        constexpr   int DBG_AWG_ARB_LAST_LOOP_OFFSET = 1;
        constexpr   int DBG_AWG_ARB_LAST_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_ARB_LOOP_EN = 0x1;
        constexpr   int DBG_AWG_ARB_LOOP_EN_OFFSET = 0;
        constexpr   int DBG_AWG_ARB_LOOP_EN_RESET = 0x0;
      // End Module AWG
      // Begin Module CPI_SegIF_Pg0
        // Definitions for CPI_SegIF_Pg0_rev0::EVRGEN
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
        // Definitions for CPI_SegIF_Pg0_rev0::EVRDBG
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
        // Definitions for CPI_SegIF_Pg0_rev0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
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
        // Definitions for CPI_SegIF_Pg0_rev0::FPGA_DIAG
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
        // Definitions for CPI_SegIF_Pg0_rev0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegIF_Pg0
      // Begin Module CPI_SegRemote_Page31
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR = 0x1fd8;
        constexpr   int  ITRG_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRB = 0x80000000;
        constexpr   int ITRG_CSR_ERRB_OFFSET = 31;
        constexpr   int ITRG_CSR_ERRB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRA = 0x40000000;
        constexpr   int ITRG_CSR_ERRA_OFFSET = 30;
        constexpr   int ITRG_CSR_ERRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLYIP = 0x20000000;
        constexpr   int ITRG_CSR_DLYIP_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ARMED = 0x10000000;
        constexpr   int ITRG_CSR_ARMED_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_BUSY = 0x8000000;
        constexpr   int ITRG_CSR_BUSY_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR_WE = 0x4000000;
        constexpr   int ITRG_CSR_CTR_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTRM = 0x2000000;
        constexpr   int ITRG_CSR_CTRM_OFFSET = 25;
        constexpr   int ITRG_CSR_CTRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR = 0x1e00000;
        constexpr   int ITRG_CSR_CTR_OFFSET = 21;
        constexpr   int ITRG_CSR_CTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY_WE = 0x100000;
        constexpr   int ITRG_CSR_DLY_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY = 0xfffff;
        constexpr   int ITRG_CSR_DLY_OFFSET = 0;
        constexpr   int ITRG_CSR_DLY_RESET = 0xa;
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR_P
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR_P = 0x1fdc;
        constexpr   int  ITRG_CSR_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_MAX = 0xf00;
        constexpr   int ITRG_CSR_P_MAX_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA_WE = 0x40;
        constexpr   int ITRG_CSR_P_ENEVA_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA = 0x20;
        constexpr   int ITRG_CSR_P_ENEVA_OFFSET = 5;
        constexpr   int ITRG_CSR_P_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM_WE = 0x10;
        constexpr   int ITRG_CSR_P_NUM_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM = 0x7;
        constexpr   int ITRG_CSR_P_NUM_OFFSET = 0;
        constexpr   int ITRG_CSR_P_NUM_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page31_rev0::SBSLV_REV
        constexpr  XDB::REG_ADDR_TYPE SBSLV_REV = 0x1ffc;
        constexpr   int  SBSLV_REV_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MAJOR = 0xff0000;
        constexpr   int SBSLV_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MINOR = 0xff00;
        constexpr   int SBSLV_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_REV = 0xff;
        constexpr   int SBSLV_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page31
      // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::VIC_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_STAT = 0x100;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_PRIME_BSY = 0x40000000;
        constexpr   int VIC_STAT_PRIME_BSY_OFFSET = 30;
        constexpr   int VIC_STAT_PRIME_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_HOTSWITCH_ERR = 0x20000000;
        constexpr   int VIC_STAT_HOTSWITCH_ERR_OFFSET = 29;
        constexpr   int VIC_STAT_HOTSWITCH_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_SETTLE_CAP_BSY = 0x10000000;
        constexpr   int VIC_STAT_SETTLE_CAP_BSY_OFFSET = 28;
        constexpr   int VIC_STAT_SETTLE_CAP_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_HVAUTHZD_ERR = 0x8000000;
        constexpr   int VIC_STAT_HVAUTHZD_ERR_OFFSET = 27;
        constexpr   int VIC_STAT_HVAUTHZD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_LB_PRESENT = 0x4000000;
        constexpr   int VIC_STAT_LB_PRESENT_OFFSET = 26;
        constexpr   int VIC_STAT_LB_PRESENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_LB_PRESENT_ERR = 0x2000000;
        constexpr   int VIC_STAT_LB_PRESENT_ERR_OFFSET = 25;
        constexpr   int VIC_STAT_LB_PRESENT_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_ICL_ALM = 0x1000000;
        constexpr   int VIC_STAT_ICL_ALM_OFFSET = 24;
        constexpr   int VIC_STAT_ICL_ALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_VCL_ALM = 0x800000;
        constexpr   int VIC_STAT_VCL_ALM_OFFSET = 23;
        constexpr   int VIC_STAT_VCL_ALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_FASTCLP = 0x400000;
        constexpr   int VIC_STAT_FASTCLP_OFFSET = 22;
        constexpr   int VIC_STAT_FASTCLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_FCM_PAGE_ERR = 0x200000;
        constexpr   int VIC_STAT_FCM_PAGE_ERR_OFFSET = 21;
        constexpr   int VIC_STAT_FCM_PAGE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_AWG_TR_ERR = 0x100000;
        constexpr   int VIC_STAT_AWG_TR_ERR_OFFSET = 20;
        constexpr   int VIC_STAT_AWG_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_AWG_BUSY = 0x80000;
        constexpr   int VIC_STAT_AWG_BUSY_OFFSET = 19;
        constexpr   int VIC_STAT_AWG_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_DIG_TR_ERR = 0x40000;
        constexpr   int VIC_STAT_DIG_TR_ERR_OFFSET = 18;
        constexpr   int VIC_STAT_DIG_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_UPD_INV = 0x20000;
        constexpr   int VIC_STAT_UPD_INV_OFFSET = 17;
        constexpr   int VIC_STAT_UPD_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_CON_FIFO_AFUL = 0x10000;
        constexpr   int VIC_STAT_CON_FIFO_AFUL_OFFSET = 16;
        constexpr   int VIC_STAT_CON_FIFO_AFUL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_TIMEOUT = 0x8000;
        constexpr   int VIC_STAT_TIMEOUT_OFFSET = 15;
        constexpr   int VIC_STAT_TIMEOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_RAIL_OVF_UNF = 0x4000;
        constexpr   int VIC_STAT_RAIL_OVF_UNF_OFFSET = 14;
        constexpr   int VIC_STAT_RAIL_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_RAIL_BSY = 0x2000;
        constexpr   int VIC_STAT_RAIL_BSY_OFFSET = 13;
        constexpr   int VIC_STAT_RAIL_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_PLL_LOCK = 0x1000;
        constexpr   int VIC_STAT_PLL_LOCK_OFFSET = 12;
        constexpr   int VIC_STAT_PLL_LOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_OVERPOWER = 0x800;
        constexpr   int VIC_STAT_OVERPOWER_OFFSET = 11;
        constexpr   int VIC_STAT_OVERPOWER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_OVF_UNF = 0x400;
        constexpr   int VIC_STAT_OVF_UNF_OFFSET = 10;
        constexpr   int VIC_STAT_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_HVAUTHZD = 0x200;
        constexpr   int VIC_STAT_HVAUTHZD_OFFSET = 9;
        constexpr   int VIC_STAT_HVAUTHZD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_CON_BSY = 0x100;
        constexpr   int VIC_STAT_CON_BSY_OFFSET = 8;
        constexpr   int VIC_STAT_CON_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_CAPTURE_BSY = 0x80;
        constexpr   int VIC_STAT_CAPTURE_BSY_OFFSET = 7;
        constexpr   int VIC_STAT_CAPTURE_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_DDR_INIT = 0x40;
        constexpr   int VIC_STAT_DDR_INIT_OFFSET = 6;
        constexpr   int VIC_STAT_DDR_INIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_BIST_ERR = 0x20;
        constexpr   int VIC_STAT_BIST_ERR_OFFSET = 5;
        constexpr   int VIC_STAT_BIST_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_TD_TRANSIENT = 0x10;
        constexpr   int VIC_STAT_TD_TRANSIENT_OFFSET = 4;
        constexpr   int VIC_STAT_TD_TRANSIENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_CONVERT_BSY = 0x8;
        constexpr   int VIC_STAT_CONVERT_BSY_OFFSET = 3;
        constexpr   int VIC_STAT_CONVERT_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_TMR_BSY = 0x4;
        constexpr   int VIC_STAT_TMR_BSY_OFFSET = 2;
        constexpr   int VIC_STAT_TMR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_FRW_ERR = 0x2;
        constexpr   int VIC_STAT_FRW_ERR_OFFSET = 1;
        constexpr   int VIC_STAT_FRW_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_STAT_BUSY = 0x1;
        constexpr   int VIC_STAT_BUSY_OFFSET = 0;
        constexpr   int VIC_STAT_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_GCSR
        constexpr  XDB::REG_ADDR_TYPE VIC_GCSR = 0x104;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_PULSE_BUSY = 0x40;
        constexpr   int VIC_GCSR_PULSE_BUSY_OFFSET = 6;
        constexpr   int VIC_GCSR_PULSE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_LB_PRESENT_OVR_WE = 0x20;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_WE_OFFSET = 5;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_LB_PRESENT_OVR = 0x10;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_OFFSET = 4;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_LB_PRESENT_OVR_VAL_WE = 0x8;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_VAL_WE_OFFSET = 3;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_VAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_LB_PRESENT_OVR_VAL = 0x4;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_VAL_OFFSET = 2;
        constexpr   int VIC_GCSR_LB_PRESENT_OVR_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_FCM_PAGE_ERR_EN_WE = 0x2;
        constexpr   int VIC_GCSR_FCM_PAGE_ERR_EN_WE_OFFSET = 1;
        constexpr   int VIC_GCSR_FCM_PAGE_ERR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_GCSR_FCM_PAGE_ERR_EN = 0x1;
        constexpr   int VIC_GCSR_FCM_PAGE_ERR_EN_OFFSET = 0;
        constexpr   int VIC_GCSR_FCM_PAGE_ERR_EN_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_CAPTURE_TD_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_CAPTURE_TD_STAT = 0x108;
        constexpr   XDB::REG_MASK_TYPE VIC_CAPTURE_TD_STAT_CAPTURE_BSY = 0xffff;
        constexpr   int VIC_CAPTURE_TD_STAT_CAPTURE_BSY_OFFSET = 0;
        constexpr   int VIC_CAPTURE_TD_STAT_CAPTURE_BSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_OVF_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_OVF_STAT = 0x10c;
        constexpr   XDB::REG_MASK_TYPE VIC_OVF_STAT_OVF_UNF = 0xffff;
        constexpr   int VIC_OVF_STAT_OVF_UNF_OFFSET = 0;
        constexpr   int VIC_OVF_STAT_OVF_UNF_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_CHAN_BSY
        constexpr  XDB::REG_ADDR_TYPE VIC_CHAN_BSY = 0x110;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH16_BSY = 0xc0000000;
        constexpr   int VIC_CHAN_BSY_CH16_BSY_OFFSET = 30;
        constexpr   int VIC_CHAN_BSY_CH16_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH15_BSY = 0x30000000;
        constexpr   int VIC_CHAN_BSY_CH15_BSY_OFFSET = 28;
        constexpr   int VIC_CHAN_BSY_CH15_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH14_BSY = 0xc000000;
        constexpr   int VIC_CHAN_BSY_CH14_BSY_OFFSET = 26;
        constexpr   int VIC_CHAN_BSY_CH14_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH13_BSY = 0x3000000;
        constexpr   int VIC_CHAN_BSY_CH13_BSY_OFFSET = 24;
        constexpr   int VIC_CHAN_BSY_CH13_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH12_BSY = 0xc00000;
        constexpr   int VIC_CHAN_BSY_CH12_BSY_OFFSET = 22;
        constexpr   int VIC_CHAN_BSY_CH12_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH11_BSY = 0x300000;
        constexpr   int VIC_CHAN_BSY_CH11_BSY_OFFSET = 20;
        constexpr   int VIC_CHAN_BSY_CH11_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH10_BSY = 0xc0000;
        constexpr   int VIC_CHAN_BSY_CH10_BSY_OFFSET = 18;
        constexpr   int VIC_CHAN_BSY_CH10_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH9_BSY = 0x30000;
        constexpr   int VIC_CHAN_BSY_CH9_BSY_OFFSET = 16;
        constexpr   int VIC_CHAN_BSY_CH9_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH8_BSY = 0xc000;
        constexpr   int VIC_CHAN_BSY_CH8_BSY_OFFSET = 14;
        constexpr   int VIC_CHAN_BSY_CH8_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH7_BSY = 0x3000;
        constexpr   int VIC_CHAN_BSY_CH7_BSY_OFFSET = 12;
        constexpr   int VIC_CHAN_BSY_CH7_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH6_BSY = 0xc00;
        constexpr   int VIC_CHAN_BSY_CH6_BSY_OFFSET = 10;
        constexpr   int VIC_CHAN_BSY_CH6_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH5_BSY = 0x300;
        constexpr   int VIC_CHAN_BSY_CH5_BSY_OFFSET = 8;
        constexpr   int VIC_CHAN_BSY_CH5_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH4_BSY = 0xc0;
        constexpr   int VIC_CHAN_BSY_CH4_BSY_OFFSET = 6;
        constexpr   int VIC_CHAN_BSY_CH4_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH3_BSY = 0x30;
        constexpr   int VIC_CHAN_BSY_CH3_BSY_OFFSET = 4;
        constexpr   int VIC_CHAN_BSY_CH3_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH2_BSY = 0xc;
        constexpr   int VIC_CHAN_BSY_CH2_BSY_OFFSET = 2;
        constexpr   int VIC_CHAN_BSY_CH2_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_CHAN_BSY_CH1_BSY = 0x3;
        constexpr   int VIC_CHAN_BSY_CH1_BSY_OFFSET = 0;
        constexpr   int VIC_CHAN_BSY_CH1_BSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_DIG_TR_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_DIG_TR_STAT = 0x114;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH16_ERR = 0xc0000000;
        constexpr   int VIC_DIG_TR_STAT_CH16_ERR_OFFSET = 30;
        constexpr   int VIC_DIG_TR_STAT_CH16_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH15_ERR = 0x30000000;
        constexpr   int VIC_DIG_TR_STAT_CH15_ERR_OFFSET = 28;
        constexpr   int VIC_DIG_TR_STAT_CH15_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH14_ERR = 0xc000000;
        constexpr   int VIC_DIG_TR_STAT_CH14_ERR_OFFSET = 26;
        constexpr   int VIC_DIG_TR_STAT_CH14_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH13_ERR = 0x3000000;
        constexpr   int VIC_DIG_TR_STAT_CH13_ERR_OFFSET = 24;
        constexpr   int VIC_DIG_TR_STAT_CH13_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH12_ERR = 0xc00000;
        constexpr   int VIC_DIG_TR_STAT_CH12_ERR_OFFSET = 22;
        constexpr   int VIC_DIG_TR_STAT_CH12_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH11_ERR = 0x300000;
        constexpr   int VIC_DIG_TR_STAT_CH11_ERR_OFFSET = 20;
        constexpr   int VIC_DIG_TR_STAT_CH11_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH10_ERR = 0xc0000;
        constexpr   int VIC_DIG_TR_STAT_CH10_ERR_OFFSET = 18;
        constexpr   int VIC_DIG_TR_STAT_CH10_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH9_ERR = 0x30000;
        constexpr   int VIC_DIG_TR_STAT_CH9_ERR_OFFSET = 16;
        constexpr   int VIC_DIG_TR_STAT_CH9_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH8_ERR = 0xc000;
        constexpr   int VIC_DIG_TR_STAT_CH8_ERR_OFFSET = 14;
        constexpr   int VIC_DIG_TR_STAT_CH8_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH7_ERR = 0x3000;
        constexpr   int VIC_DIG_TR_STAT_CH7_ERR_OFFSET = 12;
        constexpr   int VIC_DIG_TR_STAT_CH7_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH6_ERR = 0xc00;
        constexpr   int VIC_DIG_TR_STAT_CH6_ERR_OFFSET = 10;
        constexpr   int VIC_DIG_TR_STAT_CH6_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH5_ERR = 0x300;
        constexpr   int VIC_DIG_TR_STAT_CH5_ERR_OFFSET = 8;
        constexpr   int VIC_DIG_TR_STAT_CH5_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH4_ERR = 0xc0;
        constexpr   int VIC_DIG_TR_STAT_CH4_ERR_OFFSET = 6;
        constexpr   int VIC_DIG_TR_STAT_CH4_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH3_ERR = 0x30;
        constexpr   int VIC_DIG_TR_STAT_CH3_ERR_OFFSET = 4;
        constexpr   int VIC_DIG_TR_STAT_CH3_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH2_ERR = 0xc;
        constexpr   int VIC_DIG_TR_STAT_CH2_ERR_OFFSET = 2;
        constexpr   int VIC_DIG_TR_STAT_CH2_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_DIG_TR_STAT_CH1_ERR = 0x3;
        constexpr   int VIC_DIG_TR_STAT_CH1_ERR_OFFSET = 0;
        constexpr   int VIC_DIG_TR_STAT_CH1_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_AWG_BSY
        constexpr  XDB::REG_ADDR_TYPE VIC_AWG_BSY = 0x118;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH16_BSY = 0x8000;
        constexpr   int VIC_AWG_BSY_CH16_BSY_OFFSET = 15;
        constexpr   int VIC_AWG_BSY_CH16_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH15_BSY = 0x4000;
        constexpr   int VIC_AWG_BSY_CH15_BSY_OFFSET = 14;
        constexpr   int VIC_AWG_BSY_CH15_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH14_BSY = 0x2000;
        constexpr   int VIC_AWG_BSY_CH14_BSY_OFFSET = 13;
        constexpr   int VIC_AWG_BSY_CH14_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH13_BSY = 0x1000;
        constexpr   int VIC_AWG_BSY_CH13_BSY_OFFSET = 12;
        constexpr   int VIC_AWG_BSY_CH13_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH12_BSY = 0x800;
        constexpr   int VIC_AWG_BSY_CH12_BSY_OFFSET = 11;
        constexpr   int VIC_AWG_BSY_CH12_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH11_BSY = 0x400;
        constexpr   int VIC_AWG_BSY_CH11_BSY_OFFSET = 10;
        constexpr   int VIC_AWG_BSY_CH11_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH10_BSY = 0x200;
        constexpr   int VIC_AWG_BSY_CH10_BSY_OFFSET = 9;
        constexpr   int VIC_AWG_BSY_CH10_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH9_BSY = 0x100;
        constexpr   int VIC_AWG_BSY_CH9_BSY_OFFSET = 8;
        constexpr   int VIC_AWG_BSY_CH9_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH8_BSY = 0x80;
        constexpr   int VIC_AWG_BSY_CH8_BSY_OFFSET = 7;
        constexpr   int VIC_AWG_BSY_CH8_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH7_BSY = 0x40;
        constexpr   int VIC_AWG_BSY_CH7_BSY_OFFSET = 6;
        constexpr   int VIC_AWG_BSY_CH7_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH6_BSY = 0x20;
        constexpr   int VIC_AWG_BSY_CH6_BSY_OFFSET = 5;
        constexpr   int VIC_AWG_BSY_CH6_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH5_BSY = 0x10;
        constexpr   int VIC_AWG_BSY_CH5_BSY_OFFSET = 4;
        constexpr   int VIC_AWG_BSY_CH5_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH4_BSY = 0x8;
        constexpr   int VIC_AWG_BSY_CH4_BSY_OFFSET = 3;
        constexpr   int VIC_AWG_BSY_CH4_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH3_BSY = 0x4;
        constexpr   int VIC_AWG_BSY_CH3_BSY_OFFSET = 2;
        constexpr   int VIC_AWG_BSY_CH3_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH2_BSY = 0x2;
        constexpr   int VIC_AWG_BSY_CH2_BSY_OFFSET = 1;
        constexpr   int VIC_AWG_BSY_CH2_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_BSY_CH1_BSY = 0x1;
        constexpr   int VIC_AWG_BSY_CH1_BSY_OFFSET = 0;
        constexpr   int VIC_AWG_BSY_CH1_BSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_AWG_TR_STAT
        constexpr  XDB::REG_ADDR_TYPE VIC_AWG_TR_STAT = 0x11c;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH16_ERR = 0xc0000000;
        constexpr   int VIC_AWG_TR_STAT_CH16_ERR_OFFSET = 30;
        constexpr   int VIC_AWG_TR_STAT_CH16_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH15_ERR = 0x30000000;
        constexpr   int VIC_AWG_TR_STAT_CH15_ERR_OFFSET = 28;
        constexpr   int VIC_AWG_TR_STAT_CH15_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH14_ERR = 0xc000000;
        constexpr   int VIC_AWG_TR_STAT_CH14_ERR_OFFSET = 26;
        constexpr   int VIC_AWG_TR_STAT_CH14_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH13_ERR = 0x3000000;
        constexpr   int VIC_AWG_TR_STAT_CH13_ERR_OFFSET = 24;
        constexpr   int VIC_AWG_TR_STAT_CH13_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH12_ERR = 0xc00000;
        constexpr   int VIC_AWG_TR_STAT_CH12_ERR_OFFSET = 22;
        constexpr   int VIC_AWG_TR_STAT_CH12_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH11_ERR = 0x300000;
        constexpr   int VIC_AWG_TR_STAT_CH11_ERR_OFFSET = 20;
        constexpr   int VIC_AWG_TR_STAT_CH11_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH10_ERR = 0xc0000;
        constexpr   int VIC_AWG_TR_STAT_CH10_ERR_OFFSET = 18;
        constexpr   int VIC_AWG_TR_STAT_CH10_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH9_ERR = 0x30000;
        constexpr   int VIC_AWG_TR_STAT_CH9_ERR_OFFSET = 16;
        constexpr   int VIC_AWG_TR_STAT_CH9_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH8_ERR = 0xc000;
        constexpr   int VIC_AWG_TR_STAT_CH8_ERR_OFFSET = 14;
        constexpr   int VIC_AWG_TR_STAT_CH8_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH7_ERR = 0x3000;
        constexpr   int VIC_AWG_TR_STAT_CH7_ERR_OFFSET = 12;
        constexpr   int VIC_AWG_TR_STAT_CH7_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH6_ERR = 0xc00;
        constexpr   int VIC_AWG_TR_STAT_CH6_ERR_OFFSET = 10;
        constexpr   int VIC_AWG_TR_STAT_CH6_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH5_ERR = 0x300;
        constexpr   int VIC_AWG_TR_STAT_CH5_ERR_OFFSET = 8;
        constexpr   int VIC_AWG_TR_STAT_CH5_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH4_ERR = 0xc0;
        constexpr   int VIC_AWG_TR_STAT_CH4_ERR_OFFSET = 6;
        constexpr   int VIC_AWG_TR_STAT_CH4_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH3_ERR = 0x30;
        constexpr   int VIC_AWG_TR_STAT_CH3_ERR_OFFSET = 4;
        constexpr   int VIC_AWG_TR_STAT_CH3_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH2_ERR = 0xc;
        constexpr   int VIC_AWG_TR_STAT_CH2_ERR_OFFSET = 2;
        constexpr   int VIC_AWG_TR_STAT_CH2_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_AWG_TR_STAT_CH1_ERR = 0x3;
        constexpr   int VIC_AWG_TR_STAT_CH1_ERR_OFFSET = 0;
        constexpr   int VIC_AWG_TR_STAT_CH1_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_FASTCLP_FCM_ERR
        constexpr  XDB::REG_ADDR_TYPE VIC_FASTCLP_FCM_ERR = 0x120;
        constexpr   XDB::REG_MASK_TYPE VIC_FASTCLP_FCM_ERR_FASTCLP = 0xffff0000;
        constexpr   int VIC_FASTCLP_FCM_ERR_FASTCLP_OFFSET = 16;
        constexpr   int VIC_FASTCLP_FCM_ERR_FASTCLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR = 0xffff;
        constexpr   int VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR_OFFSET = 0;
        constexpr   int VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_ICL_ALM
        constexpr  XDB::REG_ADDR_TYPE VIC_ICL_ALM = 0x124;
        constexpr   XDB::REG_MASK_TYPE VIC_ICL_ALM_SRC = 0xffff0000;
        constexpr   int VIC_ICL_ALM_SRC_OFFSET = 16;
        constexpr   int VIC_ICL_ALM_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_ICL_ALM_SNK = 0xffff;
        constexpr   int VIC_ICL_ALM_SNK_OFFSET = 0;
        constexpr   int VIC_ICL_ALM_SNK_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_VCL_ALM
        constexpr  XDB::REG_ADDR_TYPE VIC_VCL_ALM = 0x128;
        constexpr   XDB::REG_MASK_TYPE VIC_VCL_ALM_HIGH = 0xffff0000;
        constexpr   int VIC_VCL_ALM_HIGH_OFFSET = 16;
        constexpr   int VIC_VCL_ALM_HIGH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_VCL_ALM_LOW = 0xffff;
        constexpr   int VIC_VCL_ALM_LOW_OFFSET = 0;
        constexpr   int VIC_VCL_ALM_LOW_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_SAFETY
        constexpr  XDB::REG_ADDR_TYPE VIC_SAFETY = 0x12c;
        constexpr   XDB::REG_MASK_TYPE VIC_SAFETY_LB_PRESENT_ERR = 0xffff;
        constexpr   int VIC_SAFETY_LB_PRESENT_ERR_OFFSET = 0;
        constexpr   int VIC_SAFETY_LB_PRESENT_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::HOTSWITCH_CHK
        constexpr  XDB::REG_ADDR_TYPE HOTSWITCH_CHK = 0x130;
        constexpr   XDB::REG_MASK_TYPE HOTSWITCH_CHK_OPEN_ERR = 0xffff0000;
        constexpr   int HOTSWITCH_CHK_OPEN_ERR_OFFSET = 16;
        constexpr   int HOTSWITCH_CHK_OPEN_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HOTSWITCH_CHK_CLOSE_ERR = 0xffff;
        constexpr   int HOTSWITCH_CHK_CLOSE_ERR_OFFSET = 0;
        constexpr   int HOTSWITCH_CHK_CLOSE_ERR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::PULSE_STAT
        constexpr  XDB::REG_ADDR_TYPE PULSE_STAT = 0x134;
        constexpr   XDB::REG_MASK_TYPE PULSE_STAT_BUSY = 0xffff;
        constexpr   int PULSE_STAT_BUSY_OFFSET = 0;
        constexpr   int PULSE_STAT_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::VIC_SETTLE
        constexpr  XDB::REG_ADDR_TYPE VIC_SETTLE = 0x138;
        constexpr   XDB::REG_MASK_TYPE VIC_SETTLE_TIMEOUT = 0xffff0000;
        constexpr   int VIC_SETTLE_TIMEOUT_OFFSET = 16;
        constexpr   int VIC_SETTLE_TIMEOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VIC_SETTLE_BUSY = 0xffff;
        constexpr   int VIC_SETTLE_BUSY_OFFSET = 0;
        constexpr   int VIC_SETTLE_BUSY_RESET = 0x0;
      // End Module GLOBAL
      // Begin Module FCM
        // Definitions for FCM_rev0::FCM_CSR
        constexpr  XDB::REG_ADDR_TYPE FCM_CSR = 0x200;
        constexpr   int  FCM_CSR_N_RSRC = 1;
        constexpr   int  FCM_CSR_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  FCM_CSR_EXCLUDE = "'FV_RNG IRNG FV_MODE GANG'";
        XDB__REG_STRING_TYPE  FCM_CSR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_TMR_BSY = 0x80000000;
        constexpr   int FCM_CSR_TMR_BSY_OFFSET = 31;
        constexpr   int FCM_CSR_TMR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_BW_WE = 0x8000000;
        constexpr   int FCM_CSR_BW_WE_OFFSET = 27;
        constexpr   int FCM_CSR_BW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_BW = 0x7000000;
        constexpr   int FCM_CSR_BW_OFFSET = 24;
        constexpr   int FCM_CSR_BW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_CAL_BYPASS_WE = 0x800000;
        constexpr   int FCM_CSR_CAL_BYPASS_WE_OFFSET = 23;
        constexpr   int FCM_CSR_CAL_BYPASS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_CAL_BYPASS = 0x400000;
        constexpr   int FCM_CSR_CAL_BYPASS_OFFSET = 22;
        constexpr   int FCM_CSR_CAL_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_GANG_WE = 0x200000;
        constexpr   int FCM_CSR_GANG_WE_OFFSET = 21;
        constexpr   int FCM_CSR_GANG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_GANG = 0x180000;
        constexpr   int FCM_CSR_GANG_OFFSET = 19;
        constexpr   int FCM_CSR_GANG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_AMC_WE = 0x40000;
        constexpr   int FCM_CSR_AMC_WE_OFFSET = 18;
        constexpr   int FCM_CSR_AMC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_AMC = 0x20000;
        constexpr   int FCM_CSR_AMC_OFFSET = 17;
        constexpr   int FCM_CSR_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_FV_RNG_WE = 0x10000;
        constexpr   int FCM_CSR_FV_RNG_WE_OFFSET = 16;
        constexpr   int FCM_CSR_FV_RNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_FV_RNG = 0xe000;
        constexpr   int FCM_CSR_FV_RNG_OFFSET = 13;
        constexpr   int FCM_CSR_FV_RNG_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_MVD_RNG_WE = 0x1000;
        constexpr   int FCM_CSR_MVD_RNG_WE_OFFSET = 12;
        constexpr   int FCM_CSR_MVD_RNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_MVD_RNG = 0xc00;
        constexpr   int FCM_CSR_MVD_RNG_OFFSET = 10;
        constexpr   int FCM_CSR_MVD_RNG_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_MV_RNG_WE = 0x200;
        constexpr   int FCM_CSR_MV_RNG_WE_OFFSET = 9;
        constexpr   int FCM_CSR_MV_RNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_MV_RNG = 0x1c0;
        constexpr   int FCM_CSR_MV_RNG_OFFSET = 6;
        constexpr   int FCM_CSR_MV_RNG_RESET = 0x6;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_IRNG_WE = 0x20;
        constexpr   int FCM_CSR_IRNG_WE_OFFSET = 5;
        constexpr   int FCM_CSR_IRNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_IRNG = 0x1c;
        constexpr   int FCM_CSR_IRNG_OFFSET = 2;
        constexpr   int FCM_CSR_IRNG_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_FV_MODE_WE = 0x2;
        constexpr   int FCM_CSR_FV_MODE_WE_OFFSET = 1;
        constexpr   int FCM_CSR_FV_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCM_CSR_FV_MODE = 0x1;
        constexpr   int FCM_CSR_FV_MODE_OFFSET = 0;
        constexpr   int FCM_CSR_FV_MODE_RESET = 0x1;
        // Definitions for FCM_rev0::FV_REF
        constexpr  XDB::REG_ADDR_TYPE FV_REF = 0x204;
        constexpr   int  FV_REF_RTLGEN = 0;
        constexpr   int  FV_REF_N_RSRC = 1;
        constexpr   int  FV_REF_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  FV_REF_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FV_REF_SET_VAL = 0xffff;
        constexpr   int FV_REF_SET_VAL_OFFSET = 0;
        constexpr   int FV_REF_SET_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE FV_REF_SET_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE FV_REF_SET_VAL_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", 0};
        constexpr   double FV_REF_SET_VAL_LSB = 79.3469139e-6;
        constexpr   double FV_REF_SET_VAL_LSB_arr[] = {79.3469139e-6, 158.693828e-6, 317.387655e-6, 793.540558e-6, 1.58708112e-3, 3.17416223e-3};
        // Definitions for FCM_rev0::FI_REF
        constexpr  XDB::REG_ADDR_TYPE FI_REF = 0x208;
        constexpr   int  FI_REF_RTLGEN = 0;
        constexpr   int  FI_REF_N_RSRC = 1;
        constexpr   int  FI_REF_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  FI_REF_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FI_REF_SET_VAL = 0xffff;
        constexpr   int FI_REF_SET_VAL_OFFSET = 0;
        constexpr   int FI_REF_SET_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE FI_REF_SET_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE FI_REF_SET_VAL_RANGE[] = {"I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double FI_REF_SET_VAL_LSB = 16.069356e-12;
        constexpr   double FI_REF_SET_VAL_LSB_arr[] = {16.069356e-12, 160.69352e-12, 1.6069304e-9, 16.068827e-9, 160.64055e-9, 1.6016497e-6, 16.230051e-6};
        // Definitions for FCM_rev0::ICL_REF
        constexpr  XDB::REG_ADDR_TYPE ICL_REF = 0x20c;
        constexpr   int  ICL_REF_N_RSRC = 1;
        constexpr   int  ICL_REF_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  ICL_REF_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE ICL_REF_SNK_WE = 0x40000000;
        constexpr   int ICL_REF_SNK_WE_OFFSET = 30;
        constexpr   int ICL_REF_SNK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ICL_REF_SNK = 0x3fff0000;
        constexpr   int ICL_REF_SNK_OFFSET = 16;
        constexpr   int ICL_REF_SNK_RESET = 0x30d0;
        XDB__REG_STRING_TYPE ICL_REF_SNK_MODE = "Straight";
        XDB__REG_STRING_TYPE ICL_REF_SNK_RANGE[] = {"C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double ICL_REF_SNK_LSB = -40.2872305e-12;
        constexpr   double ICL_REF_SNK_LSB_arr[] = {-40.2872305e-12, -0.40287219e-9, -4.02870989e-9, -40.2859023e-9, -0.4027394e-6, -4.01547081e-6, -40.6901042e-6};
        constexpr   XDB::REG_MASK_TYPE ICL_REF_SRC_WE = 0x4000;
        constexpr   int ICL_REF_SRC_WE_OFFSET = 14;
        constexpr   int ICL_REF_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ICL_REF_SRC = 0x3fff;
        constexpr   int ICL_REF_SRC_OFFSET = 0;
        constexpr   int ICL_REF_SRC_RESET = 0x30d0;
        XDB__REG_STRING_TYPE ICL_REF_SRC_MODE = "Straight";
        XDB__REG_STRING_TYPE ICL_REF_SRC_RANGE[] = {"C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double ICL_REF_SRC_LSB = 40.2872305e-12;
        constexpr   double ICL_REF_SRC_LSB_arr[] = {40.2872305e-12, 0.40287219e-9, 4.02870989e-9, 40.2859023e-9, 0.4027394e-6, 4.01547081e-6, 40.6901042e-6};
        // Definitions for FCM_rev0::VCL_REF
        constexpr  XDB::REG_ADDR_TYPE VCL_REF = 0x210;
        constexpr   int  VCL_REF_N_RSRC = 1;
        constexpr   int  VCL_REF_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  VCL_REF_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE VCL_REF_LO_WE = 0x40000000;
        constexpr   int VCL_REF_LO_WE_OFFSET = 30;
        constexpr   int VCL_REF_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VCL_REF_LO = 0x3fff0000;
        constexpr   int VCL_REF_LO_OFFSET = 16;
        constexpr   int VCL_REF_LO_RESET = 0x1ad;
        XDB__REG_STRING_TYPE VCL_REF_LO_MODE = "Straight";
        XDB__REG_STRING_TYPE VCL_REF_LO_RANGE[] = {"C100V", 0};
        constexpr   double VCL_REF_LO_LSB = -6.424753e-3;
        constexpr   XDB::REG_MASK_TYPE VCL_REF_HI_WE = 0x4000;
        constexpr   int VCL_REF_HI_WE_OFFSET = 14;
        constexpr   int VCL_REF_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VCL_REF_HI = 0x3fff;
        constexpr   int VCL_REF_HI_OFFSET = 0;
        constexpr   int VCL_REF_HI_RESET = 0x1ad;
        XDB__REG_STRING_TYPE VCL_REF_HI_MODE = "Straight";
        XDB__REG_STRING_TYPE VCL_REF_HI_RANGE[] = {"C100V", 0};
        constexpr   double VCL_REF_HI_LSB = 6.424753e-3;
        // Definitions for FCM_rev0::COEFF_CAL
        constexpr  XDB::REG_ADDR_TYPE COEFF_CAL = 0x214;
        constexpr   int  COEFF_CAL_RTLGEN = 0;
        XDB__REG_STRING_TYPE  COEFF_CAL_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE COEFF_CAL_CALDAT = 0x3ffff;
        constexpr   int COEFF_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE COEFF_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE COEFF_CAL_CALDAT_RANGE[] = {"F2p5V", "F5V", "F10V", "F25V", "F50V", "F100V", "I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", "M1P25V", "M2P5V", "M5V", "M10V", "M25V", "M50V", "M100V", "MU3V", "M3V", "M6V", "M500NA", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", "C100V", "C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double COEFF_CAL_CALDAT_LSB = 19.83672847e-6;
        constexpr   double COEFF_CAL_CALDAT_LSB_arr[] = {19.83672847e-6, 39.67345693e-6, 79.34691386e-6, 198.3851395e-6, 396.770279e-6, 793.540558e-6, 4.017339e-12, 40.17338e-12, 401.7326e-12, 4.01720675e-9, 40.1601375e-9, 400.412425e-9, 4.05751275e-6, 12.15935e-6, 24.31870e-6, 48.63739e-6, 97.27478e-6, 242.91371e-6, 485.82741e-6, 971.65483e-6, 12.15934753e-6, 24.31869507e-6, 48.63739014e-6, 4.815583023e-12, 48.15581593e-12, 481.55673e-12, 4.815424258e-9, 48.13994405e-9, 479.974245e-9, 4.863739013e-6, 6.424753e-3, 40.2872305e-12, 0.40287219e-9, 4.02870989e-9, 40.2859023e-9, 0.4027394e-6, 4.01547081e-6, 40.6901042e-6};
        // Definitions for FCM_rev0::COEFF_CAL_P
        constexpr  XDB::REG_ADDR_TYPE COEFF_CAL_P = 0x218;
        constexpr   int  COEFF_CAL_P_N_RSRC = 1;
        constexpr   int  COEFF_CAL_P_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  COEFF_CAL_P_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE COEFF_CAL_P_PTR = 0x1ff;
        constexpr   int COEFF_CAL_P_PTR_OFFSET = 0;
        constexpr   int COEFF_CAL_P_PTR_RESET = 0x0;
        // Definitions for FCM_rev0::FV_COR
        constexpr  XDB::REG_ADDR_TYPE FV_COR = 0x21c;
        constexpr   int  FV_COR_N_RSRC = 1;
        constexpr   int  FV_COR_N_RSRC_PER = 2;
        constexpr   int  FV_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FV_COR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FV_COR_OVF_UNF = 0x80000000;
        constexpr   int FV_COR_OVF_UNF_OFFSET = 31;
        constexpr   int FV_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FV_COR_VAL = 0xffff;
        constexpr   int FV_COR_VAL_OFFSET = 0;
        constexpr   int FV_COR_VAL_RESET = 0x8000;
        XDB__REG_STRING_TYPE FV_COR_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE FV_COR_VAL_RANGE[] = {"F2P5V", "F5V", "F10V", "F25V", "F50V", "F100V", 0};
        constexpr   double FV_COR_VAL_LSB = 79.3469139e-6;
        constexpr   double FV_COR_VAL_LSB_arr[] = {79.3469139e-6, 158.693828e-6, 317.387655e-6, 793.540558e-6, 1.58708112e-3, 3.17416223e-3};
        // Definitions for FCM_rev0::FI_COR
        constexpr  XDB::REG_ADDR_TYPE FI_COR = 0x220;
        constexpr   int  FI_COR_N_RSRC = 1;
        constexpr   int  FI_COR_N_RSRC_PER = 2;
        constexpr   int  FI_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FI_COR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE FI_COR_OVF_UNF = 0x80000000;
        constexpr   int FI_COR_OVF_UNF_OFFSET = 31;
        constexpr   int FI_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FI_COR_VAL = 0xffff;
        constexpr   int FI_COR_VAL_OFFSET = 0;
        constexpr   int FI_COR_VAL_RESET = 0x8000;
        XDB__REG_STRING_TYPE FI_COR_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE FI_COR_VAL_RANGE[] = {"I500NA", "I5UA", "I50UA", "I500UA", "I5MA", "I50MA", "I500MA", 0};
        constexpr   double FI_COR_VAL_LSB = 16.069356e-12;
        constexpr   double FI_COR_VAL_LSB_arr[] = {16.069356e-12, 160.69352e-12, 1.6069304e-9, 16.068827e-9, 160.64055e-9, 1.6016497e-6, 16.230051e-6};
        // Definitions for FCM_rev0::ICL_COR
        constexpr  XDB::REG_ADDR_TYPE ICL_COR = 0x224;
        constexpr   int  ICL_COR_N_RSRC = 1;
        constexpr   int  ICL_COR_N_RSRC_PER = 2;
        constexpr   int  ICL_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  ICL_COR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE ICL_COR_OVF_UNF = 0x80000000;
        constexpr   int ICL_COR_OVF_UNF_OFFSET = 31;
        constexpr   int ICL_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ICL_COR_SNK = 0x3fff0000;
        constexpr   int ICL_COR_SNK_OFFSET = 16;
        constexpr   int ICL_COR_SNK_RESET = 0x30d0;
        XDB__REG_STRING_TYPE ICL_COR_SNK_MODE = "Straight";
        XDB__REG_STRING_TYPE ICL_COR_SNK_RANGE[] = {"C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double ICL_COR_SNK_LSB = -40.2872305e-12;
        constexpr   double ICL_COR_SNK_LSB_arr[] = {-40.2872305e-12, -0.40287219e-9, -4.02870989e-9, -40.2859023e-9, -0.4027394e-6, -4.01547081e-6, -40.6901042e-6};
        constexpr   XDB::REG_MASK_TYPE ICL_COR_SRC = 0x3fff;
        constexpr   int ICL_COR_SRC_OFFSET = 0;
        constexpr   int ICL_COR_SRC_RESET = 0x30d0;
        XDB__REG_STRING_TYPE ICL_COR_SRC_MODE = "Straight";
        XDB__REG_STRING_TYPE ICL_COR_SRC_RANGE[] = {"C500NA", "C5UA", "C50UA", "C500UA", "C5MA", "C50MA", "C500MA", 0};
        constexpr   double ICL_COR_SRC_LSB = 40.2872305e-12;
        constexpr   double ICL_COR_SRC_LSB_arr[] = {40.2872305e-12, 0.40287219e-9, 4.02870989e-9, 40.2859023e-9, 0.4027394e-6, 4.01547081e-6, 40.6901042e-6};
        // Definitions for FCM_rev0::VCL_COR
        constexpr  XDB::REG_ADDR_TYPE VCL_COR = 0x228;
        constexpr   int  VCL_COR_N_RSRC = 1;
        constexpr   int  VCL_COR_N_RSRC_PER = 2;
        constexpr   int  VCL_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  VCL_COR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE VCL_COR_OVF_UNF = 0x80000000;
        constexpr   int VCL_COR_OVF_UNF_OFFSET = 31;
        constexpr   int VCL_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VCL_COR_LO = 0x3fff0000;
        constexpr   int VCL_COR_LO_OFFSET = 16;
        constexpr   int VCL_COR_LO_RESET = 0x1ad;
        XDB__REG_STRING_TYPE VCL_COR_LO_MODE = "Straight";
        XDB__REG_STRING_TYPE VCL_COR_LO_RANGE[] = {"C100V", 0};
        constexpr   double VCL_COR_LO_LSB = -6.424753e-3;
        constexpr   XDB::REG_MASK_TYPE VCL_COR_HI = 0x3fff;
        constexpr   int VCL_COR_HI_OFFSET = 0;
        constexpr   int VCL_COR_HI_RESET = 0x1ad;
        XDB__REG_STRING_TYPE VCL_COR_HI_MODE = "Straight";
        XDB__REG_STRING_TYPE VCL_COR_HI_RANGE[] = {"C100V", 0};
        constexpr   double VCL_COR_HI_LSB = 6.424753e-3;
        // Definitions for FCM_rev0::DIG_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_CSR = 0x22c;
        constexpr   int  DIG_CSR_N_RSRC = 1;
        constexpr   int  DIG_CSR_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_CSR_EXCLUDE = "'ARM EN'";
        XDB__REG_STRING_TYPE  DIG_CSR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_CLR_SAMPLE_CNT = 0x80000000;
        constexpr   int DIG_CSR_CLR_SAMPLE_CNT_OFFSET = 31;
        constexpr   int DIG_CSR_CLR_SAMPLE_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_ARM_WE = 0x40000000;
        constexpr   int DIG_CSR_ARM_WE_OFFSET = 30;
        constexpr   int DIG_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_ARM = 0x20000000;
        constexpr   int DIG_CSR_ARM_OFFSET = 29;
        constexpr   int DIG_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_EN_WE = 0x10000000;
        constexpr   int DIG_CSR_EN_WE_OFFSET = 28;
        constexpr   int DIG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_EN = 0xe000000;
        constexpr   int DIG_CSR_EN_OFFSET = 25;
        constexpr   int DIG_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TR_WE = 0x1000000;
        constexpr   int DIG_CSR_TR_WE_OFFSET = 24;
        constexpr   int DIG_CSR_TR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TRE = 0x800000;
        constexpr   int DIG_CSR_TRE_OFFSET = 23;
        constexpr   int DIG_CSR_TRE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TR = 0x700000;
        constexpr   int DIG_CSR_TR_OFFSET = 20;
        constexpr   int DIG_CSR_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_COUNT_WE = 0x40000;
        constexpr   int DIG_CSR_COUNT_WE_OFFSET = 18;
        constexpr   int DIG_CSR_COUNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_COUNT = 0x3ffff;
        constexpr   int DIG_CSR_COUNT_OFFSET = 0;
        constexpr   int DIG_CSR_COUNT_RESET = 0x1;
        // Definitions for FCM_rev0::DIG_START
        constexpr  XDB::REG_ADDR_TYPE DIG_START = 0x230;
        constexpr   int  DIG_START_N_RSRC = 1;
        constexpr   int  DIG_START_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_START_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_START_DLY = 0x3ffff;
        constexpr   int DIG_START_DLY_OFFSET = 0;
        constexpr   int DIG_START_DLY_RESET = 0x0;
        // Definitions for FCM_rev0::DIG_STEP
        constexpr  XDB::REG_ADDR_TYPE DIG_STEP = 0x234;
        constexpr   int  DIG_STEP_N_RSRC = 1;
        constexpr   int  DIG_STEP_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_STEP_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_STEP_WE = 0x800000;
        constexpr   int DIG_STEP_STEP_WE_OFFSET = 23;
        constexpr   int DIG_STEP_STEP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_STEP = 0x400000;
        constexpr   int DIG_STEP_STEP_OFFSET = 22;
        constexpr   int DIG_STEP_STEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_DLY_WE = 0x200000;
        constexpr   int DIG_STEP_DLY_WE_OFFSET = 21;
        constexpr   int DIG_STEP_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_DLY = 0x1fffff;
        constexpr   int DIG_STEP_DLY_OFFSET = 0;
        constexpr   int DIG_STEP_DLY_RESET = 0x0;
        // Definitions for FCM_rev0::DIG_AVG
        constexpr  XDB::REG_ADDR_TYPE DIG_AVG = 0x238;
        constexpr   int  DIG_AVG_N_RSRC = 1;
        constexpr   int  DIG_AVG_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_AVG_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_AVG_COUNT = 0xfff;
        constexpr   int DIG_AVG_COUNT_OFFSET = 0;
        constexpr   int DIG_AVG_COUNT_RESET = 0x0;
        // Definitions for FCM_rev0::DIG_MV_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_MV_DATA = 0x23c;
        constexpr   int  DIG_MV_DATA_N_RSRC = 1;
        constexpr   int  DIG_MV_DATA_N_RSRC_PER = 2;
        constexpr   int  DIG_MV_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MV_DATA_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_OVF_UNF = 0x80000000;
        constexpr   int DIG_MV_DATA_OVF_UNF_OFFSET = 31;
        constexpr   int DIG_MV_DATA_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_DATA = 0x7fffffff;
        constexpr   int DIG_MV_DATA_DATA_OFFSET = 0;
        constexpr   int DIG_MV_DATA_DATA_RESET = 0x0;
        XDB__REG_STRING_TYPE DIG_MV_DATA_DATA_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DIG_MV_DATA_DATA_RANGE[] = {"M1P25V", "M2P5V", "M5V", "M10V", "M25V", "M50V", "M100V", "MU3V", "M3V", "M6V", 0};
        constexpr   double DIG_MV_DATA_DATA_LSB = 48.63739014e-6;
        constexpr   double DIG_MV_DATA_DATA_LSB_arr[] = {48.63739014e-6, 97.27478027e-6, 194.54956055e-6, 389.09912109e-6, 971.65482768e-6, 1.94330965535e-3, 3.88661931070e-3, 12.15934753e-6, 24.31869507e-6, 48.63739014e-6};
        // Definitions for FCM_rev0::DIG_MI_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_MI_DATA = 0x240;
        constexpr   int  DIG_MI_DATA_N_RSRC = 1;
        constexpr   int  DIG_MI_DATA_N_RSRC_PER = 2;
        constexpr   int  DIG_MI_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MI_DATA_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_OVF_UNF = 0x80000000;
        constexpr   int DIG_MI_DATA_OVF_UNF_OFFSET = 31;
        constexpr   int DIG_MI_DATA_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_DATA = 0x7fffffff;
        constexpr   int DIG_MI_DATA_DATA_OFFSET = 0;
        constexpr   int DIG_MI_DATA_DATA_RESET = 0x0;
        XDB__REG_STRING_TYPE DIG_MI_DATA_DATA_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DIG_MI_DATA_DATA_RANGE[] = {"M500NA", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", 0};
        constexpr   double DIG_MI_DATA_DATA_LSB = 19.26233209e-12;
        constexpr   double DIG_MI_DATA_DATA_LSB_arr[] = {19.26233209e-12, 192.623263726e-12, 1.92622692e-9, 19.26169703e-9, 192.55977619e-9, 1.91989698e-6, 19.45495605e-6};
        // Definitions for FCM_rev0::SAMPLE_CNT
        constexpr  XDB::REG_ADDR_TYPE SAMPLE_CNT = 0x244;
        constexpr   int  SAMPLE_CNT_N_RSRC = 1;
        constexpr   int  SAMPLE_CNT_N_RSRC_PER = 2;
        constexpr   int  SAMPLE_CNT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  SAMPLE_CNT_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE SAMPLE_CNT_DIG_TR_ERR = 0xc0000000;
        constexpr   int SAMPLE_CNT_DIG_TR_ERR_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE SAMPLE_CNT_VAL = 0x7ffff;
        constexpr   int SAMPLE_CNT_VAL_OFFSET = 0;
        constexpr   int SAMPLE_CNT_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DIG_ID
        constexpr  XDB::REG_ADDR_TYPE DIG_ID = 0x248;
        constexpr   int  DIG_ID_N_RSRC = 1;
        constexpr   int  DIG_ID_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DIG_ID_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DIG_ID_ID = 0xfffff;
        constexpr   int DIG_ID_ID_OFFSET = 0;
        constexpr   int DIG_ID_ID_RESET = 0x0;
        // Definitions for FCM_rev0::ACT_SETTLE
        constexpr  XDB::REG_ADDR_TYPE ACT_SETTLE = 0x24c;
        constexpr   int  ACT_SETTLE_N_RSRC = 1;
        constexpr   int  ACT_SETTLE_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  ACT_SETTLE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE ACT_SETTLE_TIMEOUT = 0x80000000;
        constexpr   int ACT_SETTLE_TIMEOUT_OFFSET = 31;
        constexpr   int ACT_SETTLE_TIMEOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ACT_SETTLE_VAL = 0x3fff;
        constexpr   int ACT_SETTLE_VAL_OFFSET = 0;
        constexpr   int ACT_SETTLE_VAL_RESET = 0x14;
        // Definitions for FCM_rev0::SETTLE_CTL
        constexpr  XDB::REG_ADDR_TYPE SETTLE_CTL = 0x250;
        constexpr   int  SETTLE_CTL_N_RSRC = 1;
        constexpr   int  SETTLE_CTL_N_RSRC_PER = 2;
        constexpr   int  SETTLE_CTL_RTLGEN = 0;
        XDB__REG_STRING_TYPE  SETTLE_CTL_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_EN_WE = 0x80000000;
        constexpr   int SETTLE_CTL_CAPTURE_EN_WE_OFFSET = 31;
        constexpr   int SETTLE_CTL_CAPTURE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_EN = 0x40000000;
        constexpr   int SETTLE_CTL_CAPTURE_EN_OFFSET = 30;
        constexpr   int SETTLE_CTL_CAPTURE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_RANGE_ERR = 0x2000;
        constexpr   int SETTLE_CTL_RANGE_ERR_OFFSET = 13;
        constexpr   int SETTLE_CTL_RANGE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_NWPS = 0x1ffe;
        constexpr   int SETTLE_CTL_NWPS_OFFSET = 1;
        constexpr   int SETTLE_CTL_NWPS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_COMPLETE = 0x1;
        constexpr   int SETTLE_CTL_CAPTURE_COMPLETE_OFFSET = 0;
        constexpr   int SETTLE_CTL_CAPTURE_COMPLETE_RESET = 0x0;
        // Definitions for FCM_rev0::INT_DISCON_CTL
        constexpr  XDB::REG_ADDR_TYPE INT_DISCON_CTL = 0x254;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_FV_RNG_TMR_WE = 0x100000;
        constexpr   int INT_DISCON_CTL_FV_RNG_TMR_WE_OFFSET = 20;
        constexpr   int INT_DISCON_CTL_FV_RNG_TMR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_FV_RNG_TMR = 0xfc000;
        constexpr   int INT_DISCON_CTL_FV_RNG_TMR_OFFSET = 14;
        constexpr   int INT_DISCON_CTL_FV_RNG_TMR_RESET = 0x18;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_FV_MODE_TMR_WE = 0x2000;
        constexpr   int INT_DISCON_CTL_FV_MODE_TMR_WE_OFFSET = 13;
        constexpr   int INT_DISCON_CTL_FV_MODE_TMR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_FV_MODE_TMR = 0x1f80;
        constexpr   int INT_DISCON_CTL_FV_MODE_TMR_OFFSET = 7;
        constexpr   int INT_DISCON_CTL_FV_MODE_TMR_RESET = 0x18;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_IRNG_TMR_WE = 0x40;
        constexpr   int INT_DISCON_CTL_IRNG_TMR_WE_OFFSET = 6;
        constexpr   int INT_DISCON_CTL_IRNG_TMR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INT_DISCON_CTL_IRNG_TMR = 0x3f;
        constexpr   int INT_DISCON_CTL_IRNG_TMR_OFFSET = 0;
        constexpr   int INT_DISCON_CTL_IRNG_TMR_RESET = 0x7;
        // Definitions for FCM_rev0::DBG_SETTLE_MODE_ERR
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE_MODE_ERR = 0x2d4;
        constexpr   int  DBG_SETTLE_MODE_ERR_N_RSRC = 1;
        constexpr   int  DBG_SETTLE_MODE_ERR_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_SETTLE_MODE_ERR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_MODE_ERR_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_MODE_ERR_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_MODE_ERR_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::TM_CMPH
        constexpr  XDB::REG_ADDR_TYPE TM_CMPH = 0x258;
        constexpr   int  TM_CMPH_N_RSRC = 1;
        constexpr   int  TM_CMPH_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  TM_CMPH_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_MVMI_WE = 0x40000;
        constexpr   int TM_CMPH_MVMI_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_MVMI = 0x20000;
        constexpr   int TM_CMPH_MVMI_OFFSET = 17;
        constexpr   int TM_CMPH_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_VAL_WE = 0x10000;
        constexpr   int TM_CMPH_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_VAL = 0xffff;
        constexpr   int TM_CMPH_VAL_OFFSET = 0;
        constexpr   int TM_CMPH_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE TM_CMPH_VAL_MODE = "2s-comp";
        XDB__REG_STRING_TYPE TM_CMPH_VAL_RANGE[] = {"M1P25V", "M2P5V", "M5V", "M10V", "M25V", "M50V", "M100V M500NA", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", 0};
        constexpr   double TM_CMPH_VAL_LSB = 48.63739014e-6;
        constexpr   double TM_CMPH_VAL_LSB_arr[] = {48.63739014e-6, 97.27478027e-6, 194.54956055e-6, 389.09912109e-6, 971.65482768e-6, 1.94330965535e-3, 3.88661931070e-3, 19.26233209e-12, 192.623263726e-12, 1.92622692e-9, 19.26169703e-9, 192.55977619e-9, 1.91989698e-6, 19.45495605e-6};
        // Definitions for FCM_rev0::TM_CMPL
        constexpr  XDB::REG_ADDR_TYPE TM_CMPL = 0x25c;
        constexpr   int  TM_CMPL_N_RSRC = 1;
        constexpr   int  TM_CMPL_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  TM_CMPL_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_MVMI_WE = 0x40000;
        constexpr   int TM_CMPL_MVMI_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_MVMI = 0x20000;
        constexpr   int TM_CMPL_MVMI_OFFSET = 17;
        constexpr   int TM_CMPL_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_VAL_WE = 0x10000;
        constexpr   int TM_CMPL_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_VAL = 0xffff;
        constexpr   int TM_CMPL_VAL_OFFSET = 0;
        constexpr   int TM_CMPL_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE TM_CMPL_VAL_MODE = "2s-comp";
        XDB__REG_STRING_TYPE TM_CMPL_VAL_RANGE[] = {"M1P25V", "M2P5V", "M5V", "M10V", "M25V", "M50V", "M100V M500NA", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", 0};
        constexpr   double TM_CMPL_VAL_LSB = 48.63739014e-6;
        constexpr   double TM_CMPL_VAL_LSB_arr[] = {48.63739014e-6, 97.27478027e-6, 194.54956055e-6, 389.09912109e-6, 971.65482768e-6, 1.94330965535e-3, 3.88661931070e-3, 19.26233209e-12, 192.623263726e-12, 1.92622692e-9, 19.26169703e-9, 192.55977619e-9, 1.91989698e-6, 19.45495605e-6};
        // Definitions for FCM_rev0::DBG_SETTLE_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE_PREV = 0x2cc;
        constexpr   int  DBG_SETTLE_PREV_N_RSRC = 1;
        constexpr   int  DBG_SETTLE_PREV_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_SETTLE_PREV_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_PREV_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_PREV_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_PREV_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_PULSE
        constexpr  XDB::REG_ADDR_TYPE DBG_PULSE = 0x2d0;
        constexpr   int  DBG_PULSE_N_RSRC = 1;
        constexpr   int  DBG_PULSE_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_PULSE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_PULSE_VAL = 0xffffffff;
        constexpr   int DBG_PULSE_VAL_OFFSET = 0;
        constexpr   int DBG_PULSE_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_SETTLE
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE = 0x2d8;
        constexpr   int  DBG_SETTLE_N_RSRC = 1;
        constexpr   int  DBG_SETTLE_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_SETTLE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_MEAS_UNF_OVF
        constexpr  XDB::REG_ADDR_TYPE DBG_MEAS_UNF_OVF = 0x2dc;
        constexpr   int  DBG_MEAS_UNF_OVF_N_RSRC = 1;
        constexpr   int  DBG_MEAS_UNF_OVF_N_RSRC_PER = 2;
        constexpr   int  DBG_MEAS_UNF_OVF_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_MEAS_UNF_OVF_RESOURCES = "0,2-31";
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_COUNT = 0xffff0000;
        constexpr   int DBG_MEAS_UNF_OVF_COUNT_OFFSET = 16;
        constexpr   int DBG_MEAS_UNF_OVF_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_PER_SAMPLE_WE = 0x8000;
        constexpr   int DBG_MEAS_UNF_OVF_PER_SAMPLE_WE_OFFSET = 15;
        constexpr   int DBG_MEAS_UNF_OVF_PER_SAMPLE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_PER_SAMPLE = 0x4000;
        constexpr   int DBG_MEAS_UNF_OVF_PER_SAMPLE_OFFSET = 14;
        constexpr   int DBG_MEAS_UNF_OVF_PER_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_MVD_STAT = 0xfc0;
        constexpr   int DBG_MEAS_UNF_OVF_MVD_STAT_OFFSET = 6;
        constexpr   int DBG_MEAS_UNF_OVF_MVD_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_MI_STAT = 0x38;
        constexpr   int DBG_MEAS_UNF_OVF_MI_STAT_OFFSET = 3;
        constexpr   int DBG_MEAS_UNF_OVF_MI_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MEAS_UNF_OVF_MV_STAT = 0x7;
        constexpr   int DBG_MEAS_UNF_OVF_MV_STAT_OFFSET = 0;
        constexpr   int DBG_MEAS_UNF_OVF_MV_STAT_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_MVD_DATA
        constexpr  XDB::REG_ADDR_TYPE DBG_MVD_DATA = 0x2e0;
        constexpr   int  DBG_MVD_DATA_N_RSRC = 1;
        constexpr   int  DBG_MVD_DATA_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_MVD_DATA_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_DATA_VALID = 0x80000000;
        constexpr   int DBG_MVD_DATA_VALID_OFFSET = 31;
        constexpr   int DBG_MVD_DATA_VALID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_DATA_DATA = 0x3ffff;
        constexpr   int DBG_MVD_DATA_DATA_OFFSET = 0;
        constexpr   int DBG_MVD_DATA_DATA_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_SCRATCH
        constexpr  XDB::REG_ADDR_TYPE DBG_SCRATCH = 0x2e4;
        constexpr   int  DBG_SCRATCH_N_RSRC = 1;
        constexpr   int  DBG_SCRATCH_N_RSRC_PER = 2;
        constexpr   int  DBG_SCRATCH_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_SCRATCH_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_SCRATCH_VAL = 0xffffffff;
        constexpr   int DBG_SCRATCH_VAL_OFFSET = 0;
        constexpr   int DBG_SCRATCH_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_PEND_RANGE
        constexpr  XDB::REG_ADDR_TYPE DBG_PEND_RANGE = 0x2e8;
        constexpr   int  DBG_PEND_RANGE_N_RSRC = 1;
        constexpr   int  DBG_PEND_RANGE_N_RSRC_PER = 2;
        constexpr   int  DBG_PEND_RANGE_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_PEND_RANGE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_RNG_BUSY = 0x80000000;
        constexpr   int DBG_PEND_RANGE_RNG_BUSY_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_FV_RNG_PEND = 0x80;
        constexpr   int DBG_PEND_RANGE_FV_RNG_PEND_OFFSET = 7;
        constexpr   int DBG_PEND_RANGE_FV_RNG_PEND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_FV_RNG = 0x70;
        constexpr   int DBG_PEND_RANGE_FV_RNG_OFFSET = 4;
        constexpr   int DBG_PEND_RANGE_FV_RNG_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_IRNG_PEND = 0x8;
        constexpr   int DBG_PEND_RANGE_IRNG_PEND_OFFSET = 3;
        constexpr   int DBG_PEND_RANGE_IRNG_PEND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PEND_RANGE_IRNG = 0x7;
        constexpr   int DBG_PEND_RANGE_IRNG_OFFSET = 0;
        constexpr   int DBG_PEND_RANGE_IRNG_RESET = 0x4;
        // Definitions for FCM_rev0::DBG_POWER_CHK
        constexpr  XDB::REG_ADDR_TYPE DBG_POWER_CHK = 0x2ec;
        constexpr   int  DBG_POWER_CHK_N_RSRC = 1;
        constexpr   int  DBG_POWER_CHK_N_RSRC_PER = 2;
        XDB__REG_STRING_TYPE  DBG_POWER_CHK_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_OVERPOWER = 0x80000000;
        constexpr   int DBG_POWER_CHK_OVERPOWER_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_CHECK2_FAIL = 0x40000000;
        constexpr   int DBG_POWER_CHK_CHECK2_FAIL_OFFSET = 30;
        constexpr   int DBG_POWER_CHK_CHECK2_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_CHECK1_FAIL = 0x20000000;
        constexpr   int DBG_POWER_CHK_CHECK1_FAIL_OFFSET = 29;
        constexpr   int DBG_POWER_CHK_CHECK1_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_OVERCURRENT = 0x10000000;
        constexpr   int DBG_POWER_CHK_OVERCURRENT_OFFSET = 28;
        constexpr   int DBG_POWER_CHK_OVERCURRENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_CHK2_POWER = 0xfffc000;
        constexpr   int DBG_POWER_CHK_CHK2_POWER_OFFSET = 14;
        constexpr   int DBG_POWER_CHK_CHK2_POWER_RESET = 0x0;
        constexpr   double DBG_POWER_CHK_CHK2_POWER_LSB = 2.1654e-3;
        constexpr   XDB::REG_MASK_TYPE DBG_POWER_CHK_CHK1_POWER = 0x3fff;
        constexpr   int DBG_POWER_CHK_CHK1_POWER_OFFSET = 0;
        constexpr   int DBG_POWER_CHK_CHK1_POWER_RESET = 0x0;
        constexpr   double DBG_POWER_CHK_CHK1_POWER_LSB = 2.1654e-3;
        // Definitions for FCM_rev0::DBG_CHAN_SE
        constexpr  XDB::REG_ADDR_TYPE DBG_CHAN_SE = 0x2f0;
        constexpr   int  DBG_CHAN_SE_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_CHAN_SE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_BUSY = 0x80000000;
        constexpr   int DBG_CHAN_SE_BUSY_OFFSET = 31;
        constexpr   int DBG_CHAN_SE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_WE = 0x10000000;
        constexpr   int DBG_CHAN_SE_CLP_WE_OFFSET = 28;
        constexpr   int DBG_CHAN_SE_CLP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_PI = 0x8000000;
        constexpr   int DBG_CHAN_SE_CLP_PI_OFFSET = 27;
        constexpr   int DBG_CHAN_SE_CLP_PI_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_PV = 0x4000000;
        constexpr   int DBG_CHAN_SE_CLP_PV_OFFSET = 26;
        constexpr   int DBG_CHAN_SE_CLP_PV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_NI = 0x2000000;
        constexpr   int DBG_CHAN_SE_CLP_NI_OFFSET = 25;
        constexpr   int DBG_CHAN_SE_CLP_NI_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_CLP_NV = 0x1000000;
        constexpr   int DBG_CHAN_SE_CLP_NV_OFFSET = 24;
        constexpr   int DBG_CHAN_SE_CLP_NV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_BW_SEL_WE = 0x800000;
        constexpr   int DBG_CHAN_SE_BW_SEL_WE_OFFSET = 23;
        constexpr   int DBG_CHAN_SE_BW_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_BW_SEL = 0x700000;
        constexpr   int DBG_CHAN_SE_BW_SEL_OFFSET = 20;
        constexpr   int DBG_CHAN_SE_BW_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FORCE_WE = 0x80000;
        constexpr   int DBG_CHAN_SE_FORCE_WE_OFFSET = 19;
        constexpr   int DBG_CHAN_SE_FORCE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FI = 0x40000;
        constexpr   int DBG_CHAN_SE_FI_OFFSET = 18;
        constexpr   int DBG_CHAN_SE_FI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FMODE = 0x30000;
        constexpr   int DBG_CHAN_SE_FMODE_OFFSET = 16;
        constexpr   int DBG_CHAN_SE_FMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_MV_DIV_WE = 0x8000;
        constexpr   int DBG_CHAN_SE_MV_DIV_WE_OFFSET = 15;
        constexpr   int DBG_CHAN_SE_MV_DIV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_MV_DIV = 0x4000;
        constexpr   int DBG_CHAN_SE_MV_DIV_OFFSET = 14;
        constexpr   int DBG_CHAN_SE_MV_DIV_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FV_WE = 0x2000;
        constexpr   int DBG_CHAN_SE_FV_WE_OFFSET = 13;
        constexpr   int DBG_CHAN_SE_FV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_FV = 0x1000;
        constexpr   int DBG_CHAN_SE_FV_OFFSET = 12;
        constexpr   int DBG_CHAN_SE_FV_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_KELVIN_WE = 0x800;
        constexpr   int DBG_CHAN_SE_KELVIN_WE_OFFSET = 11;
        constexpr   int DBG_CHAN_SE_KELVIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_LS_GND_L = 0x400;
        constexpr   int DBG_CHAN_SE_LS_GND_L_OFFSET = 10;
        constexpr   int DBG_CHAN_SE_LS_GND_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_HS_LCL = 0x200;
        constexpr   int DBG_CHAN_SE_HS_LCL_OFFSET = 9;
        constexpr   int DBG_CHAN_SE_HS_LCL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_HS_LS_L = 0x100;
        constexpr   int DBG_CHAN_SE_HS_LS_L_OFFSET = 8;
        constexpr   int DBG_CHAN_SE_HS_LS_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_PDWN_WE = 0x80;
        constexpr   int DBG_CHAN_SE_PDWN_WE_OFFSET = 7;
        constexpr   int DBG_CHAN_SE_PDWN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_PDWN = 0x40;
        constexpr   int DBG_CHAN_SE_PDWN_OFFSET = 6;
        constexpr   int DBG_CHAN_SE_PDWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_AMMETER_COMP_WE = 0x20;
        constexpr   int DBG_CHAN_SE_AMMETER_COMP_WE_OFFSET = 5;
        constexpr   int DBG_CHAN_SE_AMMETER_COMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_AMMETER_COMP = 0x10;
        constexpr   int DBG_CHAN_SE_AMMETER_COMP_OFFSET = 4;
        constexpr   int DBG_CHAN_SE_AMMETER_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_VRNG_WE = 0x8;
        constexpr   int DBG_CHAN_SE_VRNG_WE_OFFSET = 3;
        constexpr   int DBG_CHAN_SE_VRNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_VRNG = 0x7;
        constexpr   int DBG_CHAN_SE_VRNG_OFFSET = 0;
        constexpr   int DBG_CHAN_SE_VRNG_RESET = 0x6;
        // Definitions for FCM_rev0::DBG_CHAN_SE_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_CHAN_SE_PREV = 0x2f4;
        constexpr   int  DBG_CHAN_SE_PREV_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_PREV_VAL = 0x3ff;
        constexpr   int DBG_CHAN_SE_PREV_VAL_OFFSET = 0;
        constexpr   int DBG_CHAN_SE_PREV_VAL_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_CHAN_SE_PREV_P
        constexpr  XDB::REG_ADDR_TYPE DBG_CHAN_SE_PREV_P = 0x2f8;
        constexpr   XDB::REG_MASK_TYPE DBG_CHAN_SE_PREV_P_PTR = 0x3f;
        constexpr   int DBG_CHAN_SE_PREV_P_PTR_OFFSET = 0;
        constexpr   int DBG_CHAN_SE_PREV_P_PTR_RESET = 0x0;
        // Definitions for FCM_rev0::DBG_PA_RNG
        constexpr  XDB::REG_ADDR_TYPE DBG_PA_RNG = 0x2fc;
        constexpr   int  DBG_PA_RNG_N_RSRC = 1;
        constexpr   int  DBG_PA_RNG_N_RSRC_PER = 2;
        constexpr   int  DBG_PA_RNG_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_PA_RNG_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_RNG_BUSY = 0x80000000;
        constexpr   int DBG_PA_RNG_RNG_BUSY_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_PA_OCFLG_L = 0x40;
        constexpr   int DBG_PA_RNG_PA_OCFLG_L_OFFSET = 6;
        constexpr   int DBG_PA_RNG_PA_OCFLG_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_FV_HRNG_WE = 0x20;
        constexpr   int DBG_PA_RNG_FV_HRNG_WE_OFFSET = 5;
        constexpr   int DBG_PA_RNG_FV_HRNG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_FV_HRNG = 0x10;
        constexpr   int DBG_PA_RNG_FV_HRNG_OFFSET = 4;
        constexpr   int DBG_PA_RNG_FV_HRNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_IRANGE_WE = 0x8;
        constexpr   int DBG_PA_RNG_IRANGE_WE_OFFSET = 3;
        constexpr   int DBG_PA_RNG_IRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PA_RNG_IRANGE = 0x7;
        constexpr   int DBG_PA_RNG_IRANGE_OFFSET = 0;
        constexpr   int DBG_PA_RNG_IRANGE_RESET = 0x7;
      // End Module FCM
      // Begin Module RAIL
        // Definitions for RAIL_rev0::RAIL_CSR
        constexpr  XDB::REG_ADDR_TYPE RAIL_CSR = 0x300;
        XDB__REG_STRING_TYPE  RAIL_CSR_EXCLUDE = "'HVAUTHZD_ERR1 HVAUTHZD_ERR2 HVAUTHZD_ERR3 HVAUTHZD_ERR4'";
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_HVAUTHZD_ERR4 = 0x800;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR4_OFFSET = 11;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_HVAUTHZD_ERR3 = 0x400;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR3_OFFSET = 10;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_HVAUTHZD_ERR2 = 0x200;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR2_OFFSET = 9;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_HVAUTHZD_ERR1 = 0x100;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR1_OFFSET = 8;
        constexpr   int RAIL_CSR_HVAUTHZD_ERR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_RAIL_CAL_EN_WE = 0x80;
        constexpr   int RAIL_CSR_RAIL_CAL_EN_WE_OFFSET = 7;
        constexpr   int RAIL_CSR_RAIL_CAL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_RAIL_CAL_EN = 0x40;
        constexpr   int RAIL_CSR_RAIL_CAL_EN_OFFSET = 6;
        constexpr   int RAIL_CSR_RAIL_CAL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_RAIL_SETTLE_BSY = 0x20;
        constexpr   int RAIL_CSR_RAIL_SETTLE_BSY_OFFSET = 5;
        constexpr   int RAIL_CSR_RAIL_SETTLE_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_SLOW_SPI_WE = 0x10;
        constexpr   int RAIL_CSR_SLOW_SPI_WE_OFFSET = 4;
        constexpr   int RAIL_CSR_SLOW_SPI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_SLOW_SPI = 0x8;
        constexpr   int RAIL_CSR_SLOW_SPI_OFFSET = 3;
        constexpr   int RAIL_CSR_SLOW_SPI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_BYPASS_WE = 0x4;
        constexpr   int RAIL_CSR_BYPASS_WE_OFFSET = 2;
        constexpr   int RAIL_CSR_BYPASS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_BYPASS = 0x2;
        constexpr   int RAIL_CSR_BYPASS_OFFSET = 1;
        constexpr   int RAIL_CSR_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_CSR_RAIL_BSY = 0x1;
        constexpr   int RAIL_CSR_RAIL_BSY_OFFSET = 0;
        constexpr   int RAIL_CSR_RAIL_BSY_RESET = 0x0;
        // Definitions for RAIL_rev0::RAIL_REF
        constexpr  XDB::REG_ADDR_TYPE RAIL_REF = 0x304;
        constexpr   int  RAIL_REF_RTLGEN = 0;
        XDB__REG_STRING_TYPE  RAIL_REF_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_EN100_WE = 0x80000000;
        constexpr   int RAIL_REF_EN100_WE_OFFSET = 31;
        constexpr   int RAIL_REF_EN100_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_EN100 = 0x40000000;
        constexpr   int RAIL_REF_EN100_OFFSET = 30;
        constexpr   int RAIL_REF_EN100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_POS_WE = 0x20000000;
        constexpr   int RAIL_REF_POS_WE_OFFSET = 29;
        constexpr   int RAIL_REF_POS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_POS = 0x1fff8000;
        constexpr   int RAIL_REF_POS_OFFSET = 15;
        constexpr   int RAIL_REF_POS_RESET = 0x1706;
        constexpr   double RAIL_REF_POS_LSB = 4.071605e-3;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_NEG_WE = 0x4000;
        constexpr   int RAIL_REF_NEG_WE_OFFSET = 14;
        constexpr   int RAIL_REF_NEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_REF_NEG = 0x3fff;
        constexpr   int RAIL_REF_NEG_OFFSET = 0;
        constexpr   int RAIL_REF_NEG_RESET = 0x316d;
        constexpr   double RAIL_REF_NEG_LSB = -3.976652e-3;
        // Definitions for RAIL_rev0::RAIL_COR
        constexpr  XDB::REG_ADDR_TYPE RAIL_COR = 0x308;
        constexpr   int  RAIL_COR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  RAIL_COR_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE RAIL_COR_OVF_UNF = 0x80000000;
        constexpr   int RAIL_COR_OVF_UNF_OFFSET = 31;
        constexpr   int RAIL_COR_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_COR_POS = 0x3fff0000;
        constexpr   int RAIL_COR_POS_OFFSET = 16;
        constexpr   int RAIL_COR_POS_RESET = 0x1935;
        constexpr   double RAIL_COR_POS_LSB = 4.071605e-3;
        constexpr   XDB::REG_MASK_TYPE RAIL_COR_NEG = 0x3fff;
        constexpr   int RAIL_COR_NEG_OFFSET = 0;
        constexpr   int RAIL_COR_NEG_RESET = 0x0;
        constexpr   double RAIL_COR_NEG_LSB = -3.976652e-3;
        // Definitions for RAIL_rev0::RAIL_POS_COEFF
        constexpr  XDB::REG_ADDR_TYPE RAIL_POS_COEFF = 0x30c;
        XDB__REG_STRING_TYPE  RAIL_POS_COEFF_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE RAIL_POS_COEFF_GAIN_WE = 0x80000000;
        constexpr   int RAIL_POS_COEFF_GAIN_WE_OFFSET = 31;
        constexpr   int RAIL_POS_COEFF_GAIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_POS_COEFF_GAIN = 0x7fff8000;
        constexpr   int RAIL_POS_COEFF_GAIN_OFFSET = 15;
        constexpr   int RAIL_POS_COEFF_GAIN_RESET = 0xc000;
        constexpr   XDB::REG_MASK_TYPE RAIL_POS_COEFF_OFFSET_WE = 0x4000;
        constexpr   int RAIL_POS_COEFF_OFFSET_WE_OFFSET = 14;
        constexpr   int RAIL_POS_COEFF_OFFSET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_POS_COEFF_OFFSET = 0x3fff;
        constexpr   int RAIL_POS_COEFF_OFFSET_OFFSET = 0;
        constexpr   int RAIL_POS_COEFF_OFFSET_RESET = 0x303b;
        // Definitions for RAIL_rev0::RAIL_NEG_COEFF
        constexpr  XDB::REG_ADDR_TYPE RAIL_NEG_COEFF = 0x310;
        XDB__REG_STRING_TYPE  RAIL_NEG_COEFF_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE RAIL_NEG_COEFF_GAIN_WE = 0x80000000;
        constexpr   int RAIL_NEG_COEFF_GAIN_WE_OFFSET = 31;
        constexpr   int RAIL_NEG_COEFF_GAIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_NEG_COEFF_GAIN = 0x7fff8000;
        constexpr   int RAIL_NEG_COEFF_GAIN_OFFSET = 15;
        constexpr   int RAIL_NEG_COEFF_GAIN_RESET = 0xc000;
        constexpr   XDB::REG_MASK_TYPE RAIL_NEG_COEFF_OFFSET_WE = 0x4000;
        constexpr   int RAIL_NEG_COEFF_OFFSET_WE_OFFSET = 14;
        constexpr   int RAIL_NEG_COEFF_OFFSET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_NEG_COEFF_OFFSET = 0x3fff;
        constexpr   int RAIL_NEG_COEFF_OFFSET_OFFSET = 0;
        constexpr   int RAIL_NEG_COEFF_OFFSET_RESET = 0x316d;
        // Definitions for RAIL_rev0::RAIL_TIMERS
        constexpr  XDB::REG_ADDR_TYPE RAIL_TIMERS = 0x314;
        constexpr   XDB::REG_MASK_TYPE RAIL_TIMERS_RAMP_WE = 0x200000;
        constexpr   int RAIL_TIMERS_RAMP_WE_OFFSET = 21;
        constexpr   int RAIL_TIMERS_RAMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_TIMERS_RAMP = 0x1ffc00;
        constexpr   int RAIL_TIMERS_RAMP_OFFSET = 10;
        constexpr   int RAIL_TIMERS_RAMP_RESET = 0x1ff;
        constexpr   XDB::REG_MASK_TYPE RAIL_TIMERS_HOLDOFF_WE = 0x200;
        constexpr   int RAIL_TIMERS_HOLDOFF_WE_OFFSET = 9;
        constexpr   int RAIL_TIMERS_HOLDOFF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_TIMERS_HOLDOFF = 0x1ff;
        constexpr   int RAIL_TIMERS_HOLDOFF_OFFSET = 0;
        constexpr   int RAIL_TIMERS_HOLDOFF_RESET = 0x0;
        // Definitions for RAIL_rev0::CH_MAX
        constexpr  XDB::REG_ADDR_TYPE CH_MAX = 0x318;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_FIXED_RAIL_WE = 0x80000000;
        constexpr   int CH_MAX_FIXED_RAIL_WE_OFFSET = 31;
        constexpr   int CH_MAX_FIXED_RAIL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_FIXED_RAIL = 0x40000000;
        constexpr   int CH_MAX_FIXED_RAIL_OFFSET = 30;
        constexpr   int CH_MAX_FIXED_RAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_EN100_AMP = 0xfff0000;
        constexpr   int CH_MAX_EN100_AMP_OFFSET = 16;
        constexpr   int CH_MAX_EN100_AMP_RESET = 0x57f;
        constexpr   double CH_MAX_EN100_AMP_LSB = 16.230051e-6;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_POWER_WE = 0x1000;
        constexpr   int CH_MAX_POWER_WE_OFFSET = 12;
        constexpr   int CH_MAX_POWER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MAX_POWER = 0xfff;
        constexpr   int CH_MAX_POWER_OFFSET = 0;
        constexpr   int CH_MAX_POWER_RESET = 0x650;
        constexpr   double CH_MAX_POWER_LSB = 2.1654e-3;
        // Definitions for RAIL_rev0::RAIL_IQ
        constexpr  XDB::REG_ADDR_TYPE RAIL_IQ = 0x31c;
        constexpr   XDB::REG_MASK_TYPE RAIL_IQ_IQ2_WE = 0x4000000;
        constexpr   int RAIL_IQ_IQ2_WE_OFFSET = 26;
        constexpr   int RAIL_IQ_IQ2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_IQ_IQ2 = 0x3ff0000;
        constexpr   int RAIL_IQ_IQ2_OFFSET = 16;
        constexpr   int RAIL_IQ_IQ2_RESET = 0xfb;
        constexpr   double RAIL_IQ_IQ2_LSB = 16.230051e-6;
        constexpr   XDB::REG_MASK_TYPE RAIL_IQ_IQ1_WE = 0x400;
        constexpr   int RAIL_IQ_IQ1_WE_OFFSET = 10;
        constexpr   int RAIL_IQ_IQ1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_IQ_IQ1 = 0x3ff;
        constexpr   int RAIL_IQ_IQ1_OFFSET = 0;
        constexpr   int RAIL_IQ_IQ1_RESET = 0x3f;
        constexpr   double RAIL_IQ_IQ1_LSB = 16.230051e-6;
        // Definitions for RAIL_rev0::RAIL_VBOOST
        constexpr  XDB::REG_ADDR_TYPE RAIL_VBOOST = 0x320;
        constexpr   XDB::REG_MASK_TYPE RAIL_VBOOST_VAL = 0x3fff;
        constexpr   int RAIL_VBOOST_VAL_OFFSET = 0;
        constexpr   int RAIL_VBOOST_VAL_RESET = 0x1709;
        // Definitions for RAIL_rev0::RAIL_OVF_LIM
        constexpr  XDB::REG_ADDR_TYPE RAIL_OVF_LIM = 0x324;
        constexpr   XDB::REG_MASK_TYPE RAIL_OVF_LIM_POS = 0x3fff0000;
        constexpr   int RAIL_OVF_LIM_POS_OFFSET = 16;
        constexpr   int RAIL_OVF_LIM_POS_RESET = 0x2e1;
        constexpr   XDB::REG_MASK_TYPE RAIL_OVF_LIM_NEG = 0x3fff;
        constexpr   int RAIL_OVF_LIM_NEG_OFFSET = 0;
        constexpr   int RAIL_OVF_LIM_NEG_RESET = 0x2e7;
        // Definitions for RAIL_rev0::RAIL_DCSYNC_POS
        constexpr  XDB::REG_ADDR_TYPE RAIL_DCSYNC_POS = 0x328;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_POS_HI_WE = 0x4000000;
        constexpr   int RAIL_DCSYNC_POS_HI_WE_OFFSET = 26;
        constexpr   int RAIL_DCSYNC_POS_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_POS_HI = 0x3ff0000;
        constexpr   int RAIL_DCSYNC_POS_HI_OFFSET = 16;
        constexpr   int RAIL_DCSYNC_POS_HI_RESET = 0x14c;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_POS_LO_WE = 0x400;
        constexpr   int RAIL_DCSYNC_POS_LO_WE_OFFSET = 10;
        constexpr   int RAIL_DCSYNC_POS_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_POS_LO = 0x3ff;
        constexpr   int RAIL_DCSYNC_POS_LO_OFFSET = 0;
        constexpr   int RAIL_DCSYNC_POS_LO_RESET = 0x1c6;
        // Definitions for RAIL_rev0::RAIL_DCSYNC_NEG
        constexpr  XDB::REG_ADDR_TYPE RAIL_DCSYNC_NEG = 0x32c;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_NEG_HI_WE = 0x4000000;
        constexpr   int RAIL_DCSYNC_NEG_HI_WE_OFFSET = 26;
        constexpr   int RAIL_DCSYNC_NEG_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_NEG_HI = 0x3ff0000;
        constexpr   int RAIL_DCSYNC_NEG_HI_OFFSET = 16;
        constexpr   int RAIL_DCSYNC_NEG_HI_RESET = 0x14c;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_NEG_LO_WE = 0x400;
        constexpr   int RAIL_DCSYNC_NEG_LO_WE_OFFSET = 10;
        constexpr   int RAIL_DCSYNC_NEG_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_NEG_LO = 0x3ff;
        constexpr   int RAIL_DCSYNC_NEG_LO_OFFSET = 0;
        constexpr   int RAIL_DCSYNC_NEG_LO_RESET = 0x20e;
        // Definitions for RAIL_rev0::RAIL_DCSYNC_CMP
        constexpr  XDB::REG_ADDR_TYPE RAIL_DCSYNC_CMP = 0x330;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_CMP_POS_WE = 0x40000000;
        constexpr   int RAIL_DCSYNC_CMP_POS_WE_OFFSET = 30;
        constexpr   int RAIL_DCSYNC_CMP_POS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_CMP_POS = 0x3fff0000;
        constexpr   int RAIL_DCSYNC_CMP_POS_OFFSET = 16;
        constexpr   int RAIL_DCSYNC_CMP_POS_RESET = 0x2b6f;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_CMP_NEG_WE = 0x4000;
        constexpr   int RAIL_DCSYNC_CMP_NEG_WE_OFFSET = 14;
        constexpr   int RAIL_DCSYNC_CMP_NEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_CMP_NEG = 0x3fff;
        constexpr   int RAIL_DCSYNC_CMP_NEG_OFFSET = 0;
        constexpr   int RAIL_DCSYNC_CMP_NEG_RESET = 0x2c84;
        // Definitions for RAIL_rev0::RAIL_DCSYNC_RAMP
        constexpr  XDB::REG_ADDR_TYPE RAIL_DCSYNC_RAMP = 0x334;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_RAMP_STEP_WE = 0x100;
        constexpr   int RAIL_DCSYNC_RAMP_STEP_WE_OFFSET = 8;
        constexpr   int RAIL_DCSYNC_RAMP_STEP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_RAMP_STEP = 0xf0;
        constexpr   int RAIL_DCSYNC_RAMP_STEP_OFFSET = 4;
        constexpr   int RAIL_DCSYNC_RAMP_STEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_RAMP_SKIP_WE = 0x8;
        constexpr   int RAIL_DCSYNC_RAMP_SKIP_WE_OFFSET = 3;
        constexpr   int RAIL_DCSYNC_RAMP_SKIP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_DCSYNC_RAMP_SKIP = 0x7;
        constexpr   int RAIL_DCSYNC_RAMP_SKIP_OFFSET = 0;
        constexpr   int RAIL_DCSYNC_RAMP_SKIP_RESET = 0x0;
        // Definitions for RAIL_rev0::DBG_QUIESCENT
        constexpr  XDB::REG_ADDR_TYPE DBG_QUIESCENT = 0x3f4;
        constexpr   int  DBG_QUIESCENT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_QUIESCENT_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_QUIESCENT_CH_ALLOW_PWR = 0xfff000;
        constexpr   int DBG_QUIESCENT_CH_ALLOW_PWR_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DBG_QUIESCENT_POWER_CHK = 0xfff;
        constexpr   int DBG_QUIESCENT_POWER_CHK_OFFSET = 0;
        // Definitions for RAIL_rev0::DBG_RAIL_DAC
        constexpr  XDB::REG_ADDR_TYPE DBG_RAIL_DAC = 0x3f8;
        constexpr   int  DBG_RAIL_DAC_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_RAIL_DAC_RESOURCES = "0,8..15";
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_CMD = 0xf00000;
        constexpr   int DBG_RAIL_DAC_CMD_OFFSET = 20;
        constexpr   int DBG_RAIL_DAC_CMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_ADDR = 0xf0000;
        constexpr   int DBG_RAIL_DAC_ADDR_OFFSET = 16;
        constexpr   int DBG_RAIL_DAC_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_DATA = 0xffff;
        constexpr   int DBG_RAIL_DAC_DATA_OFFSET = 0;
        constexpr   int DBG_RAIL_DAC_DATA_RESET = 0x0;
        // Definitions for RAIL_rev0::DBG_RAIL_DAC_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_RAIL_DAC_PREV = 0x3fc;
        constexpr   int  DBG_RAIL_DAC_PREV_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_RAIL_DAC_PREV_RESOURCES = "0,8..15";
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_PREV_CMD = 0xf00000;
        constexpr   int DBG_RAIL_DAC_PREV_CMD_OFFSET = 20;
        constexpr   int DBG_RAIL_DAC_PREV_CMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_PREV_ADDR = 0xf0000;
        constexpr   int DBG_RAIL_DAC_PREV_ADDR_OFFSET = 16;
        constexpr   int DBG_RAIL_DAC_PREV_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAIL_DAC_PREV_DATA = 0xffff;
        constexpr   int DBG_RAIL_DAC_PREV_DATA_OFFSET = 0;
        constexpr   int DBG_RAIL_DAC_PREV_DATA_RESET = 0x0;
      // End Module RAIL
      // Begin Module CONNECT
        // Definitions for CONNECT_rev0::CONNECT_CSR
        constexpr  XDB::REG_ADDR_TYPE CONNECT_CSR = 0x400;
        XDB__REG_STRING_TYPE  CONNECT_CSR_FWRITE = "POWER_SAVE";
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_CON_BSY = 0x80000000;
        constexpr   int CONNECT_CSR_CON_BSY_OFFSET = 31;
        constexpr   int CONNECT_CSR_CON_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_CON_FSM = 0x7c000000;
        constexpr   int CONNECT_CSR_CON_FSM_OFFSET = 26;
        constexpr   int CONNECT_CSR_CON_FSM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_PS_DLY_WE = 0x400;
        constexpr   int CONNECT_CSR_PS_DLY_WE_OFFSET = 10;
        constexpr   int CONNECT_CSR_PS_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_PS_DLY = 0x3f0;
        constexpr   int CONNECT_CSR_PS_DLY_OFFSET = 4;
        constexpr   int CONNECT_CSR_PS_DLY_RESET = 0x20;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_POWER_SAVE_WE = 0x8;
        constexpr   int CONNECT_CSR_POWER_SAVE_WE_OFFSET = 3;
        constexpr   int CONNECT_CSR_POWER_SAVE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONNECT_CSR_POWER_SAVE = 0x7;
        constexpr   int CONNECT_CSR_POWER_SAVE_OFFSET = 0;
        constexpr   int CONNECT_CSR_POWER_SAVE_RESET = 0x0;
        // Definitions for CONNECT_rev0::DUT_CONNECT
        constexpr  XDB::REG_ADDR_TYPE DUT_CONNECT = 0x404;
        XDB__REG_STRING_TYPE  DUT_CONNECT_EXCLUDE = "'CON_H CON_L GATE GATE_MODE UPD_INV KELVIN_TEST_EN'";
        XDB__REG_STRING_TYPE  DUT_CONNECT_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_UPD_INV = 0x80000000;
        constexpr   int DUT_CONNECT_UPD_INV_OFFSET = 31;
        constexpr   int DUT_CONNECT_UPD_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_KELVIN_TEST_EN_WE = 0x4000;
        constexpr   int DUT_CONNECT_KELVIN_TEST_EN_WE_OFFSET = 14;
        constexpr   int DUT_CONNECT_KELVIN_TEST_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_KELVIN_TEST_EN = 0x3800;
        constexpr   int DUT_CONNECT_KELVIN_TEST_EN_OFFSET = 11;
        constexpr   int DUT_CONNECT_KELVIN_TEST_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_MODE_WE = 0x400;
        constexpr   int DUT_CONNECT_MODE_WE_OFFSET = 10;
        constexpr   int DUT_CONNECT_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_MODE = 0x200;
        constexpr   int DUT_CONNECT_MODE_OFFSET = 9;
        constexpr   int DUT_CONNECT_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_GATE_MODE_WE = 0x100;
        constexpr   int DUT_CONNECT_GATE_MODE_WE_OFFSET = 8;
        constexpr   int DUT_CONNECT_GATE_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_GATE_MODE = 0x80;
        constexpr   int DUT_CONNECT_GATE_MODE_OFFSET = 7;
        constexpr   int DUT_CONNECT_GATE_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_GATE_WE = 0x40;
        constexpr   int DUT_CONNECT_GATE_WE_OFFSET = 6;
        constexpr   int DUT_CONNECT_GATE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_GATE = 0x20;
        constexpr   int DUT_CONNECT_GATE_OFFSET = 5;
        constexpr   int DUT_CONNECT_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_CON_H_WE = 0x10;
        constexpr   int DUT_CONNECT_CON_H_WE_OFFSET = 4;
        constexpr   int DUT_CONNECT_CON_H_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_CON_H = 0xc;
        constexpr   int DUT_CONNECT_CON_H_OFFSET = 2;
        constexpr   int DUT_CONNECT_CON_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_CON_L_WE = 0x2;
        constexpr   int DUT_CONNECT_CON_L_WE_OFFSET = 1;
        constexpr   int DUT_CONNECT_CON_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_CON_L = 0x1;
        constexpr   int DUT_CONNECT_CON_L_OFFSET = 0;
        constexpr   int DUT_CONNECT_CON_L_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_CON_TIME
        constexpr  XDB::REG_ADDR_TYPE DBG_CON_TIME = 0x4ec;
        constexpr   int  DBG_CON_TIME_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CON_H_WE = 0x40000000;
        constexpr   int DBG_CON_TIME_CON_H_WE_OFFSET = 30;
        constexpr   int DBG_CON_TIME_CON_H_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CON_H = 0x30000000;
        constexpr   int DBG_CON_TIME_CON_H_OFFSET = 28;
        constexpr   int DBG_CON_TIME_CON_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CON_L_WE = 0x8000000;
        constexpr   int DBG_CON_TIME_CON_L_WE_OFFSET = 27;
        constexpr   int DBG_CON_TIME_CON_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CON_L = 0x4000000;
        constexpr   int DBG_CON_TIME_CON_L_OFFSET = 26;
        constexpr   int DBG_CON_TIME_CON_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_TIME_CNT = 0xfffff;
        constexpr   int DBG_CON_TIME_CNT_OFFSET = 0;
        constexpr   int DBG_CON_TIME_CNT_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_GATE0
        constexpr  XDB::REG_ADDR_TYPE DBG_GATE0 = 0x4f0;
        constexpr   int  DBG_GATE0_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_ACTIVE = 0x80000000;
        constexpr   int DBG_GATE0_ACTIVE_OFFSET = 31;
        constexpr   int DBG_GATE0_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CON_H_WE = 0x40000000;
        constexpr   int DBG_GATE0_CON_H_WE_OFFSET = 30;
        constexpr   int DBG_GATE0_CON_H_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CON_H = 0x30000000;
        constexpr   int DBG_GATE0_CON_H_OFFSET = 28;
        constexpr   int DBG_GATE0_CON_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CON_L_WE = 0x8000000;
        constexpr   int DBG_GATE0_CON_L_WE_OFFSET = 27;
        constexpr   int DBG_GATE0_CON_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CON_L = 0x4000000;
        constexpr   int DBG_GATE0_CON_L_OFFSET = 26;
        constexpr   int DBG_GATE0_CON_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE0_CNT = 0x7ffff;
        constexpr   int DBG_GATE0_CNT_OFFSET = 0;
        constexpr   int DBG_GATE0_CNT_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_GATE1
        constexpr  XDB::REG_ADDR_TYPE DBG_GATE1 = 0x4f4;
        constexpr   int  DBG_GATE1_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_ACTIVE = 0x80000000;
        constexpr   int DBG_GATE1_ACTIVE_OFFSET = 31;
        constexpr   int DBG_GATE1_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CON_H_WE = 0x40000000;
        constexpr   int DBG_GATE1_CON_H_WE_OFFSET = 30;
        constexpr   int DBG_GATE1_CON_H_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CON_H = 0x30000000;
        constexpr   int DBG_GATE1_CON_H_OFFSET = 28;
        constexpr   int DBG_GATE1_CON_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CON_L_WE = 0x8000000;
        constexpr   int DBG_GATE1_CON_L_WE_OFFSET = 27;
        constexpr   int DBG_GATE1_CON_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CON_L = 0x4000000;
        constexpr   int DBG_GATE1_CON_L_OFFSET = 26;
        constexpr   int DBG_GATE1_CON_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_GATE1_CNT = 0x7ffff;
        constexpr   int DBG_GATE1_CNT_OFFSET = 0;
        constexpr   int DBG_GATE1_CNT_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_RSRC
        constexpr  XDB::REG_ADDR_TYPE DBG_RSRC = 0x4f8;
        constexpr   int  DBG_RSRC_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DBG_RSRC_RSRC = 0xffffffff;
        constexpr   int DBG_RSRC_RSRC_OFFSET = 0;
        constexpr   int DBG_RSRC_RSRC_RESET = 0x0;
        // Definitions for CONNECT_rev0::DBG_CON
        constexpr  XDB::REG_ADDR_TYPE DBG_CON = 0x4fc;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_OC = 0xffff0000;
        constexpr   int DBG_CON_OC_OFFSET = 16;
        constexpr   int DBG_CON_OC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CON_CNT = 0xffff;
        constexpr   int DBG_CON_CNT_OFFSET = 0;
        constexpr   int DBG_CON_CNT_RESET = 0x0;
      // End Module CONNECT
      // Begin Module CNV_CTL
        // Definitions for CNV_CTL_rev0::CONVERTER_STAT
        constexpr  XDB::REG_ADDR_TYPE CONVERTER_STAT = 0x500;
        constexpr   XDB::REG_MASK_TYPE CONVERTER_STAT_CDAC_BSY = 0x1e0;
        constexpr   int CONVERTER_STAT_CDAC_BSY_OFFSET = 5;
        constexpr   int CONVERTER_STAT_CDAC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONVERTER_STAT_FDAC_BSY = 0x1e;
        constexpr   int CONVERTER_STAT_FDAC_BSY_OFFSET = 1;
        constexpr   int CONVERTER_STAT_FDAC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CONVERTER_STAT_MVD_ADC_BSY = 0x1;
        constexpr   int CONVERTER_STAT_MVD_ADC_BSY_OFFSET = 0;
        constexpr   int CONVERTER_STAT_MVD_ADC_BSY_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::VI_ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE VI_ADC_CSR = 0x504;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_CSR_CNV_DLY_WE = 0x800;
        constexpr   int VI_ADC_CSR_CNV_DLY_WE_OFFSET = 11;
        constexpr   int VI_ADC_CSR_CNV_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_CSR_CNV_DLY = 0x7f8;
        constexpr   int VI_ADC_CSR_CNV_DLY_OFFSET = 3;
        constexpr   int VI_ADC_CSR_CNV_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_CSR_EN_CH_ADC_CVT_WE = 0x4;
        constexpr   int VI_ADC_CSR_EN_CH_ADC_CVT_WE_OFFSET = 2;
        constexpr   int VI_ADC_CSR_EN_CH_ADC_CVT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_CSR_EN_CH_ADC_CVT = 0x3;
        constexpr   int VI_ADC_CSR_EN_CH_ADC_CVT_OFFSET = 0;
        constexpr   int VI_ADC_CSR_EN_CH_ADC_CVT_RESET = 0x3;
        // Definitions for CNV_CTL_rev0::MVD_ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE MVD_ADC_CSR = 0x508;
        constexpr   XDB::REG_MASK_TYPE MVD_ADC_CSR_MVD_ADC_ACT_WE = 0x8000;
        constexpr   int MVD_ADC_CSR_MVD_ADC_ACT_WE_OFFSET = 15;
        constexpr   int MVD_ADC_CSR_MVD_ADC_ACT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MVD_ADC_CSR_MVD2_ADC_ACT = 0x7f80;
        constexpr   int MVD_ADC_CSR_MVD2_ADC_ACT_OFFSET = 7;
        constexpr   int MVD_ADC_CSR_MVD2_ADC_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MVD_ADC_CSR_MVD1_ADC_ACT = 0x7f;
        constexpr   int MVD_ADC_CSR_MVD1_ADC_ACT_OFFSET = 0;
        constexpr   int MVD_ADC_CSR_MVD1_ADC_ACT_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::VI_ADC_DATA
        constexpr  XDB::REG_ADDR_TYPE VI_ADC_DATA = 0x50c;
        constexpr   int  VI_ADC_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  VI_ADC_DATA_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE VI_ADC_DATA_VDATA = 0xffff0000;
        constexpr   int VI_ADC_DATA_VDATA_OFFSET = 16;
        constexpr   int VI_ADC_DATA_VDATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_DATA_IDATA = 0xffff;
        constexpr   int VI_ADC_DATA_IDATA_OFFSET = 0;
        constexpr   int VI_ADC_DATA_IDATA_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::MVD_SAMPLE_INT
        constexpr  XDB::REG_ADDR_TYPE MVD_SAMPLE_INT = 0x510;
        constexpr   XDB::REG_MASK_TYPE MVD_SAMPLE_INT_VAL_WE = 0x20000;
        constexpr   int MVD_SAMPLE_INT_VAL_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE MVD_SAMPLE_INT_VAL = 0x1ffff;
        constexpr   int MVD_SAMPLE_INT_VAL_OFFSET = 0;
        constexpr   int MVD_SAMPLE_INT_VAL_RESET = 0x1f4;
        // Definitions for CNV_CTL_rev0::DAC_CSR
        constexpr  XDB::REG_ADDR_TYPE DAC_CSR = 0x51c;
        constexpr   XDB::REG_MASK_TYPE DAC_CSR_SLOW_SPI_WE = 0x400;
        constexpr   int DAC_CSR_SLOW_SPI_WE_OFFSET = 10;
        constexpr   int DAC_CSR_SLOW_SPI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DAC_CSR_SLOW_SPI = 0x200;
        constexpr   int DAC_CSR_SLOW_SPI_OFFSET = 9;
        constexpr   int DAC_CSR_SLOW_SPI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DAC_CSR_LDAC_DLY_WE = 0x100;
        constexpr   int DAC_CSR_LDAC_DLY_WE_OFFSET = 8;
        constexpr   int DAC_CSR_LDAC_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DAC_CSR_LDAC_DLY = 0xff;
        constexpr   int DAC_CSR_LDAC_DLY_OFFSET = 0;
        constexpr   int DAC_CSR_LDAC_DLY_RESET = 0xb4;
        // Definitions for CNV_CTL_rev0::FORCE_DAC_CSR
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_CSR = 0x520;
        constexpr   int  FORCE_DAC_CSR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FORCE_DAC_CSR_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_UPDATE_PEND = 0xf0000;
        constexpr   int FORCE_DAC_CSR_UPDATE_PEND_OFFSET = 16;
        constexpr   int FORCE_DAC_CSR_UPDATE_PEND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_SSPAN3 = 0x7000;
        constexpr   int FORCE_DAC_CSR_SSPAN3_OFFSET = 12;
        constexpr   int FORCE_DAC_CSR_SSPAN3_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_SSPAN2 = 0x700;
        constexpr   int FORCE_DAC_CSR_SSPAN2_OFFSET = 8;
        constexpr   int FORCE_DAC_CSR_SSPAN2_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_SSPAN1 = 0x70;
        constexpr   int FORCE_DAC_CSR_SSPAN1_OFFSET = 4;
        constexpr   int FORCE_DAC_CSR_SSPAN1_RESET = 0x4;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_CSR_SSPAN0 = 0x7;
        constexpr   int FORCE_DAC_CSR_SSPAN0_OFFSET = 0;
        constexpr   int FORCE_DAC_CSR_SSPAN0_RESET = 0x4;
        // Definitions for CNV_CTL_rev0::DBG_CDAC_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_CDAC_PREV = 0x5e8;
        constexpr   int  DBG_CDAC_PREV_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_CDAC_PREV_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_PREV_READ_WRITE = 0x800000;
        constexpr   int DBG_CDAC_PREV_READ_WRITE_OFFSET = 23;
        constexpr   int DBG_CDAC_PREV_READ_WRITE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_PREV_ADDRESS = 0xf0000;
        constexpr   int DBG_CDAC_PREV_ADDRESS_OFFSET = 16;
        constexpr   int DBG_CDAC_PREV_ADDRESS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_PREV_DATA = 0xffff;
        constexpr   int DBG_CDAC_PREV_DATA_OFFSET = 0;
        constexpr   int DBG_CDAC_PREV_DATA_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::DBG_MVD_SSPAN
        constexpr  XDB::REG_ADDR_TYPE DBG_MVD_SSPAN = 0x5ec;
        XDB__REG_STRING_TYPE  DBG_MVD_SSPAN_RESOURCES = "0,16..31";
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH8 = 0x70000000;
        constexpr   int DBG_MVD_SSPAN_SSCH8_OFFSET = 28;
        constexpr   int DBG_MVD_SSPAN_SSCH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH7 = 0x7000000;
        constexpr   int DBG_MVD_SSPAN_SSCH7_OFFSET = 24;
        constexpr   int DBG_MVD_SSPAN_SSCH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH6 = 0x700000;
        constexpr   int DBG_MVD_SSPAN_SSCH6_OFFSET = 20;
        constexpr   int DBG_MVD_SSPAN_SSCH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH5 = 0x70000;
        constexpr   int DBG_MVD_SSPAN_SSCH5_OFFSET = 16;
        constexpr   int DBG_MVD_SSPAN_SSCH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH4 = 0x7000;
        constexpr   int DBG_MVD_SSPAN_SSCH4_OFFSET = 12;
        constexpr   int DBG_MVD_SSPAN_SSCH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH3 = 0x700;
        constexpr   int DBG_MVD_SSPAN_SSCH3_OFFSET = 8;
        constexpr   int DBG_MVD_SSPAN_SSCH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH2 = 0x70;
        constexpr   int DBG_MVD_SSPAN_SSCH2_OFFSET = 4;
        constexpr   int DBG_MVD_SSPAN_SSCH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_MVD_SSPAN_SSCH1 = 0x7;
        constexpr   int DBG_MVD_SSPAN_SSCH1_OFFSET = 0;
        constexpr   int DBG_MVD_SSPAN_SSCH1_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::DBG_ADC_IDLY
        constexpr  XDB::REG_ADDR_TYPE DBG_ADC_IDLY = 0x5f0;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY16 = 0xc0000000;
        constexpr   int DBG_ADC_IDLY_DLY16_OFFSET = 30;
        constexpr   int DBG_ADC_IDLY_DLY16_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY15 = 0x30000000;
        constexpr   int DBG_ADC_IDLY_DLY15_OFFSET = 28;
        constexpr   int DBG_ADC_IDLY_DLY15_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY14 = 0xc000000;
        constexpr   int DBG_ADC_IDLY_DLY14_OFFSET = 26;
        constexpr   int DBG_ADC_IDLY_DLY14_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY13 = 0x3000000;
        constexpr   int DBG_ADC_IDLY_DLY13_OFFSET = 24;
        constexpr   int DBG_ADC_IDLY_DLY13_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY12 = 0xc00000;
        constexpr   int DBG_ADC_IDLY_DLY12_OFFSET = 22;
        constexpr   int DBG_ADC_IDLY_DLY12_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY11 = 0x300000;
        constexpr   int DBG_ADC_IDLY_DLY11_OFFSET = 20;
        constexpr   int DBG_ADC_IDLY_DLY11_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY10 = 0xc0000;
        constexpr   int DBG_ADC_IDLY_DLY10_OFFSET = 18;
        constexpr   int DBG_ADC_IDLY_DLY10_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY9 = 0x30000;
        constexpr   int DBG_ADC_IDLY_DLY9_OFFSET = 16;
        constexpr   int DBG_ADC_IDLY_DLY9_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY8 = 0xc000;
        constexpr   int DBG_ADC_IDLY_DLY8_OFFSET = 14;
        constexpr   int DBG_ADC_IDLY_DLY8_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY7 = 0x3000;
        constexpr   int DBG_ADC_IDLY_DLY7_OFFSET = 12;
        constexpr   int DBG_ADC_IDLY_DLY7_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY6 = 0xc00;
        constexpr   int DBG_ADC_IDLY_DLY6_OFFSET = 10;
        constexpr   int DBG_ADC_IDLY_DLY6_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY5 = 0x300;
        constexpr   int DBG_ADC_IDLY_DLY5_OFFSET = 8;
        constexpr   int DBG_ADC_IDLY_DLY5_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY4 = 0xc0;
        constexpr   int DBG_ADC_IDLY_DLY4_OFFSET = 6;
        constexpr   int DBG_ADC_IDLY_DLY4_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY3 = 0x30;
        constexpr   int DBG_ADC_IDLY_DLY3_OFFSET = 4;
        constexpr   int DBG_ADC_IDLY_DLY3_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY2 = 0xc;
        constexpr   int DBG_ADC_IDLY_DLY2_OFFSET = 2;
        constexpr   int DBG_ADC_IDLY_DLY2_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DBG_ADC_IDLY_DLY1 = 0x3;
        constexpr   int DBG_ADC_IDLY_DLY1_OFFSET = 0;
        constexpr   int DBG_ADC_IDLY_DLY1_RESET = 0x2;
        // Definitions for CNV_CTL_rev0::DBG_FDAC_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_FDAC_PREV = 0x5f4;
        constexpr   int  DBG_FDAC_PREV_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_FDAC_PREV_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_PREV_COMMAND = 0xf00000;
        constexpr   int DBG_FDAC_PREV_COMMAND_OFFSET = 20;
        constexpr   int DBG_FDAC_PREV_COMMAND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_PREV_ADDRESS = 0xf0000;
        constexpr   int DBG_FDAC_PREV_ADDRESS_OFFSET = 16;
        constexpr   int DBG_FDAC_PREV_ADDRESS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_PREV_DATA = 0xffff;
        constexpr   int DBG_FDAC_PREV_DATA_OFFSET = 0;
        constexpr   int DBG_FDAC_PREV_DATA_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::DBG_FDAC
        constexpr  XDB::REG_ADDR_TYPE DBG_FDAC = 0x5f8;
        XDB__REG_STRING_TYPE  DBG_FDAC_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_COMMAND = 0xf00000;
        constexpr   int DBG_FDAC_COMMAND_OFFSET = 20;
        constexpr   int DBG_FDAC_COMMAND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_ADDRESS = 0xf0000;
        constexpr   int DBG_FDAC_ADDRESS_OFFSET = 16;
        constexpr   int DBG_FDAC_ADDRESS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_FDAC_DATA = 0xffff;
        constexpr   int DBG_FDAC_DATA_OFFSET = 0;
        constexpr   int DBG_FDAC_DATA_RESET = 0x0;
        // Definitions for CNV_CTL_rev0::DBG_CDAC
        constexpr  XDB::REG_ADDR_TYPE DBG_CDAC = 0x5fc;
        XDB__REG_STRING_TYPE  DBG_CDAC_RESOURCES = "0,8..31";
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_READ_WRITE = 0x800000;
        constexpr   int DBG_CDAC_READ_WRITE_OFFSET = 23;
        constexpr   int DBG_CDAC_READ_WRITE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_ADDRESS = 0xf0000;
        constexpr   int DBG_CDAC_ADDRESS_OFFSET = 16;
        constexpr   int DBG_CDAC_ADDRESS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CDAC_DATA = 0xffff;
        constexpr   int DBG_CDAC_DATA_OFFSET = 0;
        constexpr   int DBG_CDAC_DATA_RESET = 0x0;
      // End Module CNV_CTL
      // Begin Module TMU
        // Definitions for TMU_rev0::TM_FREQ_CSR
        constexpr  XDB::REG_ADDR_TYPE TM_FREQ_CSR = 0x600;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CSR_EN_WE = 0x10;
        constexpr   int TM_FREQ_CSR_EN_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CSR_EN = 0xc;
        constexpr   int TM_FREQ_CSR_EN_OFFSET = 2;
        constexpr   int TM_FREQ_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CSR_ARMD = 0x2;
        constexpr   int TM_FREQ_CSR_ARMD_OFFSET = 1;
        constexpr   int TM_FREQ_CSR_ARMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CSR_BSY = 0x1;
        constexpr   int TM_FREQ_CSR_BSY_OFFSET = 0;
        constexpr   int TM_FREQ_CSR_BSY_RESET = 0x0;
        // Definitions for TMU_rev0::TM_FREQ_GATE
        constexpr  XDB::REG_ADDR_TYPE TM_FREQ_GATE = 0x604;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_GATE_GATE = 0xffffff;
        constexpr   int TM_FREQ_GATE_GATE_OFFSET = 0;
        constexpr   int TM_FREQ_GATE_GATE_RESET = 0x0;
        constexpr   double TM_FREQ_GATE_GATE_LSB = 500.0e-9;
        // Definitions for TMU_rev0::TM_FREQ_CTR
        constexpr  XDB::REG_ADDR_TYPE TM_FREQ_CTR = 0x608;
        XDB__REG_STRING_TYPE  TM_FREQ_CTR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_EN_WE = 0x100000;
        constexpr   int TM_FREQ_CTR_EN_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_EN = 0x80000;
        constexpr   int TM_FREQ_CTR_EN_OFFSET = 19;
        constexpr   int TM_FREQ_CTR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_CMP_WE = 0x40000;
        constexpr   int TM_FREQ_CTR_CMP_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_CMP = 0x20000;
        constexpr   int TM_FREQ_CTR_CMP_OFFSET = 17;
        constexpr   int TM_FREQ_CTR_CMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_OVF = 0x10000;
        constexpr   int TM_FREQ_CTR_OVF_OFFSET = 16;
        constexpr   int TM_FREQ_CTR_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_FREQ_CTR_CTR = 0xffff;
        constexpr   int TM_FREQ_CTR_CTR_OFFSET = 0;
        constexpr   int TM_FREQ_CTR_CTR_RESET = 0x0;
        // Definitions for TMU_rev0::TM_GATE_DLY
        constexpr  XDB::REG_ADDR_TYPE TM_GATE_DLY = 0x61c;
        XDB__REG_STRING_TYPE  TM_GATE_DLY_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_GATE_DLY_DLY = 0xff;
        constexpr   int TM_GATE_DLY_DLY_OFFSET = 0;
        constexpr   int TM_GATE_DLY_DLY_RESET = 0x0;
        constexpr   double TM_GATE_DLY_DLY_LSB = 500.0e-9;
        // Definitions for TMU_rev0::TM_TSU_CSR
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_CSR = 0x620;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_TRG_WE = 0x200;
        constexpr   int TM_TSU_CSR_TRG_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_TRG = 0x1c0;
        constexpr   int TM_TSU_CSR_TRG_OFFSET = 6;
        constexpr   int TM_TSU_CSR_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_EN_WE = 0x20;
        constexpr   int TM_TSU_CSR_EN_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_EN = 0x1c;
        constexpr   int TM_TSU_CSR_EN_OFFSET = 2;
        constexpr   int TM_TSU_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_WT = 0x2;
        constexpr   int TM_TSU_CSR_WT_OFFSET = 1;
        constexpr   int TM_TSU_CSR_WT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_CSR_BSY = 0x1;
        constexpr   int TM_TSU_CSR_BSY_OFFSET = 0;
        constexpr   int TM_TSU_CSR_BSY_RESET = 0x0;
        // Definitions for TMU_rev0::TM_TSU_STMP
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_STMP = 0x624;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_STMP_DAT = 0xffffff;
        constexpr   int TM_TSU_STMP_DAT_OFFSET = 0;
        constexpr   int TM_TSU_STMP_DAT_RESET = 0x0;
        constexpr   double TM_TSU_STMP_DAT_LSB = 500.0e-9;
        // Definitions for TMU_rev0::TM_TSU_MEM
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_MEM = 0x628;
        XDB__REG_STRING_TYPE  TM_TSU_MEM_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_CHR = 0x8000000;
        constexpr   int TM_TSU_MEM_CHR_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_CHF = 0x4000000;
        constexpr   int TM_TSU_MEM_CHF_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_CLR = 0x2000000;
        constexpr   int TM_TSU_MEM_CLR_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_CLF = 0x1000000;
        constexpr   int TM_TSU_MEM_CLF_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MEM_DAT = 0xffffff;
        constexpr   int TM_TSU_MEM_DAT_OFFSET = 0;
        // Definitions for TMU_rev0::TM_TSU_MODE
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_MODE = 0x62c;
        XDB__REG_STRING_TYPE  TM_TSU_MODE_EXCLUDE = "'MAX'";
        XDB__REG_STRING_TYPE  TM_TSU_MODE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_C_WE = 0x80000000;
        constexpr   int TM_TSU_MODE_C_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_CHR = 0x40000000;
        constexpr   int TM_TSU_MODE_CHR_OFFSET = 30;
        constexpr   int TM_TSU_MODE_CHR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_CHF = 0x20000000;
        constexpr   int TM_TSU_MODE_CHF_OFFSET = 29;
        constexpr   int TM_TSU_MODE_CHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_CLR = 0x10000000;
        constexpr   int TM_TSU_MODE_CLR_OFFSET = 28;
        constexpr   int TM_TSU_MODE_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_CLF = 0x8000000;
        constexpr   int TM_TSU_MODE_CLF_OFFSET = 27;
        constexpr   int TM_TSU_MODE_CLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_REC_WE = 0x800000;
        constexpr   int TM_TSU_MODE_REC_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_REC = 0x780000;
        constexpr   int TM_TSU_MODE_REC_OFFSET = 19;
        constexpr   int TM_TSU_MODE_REC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_BUSY = 0x40000;
        constexpr   int TM_TSU_MODE_BUSY_OFFSET = 18;
        constexpr   int TM_TSU_MODE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_REQS_WE = 0x20000;
        constexpr   int TM_TSU_MODE_REQS_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_REQS = 0x1ff80;
        constexpr   int TM_TSU_MODE_REQS_OFFSET = 7;
        constexpr   int TM_TSU_MODE_REQS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TSU_MODE_MAX = 0x40;
        constexpr   int TM_TSU_MODE_MAX_OFFSET = 6;
        constexpr   int TM_TSU_MODE_MAX_RESET = 0x0;
        // Definitions for TMU_rev0::TM_TSU_PTR
        constexpr  XDB::REG_ADDR_TYPE TM_TSU_PTR = 0x630;
        constexpr   int  TM_TSU_PTR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  TM_TSU_PTR_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE TM_TSU_PTR_ADR = 0x1ff;
        constexpr   int TM_TSU_PTR_ADR_OFFSET = 0;
        constexpr   int TM_TSU_PTR_ADR_RESET = 0x0;
        // Definitions for TMU_rev0::TM_TRIG_CFG
        constexpr  XDB::REG_ADDR_TYPE TM_TRIG_CFG = 0x634;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_C_WE = 0x20000000;
        constexpr   int TM_TRIG_CFG_C_WE_OFFSET = 29;
        constexpr   int TM_TRIG_CFG_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CHR = 0x10000000;
        constexpr   int TM_TRIG_CFG_CHR_OFFSET = 28;
        constexpr   int TM_TRIG_CFG_CHR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CHF = 0x8000000;
        constexpr   int TM_TRIG_CFG_CHF_OFFSET = 27;
        constexpr   int TM_TRIG_CFG_CHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CLR = 0x4000000;
        constexpr   int TM_TRIG_CFG_CLR_OFFSET = 26;
        constexpr   int TM_TRIG_CFG_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CLF = 0x2000000;
        constexpr   int TM_TRIG_CFG_CLF_OFFSET = 25;
        constexpr   int TM_TRIG_CFG_CLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_TR_WE = 0x1000000;
        constexpr   int TM_TRIG_CFG_TR_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_TRE = 0x400000;
        constexpr   int TM_TRIG_CFG_TRE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_TR = 0x380000;
        constexpr   int TM_TRIG_CFG_TR_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CHAN_EN_WE = 0x40000;
        constexpr   int TM_TRIG_CFG_CHAN_EN_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_TRIG_CFG_CHAN_EN = 0xffff;
        constexpr   int TM_TRIG_CFG_CHAN_EN_OFFSET = 0;
        // Definitions for TMU_rev0::TM_CMP_STAT
        constexpr  XDB::REG_ADDR_TYPE TM_CMP_STAT = 0x638;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_16 = 0xc0000000;
        constexpr   int TM_CMP_STAT_CHI_CLO_16_OFFSET = 30;
        constexpr   int TM_CMP_STAT_CHI_CLO_16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_15 = 0x30000000;
        constexpr   int TM_CMP_STAT_CHI_CLO_15_OFFSET = 28;
        constexpr   int TM_CMP_STAT_CHI_CLO_15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_14 = 0xc000000;
        constexpr   int TM_CMP_STAT_CHI_CLO_14_OFFSET = 26;
        constexpr   int TM_CMP_STAT_CHI_CLO_14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_13 = 0x3000000;
        constexpr   int TM_CMP_STAT_CHI_CLO_13_OFFSET = 24;
        constexpr   int TM_CMP_STAT_CHI_CLO_13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_12 = 0xc00000;
        constexpr   int TM_CMP_STAT_CHI_CLO_12_OFFSET = 22;
        constexpr   int TM_CMP_STAT_CHI_CLO_12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_11 = 0x300000;
        constexpr   int TM_CMP_STAT_CHI_CLO_11_OFFSET = 20;
        constexpr   int TM_CMP_STAT_CHI_CLO_11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_10 = 0xc0000;
        constexpr   int TM_CMP_STAT_CHI_CLO_10_OFFSET = 18;
        constexpr   int TM_CMP_STAT_CHI_CLO_10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_9 = 0x30000;
        constexpr   int TM_CMP_STAT_CHI_CLO_9_OFFSET = 16;
        constexpr   int TM_CMP_STAT_CHI_CLO_9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_8 = 0xc000;
        constexpr   int TM_CMP_STAT_CHI_CLO_8_OFFSET = 14;
        constexpr   int TM_CMP_STAT_CHI_CLO_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_7 = 0x3000;
        constexpr   int TM_CMP_STAT_CHI_CLO_7_OFFSET = 12;
        constexpr   int TM_CMP_STAT_CHI_CLO_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_6 = 0xc00;
        constexpr   int TM_CMP_STAT_CHI_CLO_6_OFFSET = 10;
        constexpr   int TM_CMP_STAT_CHI_CLO_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_5 = 0x300;
        constexpr   int TM_CMP_STAT_CHI_CLO_5_OFFSET = 8;
        constexpr   int TM_CMP_STAT_CHI_CLO_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_4 = 0xc0;
        constexpr   int TM_CMP_STAT_CHI_CLO_4_OFFSET = 6;
        constexpr   int TM_CMP_STAT_CHI_CLO_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_3 = 0x30;
        constexpr   int TM_CMP_STAT_CHI_CLO_3_OFFSET = 4;
        constexpr   int TM_CMP_STAT_CHI_CLO_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_2 = 0xc;
        constexpr   int TM_CMP_STAT_CHI_CLO_2_OFFSET = 2;
        constexpr   int TM_CMP_STAT_CHI_CLO_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMP_STAT_CHI_CLO_1 = 0x3;
        constexpr   int TM_CMP_STAT_CHI_CLO_1_OFFSET = 0;
        constexpr   int TM_CMP_STAT_CHI_CLO_1_RESET = 0x0;
      // End Module TMU
      // Begin Module CAL
        // Definitions for CAL_rev0::IORLY_SE
        constexpr  XDB::REG_ADDR_TYPE IORLY_SE = 0x800;
        constexpr   int  IORLY_SE_RTLGEN = 0;
        XDB__REG_STRING_TYPE  IORLY_SE_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_BUSY = 0x80000000;
        constexpr   int IORLY_SE_BUSY_OFFSET = 31;
        constexpr   int IORLY_SE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_TEST_SDO = 0x40000000;
        constexpr   int IORLY_SE_TEST_SDO_OFFSET = 30;
        constexpr   int IORLY_SE_TEST_SDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HS_CLS_L_WE = 0x200000;
        constexpr   int IORLY_SE_HS_CLS_L_WE_OFFSET = 21;
        constexpr   int IORLY_SE_HS_CLS_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HS_CLS_L = 0x100000;
        constexpr   int IORLY_SE_HS_CLS_L_OFFSET = 20;
        constexpr   int IORLY_SE_HS_CLS_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HF_CAL_WE = 0x80000;
        constexpr   int IORLY_SE_HF_CAL_WE_OFFSET = 19;
        constexpr   int IORLY_SE_HF_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HF_CAL = 0x40000;
        constexpr   int IORLY_SE_HF_CAL_OFFSET = 18;
        constexpr   int IORLY_SE_HF_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HS_CAL_L_WE = 0x20000;
        constexpr   int IORLY_SE_HS_CAL_L_WE_OFFSET = 17;
        constexpr   int IORLY_SE_HS_CAL_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_HS_CAL_L = 0x10000;
        constexpr   int IORLY_SE_HS_CAL_L_OFFSET = 16;
        constexpr   int IORLY_SE_HS_CAL_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_LS_CAL_L_WE = 0x8000;
        constexpr   int IORLY_SE_LS_CAL_L_WE_OFFSET = 15;
        constexpr   int IORLY_SE_LS_CAL_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_LS_CAL_L = 0x4000;
        constexpr   int IORLY_SE_LS_CAL_L_OFFSET = 14;
        constexpr   int IORLY_SE_LS_CAL_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_ALT_WE = 0x2000;
        constexpr   int IORLY_SE_A_ALT_WE_OFFSET = 13;
        constexpr   int IORLY_SE_A_ALT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_ALT = 0x1000;
        constexpr   int IORLY_SE_A_ALT_OFFSET = 12;
        constexpr   int IORLY_SE_A_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_INST_HF_WE = 0x800;
        constexpr   int IORLY_SE_INST_HF_WE_OFFSET = 11;
        constexpr   int IORLY_SE_INST_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_INST_HF = 0x400;
        constexpr   int IORLY_SE_INST_HF_OFFSET = 10;
        constexpr   int IORLY_SE_INST_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_B_HF_WE = 0x200;
        constexpr   int IORLY_SE_B_HF_WE_OFFSET = 9;
        constexpr   int IORLY_SE_B_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_B_HF = 0x100;
        constexpr   int IORLY_SE_B_HF_OFFSET = 8;
        constexpr   int IORLY_SE_B_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_HF_WE = 0x80;
        constexpr   int IORLY_SE_A_HF_WE_OFFSET = 7;
        constexpr   int IORLY_SE_A_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_HF = 0x40;
        constexpr   int IORLY_SE_A_HF_OFFSET = 6;
        constexpr   int IORLY_SE_A_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_B_HS_L_WE = 0x20;
        constexpr   int IORLY_SE_B_HS_L_WE_OFFSET = 5;
        constexpr   int IORLY_SE_B_HS_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_B_HS_L = 0x10;
        constexpr   int IORLY_SE_B_HS_L_OFFSET = 4;
        constexpr   int IORLY_SE_B_HS_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_HS_L_WE = 0x8;
        constexpr   int IORLY_SE_A_HS_L_WE_OFFSET = 3;
        constexpr   int IORLY_SE_A_HS_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_HS_L = 0x4;
        constexpr   int IORLY_SE_A_HS_L_OFFSET = 2;
        constexpr   int IORLY_SE_A_HS_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_LS_L_WE = 0x2;
        constexpr   int IORLY_SE_A_LS_L_WE_OFFSET = 1;
        constexpr   int IORLY_SE_A_LS_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IORLY_SE_A_LS_L = 0x1;
        constexpr   int IORLY_SE_A_LS_L_OFFSET = 0;
        constexpr   int IORLY_SE_A_LS_L_RESET = 0x1;
        // Definitions for CAL_rev0::SW_CAL
        constexpr  XDB::REG_ADDR_TYPE SW_CAL = 0x804;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_0_WE = 0x200;
        constexpr   int SW_CAL_HS_LS_MUX_0_WE_OFFSET = 9;
        constexpr   int SW_CAL_HS_LS_MUX_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_0 = 0x100;
        constexpr   int SW_CAL_HS_LS_MUX_0_OFFSET = 8;
        constexpr   int SW_CAL_HS_LS_MUX_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_1_WE = 0x80;
        constexpr   int SW_CAL_HS_LS_MUX_1_WE_OFFSET = 7;
        constexpr   int SW_CAL_HS_LS_MUX_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_1 = 0x40;
        constexpr   int SW_CAL_HS_LS_MUX_1_OFFSET = 6;
        constexpr   int SW_CAL_HS_LS_MUX_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_2_WE = 0x20;
        constexpr   int SW_CAL_HS_LS_MUX_2_WE_OFFSET = 5;
        constexpr   int SW_CAL_HS_LS_MUX_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_MUX_2 = 0x10;
        constexpr   int SW_CAL_HS_LS_MUX_2_OFFSET = 4;
        constexpr   int SW_CAL_HS_LS_MUX_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_CAL_L_WE = 0x8;
        constexpr   int SW_CAL_HS_LS_CAL_L_WE_OFFSET = 3;
        constexpr   int SW_CAL_HS_LS_CAL_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HS_LS_CAL_L = 0x4;
        constexpr   int SW_CAL_HS_LS_CAL_L_OFFSET = 2;
        constexpr   int SW_CAL_HS_LS_CAL_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HF_LF_CAL_WE = 0x2;
        constexpr   int SW_CAL_HF_LF_CAL_WE_OFFSET = 1;
        constexpr   int SW_CAL_HF_LF_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SW_CAL_HF_LF_CAL = 0x1;
        constexpr   int SW_CAL_HF_LF_CAL_OFFSET = 0;
        constexpr   int SW_CAL_HF_LF_CAL_RESET = 0x0;
        // Definitions for CAL_rev0::RLY_CAL
        constexpr  XDB::REG_ADDR_TYPE RLY_CAL = 0x808;
        constexpr   int  RLY_CAL_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_GANGING_WE = 0x80000000;
        constexpr   int RLY_CAL_HS_CAL_GANGING_WE_OFFSET = 31;
        constexpr   int RLY_CAL_HS_CAL_GANGING_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_GANGING = 0x40000000;
        constexpr   int RLY_CAL_HS_CAL_GANGING_OFFSET = 30;
        constexpr   int RLY_CAL_HS_CAL_GANGING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500MA_WE = 0x20000000;
        constexpr   int RLY_CAL_HS_CAL_500MA_WE_OFFSET = 29;
        constexpr   int RLY_CAL_HS_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500MA = 0x10000000;
        constexpr   int RLY_CAL_HS_CAL_500MA_OFFSET = 28;
        constexpr   int RLY_CAL_HS_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_50MA_WE = 0x8000000;
        constexpr   int RLY_CAL_HS_CAL_50MA_WE_OFFSET = 27;
        constexpr   int RLY_CAL_HS_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_50MA = 0x4000000;
        constexpr   int RLY_CAL_HS_CAL_50MA_OFFSET = 26;
        constexpr   int RLY_CAL_HS_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_5MA_WE = 0x2000000;
        constexpr   int RLY_CAL_HS_CAL_5MA_WE_OFFSET = 25;
        constexpr   int RLY_CAL_HS_CAL_5MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_5MA = 0x1000000;
        constexpr   int RLY_CAL_HS_CAL_5MA_OFFSET = 24;
        constexpr   int RLY_CAL_HS_CAL_5MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500UA_WE = 0x800000;
        constexpr   int RLY_CAL_HS_CAL_500UA_WE_OFFSET = 23;
        constexpr   int RLY_CAL_HS_CAL_500UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500UA = 0x400000;
        constexpr   int RLY_CAL_HS_CAL_500UA_OFFSET = 22;
        constexpr   int RLY_CAL_HS_CAL_500UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_50UA_WE = 0x200000;
        constexpr   int RLY_CAL_HS_CAL_50UA_WE_OFFSET = 21;
        constexpr   int RLY_CAL_HS_CAL_50UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_50UA = 0x100000;
        constexpr   int RLY_CAL_HS_CAL_50UA_OFFSET = 20;
        constexpr   int RLY_CAL_HS_CAL_50UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_5UA_WE = 0x80000;
        constexpr   int RLY_CAL_HS_CAL_5UA_WE_OFFSET = 19;
        constexpr   int RLY_CAL_HS_CAL_5UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_5UA = 0x40000;
        constexpr   int RLY_CAL_HS_CAL_5UA_OFFSET = 18;
        constexpr   int RLY_CAL_HS_CAL_5UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500NA_WE = 0x20000;
        constexpr   int RLY_CAL_HS_CAL_500NA_WE_OFFSET = 17;
        constexpr   int RLY_CAL_HS_CAL_500NA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HS_CAL_500NA = 0x10000;
        constexpr   int RLY_CAL_HS_CAL_500NA_OFFSET = 16;
        constexpr   int RLY_CAL_HS_CAL_500NA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_GANGING_WE = 0x8000;
        constexpr   int RLY_CAL_HF_CAL_GANGING_WE_OFFSET = 15;
        constexpr   int RLY_CAL_HF_CAL_GANGING_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_GANGING = 0x4000;
        constexpr   int RLY_CAL_HF_CAL_GANGING_OFFSET = 14;
        constexpr   int RLY_CAL_HF_CAL_GANGING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500MA_WE = 0x2000;
        constexpr   int RLY_CAL_HF_CAL_500MA_WE_OFFSET = 13;
        constexpr   int RLY_CAL_HF_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500MA = 0x1000;
        constexpr   int RLY_CAL_HF_CAL_500MA_OFFSET = 12;
        constexpr   int RLY_CAL_HF_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_50MA_WE = 0x800;
        constexpr   int RLY_CAL_HF_CAL_50MA_WE_OFFSET = 11;
        constexpr   int RLY_CAL_HF_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_50MA = 0x400;
        constexpr   int RLY_CAL_HF_CAL_50MA_OFFSET = 10;
        constexpr   int RLY_CAL_HF_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_5MA_WE = 0x200;
        constexpr   int RLY_CAL_HF_CAL_5MA_WE_OFFSET = 9;
        constexpr   int RLY_CAL_HF_CAL_5MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_5MA = 0x100;
        constexpr   int RLY_CAL_HF_CAL_5MA_OFFSET = 8;
        constexpr   int RLY_CAL_HF_CAL_5MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500UA_WE = 0x80;
        constexpr   int RLY_CAL_HF_CAL_500UA_WE_OFFSET = 7;
        constexpr   int RLY_CAL_HF_CAL_500UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500UA = 0x40;
        constexpr   int RLY_CAL_HF_CAL_500UA_OFFSET = 6;
        constexpr   int RLY_CAL_HF_CAL_500UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_50UA_WE = 0x20;
        constexpr   int RLY_CAL_HF_CAL_50UA_WE_OFFSET = 5;
        constexpr   int RLY_CAL_HF_CAL_50UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_50UA = 0x10;
        constexpr   int RLY_CAL_HF_CAL_50UA_OFFSET = 4;
        constexpr   int RLY_CAL_HF_CAL_50UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_5UA_WE = 0x8;
        constexpr   int RLY_CAL_HF_CAL_5UA_WE_OFFSET = 3;
        constexpr   int RLY_CAL_HF_CAL_5UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_5UA = 0x4;
        constexpr   int RLY_CAL_HF_CAL_5UA_OFFSET = 2;
        constexpr   int RLY_CAL_HF_CAL_5UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500NA_WE = 0x2;
        constexpr   int RLY_CAL_HF_CAL_500NA_WE_OFFSET = 1;
        constexpr   int RLY_CAL_HF_CAL_500NA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CAL_HF_CAL_500NA = 0x1;
        constexpr   int RLY_CAL_HF_CAL_500NA_OFFSET = 0;
        constexpr   int RLY_CAL_HF_CAL_500NA_RESET = 0x0;
        // Definitions for CAL_rev0::IO_PREV
        constexpr  XDB::REG_ADDR_TYPE IO_PREV = 0x80c;
        constexpr   int  IO_PREV_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE IO_PREV_VAL = 0x3ffff;
        constexpr   int IO_PREV_VAL_OFFSET = 0;
        constexpr   int IO_PREV_VAL_RESET = 0x0;
        // Definitions for CAL_rev0::IO_PREV_P
        constexpr  XDB::REG_ADDR_TYPE IO_PREV_P = 0x810;
        constexpr   XDB::REG_MASK_TYPE IO_PREV_P_PTR = 0x7;
        constexpr   int IO_PREV_P_PTR_OFFSET = 0;
        constexpr   int IO_PREV_P_PTR_RESET = 0x0;
      // End Module CAL
      // Begin Module XADC
        // Definitions for XADC_rev0::XADC_CSR
        constexpr  XDB::REG_ADDR_TYPE XADC_CSR = 0x900;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_DBG_AMUX_WE = 0x800;
        constexpr   int XADC_CSR_DBG_AMUX_WE_OFFSET = 11;
        constexpr   int XADC_CSR_DBG_AMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_DBG_AMUX_EN = 0x400;
        constexpr   int XADC_CSR_DBG_AMUX_EN_OFFSET = 10;
        constexpr   int XADC_CSR_DBG_AMUX_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_DBG_AMUX = 0x3c0;
        constexpr   int XADC_CSR_DBG_AMUX_OFFSET = 6;
        constexpr   int XADC_CSR_DBG_AMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_STIME_WE = 0x20;
        constexpr   int XADC_CSR_STIME_WE_OFFSET = 5;
        constexpr   int XADC_CSR_STIME_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_STIME = 0x18;
        constexpr   int XADC_CSR_STIME_OFFSET = 3;
        constexpr   int XADC_CSR_STIME_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_AVG_WE = 0x4;
        constexpr   int XADC_CSR_AVG_WE_OFFSET = 2;
        constexpr   int XADC_CSR_AVG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_AVG = 0x3;
        constexpr   int XADC_CSR_AVG_OFFSET = 0;
        constexpr   int XADC_CSR_AVG_RESET = 0x3;
        // Definitions for XADC_rev0::XADC_READ
        constexpr  XDB::REG_ADDR_TYPE XADC_READ = 0x904;
        constexpr   XDB::REG_MASK_TYPE XADC_READ_VAL = 0xfff;
        constexpr   int XADC_READ_VAL_OFFSET = 0;
        constexpr   int XADC_READ_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE XADC_READ_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE XADC_READ_VAL_RANGE[] = {"PADEGC", "PRAILV", "NRAILV", "FDEGC", "VICDEGC", 0};
        constexpr   double XADC_READ_VAL_LSB = 49.82e-3;
        constexpr   double XADC_READ_VAL_LSB_arr[] = {49.82e-3, 12.91628e-3, -12.45117e-3, -131.97e-3, 123e-3};
        // Definitions for XADC_rev0::XADC_READ_P
        constexpr  XDB::REG_ADDR_TYPE XADC_READ_P = 0x908;
        constexpr   XDB::REG_MASK_TYPE XADC_READ_P_PTR = 0x3f;
        constexpr   int XADC_READ_P_PTR_OFFSET = 0;
        constexpr   int XADC_READ_P_PTR_RESET = 0x0;
      // End Module XADC
      // Begin Module DDRMEM
        // Definitions for DDRMEM_rev0::DDR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_CSR = 0xa00;
        constexpr   int  DDR_BIST_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR_WE = 0x200;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR = 0x180;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_OFFSET = 7;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_ERR = 0x10;
        constexpr   int DDR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int DDR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int DDR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int DDR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int DDR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int DDR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_START = 0x1;
        constexpr   int DDR_BIST_CSR_START_OFFSET = 0;
        constexpr   int DDR_BIST_CSR_START_RESET = 0x1;
        // Definitions for DDRMEM_rev0::DDR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_DPTH = 0xa04;
        constexpr   int  DDR_BIST_DPTH_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_DPTH_DEPTH = 0xfffffff;
        constexpr   int DDR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int DDR_BIST_DPTH_DEPTH_RESET = 0x7fffff8;
        // Definitions for DDRMEM_rev0::DDR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_EADR = 0xa08;
        constexpr   int  DDR_BIST_EADR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_EADR_ADDR = 0xfffffff;
        constexpr   int DDR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int DDR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for DDRMEM_rev0::DDR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_EDAT = 0xa0c;
        constexpr   int  DDR_BIST_EDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int DDR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int DDR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for DDRMEM_rev0::RDSIZE
        constexpr  XDB::REG_ADDR_TYPE RDSIZE = 0xa10;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_ENABLE_WE = 0x80000000;
        constexpr   int RDSIZE_ENABLE_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_ENABLE = 0x40000000;
        constexpr   int RDSIZE_ENABLE_OFFSET = 30;
        constexpr   int RDSIZE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_VAL_WE = 0x20000000;
        constexpr   int RDSIZE_VAL_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_VAL = 0x1fffffff;
        constexpr   int RDSIZE_VAL_OFFSET = 0;
        constexpr   int RDSIZE_VAL_RESET = 0x0;
        // Definitions for DDRMEM_rev0::DDRDAT
        constexpr  XDB::REG_ADDR_TYPE DDRDAT = 0xa14;
        constexpr   int  DDRDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDRDAT_VAL = 0xffffffff;
        constexpr   int DDRDAT_VAL_OFFSET = 0;
        constexpr   int DDRDAT_VAL_RESET = 0x0;
        // Definitions for DDRMEM_rev0::DDRDAT_P
        constexpr  XDB::REG_ADDR_TYPE DDRDAT_P = 0xa18;
        constexpr   int  DDRDAT_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDRDAT_P_ADR = 0x1ffffff;
        constexpr   int DDRDAT_P_ADR_OFFSET = 0;
        constexpr   int DDRDAT_P_ADR_RESET = 0x0;
        // Definitions for DDRMEM_rev0::DDR_CH_OFFSET
        constexpr  XDB::REG_ADDR_TYPE DDR_CH_OFFSET = 0xa1c;
        constexpr   XDB::REG_MASK_TYPE DDR_CH_OFFSET_OFFSET = 0x1ffffff;
        constexpr   int DDR_CH_OFFSET_OFFSET_OFFSET = 0;
        constexpr   int DDR_CH_OFFSET_OFFSET_RESET = 0x1b8000;
        // Definitions for DDRMEM_rev0::DDR_CH_P
        constexpr  XDB::REG_ADDR_TYPE DDR_CH_P = 0xa20;
        XDB__REG_STRING_TYPE  DDR_CH_P_RESOURCES = "0,2..31";
        constexpr   XDB::REG_MASK_TYPE DDR_CH_P_ADR = 0x1ffffff;
        constexpr   int DDR_CH_P_ADR_OFFSET = 0;
        constexpr   int DDR_CH_P_ADR_RESET = 0x0;
      // End Module DDRMEM
      // Begin Module LBILA
        // Definitions for LBILA_rev0::ILA_CSR
        constexpr  XDB::REG_ADDR_TYPE ILA_CSR = 0x1f00;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DRST = 0x80000000;
        constexpr   int ILA_CSR_DRST_OFFSET = 31;
        constexpr   int ILA_CSR_DRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXB = 0x1f000000;
        constexpr   int ILA_CSR_MXB_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXP = 0xf00000;
        constexpr   int ILA_CSR_MXP_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN_WE = 0x20000;
        constexpr   int ILA_CSR_LEN_WE_OFFSET = 17;
        constexpr   int ILA_CSR_LEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN = 0x1fff0;
        constexpr   int ILA_CSR_LEN_OFFSET = 4;
        constexpr   int ILA_CSR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DONE = 0x8;
        constexpr   int ILA_CSR_DONE_OFFSET = 3;
        constexpr   int ILA_CSR_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_TRGD = 0x4;
        constexpr   int ILA_CSR_TRGD_OFFSET = 2;
        constexpr   int ILA_CSR_TRGD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM_WE = 0x2;
        constexpr   int ILA_CSR_ARM_WE_OFFSET = 1;
        constexpr   int ILA_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM = 0x1;
        constexpr   int ILA_CSR_ARM_OFFSET = 0;
        constexpr   int ILA_CSR_ARM_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT_P
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT_P = 0x1f04;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK_WE = 0x80000;
        constexpr   int ILA_DAT_P_BLOCK_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK = 0x7c000;
        constexpr   int ILA_DAT_P_BLOCK_OFFSET = 14;
        constexpr   int ILA_DAT_P_BLOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR_WE = 0x2000;
        constexpr   int ILA_DAT_P_PTR_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR = 0x1fff;
        constexpr   int ILA_DAT_P_PTR_OFFSET = 0;
        constexpr   int ILA_DAT_P_PTR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT = 0x1f08;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_DAT = 0xffffffff;
        constexpr   int ILA_DAT_DAT_OFFSET = 0;
        constexpr   int ILA_DAT_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_LOC
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_LOC = 0x1f0c;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_LOC_ADR = 0x1fff;
        constexpr   int ILA_TRG_LOC_ADR_OFFSET = 0;
        constexpr   int ILA_TRG_LOC_ADR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_VAL
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_VAL = 0x1f10;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_VAL_DAT = 0xffffffff;
        constexpr   int ILA_TRG_VAL_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_VAL_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_MSK
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_MSK = 0x1f14;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_MSK_DAT = 0xffffffff;
        constexpr   int ILA_TRG_MSK_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_MSK_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_HO
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_HO = 0x1f18;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_MATCHNUM = 0xffff0000;
        constexpr   int ILA_TRG_HO_MATCHNUM_OFFSET = 16;
        constexpr   int ILA_TRG_HO_MATCHNUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_DAT = 0xffff;
        constexpr   int ILA_TRG_HO_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_HO_DAT_RESET = 0x0;
        // End Module LBILA
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VIC");
            // Module AWG
            myRegs.add(new XDB::RegisterInfo("AWG_CSR", AWG_CSR, "0,2..31", 0xeffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(AWG_CSR_TR_ERR), static_cast<unsigned int>(AWG_CSR_TR_ERR),
                           "WE", static_cast<unsigned int>(AWG_CSR_NUM_LOOPS_EN_WE), static_cast<unsigned int>(AWG_CSR_NUM_LOOPS_EN),
                           "WE", static_cast<unsigned int>(AWG_CSR_TR_WE), static_cast<unsigned int>(AWG_CSR_TR),
                           "WE", static_cast<unsigned int>(AWG_CSR_TYPE_WE), static_cast<unsigned int>(AWG_CSR_TYPE),
                           "WE", static_cast<unsigned int>(AWG_CSR_TR_SRC_WE), static_cast<unsigned int>(AWG_CSR_TR_SRC),
                           "WE", static_cast<unsigned int>(AWG_CSR_ARM_WE), static_cast<unsigned int>(AWG_CSR_ARM),
                           "WE", static_cast<unsigned int>(AWG_CSR_RUN_WE), static_cast<unsigned int>(AWG_CSR_RUN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_END", AWG_END, "0,2..31", 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("AWG_NUM_LOOPS", AWG_NUM_LOOPS, "0,2..31", 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_NUM_LOOPS_LOOPS_WE), static_cast<unsigned int>(AWG_NUM_LOOPS_LOOPS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_NUM_POINTS", AWG_NUM_POINTS, "0,2..31", 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_NUM_POINTS_POINTS_WE), static_cast<unsigned int>(AWG_NUM_POINTS_POINTS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_START", AWG_START, "0,2..31", 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("AWG_STEP_SZ", AWG_STEP_SZ, "0,2..31", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("AWG_TRG_TIMER", AWG_TRG_TIMER, "0,2..31", 0x1ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_TRG_TIMER_VAL_WE), static_cast<unsigned int>(AWG_TRG_TIMER_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_ARB", DBG_AWG_ARB, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_OUTPUT", DBG_AWG_OUTPUT, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_STATE", DBG_AWG_STATE, "0,2..31", 0x0));
            // Module CPI_SegIF_Pg0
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
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE),
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffff));
            // Module CPI_SegRemote_Page31
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR", ITRG_CSR, 0, 0xe7ffffff),
                       new XDB::MemHydrant(8,ITRG_CSR_P,ITRG_CSR_P_NUM),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRB), static_cast<unsigned int>(ITRG_CSR_ERRB),
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRA), static_cast<unsigned int>(ITRG_CSR_ERRA),
                           "RC", static_cast<unsigned int>(ITRG_CSR_DLYIP), static_cast<unsigned int>(ITRG_CSR_DLYIP),
                           "WE", static_cast<unsigned int>(ITRG_CSR_CTR_WE), static_cast<unsigned int>(0x3e00000),
                           "WE", static_cast<unsigned int>(ITRG_CSR_DLY_WE), static_cast<unsigned int>(ITRG_CSR_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR_P", ITRG_CSR_P, 0, 0x77),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_ENEVA_WE), static_cast<unsigned int>(ITRG_CSR_P_ENEVA),
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_NUM_WE), static_cast<unsigned int>(ITRG_CSR_P_NUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBSLV_REV", SBSLV_REV, 0, 0x0));
            // Module GLOBAL
            myRegs.add(new XDB::RegisterInfo("HOTSWITCH_CHK", HOTSWITCH_CHK, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PULSE_STAT", PULSE_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_AWG_BSY", VIC_AWG_BSY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_AWG_TR_STAT", VIC_AWG_TR_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_CAPTURE_TD_STAT", VIC_CAPTURE_TD_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_CHAN_BSY", VIC_CHAN_BSY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_DIG_TR_STAT", VIC_DIG_TR_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_FASTCLP_FCM_ERR", VIC_FASTCLP_FCM_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_GCSR", VIC_GCSR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(VIC_GCSR_LB_PRESENT_OVR_WE), static_cast<unsigned int>(VIC_GCSR_LB_PRESENT_OVR),
                           "WE", static_cast<unsigned int>(VIC_GCSR_LB_PRESENT_OVR_VAL_WE), static_cast<unsigned int>(VIC_GCSR_LB_PRESENT_OVR_VAL),
                           "WE", static_cast<unsigned int>(VIC_GCSR_FCM_PAGE_ERR_EN_WE), static_cast<unsigned int>(VIC_GCSR_FCM_PAGE_ERR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VIC_ICL_ALM", VIC_ICL_ALM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_OVF_STAT", VIC_OVF_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_SAFETY", VIC_SAFETY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_SETTLE", VIC_SETTLE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_STAT", VIC_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VIC_VCL_ALM", VIC_VCL_ALM, 0, 0x0));
            // Module FCM
            myRegs.add(new XDB::RegisterInfo("ACT_SETTLE", ACT_SETTLE, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ACT_SETTLE_TIMEOUT), static_cast<unsigned int>(ACT_SETTLE_TIMEOUT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("COEFF_CAL", COEFF_CAL, "0,2..31", 0x3ffff),
                       new XDB::MemHydrant(512,COEFF_CAL_P,COEFF_CAL_P_PTR));
            myRegs.add(new XDB::RegisterInfo("COEFF_CAL_P", COEFF_CAL_P, "0,2..31", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CHAN_SE", DBG_CHAN_SE, "0,2..31", 0x1fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_CLP_WE), static_cast<unsigned int>(0xf000000),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_BW_SEL_WE), static_cast<unsigned int>(DBG_CHAN_SE_BW_SEL),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_FORCE_WE), static_cast<unsigned int>(0x70000),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_MV_DIV_WE), static_cast<unsigned int>(DBG_CHAN_SE_MV_DIV),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_FV_WE), static_cast<unsigned int>(DBG_CHAN_SE_FV),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_KELVIN_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_PDWN_WE), static_cast<unsigned int>(DBG_CHAN_SE_PDWN),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_AMMETER_COMP_WE), static_cast<unsigned int>(DBG_CHAN_SE_AMMETER_COMP),
                           "WE", static_cast<unsigned int>(DBG_CHAN_SE_VRNG_WE), static_cast<unsigned int>(DBG_CHAN_SE_VRNG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CHAN_SE_PREV", DBG_CHAN_SE_PREV, 0, 0x0),
                       new XDB::MemHydrant(64,DBG_CHAN_SE_PREV_P,DBG_CHAN_SE_PREV_P_PTR));
            myRegs.add(new XDB::RegisterInfo("DBG_CHAN_SE_PREV_P", DBG_CHAN_SE_PREV_P, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("DBG_MEAS_UNF_OVF", DBG_MEAS_UNF_OVF, "0,2-31", 0xc000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_MEAS_UNF_OVF_PER_SAMPLE_WE), static_cast<unsigned int>(DBG_MEAS_UNF_OVF_PER_SAMPLE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_MVD_DATA", DBG_MVD_DATA, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_PA_RNG", DBG_PA_RNG, "0,2..31", 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_PA_RNG_FV_HRNG_WE), static_cast<unsigned int>(DBG_PA_RNG_FV_HRNG),
                           "WE", static_cast<unsigned int>(DBG_PA_RNG_IRANGE_WE), static_cast<unsigned int>(DBG_PA_RNG_IRANGE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_PEND_RANGE", DBG_PEND_RANGE, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_POWER_CHK", DBG_POWER_CHK, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DBG_POWER_CHK_OVERPOWER), static_cast<unsigned int>(DBG_POWER_CHK_OVERPOWER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_PULSE", DBG_PULSE, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_SCRATCH", DBG_SCRATCH, "0,2..31", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE", DBG_SETTLE, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE_MODE_ERR", DBG_SETTLE_MODE_ERR, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE_PREV", DBG_SETTLE_PREV, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_AVG", DIG_AVG, "0,2..31", 0xfff));
            myRegs.add(new XDB::RegisterInfo("DIG_CSR", DIG_CSR, "0,2..31", 0xfff7ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIG_CSR_CLR_SAMPLE_CNT), static_cast<unsigned int>(DIG_CSR_CLR_SAMPLE_CNT),
                           "WE", static_cast<unsigned int>(DIG_CSR_ARM_WE), static_cast<unsigned int>(DIG_CSR_ARM),
                           "WE", static_cast<unsigned int>(DIG_CSR_EN_WE), static_cast<unsigned int>(DIG_CSR_EN),
                           "WE", static_cast<unsigned int>(DIG_CSR_TR_WE), static_cast<unsigned int>(0xf00000),
                           "WE", static_cast<unsigned int>(DIG_CSR_COUNT_WE), static_cast<unsigned int>(DIG_CSR_COUNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_ID", DIG_ID, "0,2..31", 0xfffff));
            myRegs.add(new XDB::RegisterInfo("DIG_MI_DATA", DIG_MI_DATA, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MI_DATA_OVF_UNF), static_cast<unsigned int>(DIG_MI_DATA_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_MV_DATA", DIG_MV_DATA, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MV_DATA_OVF_UNF), static_cast<unsigned int>(DIG_MV_DATA_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_START", DIG_START, "0,2..31", 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("DIG_STEP", DIG_STEP, "0,2..31", 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_STEP_STEP_WE), static_cast<unsigned int>(DIG_STEP_STEP),
                           "WE", static_cast<unsigned int>(DIG_STEP_DLY_WE), static_cast<unsigned int>(DIG_STEP_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FCM_CSR", FCM_CSR, "0,2..31", 0xfffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FCM_CSR_BW_WE), static_cast<unsigned int>(FCM_CSR_BW),
                           "WE", static_cast<unsigned int>(FCM_CSR_CAL_BYPASS_WE), static_cast<unsigned int>(FCM_CSR_CAL_BYPASS),
                           "WE", static_cast<unsigned int>(FCM_CSR_GANG_WE), static_cast<unsigned int>(FCM_CSR_GANG),
                           "WE", static_cast<unsigned int>(FCM_CSR_AMC_WE), static_cast<unsigned int>(FCM_CSR_AMC),
                           "WE", static_cast<unsigned int>(FCM_CSR_FV_RNG_WE), static_cast<unsigned int>(FCM_CSR_FV_RNG),
                           "WE", static_cast<unsigned int>(FCM_CSR_MVD_RNG_WE), static_cast<unsigned int>(FCM_CSR_MVD_RNG),
                           "WE", static_cast<unsigned int>(FCM_CSR_MV_RNG_WE), static_cast<unsigned int>(FCM_CSR_MV_RNG),
                           "WE", static_cast<unsigned int>(FCM_CSR_IRNG_WE), static_cast<unsigned int>(FCM_CSR_IRNG),
                           "WE", static_cast<unsigned int>(FCM_CSR_FV_MODE_WE), static_cast<unsigned int>(FCM_CSR_FV_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FI_COR", FI_COR, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FI_COR_OVF_UNF), static_cast<unsigned int>(FI_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FI_REF", FI_REF, "0,2..31", 0xffff));
            myRegs.add(new XDB::RegisterInfo("FV_COR", FV_COR, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FV_COR_OVF_UNF), static_cast<unsigned int>(FV_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FV_REF", FV_REF, "0,2..31", 0xffff));
            myRegs.add(new XDB::RegisterInfo("ICL_COR", ICL_COR, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ICL_COR_OVF_UNF), static_cast<unsigned int>(ICL_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ICL_REF", ICL_REF, "0,2..31", 0x7fff7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ICL_REF_SNK_WE), static_cast<unsigned int>(ICL_REF_SNK),
                           "WE", static_cast<unsigned int>(ICL_REF_SRC_WE), static_cast<unsigned int>(ICL_REF_SRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INT_DISCON_CTL", INT_DISCON_CTL, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(INT_DISCON_CTL_FV_RNG_TMR_WE), static_cast<unsigned int>(INT_DISCON_CTL_FV_RNG_TMR),
                           "WE", static_cast<unsigned int>(INT_DISCON_CTL_FV_MODE_TMR_WE), static_cast<unsigned int>(INT_DISCON_CTL_FV_MODE_TMR),
                           "WE", static_cast<unsigned int>(INT_DISCON_CTL_IRNG_TMR_WE), static_cast<unsigned int>(INT_DISCON_CTL_IRNG_TMR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAMPLE_CNT", SAMPLE_CNT, "0,2..31", 0xc0000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SAMPLE_CNT_DIG_TR_ERR), static_cast<unsigned int>(SAMPLE_CNT_DIG_TR_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SETTLE_CTL", SETTLE_CTL, "0,2..31", 0xc0002001),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SETTLE_CTL_CAPTURE_EN_WE), static_cast<unsigned int>(SETTLE_CTL_CAPTURE_EN),
                           "RC", static_cast<unsigned int>(SETTLE_CTL_RANGE_ERR), static_cast<unsigned int>(SETTLE_CTL_RANGE_ERR),
                           "RC", static_cast<unsigned int>(SETTLE_CTL_CAPTURE_COMPLETE), static_cast<unsigned int>(SETTLE_CTL_CAPTURE_COMPLETE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_CMPH", TM_CMPH, "0,2..31", 0x7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_CMPH_MVMI_WE), static_cast<unsigned int>(TM_CMPH_MVMI),
                           "WE", static_cast<unsigned int>(TM_CMPH_VAL_WE), static_cast<unsigned int>(TM_CMPH_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_CMPL", TM_CMPL, "0,2..31", 0x7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_CMPL_MVMI_WE), static_cast<unsigned int>(TM_CMPL_MVMI),
                           "WE", static_cast<unsigned int>(TM_CMPL_VAL_WE), static_cast<unsigned int>(TM_CMPL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VCL_COR", VCL_COR, "0,2..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(VCL_COR_OVF_UNF), static_cast<unsigned int>(VCL_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VCL_REF", VCL_REF, "0,2..31", 0x7fff7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(VCL_REF_LO_WE), static_cast<unsigned int>(VCL_REF_LO),
                           "WE", static_cast<unsigned int>(VCL_REF_HI_WE), static_cast<unsigned int>(VCL_REF_HI), static_cast<const char*>(0)));
            // Module RAIL
            myRegs.add(new XDB::RegisterInfo("CH_MAX", CH_MAX, 0, 0xc0001fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_MAX_FIXED_RAIL_WE), static_cast<unsigned int>(CH_MAX_FIXED_RAIL),
                           "WE", static_cast<unsigned int>(CH_MAX_POWER_WE), static_cast<unsigned int>(CH_MAX_POWER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_QUIESCENT", DBG_QUIESCENT, "0,8..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_RAIL_DAC", DBG_RAIL_DAC, "0,8..15", 0xffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DBG_RAIL_DAC_CMD), static_cast<unsigned int>(DBG_RAIL_DAC_CMD),
                           "W", static_cast<unsigned int>(DBG_RAIL_DAC_ADDR), static_cast<unsigned int>(DBG_RAIL_DAC_ADDR),
                           "W", static_cast<unsigned int>(DBG_RAIL_DAC_DATA), static_cast<unsigned int>(DBG_RAIL_DAC_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_RAIL_DAC_PREV", DBG_RAIL_DAC_PREV, "0,8..15", 0x0));
            myRegs.add(new XDB::RegisterInfo("RAIL_COR", RAIL_COR, "0,8..31", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RAIL_COR_OVF_UNF), static_cast<unsigned int>(RAIL_COR_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_CSR", RAIL_CSR, 0, 0xfde),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR4), static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR4),
                           "RC", static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR3), static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR3),
                           "RC", static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR2), static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR2),
                           "RC", static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR1), static_cast<unsigned int>(RAIL_CSR_HVAUTHZD_ERR1),
                           "WE", static_cast<unsigned int>(RAIL_CSR_RAIL_CAL_EN_WE), static_cast<unsigned int>(RAIL_CSR_RAIL_CAL_EN),
                           "WE", static_cast<unsigned int>(RAIL_CSR_SLOW_SPI_WE), static_cast<unsigned int>(RAIL_CSR_SLOW_SPI),
                           "WE", static_cast<unsigned int>(RAIL_CSR_BYPASS_WE), static_cast<unsigned int>(RAIL_CSR_BYPASS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_DCSYNC_CMP", RAIL_DCSYNC_CMP, 0, 0x7fff7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_CMP_POS_WE), static_cast<unsigned int>(RAIL_DCSYNC_CMP_POS),
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_CMP_NEG_WE), static_cast<unsigned int>(RAIL_DCSYNC_CMP_NEG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_DCSYNC_NEG", RAIL_DCSYNC_NEG, 0, 0x7ff07ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_NEG_HI_WE), static_cast<unsigned int>(RAIL_DCSYNC_NEG_HI),
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_NEG_LO_WE), static_cast<unsigned int>(RAIL_DCSYNC_NEG_LO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_DCSYNC_POS", RAIL_DCSYNC_POS, 0, 0x7ff07ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_POS_HI_WE), static_cast<unsigned int>(RAIL_DCSYNC_POS_HI),
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_POS_LO_WE), static_cast<unsigned int>(RAIL_DCSYNC_POS_LO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_DCSYNC_RAMP", RAIL_DCSYNC_RAMP, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_RAMP_STEP_WE), static_cast<unsigned int>(RAIL_DCSYNC_RAMP_STEP),
                           "WE", static_cast<unsigned int>(RAIL_DCSYNC_RAMP_SKIP_WE), static_cast<unsigned int>(RAIL_DCSYNC_RAMP_SKIP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_IQ", RAIL_IQ, 0, 0x7ff07ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_IQ_IQ2_WE), static_cast<unsigned int>(RAIL_IQ_IQ2),
                           "WE", static_cast<unsigned int>(RAIL_IQ_IQ1_WE), static_cast<unsigned int>(RAIL_IQ_IQ1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_NEG_COEFF", RAIL_NEG_COEFF, "0,8..31", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_NEG_COEFF_GAIN_WE), static_cast<unsigned int>(RAIL_NEG_COEFF_GAIN),
                           "WE", static_cast<unsigned int>(RAIL_NEG_COEFF_OFFSET_WE), static_cast<unsigned int>(RAIL_NEG_COEFF_OFFSET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_OVF_LIM", RAIL_OVF_LIM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RAIL_POS_COEFF", RAIL_POS_COEFF, "0,8..31", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_POS_COEFF_GAIN_WE), static_cast<unsigned int>(RAIL_POS_COEFF_GAIN),
                           "WE", static_cast<unsigned int>(RAIL_POS_COEFF_OFFSET_WE), static_cast<unsigned int>(RAIL_POS_COEFF_OFFSET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_REF", RAIL_REF, "0,8..31", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_REF_EN100_WE), static_cast<unsigned int>(RAIL_REF_EN100),
                           "WE", static_cast<unsigned int>(RAIL_REF_POS_WE), static_cast<unsigned int>(RAIL_REF_POS),
                           "WE", static_cast<unsigned int>(RAIL_REF_NEG_WE), static_cast<unsigned int>(RAIL_REF_NEG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_TIMERS", RAIL_TIMERS, 0, 0x3fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RAIL_TIMERS_RAMP_WE), static_cast<unsigned int>(RAIL_TIMERS_RAMP),
                           "WE", static_cast<unsigned int>(RAIL_TIMERS_HOLDOFF_WE), static_cast<unsigned int>(RAIL_TIMERS_HOLDOFF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RAIL_VBOOST", RAIL_VBOOST, 0, 0x3fff));
            // Module CONNECT
            myRegs.add(new XDB::RegisterInfo("CONNECT_CSR", CONNECT_CSR, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CONNECT_CSR_PS_DLY_WE), static_cast<unsigned int>(CONNECT_CSR_PS_DLY),
                           "WE", static_cast<unsigned int>(CONNECT_CSR_POWER_SAVE_WE), static_cast<unsigned int>(CONNECT_CSR_POWER_SAVE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CON", DBG_CON, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_CON_TIME", DBG_CON_TIME, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_GATE0", DBG_GATE0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_GATE1", DBG_GATE1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_RSRC", DBG_RSRC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DUT_CONNECT", DUT_CONNECT, "0,2..31", 0x80007fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DUT_CONNECT_UPD_INV), static_cast<unsigned int>(DUT_CONNECT_UPD_INV),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_KELVIN_TEST_EN_WE), static_cast<unsigned int>(DUT_CONNECT_KELVIN_TEST_EN),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_MODE_WE), static_cast<unsigned int>(DUT_CONNECT_MODE),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_GATE_MODE_WE), static_cast<unsigned int>(DUT_CONNECT_GATE_MODE),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_GATE_WE), static_cast<unsigned int>(DUT_CONNECT_GATE),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_CON_H_WE), static_cast<unsigned int>(DUT_CONNECT_CON_H),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_CON_L_WE), static_cast<unsigned int>(DUT_CONNECT_CON_L), static_cast<const char*>(0)));
            // Module CNV_CTL
            myRegs.add(new XDB::RegisterInfo("CONVERTER_STAT", CONVERTER_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DAC_CSR", DAC_CSR, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DAC_CSR_SLOW_SPI_WE), static_cast<unsigned int>(DAC_CSR_SLOW_SPI),
                           "WE", static_cast<unsigned int>(DAC_CSR_LDAC_DLY_WE), static_cast<unsigned int>(DAC_CSR_LDAC_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_ADC_IDLY", DBG_ADC_IDLY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DBG_CDAC", DBG_CDAC, "0,8..31", 0x8fffff));
            myRegs.add(new XDB::RegisterInfo("DBG_CDAC_PREV", DBG_CDAC_PREV, "0,8..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_FDAC", DBG_FDAC, "0,8..31", 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DBG_FDAC_PREV", DBG_FDAC_PREV, "0,8..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_MVD_SSPAN", DBG_MVD_SSPAN, "0,16..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_CSR", FORCE_DAC_CSR, "0,8..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("MVD_ADC_CSR", MVD_ADC_CSR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MVD_ADC_CSR_MVD_ADC_ACT_WE), static_cast<unsigned int>(0x7fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MVD_SAMPLE_INT", MVD_SAMPLE_INT, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MVD_SAMPLE_INT_VAL_WE), static_cast<unsigned int>(MVD_SAMPLE_INT_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VI_ADC_CSR", VI_ADC_CSR, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(VI_ADC_CSR_CNV_DLY_WE), static_cast<unsigned int>(VI_ADC_CSR_CNV_DLY),
                           "WE", static_cast<unsigned int>(VI_ADC_CSR_EN_CH_ADC_CVT_WE), static_cast<unsigned int>(VI_ADC_CSR_EN_CH_ADC_CVT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VI_ADC_DATA", VI_ADC_DATA, "0,2..31", 0x0));
            // Module TMU
            myRegs.add(new XDB::RegisterInfo("TM_CMP_STAT", TM_CMP_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TM_FREQ_CSR", TM_FREQ_CSR, 0, 0x1c),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_FREQ_CSR_EN_WE), static_cast<unsigned int>(TM_FREQ_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_FREQ_CTR", TM_FREQ_CTR, "0,2..31", 0x1e0000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_FREQ_CTR_EN_WE), static_cast<unsigned int>(TM_FREQ_CTR_EN),
                           "WE", static_cast<unsigned int>(TM_FREQ_CTR_CMP_WE), static_cast<unsigned int>(TM_FREQ_CTR_CMP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_FREQ_GATE", TM_FREQ_GATE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TM_GATE_DLY", TM_GATE_DLY, "0,2..31", 0xff));
            myRegs.add(new XDB::RegisterInfo("TM_TRIG_CFG", TM_TRIG_CFG, 0, 0x3f7cffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_TRIG_CFG_C_WE), static_cast<unsigned int>(0x1e000000),
                           "WE", static_cast<unsigned int>(TM_TRIG_CFG_TR_WE), static_cast<unsigned int>(0x780000),
                           "WE", static_cast<unsigned int>(TM_TRIG_CFG_CHAN_EN_WE), static_cast<unsigned int>(TM_TRIG_CFG_CHAN_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_CSR", TM_TSU_CSR, 0, 0x3fc),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_TSU_CSR_TRG_WE), static_cast<unsigned int>(TM_TSU_CSR_TRG),
                           "WE", static_cast<unsigned int>(TM_TSU_CSR_EN_WE), static_cast<unsigned int>(TM_TSU_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_MEM", TM_TSU_MEM, "0,2..31", 0xfffffff),
                       new XDB::MemHydrant(512,TM_TSU_PTR,TM_TSU_PTR_ADR));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_MODE", TM_TSU_MODE, "0,2..31", 0xf8fbffc0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_TSU_MODE_C_WE), static_cast<unsigned int>(0x78000000),
                           "WE", static_cast<unsigned int>(TM_TSU_MODE_REC_WE), static_cast<unsigned int>(0x780000),
                           "WE", static_cast<unsigned int>(TM_TSU_MODE_REQS_WE), static_cast<unsigned int>(TM_TSU_MODE_REQS),
                           "RC", static_cast<unsigned int>(TM_TSU_MODE_MAX), static_cast<unsigned int>(TM_TSU_MODE_MAX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_PTR", TM_TSU_PTR, "0,2..31", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TM_TSU_STMP", TM_TSU_STMP, 0, 0x0));
            // Module CAL
            myRegs.add(new XDB::RegisterInfo("IORLY_SE", IORLY_SE, "0,2..31", 0x403fffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(IORLY_SE_TEST_SDO), static_cast<unsigned int>(IORLY_SE_TEST_SDO),
                           "WE", static_cast<unsigned int>(IORLY_SE_HS_CLS_L_WE), static_cast<unsigned int>(IORLY_SE_HS_CLS_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_HF_CAL_WE), static_cast<unsigned int>(IORLY_SE_HF_CAL),
                           "WE", static_cast<unsigned int>(IORLY_SE_HS_CAL_L_WE), static_cast<unsigned int>(IORLY_SE_HS_CAL_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_LS_CAL_L_WE), static_cast<unsigned int>(IORLY_SE_LS_CAL_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_A_ALT_WE), static_cast<unsigned int>(IORLY_SE_A_ALT),
                           "WE", static_cast<unsigned int>(IORLY_SE_INST_HF_WE), static_cast<unsigned int>(IORLY_SE_INST_HF),
                           "WE", static_cast<unsigned int>(IORLY_SE_B_HF_WE), static_cast<unsigned int>(IORLY_SE_B_HF),
                           "WE", static_cast<unsigned int>(IORLY_SE_A_HF_WE), static_cast<unsigned int>(IORLY_SE_A_HF),
                           "WE", static_cast<unsigned int>(IORLY_SE_B_HS_L_WE), static_cast<unsigned int>(IORLY_SE_B_HS_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_A_HS_L_WE), static_cast<unsigned int>(IORLY_SE_A_HS_L),
                           "WE", static_cast<unsigned int>(IORLY_SE_A_LS_L_WE), static_cast<unsigned int>(IORLY_SE_A_LS_L), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IO_PREV", IO_PREV, 0, 0x0),
                       new XDB::MemHydrant(7,IO_PREV_P,IO_PREV_P_PTR));
            myRegs.add(new XDB::RegisterInfo("IO_PREV_P", IO_PREV_P, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("RLY_CAL", RLY_CAL, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_GANGING_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_GANGING),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_500MA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_500MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_50MA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_50MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_5MA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_5MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_500UA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_500UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_50UA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_50UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_5UA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_5UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HS_CAL_500NA_WE), static_cast<unsigned int>(RLY_CAL_HS_CAL_500NA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_GANGING_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_GANGING),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_500MA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_500MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_50MA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_50MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_5MA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_5MA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_500UA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_500UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_50UA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_50UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_5UA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_5UA),
                           "WE", static_cast<unsigned int>(RLY_CAL_HF_CAL_500NA_WE), static_cast<unsigned int>(RLY_CAL_HF_CAL_500NA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SW_CAL", SW_CAL, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SW_CAL_HS_LS_MUX_0_WE), static_cast<unsigned int>(SW_CAL_HS_LS_MUX_0),
                           "WE", static_cast<unsigned int>(SW_CAL_HS_LS_MUX_1_WE), static_cast<unsigned int>(SW_CAL_HS_LS_MUX_1),
                           "WE", static_cast<unsigned int>(SW_CAL_HS_LS_MUX_2_WE), static_cast<unsigned int>(SW_CAL_HS_LS_MUX_2),
                           "WE", static_cast<unsigned int>(SW_CAL_HS_LS_CAL_L_WE), static_cast<unsigned int>(SW_CAL_HS_LS_CAL_L),
                           "WE", static_cast<unsigned int>(SW_CAL_HF_LF_CAL_WE), static_cast<unsigned int>(SW_CAL_HF_LF_CAL), static_cast<const char*>(0)));
            // Module XADC
            myRegs.add(new XDB::RegisterInfo("XADC_CSR", XADC_CSR, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XADC_CSR_DBG_AMUX_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(XADC_CSR_STIME_WE), static_cast<unsigned int>(XADC_CSR_STIME),
                           "WE", static_cast<unsigned int>(XADC_CSR_AVG_WE), static_cast<unsigned int>(XADC_CSR_AVG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XADC_READ", XADC_READ, 0, 0x0),
                       new XDB::MemHydrant(64,XADC_READ_P,XADC_READ_P_PTR));
            myRegs.add(new XDB::RegisterInfo("XADC_READ_P", XADC_READ_P, 0, 0x3f));
            // Module DDRMEM
            myRegs.add(new XDB::RegisterInfo("DDRDAT", DDRDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(131072,DDRDAT_P,DDRDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DDRDAT_P", DDRDAT_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_CSR", DDR_BIST_CSR, 0, 0x38f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DDR_BIST_CSR_EDAT_PTR_WE), static_cast<unsigned int>(DDR_BIST_CSR_EDAT_PTR),
                           "WE", static_cast<unsigned int>(DDR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(DDR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_DPTH", DDR_BIST_DPTH, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EADR", DDR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EDAT", DDR_BIST_EDAT, 0, 0x0),
                       new XDB::MemHydrant(2,DDR_BIST_CSR,DDR_BIST_CSR_EDAT_PTR));
            myRegs.add(new XDB::RegisterInfo("DDR_CH_OFFSET", DDR_CH_OFFSET, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_CH_P", DDR_CH_P, "0,2..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("RDSIZE", RDSIZE, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RDSIZE_ENABLE_WE), static_cast<unsigned int>(RDSIZE_ENABLE),
                           "WE", static_cast<unsigned int>(RDSIZE_VAL_WE), static_cast<unsigned int>(RDSIZE_VAL), static_cast<const char*>(0)));
            // Module LBILA
            myRegs.add(new XDB::RegisterInfo("ILA_CSR", ILA_CSR, 0, 0x8003fff3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(ILA_CSR_DRST), static_cast<unsigned int>(ILA_CSR_DRST),
                           "WE", static_cast<unsigned int>(ILA_CSR_LEN_WE), static_cast<unsigned int>(ILA_CSR_LEN),
                           "WE", static_cast<unsigned int>(ILA_CSR_ARM_WE), static_cast<unsigned int>(ILA_CSR_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT", ILA_DAT, 0, 0x0),
                       new XDB::MemHydrant(64,ILA_DAT_P,ILA_DAT_P_PTR));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT_P", ILA_DAT_P, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ILA_DAT_P_BLOCK_WE), static_cast<unsigned int>(ILA_DAT_P_BLOCK),
                           "WE", static_cast<unsigned int>(ILA_DAT_P_PTR_WE), static_cast<unsigned int>(ILA_DAT_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_HO", ILA_TRG_HO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_LOC", ILA_TRG_LOC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_MSK", ILA_TRG_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(32,ILA_DAT_P,ILA_DAT_P_BLOCK));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_VAL", ILA_TRG_VAL, 0, 0xffffffff),
                       new XDB::MemHydrant(32,ILA_DAT_P,ILA_DAT_P_BLOCK));
        }
#endif // INSTALL_REGTABLE
      } // End VIC
      namespace RSC { 
     // Begin Module RSC_CTRL
        // Definitions for RSC_CTRL::RSC_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_CSR = 0x1d00;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_OVF = 0x1000000;
        constexpr   int RSC_CSR_FIFO_OVF_OFFSET = 24;
        constexpr   int RSC_CSR_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_UNF = 0x800000;
        constexpr   int RSC_CSR_FIFO_UNF_OFFSET = 23;
        constexpr   int RSC_CSR_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_FULL = 0x200000;
        constexpr   int RSC_CSR_FIFO_FULL_OFFSET = 21;
        constexpr   int RSC_CSR_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_EMPTY = 0x100000;
        constexpr   int RSC_CSR_FIFO_EMPTY_OFFSET = 20;
        constexpr   int RSC_CSR_FIFO_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_ACCU_BSY = 0x80000;
        constexpr   int RSC_CSR_ACCU_BSY_OFFSET = 19;
        constexpr   int RSC_CSR_ACCU_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_BSY = 0x40000;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_OFFSET = 18;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_BSY = 0x20000;
        constexpr   int RSC_CSR_I2C_BSY_OFFSET = 17;
        constexpr   int RSC_CSR_I2C_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_BSY = 0x10000;
        constexpr   int RSC_CSR_RSC_BSY_OFFSET = 16;
        constexpr   int RSC_CSR_RSC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_RST = 0x20;
        constexpr   int RSC_CSR_I2C_CTRL_RST_OFFSET = 5;
        constexpr   int RSC_CSR_I2C_CTRL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_RST = 0x10;
        constexpr   int RSC_CSR_RSC_RST_OFFSET = 4;
        constexpr   int RSC_CSR_RSC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE_WE = 0x8;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_OFFSET = 3;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE = 0x4;
        constexpr   int RSC_CSR_FACTORY_MODE_OFFSET = 2;
        constexpr   int RSC_CSR_FACTORY_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_STORE_ALL = 0x1;
        constexpr   int RSC_CSR_STORE_ALL_OFFSET = 0;
        constexpr   int RSC_CSR_STORE_ALL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_CPI_FIFO
        constexpr  XDB::REG_ADDR_TYPE RSC_CPI_FIFO = 0x1d04;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_FIFO_WR = 0xfe000000;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_OFFSET = 25;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_STORE_ALL = 0x1e00000;
        constexpr   int RSC_CPI_FIFO_CNT_STORE_ALL_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_DATA = 0x1fffff;
        constexpr   int RSC_CPI_FIFO_DATA_OFFSET = 0;
        constexpr   int RSC_CPI_FIFO_DATA_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT_P = 0x1d08;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_P_ADR = 0xffff;
        constexpr   int RSC_FRAMDAT_P_ADR_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_P_ADR_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT = 0x1d0c;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_VAL = 0xffffffff;
        constexpr   int RSC_FRAMDAT_VAL_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_CSR = 0x1d70;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_BUSY = 0x80000000;
        constexpr   int RSC_I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int RSC_I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SM = 0xf000000;
        constexpr   int RSC_I2C_CSR_SM_OFFSET = 24;
        constexpr   int RSC_I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int RSC_I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int RSC_I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_COL_ERR = 0x200000;
        constexpr   int RSC_I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int RSC_I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int RSC_I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int RSC_I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int RSC_I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int RSC_I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_ERR = 0x40000;
        constexpr   int RSC_I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int RSC_I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_WR_ERR = 0x10000;
        constexpr   int RSC_I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int RSC_I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY = 0x300;
        constexpr   int RSC_I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int RSC_I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RST = 0x80;
        constexpr   int RSC_I2C_CSR_RST_OFFSET = 7;
        constexpr   int RSC_I2C_CSR_RST_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_WR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_WR = 0x1d74;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_RD_RST = 0x20000000;
        constexpr   int RSC_I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int RSC_I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_START = 0x10000000;
        constexpr   int RSC_I2C_WR_START_OFFSET = 28;
        constexpr   int RSC_I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_STOP = 0x8000000;
        constexpr   int RSC_I2C_WR_STOP_OFFSET = 27;
        constexpr   int RSC_I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_MODE = 0x4000000;
        constexpr   int RSC_I2C_WR_MODE_OFFSET = 26;
        constexpr   int RSC_I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int RSC_I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int RSC_I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE2 = 0xff0000;
        constexpr   int RSC_I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int RSC_I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE1 = 0xff00;
        constexpr   int RSC_I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int RSC_I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE0 = 0xff;
        constexpr   int RSC_I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int RSC_I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_RD
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_RD = 0x1d78;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_RD_DAT = 0xffffffff;
        constexpr   int RSC_I2C_RD_DAT_OFFSET = 0;
        constexpr   int RSC_I2C_RD_DAT_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT_P = 0x1df0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_ADR = 0x3ff00;
        constexpr   int DBG_RAMDAT_P_ADR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN_WE = 0x80;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_OFFSET = 7;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN = 0x40;
        constexpr   int DBG_RAMDAT_P_DBG_EN_OFFSET = 6;
        constexpr   int DBG_RAMDAT_P_DBG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_INDEX = 0x3f;
        constexpr   int DBG_RAMDAT_P_INDEX_OFFSET = 0;
        constexpr   int DBG_RAMDAT_P_INDEX_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT = 0x1df4;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_VAL = 0xff;
        constexpr   int DBG_RAMDAT_VAL_OFFSET = 0;
        constexpr   int DBG_RAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::STORAGE_LIMIT
        constexpr  XDB::REG_ADDR_TYPE STORAGE_LIMIT = 0x1df8;
        constexpr   XDB::REG_MASK_TYPE STORAGE_LIMIT_VAL = 0x7fffffff;
        constexpr   int STORAGE_LIMIT_VAL_OFFSET = 0;
        constexpr   int STORAGE_LIMIT_VAL_RESET = 0x2fffffff;
        // End Module RSC_CTRL
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RSC");
            // Module RSC_CTRL
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT", DBG_RAMDAT, 0, 0xff),
                       new XDB::MemHydrant(1024,DBG_RAMDAT_P,DBG_RAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT_P", DBG_RAMDAT_P, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN_WE), static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CPI_FIFO", RSC_CPI_FIFO, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR),
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL),
                           "W", static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CSR", RSC_CSR, 0, 0x180003d),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_OVF), static_cast<unsigned int>(RSC_CSR_FIFO_OVF),
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_UNF), static_cast<unsigned int>(RSC_CSR_FIFO_UNF),
                           "W", static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST), static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST),
                           "W", static_cast<unsigned int>(RSC_CSR_RSC_RST), static_cast<unsigned int>(RSC_CSR_RSC_RST),
                           "WE", static_cast<unsigned int>(RSC_CSR_FACTORY_MODE_WE), static_cast<unsigned int>(RSC_CSR_FACTORY_MODE),
                           "W", static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT", RSC_FRAMDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(8192,RSC_FRAMDAT_P,RSC_FRAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT_P", RSC_FRAMDAT_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_CSR", RSC_I2C_CSR, 0, 0x3d0780),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR), static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR), static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR), static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_RD", RSC_I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_WR", RSC_I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("STORAGE_LIMIT", STORAGE_LIMIT, 0, 0x7fffffff));
        }
#endif // INSTALL_REGTABLE
      } // End RSC

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        VIC::installRegTable(tbl);

        RSC::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG2
  } // namespace PHX_VI100
} // namespace LTXC

#endif   // end of file
