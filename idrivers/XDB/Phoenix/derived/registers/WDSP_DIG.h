#if !defined(_WDSP_DIG_H_)
#define _WDSP_DIG_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace WDSP_DIG {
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
      namespace SAIL { 
     // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0_rev0::EVRGEN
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
        // Definitions for CPI_SegRemote_Page0_rev0::EVRDBG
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
        // Definitions for CPI_SegRemote_Page0_rev0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0_rev0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0_rev0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0_rev0::RSRC_MSK_P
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
        // Definitions for CPI_SegRemote_Page0_rev0::FPGA_DIAG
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
        // Definitions for CPI_SegRemote_Page0_rev0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page0
      // Begin Module CPI_SegRemote_Page31
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR = 0x1fd8;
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
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MAJOR = 0xff0000;
        constexpr   int SBSLV_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MINOR = 0xff00;
        constexpr   int SBSLV_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_REV = 0xff;
        constexpr   int SBSLV_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page31
      // Begin Module LBILA
        // Definitions for LBILA_rev0::ILA_CSR
        constexpr  XDB::REG_ADDR_TYPE ILA_CSR = 0x1f00;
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
      // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::SAIL_STATUS
        constexpr  XDB::REG_ADDR_TYPE SAIL_STATUS = 0x100;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_TRG_SYNC_NEW = 0x10000;
        constexpr   int SAIL_STATUS_TRG_SYNC_NEW_OFFSET = 16;
        constexpr   int SAIL_STATUS_TRG_SYNC_NEW_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_MOD2_CAPTURE_EN = 0x8000;
        constexpr   int SAIL_STATUS_MOD2_CAPTURE_EN_OFFSET = 15;
        constexpr   int SAIL_STATUS_MOD2_CAPTURE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_XSEG_UTP_SYNC_BUSY = 0x4000;
        constexpr   int SAIL_STATUS_XSEG_UTP_SYNC_BUSY_OFFSET = 14;
        constexpr   int SAIL_STATUS_XSEG_UTP_SYNC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_OVERRANGE_DETECTED = 0x2000;
        constexpr   int SAIL_STATUS_OVERRANGE_DETECTED_OFFSET = 13;
        constexpr   int SAIL_STATUS_OVERRANGE_DETECTED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_UTP_READ_RDY = 0x1000;
        constexpr   int SAIL_STATUS_UTP_READ_RDY_OFFSET = 12;
        constexpr   int SAIL_STATUS_UTP_READ_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_UTP_READ_BUSY = 0x800;
        constexpr   int SAIL_STATUS_UTP_READ_BUSY_OFFSET = 11;
        constexpr   int SAIL_STATUS_UTP_READ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DFA_DMA_BUSY = 0x400;
        constexpr   int SAIL_STATUS_DFA_DMA_BUSY_OFFSET = 10;
        constexpr   int SAIL_STATUS_DFA_DMA_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_SWITCH_BUSY = 0x200;
        constexpr   int SAIL_STATUS_SWITCH_BUSY_OFFSET = 9;
        constexpr   int SAIL_STATUS_SWITCH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_CAPTURE_CH2_BUSY = 0x100;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_CH2_BUSY_OFFSET = 8;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_CH2_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_CAPTURE_CH1_BUSY = 0x80;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_CH1_BUSY_OFFSET = 7;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_CH1_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_JESD_RST_BUSY = 0x40;
        constexpr   int SAIL_STATUS_DIG_JESD_RST_BUSY_OFFSET = 6;
        constexpr   int SAIL_STATUS_DIG_JESD_RST_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_SPI_BUSY = 0x20;
        constexpr   int SAIL_STATUS_DIG_SPI_BUSY_OFFSET = 5;
        constexpr   int SAIL_STATUS_DIG_SPI_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_PRBS23_BUSY = 0x10;
        constexpr   int SAIL_STATUS_DIG_PRBS23_BUSY_OFFSET = 4;
        constexpr   int SAIL_STATUS_DIG_PRBS23_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_CAPTURE_BUSY = 0x8;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_BUSY_OFFSET = 3;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_DDR_INIT_DONE = 0x4;
        constexpr   int SAIL_STATUS_DIG_DDR_INIT_DONE_OFFSET = 2;
        constexpr   int SAIL_STATUS_DIG_DDR_INIT_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_DDR_BIST_BUSY = 0x2;
        constexpr   int SAIL_STATUS_DIG_DDR_BIST_BUSY_OFFSET = 1;
        constexpr   int SAIL_STATUS_DIG_DDR_BIST_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_CLK_FREQ_BUSY = 0x1;
        constexpr   int SAIL_STATUS_DIG_CLK_FREQ_BUSY_OFFSET = 0;
        constexpr   int SAIL_STATUS_DIG_CLK_FREQ_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_TEST_TEMP
        constexpr  XDB::REG_ADDR_TYPE SAIL_TEST_TEMP = 0x104;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_DIG_TEST_SRC_A = 0x80000000;
        constexpr   int SAIL_TEST_TEMP_DIG_TEST_SRC_A_OFFSET = 31;
        constexpr   int SAIL_TEST_TEMP_DIG_TEST_SRC_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_DIG_TEST_SRC_B = 0x40000000;
        constexpr   int SAIL_TEST_TEMP_DIG_TEST_SRC_B_OFFSET = 30;
        constexpr   int SAIL_TEST_TEMP_DIG_TEST_SRC_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_DIG_IN_SRC_A = 0x20000000;
        constexpr   int SAIL_TEST_TEMP_DIG_IN_SRC_A_OFFSET = 29;
        constexpr   int SAIL_TEST_TEMP_DIG_IN_SRC_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_DIG_IN_SRC_B = 0x10000000;
        constexpr   int SAIL_TEST_TEMP_DIG_IN_SRC_B_OFFSET = 28;
        constexpr   int SAIL_TEST_TEMP_DIG_IN_SRC_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_TEST_DATA = 0xfffffff;
        constexpr   int SAIL_TEST_TEMP_TEST_DATA_OFFSET = 0;
        constexpr   int SAIL_TEST_TEMP_TEST_DATA_RESET = 0x0;
        // Definitions for GLOBAL_rev0::FLASH_SPI_CSR
        constexpr  XDB::REG_ADDR_TYPE FLASH_SPI_CSR = 0x108;
        constexpr   int  FLASH_SPI_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_BUSY = 0x80000000;
        constexpr   int FLASH_SPI_CSR_BUSY_OFFSET = 31;
        constexpr   int FLASH_SPI_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_SM = 0x7000000;
        constexpr   int FLASH_SPI_CSR_SM_OFFSET = 24;
        constexpr   int FLASH_SPI_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_RD_PTR = 0xc00000;
        constexpr   int FLASH_SPI_CSR_RD_PTR_OFFSET = 22;
        constexpr   int FLASH_SPI_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_RD_ERR = 0x20000;
        constexpr   int FLASH_SPI_CSR_RD_ERR_OFFSET = 17;
        constexpr   int FLASH_SPI_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_WR_ERR = 0x10000;
        constexpr   int FLASH_SPI_CSR_WR_ERR_OFFSET = 16;
        constexpr   int FLASH_SPI_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_MODE = 0x600;
        constexpr   int FLASH_SPI_CSR_MODE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_GLBL_WE = 0x100;
        constexpr   int FLASH_SPI_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int FLASH_SPI_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_GLBL_OE = 0x80;
        constexpr   int FLASH_SPI_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int FLASH_SPI_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_PORT_WE = 0x40;
        constexpr   int FLASH_SPI_CSR_PORT_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_PORT = 0x30;
        constexpr   int FLASH_SPI_CSR_PORT_OFFSET = 4;
        constexpr   int FLASH_SPI_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_SPEED = 0x3;
        constexpr   int FLASH_SPI_CSR_SPEED_OFFSET = 0;
        // Definitions for GLOBAL_rev0::FLASH_SPI_WR
        constexpr  XDB::REG_ADDR_TYPE FLASH_SPI_WR = 0x110;
        constexpr   int  FLASH_SPI_WR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_RD_RST = 0x8000000;
        constexpr   int FLASH_SPI_WR_RD_RST_OFFSET = 27;
        constexpr   int FLASH_SPI_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_CS = 0x4000000;
        constexpr   int FLASH_SPI_WR_CS_OFFSET = 26;
        constexpr   int FLASH_SPI_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_SHFT_CNT = 0x3000000;
        constexpr   int FLASH_SPI_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int FLASH_SPI_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_BYTE2 = 0xff0000;
        constexpr   int FLASH_SPI_WR_BYTE2_OFFSET = 16;
        constexpr   int FLASH_SPI_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_BYTE1 = 0xff00;
        constexpr   int FLASH_SPI_WR_BYTE1_OFFSET = 8;
        constexpr   int FLASH_SPI_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_BYTE0 = 0xff;
        constexpr   int FLASH_SPI_WR_BYTE0_OFFSET = 0;
        constexpr   int FLASH_SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for GLOBAL_rev0::FLASH_SPI_RD
        constexpr  XDB::REG_ADDR_TYPE FLASH_SPI_RD = 0x10c;
        constexpr   int  FLASH_SPI_RD_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_RD_DAT = 0xffffffff;
        constexpr   int FLASH_SPI_RD_DAT_OFFSET = 0;
        constexpr   int FLASH_SPI_RD_DAT_RESET = 0x0;
        // Definitions for GLOBAL_rev0::FLASH_SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE FLASH_SPI_RD_DMA = 0x114;
        constexpr   int  FLASH_SPI_RD_DMA_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int FLASH_SPI_RD_DMA_DAT_OFFSET = 0;
        // Definitions for GLOBAL_rev0::SAIL_CONTROL
        constexpr  XDB::REG_ADDR_TYPE SAIL_CONTROL = 0x118;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_SYNC_NEW_EN_WE = 0x400;
        constexpr   int SAIL_CONTROL_TRG_SYNC_NEW_EN_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_SYNC_NEW_EN = 0x200;
        constexpr   int SAIL_CONTROL_TRG_SYNC_NEW_EN_OFFSET = 9;
        constexpr   int SAIL_CONTROL_TRG_SYNC_NEW_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_CH1_START_TRG_WE = 0x100;
        constexpr   int SAIL_CONTROL_CH1_START_TRG_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_CH1_START_TRG = 0x80;
        constexpr   int SAIL_CONTROL_CH1_START_TRG_OFFSET = 7;
        constexpr   int SAIL_CONTROL_CH1_START_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_RST = 0x40;
        constexpr   int SAIL_CONTROL_TRG_LOG_RST_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_NO_WRAP_WE = 0x20;
        constexpr   int SAIL_CONTROL_TRG_LOG_NO_WRAP_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_NO_WRAP = 0x10;
        constexpr   int SAIL_CONTROL_TRG_LOG_NO_WRAP_OFFSET = 4;
        constexpr   int SAIL_CONTROL_TRG_LOG_NO_WRAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_EN_WE = 0x8;
        constexpr   int SAIL_CONTROL_TRG_LOG_EN_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_EN = 0x4;
        constexpr   int SAIL_CONTROL_TRG_LOG_EN_OFFSET = 2;
        constexpr   int SAIL_CONTROL_TRG_LOG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_CH2_START_TRG_WE = 0x2;
        constexpr   int SAIL_CONTROL_CH2_START_TRG_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_CH2_START_TRG = 0x1;
        constexpr   int SAIL_CONTROL_CH2_START_TRG_OFFSET = 0;
        constexpr   int SAIL_CONTROL_CH2_START_TRG_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_TRG_TEST
        constexpr  XDB::REG_ADDR_TYPE SAIL_TRG_TEST = 0x11c;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE = 0x10000;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_TRG_BUS_FRC_EN = 0x8000;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_EN_OFFSET = 15;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_TRG_BUS_FRC_WE = 0x4000;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_TRG_BUS_FRC = 0x3f80;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_OFFSET = 7;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_KYK_CLK33_MON = 0x40;
        constexpr   int SAIL_TRG_TEST_KYK_CLK33_MON_OFFSET = 6;
        constexpr   int SAIL_TRG_TEST_KYK_CLK33_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH2_STOP_MON = 0x20;
        constexpr   int SAIL_TRG_TEST_CH2_STOP_MON_OFFSET = 5;
        constexpr   int SAIL_TRG_TEST_CH2_STOP_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH1_STOP_MON = 0x10;
        constexpr   int SAIL_TRG_TEST_CH1_STOP_MON_OFFSET = 4;
        constexpr   int SAIL_TRG_TEST_CH1_STOP_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH2_ARM_MON = 0x8;
        constexpr   int SAIL_TRG_TEST_CH2_ARM_MON_OFFSET = 3;
        constexpr   int SAIL_TRG_TEST_CH2_ARM_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH1_ARM_MON = 0x4;
        constexpr   int SAIL_TRG_TEST_CH1_ARM_MON_OFFSET = 2;
        constexpr   int SAIL_TRG_TEST_CH1_ARM_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH2_START_MON = 0x2;
        constexpr   int SAIL_TRG_TEST_CH2_START_MON_OFFSET = 1;
        constexpr   int SAIL_TRG_TEST_CH2_START_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH1_START_MON = 0x1;
        constexpr   int SAIL_TRG_TEST_CH1_START_MON_OFFSET = 0;
        constexpr   int SAIL_TRG_TEST_CH1_START_MON_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_SWITCH_CTL
        constexpr  XDB::REG_ADDR_TYPE SAIL_SWITCH_CTL = 0x120;
        XDB__REG_STRING_TYPE  SAIL_SWITCH_CTL_EXCLUDE = "CONNECT";
        XDB__REG_STRING_TYPE  SAIL_SWITCH_CTL_RESOURCES = "0-3";
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_CTL_ERROR = 0x4;
        constexpr   int SAIL_SWITCH_CTL_ERROR_OFFSET = 2;
        constexpr   int SAIL_SWITCH_CTL_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_CTL_CONNECT_WE = 0x2;
        constexpr   int SAIL_SWITCH_CTL_CONNECT_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_CTL_CONNECT = 0x1;
        constexpr   int SAIL_SWITCH_CTL_CONNECT_OFFSET = 0;
        constexpr   int SAIL_SWITCH_CTL_CONNECT_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_DCV_CTL
        constexpr  XDB::REG_ADDR_TYPE SAIL_DCV_CTL = 0x124;
        XDB__REG_STRING_TYPE  SAIL_DCV_CTL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_DCV_CTL_TEST_MODE_WE = 0x8;
        constexpr   int SAIL_DCV_CTL_TEST_MODE_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE SAIL_DCV_CTL_TEST_MODE = 0x4;
        constexpr   int SAIL_DCV_CTL_TEST_MODE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE SAIL_DCV_CTL_DCV_ADC_INPUT_WE = 0x2;
        constexpr   int SAIL_DCV_CTL_DCV_ADC_INPUT_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE SAIL_DCV_CTL_DCV_ADC_INPUT = 0x1;
        constexpr   int SAIL_DCV_CTL_DCV_ADC_INPUT_OFFSET = 0;
        constexpr   int SAIL_DCV_CTL_DCV_ADC_INPUT_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_SWITCH_DEL
        constexpr  XDB::REG_ADDR_TYPE SAIL_SWITCH_DEL = 0x128;
        XDB__REG_STRING_TYPE  SAIL_SWITCH_DEL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_DEL_BUSY = 0x800;
        constexpr   int SAIL_SWITCH_DEL_BUSY_OFFSET = 11;
        constexpr   int SAIL_SWITCH_DEL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_DEL_VAL_WE = 0x400;
        constexpr   int SAIL_SWITCH_DEL_VAL_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_DEL_VAL = 0x3ff;
        constexpr   int SAIL_SWITCH_DEL_VAL_OFFSET = 0;
        constexpr   int SAIL_SWITCH_DEL_VAL_RESET = 0x64;
        // Definitions for GLOBAL_rev0::SAIL_PATGEN
        constexpr  XDB::REG_ADDR_TYPE SAIL_PATGEN = 0x12c;
        XDB__REG_STRING_TYPE  SAIL_PATGEN_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_PATGEN_VAL = 0xffff;
        constexpr   int SAIL_PATGEN_VAL_OFFSET = 0;
        constexpr   int SAIL_PATGEN_VAL_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_PATGEN_P
        constexpr  XDB::REG_ADDR_TYPE SAIL_PATGEN_P = 0x130;
        XDB__REG_STRING_TYPE  SAIL_PATGEN_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_PATGEN_P_ADR = 0x1fff;
        constexpr   int SAIL_PATGEN_P_ADR_OFFSET = 0;
        constexpr   int SAIL_PATGEN_P_ADR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_PATGEN_SZ
        constexpr  XDB::REG_ADDR_TYPE SAIL_PATGEN_SZ = 0x134;
        XDB__REG_STRING_TYPE  SAIL_PATGEN_SZ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_PATGEN_SZ_VAL_WE = 0x400;
        constexpr   int SAIL_PATGEN_SZ_VAL_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE SAIL_PATGEN_SZ_VAL = 0x3ff;
        constexpr   int SAIL_PATGEN_SZ_VAL_OFFSET = 0;
        constexpr   int SAIL_PATGEN_SZ_VAL_RESET = 0x0;
      // End Module GLOBAL
      // Begin Module DIG
        // Definitions for DIG_rev0::DIG_STATUS
        constexpr  XDB::REG_ADDR_TYPE DIG_STATUS = 0x200;
        XDB__REG_STRING_TYPE  DIG_STATUS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_MEMORY_STATE = 0x3c0;
        constexpr   int DIG_STATUS_MEMORY_STATE_OFFSET = 6;
        constexpr   int DIG_STATUS_MEMORY_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_DFA_CLK_PRESENT = 0x20;
        constexpr   int DIG_STATUS_DFA_CLK_PRESENT_OFFSET = 5;
        constexpr   int DIG_STATUS_DFA_CLK_PRESENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_CAPTURE_STATE = 0x1c;
        constexpr   int DIG_STATUS_CAPTURE_STATE_OFFSET = 2;
        constexpr   int DIG_STATUS_CAPTURE_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_ADC_OVERRANGE = 0x2;
        constexpr   int DIG_STATUS_ADC_OVERRANGE_OFFSET = 1;
        constexpr   int DIG_STATUS_ADC_OVERRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_CAPTURE_BUSY = 0x1;
        constexpr   int DIG_STATUS_CAPTURE_BUSY_OFFSET = 0;
        constexpr   int DIG_STATUS_CAPTURE_BUSY_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_CONTROL
        constexpr  XDB::REG_ADDR_TYPE DIG_CONTROL = 0x204;
        XDB__REG_STRING_TYPE  DIG_CONTROL_EXCLUDE = "CAPTURE_ARM";
        XDB__REG_STRING_TYPE  DIG_CONTROL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_DDC_EN_WE = 0x80000000;
        constexpr   int DIG_CONTROL_DDC_EN_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_DDC_EN = 0x40000000;
        constexpr   int DIG_CONTROL_DDC_EN_OFFSET = 30;
        constexpr   int DIG_CONTROL_DDC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_XSEG_START_EN_WE = 0x20000000;
        constexpr   int DIG_CONTROL_XSEG_START_EN_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_XSEG_START_EN = 0x10000000;
        constexpr   int DIG_CONTROL_XSEG_START_EN_OFFSET = 28;
        constexpr   int DIG_CONTROL_XSEG_START_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_TEST_DDS_EN_WE = 0x8000000;
        constexpr   int DIG_CONTROL_TEST_DDS_EN_WE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_TEST_DDS_EN = 0x4000000;
        constexpr   int DIG_CONTROL_TEST_DDS_EN_OFFSET = 26;
        constexpr   int DIG_CONTROL_TEST_DDS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PWR_DEL_COMP_EN_WE = 0x2000000;
        constexpr   int DIG_CONTROL_PWR_DEL_COMP_EN_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PWR_DEL_COMP_EN = 0x1000000;
        constexpr   int DIG_CONTROL_PWR_DEL_COMP_EN_OFFSET = 24;
        constexpr   int DIG_CONTROL_PWR_DEL_COMP_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_SYNC_WE = 0x800000;
        constexpr   int DIG_CONTROL_PATGEN_SYNC_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_SYNC = 0x400000;
        constexpr   int DIG_CONTROL_PATGEN_SYNC_OFFSET = 22;
        constexpr   int DIG_CONTROL_PATGEN_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_DSP_RST = 0x200000;
        constexpr   int DIG_CONTROL_DSP_RST_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_RATE_WE = 0x100000;
        constexpr   int DIG_CONTROL_PATGEN_RATE_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_RATE = 0xc0000;
        constexpr   int DIG_CONTROL_PATGEN_RATE_OFFSET = 18;
        constexpr   int DIG_CONTROL_PATGEN_RATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_EN_WE = 0x20000;
        constexpr   int DIG_CONTROL_PATGEN_EN_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_EN = 0x10000;
        constexpr   int DIG_CONTROL_PATGEN_EN_OFFSET = 16;
        constexpr   int DIG_CONTROL_PATGEN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_TEST_RAMP_EN_WE = 0x8000;
        constexpr   int DIG_CONTROL_TEST_RAMP_EN_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_TEST_RAMP_EN = 0x4000;
        constexpr   int DIG_CONTROL_TEST_RAMP_EN_OFFSET = 14;
        constexpr   int DIG_CONTROL_TEST_RAMP_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ARM_DELAY_EN_WE = 0x2000;
        constexpr   int DIG_CONTROL_ARM_DELAY_EN_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ARM_DELAY_EN = 0x1000;
        constexpr   int DIG_CONTROL_ARM_DELAY_EN_OFFSET = 12;
        constexpr   int DIG_CONTROL_ARM_DELAY_EN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_UTP_EN_WE = 0x800;
        constexpr   int DIG_CONTROL_UTP_EN_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_UTP_EN = 0x400;
        constexpr   int DIG_CONTROL_UTP_EN_OFFSET = 10;
        constexpr   int DIG_CONTROL_UTP_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_START_MODE_WE = 0x200;
        constexpr   int DIG_CONTROL_START_MODE_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_START_MODE = 0x100;
        constexpr   int DIG_CONTROL_START_MODE_OFFSET = 8;
        constexpr   int DIG_CONTROL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_CAPTURE_ARM_WE = 0x40;
        constexpr   int DIG_CONTROL_CAPTURE_ARM_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_CAPTURE_ARM = 0x20;
        constexpr   int DIG_CONTROL_CAPTURE_ARM_OFFSET = 5;
        constexpr   int DIG_CONTROL_CAPTURE_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ADC_DATA_INVERT_WE = 0x10;
        constexpr   int DIG_CONTROL_ADC_DATA_INVERT_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ADC_DATA_INVERT = 0x8;
        constexpr   int DIG_CONTROL_ADC_DATA_INVERT_OFFSET = 3;
        constexpr   int DIG_CONTROL_ADC_DATA_INVERT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ADC_OVERRANGE_CLR = 0x4;
        constexpr   int DIG_CONTROL_ADC_OVERRANGE_CLR_OFFSET = 2;
        constexpr   int DIG_CONTROL_ADC_OVERRANGE_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_CAPTURE_STOP = 0x2;
        constexpr   int DIG_CONTROL_CAPTURE_STOP_OFFSET = 1;
        constexpr   int DIG_CONTROL_CAPTURE_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_CAPTURE_START = 0x1;
        constexpr   int DIG_CONTROL_CAPTURE_START_OFFSET = 0;
        constexpr   int DIG_CONTROL_CAPTURE_START_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DSP
        constexpr  XDB::REG_ADDR_TYPE DIG_DSP = 0x274;
        XDB__REG_STRING_TYPE  DIG_DSP_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_DDC_DBG_WE = 0x80000;
        constexpr   int DIG_DSP_DDC_DBG_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_DDC_DBG = 0x40000;
        constexpr   int DIG_DSP_DDC_DBG_OFFSET = 18;
        constexpr   int DIG_DSP_DDC_DBG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_DDC_TEST_EN_WE = 0x20000;
        constexpr   int DIG_DSP_DDC_TEST_EN_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_DDC_TEST_EN = 0x10000;
        constexpr   int DIG_DSP_DDC_TEST_EN_OFFSET = 16;
        constexpr   int DIG_DSP_DDC_TEST_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_ADC_MAX_CODE_DETECTED = 0x8000;
        constexpr   int DIG_DSP_ADC_MAX_CODE_DETECTED_OFFSET = 15;
        constexpr   int DIG_DSP_ADC_MAX_CODE_DETECTED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_GAIN_2X_OVF_UNF = 0x4000;
        constexpr   int DIG_DSP_GAIN_2X_OVF_UNF_OFFSET = 14;
        constexpr   int DIG_DSP_GAIN_2X_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_GAIN_2X_WE = 0x2000;
        constexpr   int DIG_DSP_GAIN_2X_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_GAIN_2X = 0x1000;
        constexpr   int DIG_DSP_GAIN_2X_OFFSET = 12;
        constexpr   int DIG_DSP_GAIN_2X_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_FPGA_PWR_DECIM_WE = 0x800;
        constexpr   int DIG_DSP_FPGA_PWR_DECIM_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_FPGA_PWR_DECIM = 0x780;
        constexpr   int DIG_DSP_FPGA_PWR_DECIM_OFFSET = 7;
        constexpr   int DIG_DSP_FPGA_PWR_DECIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_REAL_OR_CMPLX_WE = 0x40;
        constexpr   int DIG_DSP_REAL_OR_CMPLX_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_REAL_OR_CMPLX = 0x20;
        constexpr   int DIG_DSP_REAL_OR_CMPLX_OFFSET = 5;
        constexpr   int DIG_DSP_REAL_OR_CMPLX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_FPGA_DSP_DECIM_WE = 0x10;
        constexpr   int DIG_DSP_FPGA_DSP_DECIM_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_FPGA_DSP_DECIM = 0xf;
        constexpr   int DIG_DSP_FPGA_DSP_DECIM_OFFSET = 0;
        constexpr   int DIG_DSP_FPGA_DSP_DECIM_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_CLK_FREQ
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_CLK_FREQ = 0x208;
        XDB__REG_STRING_TYPE  DIG_JESD_CLK_FREQ_EXCLUDE = "BUSY";
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_CNT_OVF = 0x2000000;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_OVF_OFFSET = 25;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_BUSY = 0x1000000;
        constexpr   int DIG_JESD_CLK_FREQ_BUSY_OFFSET = 24;
        constexpr   int DIG_JESD_CLK_FREQ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_CLK_DET = 0x800000;
        constexpr   int DIG_JESD_CLK_FREQ_CLK_DET_OFFSET = 23;
        constexpr   int DIG_JESD_CLK_FREQ_CLK_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_CNT_RB = 0x7ffc00;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_RB_OFFSET = 10;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_WINDOW_WE = 0x200;
        constexpr   int DIG_JESD_CLK_FREQ_WINDOW_WE_OFFSET = 9;
        constexpr   int DIG_JESD_CLK_FREQ_WINDOW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_WINDOW = 0x1fe;
        constexpr   int DIG_JESD_CLK_FREQ_WINDOW_OFFSET = 1;
        constexpr   int DIG_JESD_CLK_FREQ_WINDOW_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_CNT_EN = 0x1;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_EN_OFFSET = 0;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_EN_RESET = 0x0;
        // Definitions for DIG_rev0::DBG_DIG_DCV
        constexpr  XDB::REG_ADDR_TYPE DBG_DIG_DCV = 0x20c;
        XDB__REG_STRING_TYPE  DBG_DIG_DCV_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_DIG_DCV_VAL = 0xffffffff;
        constexpr   int DBG_DIG_DCV_VAL_OFFSET = 0;
        constexpr   int DBG_DIG_DCV_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_MEM_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_MEM_CSR = 0x210;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RW_Q_UNF = 0x400;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_UNF_OFFSET = 10;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RW_Q_OVF = 0x200;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_OVF_OFFSET = 9;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RW_Q_EMPTY = 0x100;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_EMPTY_OFFSET = 8;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RDAT_Q_UNF = 0x80;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_UNF_OFFSET = 7;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RDAT_Q_OVF = 0x40;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_OVF_OFFSET = 6;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RDAT_Q_EMPTY = 0x20;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_EMPTY_OFFSET = 5;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_COLLISION = 0x10;
        constexpr   int DIG_MEM_CSR_CPU_COLLISION_OFFSET = 4;
        constexpr   int DIG_MEM_CSR_CPU_COLLISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_BIST_COLLISION = 0x8;
        constexpr   int DIG_MEM_CSR_BIST_COLLISION_OFFSET = 3;
        constexpr   int DIG_MEM_CSR_BIST_COLLISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_DDR4_RST_WE = 0x4;
        constexpr   int DIG_MEM_CSR_DDR4_RST_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_DDR4_RST = 0x2;
        constexpr   int DIG_MEM_CSR_DDR4_RST_OFFSET = 1;
        constexpr   int DIG_MEM_CSR_DDR4_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_DDR4_INIT_DONE = 0x1;
        constexpr   int DIG_MEM_CSR_DDR4_INIT_DONE_OFFSET = 0;
        constexpr   int DIG_MEM_CSR_DDR4_INIT_DONE_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_MEMDAT
        constexpr  XDB::REG_ADDR_TYPE DIG_MEMDAT = 0x214;
        constexpr   int  DIG_MEMDAT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MEMDAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_MEMDAT_VAL = 0xffffffff;
        constexpr   int DIG_MEMDAT_VAL_OFFSET = 0;
        constexpr   int DIG_MEMDAT_VAL_RESET = 0x0;
        constexpr   double DIG_MEMDAT_VAL_SIGN = 31;
        XDB__REG_STRING_TYPE DIG_MEMDAT_VAL_MODE = "2s-Comp";
        constexpr   double DIG_MEMDAT_VAL_LSB = 30.52e-6;
        // Definitions for DIG_rev0::DIG_MEMDAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_MEMDAT_P = 0x218;
        constexpr   int  DIG_MEMDAT_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEMDAT_P_ADR = 0x3fffffff;
        constexpr   int DIG_MEMDAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_MEMDAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DDR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_DDR_BIST_CSR = 0x21c;
        XDB__REG_STRING_TYPE  DIG_DDR_BIST_CSR_EXCLUDE = "START";
        constexpr   int  DIG_DDR_BIST_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_EDAT_PTR_WE = 0x200;
        constexpr   int DIG_DDR_BIST_CSR_EDAT_PTR_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_EDAT_PTR = 0x1e0;
        constexpr   int DIG_DDR_BIST_CSR_EDAT_PTR_OFFSET = 5;
        constexpr   int DIG_DDR_BIST_CSR_EDAT_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_ERR = 0x10;
        constexpr   int DIG_DDR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int DIG_DDR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int DIG_DDR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int DIG_DDR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int DIG_DDR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int DIG_DDR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_START = 0x1;
        constexpr   int DIG_DDR_BIST_CSR_START_OFFSET = 0;
        constexpr   int DIG_DDR_BIST_CSR_START_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DDR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE DIG_DDR_BIST_DPTH = 0x220;
        constexpr   int  DIG_DDR_BIST_DPTH_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_DPTH_DEPTH = 0x7fffffff;
        constexpr   int DIG_DDR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int DIG_DDR_BIST_DPTH_DEPTH_RESET = 0x7ffffff0;
        // Definitions for DIG_rev0::DIG_DDR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE DIG_DDR_BIST_EADR = 0x224;
        constexpr   int  DIG_DDR_BIST_EADR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_EADR_ADDR = 0x7fffffff;
        constexpr   int DIG_DDR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int DIG_DDR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DDR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE DIG_DDR_BIST_EDAT = 0x228;
        constexpr   int  DIG_DDR_BIST_EDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int DIG_DDR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int DIG_DDR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_INTREG
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_INTREG = 0x22c;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_INTREG_VAL = 0xffffffff;
        constexpr   int DIG_JESD_INTREG_VAL_OFFSET = 0;
        constexpr   int DIG_JESD_INTREG_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_INTREG_P
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_INTREG_P = 0x230;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_INTREG_P_ADR = 0xffff;
        constexpr   int DIG_JESD_INTREG_P_ADR_OFFSET = 0;
        constexpr   int DIG_JESD_INTREG_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SPI_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_SPI_CSR = 0x234;
        constexpr   int  DIG_SPI_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_BUSY = 0x80000000;
        constexpr   int DIG_SPI_CSR_BUSY_OFFSET = 31;
        constexpr   int DIG_SPI_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SM = 0x7000000;
        constexpr   int DIG_SPI_CSR_SM_OFFSET = 24;
        constexpr   int DIG_SPI_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_RD_PTR = 0xc00000;
        constexpr   int DIG_SPI_CSR_RD_PTR_OFFSET = 22;
        constexpr   int DIG_SPI_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_RD_ERR = 0x20000;
        constexpr   int DIG_SPI_CSR_RD_ERR_OFFSET = 17;
        constexpr   int DIG_SPI_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_WR_ERR = 0x10000;
        constexpr   int DIG_SPI_CSR_WR_ERR_OFFSET = 16;
        constexpr   int DIG_SPI_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SFL_WE = 0x8000;
        constexpr   int DIG_SPI_CSR_SFL_WE_OFFSET = 15;
        constexpr   int DIG_SPI_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SFL = 0x4000;
        constexpr   int DIG_SPI_CSR_SFL_OFFSET = 14;
        constexpr   int DIG_SPI_CSR_SFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_MODE_WE = 0x800;
        constexpr   int DIG_SPI_CSR_MODE_WE_OFFSET = 11;
        constexpr   int DIG_SPI_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_MODE = 0x600;
        constexpr   int DIG_SPI_CSR_MODE_OFFSET = 9;
        constexpr   int DIG_SPI_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_GLBL_WE = 0x100;
        constexpr   int DIG_SPI_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int DIG_SPI_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_GLBL_OE = 0x80;
        constexpr   int DIG_SPI_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int DIG_SPI_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_PORT_WE = 0x40;
        constexpr   int DIG_SPI_CSR_PORT_WE_OFFSET = 6;
        constexpr   int DIG_SPI_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_PORT = 0x30;
        constexpr   int DIG_SPI_CSR_PORT_OFFSET = 4;
        constexpr   int DIG_SPI_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_HALF_SPEED = 0x8;
        constexpr   int DIG_SPI_CSR_HALF_SPEED_OFFSET = 3;
        constexpr   int DIG_SPI_CSR_HALF_SPEED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SPEED_WE = 0x4;
        constexpr   int DIG_SPI_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int DIG_SPI_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SPEED = 0x3;
        constexpr   int DIG_SPI_CSR_SPEED_OFFSET = 0;
        constexpr   int DIG_SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SPI_WR
        constexpr  XDB::REG_ADDR_TYPE DIG_SPI_WR = 0x238;
        constexpr   int  DIG_SPI_WR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_RD_RST = 0x8000000;
        constexpr   int DIG_SPI_WR_RD_RST_OFFSET = 27;
        constexpr   int DIG_SPI_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_CS = 0x4000000;
        constexpr   int DIG_SPI_WR_CS_OFFSET = 26;
        constexpr   int DIG_SPI_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_SHFT_CNT = 0x3000000;
        constexpr   int DIG_SPI_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int DIG_SPI_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_BYTE2 = 0xff0000;
        constexpr   int DIG_SPI_WR_BYTE2_OFFSET = 16;
        constexpr   int DIG_SPI_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_BYTE1 = 0xff00;
        constexpr   int DIG_SPI_WR_BYTE1_OFFSET = 8;
        constexpr   int DIG_SPI_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_BYTE0 = 0xff;
        constexpr   int DIG_SPI_WR_BYTE0_OFFSET = 0;
        constexpr   int DIG_SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SPI_RD
        constexpr  XDB::REG_ADDR_TYPE DIG_SPI_RD = 0x23c;
        constexpr   int  DIG_SPI_RD_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_RD_DAT = 0xffffffff;
        constexpr   int DIG_SPI_RD_DAT_OFFSET = 0;
        constexpr   int DIG_SPI_RD_DAT_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE DIG_SPI_RD_DMA = 0x240;
        constexpr   int  DIG_SPI_RD_DMA_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int DIG_SPI_RD_DMA_DAT_OFFSET = 0;
        // Definitions for DIG_rev0::DIG_ADC_IMM_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_ADC_IMM_DATA = 0x244;
        XDB__REG_STRING_TYPE  DIG_ADC_IMM_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_ADC_IMM_DATA_VAL = 0xffff;
        constexpr   int DIG_ADC_IMM_DATA_VAL_OFFSET = 0;
        constexpr   int DIG_ADC_IMM_DATA_VAL_RESET = 0x0;
        constexpr   double DIG_ADC_IMM_DATA_VAL_SIGN = 15;
        XDB__REG_STRING_TYPE DIG_ADC_IMM_DATA_VAL_MODE = "2s-comp";
        constexpr   double DIG_ADC_IMM_DATA_VAL_LSB = 30.52e-6;
        // Definitions for DIG_rev0::DIG_CAP_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_CAP_DATA = 0x248;
        XDB__REG_STRING_TYPE  DIG_CAP_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAP_DATA_VAL = 0xffff;
        constexpr   int DIG_CAP_DATA_VAL_OFFSET = 0;
        constexpr   int DIG_CAP_DATA_VAL_RESET = 0x0;
        constexpr   double DIG_CAP_DATA_VAL_SIGN = 15;
        XDB__REG_STRING_TYPE DIG_CAP_DATA_VAL_MODE = "2s-comp";
        constexpr   double DIG_CAP_DATA_VAL_LSB = 30.52e-6;
        // Definitions for DIG_rev0::DIG_CAP_DATA_P
        constexpr  XDB::REG_ADDR_TYPE DIG_CAP_DATA_P = 0x24c;
        XDB__REG_STRING_TYPE  DIG_CAP_DATA_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAP_DATA_P_ADR = 0x3ff;
        constexpr   int DIG_CAP_DATA_P_ADR_OFFSET = 0;
        constexpr   int DIG_CAP_DATA_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PRBS23_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_PRBS23_CSR = 0x250;
        XDB__REG_STRING_TYPE  DIG_PRBS23_CSR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_MODE_WE = 0x20;
        constexpr   int DIG_PRBS23_CSR_MODE_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_MODE = 0x10;
        constexpr   int DIG_PRBS23_CSR_MODE_OFFSET = 4;
        constexpr   int DIG_PRBS23_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_ERR = 0x8;
        constexpr   int DIG_PRBS23_CSR_ERR_OFFSET = 3;
        constexpr   int DIG_PRBS23_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_BUSY = 0x4;
        constexpr   int DIG_PRBS23_CSR_BUSY_OFFSET = 2;
        constexpr   int DIG_PRBS23_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_STOP = 0x2;
        constexpr   int DIG_PRBS23_CSR_STOP_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_START = 0x1;
        constexpr   int DIG_PRBS23_CSR_START_OFFSET = 0;
        // Definitions for DIG_rev0::DIG_PRBS23_LEN
        constexpr  XDB::REG_ADDR_TYPE DIG_PRBS23_LEN = 0x254;
        XDB__REG_STRING_TYPE  DIG_PRBS23_LEN_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_LEN_VAL = 0xffffffff;
        constexpr   int DIG_PRBS23_LEN_VAL_OFFSET = 0;
        constexpr   int DIG_PRBS23_LEN_VAL_RESET = 0xffffff;
        // Definitions for DIG_rev0::DIG_PRBS23_ERR_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_PRBS23_ERR_CNT = 0x258;
        XDB__REG_STRING_TYPE  DIG_PRBS23_ERR_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_ERR_CNT_VAL = 0xffffffff;
        constexpr   int DIG_PRBS23_ERR_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_PRBS23_ERR_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_CSR = 0x25c;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CSR_JESD_REG_RST = 0x4;
        constexpr   int DIG_JESD_CSR_JESD_REG_RST_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CSR_JESD_RST_BUSY = 0x2;
        constexpr   int DIG_JESD_CSR_JESD_RST_BUSY_OFFSET = 1;
        constexpr   int DIG_JESD_CSR_JESD_RST_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CSR_JESD_RST = 0x1;
        constexpr   int DIG_JESD_CSR_JESD_RST_OFFSET = 0;
        // Definitions for DIG_rev0::DIG_CAPTURE_SZ
        constexpr  XDB::REG_ADDR_TYPE DIG_CAPTURE_SZ = 0x260;
        XDB__REG_STRING_TYPE  DIG_CAPTURE_SZ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAPTURE_SZ_VAL = 0xffffffff;
        constexpr   int DIG_CAPTURE_SZ_VAL_OFFSET = 0;
        constexpr   int DIG_CAPTURE_SZ_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_CAPTURE_ADR
        constexpr  XDB::REG_ADDR_TYPE DIG_CAPTURE_ADR = 0x264;
        XDB__REG_STRING_TYPE  DIG_CAPTURE_ADR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAPTURE_ADR_VAL = 0x3fffffff;
        constexpr   int DIG_CAPTURE_ADR_VAL_OFFSET = 0;
        constexpr   int DIG_CAPTURE_ADR_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_CAPTURE_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_CAPTURE_CNT = 0x268;
        XDB__REG_STRING_TYPE  DIG_CAPTURE_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAPTURE_CNT_VAL = 0xffffffff;
        constexpr   int DIG_CAPTURE_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_CAPTURE_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_PHY_DAT
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_PHY_DAT = 0x26c;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_PHY_DAT_VAL = 0xffffffff;
        constexpr   int DIG_JESD_PHY_DAT_VAL_OFFSET = 0;
        constexpr   int DIG_JESD_PHY_DAT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_PHY_DAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_PHY_DAT_P = 0x270;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_PHY_DAT_P_ADR = 0xfff;
        constexpr   int DIG_JESD_PHY_DAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_JESD_PHY_DAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_REORDER_DAT
        constexpr  XDB::REG_ADDR_TYPE DIG_REORDER_DAT = 0x278;
        constexpr   XDB::REG_MASK_TYPE DIG_REORDER_DAT_VAL = 0xffffffff;
        constexpr   int DIG_REORDER_DAT_VAL_OFFSET = 0;
        constexpr   int DIG_REORDER_DAT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_REORDER_DAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_REORDER_DAT_P = 0x27c;
        constexpr   XDB::REG_MASK_TYPE DIG_REORDER_DAT_P_ADR = 0x3;
        constexpr   int DIG_REORDER_DAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_REORDER_DAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SYNC_BUS
        constexpr  XDB::REG_ADDR_TYPE DIG_SYNC_BUS = 0x280;
        XDB__REG_STRING_TYPE  DIG_SYNC_BUS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_STOP_ENABLE_WE = 0x20;
        constexpr   int DIG_SYNC_BUS_STOP_ENABLE_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_STOP_ENABLE = 0x10;
        constexpr   int DIG_SYNC_BUS_STOP_ENABLE_OFFSET = 4;
        constexpr   int DIG_SYNC_BUS_STOP_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_START_ENABLE_WE = 0x8;
        constexpr   int DIG_SYNC_BUS_START_ENABLE_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_START_ENABLE = 0x4;
        constexpr   int DIG_SYNC_BUS_START_ENABLE_OFFSET = 2;
        constexpr   int DIG_SYNC_BUS_START_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_ARM_ENABLE_WE = 0x2;
        constexpr   int DIG_SYNC_BUS_ARM_ENABLE_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_ARM_ENABLE = 0x1;
        constexpr   int DIG_SYNC_BUS_ARM_ENABLE_OFFSET = 0;
        constexpr   int DIG_SYNC_BUS_ARM_ENABLE_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_POS_DEL
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_POS_DEL = 0x284;
        XDB__REG_STRING_TYPE  DIG_TRG_POS_DEL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_POS_DEL_VAL_WE = 0x400000;
        constexpr   int DIG_TRG_POS_DEL_VAL_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_POS_DEL_VAL = 0x3fffff;
        constexpr   int DIG_TRG_POS_DEL_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_POS_DEL_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_NEG_DEL
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_NEG_DEL = 0x288;
        XDB__REG_STRING_TYPE  DIG_TRG_NEG_DEL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_NEG_DEL_VAL_WE = 0x1000;
        constexpr   int DIG_TRG_NEG_DEL_VAL_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_NEG_DEL_VAL = 0xfff;
        constexpr   int DIG_TRG_NEG_DEL_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_NEG_DEL_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DPATH_DEL
        constexpr  XDB::REG_ADDR_TYPE DIG_DPATH_DEL = 0x28c;
        XDB__REG_STRING_TYPE  DIG_DPATH_DEL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_DPATH_DEL_VAL_WE = 0x10000;
        constexpr   int DIG_DPATH_DEL_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DIG_DPATH_DEL_VAL = 0xffff;
        constexpr   int DIG_DPATH_DEL_VAL_OFFSET = 0;
        constexpr   int DIG_DPATH_DEL_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_PERIOD
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_PERIOD = 0x290;
        XDB__REG_STRING_TYPE  DIG_UTP_PERIOD_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_PERIOD_VAL = 0xffffffff;
        constexpr   int DIG_UTP_PERIOD_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_PERIOD_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_NUM_AVG_REQ
        constexpr  XDB::REG_ADDR_TYPE DIG_NUM_AVG_REQ = 0x294;
        XDB__REG_STRING_TYPE  DIG_NUM_AVG_REQ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_AVG_REQ_VAL_WE = 0x10000;
        constexpr   int DIG_NUM_AVG_REQ_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_AVG_REQ_VAL = 0xffff;
        constexpr   int DIG_NUM_AVG_REQ_VAL_OFFSET = 0;
        constexpr   int DIG_NUM_AVG_REQ_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_NUM_AVG_ACT
        constexpr  XDB::REG_ADDR_TYPE DIG_NUM_AVG_ACT = 0x298;
        XDB__REG_STRING_TYPE  DIG_NUM_AVG_ACT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_AVG_ACT_VAL = 0xffffffff;
        constexpr   int DIG_NUM_AVG_ACT_VAL_OFFSET = 0;
        constexpr   int DIG_NUM_AVG_ACT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_NUM_LOOPS_REQ
        constexpr  XDB::REG_ADDR_TYPE DIG_NUM_LOOPS_REQ = 0x29c;
        XDB__REG_STRING_TYPE  DIG_NUM_LOOPS_REQ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_LOOPS_REQ_VAL_WE = 0x10000;
        constexpr   int DIG_NUM_LOOPS_REQ_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_LOOPS_REQ_VAL = 0xffff;
        constexpr   int DIG_NUM_LOOPS_REQ_VAL_OFFSET = 0;
        constexpr   int DIG_NUM_LOOPS_REQ_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_NUM_LOOPS_ACT
        constexpr  XDB::REG_ADDR_TYPE DIG_NUM_LOOPS_ACT = 0x2a0;
        XDB__REG_STRING_TYPE  DIG_NUM_LOOPS_ACT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_LOOPS_ACT_VAL = 0xffffffff;
        constexpr   int DIG_NUM_LOOPS_ACT_VAL_OFFSET = 0;
        constexpr   int DIG_NUM_LOOPS_ACT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_SYNC_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_SYNC_CNT = 0x2a4;
        XDB__REG_STRING_TYPE  DIG_TRG_SYNC_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_SYNC_CNT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_SYNC_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_SYNC_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_CPU_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_CPU_CNT = 0x2a8;
        XDB__REG_STRING_TYPE  DIG_TRG_CPU_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_CPU_CNT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_CPU_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_CPU_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_LOG_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_LOG_CNT = 0x2ac;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_LOG_CNT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_LOG_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_LOG_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_LOG_DAT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_LOG_DAT = 0x2b0;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_LOG_DAT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_LOG_DAT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_LOG_DAT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_LOG_DAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_LOG_DAT_P = 0x2b4;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_LOG_DAT_P_ADR = 0x7ff;
        constexpr   int DIG_TRG_LOG_DAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_TRG_LOG_DAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TEST_RAMP_GEN
        constexpr  XDB::REG_ADDR_TYPE DIG_TEST_RAMP_GEN = 0x2b8;
        XDB__REG_STRING_TYPE  DIG_TEST_RAMP_GEN_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE = 0x200;
        constexpr   int DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK = 0x1e0;
        constexpr   int DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET = 5;
        constexpr   int DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_RAMP_GEN_INCREMENT_WE = 0x10;
        constexpr   int DIG_TEST_RAMP_GEN_INCREMENT_WE_OFFSET = 4;
        constexpr   int DIG_TEST_RAMP_GEN_INCREMENT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_RAMP_GEN_INCREMENT = 0xf;
        constexpr   int DIG_TEST_RAMP_GEN_INCREMENT_OFFSET = 0;
        constexpr   int DIG_TEST_RAMP_GEN_INCREMENT_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_HOLDOFF
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_HOLDOFF = 0x2bc;
        XDB__REG_STRING_TYPE  DIG_PWR_HOLDOFF_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_HOLDOFF_VAL = 0xffffffff;
        constexpr   int DIG_PWR_HOLDOFF_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_HOLDOFF_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_WINDOW
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_WINDOW = 0x2c0;
        XDB__REG_STRING_TYPE  DIG_PWR_WINDOW_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_WINDOW_VAL = 0xffffffff;
        constexpr   int DIG_PWR_WINDOW_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_WINDOW_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_DAT
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_DAT = 0x2c4;
        XDB__REG_STRING_TYPE  DIG_PWR_DAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_DAT_VAL = 0xffffffff;
        constexpr   int DIG_PWR_DAT_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_DAT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_DAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_DAT_P = 0x2c8;
        XDB__REG_STRING_TYPE  DIG_PWR_DAT_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_DAT_P_ADR = 0x3;
        constexpr   int DIG_PWR_DAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_PWR_DAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_TRG_CTL
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_TRG_CTL = 0x2cc;
        XDB__REG_STRING_TYPE  DIG_PWR_TRG_CTL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_PWR_TRG_STATE = 0x30000000;
        constexpr   int DIG_PWR_TRG_CTL_PWR_TRG_STATE_OFFSET = 28;
        constexpr   int DIG_PWR_TRG_CTL_PWR_TRG_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_RISE_OR_FALL_WE = 0x8000000;
        constexpr   int DIG_PWR_TRG_CTL_RISE_OR_FALL_WE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_RISE_OR_FALL = 0x4000000;
        constexpr   int DIG_PWR_TRG_CTL_RISE_OR_FALL_OFFSET = 26;
        constexpr   int DIG_PWR_TRG_CTL_RISE_OR_FALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_WINDOW2_WE = 0x2000000;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW2_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_WINDOW2 = 0x1ffe000;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW2_OFFSET = 13;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_WINDOW1_WE = 0x1000;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW1_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_WINDOW1 = 0xfff;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW1_OFFSET = 0;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW1_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_TRG_LVL1
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_TRG_LVL1 = 0x2d0;
        XDB__REG_STRING_TYPE  DIG_PWR_TRG_LVL1_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_LVL1_VAL = 0xffffffff;
        constexpr   int DIG_PWR_TRG_LVL1_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_TRG_LVL1_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_TRG_LVL2
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_TRG_LVL2 = 0x2d4;
        XDB__REG_STRING_TYPE  DIG_PWR_TRG_LVL2_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_LVL2_VAL = 0xffffffff;
        constexpr   int DIG_PWR_TRG_LVL2_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_TRG_LVL2_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_PWR_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_PWR_CNT = 0x2d8;
        XDB__REG_STRING_TYPE  DIG_TRG_PWR_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_PWR_CNT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_PWR_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_PWR_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_CSR = 0x2dc;
        XDB__REG_STRING_TYPE  DIG_UTP_CSR_EXCLUDE = "UTP_READ_START";
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_WHILE_IDLE = 0x800;
        constexpr   int DIG_UTP_CSR_UTP_READ_WHILE_IDLE_OFFSET = 11;
        constexpr   int DIG_UTP_CSR_UTP_READ_WHILE_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_RDY = 0x400;
        constexpr   int DIG_UTP_CSR_UTP_READ_RDY_OFFSET = 10;
        constexpr   int DIG_UTP_CSR_UTP_READ_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_BUSY = 0x200;
        constexpr   int DIG_UTP_CSR_UTP_READ_BUSY_OFFSET = 9;
        constexpr   int DIG_UTP_CSR_UTP_READ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_STOP = 0x20;
        constexpr   int DIG_UTP_CSR_UTP_READ_STOP_OFFSET = 5;
        constexpr   int DIG_UTP_CSR_UTP_READ_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_START = 0x10;
        constexpr   int DIG_UTP_CSR_UTP_READ_START_OFFSET = 4;
        constexpr   int DIG_UTP_CSR_UTP_READ_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_PORT_WE = 0x8;
        constexpr   int DIG_UTP_CSR_UTP_READ_PORT_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_PORT = 0x4;
        constexpr   int DIG_UTP_CSR_UTP_READ_PORT_OFFSET = 2;
        constexpr   int DIG_UTP_CSR_UTP_READ_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_CH_WE = 0x2;
        constexpr   int DIG_UTP_CSR_UTP_READ_CH_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_CH = 0x1;
        constexpr   int DIG_UTP_CSR_UTP_READ_CH_OFFSET = 0;
        constexpr   int DIG_UTP_CSR_UTP_READ_CH_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_START_ADR
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_START_ADR = 0x2e0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_START_ADR_VAL_WE = 0x40000000;
        constexpr   int DIG_UTP_START_ADR_VAL_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_START_ADR_VAL = 0x3fffffff;
        constexpr   int DIG_UTP_START_ADR_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_START_ADR_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_DATA = 0x2e4;
        constexpr   int  DIG_UTP_DATA_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DATA_VAL = 0xffffffff;
        constexpr   int DIG_UTP_DATA_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_DATA_VAL_RESET = 0x0;
        constexpr   double DIG_UTP_DATA_VAL_SIGN = 31;
        XDB__REG_STRING_TYPE DIG_UTP_DATA_VAL_MODE = "2s-comp";
        constexpr   double DIG_UTP_DATA_VAL_LSB = 30.52e-6;
        // Definitions for DIG_rev0::DIG_UTP_DBG
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_DBG = 0x2e8;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_STATE = 0x70000000;
        constexpr   int DIG_UTP_DBG_RDREQ_STATE_OFFSET = 28;
        constexpr   int DIG_UTP_DBG_RDREQ_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_STATE = 0x7000000;
        constexpr   int DIG_UTP_DBG_PPWR_STATE_OFFSET = 24;
        constexpr   int DIG_UTP_DBG_PPWR_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPRD_STATE = 0x700000;
        constexpr   int DIG_UTP_DBG_PPRD_STATE_OFFSET = 20;
        constexpr   int DIG_UTP_DBG_PPRD_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_SEGWR_FIFO_OVF = 0x80000;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_OVF_OFFSET = 19;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_SEGWR_FIFO_UNF = 0x40000;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_UNF_OFFSET = 18;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_SEGWR_FIFO_FULL = 0x20000;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_FULL_OFFSET = 17;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_SEGWR_FIFO_EMP = 0x10000;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_EMP_OFFSET = 16;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_EMP_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_1_OVF = 0x8000;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_OVF_OFFSET = 15;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_1_UNF = 0x4000;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_UNF_OFFSET = 14;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_1_FULL = 0x2000;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_FULL_OFFSET = 13;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_1_EMP = 0x1000;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_EMP_OFFSET = 12;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_EMP_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_2_OVF = 0x800;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_OVF_OFFSET = 11;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_2_UNF = 0x400;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_UNF_OFFSET = 10;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_2_FULL = 0x200;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_FULL_OFFSET = 9;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_2_EMP = 0x100;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_EMP_OFFSET = 8;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_EMP_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDRET_FIFO_OVF = 0x80;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_OVF_OFFSET = 7;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDRET_FIFO_UNF = 0x40;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_UNF_OFFSET = 6;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDRET_FIFO_FULL = 0x20;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_FULL_OFFSET = 5;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDRET_FIFO_EMP = 0x10;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_EMP_OFFSET = 4;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_EMP_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_FIFO_OVF = 0x8;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_OVF_OFFSET = 3;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_FIFO_UNF = 0x4;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_UNF_OFFSET = 2;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_FIFO_FULL = 0x2;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_FULL_OFFSET = 1;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_FIFO_EMP = 0x1;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_EMP_OFFSET = 0;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_EMP_RESET = 0x1;
        // Definitions for DIG_rev0::DIG_UTP_DBG2
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_DBG2 = 0x2f8;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_CAP_START_SAMP_CH3_4 = 0x380;
        constexpr   int DIG_UTP_DBG2_CAP_START_SAMP_CH3_4_OFFSET = 7;
        constexpr   int DIG_UTP_DBG2_CAP_START_SAMP_CH3_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_CAP_START_SAMP_CH1_2 = 0x70;
        constexpr   int DIG_UTP_DBG2_CAP_START_SAMP_CH1_2_OFFSET = 4;
        constexpr   int DIG_UTP_DBG2_CAP_START_SAMP_CH1_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_DFA_FIFO_OVF = 0x8;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_OVF_OFFSET = 3;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_DFA_FIFO_UNF = 0x4;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_UNF_OFFSET = 2;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_DFA_FIFO_FULL = 0x2;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_FULL_OFFSET = 1;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_DFA_FIFO_EMP = 0x1;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_EMP_OFFSET = 0;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_EMP_RESET = 0x1;
        // Definitions for DIG_rev0::DIG_UTP_MULT_FAC0
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_MULT_FAC0 = 0x2ec;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_MULT_FAC0_VAL = 0xffffffff;
        constexpr   int DIG_UTP_MULT_FAC0_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_MULT_FAC0_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_MULT_FAC1
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_MULT_FAC1 = 0x2f0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_MULT_FAC1_VAL = 0xffffffff;
        constexpr   int DIG_UTP_MULT_FAC1_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_MULT_FAC1_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_RDREQ_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_RDREQ_CNT = 0x2f4;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_RDREQ_CNT_VAL = 0xffffffff;
        constexpr   int DIG_UTP_RDREQ_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_RDREQ_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TEST_DDS_CTL
        constexpr  XDB::REG_ADDR_TYPE DIG_TEST_DDS_CTL = 0x2fc;
        XDB__REG_STRING_TYPE  DIG_TEST_DDS_CTL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_DDS_CTL_PHASE_INC_WE = 0x40000000;
        constexpr   int DIG_TEST_DDS_CTL_PHASE_INC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_DDS_CTL_PHASE_INC = 0x3fffffff;
        constexpr   int DIG_TEST_DDS_CTL_PHASE_INC_OFFSET = 0;
        constexpr   int DIG_TEST_DDS_CTL_PHASE_INC_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TEST_AUX
        constexpr  XDB::REG_ADDR_TYPE DIG_TEST_AUX = 0x300;
        XDB__REG_STRING_TYPE  DIG_TEST_AUX_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_UTP_FIRST_SAMP2 = 0x3c000;
        constexpr   int DIG_TEST_AUX_UTP_FIRST_SAMP2_OFFSET = 14;
        constexpr   int DIG_TEST_AUX_UTP_FIRST_SAMP2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_UTP_FIRST_SAMP1 = 0x3c00;
        constexpr   int DIG_TEST_AUX_UTP_FIRST_SAMP1_OFFSET = 10;
        constexpr   int DIG_TEST_AUX_UTP_FIRST_SAMP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_BLOCK2_BYPASS_WE = 0x200;
        constexpr   int DIG_TEST_AUX_BLOCK2_BYPASS_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_BLOCK2_BYPASS = 0x100;
        constexpr   int DIG_TEST_AUX_BLOCK2_BYPASS_OFFSET = 8;
        constexpr   int DIG_TEST_AUX_BLOCK2_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_TEST_DDS_MODE_WE = 0x80;
        constexpr   int DIG_TEST_AUX_TEST_DDS_MODE_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_TEST_DDS_MODE = 0x40;
        constexpr   int DIG_TEST_AUX_TEST_DDS_MODE_OFFSET = 6;
        constexpr   int DIG_TEST_AUX_TEST_DDS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_PWR_MEASURE_TEST_WE = 0x20;
        constexpr   int DIG_TEST_AUX_PWR_MEASURE_TEST_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_PWR_MEASURE_TEST = 0x10;
        constexpr   int DIG_TEST_AUX_PWR_MEASURE_TEST_OFFSET = 4;
        constexpr   int DIG_TEST_AUX_PWR_MEASURE_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_PATGEN_RATE_EXT_WE = 0x8;
        constexpr   int DIG_TEST_AUX_PATGEN_RATE_EXT_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_PATGEN_RATE_EXT = 0x7;
        constexpr   int DIG_TEST_AUX_PATGEN_RATE_EXT_OFFSET = 0;
        constexpr   int DIG_TEST_AUX_PATGEN_RATE_EXT_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_XSEG_CTL
        constexpr  XDB::REG_ADDR_TYPE DIG_XSEG_CTL = 0x304;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_DDC_EN_WE = 0x40000;
        constexpr   int DIG_XSEG_CTL_DDC_EN_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_DDC_EN = 0x20000;
        constexpr   int DIG_XSEG_CTL_DDC_EN_OFFSET = 17;
        constexpr   int DIG_XSEG_CTL_DDC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SYSREF_RST_EN_WE = 0x10000;
        constexpr   int DIG_XSEG_CTL_SYSREF_RST_EN_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SYSREF_RST_EN = 0x8000;
        constexpr   int DIG_XSEG_CTL_SYSREF_RST_EN_OFFSET = 15;
        constexpr   int DIG_XSEG_CTL_SYSREF_RST_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_1_VAL = 0x4000;
        constexpr   int DIG_XSEG_CTL_SL2SL_1_VAL_OFFSET = 14;
        constexpr   int DIG_XSEG_CTL_SL2SL_1_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_0_VAL = 0x2000;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_VAL_OFFSET = 13;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_1_DRV_WE = 0x1000;
        constexpr   int DIG_XSEG_CTL_SL2SL_1_DRV_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_1_DRV = 0xc00;
        constexpr   int DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_0_DRV_WE = 0x200;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_DRV_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_0_DRV = 0x180;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET = 7;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_UTP_SYNC = 0x40;
        constexpr   int DIG_XSEG_CTL_UTP_SYNC_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_START_MASTER_SRC_WE = 0x20;
        constexpr   int DIG_XSEG_CTL_START_MASTER_SRC_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_START_MASTER_SRC = 0x1c;
        constexpr   int DIG_XSEG_CTL_START_MASTER_SRC_OFFSET = 2;
        constexpr   int DIG_XSEG_CTL_START_MASTER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_START_MASTER_WE = 0x2;
        constexpr   int DIG_XSEG_CTL_START_MASTER_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_START_MASTER = 0x1;
        constexpr   int DIG_XSEG_CTL_START_MASTER_OFFSET = 0;
        constexpr   int DIG_XSEG_CTL_START_MASTER_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TUNE_L
        constexpr  XDB::REG_ADDR_TYPE DIG_TUNE_L = 0x308;
        XDB__REG_STRING_TYPE  DIG_TUNE_L_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TUNE_L_DATL = 0xffffffff;
        constexpr   int DIG_TUNE_L_DATL_OFFSET = 0;
        constexpr   int DIG_TUNE_L_DATL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TUNE_H
        constexpr  XDB::REG_ADDR_TYPE DIG_TUNE_H = 0x30c;
        XDB__REG_STRING_TYPE  DIG_TUNE_H_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TUNE_H_DATH = 0xffff;
        constexpr   int DIG_TUNE_H_DATH_OFFSET = 0;
        constexpr   int DIG_TUNE_H_DATH_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_SAMPLES
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_SAMPLES = 0x310;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_SAMPLES_VAL = 0xffffffff;
        constexpr   int DIG_UTP_SAMPLES_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_SAMPLES_VAL_RESET = 0x0;
        // End Module DIG
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("SAIL");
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
            // Module LBILA
            myRegs.add(new XDB::RegisterInfo("ILA_CSR", ILA_CSR, 0, 0x3fff3),
                       new XDB::RWBitControl(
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
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_MSK", ILA_TRG_MSK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_VAL", ILA_TRG_VAL, 0, 0xffffffff));
            // Module GLOBAL
            myRegs.add(new XDB::RegisterInfo("FLASH_SPI_CSR", FLASH_SPI_CSR, 0, 0x301f0),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FLASH_SPI_CSR_RD_ERR), static_cast<unsigned int>(FLASH_SPI_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(FLASH_SPI_CSR_WR_ERR), static_cast<unsigned int>(FLASH_SPI_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(FLASH_SPI_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(FLASH_SPI_CSR_PORT_WE), static_cast<unsigned int>(0x10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FLASH_SPI_RD", FLASH_SPI_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FLASH_SPI_RD_DMA", FLASH_SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("FLASH_SPI_WR", FLASH_SPI_WR, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("SAIL_CONTROL", SAIL_CONTROL, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_TRG_SYNC_NEW_EN_WE), static_cast<unsigned int>(SAIL_CONTROL_TRG_SYNC_NEW_EN),
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_CH1_START_TRG_WE), static_cast<unsigned int>(SAIL_CONTROL_CH1_START_TRG),
                           "W", static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_RST), static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_RST),
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_NO_WRAP_WE), static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_NO_WRAP),
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_EN_WE), static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_EN),
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_CH2_START_TRG_WE), static_cast<unsigned int>(SAIL_CONTROL_CH2_START_TRG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_DCV_CTL", SAIL_DCV_CTL, "0,2..3", 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_DCV_CTL_TEST_MODE_WE), static_cast<unsigned int>(SAIL_DCV_CTL_TEST_MODE),
                           "WE", static_cast<unsigned int>(SAIL_DCV_CTL_DCV_ADC_INPUT_WE), static_cast<unsigned int>(SAIL_DCV_CTL_DCV_ADC_INPUT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_PATGEN", SAIL_PATGEN, "0,2..3", 0xffff),
                       new XDB::MemHydrant(8192,SAIL_PATGEN_P,SAIL_PATGEN_P_ADR));
            myRegs.add(new XDB::RegisterInfo("SAIL_PATGEN_P", SAIL_PATGEN_P, "0,2..3", 0x1fff));
            myRegs.add(new XDB::RegisterInfo("SAIL_PATGEN_SZ", SAIL_PATGEN_SZ, "0,2..3", 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_PATGEN_SZ_VAL_WE), static_cast<unsigned int>(SAIL_PATGEN_SZ_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_STATUS", SAIL_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SAIL_SWITCH_CTL", SAIL_SWITCH_CTL, "0-3", 0x7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SAIL_SWITCH_CTL_ERROR), static_cast<unsigned int>(SAIL_SWITCH_CTL_ERROR),
                           "WE", static_cast<unsigned int>(SAIL_SWITCH_CTL_CONNECT_WE), static_cast<unsigned int>(SAIL_SWITCH_CTL_CONNECT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_SWITCH_DEL", SAIL_SWITCH_DEL, "0,2..3", 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_SWITCH_DEL_VAL_WE), static_cast<unsigned int>(SAIL_SWITCH_DEL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_TEST_TEMP", SAIL_TEST_TEMP, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SAIL_TRG_TEST", SAIL_TRG_TEST, 0, 0x1ff80),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE), static_cast<unsigned int>(SAIL_TRG_TEST_TRG_BUS_FRC_EN),
                           "WE", static_cast<unsigned int>(SAIL_TRG_TEST_TRG_BUS_FRC_WE), static_cast<unsigned int>(SAIL_TRG_TEST_TRG_BUS_FRC), static_cast<const char*>(0)));
            // Module DIG
            myRegs.add(new XDB::RegisterInfo("DBG_DIG_DCV", DBG_DIG_DCV, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_ADC_IMM_DATA", DIG_ADC_IMM_DATA, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_CAPTURE_ADR", DIG_CAPTURE_ADR, "0,2..3", 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_CAPTURE_CNT", DIG_CAPTURE_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_CAPTURE_SZ", DIG_CAPTURE_SZ, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_CAP_DATA", DIG_CAP_DATA, "0,2..3", 0xffff),
                       new XDB::MemHydrant(1024,DIG_CAP_DATA_P,DIG_CAP_DATA_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_CAP_DATA_P", DIG_CAP_DATA_P, "0,2..3", 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIG_CONTROL", DIG_CONTROL, "0,2..3", 0xffffff7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_CONTROL_DDC_EN_WE), static_cast<unsigned int>(DIG_CONTROL_DDC_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_XSEG_START_EN_WE), static_cast<unsigned int>(DIG_CONTROL_XSEG_START_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_TEST_DDS_EN_WE), static_cast<unsigned int>(DIG_CONTROL_TEST_DDS_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_PWR_DEL_COMP_EN_WE), static_cast<unsigned int>(DIG_CONTROL_PWR_DEL_COMP_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_PATGEN_SYNC_WE), static_cast<unsigned int>(DIG_CONTROL_PATGEN_SYNC),
                           "W", static_cast<unsigned int>(DIG_CONTROL_DSP_RST), static_cast<unsigned int>(DIG_CONTROL_DSP_RST),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_PATGEN_RATE_WE), static_cast<unsigned int>(DIG_CONTROL_PATGEN_RATE),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_PATGEN_EN_WE), static_cast<unsigned int>(DIG_CONTROL_PATGEN_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_TEST_RAMP_EN_WE), static_cast<unsigned int>(DIG_CONTROL_TEST_RAMP_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_ARM_DELAY_EN_WE), static_cast<unsigned int>(DIG_CONTROL_ARM_DELAY_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_UTP_EN_WE), static_cast<unsigned int>(DIG_CONTROL_UTP_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_START_MODE_WE), static_cast<unsigned int>(DIG_CONTROL_START_MODE),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_CAPTURE_ARM_WE), static_cast<unsigned int>(DIG_CONTROL_CAPTURE_ARM),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_ADC_DATA_INVERT_WE), static_cast<unsigned int>(DIG_CONTROL_ADC_DATA_INVERT),
                           "W", static_cast<unsigned int>(DIG_CONTROL_ADC_OVERRANGE_CLR), static_cast<unsigned int>(DIG_CONTROL_ADC_OVERRANGE_CLR),
                           "W", static_cast<unsigned int>(DIG_CONTROL_CAPTURE_STOP), static_cast<unsigned int>(DIG_CONTROL_CAPTURE_STOP),
                           "W", static_cast<unsigned int>(DIG_CONTROL_CAPTURE_START), static_cast<unsigned int>(DIG_CONTROL_CAPTURE_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_DDR_BIST_CSR", DIG_DDR_BIST_CSR, 0, 0x3ef),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_DDR_BIST_CSR_EDAT_PTR_WE), static_cast<unsigned int>(DIG_DDR_BIST_CSR_EDAT_PTR),
                           "WE", static_cast<unsigned int>(DIG_DDR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(DIG_DDR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_DDR_BIST_DPTH", DIG_DDR_BIST_DPTH, 0, 0x7fffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_DDR_BIST_EADR", DIG_DDR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_DDR_BIST_EDAT", DIG_DDR_BIST_EDAT, 0, 0x0),
                       new XDB::MemHydrant(16,DIG_DDR_BIST_CSR,DIG_DDR_BIST_CSR_EDAT_PTR));
            myRegs.add(new XDB::RegisterInfo("DIG_DPATH_DEL", DIG_DPATH_DEL, "0,2..3", 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_DPATH_DEL_VAL_WE), static_cast<unsigned int>(DIG_DPATH_DEL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_DSP", DIG_DSP, "0,2..3", 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_DSP_DDC_DBG_WE), static_cast<unsigned int>(DIG_DSP_DDC_DBG),
                           "WE", static_cast<unsigned int>(DIG_DSP_DDC_TEST_EN_WE), static_cast<unsigned int>(DIG_DSP_DDC_TEST_EN),
                           "RC", static_cast<unsigned int>(DIG_DSP_ADC_MAX_CODE_DETECTED), static_cast<unsigned int>(DIG_DSP_ADC_MAX_CODE_DETECTED),
                           "RC", static_cast<unsigned int>(DIG_DSP_GAIN_2X_OVF_UNF), static_cast<unsigned int>(DIG_DSP_GAIN_2X_OVF_UNF),
                           "WE", static_cast<unsigned int>(DIG_DSP_GAIN_2X_WE), static_cast<unsigned int>(DIG_DSP_GAIN_2X),
                           "WE", static_cast<unsigned int>(DIG_DSP_FPGA_PWR_DECIM_WE), static_cast<unsigned int>(DIG_DSP_FPGA_PWR_DECIM),
                           "WE", static_cast<unsigned int>(DIG_DSP_REAL_OR_CMPLX_WE), static_cast<unsigned int>(DIG_DSP_REAL_OR_CMPLX),
                           "WE", static_cast<unsigned int>(DIG_DSP_FPGA_DSP_DECIM_WE), static_cast<unsigned int>(DIG_DSP_FPGA_DSP_DECIM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_CLK_FREQ", DIG_JESD_CLK_FREQ, 0, 0x28003ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CNT_OVF), static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CNT_OVF),
                           "RC", static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CLK_DET), static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CLK_DET),
                           "WE", static_cast<unsigned int>(DIG_JESD_CLK_FREQ_WINDOW_WE), static_cast<unsigned int>(DIG_JESD_CLK_FREQ_WINDOW),
                           "W", static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CNT_EN), static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CNT_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_CSR", DIG_JESD_CSR, 0, 0x5),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIG_JESD_CSR_JESD_REG_RST), static_cast<unsigned int>(DIG_JESD_CSR_JESD_REG_RST),
                           "W", static_cast<unsigned int>(DIG_JESD_CSR_JESD_RST), static_cast<unsigned int>(DIG_JESD_CSR_JESD_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_INTREG", DIG_JESD_INTREG, 0, 0xffffffff),
                       new XDB::MemHydrant(65536,DIG_JESD_INTREG_P,DIG_JESD_INTREG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_INTREG_P", DIG_JESD_INTREG_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_PHY_DAT", DIG_JESD_PHY_DAT, 0, 0xffffffff),
                       new XDB::MemHydrant(4096,DIG_JESD_PHY_DAT_P,DIG_JESD_PHY_DAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_PHY_DAT_P", DIG_JESD_PHY_DAT_P, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("DIG_MEMDAT", DIG_MEMDAT, "0,2..3", 0xffffffff),
                       new XDB::MemHydrant(65536,DIG_MEMDAT_P,DIG_MEMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_MEMDAT_P", DIG_MEMDAT_P, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_MEM_CSR", DIG_MEM_CSR, 0, 0x6de),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_RW_Q_UNF), static_cast<unsigned int>(DIG_MEM_CSR_CPU_RW_Q_UNF),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_RW_Q_OVF), static_cast<unsigned int>(DIG_MEM_CSR_CPU_RW_Q_OVF),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_RDAT_Q_UNF), static_cast<unsigned int>(DIG_MEM_CSR_CPU_RDAT_Q_UNF),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_RDAT_Q_OVF), static_cast<unsigned int>(DIG_MEM_CSR_CPU_RDAT_Q_OVF),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_COLLISION), static_cast<unsigned int>(DIG_MEM_CSR_CPU_COLLISION),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_BIST_COLLISION), static_cast<unsigned int>(DIG_MEM_CSR_BIST_COLLISION),
                           "WE", static_cast<unsigned int>(DIG_MEM_CSR_DDR4_RST_WE), static_cast<unsigned int>(DIG_MEM_CSR_DDR4_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_NUM_AVG_ACT", DIG_NUM_AVG_ACT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_NUM_AVG_REQ", DIG_NUM_AVG_REQ, "0,2..3", 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_NUM_AVG_REQ_VAL_WE), static_cast<unsigned int>(DIG_NUM_AVG_REQ_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_NUM_LOOPS_ACT", DIG_NUM_LOOPS_ACT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_NUM_LOOPS_REQ", DIG_NUM_LOOPS_REQ, "0,2..3", 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_NUM_LOOPS_REQ_VAL_WE), static_cast<unsigned int>(DIG_NUM_LOOPS_REQ_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_PRBS23_CSR", DIG_PRBS23_CSR, "0,2..3", 0x3b),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_PRBS23_CSR_MODE_WE), static_cast<unsigned int>(DIG_PRBS23_CSR_MODE),
                           "RC", static_cast<unsigned int>(DIG_PRBS23_CSR_ERR), static_cast<unsigned int>(DIG_PRBS23_CSR_ERR),
                           "W", static_cast<unsigned int>(DIG_PRBS23_CSR_STOP), static_cast<unsigned int>(DIG_PRBS23_CSR_STOP),
                           "W", static_cast<unsigned int>(DIG_PRBS23_CSR_START), static_cast<unsigned int>(DIG_PRBS23_CSR_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_PRBS23_ERR_CNT", DIG_PRBS23_ERR_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_PRBS23_LEN", DIG_PRBS23_LEN, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_DAT", DIG_PWR_DAT, "0,2..3", 0x0),
                       new XDB::MemHydrant(4,DIG_PWR_DAT_P,DIG_PWR_DAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_DAT_P", DIG_PWR_DAT_P, "0,2..3", 0x3));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_HOLDOFF", DIG_PWR_HOLDOFF, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_TRG_CTL", DIG_PWR_TRG_CTL, "0,2..3", 0xfffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_PWR_TRG_CTL_RISE_OR_FALL_WE), static_cast<unsigned int>(DIG_PWR_TRG_CTL_RISE_OR_FALL),
                           "WE", static_cast<unsigned int>(DIG_PWR_TRG_CTL_WINDOW2_WE), static_cast<unsigned int>(DIG_PWR_TRG_CTL_WINDOW2),
                           "WE", static_cast<unsigned int>(DIG_PWR_TRG_CTL_WINDOW1_WE), static_cast<unsigned int>(DIG_PWR_TRG_CTL_WINDOW1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_TRG_LVL1", DIG_PWR_TRG_LVL1, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_TRG_LVL2", DIG_PWR_TRG_LVL2, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_WINDOW", DIG_PWR_WINDOW, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_REORDER_DAT", DIG_REORDER_DAT, 0, 0xffffffff),
                       new XDB::MemHydrant(4,DIG_REORDER_DAT_P,DIG_REORDER_DAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_REORDER_DAT_P", DIG_REORDER_DAT_P, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("DIG_SPI_CSR", DIG_SPI_CSR, 0, 0x3cfff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_SPI_CSR_RD_ERR), static_cast<unsigned int>(DIG_SPI_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(DIG_SPI_CSR_WR_ERR), static_cast<unsigned int>(DIG_SPI_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_MODE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_PORT_WE), static_cast<unsigned int>(DIG_SPI_CSR_PORT),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_SPEED_WE), static_cast<unsigned int>(0xb), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_SPI_RD", DIG_SPI_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_SPI_RD_DMA", DIG_SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_SPI_WR", DIG_SPI_WR, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_STATUS", DIG_STATUS, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_SYNC_BUS", DIG_SYNC_BUS, "0,2..3", 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_SYNC_BUS_STOP_ENABLE_WE), static_cast<unsigned int>(DIG_SYNC_BUS_STOP_ENABLE),
                           "WE", static_cast<unsigned int>(DIG_SYNC_BUS_START_ENABLE_WE), static_cast<unsigned int>(DIG_SYNC_BUS_START_ENABLE),
                           "WE", static_cast<unsigned int>(DIG_SYNC_BUS_ARM_ENABLE_WE), static_cast<unsigned int>(DIG_SYNC_BUS_ARM_ENABLE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TEST_AUX", DIG_TEST_AUX, "0,2..3", 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TEST_AUX_BLOCK2_BYPASS_WE), static_cast<unsigned int>(DIG_TEST_AUX_BLOCK2_BYPASS),
                           "WE", static_cast<unsigned int>(DIG_TEST_AUX_TEST_DDS_MODE_WE), static_cast<unsigned int>(DIG_TEST_AUX_TEST_DDS_MODE),
                           "WE", static_cast<unsigned int>(DIG_TEST_AUX_PWR_MEASURE_TEST_WE), static_cast<unsigned int>(DIG_TEST_AUX_PWR_MEASURE_TEST),
                           "WE", static_cast<unsigned int>(DIG_TEST_AUX_PATGEN_RATE_EXT_WE), static_cast<unsigned int>(DIG_TEST_AUX_PATGEN_RATE_EXT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TEST_DDS_CTL", DIG_TEST_DDS_CTL, "0,2..3", 0x7fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TEST_DDS_CTL_PHASE_INC_WE), static_cast<unsigned int>(DIG_TEST_DDS_CTL_PHASE_INC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TEST_RAMP_GEN", DIG_TEST_RAMP_GEN, "0,2..3", 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE), static_cast<unsigned int>(DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK),
                           "WE", static_cast<unsigned int>(DIG_TEST_RAMP_GEN_INCREMENT_WE), static_cast<unsigned int>(DIG_TEST_RAMP_GEN_INCREMENT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_CPU_CNT", DIG_TRG_CPU_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_LOG_CNT", DIG_TRG_LOG_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_LOG_DAT", DIG_TRG_LOG_DAT, 0, 0x0),
                       new XDB::MemHydrant(2048,DIG_TRG_LOG_DAT_P,DIG_TRG_LOG_DAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_LOG_DAT_P", DIG_TRG_LOG_DAT_P, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_NEG_DEL", DIG_TRG_NEG_DEL, "0,2..3", 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TRG_NEG_DEL_VAL_WE), static_cast<unsigned int>(DIG_TRG_NEG_DEL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_POS_DEL", DIG_TRG_POS_DEL, "0,2..3", 0x7fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TRG_POS_DEL_VAL_WE), static_cast<unsigned int>(DIG_TRG_POS_DEL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_PWR_CNT", DIG_TRG_PWR_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_SYNC_CNT", DIG_TRG_SYNC_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_TUNE_H", DIG_TUNE_H, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIG_TUNE_L", DIG_TUNE_L, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_CSR", DIG_UTP_CSR, 0, 0x83f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_WHILE_IDLE), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_WHILE_IDLE),
                           "W", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_STOP), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_STOP),
                           "W", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_START), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_START),
                           "WE", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_PORT_WE), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_PORT),
                           "WE", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_CH_WE), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_CH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_DATA", DIG_UTP_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_DBG", DIG_UTP_DBG, 0, 0xccccc),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_SEGWR_FIFO_OVF), static_cast<unsigned int>(DIG_UTP_DBG_SEGWR_FIFO_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_SEGWR_FIFO_UNF), static_cast<unsigned int>(DIG_UTP_DBG_SEGWR_FIFO_UNF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_1_OVF), static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_1_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_1_UNF), static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_1_UNF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_2_OVF), static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_2_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_2_UNF), static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_2_UNF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_RDRET_FIFO_OVF), static_cast<unsigned int>(DIG_UTP_DBG_RDRET_FIFO_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_RDRET_FIFO_UNF), static_cast<unsigned int>(DIG_UTP_DBG_RDRET_FIFO_UNF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_RDREQ_FIFO_OVF), static_cast<unsigned int>(DIG_UTP_DBG_RDREQ_FIFO_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_RDREQ_FIFO_UNF), static_cast<unsigned int>(DIG_UTP_DBG_RDREQ_FIFO_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_DBG2", DIG_UTP_DBG2, 0, 0xc),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG2_DFA_FIFO_OVF), static_cast<unsigned int>(DIG_UTP_DBG2_DFA_FIFO_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG2_DFA_FIFO_UNF), static_cast<unsigned int>(DIG_UTP_DBG2_DFA_FIFO_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_MULT_FAC0", DIG_UTP_MULT_FAC0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_MULT_FAC1", DIG_UTP_MULT_FAC1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_PERIOD", DIG_UTP_PERIOD, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_RDREQ_CNT", DIG_UTP_RDREQ_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_SAMPLES", DIG_UTP_SAMPLES, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_START_ADR", DIG_UTP_START_ADR, 0, 0x7fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_UTP_START_ADR_VAL_WE), static_cast<unsigned int>(DIG_UTP_START_ADR_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_XSEG_CTL", DIG_XSEG_CTL, 0, 0x79fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_DDC_EN_WE), static_cast<unsigned int>(DIG_XSEG_CTL_DDC_EN),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_SYSREF_RST_EN_WE), static_cast<unsigned int>(DIG_XSEG_CTL_SYSREF_RST_EN),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_SL2SL_1_DRV_WE), static_cast<unsigned int>(DIG_XSEG_CTL_SL2SL_1_DRV),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_SL2SL_0_DRV_WE), static_cast<unsigned int>(DIG_XSEG_CTL_SL2SL_0_DRV),
                           "W", static_cast<unsigned int>(DIG_XSEG_CTL_UTP_SYNC), static_cast<unsigned int>(DIG_XSEG_CTL_UTP_SYNC),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_START_MASTER_SRC_WE), static_cast<unsigned int>(DIG_XSEG_CTL_START_MASTER_SRC),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_START_MASTER_WE), static_cast<unsigned int>(DIG_XSEG_CTL_START_MASTER), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End SAIL

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        SAIL::installRegTable(tbl);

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
      namespace SAIL { 
     // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0_rev0::EVRGEN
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
        // Definitions for CPI_SegRemote_Page0_rev0::EVRDBG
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
        // Definitions for CPI_SegRemote_Page0_rev0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0_rev0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0_rev0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0_rev0::RSRC_MSK_P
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
        // Definitions for CPI_SegRemote_Page0_rev0::FPGA_DIAG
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
        // Definitions for CPI_SegRemote_Page0_rev0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page0
      // Begin Module CPI_SegRemote_Page31
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR = 0x1fd8;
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
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MAJOR = 0xff0000;
        constexpr   int SBSLV_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MINOR = 0xff00;
        constexpr   int SBSLV_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_REV = 0xff;
        constexpr   int SBSLV_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page31
      // Begin Module LBILA
        // Definitions for LBILA_rev0::ILA_CSR
        constexpr  XDB::REG_ADDR_TYPE ILA_CSR = 0x1f00;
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
      // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::SAIL_STATUS
        constexpr  XDB::REG_ADDR_TYPE SAIL_STATUS = 0x100;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_TRG_SYNC_NEW = 0x10000;
        constexpr   int SAIL_STATUS_TRG_SYNC_NEW_OFFSET = 16;
        constexpr   int SAIL_STATUS_TRG_SYNC_NEW_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_MOD2_CAPTURE_EN = 0x8000;
        constexpr   int SAIL_STATUS_MOD2_CAPTURE_EN_OFFSET = 15;
        constexpr   int SAIL_STATUS_MOD2_CAPTURE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_XSEG_UTP_SYNC_BUSY = 0x4000;
        constexpr   int SAIL_STATUS_XSEG_UTP_SYNC_BUSY_OFFSET = 14;
        constexpr   int SAIL_STATUS_XSEG_UTP_SYNC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_OVERRANGE_DETECTED = 0x2000;
        constexpr   int SAIL_STATUS_OVERRANGE_DETECTED_OFFSET = 13;
        constexpr   int SAIL_STATUS_OVERRANGE_DETECTED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_UTP_READ_RDY = 0x1000;
        constexpr   int SAIL_STATUS_UTP_READ_RDY_OFFSET = 12;
        constexpr   int SAIL_STATUS_UTP_READ_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_UTP_READ_BUSY = 0x800;
        constexpr   int SAIL_STATUS_UTP_READ_BUSY_OFFSET = 11;
        constexpr   int SAIL_STATUS_UTP_READ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DFA_DMA_BUSY = 0x400;
        constexpr   int SAIL_STATUS_DFA_DMA_BUSY_OFFSET = 10;
        constexpr   int SAIL_STATUS_DFA_DMA_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_SWITCH_BUSY = 0x200;
        constexpr   int SAIL_STATUS_SWITCH_BUSY_OFFSET = 9;
        constexpr   int SAIL_STATUS_SWITCH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_CAPTURE_CH2_BUSY = 0x100;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_CH2_BUSY_OFFSET = 8;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_CH2_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_CAPTURE_CH1_BUSY = 0x80;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_CH1_BUSY_OFFSET = 7;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_CH1_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_JESD_RST_BUSY = 0x40;
        constexpr   int SAIL_STATUS_DIG_JESD_RST_BUSY_OFFSET = 6;
        constexpr   int SAIL_STATUS_DIG_JESD_RST_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_SPI_BUSY = 0x20;
        constexpr   int SAIL_STATUS_DIG_SPI_BUSY_OFFSET = 5;
        constexpr   int SAIL_STATUS_DIG_SPI_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_PRBS23_BUSY = 0x10;
        constexpr   int SAIL_STATUS_DIG_PRBS23_BUSY_OFFSET = 4;
        constexpr   int SAIL_STATUS_DIG_PRBS23_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_CAPTURE_BUSY = 0x8;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_BUSY_OFFSET = 3;
        constexpr   int SAIL_STATUS_DIG_CAPTURE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_DDR_INIT_DONE = 0x4;
        constexpr   int SAIL_STATUS_DIG_DDR_INIT_DONE_OFFSET = 2;
        constexpr   int SAIL_STATUS_DIG_DDR_INIT_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_DDR_BIST_BUSY = 0x2;
        constexpr   int SAIL_STATUS_DIG_DDR_BIST_BUSY_OFFSET = 1;
        constexpr   int SAIL_STATUS_DIG_DDR_BIST_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_STATUS_DIG_CLK_FREQ_BUSY = 0x1;
        constexpr   int SAIL_STATUS_DIG_CLK_FREQ_BUSY_OFFSET = 0;
        constexpr   int SAIL_STATUS_DIG_CLK_FREQ_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_TEST_TEMP
        constexpr  XDB::REG_ADDR_TYPE SAIL_TEST_TEMP = 0x104;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_DIG_TEST_SRC_A = 0x80000000;
        constexpr   int SAIL_TEST_TEMP_DIG_TEST_SRC_A_OFFSET = 31;
        constexpr   int SAIL_TEST_TEMP_DIG_TEST_SRC_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_DIG_TEST_SRC_B = 0x40000000;
        constexpr   int SAIL_TEST_TEMP_DIG_TEST_SRC_B_OFFSET = 30;
        constexpr   int SAIL_TEST_TEMP_DIG_TEST_SRC_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_DIG_IN_SRC_A = 0x20000000;
        constexpr   int SAIL_TEST_TEMP_DIG_IN_SRC_A_OFFSET = 29;
        constexpr   int SAIL_TEST_TEMP_DIG_IN_SRC_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_DIG_IN_SRC_B = 0x10000000;
        constexpr   int SAIL_TEST_TEMP_DIG_IN_SRC_B_OFFSET = 28;
        constexpr   int SAIL_TEST_TEMP_DIG_IN_SRC_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TEST_TEMP_TEST_DATA = 0xfffffff;
        constexpr   int SAIL_TEST_TEMP_TEST_DATA_OFFSET = 0;
        constexpr   int SAIL_TEST_TEMP_TEST_DATA_RESET = 0x0;
        // Definitions for GLOBAL_rev0::FLASH_SPI_CSR
        constexpr  XDB::REG_ADDR_TYPE FLASH_SPI_CSR = 0x108;
        constexpr   int  FLASH_SPI_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_BUSY = 0x80000000;
        constexpr   int FLASH_SPI_CSR_BUSY_OFFSET = 31;
        constexpr   int FLASH_SPI_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_SM = 0x7000000;
        constexpr   int FLASH_SPI_CSR_SM_OFFSET = 24;
        constexpr   int FLASH_SPI_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_RD_PTR = 0xc00000;
        constexpr   int FLASH_SPI_CSR_RD_PTR_OFFSET = 22;
        constexpr   int FLASH_SPI_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_RD_ERR = 0x20000;
        constexpr   int FLASH_SPI_CSR_RD_ERR_OFFSET = 17;
        constexpr   int FLASH_SPI_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_WR_ERR = 0x10000;
        constexpr   int FLASH_SPI_CSR_WR_ERR_OFFSET = 16;
        constexpr   int FLASH_SPI_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_MODE = 0x600;
        constexpr   int FLASH_SPI_CSR_MODE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_GLBL_WE = 0x100;
        constexpr   int FLASH_SPI_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int FLASH_SPI_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_GLBL_OE = 0x80;
        constexpr   int FLASH_SPI_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int FLASH_SPI_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_PORT_WE = 0x40;
        constexpr   int FLASH_SPI_CSR_PORT_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_PORT = 0x30;
        constexpr   int FLASH_SPI_CSR_PORT_OFFSET = 4;
        constexpr   int FLASH_SPI_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_CSR_SPEED = 0x3;
        constexpr   int FLASH_SPI_CSR_SPEED_OFFSET = 0;
        // Definitions for GLOBAL_rev0::FLASH_SPI_WR
        constexpr  XDB::REG_ADDR_TYPE FLASH_SPI_WR = 0x110;
        constexpr   int  FLASH_SPI_WR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_RD_RST = 0x8000000;
        constexpr   int FLASH_SPI_WR_RD_RST_OFFSET = 27;
        constexpr   int FLASH_SPI_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_CS = 0x4000000;
        constexpr   int FLASH_SPI_WR_CS_OFFSET = 26;
        constexpr   int FLASH_SPI_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_SHFT_CNT = 0x3000000;
        constexpr   int FLASH_SPI_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int FLASH_SPI_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_BYTE2 = 0xff0000;
        constexpr   int FLASH_SPI_WR_BYTE2_OFFSET = 16;
        constexpr   int FLASH_SPI_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_BYTE1 = 0xff00;
        constexpr   int FLASH_SPI_WR_BYTE1_OFFSET = 8;
        constexpr   int FLASH_SPI_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_WR_BYTE0 = 0xff;
        constexpr   int FLASH_SPI_WR_BYTE0_OFFSET = 0;
        constexpr   int FLASH_SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for GLOBAL_rev0::FLASH_SPI_RD
        constexpr  XDB::REG_ADDR_TYPE FLASH_SPI_RD = 0x10c;
        constexpr   int  FLASH_SPI_RD_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_RD_DAT = 0xffffffff;
        constexpr   int FLASH_SPI_RD_DAT_OFFSET = 0;
        constexpr   int FLASH_SPI_RD_DAT_RESET = 0x0;
        // Definitions for GLOBAL_rev0::FLASH_SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE FLASH_SPI_RD_DMA = 0x114;
        constexpr   int  FLASH_SPI_RD_DMA_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE FLASH_SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int FLASH_SPI_RD_DMA_DAT_OFFSET = 0;
        // Definitions for GLOBAL_rev0::SAIL_CONTROL
        constexpr  XDB::REG_ADDR_TYPE SAIL_CONTROL = 0x118;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_SYNC_NEW_EN_WE = 0x400;
        constexpr   int SAIL_CONTROL_TRG_SYNC_NEW_EN_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_SYNC_NEW_EN = 0x200;
        constexpr   int SAIL_CONTROL_TRG_SYNC_NEW_EN_OFFSET = 9;
        constexpr   int SAIL_CONTROL_TRG_SYNC_NEW_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_CH1_START_TRG_WE = 0x100;
        constexpr   int SAIL_CONTROL_CH1_START_TRG_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_CH1_START_TRG = 0x80;
        constexpr   int SAIL_CONTROL_CH1_START_TRG_OFFSET = 7;
        constexpr   int SAIL_CONTROL_CH1_START_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_RST = 0x40;
        constexpr   int SAIL_CONTROL_TRG_LOG_RST_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_NO_WRAP_WE = 0x20;
        constexpr   int SAIL_CONTROL_TRG_LOG_NO_WRAP_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_NO_WRAP = 0x10;
        constexpr   int SAIL_CONTROL_TRG_LOG_NO_WRAP_OFFSET = 4;
        constexpr   int SAIL_CONTROL_TRG_LOG_NO_WRAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_EN_WE = 0x8;
        constexpr   int SAIL_CONTROL_TRG_LOG_EN_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_TRG_LOG_EN = 0x4;
        constexpr   int SAIL_CONTROL_TRG_LOG_EN_OFFSET = 2;
        constexpr   int SAIL_CONTROL_TRG_LOG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_CH2_START_TRG_WE = 0x2;
        constexpr   int SAIL_CONTROL_CH2_START_TRG_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE SAIL_CONTROL_CH2_START_TRG = 0x1;
        constexpr   int SAIL_CONTROL_CH2_START_TRG_OFFSET = 0;
        constexpr   int SAIL_CONTROL_CH2_START_TRG_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_TRG_TEST
        constexpr  XDB::REG_ADDR_TYPE SAIL_TRG_TEST = 0x11c;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE = 0x10000;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_TRG_BUS_FRC_EN = 0x8000;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_EN_OFFSET = 15;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_TRG_BUS_FRC_WE = 0x4000;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_TRG_BUS_FRC = 0x3f80;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_OFFSET = 7;
        constexpr   int SAIL_TRG_TEST_TRG_BUS_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_KYK_CLK33_MON = 0x40;
        constexpr   int SAIL_TRG_TEST_KYK_CLK33_MON_OFFSET = 6;
        constexpr   int SAIL_TRG_TEST_KYK_CLK33_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH2_STOP_MON = 0x20;
        constexpr   int SAIL_TRG_TEST_CH2_STOP_MON_OFFSET = 5;
        constexpr   int SAIL_TRG_TEST_CH2_STOP_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH1_STOP_MON = 0x10;
        constexpr   int SAIL_TRG_TEST_CH1_STOP_MON_OFFSET = 4;
        constexpr   int SAIL_TRG_TEST_CH1_STOP_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH2_ARM_MON = 0x8;
        constexpr   int SAIL_TRG_TEST_CH2_ARM_MON_OFFSET = 3;
        constexpr   int SAIL_TRG_TEST_CH2_ARM_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH1_ARM_MON = 0x4;
        constexpr   int SAIL_TRG_TEST_CH1_ARM_MON_OFFSET = 2;
        constexpr   int SAIL_TRG_TEST_CH1_ARM_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH2_START_MON = 0x2;
        constexpr   int SAIL_TRG_TEST_CH2_START_MON_OFFSET = 1;
        constexpr   int SAIL_TRG_TEST_CH2_START_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_TRG_TEST_CH1_START_MON = 0x1;
        constexpr   int SAIL_TRG_TEST_CH1_START_MON_OFFSET = 0;
        constexpr   int SAIL_TRG_TEST_CH1_START_MON_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_SWITCH_CTL
        constexpr  XDB::REG_ADDR_TYPE SAIL_SWITCH_CTL = 0x120;
        XDB__REG_STRING_TYPE  SAIL_SWITCH_CTL_EXCLUDE = "CONNECT";
        XDB__REG_STRING_TYPE  SAIL_SWITCH_CTL_RESOURCES = "0-3";
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_CTL_ERROR = 0x4;
        constexpr   int SAIL_SWITCH_CTL_ERROR_OFFSET = 2;
        constexpr   int SAIL_SWITCH_CTL_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_CTL_CONNECT_WE = 0x2;
        constexpr   int SAIL_SWITCH_CTL_CONNECT_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_CTL_CONNECT = 0x1;
        constexpr   int SAIL_SWITCH_CTL_CONNECT_OFFSET = 0;
        constexpr   int SAIL_SWITCH_CTL_CONNECT_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_DCV_CTL
        constexpr  XDB::REG_ADDR_TYPE SAIL_DCV_CTL = 0x124;
        XDB__REG_STRING_TYPE  SAIL_DCV_CTL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_DCV_CTL_TEST_MODE_WE = 0x8;
        constexpr   int SAIL_DCV_CTL_TEST_MODE_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE SAIL_DCV_CTL_TEST_MODE = 0x4;
        constexpr   int SAIL_DCV_CTL_TEST_MODE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE SAIL_DCV_CTL_DCV_ADC_INPUT_WE = 0x2;
        constexpr   int SAIL_DCV_CTL_DCV_ADC_INPUT_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE SAIL_DCV_CTL_DCV_ADC_INPUT = 0x1;
        constexpr   int SAIL_DCV_CTL_DCV_ADC_INPUT_OFFSET = 0;
        constexpr   int SAIL_DCV_CTL_DCV_ADC_INPUT_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_SWITCH_DEL
        constexpr  XDB::REG_ADDR_TYPE SAIL_SWITCH_DEL = 0x128;
        XDB__REG_STRING_TYPE  SAIL_SWITCH_DEL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_DEL_BUSY = 0x800;
        constexpr   int SAIL_SWITCH_DEL_BUSY_OFFSET = 11;
        constexpr   int SAIL_SWITCH_DEL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_DEL_VAL_WE = 0x400;
        constexpr   int SAIL_SWITCH_DEL_VAL_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE SAIL_SWITCH_DEL_VAL = 0x3ff;
        constexpr   int SAIL_SWITCH_DEL_VAL_OFFSET = 0;
        constexpr   int SAIL_SWITCH_DEL_VAL_RESET = 0x64;
        // Definitions for GLOBAL_rev0::SAIL_PATGEN
        constexpr  XDB::REG_ADDR_TYPE SAIL_PATGEN = 0x12c;
        XDB__REG_STRING_TYPE  SAIL_PATGEN_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_PATGEN_VAL = 0xffff;
        constexpr   int SAIL_PATGEN_VAL_OFFSET = 0;
        constexpr   int SAIL_PATGEN_VAL_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_PATGEN_P
        constexpr  XDB::REG_ADDR_TYPE SAIL_PATGEN_P = 0x130;
        XDB__REG_STRING_TYPE  SAIL_PATGEN_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_PATGEN_P_ADR = 0x1fff;
        constexpr   int SAIL_PATGEN_P_ADR_OFFSET = 0;
        constexpr   int SAIL_PATGEN_P_ADR_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SAIL_PATGEN_SZ
        constexpr  XDB::REG_ADDR_TYPE SAIL_PATGEN_SZ = 0x134;
        XDB__REG_STRING_TYPE  SAIL_PATGEN_SZ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAIL_PATGEN_SZ_VAL_WE = 0x400;
        constexpr   int SAIL_PATGEN_SZ_VAL_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE SAIL_PATGEN_SZ_VAL = 0x3ff;
        constexpr   int SAIL_PATGEN_SZ_VAL_OFFSET = 0;
        constexpr   int SAIL_PATGEN_SZ_VAL_RESET = 0x0;
      // End Module GLOBAL
      // Begin Module DIG
        // Definitions for DIG_rev0::DIG_STATUS
        constexpr  XDB::REG_ADDR_TYPE DIG_STATUS = 0x200;
        XDB__REG_STRING_TYPE  DIG_STATUS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_MEMORY_STATE = 0x3c0;
        constexpr   int DIG_STATUS_MEMORY_STATE_OFFSET = 6;
        constexpr   int DIG_STATUS_MEMORY_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_DFA_CLK_PRESENT = 0x20;
        constexpr   int DIG_STATUS_DFA_CLK_PRESENT_OFFSET = 5;
        constexpr   int DIG_STATUS_DFA_CLK_PRESENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_CAPTURE_STATE = 0x1c;
        constexpr   int DIG_STATUS_CAPTURE_STATE_OFFSET = 2;
        constexpr   int DIG_STATUS_CAPTURE_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_ADC_OVERRANGE = 0x2;
        constexpr   int DIG_STATUS_ADC_OVERRANGE_OFFSET = 1;
        constexpr   int DIG_STATUS_ADC_OVERRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STATUS_CAPTURE_BUSY = 0x1;
        constexpr   int DIG_STATUS_CAPTURE_BUSY_OFFSET = 0;
        constexpr   int DIG_STATUS_CAPTURE_BUSY_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_CONTROL
        constexpr  XDB::REG_ADDR_TYPE DIG_CONTROL = 0x204;
        XDB__REG_STRING_TYPE  DIG_CONTROL_EXCLUDE = "CAPTURE_ARM";
        XDB__REG_STRING_TYPE  DIG_CONTROL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_DDC_EN_WE = 0x80000000;
        constexpr   int DIG_CONTROL_DDC_EN_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_DDC_EN = 0x40000000;
        constexpr   int DIG_CONTROL_DDC_EN_OFFSET = 30;
        constexpr   int DIG_CONTROL_DDC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_XSEG_START_EN_WE = 0x20000000;
        constexpr   int DIG_CONTROL_XSEG_START_EN_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_XSEG_START_EN = 0x10000000;
        constexpr   int DIG_CONTROL_XSEG_START_EN_OFFSET = 28;
        constexpr   int DIG_CONTROL_XSEG_START_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_TEST_DDS_EN_WE = 0x8000000;
        constexpr   int DIG_CONTROL_TEST_DDS_EN_WE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_TEST_DDS_EN = 0x4000000;
        constexpr   int DIG_CONTROL_TEST_DDS_EN_OFFSET = 26;
        constexpr   int DIG_CONTROL_TEST_DDS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PWR_DEL_COMP_EN_WE = 0x2000000;
        constexpr   int DIG_CONTROL_PWR_DEL_COMP_EN_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PWR_DEL_COMP_EN = 0x1000000;
        constexpr   int DIG_CONTROL_PWR_DEL_COMP_EN_OFFSET = 24;
        constexpr   int DIG_CONTROL_PWR_DEL_COMP_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_SYNC_WE = 0x800000;
        constexpr   int DIG_CONTROL_PATGEN_SYNC_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_SYNC = 0x400000;
        constexpr   int DIG_CONTROL_PATGEN_SYNC_OFFSET = 22;
        constexpr   int DIG_CONTROL_PATGEN_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_DSP_RST = 0x200000;
        constexpr   int DIG_CONTROL_DSP_RST_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_RATE_WE = 0x100000;
        constexpr   int DIG_CONTROL_PATGEN_RATE_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_RATE = 0xc0000;
        constexpr   int DIG_CONTROL_PATGEN_RATE_OFFSET = 18;
        constexpr   int DIG_CONTROL_PATGEN_RATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_EN_WE = 0x20000;
        constexpr   int DIG_CONTROL_PATGEN_EN_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_PATGEN_EN = 0x10000;
        constexpr   int DIG_CONTROL_PATGEN_EN_OFFSET = 16;
        constexpr   int DIG_CONTROL_PATGEN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_TEST_RAMP_EN_WE = 0x8000;
        constexpr   int DIG_CONTROL_TEST_RAMP_EN_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_TEST_RAMP_EN = 0x4000;
        constexpr   int DIG_CONTROL_TEST_RAMP_EN_OFFSET = 14;
        constexpr   int DIG_CONTROL_TEST_RAMP_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ARM_DELAY_EN_WE = 0x2000;
        constexpr   int DIG_CONTROL_ARM_DELAY_EN_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ARM_DELAY_EN = 0x1000;
        constexpr   int DIG_CONTROL_ARM_DELAY_EN_OFFSET = 12;
        constexpr   int DIG_CONTROL_ARM_DELAY_EN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_UTP_EN_WE = 0x800;
        constexpr   int DIG_CONTROL_UTP_EN_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_UTP_EN = 0x400;
        constexpr   int DIG_CONTROL_UTP_EN_OFFSET = 10;
        constexpr   int DIG_CONTROL_UTP_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_START_MODE_WE = 0x200;
        constexpr   int DIG_CONTROL_START_MODE_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_START_MODE = 0x100;
        constexpr   int DIG_CONTROL_START_MODE_OFFSET = 8;
        constexpr   int DIG_CONTROL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_CAPTURE_ARM_WE = 0x40;
        constexpr   int DIG_CONTROL_CAPTURE_ARM_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_CAPTURE_ARM = 0x20;
        constexpr   int DIG_CONTROL_CAPTURE_ARM_OFFSET = 5;
        constexpr   int DIG_CONTROL_CAPTURE_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ADC_DATA_INVERT_WE = 0x10;
        constexpr   int DIG_CONTROL_ADC_DATA_INVERT_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ADC_DATA_INVERT = 0x8;
        constexpr   int DIG_CONTROL_ADC_DATA_INVERT_OFFSET = 3;
        constexpr   int DIG_CONTROL_ADC_DATA_INVERT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_ADC_OVERRANGE_CLR = 0x4;
        constexpr   int DIG_CONTROL_ADC_OVERRANGE_CLR_OFFSET = 2;
        constexpr   int DIG_CONTROL_ADC_OVERRANGE_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_CAPTURE_STOP = 0x2;
        constexpr   int DIG_CONTROL_CAPTURE_STOP_OFFSET = 1;
        constexpr   int DIG_CONTROL_CAPTURE_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CONTROL_CAPTURE_START = 0x1;
        constexpr   int DIG_CONTROL_CAPTURE_START_OFFSET = 0;
        constexpr   int DIG_CONTROL_CAPTURE_START_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DSP
        constexpr  XDB::REG_ADDR_TYPE DIG_DSP = 0x274;
        XDB__REG_STRING_TYPE  DIG_DSP_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_DDC_DBG_WE = 0x80000;
        constexpr   int DIG_DSP_DDC_DBG_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_DDC_DBG = 0x40000;
        constexpr   int DIG_DSP_DDC_DBG_OFFSET = 18;
        constexpr   int DIG_DSP_DDC_DBG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_DDC_TEST_EN_WE = 0x20000;
        constexpr   int DIG_DSP_DDC_TEST_EN_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_DDC_TEST_EN = 0x10000;
        constexpr   int DIG_DSP_DDC_TEST_EN_OFFSET = 16;
        constexpr   int DIG_DSP_DDC_TEST_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_ADC_MAX_CODE_DETECTED = 0x8000;
        constexpr   int DIG_DSP_ADC_MAX_CODE_DETECTED_OFFSET = 15;
        constexpr   int DIG_DSP_ADC_MAX_CODE_DETECTED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_GAIN_2X_OVF_UNF = 0x4000;
        constexpr   int DIG_DSP_GAIN_2X_OVF_UNF_OFFSET = 14;
        constexpr   int DIG_DSP_GAIN_2X_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_GAIN_2X_WE = 0x2000;
        constexpr   int DIG_DSP_GAIN_2X_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_GAIN_2X = 0x1000;
        constexpr   int DIG_DSP_GAIN_2X_OFFSET = 12;
        constexpr   int DIG_DSP_GAIN_2X_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_FPGA_PWR_DECIM_WE = 0x800;
        constexpr   int DIG_DSP_FPGA_PWR_DECIM_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_FPGA_PWR_DECIM = 0x780;
        constexpr   int DIG_DSP_FPGA_PWR_DECIM_OFFSET = 7;
        constexpr   int DIG_DSP_FPGA_PWR_DECIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_REAL_OR_CMPLX_WE = 0x40;
        constexpr   int DIG_DSP_REAL_OR_CMPLX_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_REAL_OR_CMPLX = 0x20;
        constexpr   int DIG_DSP_REAL_OR_CMPLX_OFFSET = 5;
        constexpr   int DIG_DSP_REAL_OR_CMPLX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_FPGA_DSP_DECIM_WE = 0x10;
        constexpr   int DIG_DSP_FPGA_DSP_DECIM_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DIG_DSP_FPGA_DSP_DECIM = 0xf;
        constexpr   int DIG_DSP_FPGA_DSP_DECIM_OFFSET = 0;
        constexpr   int DIG_DSP_FPGA_DSP_DECIM_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_CLK_FREQ
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_CLK_FREQ = 0x208;
        XDB__REG_STRING_TYPE  DIG_JESD_CLK_FREQ_EXCLUDE = "BUSY";
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_CNT_OVF = 0x2000000;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_OVF_OFFSET = 25;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_BUSY = 0x1000000;
        constexpr   int DIG_JESD_CLK_FREQ_BUSY_OFFSET = 24;
        constexpr   int DIG_JESD_CLK_FREQ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_CLK_DET = 0x800000;
        constexpr   int DIG_JESD_CLK_FREQ_CLK_DET_OFFSET = 23;
        constexpr   int DIG_JESD_CLK_FREQ_CLK_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_CNT_RB = 0x7ffc00;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_RB_OFFSET = 10;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_WINDOW_WE = 0x200;
        constexpr   int DIG_JESD_CLK_FREQ_WINDOW_WE_OFFSET = 9;
        constexpr   int DIG_JESD_CLK_FREQ_WINDOW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_WINDOW = 0x1fe;
        constexpr   int DIG_JESD_CLK_FREQ_WINDOW_OFFSET = 1;
        constexpr   int DIG_JESD_CLK_FREQ_WINDOW_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CLK_FREQ_CNT_EN = 0x1;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_EN_OFFSET = 0;
        constexpr   int DIG_JESD_CLK_FREQ_CNT_EN_RESET = 0x0;
        // Definitions for DIG_rev0::DBG_DIG_DCV
        constexpr  XDB::REG_ADDR_TYPE DBG_DIG_DCV = 0x20c;
        XDB__REG_STRING_TYPE  DBG_DIG_DCV_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_DIG_DCV_VAL = 0xffffffff;
        constexpr   int DBG_DIG_DCV_VAL_OFFSET = 0;
        constexpr   int DBG_DIG_DCV_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_MEM_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_MEM_CSR = 0x210;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RW_Q_UNF = 0x400;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_UNF_OFFSET = 10;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RW_Q_OVF = 0x200;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_OVF_OFFSET = 9;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RW_Q_EMPTY = 0x100;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_EMPTY_OFFSET = 8;
        constexpr   int DIG_MEM_CSR_CPU_RW_Q_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RDAT_Q_UNF = 0x80;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_UNF_OFFSET = 7;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RDAT_Q_OVF = 0x40;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_OVF_OFFSET = 6;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_RDAT_Q_EMPTY = 0x20;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_EMPTY_OFFSET = 5;
        constexpr   int DIG_MEM_CSR_CPU_RDAT_Q_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_CPU_COLLISION = 0x10;
        constexpr   int DIG_MEM_CSR_CPU_COLLISION_OFFSET = 4;
        constexpr   int DIG_MEM_CSR_CPU_COLLISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_BIST_COLLISION = 0x8;
        constexpr   int DIG_MEM_CSR_BIST_COLLISION_OFFSET = 3;
        constexpr   int DIG_MEM_CSR_BIST_COLLISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_DDR4_RST_WE = 0x4;
        constexpr   int DIG_MEM_CSR_DDR4_RST_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_DDR4_RST = 0x2;
        constexpr   int DIG_MEM_CSR_DDR4_RST_OFFSET = 1;
        constexpr   int DIG_MEM_CSR_DDR4_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEM_CSR_DDR4_INIT_DONE = 0x1;
        constexpr   int DIG_MEM_CSR_DDR4_INIT_DONE_OFFSET = 0;
        constexpr   int DIG_MEM_CSR_DDR4_INIT_DONE_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_MEMDAT
        constexpr  XDB::REG_ADDR_TYPE DIG_MEMDAT = 0x214;
        constexpr   int  DIG_MEMDAT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MEMDAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_MEMDAT_VAL = 0xffffffff;
        constexpr   int DIG_MEMDAT_VAL_OFFSET = 0;
        constexpr   int DIG_MEMDAT_VAL_RESET = 0x0;
        constexpr   double DIG_MEMDAT_VAL_SIGN = 31;
        XDB__REG_STRING_TYPE DIG_MEMDAT_VAL_MODE = "2s-Comp";
        constexpr   double DIG_MEMDAT_VAL_LSB = 30.52e-6;
        // Definitions for DIG_rev0::DIG_MEMDAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_MEMDAT_P = 0x218;
        constexpr   int  DIG_MEMDAT_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_MEMDAT_P_ADR = 0x3fffffff;
        constexpr   int DIG_MEMDAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_MEMDAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DDR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_DDR_BIST_CSR = 0x21c;
        XDB__REG_STRING_TYPE  DIG_DDR_BIST_CSR_EXCLUDE = "START";
        constexpr   int  DIG_DDR_BIST_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_EDAT_PTR_WE = 0x200;
        constexpr   int DIG_DDR_BIST_CSR_EDAT_PTR_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_EDAT_PTR = 0x1e0;
        constexpr   int DIG_DDR_BIST_CSR_EDAT_PTR_OFFSET = 5;
        constexpr   int DIG_DDR_BIST_CSR_EDAT_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_ERR = 0x10;
        constexpr   int DIG_DDR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int DIG_DDR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int DIG_DDR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int DIG_DDR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int DIG_DDR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int DIG_DDR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_CSR_START = 0x1;
        constexpr   int DIG_DDR_BIST_CSR_START_OFFSET = 0;
        constexpr   int DIG_DDR_BIST_CSR_START_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DDR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE DIG_DDR_BIST_DPTH = 0x220;
        constexpr   int  DIG_DDR_BIST_DPTH_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_DPTH_DEPTH = 0x7fffffff;
        constexpr   int DIG_DDR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int DIG_DDR_BIST_DPTH_DEPTH_RESET = 0x7ffffff0;
        // Definitions for DIG_rev0::DIG_DDR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE DIG_DDR_BIST_EADR = 0x224;
        constexpr   int  DIG_DDR_BIST_EADR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_EADR_ADDR = 0x7fffffff;
        constexpr   int DIG_DDR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int DIG_DDR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DDR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE DIG_DDR_BIST_EDAT = 0x228;
        constexpr   int  DIG_DDR_BIST_EDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_DDR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int DIG_DDR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int DIG_DDR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_INTREG
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_INTREG = 0x22c;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_INTREG_VAL = 0xffffffff;
        constexpr   int DIG_JESD_INTREG_VAL_OFFSET = 0;
        constexpr   int DIG_JESD_INTREG_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_INTREG_P
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_INTREG_P = 0x230;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_INTREG_P_ADR = 0xffff;
        constexpr   int DIG_JESD_INTREG_P_ADR_OFFSET = 0;
        constexpr   int DIG_JESD_INTREG_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SPI_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_SPI_CSR = 0x234;
        constexpr   int  DIG_SPI_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_BUSY = 0x80000000;
        constexpr   int DIG_SPI_CSR_BUSY_OFFSET = 31;
        constexpr   int DIG_SPI_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SM = 0x7000000;
        constexpr   int DIG_SPI_CSR_SM_OFFSET = 24;
        constexpr   int DIG_SPI_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_RD_PTR = 0xc00000;
        constexpr   int DIG_SPI_CSR_RD_PTR_OFFSET = 22;
        constexpr   int DIG_SPI_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_RD_ERR = 0x20000;
        constexpr   int DIG_SPI_CSR_RD_ERR_OFFSET = 17;
        constexpr   int DIG_SPI_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_WR_ERR = 0x10000;
        constexpr   int DIG_SPI_CSR_WR_ERR_OFFSET = 16;
        constexpr   int DIG_SPI_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SFL_WE = 0x8000;
        constexpr   int DIG_SPI_CSR_SFL_WE_OFFSET = 15;
        constexpr   int DIG_SPI_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SFL = 0x4000;
        constexpr   int DIG_SPI_CSR_SFL_OFFSET = 14;
        constexpr   int DIG_SPI_CSR_SFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_MODE_WE = 0x800;
        constexpr   int DIG_SPI_CSR_MODE_WE_OFFSET = 11;
        constexpr   int DIG_SPI_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_MODE = 0x600;
        constexpr   int DIG_SPI_CSR_MODE_OFFSET = 9;
        constexpr   int DIG_SPI_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_GLBL_WE = 0x100;
        constexpr   int DIG_SPI_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int DIG_SPI_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_GLBL_OE = 0x80;
        constexpr   int DIG_SPI_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int DIG_SPI_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_PORT_WE = 0x40;
        constexpr   int DIG_SPI_CSR_PORT_WE_OFFSET = 6;
        constexpr   int DIG_SPI_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_PORT = 0x30;
        constexpr   int DIG_SPI_CSR_PORT_OFFSET = 4;
        constexpr   int DIG_SPI_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_HALF_SPEED = 0x8;
        constexpr   int DIG_SPI_CSR_HALF_SPEED_OFFSET = 3;
        constexpr   int DIG_SPI_CSR_HALF_SPEED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SPEED_WE = 0x4;
        constexpr   int DIG_SPI_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int DIG_SPI_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_CSR_SPEED = 0x3;
        constexpr   int DIG_SPI_CSR_SPEED_OFFSET = 0;
        constexpr   int DIG_SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SPI_WR
        constexpr  XDB::REG_ADDR_TYPE DIG_SPI_WR = 0x238;
        constexpr   int  DIG_SPI_WR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_RD_RST = 0x8000000;
        constexpr   int DIG_SPI_WR_RD_RST_OFFSET = 27;
        constexpr   int DIG_SPI_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_CS = 0x4000000;
        constexpr   int DIG_SPI_WR_CS_OFFSET = 26;
        constexpr   int DIG_SPI_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_SHFT_CNT = 0x3000000;
        constexpr   int DIG_SPI_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int DIG_SPI_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_BYTE2 = 0xff0000;
        constexpr   int DIG_SPI_WR_BYTE2_OFFSET = 16;
        constexpr   int DIG_SPI_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_BYTE1 = 0xff00;
        constexpr   int DIG_SPI_WR_BYTE1_OFFSET = 8;
        constexpr   int DIG_SPI_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_WR_BYTE0 = 0xff;
        constexpr   int DIG_SPI_WR_BYTE0_OFFSET = 0;
        constexpr   int DIG_SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SPI_RD
        constexpr  XDB::REG_ADDR_TYPE DIG_SPI_RD = 0x23c;
        constexpr   int  DIG_SPI_RD_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_RD_DAT = 0xffffffff;
        constexpr   int DIG_SPI_RD_DAT_OFFSET = 0;
        constexpr   int DIG_SPI_RD_DAT_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE DIG_SPI_RD_DMA = 0x240;
        constexpr   int  DIG_SPI_RD_DMA_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int DIG_SPI_RD_DMA_DAT_OFFSET = 0;
        // Definitions for DIG_rev0::DIG_ADC_IMM_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_ADC_IMM_DATA = 0x244;
        XDB__REG_STRING_TYPE  DIG_ADC_IMM_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_ADC_IMM_DATA_VAL = 0xffff;
        constexpr   int DIG_ADC_IMM_DATA_VAL_OFFSET = 0;
        constexpr   int DIG_ADC_IMM_DATA_VAL_RESET = 0x0;
        constexpr   double DIG_ADC_IMM_DATA_VAL_SIGN = 15;
        XDB__REG_STRING_TYPE DIG_ADC_IMM_DATA_VAL_MODE = "2s-comp";
        constexpr   double DIG_ADC_IMM_DATA_VAL_LSB = 30.52e-6;
        // Definitions for DIG_rev0::DIG_CAP_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_CAP_DATA = 0x248;
        XDB__REG_STRING_TYPE  DIG_CAP_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAP_DATA_VAL = 0xffff;
        constexpr   int DIG_CAP_DATA_VAL_OFFSET = 0;
        constexpr   int DIG_CAP_DATA_VAL_RESET = 0x0;
        constexpr   double DIG_CAP_DATA_VAL_SIGN = 15;
        XDB__REG_STRING_TYPE DIG_CAP_DATA_VAL_MODE = "2s-comp";
        constexpr   double DIG_CAP_DATA_VAL_LSB = 30.52e-6;
        // Definitions for DIG_rev0::DIG_CAP_DATA_P
        constexpr  XDB::REG_ADDR_TYPE DIG_CAP_DATA_P = 0x24c;
        XDB__REG_STRING_TYPE  DIG_CAP_DATA_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAP_DATA_P_ADR = 0x3ff;
        constexpr   int DIG_CAP_DATA_P_ADR_OFFSET = 0;
        constexpr   int DIG_CAP_DATA_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PRBS23_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_PRBS23_CSR = 0x250;
        XDB__REG_STRING_TYPE  DIG_PRBS23_CSR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_MODE_WE = 0x20;
        constexpr   int DIG_PRBS23_CSR_MODE_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_MODE = 0x10;
        constexpr   int DIG_PRBS23_CSR_MODE_OFFSET = 4;
        constexpr   int DIG_PRBS23_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_ERR = 0x8;
        constexpr   int DIG_PRBS23_CSR_ERR_OFFSET = 3;
        constexpr   int DIG_PRBS23_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_BUSY = 0x4;
        constexpr   int DIG_PRBS23_CSR_BUSY_OFFSET = 2;
        constexpr   int DIG_PRBS23_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_STOP = 0x2;
        constexpr   int DIG_PRBS23_CSR_STOP_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_CSR_START = 0x1;
        constexpr   int DIG_PRBS23_CSR_START_OFFSET = 0;
        // Definitions for DIG_rev0::DIG_PRBS23_LEN
        constexpr  XDB::REG_ADDR_TYPE DIG_PRBS23_LEN = 0x254;
        XDB__REG_STRING_TYPE  DIG_PRBS23_LEN_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_LEN_VAL = 0xffffffff;
        constexpr   int DIG_PRBS23_LEN_VAL_OFFSET = 0;
        constexpr   int DIG_PRBS23_LEN_VAL_RESET = 0xffffff;
        // Definitions for DIG_rev0::DIG_PRBS23_ERR_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_PRBS23_ERR_CNT = 0x258;
        XDB__REG_STRING_TYPE  DIG_PRBS23_ERR_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PRBS23_ERR_CNT_VAL = 0xffffffff;
        constexpr   int DIG_PRBS23_ERR_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_PRBS23_ERR_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_CSR = 0x25c;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CSR_JESD_REG_RST = 0x4;
        constexpr   int DIG_JESD_CSR_JESD_REG_RST_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CSR_JESD_RST_BUSY = 0x2;
        constexpr   int DIG_JESD_CSR_JESD_RST_BUSY_OFFSET = 1;
        constexpr   int DIG_JESD_CSR_JESD_RST_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_CSR_JESD_RST = 0x1;
        constexpr   int DIG_JESD_CSR_JESD_RST_OFFSET = 0;
        // Definitions for DIG_rev0::DIG_CAPTURE_SZ
        constexpr  XDB::REG_ADDR_TYPE DIG_CAPTURE_SZ = 0x260;
        XDB__REG_STRING_TYPE  DIG_CAPTURE_SZ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAPTURE_SZ_VAL = 0xffffffff;
        constexpr   int DIG_CAPTURE_SZ_VAL_OFFSET = 0;
        constexpr   int DIG_CAPTURE_SZ_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_CAPTURE_ADR
        constexpr  XDB::REG_ADDR_TYPE DIG_CAPTURE_ADR = 0x264;
        XDB__REG_STRING_TYPE  DIG_CAPTURE_ADR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAPTURE_ADR_VAL = 0x3fffffff;
        constexpr   int DIG_CAPTURE_ADR_VAL_OFFSET = 0;
        constexpr   int DIG_CAPTURE_ADR_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_CAPTURE_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_CAPTURE_CNT = 0x268;
        XDB__REG_STRING_TYPE  DIG_CAPTURE_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CAPTURE_CNT_VAL = 0xffffffff;
        constexpr   int DIG_CAPTURE_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_CAPTURE_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_PHY_DAT
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_PHY_DAT = 0x26c;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_PHY_DAT_VAL = 0xffffffff;
        constexpr   int DIG_JESD_PHY_DAT_VAL_OFFSET = 0;
        constexpr   int DIG_JESD_PHY_DAT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_JESD_PHY_DAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_JESD_PHY_DAT_P = 0x270;
        constexpr   XDB::REG_MASK_TYPE DIG_JESD_PHY_DAT_P_ADR = 0xfff;
        constexpr   int DIG_JESD_PHY_DAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_JESD_PHY_DAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_REORDER_DAT
        constexpr  XDB::REG_ADDR_TYPE DIG_REORDER_DAT = 0x278;
        constexpr   XDB::REG_MASK_TYPE DIG_REORDER_DAT_VAL = 0xffffffff;
        constexpr   int DIG_REORDER_DAT_VAL_OFFSET = 0;
        constexpr   int DIG_REORDER_DAT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_REORDER_DAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_REORDER_DAT_P = 0x27c;
        constexpr   XDB::REG_MASK_TYPE DIG_REORDER_DAT_P_ADR = 0x3;
        constexpr   int DIG_REORDER_DAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_REORDER_DAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_SYNC_BUS
        constexpr  XDB::REG_ADDR_TYPE DIG_SYNC_BUS = 0x280;
        XDB__REG_STRING_TYPE  DIG_SYNC_BUS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_STOP_ENABLE_WE = 0x20;
        constexpr   int DIG_SYNC_BUS_STOP_ENABLE_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_STOP_ENABLE = 0x10;
        constexpr   int DIG_SYNC_BUS_STOP_ENABLE_OFFSET = 4;
        constexpr   int DIG_SYNC_BUS_STOP_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_START_ENABLE_WE = 0x8;
        constexpr   int DIG_SYNC_BUS_START_ENABLE_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_START_ENABLE = 0x4;
        constexpr   int DIG_SYNC_BUS_START_ENABLE_OFFSET = 2;
        constexpr   int DIG_SYNC_BUS_START_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_ARM_ENABLE_WE = 0x2;
        constexpr   int DIG_SYNC_BUS_ARM_ENABLE_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DIG_SYNC_BUS_ARM_ENABLE = 0x1;
        constexpr   int DIG_SYNC_BUS_ARM_ENABLE_OFFSET = 0;
        constexpr   int DIG_SYNC_BUS_ARM_ENABLE_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_POS_DEL
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_POS_DEL = 0x284;
        XDB__REG_STRING_TYPE  DIG_TRG_POS_DEL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_POS_DEL_VAL_WE = 0x400000;
        constexpr   int DIG_TRG_POS_DEL_VAL_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_POS_DEL_VAL = 0x3fffff;
        constexpr   int DIG_TRG_POS_DEL_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_POS_DEL_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_NEG_DEL
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_NEG_DEL = 0x288;
        XDB__REG_STRING_TYPE  DIG_TRG_NEG_DEL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_NEG_DEL_VAL_WE = 0x1000;
        constexpr   int DIG_TRG_NEG_DEL_VAL_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_NEG_DEL_VAL = 0xfff;
        constexpr   int DIG_TRG_NEG_DEL_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_NEG_DEL_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_DPATH_DEL
        constexpr  XDB::REG_ADDR_TYPE DIG_DPATH_DEL = 0x28c;
        XDB__REG_STRING_TYPE  DIG_DPATH_DEL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_DPATH_DEL_VAL_WE = 0x10000;
        constexpr   int DIG_DPATH_DEL_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DIG_DPATH_DEL_VAL = 0xffff;
        constexpr   int DIG_DPATH_DEL_VAL_OFFSET = 0;
        constexpr   int DIG_DPATH_DEL_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_PERIOD
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_PERIOD = 0x290;
        XDB__REG_STRING_TYPE  DIG_UTP_PERIOD_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_PERIOD_VAL = 0xffffffff;
        constexpr   int DIG_UTP_PERIOD_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_PERIOD_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_NUM_AVG_REQ
        constexpr  XDB::REG_ADDR_TYPE DIG_NUM_AVG_REQ = 0x294;
        XDB__REG_STRING_TYPE  DIG_NUM_AVG_REQ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_AVG_REQ_VAL_WE = 0x10000;
        constexpr   int DIG_NUM_AVG_REQ_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_AVG_REQ_VAL = 0xffff;
        constexpr   int DIG_NUM_AVG_REQ_VAL_OFFSET = 0;
        constexpr   int DIG_NUM_AVG_REQ_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_NUM_AVG_ACT
        constexpr  XDB::REG_ADDR_TYPE DIG_NUM_AVG_ACT = 0x298;
        XDB__REG_STRING_TYPE  DIG_NUM_AVG_ACT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_AVG_ACT_VAL = 0xffffffff;
        constexpr   int DIG_NUM_AVG_ACT_VAL_OFFSET = 0;
        constexpr   int DIG_NUM_AVG_ACT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_NUM_LOOPS_REQ
        constexpr  XDB::REG_ADDR_TYPE DIG_NUM_LOOPS_REQ = 0x29c;
        XDB__REG_STRING_TYPE  DIG_NUM_LOOPS_REQ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_LOOPS_REQ_VAL_WE = 0x10000;
        constexpr   int DIG_NUM_LOOPS_REQ_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_LOOPS_REQ_VAL = 0xffff;
        constexpr   int DIG_NUM_LOOPS_REQ_VAL_OFFSET = 0;
        constexpr   int DIG_NUM_LOOPS_REQ_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_NUM_LOOPS_ACT
        constexpr  XDB::REG_ADDR_TYPE DIG_NUM_LOOPS_ACT = 0x2a0;
        XDB__REG_STRING_TYPE  DIG_NUM_LOOPS_ACT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_NUM_LOOPS_ACT_VAL = 0xffffffff;
        constexpr   int DIG_NUM_LOOPS_ACT_VAL_OFFSET = 0;
        constexpr   int DIG_NUM_LOOPS_ACT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_SYNC_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_SYNC_CNT = 0x2a4;
        XDB__REG_STRING_TYPE  DIG_TRG_SYNC_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_SYNC_CNT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_SYNC_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_SYNC_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_CPU_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_CPU_CNT = 0x2a8;
        XDB__REG_STRING_TYPE  DIG_TRG_CPU_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_CPU_CNT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_CPU_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_CPU_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_LOG_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_LOG_CNT = 0x2ac;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_LOG_CNT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_LOG_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_LOG_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_LOG_DAT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_LOG_DAT = 0x2b0;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_LOG_DAT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_LOG_DAT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_LOG_DAT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_LOG_DAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_LOG_DAT_P = 0x2b4;
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_LOG_DAT_P_ADR = 0x7ff;
        constexpr   int DIG_TRG_LOG_DAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_TRG_LOG_DAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TEST_RAMP_GEN
        constexpr  XDB::REG_ADDR_TYPE DIG_TEST_RAMP_GEN = 0x2b8;
        XDB__REG_STRING_TYPE  DIG_TEST_RAMP_GEN_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE = 0x200;
        constexpr   int DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK = 0x1e0;
        constexpr   int DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET = 5;
        constexpr   int DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_RAMP_GEN_INCREMENT_WE = 0x10;
        constexpr   int DIG_TEST_RAMP_GEN_INCREMENT_WE_OFFSET = 4;
        constexpr   int DIG_TEST_RAMP_GEN_INCREMENT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_RAMP_GEN_INCREMENT = 0xf;
        constexpr   int DIG_TEST_RAMP_GEN_INCREMENT_OFFSET = 0;
        constexpr   int DIG_TEST_RAMP_GEN_INCREMENT_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_HOLDOFF
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_HOLDOFF = 0x2bc;
        XDB__REG_STRING_TYPE  DIG_PWR_HOLDOFF_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_HOLDOFF_VAL = 0xffffffff;
        constexpr   int DIG_PWR_HOLDOFF_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_HOLDOFF_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_WINDOW
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_WINDOW = 0x2c0;
        XDB__REG_STRING_TYPE  DIG_PWR_WINDOW_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_WINDOW_VAL = 0xffffffff;
        constexpr   int DIG_PWR_WINDOW_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_WINDOW_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_DAT
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_DAT = 0x2c4;
        XDB__REG_STRING_TYPE  DIG_PWR_DAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_DAT_VAL = 0xffffffff;
        constexpr   int DIG_PWR_DAT_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_DAT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_DAT_P
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_DAT_P = 0x2c8;
        XDB__REG_STRING_TYPE  DIG_PWR_DAT_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_DAT_P_ADR = 0x3;
        constexpr   int DIG_PWR_DAT_P_ADR_OFFSET = 0;
        constexpr   int DIG_PWR_DAT_P_ADR_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_TRG_CTL
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_TRG_CTL = 0x2cc;
        XDB__REG_STRING_TYPE  DIG_PWR_TRG_CTL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_PWR_TRG_STATE = 0x30000000;
        constexpr   int DIG_PWR_TRG_CTL_PWR_TRG_STATE_OFFSET = 28;
        constexpr   int DIG_PWR_TRG_CTL_PWR_TRG_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_RISE_OR_FALL_WE = 0x8000000;
        constexpr   int DIG_PWR_TRG_CTL_RISE_OR_FALL_WE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_RISE_OR_FALL = 0x4000000;
        constexpr   int DIG_PWR_TRG_CTL_RISE_OR_FALL_OFFSET = 26;
        constexpr   int DIG_PWR_TRG_CTL_RISE_OR_FALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_WINDOW2_WE = 0x2000000;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW2_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_WINDOW2 = 0x1ffe000;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW2_OFFSET = 13;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_WINDOW1_WE = 0x1000;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW1_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_CTL_WINDOW1 = 0xfff;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW1_OFFSET = 0;
        constexpr   int DIG_PWR_TRG_CTL_WINDOW1_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_TRG_LVL1
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_TRG_LVL1 = 0x2d0;
        XDB__REG_STRING_TYPE  DIG_PWR_TRG_LVL1_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_LVL1_VAL = 0xffffffff;
        constexpr   int DIG_PWR_TRG_LVL1_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_TRG_LVL1_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_PWR_TRG_LVL2
        constexpr  XDB::REG_ADDR_TYPE DIG_PWR_TRG_LVL2 = 0x2d4;
        XDB__REG_STRING_TYPE  DIG_PWR_TRG_LVL2_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_PWR_TRG_LVL2_VAL = 0xffffffff;
        constexpr   int DIG_PWR_TRG_LVL2_VAL_OFFSET = 0;
        constexpr   int DIG_PWR_TRG_LVL2_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TRG_PWR_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_TRG_PWR_CNT = 0x2d8;
        XDB__REG_STRING_TYPE  DIG_TRG_PWR_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TRG_PWR_CNT_VAL = 0xffffffff;
        constexpr   int DIG_TRG_PWR_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_TRG_PWR_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_CSR = 0x2dc;
        XDB__REG_STRING_TYPE  DIG_UTP_CSR_EXCLUDE = "UTP_READ_START";
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_WHILE_IDLE = 0x800;
        constexpr   int DIG_UTP_CSR_UTP_READ_WHILE_IDLE_OFFSET = 11;
        constexpr   int DIG_UTP_CSR_UTP_READ_WHILE_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_RDY = 0x400;
        constexpr   int DIG_UTP_CSR_UTP_READ_RDY_OFFSET = 10;
        constexpr   int DIG_UTP_CSR_UTP_READ_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_BUSY = 0x200;
        constexpr   int DIG_UTP_CSR_UTP_READ_BUSY_OFFSET = 9;
        constexpr   int DIG_UTP_CSR_UTP_READ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_STOP = 0x20;
        constexpr   int DIG_UTP_CSR_UTP_READ_STOP_OFFSET = 5;
        constexpr   int DIG_UTP_CSR_UTP_READ_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_START = 0x10;
        constexpr   int DIG_UTP_CSR_UTP_READ_START_OFFSET = 4;
        constexpr   int DIG_UTP_CSR_UTP_READ_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_PORT_WE = 0x8;
        constexpr   int DIG_UTP_CSR_UTP_READ_PORT_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_PORT = 0x4;
        constexpr   int DIG_UTP_CSR_UTP_READ_PORT_OFFSET = 2;
        constexpr   int DIG_UTP_CSR_UTP_READ_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_CH_WE = 0x2;
        constexpr   int DIG_UTP_CSR_UTP_READ_CH_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_CSR_UTP_READ_CH = 0x1;
        constexpr   int DIG_UTP_CSR_UTP_READ_CH_OFFSET = 0;
        constexpr   int DIG_UTP_CSR_UTP_READ_CH_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_START_ADR
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_START_ADR = 0x2e0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_START_ADR_VAL_WE = 0x40000000;
        constexpr   int DIG_UTP_START_ADR_VAL_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_START_ADR_VAL = 0x3fffffff;
        constexpr   int DIG_UTP_START_ADR_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_START_ADR_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_DATA = 0x2e4;
        constexpr   int  DIG_UTP_DATA_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DATA_VAL = 0xffffffff;
        constexpr   int DIG_UTP_DATA_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_DATA_VAL_RESET = 0x0;
        constexpr   double DIG_UTP_DATA_VAL_SIGN = 31;
        XDB__REG_STRING_TYPE DIG_UTP_DATA_VAL_MODE = "2s-comp";
        constexpr   double DIG_UTP_DATA_VAL_LSB = 30.52e-6;
        // Definitions for DIG_rev0::DIG_UTP_DBG
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_DBG = 0x2e8;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_STATE = 0x70000000;
        constexpr   int DIG_UTP_DBG_RDREQ_STATE_OFFSET = 28;
        constexpr   int DIG_UTP_DBG_RDREQ_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_STATE = 0x7000000;
        constexpr   int DIG_UTP_DBG_PPWR_STATE_OFFSET = 24;
        constexpr   int DIG_UTP_DBG_PPWR_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPRD_STATE = 0x700000;
        constexpr   int DIG_UTP_DBG_PPRD_STATE_OFFSET = 20;
        constexpr   int DIG_UTP_DBG_PPRD_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_SEGWR_FIFO_OVF = 0x80000;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_OVF_OFFSET = 19;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_SEGWR_FIFO_UNF = 0x40000;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_UNF_OFFSET = 18;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_SEGWR_FIFO_FULL = 0x20000;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_FULL_OFFSET = 17;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_SEGWR_FIFO_EMP = 0x10000;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_EMP_OFFSET = 16;
        constexpr   int DIG_UTP_DBG_SEGWR_FIFO_EMP_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_1_OVF = 0x8000;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_OVF_OFFSET = 15;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_1_UNF = 0x4000;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_UNF_OFFSET = 14;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_1_FULL = 0x2000;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_FULL_OFFSET = 13;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_1_EMP = 0x1000;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_EMP_OFFSET = 12;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_1_EMP_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_2_OVF = 0x800;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_OVF_OFFSET = 11;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_2_UNF = 0x400;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_UNF_OFFSET = 10;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_2_FULL = 0x200;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_FULL_OFFSET = 9;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_PPWR_FIFO_2_EMP = 0x100;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_EMP_OFFSET = 8;
        constexpr   int DIG_UTP_DBG_PPWR_FIFO_2_EMP_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDRET_FIFO_OVF = 0x80;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_OVF_OFFSET = 7;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDRET_FIFO_UNF = 0x40;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_UNF_OFFSET = 6;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDRET_FIFO_FULL = 0x20;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_FULL_OFFSET = 5;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDRET_FIFO_EMP = 0x10;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_EMP_OFFSET = 4;
        constexpr   int DIG_UTP_DBG_RDRET_FIFO_EMP_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_FIFO_OVF = 0x8;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_OVF_OFFSET = 3;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_FIFO_UNF = 0x4;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_UNF_OFFSET = 2;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_FIFO_FULL = 0x2;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_FULL_OFFSET = 1;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG_RDREQ_FIFO_EMP = 0x1;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_EMP_OFFSET = 0;
        constexpr   int DIG_UTP_DBG_RDREQ_FIFO_EMP_RESET = 0x1;
        // Definitions for DIG_rev0::DIG_UTP_DBG2
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_DBG2 = 0x2f8;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_CAP_START_SAMP_CH3_4 = 0x380;
        constexpr   int DIG_UTP_DBG2_CAP_START_SAMP_CH3_4_OFFSET = 7;
        constexpr   int DIG_UTP_DBG2_CAP_START_SAMP_CH3_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_CAP_START_SAMP_CH1_2 = 0x70;
        constexpr   int DIG_UTP_DBG2_CAP_START_SAMP_CH1_2_OFFSET = 4;
        constexpr   int DIG_UTP_DBG2_CAP_START_SAMP_CH1_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_DFA_FIFO_OVF = 0x8;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_OVF_OFFSET = 3;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_DFA_FIFO_UNF = 0x4;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_UNF_OFFSET = 2;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_DFA_FIFO_FULL = 0x2;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_FULL_OFFSET = 1;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_DBG2_DFA_FIFO_EMP = 0x1;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_EMP_OFFSET = 0;
        constexpr   int DIG_UTP_DBG2_DFA_FIFO_EMP_RESET = 0x1;
        // Definitions for DIG_rev0::DIG_UTP_MULT_FAC0
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_MULT_FAC0 = 0x2ec;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_MULT_FAC0_VAL = 0xffffffff;
        constexpr   int DIG_UTP_MULT_FAC0_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_MULT_FAC0_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_MULT_FAC1
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_MULT_FAC1 = 0x2f0;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_MULT_FAC1_VAL = 0xffffffff;
        constexpr   int DIG_UTP_MULT_FAC1_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_MULT_FAC1_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_RDREQ_CNT
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_RDREQ_CNT = 0x2f4;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_RDREQ_CNT_VAL = 0xffffffff;
        constexpr   int DIG_UTP_RDREQ_CNT_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_RDREQ_CNT_VAL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TEST_DDS_CTL
        constexpr  XDB::REG_ADDR_TYPE DIG_TEST_DDS_CTL = 0x2fc;
        XDB__REG_STRING_TYPE  DIG_TEST_DDS_CTL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_DDS_CTL_PHASE_INC_WE = 0x40000000;
        constexpr   int DIG_TEST_DDS_CTL_PHASE_INC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_DDS_CTL_PHASE_INC = 0x3fffffff;
        constexpr   int DIG_TEST_DDS_CTL_PHASE_INC_OFFSET = 0;
        constexpr   int DIG_TEST_DDS_CTL_PHASE_INC_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TEST_AUX
        constexpr  XDB::REG_ADDR_TYPE DIG_TEST_AUX = 0x300;
        XDB__REG_STRING_TYPE  DIG_TEST_AUX_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_UTP_FIRST_SAMP2 = 0x3c000;
        constexpr   int DIG_TEST_AUX_UTP_FIRST_SAMP2_OFFSET = 14;
        constexpr   int DIG_TEST_AUX_UTP_FIRST_SAMP2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_UTP_FIRST_SAMP1 = 0x3c00;
        constexpr   int DIG_TEST_AUX_UTP_FIRST_SAMP1_OFFSET = 10;
        constexpr   int DIG_TEST_AUX_UTP_FIRST_SAMP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_BLOCK2_BYPASS_WE = 0x200;
        constexpr   int DIG_TEST_AUX_BLOCK2_BYPASS_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_BLOCK2_BYPASS = 0x100;
        constexpr   int DIG_TEST_AUX_BLOCK2_BYPASS_OFFSET = 8;
        constexpr   int DIG_TEST_AUX_BLOCK2_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_TEST_DDS_MODE_WE = 0x80;
        constexpr   int DIG_TEST_AUX_TEST_DDS_MODE_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_TEST_DDS_MODE = 0x40;
        constexpr   int DIG_TEST_AUX_TEST_DDS_MODE_OFFSET = 6;
        constexpr   int DIG_TEST_AUX_TEST_DDS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_PWR_MEASURE_TEST_WE = 0x20;
        constexpr   int DIG_TEST_AUX_PWR_MEASURE_TEST_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_PWR_MEASURE_TEST = 0x10;
        constexpr   int DIG_TEST_AUX_PWR_MEASURE_TEST_OFFSET = 4;
        constexpr   int DIG_TEST_AUX_PWR_MEASURE_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_PATGEN_RATE_EXT_WE = 0x8;
        constexpr   int DIG_TEST_AUX_PATGEN_RATE_EXT_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DIG_TEST_AUX_PATGEN_RATE_EXT = 0x7;
        constexpr   int DIG_TEST_AUX_PATGEN_RATE_EXT_OFFSET = 0;
        constexpr   int DIG_TEST_AUX_PATGEN_RATE_EXT_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_XSEG_CTL
        constexpr  XDB::REG_ADDR_TYPE DIG_XSEG_CTL = 0x304;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_DDC_EN_WE = 0x40000;
        constexpr   int DIG_XSEG_CTL_DDC_EN_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_DDC_EN = 0x20000;
        constexpr   int DIG_XSEG_CTL_DDC_EN_OFFSET = 17;
        constexpr   int DIG_XSEG_CTL_DDC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SYSREF_RST_EN_WE = 0x10000;
        constexpr   int DIG_XSEG_CTL_SYSREF_RST_EN_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SYSREF_RST_EN = 0x8000;
        constexpr   int DIG_XSEG_CTL_SYSREF_RST_EN_OFFSET = 15;
        constexpr   int DIG_XSEG_CTL_SYSREF_RST_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_1_VAL = 0x4000;
        constexpr   int DIG_XSEG_CTL_SL2SL_1_VAL_OFFSET = 14;
        constexpr   int DIG_XSEG_CTL_SL2SL_1_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_0_VAL = 0x2000;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_VAL_OFFSET = 13;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_1_DRV_WE = 0x1000;
        constexpr   int DIG_XSEG_CTL_SL2SL_1_DRV_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_1_DRV = 0xc00;
        constexpr   int DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_0_DRV_WE = 0x200;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_DRV_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_SL2SL_0_DRV = 0x180;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET = 7;
        constexpr   int DIG_XSEG_CTL_SL2SL_0_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_UTP_SYNC = 0x40;
        constexpr   int DIG_XSEG_CTL_UTP_SYNC_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_START_MASTER_SRC_WE = 0x20;
        constexpr   int DIG_XSEG_CTL_START_MASTER_SRC_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_START_MASTER_SRC = 0x1c;
        constexpr   int DIG_XSEG_CTL_START_MASTER_SRC_OFFSET = 2;
        constexpr   int DIG_XSEG_CTL_START_MASTER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_START_MASTER_WE = 0x2;
        constexpr   int DIG_XSEG_CTL_START_MASTER_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DIG_XSEG_CTL_START_MASTER = 0x1;
        constexpr   int DIG_XSEG_CTL_START_MASTER_OFFSET = 0;
        constexpr   int DIG_XSEG_CTL_START_MASTER_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TUNE_L
        constexpr  XDB::REG_ADDR_TYPE DIG_TUNE_L = 0x308;
        XDB__REG_STRING_TYPE  DIG_TUNE_L_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TUNE_L_DATL = 0xffffffff;
        constexpr   int DIG_TUNE_L_DATL_OFFSET = 0;
        constexpr   int DIG_TUNE_L_DATL_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_TUNE_H
        constexpr  XDB::REG_ADDR_TYPE DIG_TUNE_H = 0x30c;
        XDB__REG_STRING_TYPE  DIG_TUNE_H_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_TUNE_H_DATH = 0xffff;
        constexpr   int DIG_TUNE_H_DATH_OFFSET = 0;
        constexpr   int DIG_TUNE_H_DATH_RESET = 0x0;
        // Definitions for DIG_rev0::DIG_UTP_SAMPLES
        constexpr  XDB::REG_ADDR_TYPE DIG_UTP_SAMPLES = 0x310;
        constexpr   XDB::REG_MASK_TYPE DIG_UTP_SAMPLES_VAL = 0xffffffff;
        constexpr   int DIG_UTP_SAMPLES_VAL_OFFSET = 0;
        constexpr   int DIG_UTP_SAMPLES_VAL_RESET = 0x0;
        // End Module DIG
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("SAIL");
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
            // Module LBILA
            myRegs.add(new XDB::RegisterInfo("ILA_CSR", ILA_CSR, 0, 0x3fff3),
                       new XDB::RWBitControl(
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
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_MSK", ILA_TRG_MSK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_VAL", ILA_TRG_VAL, 0, 0xffffffff));
            // Module GLOBAL
            myRegs.add(new XDB::RegisterInfo("FLASH_SPI_CSR", FLASH_SPI_CSR, 0, 0x301f0),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FLASH_SPI_CSR_RD_ERR), static_cast<unsigned int>(FLASH_SPI_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(FLASH_SPI_CSR_WR_ERR), static_cast<unsigned int>(FLASH_SPI_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(FLASH_SPI_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(FLASH_SPI_CSR_PORT_WE), static_cast<unsigned int>(0x10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FLASH_SPI_RD", FLASH_SPI_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FLASH_SPI_RD_DMA", FLASH_SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("FLASH_SPI_WR", FLASH_SPI_WR, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("SAIL_CONTROL", SAIL_CONTROL, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_TRG_SYNC_NEW_EN_WE), static_cast<unsigned int>(SAIL_CONTROL_TRG_SYNC_NEW_EN),
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_CH1_START_TRG_WE), static_cast<unsigned int>(SAIL_CONTROL_CH1_START_TRG),
                           "W", static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_RST), static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_RST),
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_NO_WRAP_WE), static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_NO_WRAP),
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_EN_WE), static_cast<unsigned int>(SAIL_CONTROL_TRG_LOG_EN),
                           "WE", static_cast<unsigned int>(SAIL_CONTROL_CH2_START_TRG_WE), static_cast<unsigned int>(SAIL_CONTROL_CH2_START_TRG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_DCV_CTL", SAIL_DCV_CTL, "0,2..3", 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_DCV_CTL_TEST_MODE_WE), static_cast<unsigned int>(SAIL_DCV_CTL_TEST_MODE),
                           "WE", static_cast<unsigned int>(SAIL_DCV_CTL_DCV_ADC_INPUT_WE), static_cast<unsigned int>(SAIL_DCV_CTL_DCV_ADC_INPUT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_PATGEN", SAIL_PATGEN, "0,2..3", 0xffff),
                       new XDB::MemHydrant(8192,SAIL_PATGEN_P,SAIL_PATGEN_P_ADR));
            myRegs.add(new XDB::RegisterInfo("SAIL_PATGEN_P", SAIL_PATGEN_P, "0,2..3", 0x1fff));
            myRegs.add(new XDB::RegisterInfo("SAIL_PATGEN_SZ", SAIL_PATGEN_SZ, "0,2..3", 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_PATGEN_SZ_VAL_WE), static_cast<unsigned int>(SAIL_PATGEN_SZ_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_STATUS", SAIL_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SAIL_SWITCH_CTL", SAIL_SWITCH_CTL, "0-3", 0x7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SAIL_SWITCH_CTL_ERROR), static_cast<unsigned int>(SAIL_SWITCH_CTL_ERROR),
                           "WE", static_cast<unsigned int>(SAIL_SWITCH_CTL_CONNECT_WE), static_cast<unsigned int>(SAIL_SWITCH_CTL_CONNECT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_SWITCH_DEL", SAIL_SWITCH_DEL, "0,2..3", 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_SWITCH_DEL_VAL_WE), static_cast<unsigned int>(SAIL_SWITCH_DEL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAIL_TEST_TEMP", SAIL_TEST_TEMP, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SAIL_TRG_TEST", SAIL_TRG_TEST, 0, 0x1ff80),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE), static_cast<unsigned int>(SAIL_TRG_TEST_TRG_BUS_FRC_EN),
                           "WE", static_cast<unsigned int>(SAIL_TRG_TEST_TRG_BUS_FRC_WE), static_cast<unsigned int>(SAIL_TRG_TEST_TRG_BUS_FRC), static_cast<const char*>(0)));
            // Module DIG
            myRegs.add(new XDB::RegisterInfo("DBG_DIG_DCV", DBG_DIG_DCV, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_ADC_IMM_DATA", DIG_ADC_IMM_DATA, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_CAPTURE_ADR", DIG_CAPTURE_ADR, "0,2..3", 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_CAPTURE_CNT", DIG_CAPTURE_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_CAPTURE_SZ", DIG_CAPTURE_SZ, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_CAP_DATA", DIG_CAP_DATA, "0,2..3", 0xffff),
                       new XDB::MemHydrant(1024,DIG_CAP_DATA_P,DIG_CAP_DATA_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_CAP_DATA_P", DIG_CAP_DATA_P, "0,2..3", 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIG_CONTROL", DIG_CONTROL, "0,2..3", 0xffffff7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_CONTROL_DDC_EN_WE), static_cast<unsigned int>(DIG_CONTROL_DDC_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_XSEG_START_EN_WE), static_cast<unsigned int>(DIG_CONTROL_XSEG_START_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_TEST_DDS_EN_WE), static_cast<unsigned int>(DIG_CONTROL_TEST_DDS_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_PWR_DEL_COMP_EN_WE), static_cast<unsigned int>(DIG_CONTROL_PWR_DEL_COMP_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_PATGEN_SYNC_WE), static_cast<unsigned int>(DIG_CONTROL_PATGEN_SYNC),
                           "W", static_cast<unsigned int>(DIG_CONTROL_DSP_RST), static_cast<unsigned int>(DIG_CONTROL_DSP_RST),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_PATGEN_RATE_WE), static_cast<unsigned int>(DIG_CONTROL_PATGEN_RATE),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_PATGEN_EN_WE), static_cast<unsigned int>(DIG_CONTROL_PATGEN_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_TEST_RAMP_EN_WE), static_cast<unsigned int>(DIG_CONTROL_TEST_RAMP_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_ARM_DELAY_EN_WE), static_cast<unsigned int>(DIG_CONTROL_ARM_DELAY_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_UTP_EN_WE), static_cast<unsigned int>(DIG_CONTROL_UTP_EN),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_START_MODE_WE), static_cast<unsigned int>(DIG_CONTROL_START_MODE),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_CAPTURE_ARM_WE), static_cast<unsigned int>(DIG_CONTROL_CAPTURE_ARM),
                           "WE", static_cast<unsigned int>(DIG_CONTROL_ADC_DATA_INVERT_WE), static_cast<unsigned int>(DIG_CONTROL_ADC_DATA_INVERT),
                           "W", static_cast<unsigned int>(DIG_CONTROL_ADC_OVERRANGE_CLR), static_cast<unsigned int>(DIG_CONTROL_ADC_OVERRANGE_CLR),
                           "W", static_cast<unsigned int>(DIG_CONTROL_CAPTURE_STOP), static_cast<unsigned int>(DIG_CONTROL_CAPTURE_STOP),
                           "W", static_cast<unsigned int>(DIG_CONTROL_CAPTURE_START), static_cast<unsigned int>(DIG_CONTROL_CAPTURE_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_DDR_BIST_CSR", DIG_DDR_BIST_CSR, 0, 0x3ef),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_DDR_BIST_CSR_EDAT_PTR_WE), static_cast<unsigned int>(DIG_DDR_BIST_CSR_EDAT_PTR),
                           "WE", static_cast<unsigned int>(DIG_DDR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(DIG_DDR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_DDR_BIST_DPTH", DIG_DDR_BIST_DPTH, 0, 0x7fffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_DDR_BIST_EADR", DIG_DDR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_DDR_BIST_EDAT", DIG_DDR_BIST_EDAT, 0, 0x0),
                       new XDB::MemHydrant(16,DIG_DDR_BIST_CSR,DIG_DDR_BIST_CSR_EDAT_PTR));
            myRegs.add(new XDB::RegisterInfo("DIG_DPATH_DEL", DIG_DPATH_DEL, "0,2..3", 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_DPATH_DEL_VAL_WE), static_cast<unsigned int>(DIG_DPATH_DEL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_DSP", DIG_DSP, "0,2..3", 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_DSP_DDC_DBG_WE), static_cast<unsigned int>(DIG_DSP_DDC_DBG),
                           "WE", static_cast<unsigned int>(DIG_DSP_DDC_TEST_EN_WE), static_cast<unsigned int>(DIG_DSP_DDC_TEST_EN),
                           "RC", static_cast<unsigned int>(DIG_DSP_ADC_MAX_CODE_DETECTED), static_cast<unsigned int>(DIG_DSP_ADC_MAX_CODE_DETECTED),
                           "RC", static_cast<unsigned int>(DIG_DSP_GAIN_2X_OVF_UNF), static_cast<unsigned int>(DIG_DSP_GAIN_2X_OVF_UNF),
                           "WE", static_cast<unsigned int>(DIG_DSP_GAIN_2X_WE), static_cast<unsigned int>(DIG_DSP_GAIN_2X),
                           "WE", static_cast<unsigned int>(DIG_DSP_FPGA_PWR_DECIM_WE), static_cast<unsigned int>(DIG_DSP_FPGA_PWR_DECIM),
                           "WE", static_cast<unsigned int>(DIG_DSP_REAL_OR_CMPLX_WE), static_cast<unsigned int>(DIG_DSP_REAL_OR_CMPLX),
                           "WE", static_cast<unsigned int>(DIG_DSP_FPGA_DSP_DECIM_WE), static_cast<unsigned int>(DIG_DSP_FPGA_DSP_DECIM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_CLK_FREQ", DIG_JESD_CLK_FREQ, 0, 0x28003ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CNT_OVF), static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CNT_OVF),
                           "RC", static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CLK_DET), static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CLK_DET),
                           "WE", static_cast<unsigned int>(DIG_JESD_CLK_FREQ_WINDOW_WE), static_cast<unsigned int>(DIG_JESD_CLK_FREQ_WINDOW),
                           "W", static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CNT_EN), static_cast<unsigned int>(DIG_JESD_CLK_FREQ_CNT_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_CSR", DIG_JESD_CSR, 0, 0x5),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIG_JESD_CSR_JESD_REG_RST), static_cast<unsigned int>(DIG_JESD_CSR_JESD_REG_RST),
                           "W", static_cast<unsigned int>(DIG_JESD_CSR_JESD_RST), static_cast<unsigned int>(DIG_JESD_CSR_JESD_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_INTREG", DIG_JESD_INTREG, 0, 0xffffffff),
                       new XDB::MemHydrant(65536,DIG_JESD_INTREG_P,DIG_JESD_INTREG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_INTREG_P", DIG_JESD_INTREG_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_PHY_DAT", DIG_JESD_PHY_DAT, 0, 0xffffffff),
                       new XDB::MemHydrant(4096,DIG_JESD_PHY_DAT_P,DIG_JESD_PHY_DAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_JESD_PHY_DAT_P", DIG_JESD_PHY_DAT_P, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("DIG_MEMDAT", DIG_MEMDAT, "0,2..3", 0xffffffff),
                       new XDB::MemHydrant(65536,DIG_MEMDAT_P,DIG_MEMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_MEMDAT_P", DIG_MEMDAT_P, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_MEM_CSR", DIG_MEM_CSR, 0, 0x6de),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_RW_Q_UNF), static_cast<unsigned int>(DIG_MEM_CSR_CPU_RW_Q_UNF),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_RW_Q_OVF), static_cast<unsigned int>(DIG_MEM_CSR_CPU_RW_Q_OVF),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_RDAT_Q_UNF), static_cast<unsigned int>(DIG_MEM_CSR_CPU_RDAT_Q_UNF),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_RDAT_Q_OVF), static_cast<unsigned int>(DIG_MEM_CSR_CPU_RDAT_Q_OVF),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_CPU_COLLISION), static_cast<unsigned int>(DIG_MEM_CSR_CPU_COLLISION),
                           "RC", static_cast<unsigned int>(DIG_MEM_CSR_BIST_COLLISION), static_cast<unsigned int>(DIG_MEM_CSR_BIST_COLLISION),
                           "WE", static_cast<unsigned int>(DIG_MEM_CSR_DDR4_RST_WE), static_cast<unsigned int>(DIG_MEM_CSR_DDR4_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_NUM_AVG_ACT", DIG_NUM_AVG_ACT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_NUM_AVG_REQ", DIG_NUM_AVG_REQ, "0,2..3", 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_NUM_AVG_REQ_VAL_WE), static_cast<unsigned int>(DIG_NUM_AVG_REQ_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_NUM_LOOPS_ACT", DIG_NUM_LOOPS_ACT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_NUM_LOOPS_REQ", DIG_NUM_LOOPS_REQ, "0,2..3", 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_NUM_LOOPS_REQ_VAL_WE), static_cast<unsigned int>(DIG_NUM_LOOPS_REQ_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_PRBS23_CSR", DIG_PRBS23_CSR, "0,2..3", 0x3b),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_PRBS23_CSR_MODE_WE), static_cast<unsigned int>(DIG_PRBS23_CSR_MODE),
                           "RC", static_cast<unsigned int>(DIG_PRBS23_CSR_ERR), static_cast<unsigned int>(DIG_PRBS23_CSR_ERR),
                           "W", static_cast<unsigned int>(DIG_PRBS23_CSR_STOP), static_cast<unsigned int>(DIG_PRBS23_CSR_STOP),
                           "W", static_cast<unsigned int>(DIG_PRBS23_CSR_START), static_cast<unsigned int>(DIG_PRBS23_CSR_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_PRBS23_ERR_CNT", DIG_PRBS23_ERR_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_PRBS23_LEN", DIG_PRBS23_LEN, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_DAT", DIG_PWR_DAT, "0,2..3", 0x0),
                       new XDB::MemHydrant(4,DIG_PWR_DAT_P,DIG_PWR_DAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_DAT_P", DIG_PWR_DAT_P, "0,2..3", 0x3));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_HOLDOFF", DIG_PWR_HOLDOFF, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_TRG_CTL", DIG_PWR_TRG_CTL, "0,2..3", 0xfffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_PWR_TRG_CTL_RISE_OR_FALL_WE), static_cast<unsigned int>(DIG_PWR_TRG_CTL_RISE_OR_FALL),
                           "WE", static_cast<unsigned int>(DIG_PWR_TRG_CTL_WINDOW2_WE), static_cast<unsigned int>(DIG_PWR_TRG_CTL_WINDOW2),
                           "WE", static_cast<unsigned int>(DIG_PWR_TRG_CTL_WINDOW1_WE), static_cast<unsigned int>(DIG_PWR_TRG_CTL_WINDOW1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_TRG_LVL1", DIG_PWR_TRG_LVL1, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_TRG_LVL2", DIG_PWR_TRG_LVL2, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_PWR_WINDOW", DIG_PWR_WINDOW, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_REORDER_DAT", DIG_REORDER_DAT, 0, 0xffffffff),
                       new XDB::MemHydrant(4,DIG_REORDER_DAT_P,DIG_REORDER_DAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_REORDER_DAT_P", DIG_REORDER_DAT_P, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("DIG_SPI_CSR", DIG_SPI_CSR, 0, 0x3cfff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_SPI_CSR_RD_ERR), static_cast<unsigned int>(DIG_SPI_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(DIG_SPI_CSR_WR_ERR), static_cast<unsigned int>(DIG_SPI_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_MODE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_PORT_WE), static_cast<unsigned int>(DIG_SPI_CSR_PORT),
                           "WE", static_cast<unsigned int>(DIG_SPI_CSR_SPEED_WE), static_cast<unsigned int>(0xb), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_SPI_RD", DIG_SPI_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_SPI_RD_DMA", DIG_SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_SPI_WR", DIG_SPI_WR, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_STATUS", DIG_STATUS, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_SYNC_BUS", DIG_SYNC_BUS, "0,2..3", 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_SYNC_BUS_STOP_ENABLE_WE), static_cast<unsigned int>(DIG_SYNC_BUS_STOP_ENABLE),
                           "WE", static_cast<unsigned int>(DIG_SYNC_BUS_START_ENABLE_WE), static_cast<unsigned int>(DIG_SYNC_BUS_START_ENABLE),
                           "WE", static_cast<unsigned int>(DIG_SYNC_BUS_ARM_ENABLE_WE), static_cast<unsigned int>(DIG_SYNC_BUS_ARM_ENABLE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TEST_AUX", DIG_TEST_AUX, "0,2..3", 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TEST_AUX_BLOCK2_BYPASS_WE), static_cast<unsigned int>(DIG_TEST_AUX_BLOCK2_BYPASS),
                           "WE", static_cast<unsigned int>(DIG_TEST_AUX_TEST_DDS_MODE_WE), static_cast<unsigned int>(DIG_TEST_AUX_TEST_DDS_MODE),
                           "WE", static_cast<unsigned int>(DIG_TEST_AUX_PWR_MEASURE_TEST_WE), static_cast<unsigned int>(DIG_TEST_AUX_PWR_MEASURE_TEST),
                           "WE", static_cast<unsigned int>(DIG_TEST_AUX_PATGEN_RATE_EXT_WE), static_cast<unsigned int>(DIG_TEST_AUX_PATGEN_RATE_EXT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TEST_DDS_CTL", DIG_TEST_DDS_CTL, "0,2..3", 0x7fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TEST_DDS_CTL_PHASE_INC_WE), static_cast<unsigned int>(DIG_TEST_DDS_CTL_PHASE_INC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TEST_RAMP_GEN", DIG_TEST_RAMP_GEN, "0,2..3", 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE), static_cast<unsigned int>(DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK),
                           "WE", static_cast<unsigned int>(DIG_TEST_RAMP_GEN_INCREMENT_WE), static_cast<unsigned int>(DIG_TEST_RAMP_GEN_INCREMENT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_CPU_CNT", DIG_TRG_CPU_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_LOG_CNT", DIG_TRG_LOG_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_LOG_DAT", DIG_TRG_LOG_DAT, 0, 0x0),
                       new XDB::MemHydrant(2048,DIG_TRG_LOG_DAT_P,DIG_TRG_LOG_DAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_LOG_DAT_P", DIG_TRG_LOG_DAT_P, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_NEG_DEL", DIG_TRG_NEG_DEL, "0,2..3", 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TRG_NEG_DEL_VAL_WE), static_cast<unsigned int>(DIG_TRG_NEG_DEL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_POS_DEL", DIG_TRG_POS_DEL, "0,2..3", 0x7fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_TRG_POS_DEL_VAL_WE), static_cast<unsigned int>(DIG_TRG_POS_DEL_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_PWR_CNT", DIG_TRG_PWR_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_TRG_SYNC_CNT", DIG_TRG_SYNC_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_TUNE_H", DIG_TUNE_H, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIG_TUNE_L", DIG_TUNE_L, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_CSR", DIG_UTP_CSR, 0, 0x83f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_WHILE_IDLE), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_WHILE_IDLE),
                           "W", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_STOP), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_STOP),
                           "W", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_START), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_START),
                           "WE", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_PORT_WE), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_PORT),
                           "WE", static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_CH_WE), static_cast<unsigned int>(DIG_UTP_CSR_UTP_READ_CH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_DATA", DIG_UTP_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_DBG", DIG_UTP_DBG, 0, 0xccccc),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_SEGWR_FIFO_OVF), static_cast<unsigned int>(DIG_UTP_DBG_SEGWR_FIFO_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_SEGWR_FIFO_UNF), static_cast<unsigned int>(DIG_UTP_DBG_SEGWR_FIFO_UNF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_1_OVF), static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_1_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_1_UNF), static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_1_UNF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_2_OVF), static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_2_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_2_UNF), static_cast<unsigned int>(DIG_UTP_DBG_PPWR_FIFO_2_UNF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_RDRET_FIFO_OVF), static_cast<unsigned int>(DIG_UTP_DBG_RDRET_FIFO_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_RDRET_FIFO_UNF), static_cast<unsigned int>(DIG_UTP_DBG_RDRET_FIFO_UNF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_RDREQ_FIFO_OVF), static_cast<unsigned int>(DIG_UTP_DBG_RDREQ_FIFO_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG_RDREQ_FIFO_UNF), static_cast<unsigned int>(DIG_UTP_DBG_RDREQ_FIFO_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_DBG2", DIG_UTP_DBG2, 0, 0xc),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG2_DFA_FIFO_OVF), static_cast<unsigned int>(DIG_UTP_DBG2_DFA_FIFO_OVF),
                           "RC", static_cast<unsigned int>(DIG_UTP_DBG2_DFA_FIFO_UNF), static_cast<unsigned int>(DIG_UTP_DBG2_DFA_FIFO_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_MULT_FAC0", DIG_UTP_MULT_FAC0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_MULT_FAC1", DIG_UTP_MULT_FAC1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_PERIOD", DIG_UTP_PERIOD, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_RDREQ_CNT", DIG_UTP_RDREQ_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_SAMPLES", DIG_UTP_SAMPLES, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DIG_UTP_START_ADR", DIG_UTP_START_ADR, 0, 0x7fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_UTP_START_ADR_VAL_WE), static_cast<unsigned int>(DIG_UTP_START_ADR_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_XSEG_CTL", DIG_XSEG_CTL, 0, 0x79fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_DDC_EN_WE), static_cast<unsigned int>(DIG_XSEG_CTL_DDC_EN),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_SYSREF_RST_EN_WE), static_cast<unsigned int>(DIG_XSEG_CTL_SYSREF_RST_EN),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_SL2SL_1_DRV_WE), static_cast<unsigned int>(DIG_XSEG_CTL_SL2SL_1_DRV),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_SL2SL_0_DRV_WE), static_cast<unsigned int>(DIG_XSEG_CTL_SL2SL_0_DRV),
                           "W", static_cast<unsigned int>(DIG_XSEG_CTL_UTP_SYNC), static_cast<unsigned int>(DIG_XSEG_CTL_UTP_SYNC),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_START_MASTER_SRC_WE), static_cast<unsigned int>(DIG_XSEG_CTL_START_MASTER_SRC),
                           "WE", static_cast<unsigned int>(DIG_XSEG_CTL_START_MASTER_WE), static_cast<unsigned int>(DIG_XSEG_CTL_START_MASTER), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End SAIL

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        SAIL::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG2
    namespace SPIBUS {
      namespace KAYAK { 
     // Begin Module SpiIP
        // Definitions for SpiIP::STATUS_Kayak
        constexpr  XDB::REG_ADDR_TYPE STATUS_Kayak = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_Kayak_CAGEID = 0x60;
        constexpr   int STATUS_Kayak_CAGEID_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE STATUS_Kayak_SLOTID = 0x1f;
        constexpr   int STATUS_Kayak_SLOTID_OFFSET = 0;
        // Definitions for SpiIP::FPGA_REV_Kayak
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV_Kayak = 0x4;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_Kayak_MAJOR = 0xf000;
        constexpr   int FPGA_REV_Kayak_MAJOR_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_Kayak_MINOR = 0xf00;
        constexpr   int FPGA_REV_Kayak_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_Kayak_REV = 0xff;
        constexpr   int FPGA_REV_Kayak_REV_OFFSET = 0;
        // Definitions for SpiIP::SPI_LFSR_Kayak
        constexpr  XDB::REG_ADDR_TYPE SPI_LFSR_Kayak = 0x8;
        constexpr   XDB::REG_MASK_TYPE SPI_LFSR_Kayak_SEED = 0xffff;
        constexpr   int SPI_LFSR_Kayak_SEED_OFFSET = 0;
        constexpr   int SPI_LFSR_Kayak_SEED_RESET = 0x0;
        // Definitions for SpiIP::FPGA_DIAG_Kayak
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG_Kayak = 0xc;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_Kayak_B1 = 0xff00;
        constexpr   int FPGA_DIAG_Kayak_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_Kayak_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_Kayak_N1 = 0xf0;
        constexpr   int FPGA_DIAG_Kayak_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_Kayak_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_Kayak_N0 = 0xf;
        constexpr   int FPGA_DIAG_Kayak_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_Kayak_N0_RESET = 0x0;
        // Definitions for SpiIP::RSRC_MSK_Kayak
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_Kayak = 0x10;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_Kayak_DATA = 0xffff;
        constexpr   int RSRC_MSK_Kayak_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_Kayak_DATA_RESET = 0x0;
        // Definitions for SpiIP::RSRC_MSK_P_Kayak
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P_Kayak = 0x14;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_Kayak_MAXR = 0xe000;
        constexpr   int RSRC_MSK_P_Kayak_MAXR_OFFSET = 13;
        constexpr   int RSRC_MSK_P_Kayak_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_Kayak_UNUSED = 0x1c00;
        constexpr   int RSRC_MSK_P_Kayak_UNUSED_OFFSET = 10;
        constexpr   int RSRC_MSK_P_Kayak_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_Kayak_SPI_LFSR_ERR = 0x200;
        constexpr   int RSRC_MSK_P_Kayak_SPI_LFSR_ERR_OFFSET = 9;
        constexpr   int RSRC_MSK_P_Kayak_SPI_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_Kayak_CLR = 0x100;
        constexpr   int RSRC_MSK_P_Kayak_CLR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_Kayak_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_Kayak_ADR_WE = 0x80;
        constexpr   int RSRC_MSK_P_Kayak_ADR_WE_OFFSET = 7;
        constexpr   int RSRC_MSK_P_Kayak_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_Kayak_ADR = 0x7f;
        constexpr   int RSRC_MSK_P_Kayak_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_Kayak_ADR_RESET = 0x0;
      // End Module SpiIP
      // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::KAYAK_STATUS_Kayak
        constexpr  XDB::REG_ADDR_TYPE KAYAK_STATUS_Kayak = 0x100;
        constexpr   XDB::REG_MASK_TYPE KAYAK_STATUS_Kayak_TRG_SYNC_NEW = 0x8;
        constexpr   int KAYAK_STATUS_Kayak_TRG_SYNC_NEW_OFFSET = 3;
        constexpr   int KAYAK_STATUS_Kayak_TRG_SYNC_NEW_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE KAYAK_STATUS_Kayak_DIG_CLK_BUSY = 0x4;
        constexpr   int KAYAK_STATUS_Kayak_DIG_CLK_BUSY_OFFSET = 2;
        constexpr   int KAYAK_STATUS_Kayak_DIG_CLK_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE KAYAK_STATUS_Kayak_CLK_DDS_BUSY = 0x2;
        constexpr   int KAYAK_STATUS_Kayak_CLK_DDS_BUSY_OFFSET = 1;
        constexpr   int KAYAK_STATUS_Kayak_CLK_DDS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE KAYAK_STATUS_Kayak_CLK_JESD_BUSY = 0x1;
        constexpr   int KAYAK_STATUS_Kayak_CLK_JESD_BUSY_OFFSET = 0;
        constexpr   int KAYAK_STATUS_Kayak_CLK_JESD_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::KAYAK_TEST_TEMP_Kayak
        constexpr  XDB::REG_ADDR_TYPE KAYAK_TEST_TEMP_Kayak = 0x104;
        constexpr   XDB::REG_MASK_TYPE KAYAK_TEST_TEMP_Kayak_DATA = 0xffff;
        constexpr   int KAYAK_TEST_TEMP_Kayak_DATA_OFFSET = 0;
        constexpr   int KAYAK_TEST_TEMP_Kayak_DATA_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DCV_SYNC_MON_Kayak
        constexpr  XDB::REG_ADDR_TYPE DCV_SYNC_MON_Kayak = 0x108;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_CLK_8 = 0x8000;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_8_OFFSET = 15;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_CLK_7 = 0x4000;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_7_OFFSET = 14;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_CLK_6 = 0x2000;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_6_OFFSET = 13;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_CLK_5 = 0x1000;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_5_OFFSET = 12;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_CLK_4 = 0x800;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_4_OFFSET = 11;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_CLK_3 = 0x400;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_3_OFFSET = 10;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_CLK_2 = 0x200;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_2_OFFSET = 9;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_CLK_1 = 0x100;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_1_OFFSET = 8;
        constexpr   int DCV_SYNC_MON_Kayak_IN_CLK_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_EVNT_8 = 0x80;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_8_OFFSET = 7;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_EVNT_7 = 0x40;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_7_OFFSET = 6;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_EVNT_6 = 0x20;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_6_OFFSET = 5;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_EVNT_5 = 0x10;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_5_OFFSET = 4;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_EVNT_4 = 0x8;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_4_OFFSET = 3;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_EVNT_3 = 0x4;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_3_OFFSET = 2;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_EVNT_2 = 0x2;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_2_OFFSET = 1;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_SYNC_MON_Kayak_IN_EVNT_1 = 0x1;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_1_OFFSET = 0;
        constexpr   int DCV_SYNC_MON_Kayak_IN_EVNT_1_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DCV_TRIG_FRC_SEG1_Kayak
        constexpr  XDB::REG_ADDR_TYPE DCV_TRIG_FRC_SEG1_Kayak = 0x10c;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_CH2_STOP_PULSE = 0x8000;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_CH2_STOP_PULSE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_CH1_STOP_PULSE = 0x4000;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_CH1_STOP_PULSE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_CH2_ARM_PULSE = 0x2000;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_CH2_ARM_PULSE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_CH1_ARM_PULSE = 0x1000;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_CH1_ARM_PULSE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_CH2_START_PULSE = 0x800;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_CH2_START_PULSE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_CH1_START_PULSE = 0x400;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_CH1_START_PULSE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_WE = 0x200;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC = 0x100;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_OFFSET = 8;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_WE = 0x80;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL = 0x7f;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_OFFSET = 0;
        constexpr   int DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DCV_TRIG_MON_SEG1_Kayak
        constexpr  XDB::REG_ADDR_TYPE DCV_TRIG_MON_SEG1_Kayak = 0x110;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_WE = 0x100;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_SEG1_OE = 0x80;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_OFFSET = 7;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_SEG1_CLK = 0x40;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_SEG1_CLK_OFFSET = 6;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_SEG1_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_CH2_STOP = 0x20;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH2_STOP_OFFSET = 5;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH2_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_CH1_STOP = 0x10;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH1_STOP_OFFSET = 4;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH1_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_CH2_ARM = 0x8;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH2_ARM_OFFSET = 3;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH2_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_CH1_ARM = 0x4;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH1_ARM_OFFSET = 2;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH1_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_CH2_START = 0x2;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH2_START_OFFSET = 1;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH2_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG1_Kayak_CH1_START = 0x1;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH1_START_OFFSET = 0;
        constexpr   int DCV_TRIG_MON_SEG1_Kayak_CH1_START_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DCV_TRIG_FRC_SEG2_Kayak
        constexpr  XDB::REG_ADDR_TYPE DCV_TRIG_FRC_SEG2_Kayak = 0x114;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_CH2_STOP_PULSE = 0x8000;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_CH2_STOP_PULSE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_CH1_STOP_PULSE = 0x4000;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_CH1_STOP_PULSE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_CH2_ARM_PULSE = 0x2000;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_CH2_ARM_PULSE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_CH1_ARM_PULSE = 0x1000;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_CH1_ARM_PULSE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_CH2_START_PULSE = 0x800;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_CH2_START_PULSE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_CH1_START_PULSE = 0x400;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_CH1_START_PULSE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_WE = 0x200;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC = 0x100;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_OFFSET = 8;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_WE = 0x80;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL = 0x7f;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_OFFSET = 0;
        constexpr   int DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DCV_TRIG_MON_SEG2_Kayak
        constexpr  XDB::REG_ADDR_TYPE DCV_TRIG_MON_SEG2_Kayak = 0x118;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_WE = 0x100;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_SEG2_OE = 0x80;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_OFFSET = 7;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_SEG2_CLK = 0x40;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_SEG2_CLK_OFFSET = 6;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_SEG2_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_CH2_STOP = 0x20;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH2_STOP_OFFSET = 5;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH2_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_CH1_STOP = 0x10;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH1_STOP_OFFSET = 4;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH1_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_CH2_ARM = 0x8;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH2_ARM_OFFSET = 3;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH2_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_CH1_ARM = 0x4;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH1_ARM_OFFSET = 2;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH1_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_CH2_START = 0x2;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH2_START_OFFSET = 1;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH2_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCV_TRIG_MON_SEG2_Kayak_CH1_START = 0x1;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH1_START_OFFSET = 0;
        constexpr   int DCV_TRIG_MON_SEG2_Kayak_CH1_START_RESET = 0x0;
        // Definitions for GLOBAL_rev0::KAYAK_CONTROL_Kayak
        constexpr  XDB::REG_ADDR_TYPE KAYAK_CONTROL_Kayak = 0x11c;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN_WE = 0x2000;
        constexpr   int KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN = 0x1000;
        constexpr   int KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN_OFFSET = 12;
        constexpr   int KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE = 0x800;
        constexpr   int KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_SQR_SIN_CTL = 0x600;
        constexpr   int KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET = 9;
        constexpr   int KAYAK_CONTROL_Kayak_SQR_SIN_CTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_PWR_ADC_SDA_MON = 0x100;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SDA_MON_OFFSET = 8;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SDA_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN_WE = 0x80;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN = 0x40;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN_OFFSET = 6;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_WE = 0x20;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC = 0x10;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_OFFSET = 4;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_PWR_ADC_SCL_WE = 0x8;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SCL_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_PWR_ADC_SCL = 0x4;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SCL_OFFSET = 2;
        constexpr   int KAYAK_CONTROL_Kayak_PWR_ADC_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE = 0x2;
        constexpr   int KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE KAYAK_CONTROL_Kayak_TEST_CLK100_EN = 0x1;
        constexpr   int KAYAK_CONTROL_Kayak_TEST_CLK100_EN_OFFSET = 0;
        constexpr   int KAYAK_CONTROL_Kayak_TEST_CLK100_EN_RESET = 0x0;
      // End Module GLOBAL
      // Begin Module CLK
        // Definitions for CLK_rev0::CLK_DDS_CSR_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DDS_CSR_Kayak = 0x200;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_CSR_Kayak_DDS_RST_WE = 0x20;
        constexpr   int CLK_DDS_CSR_Kayak_DDS_RST_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_CSR_Kayak_DDS_RST = 0x10;
        constexpr   int CLK_DDS_CSR_Kayak_DDS_RST_OFFSET = 4;
        constexpr   int CLK_DDS_CSR_Kayak_DDS_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_CSR_Kayak_BUSY = 0x8;
        constexpr   int CLK_DDS_CSR_Kayak_BUSY_OFFSET = 3;
        constexpr   int CLK_DDS_CSR_Kayak_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_CSR_Kayak_DDS_SEL_WE = 0x4;
        constexpr   int CLK_DDS_CSR_Kayak_DDS_SEL_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_CSR_Kayak_DDS_SEL = 0x3;
        constexpr   int CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET = 0;
        constexpr   int CLK_DDS_CSR_Kayak_DDS_SEL_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DDS_INS_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DDS_INS_Kayak = 0x204;
        constexpr   int  CLK_DDS_INS_Kayak_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_INS_Kayak_RW_WE = 0x200;
        constexpr   int CLK_DDS_INS_Kayak_RW_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_INS_Kayak_RW = 0x100;
        constexpr   int CLK_DDS_INS_Kayak_RW_OFFSET = 8;
        constexpr   int CLK_DDS_INS_Kayak_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_INS_Kayak_INST_WE = 0x80;
        constexpr   int CLK_DDS_INS_Kayak_INST_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_INS_Kayak_INST = 0x7f;
        constexpr   int CLK_DDS_INS_Kayak_INST_OFFSET = 0;
        constexpr   int CLK_DDS_INS_Kayak_INST_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DDS_DATA0_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DDS_DATA0_Kayak = 0x208;
        constexpr   int  CLK_DDS_DATA0_Kayak_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_DATA0_Kayak_DAT = 0xffff;
        constexpr   int CLK_DDS_DATA0_Kayak_DAT_OFFSET = 0;
        constexpr   int CLK_DDS_DATA0_Kayak_DAT_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DDS_DATA1_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DDS_DATA1_Kayak = 0x20c;
        constexpr   int  CLK_DDS_DATA1_Kayak_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_DATA1_Kayak_DAT = 0xffff;
        constexpr   int CLK_DDS_DATA1_Kayak_DAT_OFFSET = 0;
        constexpr   int CLK_DDS_DATA1_Kayak_DAT_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DDS_DATA2_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DDS_DATA2_Kayak = 0x210;
        constexpr   int  CLK_DDS_DATA2_Kayak_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_DATA2_Kayak_DAT = 0xffff;
        constexpr   int CLK_DDS_DATA2_Kayak_DAT_OFFSET = 0;
        constexpr   int CLK_DDS_DATA2_Kayak_DAT_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DDS_DATA3_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DDS_DATA3_Kayak = 0x214;
        constexpr   int  CLK_DDS_DATA3_Kayak_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_DATA3_Kayak_DAT = 0xffff;
        constexpr   int CLK_DDS_DATA3_Kayak_DAT_OFFSET = 0;
        constexpr   int CLK_DDS_DATA3_Kayak_DAT_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_JESD_CSR_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_JESD_CSR_Kayak = 0x218;
        constexpr   int  CLK_JESD_CSR_Kayak_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST_WE = 0x20;
        constexpr   int CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST = 0x10;
        constexpr   int CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST_OFFSET = 4;
        constexpr   int CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_CSR_Kayak_RW_WE = 0x8;
        constexpr   int CLK_JESD_CSR_Kayak_RW_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_CSR_Kayak_RW = 0x4;
        constexpr   int CLK_JESD_CSR_Kayak_RW_OFFSET = 2;
        constexpr   int CLK_JESD_CSR_Kayak_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_CSR_Kayak_JESD_SEL_WE = 0x2;
        constexpr   int CLK_JESD_CSR_Kayak_JESD_SEL_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_CSR_Kayak_JESD_SEL = 0x1;
        constexpr   int CLK_JESD_CSR_Kayak_JESD_SEL_OFFSET = 0;
        constexpr   int CLK_JESD_CSR_Kayak_JESD_SEL_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_JESD_ADR_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_JESD_ADR_Kayak = 0x21c;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_ADR_Kayak_ADR_WE = 0x2000;
        constexpr   int CLK_JESD_ADR_Kayak_ADR_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_ADR_Kayak_ADR = 0x1fff;
        constexpr   int CLK_JESD_ADR_Kayak_ADR_OFFSET = 0;
        constexpr   int CLK_JESD_ADR_Kayak_ADR_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_JESD_WDATA_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_JESD_WDATA_Kayak = 0x220;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_WDATA_Kayak_VAL_WE = 0x100;
        constexpr   int CLK_JESD_WDATA_Kayak_VAL_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_WDATA_Kayak_VAL = 0xff;
        constexpr   int CLK_JESD_WDATA_Kayak_VAL_OFFSET = 0;
        constexpr   int CLK_JESD_WDATA_Kayak_VAL_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_JESD_RDATA_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_JESD_RDATA_Kayak = 0x224;
        constexpr   XDB::REG_MASK_TYPE CLK_JESD_RDATA_Kayak_VAL = 0xff;
        constexpr   int CLK_JESD_RDATA_Kayak_VAL_OFFSET = 0;
        constexpr   int CLK_JESD_RDATA_Kayak_VAL_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DIG_CTRL_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DIG_CTRL_Kayak = 0x228;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_Kayak_DRIVE_EN_WE = 0x1000;
        constexpr   int CLK_DIG_CTRL_Kayak_DRIVE_EN_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_Kayak_DRIVE_EN = 0x800;
        constexpr   int CLK_DIG_CTRL_Kayak_DRIVE_EN_OFFSET = 11;
        constexpr   int CLK_DIG_CTRL_Kayak_DRIVE_EN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_WE = 0x400;
        constexpr   int CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE = 0x200;
        constexpr   int CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_OFFSET = 9;
        constexpr   int CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_Kayak_LOOP_GAIN_WE = 0x100;
        constexpr   int CLK_DIG_CTRL_Kayak_LOOP_GAIN_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_Kayak_LOOP_GAIN = 0xf0;
        constexpr   int CLK_DIG_CTRL_Kayak_LOOP_GAIN_OFFSET = 4;
        constexpr   int CLK_DIG_CTRL_Kayak_LOOP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_Kayak_SPEEDUP_WE = 0x8;
        constexpr   int CLK_DIG_CTRL_Kayak_SPEEDUP_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_Kayak_SPEEDUP = 0x4;
        constexpr   int CLK_DIG_CTRL_Kayak_SPEEDUP_OFFSET = 2;
        constexpr   int CLK_DIG_CTRL_Kayak_SPEEDUP_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DIG_CTRL_RD_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DIG_CTRL_RD_Kayak = 0x22c;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_RD_Kayak_LOOP_GAIN = 0x3c;
        constexpr   int CLK_DIG_CTRL_RD_Kayak_LOOP_GAIN_OFFSET = 2;
        constexpr   int CLK_DIG_CTRL_RD_Kayak_LOOP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_RD_Kayak_SPEEDUP = 0x2;
        constexpr   int CLK_DIG_CTRL_RD_Kayak_SPEEDUP_OFFSET = 1;
        constexpr   int CLK_DIG_CTRL_RD_Kayak_SPEEDUP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_CTRL_RD_Kayak_CAL_MUX = 0x1;
        constexpr   int CLK_DIG_CTRL_RD_Kayak_CAL_MUX_OFFSET = 0;
        constexpr   int CLK_DIG_CTRL_RD_Kayak_CAL_MUX_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DDS_SETTLE_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DDS_SETTLE_Kayak = 0x230;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_SETTLE_Kayak_TIME_WE = 0x400;
        constexpr   int CLK_DDS_SETTLE_Kayak_TIME_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE CLK_DDS_SETTLE_Kayak_TIME = 0x3ff;
        constexpr   int CLK_DDS_SETTLE_Kayak_TIME_OFFSET = 0;
        constexpr   int CLK_DDS_SETTLE_Kayak_TIME_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DIG_FREQ_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DIG_FREQ_Kayak = 0x234;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_FREQ_Kayak_GAIN_ZERO_WE = 0x100;
        constexpr   int CLK_DIG_FREQ_Kayak_GAIN_ZERO_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_FREQ_Kayak_GAIN_ZERO = 0x80;
        constexpr   int CLK_DIG_FREQ_Kayak_GAIN_ZERO_OFFSET = 7;
        constexpr   int CLK_DIG_FREQ_Kayak_GAIN_ZERO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_FREQ_Kayak_VAL_WE = 0x40;
        constexpr   int CLK_DIG_FREQ_Kayak_VAL_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_FREQ_Kayak_VAL = 0x3f;
        constexpr   int CLK_DIG_FREQ_Kayak_VAL_OFFSET = 0;
        constexpr   int CLK_DIG_FREQ_Kayak_VAL_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DIG_GAIN_TABLE_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DIG_GAIN_TABLE_Kayak = 0x238;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_GAIN_TABLE_Kayak_GAIN = 0xf;
        constexpr   int CLK_DIG_GAIN_TABLE_Kayak_GAIN_OFFSET = 0;
        constexpr   int CLK_DIG_GAIN_TABLE_Kayak_GAIN_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_DIG_GAIN_TABLE_P_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_DIG_GAIN_TABLE_P_Kayak = 0x23c;
        constexpr   int  CLK_DIG_GAIN_TABLE_P_Kayak_M_PIPE = 0;
        constexpr   XDB::REG_MASK_TYPE CLK_DIG_GAIN_TABLE_P_Kayak_ADR = 0x3f;
        constexpr   int CLK_DIG_GAIN_TABLE_P_Kayak_ADR_OFFSET = 0;
        constexpr   int CLK_DIG_GAIN_TABLE_P_Kayak_ADR_RESET = 0x0;
        // Definitions for CLK_rev0::CLK_CAL_MUX_Kayak
        constexpr  XDB::REG_ADDR_TYPE CLK_CAL_MUX_Kayak = 0x240;
        constexpr   XDB::REG_MASK_TYPE CLK_CAL_MUX_Kayak_SEL_WE = 0x4;
        constexpr   int CLK_CAL_MUX_Kayak_SEL_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE CLK_CAL_MUX_Kayak_SEL = 0x3;
        constexpr   int CLK_CAL_MUX_Kayak_SEL_OFFSET = 0;
        constexpr   int CLK_CAL_MUX_Kayak_SEL_RESET = 0x0;
      // End Module CLK
      // Begin Module TRIGGER
        // Definitions for TRIGGER_rev0::TRG_INT_RCV_Kayak
        constexpr  XDB::REG_ADDR_TYPE TRG_INT_RCV_Kayak = 0x300;
        constexpr   XDB::REG_MASK_TYPE TRG_INT_RCV_Kayak_SEL = 0xff;
        constexpr   int TRG_INT_RCV_Kayak_SEL_OFFSET = 0;
        constexpr   int TRG_INT_RCV_Kayak_SEL_RESET = 0x0;
        // Definitions for TRIGGER_rev0::TRG_EXT_RCV_Kayak
        constexpr  XDB::REG_ADDR_TYPE TRG_EXT_RCV_Kayak = 0x304;
        constexpr   XDB::REG_MASK_TYPE TRG_EXT_RCV_Kayak_SEL = 0xff;
        constexpr   int TRG_EXT_RCV_Kayak_SEL_OFFSET = 0;
        constexpr   int TRG_EXT_RCV_Kayak_SEL_RESET = 0x0;
        // Definitions for TRIGGER_rev0::TRG_START_SEL_Kayak
        constexpr  XDB::REG_ADDR_TYPE TRG_START_SEL_Kayak = 0x308;
        constexpr   XDB::REG_MASK_TYPE TRG_START_SEL_Kayak_CH4_WE = 0x8000;
        constexpr   int TRG_START_SEL_Kayak_CH4_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRG_START_SEL_Kayak_CH4 = 0x7000;
        constexpr   int TRG_START_SEL_Kayak_CH4_OFFSET = 12;
        constexpr   int TRG_START_SEL_Kayak_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_START_SEL_Kayak_CH3_WE = 0x800;
        constexpr   int TRG_START_SEL_Kayak_CH3_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE TRG_START_SEL_Kayak_CH3 = 0x700;
        constexpr   int TRG_START_SEL_Kayak_CH3_OFFSET = 8;
        constexpr   int TRG_START_SEL_Kayak_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_START_SEL_Kayak_CH2_WE = 0x80;
        constexpr   int TRG_START_SEL_Kayak_CH2_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE TRG_START_SEL_Kayak_CH2 = 0x70;
        constexpr   int TRG_START_SEL_Kayak_CH2_OFFSET = 4;
        constexpr   int TRG_START_SEL_Kayak_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_START_SEL_Kayak_CH1_WE = 0x8;
        constexpr   int TRG_START_SEL_Kayak_CH1_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE TRG_START_SEL_Kayak_CH1 = 0x7;
        constexpr   int TRG_START_SEL_Kayak_CH1_OFFSET = 0;
        constexpr   int TRG_START_SEL_Kayak_CH1_RESET = 0x0;
        // Definitions for TRIGGER_rev0::TRG_ARM_SEL_Kayak
        constexpr  XDB::REG_ADDR_TYPE TRG_ARM_SEL_Kayak = 0x30c;
        constexpr   XDB::REG_MASK_TYPE TRG_ARM_SEL_Kayak_CH4_WE = 0x8000;
        constexpr   int TRG_ARM_SEL_Kayak_CH4_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRG_ARM_SEL_Kayak_CH4 = 0x7000;
        constexpr   int TRG_ARM_SEL_Kayak_CH4_OFFSET = 12;
        constexpr   int TRG_ARM_SEL_Kayak_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_ARM_SEL_Kayak_CH3_WE = 0x800;
        constexpr   int TRG_ARM_SEL_Kayak_CH3_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE TRG_ARM_SEL_Kayak_CH3 = 0x700;
        constexpr   int TRG_ARM_SEL_Kayak_CH3_OFFSET = 8;
        constexpr   int TRG_ARM_SEL_Kayak_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_ARM_SEL_Kayak_CH2_WE = 0x80;
        constexpr   int TRG_ARM_SEL_Kayak_CH2_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE TRG_ARM_SEL_Kayak_CH2 = 0x70;
        constexpr   int TRG_ARM_SEL_Kayak_CH2_OFFSET = 4;
        constexpr   int TRG_ARM_SEL_Kayak_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_ARM_SEL_Kayak_CH1_WE = 0x8;
        constexpr   int TRG_ARM_SEL_Kayak_CH1_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE TRG_ARM_SEL_Kayak_CH1 = 0x7;
        constexpr   int TRG_ARM_SEL_Kayak_CH1_OFFSET = 0;
        constexpr   int TRG_ARM_SEL_Kayak_CH1_RESET = 0x0;
        // Definitions for TRIGGER_rev0::TRG_STOP_SEL_Kayak
        constexpr  XDB::REG_ADDR_TYPE TRG_STOP_SEL_Kayak = 0x310;
        constexpr   XDB::REG_MASK_TYPE TRG_STOP_SEL_Kayak_CH4_WE = 0x8000;
        constexpr   int TRG_STOP_SEL_Kayak_CH4_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRG_STOP_SEL_Kayak_CH4 = 0x7000;
        constexpr   int TRG_STOP_SEL_Kayak_CH4_OFFSET = 12;
        constexpr   int TRG_STOP_SEL_Kayak_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_STOP_SEL_Kayak_CH3_WE = 0x800;
        constexpr   int TRG_STOP_SEL_Kayak_CH3_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE TRG_STOP_SEL_Kayak_CH3 = 0x700;
        constexpr   int TRG_STOP_SEL_Kayak_CH3_OFFSET = 8;
        constexpr   int TRG_STOP_SEL_Kayak_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_STOP_SEL_Kayak_CH2_WE = 0x80;
        constexpr   int TRG_STOP_SEL_Kayak_CH2_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE TRG_STOP_SEL_Kayak_CH2 = 0x70;
        constexpr   int TRG_STOP_SEL_Kayak_CH2_OFFSET = 4;
        constexpr   int TRG_STOP_SEL_Kayak_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRG_STOP_SEL_Kayak_CH1_WE = 0x8;
        constexpr   int TRG_STOP_SEL_Kayak_CH1_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE TRG_STOP_SEL_Kayak_CH1 = 0x7;
        constexpr   int TRG_STOP_SEL_Kayak_CH1_OFFSET = 0;
        constexpr   int TRG_STOP_SEL_Kayak_CH1_RESET = 0x0;
        // End Module TRIGGER
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("KAYAK");
            // Module SpiIP_Kayak
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG_Kayak", FPGA_DIAG_Kayak, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV_Kayak", FPGA_REV_Kayak, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_Kayak", RSRC_MSK_Kayak, 0, 0xffff),
                       new XDB::MemHydrant(64,RSRC_MSK_P_Kayak,RSRC_MSK_P_Kayak_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P_Kayak", RSRC_MSK_P_Kayak, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_Kayak_SPI_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_Kayak_SPI_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_Kayak_CLR), static_cast<unsigned int>(RSRC_MSK_P_Kayak_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_Kayak_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_Kayak_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_LFSR_Kayak", SPI_LFSR_Kayak, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("STATUS_Kayak", STATUS_Kayak, 0, 0x0));
            // Module GLOBAL_Kayak
            myRegs.add(new XDB::RegisterInfo("DCV_SYNC_MON_Kayak", DCV_SYNC_MON_Kayak, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCV_TRIG_FRC_SEG1_Kayak", DCV_TRIG_FRC_SEG1_Kayak, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH2_STOP_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH2_STOP_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH1_STOP_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH1_STOP_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH2_ARM_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH2_ARM_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH1_ARM_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH1_ARM_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH2_START_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH2_START_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH1_START_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_CH1_START_PULSE),
                           "WE", static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_WE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC),
                           "WE", static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_WE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCV_TRIG_FRC_SEG2_Kayak", DCV_TRIG_FRC_SEG2_Kayak, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH2_STOP_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH2_STOP_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH1_STOP_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH1_STOP_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH2_ARM_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH2_ARM_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH1_ARM_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH1_ARM_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH2_START_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH2_START_PULSE),
                           "W", static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH1_START_PULSE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_CH1_START_PULSE),
                           "WE", static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_WE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC),
                           "WE", static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_WE), static_cast<unsigned int>(DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCV_TRIG_MON_SEG1_Kayak", DCV_TRIG_MON_SEG1_Kayak, 0, 0x180),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_WE), static_cast<unsigned int>(DCV_TRIG_MON_SEG1_Kayak_SEG1_OE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCV_TRIG_MON_SEG2_Kayak", DCV_TRIG_MON_SEG2_Kayak, 0, 0x180),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_WE), static_cast<unsigned int>(DCV_TRIG_MON_SEG2_Kayak_SEG2_OE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("KAYAK_CONTROL_Kayak", KAYAK_CONTROL_Kayak, 0, 0x3eff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN_WE), static_cast<unsigned int>(KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN),
                           "WE", static_cast<unsigned int>(KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE), static_cast<unsigned int>(KAYAK_CONTROL_Kayak_SQR_SIN_CTL),
                           "WE", static_cast<unsigned int>(KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN_WE), static_cast<unsigned int>(KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN),
                           "WE", static_cast<unsigned int>(KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_WE), static_cast<unsigned int>(KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC),
                           "WE", static_cast<unsigned int>(KAYAK_CONTROL_Kayak_PWR_ADC_SCL_WE), static_cast<unsigned int>(KAYAK_CONTROL_Kayak_PWR_ADC_SCL),
                           "WE", static_cast<unsigned int>(KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE), static_cast<unsigned int>(KAYAK_CONTROL_Kayak_TEST_CLK100_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("KAYAK_STATUS_Kayak", KAYAK_STATUS_Kayak, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("KAYAK_TEST_TEMP_Kayak", KAYAK_TEST_TEMP_Kayak, 0, 0xffff));
            // Module CLK_Kayak
            myRegs.add(new XDB::RegisterInfo("CLK_CAL_MUX_Kayak", CLK_CAL_MUX_Kayak, 0, 0x7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_CAL_MUX_Kayak_SEL_WE), static_cast<unsigned int>(CLK_CAL_MUX_Kayak_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLK_DDS_CSR_Kayak", CLK_DDS_CSR_Kayak, 0, 0x37),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_DDS_CSR_Kayak_DDS_RST_WE), static_cast<unsigned int>(CLK_DDS_CSR_Kayak_DDS_RST),
                           "WE", static_cast<unsigned int>(CLK_DDS_CSR_Kayak_DDS_SEL_WE), static_cast<unsigned int>(CLK_DDS_CSR_Kayak_DDS_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLK_DDS_DATA0_Kayak", CLK_DDS_DATA0_Kayak, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CLK_DDS_DATA1_Kayak", CLK_DDS_DATA1_Kayak, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CLK_DDS_DATA2_Kayak", CLK_DDS_DATA2_Kayak, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CLK_DDS_DATA3_Kayak", CLK_DDS_DATA3_Kayak, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CLK_DDS_INS_Kayak", CLK_DDS_INS_Kayak, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_DDS_INS_Kayak_RW_WE), static_cast<unsigned int>(CLK_DDS_INS_Kayak_RW),
                           "WE", static_cast<unsigned int>(CLK_DDS_INS_Kayak_INST_WE), static_cast<unsigned int>(CLK_DDS_INS_Kayak_INST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLK_DDS_SETTLE_Kayak", CLK_DDS_SETTLE_Kayak, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_DDS_SETTLE_Kayak_TIME_WE), static_cast<unsigned int>(CLK_DDS_SETTLE_Kayak_TIME), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLK_DIG_CTRL_Kayak", CLK_DIG_CTRL_Kayak, 0, 0x1ffc),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_DIG_CTRL_Kayak_DRIVE_EN_WE), static_cast<unsigned int>(CLK_DIG_CTRL_Kayak_DRIVE_EN),
                           "WE", static_cast<unsigned int>(CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_WE), static_cast<unsigned int>(CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE),
                           "WE", static_cast<unsigned int>(CLK_DIG_CTRL_Kayak_LOOP_GAIN_WE), static_cast<unsigned int>(CLK_DIG_CTRL_Kayak_LOOP_GAIN),
                           "WE", static_cast<unsigned int>(CLK_DIG_CTRL_Kayak_SPEEDUP_WE), static_cast<unsigned int>(CLK_DIG_CTRL_Kayak_SPEEDUP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLK_DIG_CTRL_RD_Kayak", CLK_DIG_CTRL_RD_Kayak, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CLK_DIG_FREQ_Kayak", CLK_DIG_FREQ_Kayak, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_DIG_FREQ_Kayak_GAIN_ZERO_WE), static_cast<unsigned int>(CLK_DIG_FREQ_Kayak_GAIN_ZERO),
                           "WE", static_cast<unsigned int>(CLK_DIG_FREQ_Kayak_VAL_WE), static_cast<unsigned int>(CLK_DIG_FREQ_Kayak_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLK_DIG_GAIN_TABLE_Kayak", CLK_DIG_GAIN_TABLE_Kayak, 0, 0xf),
                       new XDB::MemHydrant(64,CLK_DIG_GAIN_TABLE_P_Kayak,CLK_DIG_GAIN_TABLE_P_Kayak_ADR));
            myRegs.add(new XDB::RegisterInfo("CLK_DIG_GAIN_TABLE_P_Kayak", CLK_DIG_GAIN_TABLE_P_Kayak, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CLK_JESD_ADR_Kayak", CLK_JESD_ADR_Kayak, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_JESD_ADR_Kayak_ADR_WE), static_cast<unsigned int>(CLK_JESD_ADR_Kayak_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLK_JESD_CSR_Kayak", CLK_JESD_CSR_Kayak, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST_WE), static_cast<unsigned int>(CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST),
                           "WE", static_cast<unsigned int>(CLK_JESD_CSR_Kayak_RW_WE), static_cast<unsigned int>(CLK_JESD_CSR_Kayak_RW),
                           "WE", static_cast<unsigned int>(CLK_JESD_CSR_Kayak_JESD_SEL_WE), static_cast<unsigned int>(CLK_JESD_CSR_Kayak_JESD_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLK_JESD_RDATA_Kayak", CLK_JESD_RDATA_Kayak, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CLK_JESD_WDATA_Kayak", CLK_JESD_WDATA_Kayak, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CLK_JESD_WDATA_Kayak_VAL_WE), static_cast<unsigned int>(CLK_JESD_WDATA_Kayak_VAL), static_cast<const char*>(0)));
            // Module TRIGGER_Kayak
            myRegs.add(new XDB::RegisterInfo("TRG_ARM_SEL_Kayak", TRG_ARM_SEL_Kayak, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TRG_ARM_SEL_Kayak_CH4_WE), static_cast<unsigned int>(TRG_ARM_SEL_Kayak_CH4),
                           "WE", static_cast<unsigned int>(TRG_ARM_SEL_Kayak_CH3_WE), static_cast<unsigned int>(TRG_ARM_SEL_Kayak_CH3),
                           "WE", static_cast<unsigned int>(TRG_ARM_SEL_Kayak_CH2_WE), static_cast<unsigned int>(TRG_ARM_SEL_Kayak_CH2),
                           "WE", static_cast<unsigned int>(TRG_ARM_SEL_Kayak_CH1_WE), static_cast<unsigned int>(TRG_ARM_SEL_Kayak_CH1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRG_EXT_RCV_Kayak", TRG_EXT_RCV_Kayak, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TRG_INT_RCV_Kayak", TRG_INT_RCV_Kayak, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TRG_START_SEL_Kayak", TRG_START_SEL_Kayak, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TRG_START_SEL_Kayak_CH4_WE), static_cast<unsigned int>(TRG_START_SEL_Kayak_CH4),
                           "WE", static_cast<unsigned int>(TRG_START_SEL_Kayak_CH3_WE), static_cast<unsigned int>(TRG_START_SEL_Kayak_CH3),
                           "WE", static_cast<unsigned int>(TRG_START_SEL_Kayak_CH2_WE), static_cast<unsigned int>(TRG_START_SEL_Kayak_CH2),
                           "WE", static_cast<unsigned int>(TRG_START_SEL_Kayak_CH1_WE), static_cast<unsigned int>(TRG_START_SEL_Kayak_CH1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRG_STOP_SEL_Kayak", TRG_STOP_SEL_Kayak, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TRG_STOP_SEL_Kayak_CH4_WE), static_cast<unsigned int>(TRG_STOP_SEL_Kayak_CH4),
                           "WE", static_cast<unsigned int>(TRG_STOP_SEL_Kayak_CH3_WE), static_cast<unsigned int>(TRG_STOP_SEL_Kayak_CH3),
                           "WE", static_cast<unsigned int>(TRG_STOP_SEL_Kayak_CH2_WE), static_cast<unsigned int>(TRG_STOP_SEL_Kayak_CH2),
                           "WE", static_cast<unsigned int>(TRG_STOP_SEL_Kayak_CH1_WE), static_cast<unsigned int>(TRG_STOP_SEL_Kayak_CH1), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End KAYAK

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        KAYAK::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SPIBUS
    namespace DFABUS {
      namespace DFA { 
     // Begin Module DFA
        // Definitions for DFA_rev0::DFA_CSR
        constexpr  XDB::REG_ADDR_TYPE DFA_CSR = 0x1e00;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_LFSR_ERR = 0x80000000;
        constexpr   int DFA_CSR_LFSR_ERR_OFFSET = 31;
        constexpr   int DFA_CSR_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_CBEMT = 0x40000000;
        constexpr   int DFA_CSR_CBEMT_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_LNK_UP = 0x20000000;
        constexpr   int DFA_CSR_LNK_UP_OFFSET = 29;
        constexpr   int DFA_CSR_LNK_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DRST = 0x400;
        constexpr   int DFA_CSR_DRST_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_REX_WE = 0x200;
        constexpr   int DFA_CSR_REX_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_REX = 0x1f0;
        constexpr   int DFA_CSR_REX_OFFSET = 4;
        constexpr   int DFA_CSR_REX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DBG_DT_WE = 0x8;
        constexpr   int DFA_CSR_DBG_DT_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DBG_DT = 0x4;
        constexpr   int DFA_CSR_DBG_DT_OFFSET = 2;
        constexpr   int DFA_CSR_DBG_DT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DBG_WE = 0x2;
        constexpr   int DFA_CSR_DBG_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DBG = 0x1;
        constexpr   int DFA_CSR_DBG_OFFSET = 0;
        constexpr   int DFA_CSR_DBG_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DMA_CSR
        constexpr  XDB::REG_ADDR_TYPE DFA_DMA_CSR = 0x1e04;
        XDB__REG_STRING_TYPE  DFA_DMA_CSR_EXCLUDE = "EN";
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_MRX_ERR = 0x200000;
        constexpr   int DFA_DMA_CSR_MRX_ERR_OFFSET = 21;
        constexpr   int DFA_DMA_CSR_MRX_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_RDR_ERR = 0x100000;
        constexpr   int DFA_DMA_CSR_RDR_ERR_OFFSET = 20;
        constexpr   int DFA_DMA_CSR_RDR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_CPL_ERR = 0x40000;
        constexpr   int DFA_DMA_CSR_CPL_ERR_OFFSET = 18;
        constexpr   int DFA_DMA_CSR_CPL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_SEQ_ERR = 0x20000;
        constexpr   int DFA_DMA_CSR_SEQ_ERR_OFFSET = 17;
        constexpr   int DFA_DMA_CSR_SEQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_BSY = 0x10000;
        constexpr   int DFA_DMA_CSR_BSY_OFFSET = 16;
        constexpr   int DFA_DMA_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_EN_WE = 0x2000;
        constexpr   int DFA_DMA_CSR_EN_WE_OFFSET = 13;
        constexpr   int DFA_DMA_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_EN = 0x1000;
        constexpr   int DFA_DMA_CSR_EN_OFFSET = 12;
        constexpr   int DFA_DMA_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_SZ_WE = 0x800;
        constexpr   int DFA_DMA_CSR_SZ_WE_OFFSET = 11;
        constexpr   int DFA_DMA_CSR_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_SZ = 0x7ff;
        constexpr   int DFA_DMA_CSR_SZ_OFFSET = 0;
        constexpr   int DFA_DMA_CSR_SZ_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DMA_CPU_L
        constexpr  XDB::REG_ADDR_TYPE DFA_DMA_CPU_L = 0x1e08;
        constexpr   int  DFA_DMA_CPU_L_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CPU_L_ADR = 0xfffffffc;
        constexpr   int DFA_DMA_CPU_L_ADR_OFFSET = 2;
        constexpr   int DFA_DMA_CPU_L_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DMA_CPU_U
        constexpr  XDB::REG_ADDR_TYPE DFA_DMA_CPU_U = 0x1e0c;
        constexpr   int  DFA_DMA_CPU_U_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CPU_U_ADR = 0xffffffff;
        constexpr   int DFA_DMA_CPU_U_ADR_OFFSET = 0;
        constexpr   int DFA_DMA_CPU_U_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_LFSR
        constexpr  XDB::REG_ADDR_TYPE DFA_LFSR = 0x1e10;
        constexpr   int  DFA_LFSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DFA_LFSR_SEED = 0xffffffff;
        constexpr   int DFA_LFSR_SEED_OFFSET = 0;
        constexpr   int DFA_LFSR_SEED_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_CSR = 0x1e40;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int DFA_IPP_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int DFA_IPP_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int DFA_IPP_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int DFA_IPP_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int DFA_IPP_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int DFA_IPP_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_GBL = 0x8;
        constexpr   int DFA_IPP_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int DFA_IPP_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_SEL = 0x4;
        constexpr   int DFA_IPP_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int DFA_IPP_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_EN_WE = 0x2;
        constexpr   int DFA_IPP_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int DFA_IPP_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_EN = 0x1;
        constexpr   int DFA_IPP_LOG_CSR_EN_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_CSR_EN_RESET = 0x1;
        // Definitions for DFA_rev0::DFA_IPP_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_FILT = 0x1e44;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int DFA_IPP_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int DFA_IPP_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int DFA_IPP_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int DFA_IPP_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_CPL_EN = 0x40;
        constexpr   int DFA_IPP_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int DFA_IPP_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_MW64_EN = 0x20;
        constexpr   int DFA_IPP_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int DFA_IPP_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_MW32_EN = 0x10;
        constexpr   int DFA_IPP_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int DFA_IPP_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_MR64_EN = 0x8;
        constexpr   int DFA_IPP_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int DFA_IPP_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_MR32_EN = 0x4;
        constexpr   int DFA_IPP_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int DFA_IPP_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_EN_WE = 0x2;
        constexpr   int DFA_IPP_LOG_FILT_EN_WE_OFFSET = 1;
        constexpr   int DFA_IPP_LOG_FILT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_EN = 0x1;
        constexpr   int DFA_IPP_LOG_FILT_EN_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_FILT_EN_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_CMP0 = 0x1e48;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int DFA_IPP_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_CMP1 = 0x1e4c;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int DFA_IPP_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_CMP2 = 0x1e50;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int DFA_IPP_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_MSK0 = 0x1e58;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int DFA_IPP_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_MSK1 = 0x1e5c;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int DFA_IPP_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_MSK2 = 0x1e60;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int DFA_IPP_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_PTR = 0x1e68;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int DFA_IPP_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_PTR_WADR = 0x3ff0000;
        constexpr   int DFA_IPP_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int DFA_IPP_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int DFA_IPP_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_PTR_RADR = 0x1fff;
        constexpr   int DFA_IPP_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_RDAT = 0x1e70;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int DFA_IPP_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_PKT_ERR = 0x1e74;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_BYTE = 0x20;
        constexpr   int DFA_IPP_PKT_ERR_BYTE_OFFSET = 5;
        constexpr   int DFA_IPP_PKT_ERR_BYTE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_TYPE = 0x10;
        constexpr   int DFA_IPP_PKT_ERR_TYPE_OFFSET = 4;
        constexpr   int DFA_IPP_PKT_ERR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_POIS = 0x8;
        constexpr   int DFA_IPP_PKT_ERR_POIS_OFFSET = 3;
        constexpr   int DFA_IPP_PKT_ERR_POIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_LEN = 0x4;
        constexpr   int DFA_IPP_PKT_ERR_LEN_OFFSET = 2;
        constexpr   int DFA_IPP_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_FRM = 0x2;
        constexpr   int DFA_IPP_PKT_ERR_FRM_OFFSET = 1;
        constexpr   int DFA_IPP_PKT_ERR_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_PCIE = 0x1;
        constexpr   int DFA_IPP_PKT_ERR_PCIE_OFFSET = 0;
        constexpr   int DFA_IPP_PKT_ERR_PCIE_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CSR = 0x1e78;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int DFA_OPA_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int DFA_OPA_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int DFA_OPA_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int DFA_OPA_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int DFA_OPA_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int DFA_OPA_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_GBL = 0x8;
        constexpr   int DFA_OPA_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int DFA_OPA_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_SEL = 0x4;
        constexpr   int DFA_OPA_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int DFA_OPA_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_EN_WE = 0x2;
        constexpr   int DFA_OPA_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int DFA_OPA_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_EN = 0x1;
        constexpr   int DFA_OPA_LOG_CSR_EN_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CSR_EN_RESET = 0x1;
        // Definitions for DFA_rev0::DFA_OPA_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_FILT = 0x1e7c;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int DFA_OPA_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int DFA_OPA_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int DFA_OPA_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int DFA_OPA_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_CPL_EN = 0x40;
        constexpr   int DFA_OPA_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int DFA_OPA_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_MW64_EN = 0x20;
        constexpr   int DFA_OPA_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int DFA_OPA_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_MW32_EN = 0x10;
        constexpr   int DFA_OPA_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int DFA_OPA_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_MR64_EN = 0x8;
        constexpr   int DFA_OPA_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int DFA_OPA_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_MR32_EN = 0x4;
        constexpr   int DFA_OPA_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int DFA_OPA_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_CAP_EN_WE = 0x2;
        constexpr   int DFA_OPA_LOG_FILT_CAP_EN_WE_OFFSET = 1;
        constexpr   int DFA_OPA_LOG_FILT_CAP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_CAP_EN = 0x1;
        constexpr   int DFA_OPA_LOG_FILT_CAP_EN_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_FILT_CAP_EN_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CMP0 = 0x1e80;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int DFA_OPA_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CMP1 = 0x1e84;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int DFA_OPA_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CMP2 = 0x1e88;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int DFA_OPA_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CMP3 = 0x1e8c;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CMP3_CMP = 0xffffffff;
        constexpr   int DFA_OPA_LOG_CMP3_CMP_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_MSK0 = 0x1e90;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int DFA_OPA_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_MSK1 = 0x1e94;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int DFA_OPA_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_MSK2 = 0x1e98;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int DFA_OPA_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_MSK3 = 0x1e9c;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_MSK3_MSK = 0xffffffff;
        constexpr   int DFA_OPA_LOG_MSK3_MSK_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_PTR = 0x1ea0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int DFA_OPA_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_PTR_WADR = 0x3ff0000;
        constexpr   int DFA_OPA_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int DFA_OPA_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int DFA_OPA_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_PTR_RADR = 0x1fff;
        constexpr   int DFA_OPA_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_RDAT = 0x1ea8;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int DFA_OPA_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_PKT_ERR = 0x1eac;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_PKT_ERR_LEN = 0x2;
        constexpr   int DFA_OPA_PKT_ERR_LEN_OFFSET = 1;
        constexpr   int DFA_OPA_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_PKT_ERR_CMD = 0x1;
        constexpr   int DFA_OPA_PKT_ERR_CMD_OFFSET = 0;
        constexpr   int DFA_OPA_PKT_ERR_CMD_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DTA
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DTA = 0x1eb0;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DTA_DATA = 0xffffffff;
        constexpr   int DFA_DBG_DTA_DATA_OFFSET = 0;
        constexpr   int DFA_DBG_DTA_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DTA_P
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DTA_P = 0x1eb4;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DTA_P_ADR = 0x1fff;
        constexpr   int DFA_DBG_DTA_P_ADR_OFFSET = 0;
        constexpr   int DFA_DBG_DTA_P_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DCPL
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DCPL = 0x1eb8;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DCPL_DATA = 0xffffffff;
        constexpr   int DFA_DBG_DCPL_DATA_OFFSET = 0;
        constexpr   int DFA_DBG_DCPL_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DCPL_P
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DCPL_P = 0x1ebc;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DCPL_P_ADR = 0x3fff;
        constexpr   int DFA_DBG_DCPL_P_ADR_OFFSET = 0;
        constexpr   int DFA_DBG_DCPL_P_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DMRX
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DMRX = 0x1ec0;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DMRX_DATA = 0xffffffff;
        constexpr   int DFA_DBG_DMRX_DATA_OFFSET = 0;
        constexpr   int DFA_DBG_DMRX_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DMRX_P
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DMRX_P = 0x1ec4;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DMRX_P_ADR = 0x7ff;
        constexpr   int DFA_DBG_DMRX_P_ADR_OFFSET = 0;
        constexpr   int DFA_DBG_DMRX_P_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_ISDC
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_ISDC = 0x1ec8;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_ISDC_DATA = 0xffffffff;
        constexpr   int DFA_DBG_ISDC_DATA_OFFSET = 0;
        constexpr   int DFA_DBG_ISDC_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_ISDC_P
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_ISDC_P = 0x1ecc;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_ISDC_P_ADR = 0x7f;
        constexpr   int DFA_DBG_ISDC_P_ADR_OFFSET = 0;
        constexpr   int DFA_DBG_ISDC_P_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_LINK_STAT0
        constexpr  XDB::REG_ADDR_TYPE DFA_LINK_STAT0 = 0x1ed0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_LTSSM = 0x3f000000;
        constexpr   int DFA_LINK_STAT0_LTSSM_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_LEC = 0x7c0000;
        constexpr   int DFA_LINK_STAT0_LEC_OFFSET = 18;
        constexpr   int DFA_LINK_STAT0_LEC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_FED = 0x20000;
        constexpr   int DFA_LINK_STAT0_FED_OFFSET = 17;
        constexpr   int DFA_LINK_STAT0_FED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_NFED = 0x10000;
        constexpr   int DFA_LINK_STAT0_NFED_OFFSET = 16;
        constexpr   int DFA_LINK_STAT0_NFED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_CED = 0x8000;
        constexpr   int DFA_LINK_STAT0_CED_OFFSET = 15;
        constexpr   int DFA_LINK_STAT0_CED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_PWR_STATE = 0x6000;
        constexpr   int DFA_LINK_STAT0_PWR_STATE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_MXRDREQ = 0x1c00;
        constexpr   int DFA_LINK_STAT0_MXRDREQ_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_MXPAYLD = 0x300;
        constexpr   int DFA_LINK_STAT0_MXPAYLD_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_SPEED = 0xc0;
        constexpr   int DFA_LINK_STAT0_SPEED_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_WIDTH = 0x30;
        constexpr   int DFA_LINK_STAT0_WIDTH_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_STAT = 0xc;
        constexpr   int DFA_LINK_STAT0_STAT_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_DWN = 0x1;
        constexpr   int DFA_LINK_STAT0_DWN_OFFSET = 0;
        // Definitions for DFA_rev0::DFA_LINK_STAT1
        constexpr  XDB::REG_ADDR_TYPE DFA_LINK_STAT1 = 0x1ed4;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT1_BUSN = 0xff0;
        constexpr   int DFA_LINK_STAT1_BUSN_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT1_TXSTATE = 0xc;
        constexpr   int DFA_LINK_STAT1_TXSTATE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT1_RXSTATE = 0x3;
        constexpr   int DFA_LINK_STAT1_RXSTATE_OFFSET = 0;
        // Definitions for DFA_rev0::DFA_CFG_MEM
        constexpr  XDB::REG_ADDR_TYPE DFA_CFG_MEM = 0x1ed8;
        constexpr   XDB::REG_MASK_TYPE DFA_CFG_MEM_DAT = 0xffffffff;
        constexpr   int DFA_CFG_MEM_DAT_OFFSET = 0;
        // Definitions for DFA_rev0::DFA_CFG_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DFA_CFG_MEM_P = 0x1edc;
        constexpr   XDB::REG_MASK_TYPE DFA_CFG_MEM_P_ADR = 0x3ff;
        constexpr   int DFA_CFG_MEM_P_ADR_OFFSET = 0;
        // End Module DFA
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DFA");
            // Module DFA
            myRegs.add(new XDB::RegisterInfo("DFA_CFG_MEM", DFA_CFG_MEM, 0, 0x0),
                       new XDB::MemHydrant(1024,DFA_CFG_MEM_P,DFA_CFG_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_CFG_MEM_P", DFA_CFG_MEM_P, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DFA_CSR", DFA_CSR, 0, 0x800007ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_CSR_LFSR_ERR), static_cast<unsigned int>(DFA_CSR_LFSR_ERR),
                           "W", static_cast<unsigned int>(DFA_CSR_DRST), static_cast<unsigned int>(DFA_CSR_DRST),
                           "WE", static_cast<unsigned int>(DFA_CSR_REX_WE), static_cast<unsigned int>(DFA_CSR_REX),
                           "WE", static_cast<unsigned int>(DFA_CSR_DBG_DT_WE), static_cast<unsigned int>(DFA_CSR_DBG_DT),
                           "WE", static_cast<unsigned int>(DFA_CSR_DBG_WE), static_cast<unsigned int>(DFA_CSR_DBG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DCPL", DFA_DBG_DCPL, 0, 0x0),
                       new XDB::MemHydrant(16384,DFA_DBG_DCPL_P,DFA_DBG_DCPL_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DCPL_P", DFA_DBG_DCPL_P, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DMRX", DFA_DBG_DMRX, 0, 0x0),
                       new XDB::MemHydrant(2048,DFA_DBG_DMRX_P,DFA_DBG_DMRX_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DMRX_P", DFA_DBG_DMRX_P, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DTA", DFA_DBG_DTA, 0, 0x0),
                       new XDB::MemHydrant(8192,DFA_DBG_DTA_P,DFA_DBG_DTA_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DTA_P", DFA_DBG_DTA_P, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_ISDC", DFA_DBG_ISDC, 0, 0x0),
                       new XDB::MemHydrant(128,DFA_DBG_ISDC_P,DFA_DBG_ISDC_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_ISDC_P", DFA_DBG_ISDC_P, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("DFA_DMA_CPU_L", DFA_DMA_CPU_L, 0, 0xfffffffc));
            myRegs.add(new XDB::RegisterInfo("DFA_DMA_CPU_U", DFA_DMA_CPU_U, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_DMA_CSR", DFA_DMA_CSR, 0, 0x363fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_DMA_CSR_MRX_ERR), static_cast<unsigned int>(DFA_DMA_CSR_MRX_ERR),
                           "RC", static_cast<unsigned int>(DFA_DMA_CSR_RDR_ERR), static_cast<unsigned int>(DFA_DMA_CSR_RDR_ERR),
                           "RC", static_cast<unsigned int>(DFA_DMA_CSR_CPL_ERR), static_cast<unsigned int>(DFA_DMA_CSR_CPL_ERR),
                           "RC", static_cast<unsigned int>(DFA_DMA_CSR_SEQ_ERR), static_cast<unsigned int>(DFA_DMA_CSR_SEQ_ERR),
                           "WE", static_cast<unsigned int>(DFA_DMA_CSR_EN_WE), static_cast<unsigned int>(DFA_DMA_CSR_EN),
                           "WE", static_cast<unsigned int>(DFA_DMA_CSR_SZ_WE), static_cast<unsigned int>(DFA_DMA_CSR_SZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_CMP0", DFA_IPP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_CMP1", DFA_IPP_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_CMP2", DFA_IPP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_CSR", DFA_IPP_LOG_CSR, 0, 0x21fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_CSR_EN_WE), static_cast<unsigned int>(DFA_IPP_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_FILT", DFA_IPP_LOG_FILT, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_FILT_EN_WE), static_cast<unsigned int>(DFA_IPP_LOG_FILT_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_MSK0", DFA_IPP_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_MSK1", DFA_IPP_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_MSK2", DFA_IPP_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_PTR", DFA_IPP_LOG_PTR, 0, 0x80009fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_PTR_WADR_WE), static_cast<unsigned int>(DFA_IPP_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_PTR_RADR_WE), static_cast<unsigned int>(DFA_IPP_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_RDAT", DFA_IPP_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(8192,DFA_IPP_LOG_PTR,DFA_IPP_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_PKT_ERR", DFA_IPP_PKT_ERR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_BYTE), static_cast<unsigned int>(DFA_IPP_PKT_ERR_BYTE),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_TYPE), static_cast<unsigned int>(DFA_IPP_PKT_ERR_TYPE),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_POIS), static_cast<unsigned int>(DFA_IPP_PKT_ERR_POIS),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_LEN), static_cast<unsigned int>(DFA_IPP_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_FRM), static_cast<unsigned int>(DFA_IPP_PKT_ERR_FRM),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_PCIE), static_cast<unsigned int>(DFA_IPP_PKT_ERR_PCIE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_LFSR", DFA_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_LINK_STAT0", DFA_LINK_STAT0, 0, 0x7f8000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_LINK_STAT0_LEC), static_cast<unsigned int>(DFA_LINK_STAT0_LEC),
                           "RC", static_cast<unsigned int>(DFA_LINK_STAT0_FED), static_cast<unsigned int>(DFA_LINK_STAT0_FED),
                           "RC", static_cast<unsigned int>(DFA_LINK_STAT0_NFED), static_cast<unsigned int>(DFA_LINK_STAT0_NFED),
                           "RC", static_cast<unsigned int>(DFA_LINK_STAT0_CED), static_cast<unsigned int>(DFA_LINK_STAT0_CED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_LINK_STAT1", DFA_LINK_STAT1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CMP0", DFA_OPA_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CMP1", DFA_OPA_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CMP2", DFA_OPA_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CMP3", DFA_OPA_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CSR", DFA_OPA_LOG_CSR, 0, 0x21fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(DFA_OPA_LOG_CSR_SIZE),
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_CSR_EN_WE), static_cast<unsigned int>(DFA_OPA_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_FILT", DFA_OPA_LOG_FILT, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_FILT_CAP_EN_WE), static_cast<unsigned int>(DFA_OPA_LOG_FILT_CAP_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_MSK0", DFA_OPA_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_MSK1", DFA_OPA_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_MSK2", DFA_OPA_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_MSK3", DFA_OPA_LOG_MSK3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_PTR", DFA_OPA_LOG_PTR, 0, 0x80009fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_PTR_WADR_WE), static_cast<unsigned int>(DFA_OPA_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_PTR_RADR_WE), static_cast<unsigned int>(DFA_OPA_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_RDAT", DFA_OPA_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(8192,DFA_OPA_LOG_PTR,DFA_OPA_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_PKT_ERR", DFA_OPA_PKT_ERR, 0, 0x3),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_OPA_PKT_ERR_LEN), static_cast<unsigned int>(DFA_OPA_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(DFA_OPA_PKT_ERR_CMD), static_cast<unsigned int>(DFA_OPA_PKT_ERR_CMD), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End DFA

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        DFA::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DFABUS
  } // namespace WDSP_DIG
} // namespace LTXC

#endif   // end of file
