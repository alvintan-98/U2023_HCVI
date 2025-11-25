#if !defined(_PHX_DIGHSB_H_)
#define _PHX_DIGHSB_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_DIGHSB {
    namespace SEG0 {
      namespace CPIX { 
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
      // End Module CPI_Seg0_Event
      // Begin Module CPI_Seg0_Debug
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK34 = 0x30000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_OFFSET = 28;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK = 0xe000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_OFFSET = 25;
        constexpr   int IPP_LOG_CSR_BAR_MSK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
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
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK34 = 0x30000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_OFFSET = 28;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK = 0xe000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK_OFFSET = 25;
        constexpr   int OPA_LOG_CSR_BAR_MASK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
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
      // Begin Module CPI_Seg0_Pg4_to_Seg1_Pg0
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::TAGDELAY_S1
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S1 = 0x404;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S1_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S1_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SEG_STATL_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S1 = 0x408;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SEG_STATU_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S1 = 0x40c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SBUS_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S1 = 0x410;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SBUS_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S1 = 0x414;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S1 = 0x420;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CPUL_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S1 = 0x424;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CPUU_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S1 = 0x428;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S1 = 0x430;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S1 = 0x434;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_BASE_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S1 = 0x438;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MCTR_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S1 = 0x43c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MFIFO_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S1 = 0x444;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S1 = 0x44c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::STP_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S1 = 0x458;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::STP_INSTR_P_S1
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S1 = 0x454;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S1 = 0x460;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_WR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S1 = 0x464;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_RD0_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S1 = 0x468;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_RD1_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S1 = 0x46c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S1 = 0x4d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S1_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVMAP_S1
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S1 = 0x4d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S1_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVGEN_S1
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S1 = 0x4d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S1_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR_S1 = 0x470;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_WR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_WR_S1 = 0x474;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_RD_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_RD_S1 = 0x478;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_RD_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::GPIO_S1
        constexpr  XDB::REG_ADDR_TYPE GPIO_S1 = 0x47c;
        constexpr   XDB::REG_MASK_TYPE GPIO_S1_RO_DAT = 0xffffffff;
        constexpr   int GPIO_S1_RO_DAT_OFFSET = 0;
        constexpr   int GPIO_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR_S1 = 0x480;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_WR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_WR_S1 = 0x484;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_RD_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_S1 = 0x48c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_RD_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg4_to_Seg1_Pg0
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
      // Begin Module CPI_Seg0_Pg8_to_Seg1_Pg1
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCSR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCSR_S1P1 = 0x800;
        constexpr   XDB::REG_MASK_TYPE XCSR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCSR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCSR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_CSR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_CSR_S1P1 = 0x804;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_CSR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_CSR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_TMR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_TMR_S1P1 = 0x808;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_TMR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_TMR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_STAT_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_STAT_S1P1 = 0x80c;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_STAT_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_STAT_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCLKDCSYNC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCLKDCSYNC_S1P1 = 0x810;
        constexpr   XDB::REG_MASK_TYPE XCLKDCSYNC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCLKDCSYNC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCLKDCSYNC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCLK2DCSYNC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCLK2DCSYNC_S1P1 = 0x814;
        constexpr   XDB::REG_MASK_TYPE XCLK2DCSYNC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCLK2DCSYNC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCLK2DCSYNC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XMISC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XMISC_S1P1 = 0x820;
        constexpr   XDB::REG_MASK_TYPE XMISC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XMISC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XMISC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSBB_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSBB_S1P1 = 0x824;
        constexpr   XDB::REG_MASK_TYPE XSBB_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSBB_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSBB_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSLOW_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSLOW_S1P1 = 0x828;
        constexpr   XDB::REG_MASK_TYPE XSLOW_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSLOW_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSLOW_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XBCNT_S1P1
        constexpr  XDB::REG_ADDR_TYPE XBCNT_S1P1 = 0x82c;
        constexpr   XDB::REG_MASK_TYPE XBCNT_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XBCNT_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XBCNT_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSYNCEN_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSYNCEN_S1P1 = 0x830;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSYNCEN_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSYNCEN_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAGE_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAGE_S1P1 = 0x834;
        constexpr   XDB::REG_MASK_TYPE XCAGE_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAGE_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAGE_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::FXEVDLY_S1P1
        constexpr  XDB::REG_ADDR_TYPE FXEVDLY_S1P1 = 0x840;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_S1P1_RO_DAT = 0xffffffff;
        constexpr   int FXEVDLY_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int FXEVDLY_S1P1_RO_DAT_RESET = 0x0;
        // End Module CPI_Seg0_Pg8_to_Seg1_Pg1
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIX");
            // Module CPI_Seg0_Page01
            myRegs.add(new XDB::RegisterInfo("CALBUS", CALBUS, 0, 0xffff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CALBUS_CVAL_WE), static_cast<unsigned int>(CALBUS_CVAL),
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
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ITR_CTL", ITR_CTL, 0, 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_MSI_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_MSI),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_EN_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_MIR_EN_WE), static_cast<unsigned int>(ITR_CTL_MIR_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_CLR_ERR_WE), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "W", static_cast<unsigned int>(ITR_CTL_CLR_ERR), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "WE", static_cast<unsigned int>(ITR_CTL_HOLD_OFF_WE), static_cast<unsigned int>(ITR_CTL_HOLD_OFF),
                           "WE", static_cast<unsigned int>(ITR_CTL_WD_TIMER_WE), static_cast<unsigned int>(ITR_CTL_WD_TIMER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUL", MIR_CPUL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUU", MIR_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG0_CTL", SEG0_CTL, 0, 0x7f),
                       new XDB::RWBitControl(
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
            myRegs.add(new XDB::RegisterInfo("ELOGTRG", ELOGTRG, 0, 0x7f3fff),
                       new XDB::RWBitControl(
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
            myRegs.add(new XDB::RegisterInfo("EV2DBG", EV2DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV2DBG_ALGN_EN), static_cast<unsigned int>(EV2DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV2DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV2DBG_FAIL), static_cast<unsigned int>(EV2DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV2DBG_OPC), static_cast<unsigned int>(EV2DBG_OPC),
                           "RC", static_cast<unsigned int>(EV2DBG_OPR), static_cast<unsigned int>(EV2DBG_OPR),
                           "RC", static_cast<unsigned int>(EV2DBG_EV), static_cast<unsigned int>(EV2DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RTC", RTC, 0, 0x0));
            // Module CPI_Seg0_Debug
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP0", IPP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP1", IPP_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP2", IPP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP3", IPP_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CSR", IPP_LOG_CSR, 0, 0xbf7e1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_EN_WE), static_cast<unsigned int>(IPP_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_FILT", IPP_LOG_FILT, 0, 0xbfff),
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
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CSR", OPA_LOG_CSR, 0, 0xbf7e1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(OPA_LOG_CSR_SIZE),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_EN_WE), static_cast<unsigned int>(OPA_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_FILT", OPA_LOG_FILT, 0, 0xbfff),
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
            // Module CPI_Seg0_Pg4_to_Seg1_Pg0_S1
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
            myRegs.add(new XDB::RegisterInfo("GPIO_S1", GPIO_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR_S1", I2C_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD_S1", I2C_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_WR_S1", I2C_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S1", JTAG_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S1", JTAG_RD0_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S1", JTAG_RD1_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S1", JTAG_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S1", SBUS_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S1", SBUS_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S1", SEG_STATL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S1", SEG_STATU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR_S1", SPI_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_S1", SPI_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR_S1", SPI_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S1", STP_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S1", STP_INSTR_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S1", TAGDELAY_S1, 0, 0x0));
            // Module CPI_Dbg_Segment_S1
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S1", DBG_CMQ_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S1", DBG_CMQ_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S1,DBG_CMQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S1", DBG_DCPL_P_S1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S1", DBG_DCPL_S1, 0, 0x0),
                       new XDB::MemHydrant(2048,DBG_DCPL_P_S1,DBG_DCPL_P_S1_ADR));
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
            // Module CPI_Seg0_Pg8_to_Seg1_Pg1
            myRegs.add(new XDB::RegisterInfo("FXEVDLY_S1P1", FXEVDLY_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XBCNT_S1P1", XBCNT_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAGE_S1P1", XCAGE_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_CSR_S1P1", XCAL_CSR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_STAT_S1P1", XCAL_STAT_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_TMR_S1P1", XCAL_TMR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCLK2DCSYNC_S1P1", XCLK2DCSYNC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCLKDCSYNC_S1P1", XCLKDCSYNC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCSR_S1P1", XCSR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XMISC_S1P1", XMISC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSBB_S1P1", XSBB_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSLOW_S1P1", XSLOW_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSYNCEN_S1P1", XSYNCEN_S1P1, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End CPIX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG0
    namespace SEG1 {
      namespace CPIX { 
     // Begin Module CPI_Seg1_Page0
        // Definitions for CPI_Seg1_Page0::SEG_DIAG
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
        // Definitions for CPI_Seg1_Page0::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SEG_STATL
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
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_XERR = 0x80;
        constexpr   int SEG_STATL_XERR_OFFSET = 7;
        constexpr   int SEG_STATL_XERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_XBRST_BSY = 0x40;
        constexpr   int SEG_STATL_XBRST_BSY_OFFSET = 6;
        constexpr   int SEG_STATL_XBRST_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_CAL_BUSY = 0x20;
        constexpr   int SEG_STATL_CAL_BUSY_OFFSET = 5;
        constexpr   int SEG_STATL_CAL_BUSY_RESET = 0x0;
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
        // Definitions for CPI_Seg1_Page0::SEG_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000;
        constexpr   int SEG_STATU_TAG_OFFSET = 24;
        constexpr   int SEG_STATU_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        constexpr   int SEG_STATU_PBITS_OFFSET = 0;
        constexpr   int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SBUS_CTL
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000;
        constexpr   int SBUS_CTL_RST_OFFSET = 31;
        constexpr   int SBUS_CTL_RST_RESET = 0x0;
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
        // Definitions for CPI_Seg1_Page0::SBUS_STAT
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
        // Definitions for CPI_Seg1_Page0::SEG_LFSR
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffff;
        constexpr   int SEG_LFSR_SEED_OFFSET = 0;
        constexpr   int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SEG_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffff;
        constexpr   int SEG_LFSRU_SEED_OFFSET = 0;
        constexpr   int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DMA_CSR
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
        // Definitions for CPI_Seg1_Page0::DMA_CPUL
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffc;
        constexpr   int DMA_CPUL_ADR_OFFSET = 2;
        constexpr   int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DMA_CPUU
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffff;
        constexpr   int DMA_CPUU_ADR_OFFSET = 0;
        constexpr   int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_CTL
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
        // Definitions for CPI_Seg1_Page0::DSQ_STAT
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
        // Definitions for CPI_Seg1_Page0::DSQ_BASE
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
        // Definitions for CPI_Seg1_Page0::DSQ_MCTR
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        constexpr   int DSQ_MCTR_CNT_OFFSET = 0;
        constexpr   int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MFIFO
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MFIFO_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        constexpr   int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        constexpr   int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        constexpr   int DSQ_MFIFO_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MEM
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        constexpr   int DSQ_MEM_P_BNK_OFFSET = 22;
        constexpr   int DSQ_MEM_P_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        constexpr   int DSQ_MEM_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::STP_CSR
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
        // Definitions for CPI_Seg1_Page0::STP_INSTR
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffff;
        constexpr   int STP_INSTR_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::STP_INSTR_P
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        constexpr   int STP_INSTR_P_ADR_OFFSET = 0;
        constexpr   int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::JTAG_CSR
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
        // Definitions for CPI_Seg1_Page0::JTAG_WR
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
        // Definitions for CPI_Seg1_Page0::JTAG_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::JTAG_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::EVDSQ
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
        // Definitions for CPI_Seg1_Page0::EVMAP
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
        // Definitions for CPI_Seg1_Page0::EVGEN
        constexpr  XDB::REG_ADDR_TYPE EVGEN = 0xd8;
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
        // Definitions for CPI_Seg1_Page0::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0x70;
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
        // Definitions for CPI_Seg1_Page0::I2C_WR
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
        // Definitions for CPI_Seg1_Page0::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::GPIO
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
        // Definitions for CPI_Seg1_Page0::SPI_CSR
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
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED = 0x3;
        constexpr   int SPI_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SPI_WR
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
        // Definitions for CPI_Seg1_Page0::SPI_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffff;
        constexpr   int SPI_RD_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_RD_DMA_DAT_OFFSET = 0;
      // End Module CPI_Seg1_Page0
      // Begin Module CPI_Seg1_Page1
        // Definitions for CPI_Seg1_Page1::XCSR
        constexpr  XDB::REG_ADDR_TYPE XCSR = 0x100;
        constexpr   XDB::REG_MASK_TYPE XCSR_ERR_SBB = 0x10000;
        constexpr   int XCSR_ERR_SBB_OFFSET = 16;
        constexpr   int XCSR_ERR_SBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_CAL = 0x40;
        constexpr   int XCSR_BSY_CAL_OFFSET = 6;
        constexpr   int XCSR_BSY_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_ABUS = 0x20;
        constexpr   int XCSR_BSY_ABUS_OFFSET = 5;
        constexpr   int XCSR_BSY_ABUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_BRST = 0x8;
        constexpr   int XCSR_BSY_BRST_OFFSET = 3;
        constexpr   int XCSR_BSY_BRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_XBRST = 0x4;
        constexpr   int XCSR_BSY_XBRST_OFFSET = 2;
        constexpr   int XCSR_BSY_XBRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_IDL = 0x2;
        constexpr   int XCSR_BSY_IDL_OFFSET = 1;
        constexpr   int XCSR_BSY_IDL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_CMD = 0x1;
        constexpr   int XCSR_BSY_CMD_OFFSET = 0;
        constexpr   int XCSR_BSY_CMD_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAL_CSR
        constexpr  XDB::REG_ADDR_TYPE XCAL_CSR = 0x104;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUSY = 0x20000;
        constexpr   int XCAL_CSR_ABUSY_OFFSET = 17;
        constexpr   int XCAL_CSR_ABUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUS_WE = 0x10000;
        constexpr   int XCAL_CSR_ABUS_WE_OFFSET = 16;
        constexpr   int XCAL_CSR_ABUS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUS = 0xf000;
        constexpr   int XCAL_CSR_ABUS_OFFSET = 12;
        constexpr   int XCAL_CSR_ABUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_CBRST = 0x800;
        constexpr   int XCAL_CSR_CBRST_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_CBUSY = 0x400;
        constexpr   int XCAL_CSR_CBUSY_OFFSET = 10;
        constexpr   int XCAL_CSR_CBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_G_WE = 0x200;
        constexpr   int XCAL_CSR_G_WE_OFFSET = 9;
        constexpr   int XCAL_CSR_G_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_G = 0x100;
        constexpr   int XCAL_CSR_G_OFFSET = 8;
        constexpr   int XCAL_CSR_G_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LS_WE = 0x80;
        constexpr   int XCAL_CSR_LS_WE_OFFSET = 7;
        constexpr   int XCAL_CSR_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LS = 0x40;
        constexpr   int XCAL_CSR_LS_OFFSET = 6;
        constexpr   int XCAL_CSR_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HS_WE = 0x20;
        constexpr   int XCAL_CSR_HS_WE_OFFSET = 5;
        constexpr   int XCAL_CSR_HS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HS = 0x10;
        constexpr   int XCAL_CSR_HS_OFFSET = 4;
        constexpr   int XCAL_CSR_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LF_WE = 0x8;
        constexpr   int XCAL_CSR_LF_WE_OFFSET = 3;
        constexpr   int XCAL_CSR_LF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LF = 0x4;
        constexpr   int XCAL_CSR_LF_OFFSET = 2;
        constexpr   int XCAL_CSR_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HF_WE = 0x2;
        constexpr   int XCAL_CSR_HF_WE_OFFSET = 1;
        constexpr   int XCAL_CSR_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HF = 0x1;
        constexpr   int XCAL_CSR_HF_OFFSET = 0;
        constexpr   int XCAL_CSR_HF_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAL_TMR
        constexpr  XDB::REG_ADDR_TYPE XCAL_TMR = 0x108;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_AVAL_WE = 0x80000000;
        constexpr   int XCAL_TMR_AVAL_WE_OFFSET = 31;
        constexpr   int XCAL_TMR_AVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_AVAL = 0x7fff0000;
        constexpr   int XCAL_TMR_AVAL_OFFSET = 16;
        constexpr   int XCAL_TMR_AVAL_RESET = 0x32;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_CVAL_WE = 0x8000;
        constexpr   int XCAL_TMR_CVAL_WE_OFFSET = 15;
        constexpr   int XCAL_TMR_CVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_CVAL = 0x7fff;
        constexpr   int XCAL_TMR_CVAL_OFFSET = 0;
        constexpr   int XCAL_TMR_CVAL_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XCAL_STAT
        constexpr  XDB::REG_ADDR_TYPE XCAL_STAT = 0x10c;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_ATMR = 0x7fff0000;
        constexpr   int XCAL_STAT_ATMR_OFFSET = 16;
        constexpr   int XCAL_STAT_ATMR_RESET = 0x32;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_CTMR = 0x7fff;
        constexpr   int XCAL_STAT_CTMR_OFFSET = 0;
        constexpr   int XCAL_STAT_CTMR_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XCLKDCSYNC
        constexpr  XDB::REG_ADDR_TYPE XCLKDCSYNC = 0x110;
        constexpr   XDB::REG_MASK_TYPE XCLKDCSYNC_CNT = 0xffff;
        constexpr   int XCLKDCSYNC_CNT_OFFSET = 0;
        constexpr   int XCLKDCSYNC_CNT_RESET = 0x140;
        // Definitions for CPI_Seg1_Page1::XCLK2DCSYNC
        constexpr  XDB::REG_ADDR_TYPE XCLK2DCSYNC = 0x114;
        constexpr   XDB::REG_MASK_TYPE XCLK2DCSYNC_CNT = 0xffff;
        constexpr   int XCLK2DCSYNC_CNT_OFFSET = 0;
        constexpr   int XCLK2DCSYNC_CNT_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XMISC
        constexpr  XDB::REG_ADDR_TYPE XMISC = 0x120;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB2_50REF_WE = 0x20000000;
        constexpr   int XMISC_CKR_SB2_50REF_WE_OFFSET = 29;
        constexpr   int XMISC_CKR_SB2_50REF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB2_50REF = 0x10000000;
        constexpr   int XMISC_CKR_SB2_50REF_OFFSET = 28;
        constexpr   int XMISC_CKR_SB2_50REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB1_50REF_WE = 0x8000000;
        constexpr   int XMISC_CKR_SB1_50REF_WE_OFFSET = 27;
        constexpr   int XMISC_CKR_SB1_50REF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB1_50REF = 0x4000000;
        constexpr   int XMISC_CKR_SB1_50REF_OFFSET = 26;
        constexpr   int XMISC_CKR_SB1_50REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON = 0x2000000;
        constexpr   int XMISC_DUT_SITE_ON_OFFSET = 25;
        constexpr   int XMISC_DUT_SITE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD = 0x1000000;
        constexpr   int XMISC_HVAUTHZD_OFFSET = 24;
        constexpr   int XMISC_HVAUTHZD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_PROGB_WE = 0x800000;
        constexpr   int XMISC_PROGB_WE_OFFSET = 23;
        constexpr   int XMISC_PROGB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_PROGB = 0x400000;
        constexpr   int XMISC_PROGB_OFFSET = 22;
        constexpr   int XMISC_PROGB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGSEL_WE = 0x200000;
        constexpr   int XMISC_JTAGSEL_WE_OFFSET = 21;
        constexpr   int XMISC_JTAGSEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGSEL = 0x1c0000;
        constexpr   int XMISC_JTAGSEL_OFFSET = 18;
        constexpr   int XMISC_JTAGSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGEN_WE = 0x20000;
        constexpr   int XMISC_JTAGEN_WE_OFFSET = 17;
        constexpr   int XMISC_JTAGEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGEN = 0x10000;
        constexpr   int XMISC_JTAGEN_OFFSET = 16;
        constexpr   int XMISC_JTAGEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_ARST_WE = 0x4000;
        constexpr   int XMISC_ARST_WE_OFFSET = 14;
        constexpr   int XMISC_ARST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_ARST = 0x2000;
        constexpr   int XMISC_ARST_OFFSET = 13;
        constexpr   int XMISC_ARST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_RSTSBB = 0x1000;
        constexpr   int XMISC_RSTSBB_OFFSET = 12;
        constexpr   int XMISC_RSTSBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_CPIXP = 0x800;
        constexpr   int XMISC_STRAP_CPIXP_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_BUS = 0x400;
        constexpr   int XMISC_STRAP_BUS_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_FX2 = 0x200;
        constexpr   int XMISC_STRAP_FX2_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD_OVR_WE = 0x80;
        constexpr   int XMISC_HVAUTHZD_OVR_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD_OVR = 0x60;
        constexpr   int XMISC_HVAUTHZD_OVR_OFFSET = 5;
        constexpr   int XMISC_HVAUTHZD_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON_OVR_WE = 0x10;
        constexpr   int XMISC_DUT_SITE_ON_OVR_WE_OFFSET = 4;
        constexpr   int XMISC_DUT_SITE_ON_OVR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON_OVR = 0xc;
        constexpr   int XMISC_DUT_SITE_ON_OVR_OFFSET = 2;
        constexpr   int XMISC_DUT_SITE_ON_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CLKON_WE = 0x2;
        constexpr   int XMISC_CLKON_WE_OFFSET = 1;
        constexpr   int XMISC_CLKON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CLKON = 0x1;
        constexpr   int XMISC_CLKON_OFFSET = 0;
        constexpr   int XMISC_CLKON_RESET = 0x1;
        // Definitions for CPI_Seg1_Page1::XSBB
        constexpr  XDB::REG_ADDR_TYPE XSBB = 0x124;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_RSTA = 0x80000000;
        constexpr   int XSBB_ERR_RSTA_OFFSET = 31;
        constexpr   int XSBB_ERR_RSTA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_RSTB = 0x40000000;
        constexpr   int XSBB_ERR_RSTB_OFFSET = 30;
        constexpr   int XSBB_ERR_RSTB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_BCNTL = 0x20000000;
        constexpr   int XSBB_ERR_BCNTL_OFFSET = 29;
        constexpr   int XSBB_ERR_BCNTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_BCNTH = 0x10000000;
        constexpr   int XSBB_ERR_BCNTH_OFFSET = 28;
        constexpr   int XSBB_ERR_BCNTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_HCNTL = 0x8000000;
        constexpr   int XSBB_ERR_HCNTL_OFFSET = 27;
        constexpr   int XSBB_ERR_HCNTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_HCNTH = 0x4000000;
        constexpr   int XSBB_ERR_HCNTH_OFFSET = 26;
        constexpr   int XSBB_ERR_HCNTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_WT = 0x2000000;
        constexpr   int XSBB_ERR_TMO_WT_OFFSET = 25;
        constexpr   int XSBB_ERR_TMO_WT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_RD = 0x1000000;
        constexpr   int XSBB_ERR_TMO_RD_OFFSET = 24;
        constexpr   int XSBB_ERR_TMO_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_R2R = 0x800000;
        constexpr   int XSBB_ERR_TMO_R2R_OFFSET = 23;
        constexpr   int XSBB_ERR_TMO_R2R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_ITR = 0x400000;
        constexpr   int XSBB_ERR_ITR_OFFSET = 22;
        constexpr   int XSBB_ERR_ITR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_ROV = 0x200000;
        constexpr   int XSBB_ERR_ROV_OFFSET = 21;
        constexpr   int XSBB_ERR_ROV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_STALL = 0x100000;
        constexpr   int XSBB_ERR_STALL_OFFSET = 20;
        constexpr   int XSBB_ERR_STALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_SBSM = 0x7c000;
        constexpr   int XSBB_SBSM_OFFSET = 14;
        constexpr   int XSBB_SBSM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_CMDSM = 0x3c00;
        constexpr   int XSBB_CMDSM_OFFSET = 10;
        constexpr   int XSBB_CMDSM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_BSY_SBB = 0x200;
        constexpr   int XSBB_BSY_SBB_OFFSET = 9;
        constexpr   int XSBB_BSY_SBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_R2R_WE = 0x100;
        constexpr   int XSBB_TMO_R2R_WE_OFFSET = 8;
        constexpr   int XSBB_TMO_R2R_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_R2R = 0xc0;
        constexpr   int XSBB_TMO_R2R_OFFSET = 6;
        constexpr   int XSBB_TMO_R2R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_RDAT_WE = 0x20;
        constexpr   int XSBB_TMO_RDAT_WE_OFFSET = 5;
        constexpr   int XSBB_TMO_RDAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_RDAT = 0x18;
        constexpr   int XSBB_TMO_RDAT_OFFSET = 3;
        constexpr   int XSBB_TMO_RDAT_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_WAIT_WE = 0x4;
        constexpr   int XSBB_TMO_WAIT_WE_OFFSET = 2;
        constexpr   int XSBB_TMO_WAIT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_WAIT = 0x3;
        constexpr   int XSBB_TMO_WAIT_OFFSET = 0;
        constexpr   int XSBB_TMO_WAIT_RESET = 0x1;
        // Definitions for CPI_Seg1_Page1::XSLOW
        constexpr  XDB::REG_ADDR_TYPE XSLOW = 0x128;
        constexpr   XDB::REG_MASK_TYPE XSLOW_VAL = 0xffff;
        constexpr   int XSLOW_VAL_OFFSET = 0;
        constexpr   int XSLOW_VAL_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XBCNT
        constexpr  XDB::REG_ADDR_TYPE XBCNT = 0x12c;
        constexpr   XDB::REG_MASK_TYPE XBCNT_BURST_WE = 0x20000000;
        constexpr   int XBCNT_BURST_WE_OFFSET = 29;
        constexpr   int XBCNT_BURST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_BURST = 0x10000000;
        constexpr   int XBCNT_BURST_OFFSET = 28;
        constexpr   int XBCNT_BURST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_DAT_WE = 0x1000000;
        constexpr   int XBCNT_DAT_WE_OFFSET = 24;
        constexpr   int XBCNT_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_DAT = 0xffffff;
        constexpr   int XBCNT_DAT_OFFSET = 0;
        constexpr   int XBCNT_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XSYNCEN
        constexpr  XDB::REG_ADDR_TYPE XSYNCEN = 0x130;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S8_WE = 0x80000000;
        constexpr   int XSYNCEN_S8_WE_OFFSET = 31;
        constexpr   int XSYNCEN_S8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S8 = 0x70000000;
        constexpr   int XSYNCEN_S8_OFFSET = 28;
        constexpr   int XSYNCEN_S8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S7_WE = 0x8000000;
        constexpr   int XSYNCEN_S7_WE_OFFSET = 27;
        constexpr   int XSYNCEN_S7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S7 = 0x7000000;
        constexpr   int XSYNCEN_S7_OFFSET = 24;
        constexpr   int XSYNCEN_S7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S6_WE = 0x800000;
        constexpr   int XSYNCEN_S6_WE_OFFSET = 23;
        constexpr   int XSYNCEN_S6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S6 = 0x700000;
        constexpr   int XSYNCEN_S6_OFFSET = 20;
        constexpr   int XSYNCEN_S6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S5_WE = 0x80000;
        constexpr   int XSYNCEN_S5_WE_OFFSET = 19;
        constexpr   int XSYNCEN_S5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S5 = 0x70000;
        constexpr   int XSYNCEN_S5_OFFSET = 16;
        constexpr   int XSYNCEN_S5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S4_WE = 0x8000;
        constexpr   int XSYNCEN_S4_WE_OFFSET = 15;
        constexpr   int XSYNCEN_S4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S4 = 0x7000;
        constexpr   int XSYNCEN_S4_OFFSET = 12;
        constexpr   int XSYNCEN_S4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S3_WE = 0x800;
        constexpr   int XSYNCEN_S3_WE_OFFSET = 11;
        constexpr   int XSYNCEN_S3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S3 = 0x700;
        constexpr   int XSYNCEN_S3_OFFSET = 8;
        constexpr   int XSYNCEN_S3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S2_WE = 0x80;
        constexpr   int XSYNCEN_S2_WE_OFFSET = 7;
        constexpr   int XSYNCEN_S2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S2 = 0x70;
        constexpr   int XSYNCEN_S2_OFFSET = 4;
        constexpr   int XSYNCEN_S2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1_WE = 0x8;
        constexpr   int XSYNCEN_S1_WE_OFFSET = 3;
        constexpr   int XSYNCEN_S1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1 = 0x7;
        constexpr   int XSYNCEN_S1_OFFSET = 0;
        constexpr   int XSYNCEN_S1_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAGE
        constexpr  XDB::REG_ADDR_TYPE XCAGE = 0x134;
        constexpr   XDB::REG_MASK_TYPE XCAGE_CAGE_WE = 0x400;
        constexpr   int XCAGE_CAGE_WE_OFFSET = 10;
        constexpr   int XCAGE_CAGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_CAGE = 0x300;
        constexpr   int XCAGE_CAGE_OFFSET = 8;
        constexpr   int XCAGE_CAGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_SLOT_WE = 0x20;
        constexpr   int XCAGE_SLOT_WE_OFFSET = 5;
        constexpr   int XCAGE_SLOT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_SLOT = 0x1f;
        constexpr   int XCAGE_SLOT_OFFSET = 0;
        constexpr   int XCAGE_SLOT_RESET = 0x2;
        // Definitions for CPI_Seg1_Page1::FXEVDLY
        constexpr  XDB::REG_ADDR_TYPE FXEVDLY = 0x140;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_PTR_WE = 0x100000;
        constexpr   int FXEVDLY_PTR_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_PTR = 0xc0000;
        constexpr   int FXEVDLY_PTR_OFFSET = 18;
        constexpr   int FXEVDLY_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_DLY_WE = 0x20000;
        constexpr   int FXEVDLY_DLY_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_EN = 0x10000;
        constexpr   int FXEVDLY_EN_OFFSET = 16;
        constexpr   int FXEVDLY_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_OPC = 0xf000;
        constexpr   int FXEVDLY_OPC_OFFSET = 12;
        constexpr   int FXEVDLY_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_DLY = 0xfff;
        constexpr   int FXEVDLY_DLY_OFFSET = 0;
        constexpr   int FXEVDLY_DLY_RESET = 0x0;
        // End Module CPI_Seg1_Page1
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIX");
            // Module CPI_Seg1_Page0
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
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0xb1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVGEN_DONE_WE), static_cast<unsigned int>(EVGEN_DONE),
                           "WE", static_cast<unsigned int>(EVGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVMAP_PTR_WE), static_cast<unsigned int>(0x18000000),
                           "WE", static_cast<unsigned int>(EVMAP_OPID_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(EVMAP_EV_WE), static_cast<unsigned int>(EVMAP_EV), static_cast<const char*>(0)));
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
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x8000f4ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SBUS_CTL_RST), static_cast<unsigned int>(SBUS_CTL_RST),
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
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cff7),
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
            // Module CPI_Seg1_Page1
            myRegs.add(new XDB::RegisterInfo("FXEVDLY", FXEVDLY, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FXEVDLY_PTR_WE), static_cast<unsigned int>(FXEVDLY_PTR),
                           "WE", static_cast<unsigned int>(FXEVDLY_DLY_WE), static_cast<unsigned int>(0x7fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XBCNT", XBCNT, 0, 0x31ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XBCNT_BURST_WE), static_cast<unsigned int>(XBCNT_BURST),
                           "WE", static_cast<unsigned int>(XBCNT_DAT_WE), static_cast<unsigned int>(XBCNT_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAGE", XCAGE, 0, 0x73f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAGE_CAGE_WE), static_cast<unsigned int>(XCAGE_CAGE),
                           "WE", static_cast<unsigned int>(XCAGE_SLOT_WE), static_cast<unsigned int>(XCAGE_SLOT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAL_CSR", XCAL_CSR, 0, 0x1f3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAL_CSR_ABUS_WE), static_cast<unsigned int>(XCAL_CSR_ABUS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_G_WE), static_cast<unsigned int>(XCAL_CSR_G),
                           "WE", static_cast<unsigned int>(XCAL_CSR_LS_WE), static_cast<unsigned int>(XCAL_CSR_LS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_HS_WE), static_cast<unsigned int>(XCAL_CSR_HS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_LF_WE), static_cast<unsigned int>(XCAL_CSR_LF),
                           "WE", static_cast<unsigned int>(XCAL_CSR_HF_WE), static_cast<unsigned int>(XCAL_CSR_HF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAL_STAT", XCAL_STAT, 0, 0x7fff7fff));
            myRegs.add(new XDB::RegisterInfo("XCAL_TMR", XCAL_TMR, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAL_TMR_AVAL_WE), static_cast<unsigned int>(XCAL_TMR_AVAL),
                           "WE", static_cast<unsigned int>(XCAL_TMR_CVAL_WE), static_cast<unsigned int>(XCAL_TMR_CVAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCLK2DCSYNC", XCLK2DCSYNC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XCLKDCSYNC", XCLKDCSYNC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XCSR", XCSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XMISC", XMISC, 0, 0x3cff70ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XMISC_CKR_SB2_50REF_WE), static_cast<unsigned int>(XMISC_CKR_SB2_50REF),
                           "WE", static_cast<unsigned int>(XMISC_CKR_SB1_50REF_WE), static_cast<unsigned int>(XMISC_CKR_SB1_50REF),
                           "WE", static_cast<unsigned int>(XMISC_PROGB_WE), static_cast<unsigned int>(XMISC_PROGB),
                           "WE", static_cast<unsigned int>(XMISC_JTAGSEL_WE), static_cast<unsigned int>(XMISC_JTAGSEL),
                           "WE", static_cast<unsigned int>(XMISC_JTAGEN_WE), static_cast<unsigned int>(XMISC_JTAGEN),
                           "WE", static_cast<unsigned int>(XMISC_ARST_WE), static_cast<unsigned int>(XMISC_ARST),
                           "RC", static_cast<unsigned int>(XMISC_RSTSBB), static_cast<unsigned int>(XMISC_RSTSBB),
                           "WE", static_cast<unsigned int>(XMISC_HVAUTHZD_OVR_WE), static_cast<unsigned int>(XMISC_HVAUTHZD_OVR),
                           "WE", static_cast<unsigned int>(XMISC_DUT_SITE_ON_OVR_WE), static_cast<unsigned int>(XMISC_DUT_SITE_ON_OVR),
                           "WE", static_cast<unsigned int>(XMISC_CLKON_WE), static_cast<unsigned int>(XMISC_CLKON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XSBB", XSBB, 0, 0xfff001ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(XSBB_ERR_RSTA), static_cast<unsigned int>(XSBB_ERR_RSTA),
                           "RC", static_cast<unsigned int>(XSBB_ERR_RSTB), static_cast<unsigned int>(XSBB_ERR_RSTB),
                           "RC", static_cast<unsigned int>(XSBB_ERR_BCNTL), static_cast<unsigned int>(XSBB_ERR_BCNTL),
                           "RC", static_cast<unsigned int>(XSBB_ERR_BCNTH), static_cast<unsigned int>(XSBB_ERR_BCNTH),
                           "RC", static_cast<unsigned int>(XSBB_ERR_HCNTL), static_cast<unsigned int>(XSBB_ERR_HCNTL),
                           "RC", static_cast<unsigned int>(XSBB_ERR_HCNTH), static_cast<unsigned int>(XSBB_ERR_HCNTH),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_WT), static_cast<unsigned int>(XSBB_ERR_TMO_WT),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_RD), static_cast<unsigned int>(XSBB_ERR_TMO_RD),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_R2R), static_cast<unsigned int>(XSBB_ERR_TMO_R2R),
                           "RC", static_cast<unsigned int>(XSBB_ERR_ITR), static_cast<unsigned int>(XSBB_ERR_ITR),
                           "RC", static_cast<unsigned int>(XSBB_ERR_ROV), static_cast<unsigned int>(XSBB_ERR_ROV),
                           "RC", static_cast<unsigned int>(XSBB_ERR_STALL), static_cast<unsigned int>(XSBB_ERR_STALL),
                           "WE", static_cast<unsigned int>(XSBB_TMO_R2R_WE), static_cast<unsigned int>(XSBB_TMO_R2R),
                           "WE", static_cast<unsigned int>(XSBB_TMO_RDAT_WE), static_cast<unsigned int>(XSBB_TMO_RDAT),
                           "WE", static_cast<unsigned int>(XSBB_TMO_WAIT_WE), static_cast<unsigned int>(XSBB_TMO_WAIT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XSLOW", XSLOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XSYNCEN", XSYNCEN, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XSYNCEN_S8_WE), static_cast<unsigned int>(XSYNCEN_S8),
                           "WE", static_cast<unsigned int>(XSYNCEN_S7_WE), static_cast<unsigned int>(XSYNCEN_S7),
                           "WE", static_cast<unsigned int>(XSYNCEN_S6_WE), static_cast<unsigned int>(XSYNCEN_S6),
                           "WE", static_cast<unsigned int>(XSYNCEN_S5_WE), static_cast<unsigned int>(XSYNCEN_S5),
                           "WE", static_cast<unsigned int>(XSYNCEN_S4_WE), static_cast<unsigned int>(XSYNCEN_S4),
                           "WE", static_cast<unsigned int>(XSYNCEN_S3_WE), static_cast<unsigned int>(XSYNCEN_S3),
                           "WE", static_cast<unsigned int>(XSYNCEN_S2_WE), static_cast<unsigned int>(XSYNCEN_S2),
                           "WE", static_cast<unsigned int>(XSYNCEN_S1_WE), static_cast<unsigned int>(XSYNCEN_S1), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End CPIX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
    namespace BIG {
      namespace DIGHSB { 
     // Begin Module DIGHSB
        // Definitions for DIGHSB_DIGHSB::SCB_BD_ID
        constexpr  XDB::REG_ADDR_TYPE SCB_BD_ID = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCB_BD_ID_BOARD_ID = 0xffff;
        constexpr   int SCB_BD_ID_BOARD_ID_OFFSET = 0;
        constexpr   int SCB_BD_ID_BOARD_ID_RESET = 0x3ec;
        // Definitions for DIGHSB_DIGHSB::SCB_PROM
        constexpr  XDB::REG_ADDR_TYPE SCB_PROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_FPGA_REV = 0xff00;
        constexpr   int SCB_PROM_FPGA_REV_OFFSET = 8;
        constexpr   int SCB_PROM_FPGA_REV_RESET = 0x30;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_EE_READ = 0x80;
        constexpr   int SCB_PROM_EE_READ_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_EE_WE = 0x4;
        constexpr   int SCB_PROM_EE_WE_OFFSET = 2;
        constexpr   int SCB_PROM_EE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_EE_SCL = 0x2;
        constexpr   int SCB_PROM_EE_SCL_OFFSET = 1;
        constexpr   int SCB_PROM_EE_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_EE_WRITE = 0x1;
        constexpr   int SCB_PROM_EE_WRITE_OFFSET = 0;
        constexpr   int SCB_PROM_EE_WRITE_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::SCB_BCNT_H
        constexpr  XDB::REG_ADDR_TYPE SCB_BCNT_H = 0x4;
        constexpr   XDB::REG_MASK_TYPE SCB_BCNT_H_BCNT_H = 0xff;
        constexpr   int SCB_BCNT_H_BCNT_H_OFFSET = 0;
        constexpr   int SCB_BCNT_H_BCNT_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::SCB_BCNT_L
        constexpr  XDB::REG_ADDR_TYPE SCB_BCNT_L = 0x5;
        constexpr   XDB::REG_MASK_TYPE SCB_BCNT_L_BCNT_L = 0xffff;
        constexpr   int SCB_BCNT_L_BCNT_L_OFFSET = 0;
        constexpr   int SCB_BCNT_L_BCNT_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DCM_REGTST
        constexpr  XDB::REG_ADDR_TYPE DCM_REGTST = 0x20;
        constexpr   XDB::REG_MASK_TYPE DCM_REGTST_DATA = 0xffff;
        constexpr   int DCM_REGTST_DATA_OFFSET = 0;
        constexpr   int DCM_REGTST_DATA_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DCM_STAT
        constexpr  XDB::REG_ADDR_TYPE DCM_STAT = 0x21;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_CH2_MEM_INIT_DONE = 0x80;
        constexpr   int DCM_STAT_CH2_MEM_INIT_DONE_OFFSET = 7;
        constexpr   int DCM_STAT_CH2_MEM_INIT_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_CH1_MEM_INIT_DONE = 0x40;
        constexpr   int DCM_STAT_CH1_MEM_INIT_DONE_OFFSET = 6;
        constexpr   int DCM_STAT_CH1_MEM_INIT_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_DUT_SITE_ON = 0x20;
        constexpr   int DCM_STAT_DUT_SITE_ON_OFFSET = 5;
        constexpr   int DCM_STAT_DUT_SITE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_REF_IDY_RDY = 0x10;
        constexpr   int DCM_STAT_REF_IDY_RDY_OFFSET = 4;
        constexpr   int DCM_STAT_REF_IDY_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_REF_DCM = 0x8;
        constexpr   int DCM_STAT_REF_DCM_OFFSET = 3;
        constexpr   int DCM_STAT_REF_DCM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_MEM_DCM_90 = 0x4;
        constexpr   int DCM_STAT_MEM_DCM_90_OFFSET = 2;
        constexpr   int DCM_STAT_MEM_DCM_90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_MEM_DCM_X2 = 0x2;
        constexpr   int DCM_STAT_MEM_DCM_X2_OFFSET = 1;
        constexpr   int DCM_STAT_MEM_DCM_X2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_LCB_DCM = 0x1;
        constexpr   int DCM_STAT_LCB_DCM_OFFSET = 0;
        constexpr   int DCM_STAT_LCB_DCM_RESET = 0x1;
        // Definitions for DIGHSB_DIGHSB::DCM_CLKENA
        constexpr  XDB::REG_ADDR_TYPE DCM_CLKENA = 0x22;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_DSP_CLK_CH2_DISABLE = 0x8;
        constexpr   int DCM_CLKENA_DSP_CLK_CH2_DISABLE_OFFSET = 3;
        constexpr   int DCM_CLKENA_DSP_CLK_CH2_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_DSP_CLK_ENA = 0x4;
        constexpr   int DCM_CLKENA_DSP_CLK_ENA_OFFSET = 2;
        constexpr   int DCM_CLKENA_DSP_CLK_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_MEM_CLK_ENA = 0x2;
        constexpr   int DCM_CLKENA_MEM_CLK_ENA_OFFSET = 1;
        constexpr   int DCM_CLKENA_MEM_CLK_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_LCB_CLK_ENA = 0x1;
        constexpr   int DCM_CLKENA_LCB_CLK_ENA_OFFSET = 0;
        constexpr   int DCM_CLKENA_LCB_CLK_ENA_RESET = 0x1;
        // Definitions for DIGHSB_DIGHSB::QK_RDBCK
        constexpr  XDB::REG_ADDR_TYPE QK_RDBCK = 0x24;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK1_DAT = 0x8000;
        constexpr   int QK_RDBCK_CH1_QK1_DAT_OFFSET = 15;
        constexpr   int QK_RDBCK_CH1_QK1_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK1_EN_TRG = 0x4000;
        constexpr   int QK_RDBCK_CH1_QK1_EN_TRG_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK1_INC_SEL = 0x2000;
        constexpr   int QK_RDBCK_CH1_QK1_INC_SEL_OFFSET = 13;
        constexpr   int QK_RDBCK_CH1_QK1_INC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK1_RST_TRG = 0x1000;
        constexpr   int QK_RDBCK_CH1_QK1_RST_TRG_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK0_DAT = 0x800;
        constexpr   int QK_RDBCK_CH1_QK0_DAT_OFFSET = 11;
        constexpr   int QK_RDBCK_CH1_QK0_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK0_EN_TRG = 0x400;
        constexpr   int QK_RDBCK_CH1_QK0_EN_TRG_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK0_INC_SEL = 0x200;
        constexpr   int QK_RDBCK_CH1_QK0_INC_SEL_OFFSET = 9;
        constexpr   int QK_RDBCK_CH1_QK0_INC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK0_RST_TRG = 0x100;
        constexpr   int QK_RDBCK_CH1_QK0_RST_TRG_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK1_DAT = 0x80;
        constexpr   int QK_RDBCK_CH2_QK1_DAT_OFFSET = 7;
        constexpr   int QK_RDBCK_CH2_QK1_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK1_EN_TRG = 0x40;
        constexpr   int QK_RDBCK_CH2_QK1_EN_TRG_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK1_INC_SEL = 0x20;
        constexpr   int QK_RDBCK_CH2_QK1_INC_SEL_OFFSET = 5;
        constexpr   int QK_RDBCK_CH2_QK1_INC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK1_RST_TRG = 0x10;
        constexpr   int QK_RDBCK_CH2_QK1_RST_TRG_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK0_DAT = 0x8;
        constexpr   int QK_RDBCK_CH2_QK0_DAT_OFFSET = 3;
        constexpr   int QK_RDBCK_CH2_QK0_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK0_EN_TRG = 0x4;
        constexpr   int QK_RDBCK_CH2_QK0_EN_TRG_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK0_INC_SEL = 0x2;
        constexpr   int QK_RDBCK_CH2_QK0_INC_SEL_OFFSET = 1;
        constexpr   int QK_RDBCK_CH2_QK0_INC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK0_RST_TRG = 0x1;
        constexpr   int QK_RDBCK_CH2_QK0_RST_TRG_OFFSET = 0;
        constexpr   int QK_RDBCK_CH2_QK0_RST_TRG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_QK_OVRRIDE
        constexpr  XDB::REG_ADDR_TYPE CH1_QK_OVRRIDE = 0x26;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_OVRRIDE_MEMDMA = 0x8000;
        constexpr   int CH1_QK_OVRRIDE_CH1_OVRRIDE_MEMDMA_OFFSET = 15;
        constexpr   int CH1_QK_OVRRIDE_CH1_OVRRIDE_MEMDMA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_QK1_LOAD_TRG = 0x4000;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK1_LOAD_TRG_OFFSET = 14;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK1_LOAD_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_QK1_CNT = 0x3f00;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK1_CNT_OFFSET = 8;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK1_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_EDGE_DETECTED = 0x80;
        constexpr   int CH1_QK_OVRRIDE_CH1_EDGE_DETECTED_OFFSET = 7;
        constexpr   int CH1_QK_OVRRIDE_CH1_EDGE_DETECTED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_QK0_LOADP_TRG = 0x40;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK0_LOADP_TRG_OFFSET = 6;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK0_LOADP_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_QK0_CNT = 0x3f;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK0_CNT_OFFSET = 0;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK0_CNT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_QK_OVRRIDE
        constexpr  XDB::REG_ADDR_TYPE CH2_QK_OVRRIDE = 0x27;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_OVRRIDE_MEMDMA = 0x8000;
        constexpr   int CH2_QK_OVRRIDE_CH2_OVRRIDE_MEMDMA_OFFSET = 15;
        constexpr   int CH2_QK_OVRRIDE_CH2_OVRRIDE_MEMDMA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_QK1_LOAD_TRG = 0x4000;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK1_LOAD_TRG_OFFSET = 14;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK1_LOAD_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_QK1_CNT = 0x3f00;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK1_CNT_OFFSET = 8;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK1_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_EDGE_DETECTED = 0x80;
        constexpr   int CH2_QK_OVRRIDE_CH2_EDGE_DETECTED_OFFSET = 7;
        constexpr   int CH2_QK_OVRRIDE_CH2_EDGE_DETECTED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_QK0_LOADP_TRG = 0x40;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK0_LOADP_TRG_OFFSET = 6;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK0_LOADP_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_QK0_CNT = 0x3f;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK0_CNT_OFFSET = 0;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK0_CNT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::SYN_INT_RCV
        constexpr  XDB::REG_ADDR_TYPE SYN_INT_RCV = 0x60;
        constexpr   XDB::REG_MASK_TYPE SYN_INT_RCV_SEL = 0xff;
        constexpr   int SYN_INT_RCV_SEL_OFFSET = 0;
        constexpr   int SYN_INT_RCV_SEL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::SYN_EXT_RCV
        constexpr  XDB::REG_ADDR_TYPE SYN_EXT_RCV = 0x62;
        constexpr   XDB::REG_MASK_TYPE SYN_EXT_RCV_SEL = 0xff;
        constexpr   int SYN_EXT_RCV_SEL_OFFSET = 0;
        constexpr   int SYN_EXT_RCV_SEL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_DAT1
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_DAT1 = 0x80;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_DAT1_DAT1 = 0xffff;
        constexpr   int DIV_DDS_DAT1_DAT1_OFFSET = 0;
        constexpr   int DIV_DDS_DAT1_DAT1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_DAT2
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_DAT2 = 0x81;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_DAT2_DAT2 = 0xffff;
        constexpr   int DIV_DDS_DAT2_DAT2_OFFSET = 0;
        constexpr   int DIV_DDS_DAT2_DAT2_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_DAT3
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_DAT3 = 0x82;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_DAT3_DAT3 = 0xffff;
        constexpr   int DIV_DDS_DAT3_DAT3_OFFSET = 0;
        constexpr   int DIV_DDS_DAT3_DAT3_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_DAT4
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_DAT4 = 0x83;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_DAT4_DAT4 = 0xffff;
        constexpr   int DIV_DDS_DAT4_DAT4_OFFSET = 0;
        constexpr   int DIV_DDS_DAT4_DAT4_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_INST = 0x84;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_INST_RWN = 0x80;
        constexpr   int DIV_DDS_INST_RWN_OFFSET = 7;
        constexpr   int DIV_DDS_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_INST_INST_REG = 0x1f;
        constexpr   int DIV_DDS_INST_INST_REG_OFFSET = 0;
        constexpr   int DIV_DDS_INST_INST_REG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_STAT = 0x85;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_STAT_STAT = 0x1;
        constexpr   int DIV_DDS_STAT_STAT_OFFSET = 0;
        constexpr   int DIV_DDS_STAT_STAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_CTRL = 0x86;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_CTRL_OUTEN = 0x8;
        constexpr   int DIV_DDS_CTRL_OUTEN_OFFSET = 3;
        constexpr   int DIV_DDS_CTRL_OUTEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_CTRL_PS = 0x7;
        constexpr   int DIV_DDS_CTRL_PS_OFFSET = 0;
        constexpr   int DIV_DDS_CTRL_PS_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_IORST = 0x87;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_IORST_IORST = 0x1;
        constexpr   int DIV_DDS_IORST_IORST_OFFSET = 0;
        constexpr   int DIV_DDS_IORST_IORST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_IOUPD
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_IOUPD = 0x88;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_IOUPD_IOUPD = 0x1;
        constexpr   int DIV_DDS_IOUPD_IOUPD_OFFSET = 0;
        constexpr   int DIV_DDS_IOUPD_IOUPD_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_DAT1
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_DAT1 = 0xa0;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_DAT1_DAT1 = 0xffff;
        constexpr   int FR_DDS_DAT1_DAT1_OFFSET = 0;
        constexpr   int FR_DDS_DAT1_DAT1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_DAT2
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_DAT2 = 0xa1;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_DAT2_DAT2 = 0xffff;
        constexpr   int FR_DDS_DAT2_DAT2_OFFSET = 0;
        constexpr   int FR_DDS_DAT2_DAT2_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_DAT3
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_DAT3 = 0xa2;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_DAT3_DAT3 = 0xffff;
        constexpr   int FR_DDS_DAT3_DAT3_OFFSET = 0;
        constexpr   int FR_DDS_DAT3_DAT3_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_DAT4
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_DAT4 = 0xa3;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_DAT4_DAT4 = 0xffff;
        constexpr   int FR_DDS_DAT4_DAT4_OFFSET = 0;
        constexpr   int FR_DDS_DAT4_DAT4_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_INST = 0xa4;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_INST_INST_RWN = 0x80;
        constexpr   int FR_DDS_INST_INST_RWN_OFFSET = 7;
        constexpr   int FR_DDS_INST_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_INST_INST_REG = 0x1f;
        constexpr   int FR_DDS_INST_INST_REG_OFFSET = 0;
        constexpr   int FR_DDS_INST_INST_REG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_STAT = 0xa5;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_STAT_STAT = 0x1;
        constexpr   int FR_DDS_STAT_STAT_OFFSET = 0;
        constexpr   int FR_DDS_STAT_STAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_CTRL = 0xa6;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_CTRL_OUTEN = 0x8;
        constexpr   int FR_DDS_CTRL_OUTEN_OFFSET = 3;
        constexpr   int FR_DDS_CTRL_OUTEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_CTRL_PS = 0x7;
        constexpr   int FR_DDS_CTRL_PS_OFFSET = 0;
        constexpr   int FR_DDS_CTRL_PS_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_IORST = 0xa7;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_IORST_IORST = 0x1;
        constexpr   int FR_DDS_IORST_IORST_OFFSET = 0;
        constexpr   int FR_DDS_IORST_IORST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_IOUPD
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_IOUPD = 0xa8;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_IOUPD_IOUPD = 0x1;
        constexpr   int FR_DDS_IOUPD_IOUPD_OFFSET = 0;
        constexpr   int FR_DDS_IOUPD_IOUPD_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CPLD1_STAT
        constexpr  XDB::REG_ADDR_TYPE CPLD1_STAT = 0xc0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_STAT_CPLD1_STAT = 0x1;
        constexpr   int CPLD1_STAT_CPLD1_STAT_OFFSET = 0;
        constexpr   int CPLD1_STAT_CPLD1_STAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DUT_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_DUT_RLY = 0xc1;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_MTRX_N = 0x80;
        constexpr   int CH1_DUT_RLY_CON_MTRX_N_OFFSET = 7;
        constexpr   int CH1_DUT_RLY_CON_MTRX_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_MTRX_P = 0x40;
        constexpr   int CH1_DUT_RLY_CON_MTRX_P_OFFSET = 6;
        constexpr   int CH1_DUT_RLY_CON_MTRX_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_REF_B = 0x20;
        constexpr   int CH1_DUT_RLY_CON_REF_B_OFFSET = 5;
        constexpr   int CH1_DUT_RLY_CON_REF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_B_N = 0x10;
        constexpr   int CH1_DUT_RLY_CON_B_N_OFFSET = 4;
        constexpr   int CH1_DUT_RLY_CON_B_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_B_P = 0x8;
        constexpr   int CH1_DUT_RLY_CON_B_P_OFFSET = 3;
        constexpr   int CH1_DUT_RLY_CON_B_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_REF_A = 0x4;
        constexpr   int CH1_DUT_RLY_CON_REF_A_OFFSET = 2;
        constexpr   int CH1_DUT_RLY_CON_REF_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_A_N = 0x2;
        constexpr   int CH1_DUT_RLY_CON_A_N_OFFSET = 1;
        constexpr   int CH1_DUT_RLY_CON_A_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_A_P = 0x1;
        constexpr   int CH1_DUT_RLY_CON_A_P_OFFSET = 0;
        constexpr   int CH1_DUT_RLY_CON_A_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_ABUS_CAL_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_ABUS_CAL_RLY = 0xc2;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_CAL_FL_N = 0x10;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FL_N_OFFSET = 4;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_CAL_FH_L = 0x8;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FH_L_OFFSET = 3;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_CAL_FH_P = 0x4;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FH_P_OFFSET = 2;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FH_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_ANALOG3_N = 0x2;
        constexpr   int CH1_ABUS_CAL_RLY_CON_ANALOG3_N_OFFSET = 1;
        constexpr   int CH1_ABUS_CAL_RLY_CON_ANALOG3_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_ANALOG1_P = 0x1;
        constexpr   int CH1_ABUS_CAL_RLY_CON_ANALOG1_P_OFFSET = 0;
        constexpr   int CH1_ABUS_CAL_RLY_CON_ANALOG1_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEAS_OFFSET_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_MEAS_OFFSET_RLY = 0xc3;
        constexpr   XDB::REG_MASK_TYPE CH1_MEAS_OFFSET_RLY_SEL_LOC_GND_REF = 0x8;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_LOC_GND_REF_OFFSET = 3;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_LOC_GND_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEAS_OFFSET_RLY_SEL_ANALOG1_REF = 0x4;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_ANALOG1_REF_OFFSET = 2;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_ANALOG1_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF = 0x2;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF_OFFSET = 1;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEAS_OFFSET_RLY_SEL_INT_OFS_REF = 0x1;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_INT_OFS_REF_OFFSET = 0;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_INT_OFS_REF_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_ATTEN_3A_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_ATTEN_3A_RLY = 0xc5;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_BYP_N = 0x20;
        constexpr   int CH1_ATTEN_3A_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH1_ATTEN_3A_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_BYP_P = 0x10;
        constexpr   int CH1_ATTEN_3A_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH1_ATTEN_3A_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH1_ATTEN_3A_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH1_ATTEN_3A_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH1_ATTEN_3A_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH1_ATTEN_3A_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH1_ATTEN_3A_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH1_ATTEN_3A_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH1_ATTEN_3A_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH1_ATTEN_3A_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_ATTEN_3B_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_ATTEN_3B_RLY = 0xc6;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_BYP_N = 0x20;
        constexpr   int CH1_ATTEN_3B_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH1_ATTEN_3B_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_BYP_P = 0x10;
        constexpr   int CH1_ATTEN_3B_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH1_ATTEN_3B_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH1_ATTEN_3B_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH1_ATTEN_3B_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH1_ATTEN_3B_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH1_ATTEN_3B_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH1_ATTEN_3B_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH1_ATTEN_3B_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH1_ATTEN_3B_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH1_ATTEN_3B_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_ATTEN_6C_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_ATTEN_6C_RLY = 0xc7;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_BYP_N = 0x20;
        constexpr   int CH1_ATTEN_6C_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH1_ATTEN_6C_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_BYP_P = 0x10;
        constexpr   int CH1_ATTEN_6C_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH1_ATTEN_6C_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH1_ATTEN_6C_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH1_ATTEN_6C_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH1_ATTEN_6C_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH1_ATTEN_6C_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH1_ATTEN_6C_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH1_ATTEN_6C_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH1_ATTEN_6C_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH1_ATTEN_6C_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_BYPASS_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_BYPASS_RLY = 0xc8;
        constexpr   XDB::REG_MASK_TYPE CH1_BYPASS_RLY_CON_BYP_INPUT_N = 0x8;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_INPUT_N_OFFSET = 3;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_BYPASS_RLY_CON_BYP_INPUT_P = 0x4;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_INPUT_P_OFFSET = 2;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_INPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_BYPASS_RLY_CON_BYP_OUTPUT_N = 0x2;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_OUTPUT_N_OFFSET = 1;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_BYPASS_RLY_CON_BYP_OUTPUT_P = 0x1;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_OUTPUT_P_OFFSET = 0;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_OUTPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_GAIN_IN_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_GAIN_IN_RLY = 0xc9;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X16N = 0x800;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X16N_OFFSET = 11;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X16P = 0x400;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X16P_OFFSET = 10;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X16N = 0x200;
        constexpr   int CH1_GAIN_IN_RLY_CON_X16N_OFFSET = 9;
        constexpr   int CH1_GAIN_IN_RLY_CON_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X16P = 0x100;
        constexpr   int CH1_GAIN_IN_RLY_CON_X16P_OFFSET = 8;
        constexpr   int CH1_GAIN_IN_RLY_CON_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X4N = 0x80;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X4N_OFFSET = 7;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X4P = 0x40;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X4P_OFFSET = 6;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X4N = 0x20;
        constexpr   int CH1_GAIN_IN_RLY_CON_X4N_OFFSET = 5;
        constexpr   int CH1_GAIN_IN_RLY_CON_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X4P = 0x10;
        constexpr   int CH1_GAIN_IN_RLY_CON_X4P_OFFSET = 4;
        constexpr   int CH1_GAIN_IN_RLY_CON_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X1N = 0x8;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X1N_OFFSET = 3;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X1P = 0x4;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X1P_OFFSET = 2;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X1P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X1N = 0x2;
        constexpr   int CH1_GAIN_IN_RLY_CON_X1N_OFFSET = 1;
        constexpr   int CH1_GAIN_IN_RLY_CON_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X1P = 0x1;
        constexpr   int CH1_GAIN_IN_RLY_CON_X1P_OFFSET = 0;
        constexpr   int CH1_GAIN_IN_RLY_CON_X1P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_SENSE_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_SENSE_RLY = 0xca;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_CAL_LO_GND = 0x10;
        constexpr   int CH1_SENSE_RLY_CON_CAL_LO_GND_OFFSET = 4;
        constexpr   int CH1_SENSE_RLY_CON_CAL_LO_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_CAL_LO_FS = 0x8;
        constexpr   int CH1_SENSE_RLY_CON_CAL_LO_FS_OFFSET = 3;
        constexpr   int CH1_SENSE_RLY_CON_CAL_LO_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_CAL_HI_FS = 0x4;
        constexpr   int CH1_SENSE_RLY_CON_CAL_HI_FS_OFFSET = 2;
        constexpr   int CH1_SENSE_RLY_CON_CAL_HI_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_A4A3 = 0x2;
        constexpr   int CH1_SENSE_RLY_CON_A4A3_OFFSET = 1;
        constexpr   int CH1_SENSE_RLY_CON_A4A3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_A2A1 = 0x1;
        constexpr   int CH1_SENSE_RLY_CON_A2A1_OFFSET = 0;
        constexpr   int CH1_SENSE_RLY_CON_A2A1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_COMP_POS_DAC
        constexpr  XDB::REG_ADDR_TYPE CH1_COMP_POS_DAC = 0xcb;
        constexpr   XDB::REG_MASK_TYPE CH1_COMP_POS_DAC_DAC_VAL = 0xffff;
        constexpr   int CH1_COMP_POS_DAC_DAC_VAL_OFFSET = 0;
        constexpr   int CH1_COMP_POS_DAC_DAC_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_COMP_NEG_DAC
        constexpr  XDB::REG_ADDR_TYPE CH1_COMP_NEG_DAC = 0xcc;
        constexpr   XDB::REG_MASK_TYPE CH1_COMP_NEG_DAC_DAC_VAL = 0xffff;
        constexpr   int CH1_COMP_NEG_DAC_DAC_VAL_OFFSET = 0;
        constexpr   int CH1_COMP_NEG_DAC_DAC_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CPLD1_FW_VER
        constexpr  XDB::REG_ADDR_TYPE CPLD1_FW_VER = 0xcf;
        constexpr   XDB::REG_MASK_TYPE CPLD1_FW_VER_RD_FW_VERSION = 0xff;
        constexpr   int CPLD1_FW_VER_RD_FW_VERSION_OFFSET = 0;
        // Definitions for DIGHSB_DIGHSB::CH2_DUT_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_DUT_RLY = 0xd1;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_MTRX_N = 0x80;
        constexpr   int CH2_DUT_RLY_CON_MTRX_N_OFFSET = 7;
        constexpr   int CH2_DUT_RLY_CON_MTRX_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_MTRX_P = 0x40;
        constexpr   int CH2_DUT_RLY_CON_MTRX_P_OFFSET = 6;
        constexpr   int CH2_DUT_RLY_CON_MTRX_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_REF_B = 0x20;
        constexpr   int CH2_DUT_RLY_CON_REF_B_OFFSET = 5;
        constexpr   int CH2_DUT_RLY_CON_REF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_B_N = 0x10;
        constexpr   int CH2_DUT_RLY_CON_B_N_OFFSET = 4;
        constexpr   int CH2_DUT_RLY_CON_B_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_B_P = 0x8;
        constexpr   int CH2_DUT_RLY_CON_B_P_OFFSET = 3;
        constexpr   int CH2_DUT_RLY_CON_B_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_REF_A = 0x4;
        constexpr   int CH2_DUT_RLY_CON_REF_A_OFFSET = 2;
        constexpr   int CH2_DUT_RLY_CON_REF_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_A_N = 0x2;
        constexpr   int CH2_DUT_RLY_CON_A_N_OFFSET = 1;
        constexpr   int CH2_DUT_RLY_CON_A_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_A_P = 0x1;
        constexpr   int CH2_DUT_RLY_CON_A_P_OFFSET = 0;
        constexpr   int CH2_DUT_RLY_CON_A_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_ABUS_CAL_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_ABUS_CAL_RLY = 0xd2;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_CAL_FL_N = 0x10;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FL_N_OFFSET = 4;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_CAL_FH_N = 0x8;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FH_N_OFFSET = 3;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FH_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_CAL_FH_P = 0x4;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FH_P_OFFSET = 2;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FH_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_ANALOG3_N = 0x2;
        constexpr   int CH2_ABUS_CAL_RLY_CON_ANALOG3_N_OFFSET = 1;
        constexpr   int CH2_ABUS_CAL_RLY_CON_ANALOG3_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_ANALOG1_P = 0x1;
        constexpr   int CH2_ABUS_CAL_RLY_CON_ANALOG1_P_OFFSET = 0;
        constexpr   int CH2_ABUS_CAL_RLY_CON_ANALOG1_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEAS_OFFSET_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_MEAS_OFFSET_RLY = 0xd3;
        constexpr   XDB::REG_MASK_TYPE CH2_MEAS_OFFSET_RLY_SEL_LOC_GND_REF = 0x8;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_LOC_GND_REF_OFFSET = 3;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_LOC_GND_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEAS_OFFSET_RLY_SEL_ANALOG1_REF = 0x4;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_ANALOG1_REF_OFFSET = 2;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_ANALOG1_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF = 0x2;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF_OFFSET = 1;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEAS_OFFSET_RLY_SEL_INT_OFS_REF = 0x1;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_INT_OFS_REF_OFFSET = 0;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_INT_OFS_REF_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_ATTEN_3A_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_ATTEN_3A_RLY = 0xd5;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_BYP_N = 0x20;
        constexpr   int CH2_ATTEN_3A_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH2_ATTEN_3A_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_BYP_P = 0x10;
        constexpr   int CH2_ATTEN_3A_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH2_ATTEN_3A_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH2_ATTEN_3A_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH2_ATTEN_3A_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH2_ATTEN_3A_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH2_ATTEN_3A_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH2_ATTEN_3A_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH2_ATTEN_3A_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH2_ATTEN_3A_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH2_ATTEN_3A_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_ATTEN_3B_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_ATTEN_3B_RLY = 0xd6;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_BYP_N = 0x20;
        constexpr   int CH2_ATTEN_3B_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH2_ATTEN_3B_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_BYP_P = 0x10;
        constexpr   int CH2_ATTEN_3B_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH2_ATTEN_3B_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH2_ATTEN_3B_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH2_ATTEN_3B_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH2_ATTEN_3B_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH2_ATTEN_3B_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH2_ATTEN_3B_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH2_ATTEN_3B_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH2_ATTEN_3B_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH2_ATTEN_3B_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_ATTEN_6C_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_ATTEN_6C_RLY = 0xd7;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_BYP_N = 0x20;
        constexpr   int CH2_ATTEN_6C_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH2_ATTEN_6C_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_BYP_P = 0x10;
        constexpr   int CH2_ATTEN_6C_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH2_ATTEN_6C_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH2_ATTEN_6C_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH2_ATTEN_6C_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH2_ATTEN_6C_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH2_ATTEN_6C_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH2_ATTEN_6C_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH2_ATTEN_6C_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH2_ATTEN_6C_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH2_ATTEN_6C_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_BYPASS_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_BYPASS_RLY = 0xd8;
        constexpr   XDB::REG_MASK_TYPE CH2_BYPASS_RLY_CON_BYP_INPUT_N = 0x8;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_INPUT_N_OFFSET = 3;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_BYPASS_RLY_CON_BYP_INPUT_P = 0x4;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_INPUT_P_OFFSET = 2;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_INPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_BYPASS_RLY_CON_BYP_OUTPUT_N = 0x2;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_OUTPUT_N_OFFSET = 1;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_BYPASS_RLY_CON_BYP_OUTPUT_P = 0x1;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_OUTPUT_P_OFFSET = 0;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_OUTPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_GAIN_IN_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_GAIN_IN_RLY = 0xd9;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X16N = 0x800;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X16N_OFFSET = 11;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X16P = 0x400;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X16P_OFFSET = 10;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X16N = 0x200;
        constexpr   int CH2_GAIN_IN_RLY_CON_X16N_OFFSET = 9;
        constexpr   int CH2_GAIN_IN_RLY_CON_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X16P = 0x100;
        constexpr   int CH2_GAIN_IN_RLY_CON_X16P_OFFSET = 8;
        constexpr   int CH2_GAIN_IN_RLY_CON_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X4N = 0x80;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X4N_OFFSET = 7;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X4P = 0x40;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X4P_OFFSET = 6;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X4N = 0x20;
        constexpr   int CH2_GAIN_IN_RLY_CON_X4N_OFFSET = 5;
        constexpr   int CH2_GAIN_IN_RLY_CON_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X4P = 0x10;
        constexpr   int CH2_GAIN_IN_RLY_CON_X4P_OFFSET = 4;
        constexpr   int CH2_GAIN_IN_RLY_CON_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X1N = 0x8;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X1N_OFFSET = 3;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X1P = 0x4;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X1P_OFFSET = 2;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X1P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X1N = 0x2;
        constexpr   int CH2_GAIN_IN_RLY_CON_X1N_OFFSET = 1;
        constexpr   int CH2_GAIN_IN_RLY_CON_X1N_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_AC_SENSE_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_AC_SENSE_RLY = 0xda;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_CAL_LO_GND = 0x10;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_LO_GND_OFFSET = 4;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_LO_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_CAL_LO_FS = 0x8;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_LO_FS_OFFSET = 3;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_LO_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_CAL_HI_FS = 0x4;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_HI_FS_OFFSET = 2;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_HI_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_A4A3 = 0x2;
        constexpr   int CH2_AC_SENSE_RLY_CON_A4A3_OFFSET = 1;
        constexpr   int CH2_AC_SENSE_RLY_CON_A4A3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_A2A1 = 0x1;
        constexpr   int CH2_AC_SENSE_RLY_CON_A2A1_OFFSET = 0;
        constexpr   int CH2_AC_SENSE_RLY_CON_A2A1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_COMP_POS_DAC
        constexpr  XDB::REG_ADDR_TYPE CH2_COMP_POS_DAC = 0xdb;
        constexpr   XDB::REG_MASK_TYPE CH2_COMP_POS_DAC_DAC_VAL = 0xffff;
        constexpr   int CH2_COMP_POS_DAC_DAC_VAL_OFFSET = 0;
        constexpr   int CH2_COMP_POS_DAC_DAC_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_COMP_NEG_DAC
        constexpr  XDB::REG_ADDR_TYPE CH2_COMP_NEG_DAC = 0xdc;
        constexpr   XDB::REG_MASK_TYPE CH2_COMP_NEG_DAC_DAC_VAL = 0xffff;
        constexpr   int CH2_COMP_NEG_DAC_DAC_VAL_OFFSET = 0;
        constexpr   int CH2_COMP_NEG_DAC_DAC_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CPLD2_STAT
        constexpr  XDB::REG_ADDR_TYPE CPLD2_STAT = 0xe0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_STAT_STAT = 0x1;
        constexpr   int CPLD2_STAT_STAT_OFFSET = 0;
        constexpr   int CPLD2_STAT_STAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_GAIN_OUT_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_GAIN_OUT_RLY = 0xe1;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X16N = 0x20;
        constexpr   int CH1_GAIN_OUT_RLY_X16N_OFFSET = 5;
        constexpr   int CH1_GAIN_OUT_RLY_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X16P = 0x10;
        constexpr   int CH1_GAIN_OUT_RLY_X16P_OFFSET = 4;
        constexpr   int CH1_GAIN_OUT_RLY_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X4N = 0x8;
        constexpr   int CH1_GAIN_OUT_RLY_X4N_OFFSET = 3;
        constexpr   int CH1_GAIN_OUT_RLY_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X4P = 0x4;
        constexpr   int CH1_GAIN_OUT_RLY_X4P_OFFSET = 2;
        constexpr   int CH1_GAIN_OUT_RLY_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X1N = 0x2;
        constexpr   int CH1_GAIN_OUT_RLY_X1N_OFFSET = 1;
        constexpr   int CH1_GAIN_OUT_RLY_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X1P = 0x1;
        constexpr   int CH1_GAIN_OUT_RLY_X1P_OFFSET = 0;
        constexpr   int CH1_GAIN_OUT_RLY_X1P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_FILTER_IN_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_FILTER_IN_RLY = 0xe2;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_OUT2FIL_N = 0x200;
        constexpr   int CH1_FILTER_IN_RLY_OUT2FIL_N_OFFSET = 9;
        constexpr   int CH1_FILTER_IN_RLY_OUT2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_OUT2FIL_P = 0x100;
        constexpr   int CH1_FILTER_IN_RLY_OUT2FIL_P_OFFSET = 8;
        constexpr   int CH1_FILTER_IN_RLY_OUT2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_CALIN2FIL_N = 0x80;
        constexpr   int CH1_FILTER_IN_RLY_CALIN2FIL_N_OFFSET = 7;
        constexpr   int CH1_FILTER_IN_RLY_CALIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_CALIN2FIL_P = 0x40;
        constexpr   int CH1_FILTER_IN_RLY_CALIN2FIL_P_OFFSET = 6;
        constexpr   int CH1_FILTER_IN_RLY_CALIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_SYSIN2FIL_N = 0x20;
        constexpr   int CH1_FILTER_IN_RLY_SYSIN2FIL_N_OFFSET = 5;
        constexpr   int CH1_FILTER_IN_RLY_SYSIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_SYSIN2FIL_P = 0x10;
        constexpr   int CH1_FILTER_IN_RLY_SYSIN2FIL_P_OFFSET = 4;
        constexpr   int CH1_FILTER_IN_RLY_SYSIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_USERIN2FIL_N = 0x8;
        constexpr   int CH1_FILTER_IN_RLY_USERIN2FIL_N_OFFSET = 3;
        constexpr   int CH1_FILTER_IN_RLY_USERIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_USERIN2FIL_P = 0x4;
        constexpr   int CH1_FILTER_IN_RLY_USERIN2FIL_P_OFFSET = 2;
        constexpr   int CH1_FILTER_IN_RLY_USERIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_DIFAMP2FIL_N = 0x2;
        constexpr   int CH1_FILTER_IN_RLY_DIFAMP2FIL_N_OFFSET = 1;
        constexpr   int CH1_FILTER_IN_RLY_DIFAMP2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_DIFAMP2FIL_P = 0x1;
        constexpr   int CH1_FILTER_IN_RLY_DIFAMP2FIL_P_OFFSET = 0;
        constexpr   int CH1_FILTER_IN_RLY_DIFAMP2FIL_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_FILTER_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_FILTER_RLY = 0xe3;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_BYP_N = 0x8000;
        constexpr   int CH1_FILTER_RLY_OUTPUT_BYP_N_OFFSET = 15;
        constexpr   int CH1_FILTER_RLY_OUTPUT_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_BYP_N = 0x4000;
        constexpr   int CH1_FILTER_RLY_INPUT_BYP_N_OFFSET = 14;
        constexpr   int CH1_FILTER_RLY_INPUT_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_BYP_P = 0x2000;
        constexpr   int CH1_FILTER_RLY_OUTPUT_BYP_P_OFFSET = 13;
        constexpr   int CH1_FILTER_RLY_OUTPUT_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_BYP_P = 0x1000;
        constexpr   int CH1_FILTER_RLY_INPUT_BYP_P_OFFSET = 12;
        constexpr   int CH1_FILTER_RLY_INPUT_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_40M_N = 0x800;
        constexpr   int CH1_FILTER_RLY_OUTPUT_40M_N_OFFSET = 11;
        constexpr   int CH1_FILTER_RLY_OUTPUT_40M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_40M_N = 0x400;
        constexpr   int CH1_FILTER_RLY_INPUT_40M_N_OFFSET = 10;
        constexpr   int CH1_FILTER_RLY_INPUT_40M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_40M_P = 0x200;
        constexpr   int CH1_FILTER_RLY_OUTPUT_40M_P_OFFSET = 9;
        constexpr   int CH1_FILTER_RLY_OUTPUT_40M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_40M_P = 0x100;
        constexpr   int CH1_FILTER_RLY_INPUT_40M_P_OFFSET = 8;
        constexpr   int CH1_FILTER_RLY_INPUT_40M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_28M_N = 0x80;
        constexpr   int CH1_FILTER_RLY_OUTPUT_28M_N_OFFSET = 7;
        constexpr   int CH1_FILTER_RLY_OUTPUT_28M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_28M_N = 0x40;
        constexpr   int CH1_FILTER_RLY_INPUT_28M_N_OFFSET = 6;
        constexpr   int CH1_FILTER_RLY_INPUT_28M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_28M_P = 0x20;
        constexpr   int CH1_FILTER_RLY_OUTPUT_28M_P_OFFSET = 5;
        constexpr   int CH1_FILTER_RLY_OUTPUT_28M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_28M_P = 0x10;
        constexpr   int CH1_FILTER_RLY_INPUT_28M_P_OFFSET = 4;
        constexpr   int CH1_FILTER_RLY_INPUT_28M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_22M_N = 0x8;
        constexpr   int CH1_FILTER_RLY_OUTPUT_22M_N_OFFSET = 3;
        constexpr   int CH1_FILTER_RLY_OUTPUT_22M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_22M_N = 0x4;
        constexpr   int CH1_FILTER_RLY_INPUT_22M_N_OFFSET = 2;
        constexpr   int CH1_FILTER_RLY_INPUT_22M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_22M_P = 0x2;
        constexpr   int CH1_FILTER_RLY_OUTPUT_22M_P_OFFSET = 1;
        constexpr   int CH1_FILTER_RLY_OUTPUT_22M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_22M_P = 0x1;
        constexpr   int CH1_FILTER_RLY_INPUT_22M_P_OFFSET = 0;
        constexpr   int CH1_FILTER_RLY_INPUT_22M_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_GATE_ENABLE
        constexpr  XDB::REG_ADDR_TYPE CH1_GATE_ENABLE = 0xe4;
        constexpr   XDB::REG_MASK_TYPE CH1_GATE_ENABLE_EN_DIF = 0x8;
        constexpr   int CH1_GATE_ENABLE_EN_DIF_OFFSET = 3;
        constexpr   int CH1_GATE_ENABLE_EN_DIF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GATE_ENABLE_EN_X16 = 0x4;
        constexpr   int CH1_GATE_ENABLE_EN_X16_OFFSET = 2;
        constexpr   int CH1_GATE_ENABLE_EN_X16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GATE_ENABLE_EN_X4 = 0x2;
        constexpr   int CH1_GATE_ENABLE_EN_X4_OFFSET = 1;
        constexpr   int CH1_GATE_ENABLE_EN_X4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GATE_ENABLE_EN_X1 = 0x1;
        constexpr   int CH1_GATE_ENABLE_EN_X1_OFFSET = 0;
        constexpr   int CH1_GATE_ENABLE_EN_X1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_OFFSET_DAC_REG
        constexpr  XDB::REG_ADDR_TYPE CH1_OFFSET_DAC_REG = 0xe5;
        constexpr   XDB::REG_MASK_TYPE CH1_OFFSET_DAC_REG_DAT = 0xffff;
        constexpr   int CH1_OFFSET_DAC_REG_DAT_OFFSET = 0;
        constexpr   int CH1_OFFSET_DAC_REG_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CLK_SELECT
        constexpr  XDB::REG_ADDR_TYPE CLK_SELECT = 0xe6;
        constexpr   XDB::REG_MASK_TYPE CLK_SELECT_CLK_EN = 0x8;
        constexpr   int CLK_SELECT_CLK_EN_OFFSET = 3;
        constexpr   int CLK_SELECT_CLK_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_SELECT_EXT_SMP_CLK = 0x4;
        constexpr   int CLK_SELECT_EXT_SMP_CLK_OFFSET = 2;
        constexpr   int CLK_SELECT_EXT_SMP_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_SELECT_INT_SMP_CLK = 0x2;
        constexpr   int CLK_SELECT_INT_SMP_CLK_OFFSET = 1;
        constexpr   int CLK_SELECT_INT_SMP_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_SELECT_CONV_CLK = 0x1;
        constexpr   int CLK_SELECT_CONV_CLK_OFFSET = 0;
        constexpr   int CLK_SELECT_CONV_CLK_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CLK_DIV
        constexpr  XDB::REG_ADDR_TYPE CLK_DIV = 0xe7;
        constexpr   XDB::REG_MASK_TYPE CLK_DIV_VCO_DIV = 0x38;
        constexpr   int CLK_DIV_VCO_DIV_OFFSET = 3;
        constexpr   int CLK_DIV_VCO_DIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DIV_CLK_DIV = 0x7;
        constexpr   int CLK_DIV_CLK_DIV_OFFSET = 0;
        constexpr   int CLK_DIV_CLK_DIV_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::TEN_MHZ_SEL
        constexpr  XDB::REG_ADDR_TYPE TEN_MHZ_SEL = 0xe8;
        constexpr   XDB::REG_MASK_TYPE TEN_MHZ_SEL_SEL_10MREF = 0x1;
        constexpr   int TEN_MHZ_SEL_SEL_10MREF_OFFSET = 0;
        constexpr   int TEN_MHZ_SEL_SEL_10MREF_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CPLD2_FW_VER
        constexpr  XDB::REG_ADDR_TYPE CPLD2_FW_VER = 0xef;
        constexpr   XDB::REG_MASK_TYPE CPLD2_FW_VER_RD_FW_VERSION = 0xff;
        constexpr   int CPLD2_FW_VER_RD_FW_VERSION_OFFSET = 0;
        // Definitions for DIGHSB_DIGHSB::CH2_GAIN_OUT_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_GAIN_OUT_RLY = 0xf1;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X16N = 0x20;
        constexpr   int CH2_GAIN_OUT_RLY_X16N_OFFSET = 5;
        constexpr   int CH2_GAIN_OUT_RLY_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X16P = 0x10;
        constexpr   int CH2_GAIN_OUT_RLY_X16P_OFFSET = 4;
        constexpr   int CH2_GAIN_OUT_RLY_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X4N = 0x8;
        constexpr   int CH2_GAIN_OUT_RLY_X4N_OFFSET = 3;
        constexpr   int CH2_GAIN_OUT_RLY_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X4P = 0x4;
        constexpr   int CH2_GAIN_OUT_RLY_X4P_OFFSET = 2;
        constexpr   int CH2_GAIN_OUT_RLY_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X1N = 0x2;
        constexpr   int CH2_GAIN_OUT_RLY_X1N_OFFSET = 1;
        constexpr   int CH2_GAIN_OUT_RLY_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X1P = 0x1;
        constexpr   int CH2_GAIN_OUT_RLY_X1P_OFFSET = 0;
        constexpr   int CH2_GAIN_OUT_RLY_X1P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_FILTER_IN_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_FILTER_IN_RLY = 0xf2;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_OUT2FIL_N = 0x200;
        constexpr   int CH2_FILTER_IN_RLY_OUT2FIL_N_OFFSET = 9;
        constexpr   int CH2_FILTER_IN_RLY_OUT2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_OUT2FIL_P = 0x100;
        constexpr   int CH2_FILTER_IN_RLY_OUT2FIL_P_OFFSET = 8;
        constexpr   int CH2_FILTER_IN_RLY_OUT2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_CALIN2FIL_N = 0x80;
        constexpr   int CH2_FILTER_IN_RLY_CALIN2FIL_N_OFFSET = 7;
        constexpr   int CH2_FILTER_IN_RLY_CALIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_CALIN2FIL_P = 0x40;
        constexpr   int CH2_FILTER_IN_RLY_CALIN2FIL_P_OFFSET = 6;
        constexpr   int CH2_FILTER_IN_RLY_CALIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_SYSIN2FIL_N = 0x20;
        constexpr   int CH2_FILTER_IN_RLY_SYSIN2FIL_N_OFFSET = 5;
        constexpr   int CH2_FILTER_IN_RLY_SYSIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_SYSIN2FIL_P = 0x10;
        constexpr   int CH2_FILTER_IN_RLY_SYSIN2FIL_P_OFFSET = 4;
        constexpr   int CH2_FILTER_IN_RLY_SYSIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_USERIN2FIL_N = 0x8;
        constexpr   int CH2_FILTER_IN_RLY_USERIN2FIL_N_OFFSET = 3;
        constexpr   int CH2_FILTER_IN_RLY_USERIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_USERIN2FIL_P = 0x4;
        constexpr   int CH2_FILTER_IN_RLY_USERIN2FIL_P_OFFSET = 2;
        constexpr   int CH2_FILTER_IN_RLY_USERIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_DIFAMP2FIL_N = 0x2;
        constexpr   int CH2_FILTER_IN_RLY_DIFAMP2FIL_N_OFFSET = 1;
        constexpr   int CH2_FILTER_IN_RLY_DIFAMP2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_DIFAMP2FIL_P = 0x1;
        constexpr   int CH2_FILTER_IN_RLY_DIFAMP2FIL_P_OFFSET = 0;
        constexpr   int CH2_FILTER_IN_RLY_DIFAMP2FIL_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_FILTER_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_FILTER_RLY = 0xf3;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_BYP_N = 0x8000;
        constexpr   int CH2_FILTER_RLY_OUTPUT_BYP_N_OFFSET = 15;
        constexpr   int CH2_FILTER_RLY_OUTPUT_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_BYP_N = 0x4000;
        constexpr   int CH2_FILTER_RLY_INPUT_BYP_N_OFFSET = 14;
        constexpr   int CH2_FILTER_RLY_INPUT_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_BYP_P = 0x2000;
        constexpr   int CH2_FILTER_RLY_OUTPUT_BYP_P_OFFSET = 13;
        constexpr   int CH2_FILTER_RLY_OUTPUT_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_BYP_P = 0x1000;
        constexpr   int CH2_FILTER_RLY_INPUT_BYP_P_OFFSET = 12;
        constexpr   int CH2_FILTER_RLY_INPUT_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_40M_N = 0x800;
        constexpr   int CH2_FILTER_RLY_OUTPUT_40M_N_OFFSET = 11;
        constexpr   int CH2_FILTER_RLY_OUTPUT_40M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_40M_N = 0x400;
        constexpr   int CH2_FILTER_RLY_INPUT_40M_N_OFFSET = 10;
        constexpr   int CH2_FILTER_RLY_INPUT_40M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_40M_P = 0x200;
        constexpr   int CH2_FILTER_RLY_OUTPUT_40M_P_OFFSET = 9;
        constexpr   int CH2_FILTER_RLY_OUTPUT_40M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_40M_P = 0x100;
        constexpr   int CH2_FILTER_RLY_INPUT_40M_P_OFFSET = 8;
        constexpr   int CH2_FILTER_RLY_INPUT_40M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_28M_N = 0x80;
        constexpr   int CH2_FILTER_RLY_OUTPUT_28M_N_OFFSET = 7;
        constexpr   int CH2_FILTER_RLY_OUTPUT_28M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_28M_N = 0x40;
        constexpr   int CH2_FILTER_RLY_INPUT_28M_N_OFFSET = 6;
        constexpr   int CH2_FILTER_RLY_INPUT_28M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_28M_P = 0x20;
        constexpr   int CH2_FILTER_RLY_OUTPUT_28M_P_OFFSET = 5;
        constexpr   int CH2_FILTER_RLY_OUTPUT_28M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_28M_P = 0x10;
        constexpr   int CH2_FILTER_RLY_INPUT_28M_P_OFFSET = 4;
        constexpr   int CH2_FILTER_RLY_INPUT_28M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_22M_N = 0x8;
        constexpr   int CH2_FILTER_RLY_OUTPUT_22M_N_OFFSET = 3;
        constexpr   int CH2_FILTER_RLY_OUTPUT_22M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_22M_N = 0x4;
        constexpr   int CH2_FILTER_RLY_INPUT_22M_N_OFFSET = 2;
        constexpr   int CH2_FILTER_RLY_INPUT_22M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_22M_P = 0x2;
        constexpr   int CH2_FILTER_RLY_OUTPUT_22M_P_OFFSET = 1;
        constexpr   int CH2_FILTER_RLY_OUTPUT_22M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_22M_P = 0x1;
        constexpr   int CH2_FILTER_RLY_INPUT_22M_P_OFFSET = 0;
        constexpr   int CH2_FILTER_RLY_INPUT_22M_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_GATE_ENABLE
        constexpr  XDB::REG_ADDR_TYPE CH2_GATE_ENABLE = 0xf4;
        constexpr   XDB::REG_MASK_TYPE CH2_GATE_ENABLE_EN_DIF = 0x8;
        constexpr   int CH2_GATE_ENABLE_EN_DIF_OFFSET = 3;
        constexpr   int CH2_GATE_ENABLE_EN_DIF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GATE_ENABLE_EN_X16 = 0x4;
        constexpr   int CH2_GATE_ENABLE_EN_X16_OFFSET = 2;
        constexpr   int CH2_GATE_ENABLE_EN_X16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GATE_ENABLE_EN_X4 = 0x2;
        constexpr   int CH2_GATE_ENABLE_EN_X4_OFFSET = 1;
        constexpr   int CH2_GATE_ENABLE_EN_X4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GATE_ENABLE_EN_X1 = 0x1;
        constexpr   int CH2_GATE_ENABLE_EN_X1_OFFSET = 0;
        constexpr   int CH2_GATE_ENABLE_EN_X1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_OFFSET_DAC_REG
        constexpr  XDB::REG_ADDR_TYPE CH2_OFFSET_DAC_REG = 0xf5;
        constexpr   XDB::REG_MASK_TYPE CH2_OFFSET_DAC_REG_DAT = 0xffff;
        constexpr   int CH2_OFFSET_DAC_REG_DAT_OFFSET = 0;
        constexpr   int CH2_OFFSET_DAC_REG_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMPRT_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMPRT_REGTST = 0x100;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMPRT_REGTST_TEST = 0xffff;
        constexpr   int CH1_MEMPRT_REGTST_TEST_OFFSET = 0;
        constexpr   int CH1_MEMPRT_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMPRT_DATA
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMPRT_DATA = 0x104;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMPRT_DATA_DAT = 0xffff;
        constexpr   int CH1_MEMPRT_DATA_DAT_OFFSET = 0;
        constexpr   int CH1_MEMPRT_DATA_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMPRT_MKR
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMPRT_MKR = 0x105;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMPRT_MKR_DAT = 0xffff;
        constexpr   int CH1_MEMPRT_MKR_DAT_OFFSET = 0;
        constexpr   int CH1_MEMPRT_MKR_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_WR
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_WR = 0x120;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_WR_WR = 0x1;
        constexpr   int CH1_MEMDMA_WR_WR_OFFSET = 0;
        constexpr   int CH1_MEMDMA_WR_WR_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_RD
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_RD = 0x121;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_RD_RD = 0x1;
        constexpr   int CH1_MEMDMA_RD_RD_OFFSET = 0;
        constexpr   int CH1_MEMDMA_RD_RD_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_TST
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_TST = 0x122;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_TST_TST = 0x1;
        constexpr   int CH1_MEMDMA_TST_TST_OFFSET = 0;
        constexpr   int CH1_MEMDMA_TST_TST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_SRC
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_SRC = 0x123;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_SRC_DSP = 0x1;
        constexpr   int CH1_MEMDMA_SRC_DSP_OFFSET = 0;
        constexpr   int CH1_MEMDMA_SRC_DSP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_LEN_L = 0x124;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_LEN_L_LEN_L = 0xffff;
        constexpr   int CH1_MEMDMA_LEN_L_LEN_L_OFFSET = 0;
        constexpr   int CH1_MEMDMA_LEN_L_LEN_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_LEN_H = 0x125;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_LEN_H_LEN_H = 0x1ff;
        constexpr   int CH1_MEMDMA_LEN_H_LEN_H_OFFSET = 0;
        constexpr   int CH1_MEMDMA_LEN_H_LEN_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_ADDR_L
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_ADDR_L = 0x126;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_ADDR_L_ADDR_L = 0xffff;
        constexpr   int CH1_MEMDMA_ADDR_L_ADDR_L_OFFSET = 0;
        constexpr   int CH1_MEMDMA_ADDR_L_ADDR_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_ADDR_H
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_ADDR_H = 0x127;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_ADDR_H_ADDR_H = 0xff;
        constexpr   int CH1_MEMDMA_ADDR_H_ADDR_H_OFFSET = 0;
        constexpr   int CH1_MEMDMA_ADDR_H_ADDR_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_STAT
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_STAT = 0x128;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_RDY = 0x8000;
        constexpr   int CH1_MEMDMA_STAT_RDY_OFFSET = 15;
        constexpr   int CH1_MEMDMA_STAT_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_RDF_OVFL = 0x1000;
        constexpr   int CH1_MEMDMA_STAT_RDF_OVFL_OFFSET = 12;
        constexpr   int CH1_MEMDMA_STAT_RDF_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_TST_RDF_EMPTY_N = 0x800;
        constexpr   int CH1_MEMDMA_STAT_TST_RDF_EMPTY_N_OFFSET = 11;
        constexpr   int CH1_MEMDMA_STAT_TST_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N = 0x400;
        constexpr   int CH1_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N_OFFSET = 10;
        constexpr   int CH1_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N = 0x200;
        constexpr   int CH1_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N_OFFSET = 9;
        constexpr   int CH1_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEMPRT_WDF_EMPTY = 0x100;
        constexpr   int CH1_MEMDMA_STAT_MEMPRT_WDF_EMPTY_OFFSET = 8;
        constexpr   int CH1_MEMDMA_STAT_MEMPRT_WDF_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEM_RDF_OVFL = 0x8;
        constexpr   int CH1_MEMDMA_STAT_MEM_RDF_OVFL_OFFSET = 3;
        constexpr   int CH1_MEMDMA_STAT_MEM_RDF_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEM_RDF_EMPTY_N = 0x4;
        constexpr   int CH1_MEMDMA_STAT_MEM_RDF_EMPTY_N_OFFSET = 2;
        constexpr   int CH1_MEMDMA_STAT_MEM_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEM_WDF_EMPTY_N = 0x2;
        constexpr   int CH1_MEMDMA_STAT_MEM_WDF_EMPTY_N_OFFSET = 1;
        constexpr   int CH1_MEMDMA_STAT_MEM_WDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEM_ACF_EMPTY_N = 0x1;
        constexpr   int CH1_MEMDMA_STAT_MEM_ACF_EMPTY_N_OFFSET = 0;
        constexpr   int CH1_MEMDMA_STAT_MEM_ACF_EMPTY_N_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_DELAY
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_DELAY = 0x129;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_DELAY_TAP_COUNT1 = 0x3f00;
        constexpr   int CH1_MEMDMA_DELAY_TAP_COUNT1_OFFSET = 8;
        constexpr   int CH1_MEMDMA_DELAY_TAP_COUNT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_DELAY_TAP_COUNT0 = 0x3f;
        constexpr   int CH1_MEMDMA_DELAY_TAP_COUNT0_OFFSET = 0;
        constexpr   int CH1_MEMDMA_DELAY_TAP_COUNT0_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_RST
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_RST = 0x12a;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_RST_RST = 0x1;
        constexpr   int CH1_MEMDMA_RST_RST_OFFSET = 0;
        constexpr   int CH1_MEMDMA_RST_RST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_REGTST = 0x140;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_REGTST_TEST = 0xffff;
        constexpr   int CH1_DSPDMA_REGTST_TEST_OFFSET = 0;
        constexpr   int CH1_DSPDMA_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_STAT
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_STAT = 0x141;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_STAT_STAT = 0x700;
        constexpr   int CH1_DSPDMA_STAT_STAT_OFFSET = 8;
        constexpr   int CH1_DSPDMA_STAT_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_STAT_RDY = 0x1;
        constexpr   int CH1_DSPDMA_STAT_RDY_OFFSET = 0;
        constexpr   int CH1_DSPDMA_STAT_RDY_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_RST
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_RST = 0x142;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_RST_RST = 0x1;
        constexpr   int CH1_DSPDMA_RST_RST_OFFSET = 0;
        constexpr   int CH1_DSPDMA_RST_RST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_MODE
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_MODE = 0x143;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_MODE_MODE = 0x1;
        constexpr   int CH1_DSPDMA_MODE_MODE_OFFSET = 0;
        constexpr   int CH1_DSPDMA_MODE_MODE_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SYN_ENA
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SYN_ENA = 0x144;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SLAVE_STOP = 0x20;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_STOP_OFFSET = 5;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SLAVE_TRIG = 0x10;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_TRIG_OFFSET = 4;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SLAVE_ARM = 0x8;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_ARM_OFFSET = 3;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SYNC_EN_STOP = 0x4;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_STOP_OFFSET = 2;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SYNC_EN_TRIG = 0x2;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_TRIG_OFFSET = 1;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SYNC_EN_ARM = 0x1;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_ARM_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SYN_SEL_ARM
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SYN_SEL_ARM = 0x145;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM = 0xff;
        constexpr   int CH1_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SYN_SEL_TRIG
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SYN_SEL_TRIG = 0x146;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG = 0xff;
        constexpr   int CH1_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SYN_SEL_STOP
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SYN_SEL_STOP = 0x147;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP = 0xff;
        constexpr   int CH1_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_CPU_ARM
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_CPU_ARM = 0x148;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_CPU_ARM_CPU_ARM = 0x1;
        constexpr   int CH1_DSPDMA_CPU_ARM_CPU_ARM_OFFSET = 0;
        constexpr   int CH1_DSPDMA_CPU_ARM_CPU_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_CPU_TRIG
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_CPU_TRIG = 0x149;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_CPU_TRIG_CPU_TRIG = 0x1;
        constexpr   int CH1_DSPDMA_CPU_TRIG_CPU_TRIG_OFFSET = 0;
        constexpr   int CH1_DSPDMA_CPU_TRIG_CPU_TRIG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_CPU_STOP
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_CPU_STOP = 0x14a;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_CPU_STOP_CPU_STOP = 0x1;
        constexpr   int CH1_DSPDMA_CPU_STOP_CPU_STOP_OFFSET = 0;
        constexpr   int CH1_DSPDMA_CPU_STOP_CPU_STOP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SMP_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SMP_LEN_H = 0x14b;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SMP_LEN_H_SMP_LEN_H = 0xff;
        constexpr   int CH1_DSPDMA_SMP_LEN_H_SMP_LEN_H_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SMP_LEN_H_SMP_LEN_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SMP_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SMP_LEN_L = 0x14c;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SMP_LEN_L_SMP_LEN_L = 0xffff;
        constexpr   int CH1_DSPDMA_SMP_LEN_L_SMP_LEN_L_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SMP_LEN_L_SMP_LEN_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_LOOP_LEN
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_LOOP_LEN = 0x14d;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_LOOP_LEN_LOOP_LEN = 0xffff;
        constexpr   int CH1_DSPDMA_LOOP_LEN_LOOP_LEN_OFFSET = 0;
        constexpr   int CH1_DSPDMA_LOOP_LEN_LOOP_LEN_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_LOOP_CNT
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_LOOP_CNT = 0x14e;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_LOOP_CNT_LOOP_CNT = 0xffff;
        constexpr   int CH1_DSPDMA_LOOP_CNT_LOOP_CNT_OFFSET = 0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_PCD_VAL
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_PCD_VAL = 0x14f;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_PCD_VAL_PCD_VAL = 0xfff;
        constexpr   int CH1_DSPDMA_PCD_VAL_PCD_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDMA_PCD_VAL_PCD_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_REGTST = 0x160;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_REGTST_TEST = 0xffff;
        constexpr   int CH1_DSPDAT_REGTST_TEST_OFFSET = 0;
        constexpr   int CH1_DSPDAT_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_STAT
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_STAT = 0x161;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_STAT_ADC_OR = 0x1;
        constexpr   int CH1_DSPDAT_STAT_ADC_OR_OFFSET = 0;
        constexpr   int CH1_DSPDAT_STAT_ADC_OR_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_ADC
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_ADC = 0x163;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_ADC_ADC_DATA = 0xfffc;
        constexpr   int CH1_DSPDAT_ADC_ADC_DATA_OFFSET = 2;
        constexpr   int CH1_DSPDAT_ADC_ADC_DATA_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_TUNE_W0
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_TUNE_W0 = 0x164;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_TUNE_W0_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_TUNE_W0_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_TUNE_W0_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_TUNE_W1
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_TUNE_W1 = 0x165;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_TUNE_W1_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_TUNE_W1_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_TUNE_W1_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_TUNE_W2
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_TUNE_W2 = 0x166;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_TUNE_W2_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_TUNE_W2_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_TUNE_W2_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_MODE
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_MODE = 0x167;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_MODE_DEC = 0x1c;
        constexpr   int CH1_DSPDAT_MODE_DEC_OFFSET = 2;
        constexpr   int CH1_DSPDAT_MODE_DEC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_MODE_CPLX = 0x2;
        constexpr   int CH1_DSPDAT_MODE_CPLX_OFFSET = 1;
        constexpr   int CH1_DSPDAT_MODE_CPLX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_MODE_FORMAT = 0x1;
        constexpr   int CH1_DSPDAT_MODE_FORMAT_OFFSET = 0;
        constexpr   int CH1_DSPDAT_MODE_FORMAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_NUM_AVG
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_NUM_AVG = 0x168;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_NUM_AVG_VAL = 0x7ff;
        constexpr   int CH1_DSPDAT_NUM_AVG_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_NUM_AVG_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_UTP_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_UTP_LEN_H = 0x169;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_UTP_LEN_H_VAL = 0x7;
        constexpr   int CH1_DSPDAT_UTP_LEN_H_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_UTP_LEN_H_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_UTP_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_UTP_LEN_L = 0x16a;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_UTP_LEN_L_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_UTP_LEN_L_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_UTP_LEN_L_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_UTP_PCD_VAL
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_UTP_PCD_VAL = 0x16b;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_UTP_PCD_VAL_VAL = 0xfff;
        constexpr   int CH1_DSPDAT_UTP_PCD_VAL_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_UTP_PCD_VAL_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_DSPCNTA
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_DSPCNTA = 0x16c;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTA_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_DSPCNTA_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_DSPCNTA_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_DSPCNTB
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_DSPCNTB = 0x16d;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_MODE_WE = 0x8000;
        constexpr   int CH1_DSPDAT_DSPCNTB_MODE_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_EN = 0x4000;
        constexpr   int CH1_DSPDAT_DSPCNTB_EN_OFFSET = 14;
        constexpr   int CH1_DSPDAT_DSPCNTB_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_MODE = 0x2000;
        constexpr   int CH1_DSPDAT_DSPCNTB_MODE_OFFSET = 13;
        constexpr   int CH1_DSPDAT_DSPCNTB_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_VAL_WE = 0x1000;
        constexpr   int CH1_DSPDAT_DSPCNTB_VAL_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_VAL = 0xfff;
        constexpr   int CH1_DSPDAT_DSPCNTB_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_DSPCNTB_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMPRT_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMPRT_REGTST = 0x180;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMPRT_REGTST_TEST = 0xffff;
        constexpr   int CH2_MEMPRT_REGTST_TEST_OFFSET = 0;
        constexpr   int CH2_MEMPRT_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMPRT_DATA
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMPRT_DATA = 0x184;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMPRT_DATA_DAT = 0xffff;
        constexpr   int CH2_MEMPRT_DATA_DAT_OFFSET = 0;
        constexpr   int CH2_MEMPRT_DATA_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMPRT_MKR
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMPRT_MKR = 0x185;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMPRT_MKR_DAT = 0xffff;
        constexpr   int CH2_MEMPRT_MKR_DAT_OFFSET = 0;
        constexpr   int CH2_MEMPRT_MKR_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_WR
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_WR = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_WR_WR = 0x1;
        constexpr   int CH2_MEMDMA_WR_WR_OFFSET = 0;
        constexpr   int CH2_MEMDMA_WR_WR_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_RD
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_RD = 0x1a1;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_RD_RD = 0x1;
        constexpr   int CH2_MEMDMA_RD_RD_OFFSET = 0;
        constexpr   int CH2_MEMDMA_RD_RD_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_TST
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_TST = 0x1a2;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_TST_TST = 0x1;
        constexpr   int CH2_MEMDMA_TST_TST_OFFSET = 0;
        constexpr   int CH2_MEMDMA_TST_TST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_SRC
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_SRC = 0x1a3;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_SRC_DSP = 0x1;
        constexpr   int CH2_MEMDMA_SRC_DSP_OFFSET = 0;
        constexpr   int CH2_MEMDMA_SRC_DSP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_LEN_L = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_LEN_L_LEN_L = 0xffff;
        constexpr   int CH2_MEMDMA_LEN_L_LEN_L_OFFSET = 0;
        constexpr   int CH2_MEMDMA_LEN_L_LEN_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_LEN_H = 0x1a5;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_LEN_H_LEN_H = 0x1ff;
        constexpr   int CH2_MEMDMA_LEN_H_LEN_H_OFFSET = 0;
        constexpr   int CH2_MEMDMA_LEN_H_LEN_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_ADDR_L
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_ADDR_L = 0x1a6;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_ADDR_L_ADDR_L = 0xffff;
        constexpr   int CH2_MEMDMA_ADDR_L_ADDR_L_OFFSET = 0;
        constexpr   int CH2_MEMDMA_ADDR_L_ADDR_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_ADDR_H
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_ADDR_H = 0x1a7;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_ADDR_H_ADDR_H = 0xff;
        constexpr   int CH2_MEMDMA_ADDR_H_ADDR_H_OFFSET = 0;
        constexpr   int CH2_MEMDMA_ADDR_H_ADDR_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_STAT
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_STAT = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_RDY = 0x8000;
        constexpr   int CH2_MEMDMA_STAT_RDY_OFFSET = 15;
        constexpr   int CH2_MEMDMA_STAT_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_RDF_OVFL = 0x1000;
        constexpr   int CH2_MEMDMA_STAT_RDF_OVFL_OFFSET = 12;
        constexpr   int CH2_MEMDMA_STAT_RDF_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_TST_RDF_EMPTY_N = 0x800;
        constexpr   int CH2_MEMDMA_STAT_TST_RDF_EMPTY_N_OFFSET = 11;
        constexpr   int CH2_MEMDMA_STAT_TST_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N = 0x400;
        constexpr   int CH2_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N_OFFSET = 10;
        constexpr   int CH2_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N = 0x200;
        constexpr   int CH2_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N_OFFSET = 9;
        constexpr   int CH2_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEMPRT_WDF_EMPTY = 0x100;
        constexpr   int CH2_MEMDMA_STAT_MEMPRT_WDF_EMPTY_OFFSET = 8;
        constexpr   int CH2_MEMDMA_STAT_MEMPRT_WDF_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEM_RDF_OVFL = 0x8;
        constexpr   int CH2_MEMDMA_STAT_MEM_RDF_OVFL_OFFSET = 3;
        constexpr   int CH2_MEMDMA_STAT_MEM_RDF_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEM_RDF_EMPTY_N = 0x4;
        constexpr   int CH2_MEMDMA_STAT_MEM_RDF_EMPTY_N_OFFSET = 2;
        constexpr   int CH2_MEMDMA_STAT_MEM_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEM_WDF_EMPTY_N = 0x2;
        constexpr   int CH2_MEMDMA_STAT_MEM_WDF_EMPTY_N_OFFSET = 1;
        constexpr   int CH2_MEMDMA_STAT_MEM_WDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEM_ACF_EMPTY_N = 0x1;
        constexpr   int CH2_MEMDMA_STAT_MEM_ACF_EMPTY_N_OFFSET = 0;
        constexpr   int CH2_MEMDMA_STAT_MEM_ACF_EMPTY_N_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_DELAY
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_DELAY = 0x1a9;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_DELAY_TAP_COUNT1 = 0x3f00;
        constexpr   int CH2_MEMDMA_DELAY_TAP_COUNT1_OFFSET = 8;
        constexpr   int CH2_MEMDMA_DELAY_TAP_COUNT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_DELAY_TAP_COUNT0 = 0x3f;
        constexpr   int CH2_MEMDMA_DELAY_TAP_COUNT0_OFFSET = 0;
        constexpr   int CH2_MEMDMA_DELAY_TAP_COUNT0_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_RST
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_RST = 0x1aa;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_RST_RST = 0x1;
        constexpr   int CH2_MEMDMA_RST_RST_OFFSET = 0;
        constexpr   int CH2_MEMDMA_RST_RST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_REGTST = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_REGTST_TEST = 0xffff;
        constexpr   int CH2_DSPDMA_REGTST_TEST_OFFSET = 0;
        constexpr   int CH2_DSPDMA_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_STAT
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_STAT = 0x1c1;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_STAT_STAT = 0x700;
        constexpr   int CH2_DSPDMA_STAT_STAT_OFFSET = 8;
        constexpr   int CH2_DSPDMA_STAT_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_STAT_RDY = 0x1;
        constexpr   int CH2_DSPDMA_STAT_RDY_OFFSET = 0;
        constexpr   int CH2_DSPDMA_STAT_RDY_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_RST
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_RST = 0x1c2;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_RST_RST = 0x1;
        constexpr   int CH2_DSPDMA_RST_RST_OFFSET = 0;
        constexpr   int CH2_DSPDMA_RST_RST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_MODE
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_MODE = 0x1c3;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_MODE_MODE = 0x1;
        constexpr   int CH2_DSPDMA_MODE_MODE_OFFSET = 0;
        constexpr   int CH2_DSPDMA_MODE_MODE_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SYN_ENA
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SYN_ENA = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SLAVE_STOP = 0x20;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_STOP_OFFSET = 5;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SLAVE_TRIG = 0x10;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_TRIG_OFFSET = 4;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SLAVE_ARM = 0x8;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_ARM_OFFSET = 3;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SYNC_EN_STOP = 0x4;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_STOP_OFFSET = 2;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SYNC_EN_TRIG = 0x2;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_TRIG_OFFSET = 1;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SYNC_EN_ARM = 0x1;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_ARM_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SYN_SEL_ARM
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SYN_SEL_ARM = 0x1c5;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM = 0xff;
        constexpr   int CH2_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SYN_SEL_TRIG
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SYN_SEL_TRIG = 0x1c6;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG = 0xff;
        constexpr   int CH2_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SYN_SEL_STOP
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SYN_SEL_STOP = 0x1c7;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP = 0xff;
        constexpr   int CH2_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_CPU_ARM
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_CPU_ARM = 0x1c8;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_CPU_ARM_CPU_ARM = 0x1;
        constexpr   int CH2_DSPDMA_CPU_ARM_CPU_ARM_OFFSET = 0;
        constexpr   int CH2_DSPDMA_CPU_ARM_CPU_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_CPU_TRIG
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_CPU_TRIG = 0x1c9;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_CPU_TRIG_CPU_TRIG = 0x1;
        constexpr   int CH2_DSPDMA_CPU_TRIG_CPU_TRIG_OFFSET = 0;
        constexpr   int CH2_DSPDMA_CPU_TRIG_CPU_TRIG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_CPU_STOP
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_CPU_STOP = 0x1ca;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_CPU_STOP_CPU_STOP = 0x1;
        constexpr   int CH2_DSPDMA_CPU_STOP_CPU_STOP_OFFSET = 0;
        constexpr   int CH2_DSPDMA_CPU_STOP_CPU_STOP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SMP_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SMP_LEN_H = 0x1cb;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SMP_LEN_H_SMP_LEN_H = 0xff;
        constexpr   int CH2_DSPDMA_SMP_LEN_H_SMP_LEN_H_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SMP_LEN_H_SMP_LEN_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SMP_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SMP_LEN_L = 0x1cc;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SMP_LEN_L_SMP_LEN_L = 0xffff;
        constexpr   int CH2_DSPDMA_SMP_LEN_L_SMP_LEN_L_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SMP_LEN_L_SMP_LEN_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_LOOP_LEN
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_LOOP_LEN = 0x1cd;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_LOOP_LEN_LOOP_LEN = 0xffff;
        constexpr   int CH2_DSPDMA_LOOP_LEN_LOOP_LEN_OFFSET = 0;
        constexpr   int CH2_DSPDMA_LOOP_LEN_LOOP_LEN_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_LOOP_CNT
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_LOOP_CNT = 0x1ce;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_LOOP_CNT_LOOP_CNT = 0xffff;
        constexpr   int CH2_DSPDMA_LOOP_CNT_LOOP_CNT_OFFSET = 0;
        constexpr   int CH2_DSPDMA_LOOP_CNT_LOOP_CNT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_PCD_VAL
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_PCD_VAL = 0x1cf;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_PCD_VAL_PCD_VAL = 0xfff;
        constexpr   int CH2_DSPDMA_PCD_VAL_PCD_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDMA_PCD_VAL_PCD_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_REGTST = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_REGTST_TEST = 0xffff;
        constexpr   int CH2_DSPDAT_REGTST_TEST_OFFSET = 0;
        constexpr   int CH2_DSPDAT_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_STAT
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_STAT = 0x1e1;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_STAT_ADC_OR = 0x1;
        constexpr   int CH2_DSPDAT_STAT_ADC_OR_OFFSET = 0;
        constexpr   int CH2_DSPDAT_STAT_ADC_OR_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_ADC
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_ADC = 0x1e3;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_ADC_ADC_DATA = 0xfffc;
        constexpr   int CH2_DSPDAT_ADC_ADC_DATA_OFFSET = 2;
        constexpr   int CH2_DSPDAT_ADC_ADC_DATA_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_TUNE_W0
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_TUNE_W0 = 0x1e4;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_TUNE_W0_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_TUNE_W0_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_TUNE_W0_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_TUNE_W1
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_TUNE_W1 = 0x1e5;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_TUNE_W1_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_TUNE_W1_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_TUNE_W1_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_TUNE_W2
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_TUNE_W2 = 0x1e6;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_TUNE_W2_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_TUNE_W2_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_TUNE_W2_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_MODE
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_MODE = 0x1e7;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_MODE_DEC = 0x1c;
        constexpr   int CH2_DSPDAT_MODE_DEC_OFFSET = 2;
        constexpr   int CH2_DSPDAT_MODE_DEC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_MODE_CPLX = 0x2;
        constexpr   int CH2_DSPDAT_MODE_CPLX_OFFSET = 1;
        constexpr   int CH2_DSPDAT_MODE_CPLX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_MODE_FORMAT = 0x1;
        constexpr   int CH2_DSPDAT_MODE_FORMAT_OFFSET = 0;
        constexpr   int CH2_DSPDAT_MODE_FORMAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_NUM_AVG
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_NUM_AVG = 0x1e8;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_NUM_AVG_VAL = 0x7ff;
        constexpr   int CH2_DSPDAT_NUM_AVG_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_NUM_AVG_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_UTP_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_UTP_LEN_H = 0x1e9;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_UTP_LEN_H_VAL = 0x7;
        constexpr   int CH2_DSPDAT_UTP_LEN_H_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_UTP_LEN_H_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_UTP_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_UTP_LEN_L = 0x1ea;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_UTP_LEN_L_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_UTP_LEN_L_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_UTP_LEN_L_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_UTP_PCD_VAL
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_UTP_PCD_VAL = 0x1eb;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_UTP_PCD_VAL_VAL = 0xfff;
        constexpr   int CH2_DSPDAT_UTP_PCD_VAL_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_UTP_PCD_VAL_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_DSPCNTA
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_DSPCNTA = 0x1ec;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTA_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_DSPCNTA_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_DSPCNTA_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_DSPCNTB
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_DSPCNTB = 0x1ed;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_MODE_WE = 0x8000;
        constexpr   int CH2_DSPDAT_DSPCNTB_MODE_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_EN = 0x4000;
        constexpr   int CH2_DSPDAT_DSPCNTB_EN_OFFSET = 14;
        constexpr   int CH2_DSPDAT_DSPCNTB_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_MODE = 0x2000;
        constexpr   int CH2_DSPDAT_DSPCNTB_MODE_OFFSET = 13;
        constexpr   int CH2_DSPDAT_DSPCNTB_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_VAL_WE = 0x1000;
        constexpr   int CH2_DSPDAT_DSPCNTB_VAL_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_VAL = 0xfff;
        constexpr   int CH2_DSPDAT_DSPCNTB_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_DSPCNTB_VAL_RESET = 0x0;
        // End Module DIGHSB
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DIGHSB");
            // Module DIGHSB
            myRegs.add(new XDB::RegisterInfo("CH1_ABUS_CAL_RLY", CH1_ABUS_CAL_RLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH1_ATTEN_3A_RLY", CH1_ATTEN_3A_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_ATTEN_3B_RLY", CH1_ATTEN_3B_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_ATTEN_6C_RLY", CH1_ATTEN_6C_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_BYPASS_RLY", CH1_BYPASS_RLY, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH1_COMP_NEG_DAC", CH1_COMP_NEG_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_COMP_POS_DAC", CH1_COMP_POS_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_ADC", CH1_DSPDAT_ADC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_DSPCNTA", CH1_DSPDAT_DSPCNTA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_DSPCNTB", CH1_DSPDAT_DSPCNTB, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH1_DSPDAT_DSPCNTB_MODE_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(CH1_DSPDAT_DSPCNTB_VAL_WE), static_cast<unsigned int>(CH1_DSPDAT_DSPCNTB_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_MODE", CH1_DSPDAT_MODE, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_NUM_AVG", CH1_DSPDAT_NUM_AVG, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_REGTST", CH1_DSPDAT_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_STAT", CH1_DSPDAT_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_TUNE_W0", CH1_DSPDAT_TUNE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_TUNE_W1", CH1_DSPDAT_TUNE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_TUNE_W2", CH1_DSPDAT_TUNE_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_UTP_LEN_H", CH1_DSPDAT_UTP_LEN_H, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_UTP_LEN_L", CH1_DSPDAT_UTP_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_UTP_PCD_VAL", CH1_DSPDAT_UTP_PCD_VAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_CPU_ARM", CH1_DSPDMA_CPU_ARM, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_DSPDMA_CPU_ARM_CPU_ARM), static_cast<unsigned int>(CH1_DSPDMA_CPU_ARM_CPU_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_CPU_STOP", CH1_DSPDMA_CPU_STOP, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_DSPDMA_CPU_STOP_CPU_STOP), static_cast<unsigned int>(CH1_DSPDMA_CPU_STOP_CPU_STOP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_CPU_TRIG", CH1_DSPDMA_CPU_TRIG, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_DSPDMA_CPU_TRIG_CPU_TRIG), static_cast<unsigned int>(CH1_DSPDMA_CPU_TRIG_CPU_TRIG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_LOOP_CNT", CH1_DSPDMA_LOOP_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_LOOP_LEN", CH1_DSPDMA_LOOP_LEN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_MODE", CH1_DSPDMA_MODE, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_PCD_VAL", CH1_DSPDMA_PCD_VAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_REGTST", CH1_DSPDMA_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_RST", CH1_DSPDMA_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_DSPDMA_RST_RST), static_cast<unsigned int>(CH1_DSPDMA_RST_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SMP_LEN_H", CH1_DSPDMA_SMP_LEN_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SMP_LEN_L", CH1_DSPDMA_SMP_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_STAT", CH1_DSPDMA_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SYN_ENA", CH1_DSPDMA_SYN_ENA, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SYN_SEL_ARM", CH1_DSPDMA_SYN_SEL_ARM, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SYN_SEL_STOP", CH1_DSPDMA_SYN_SEL_STOP, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SYN_SEL_TRIG", CH1_DSPDMA_SYN_SEL_TRIG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DUT_RLY", CH1_DUT_RLY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_FILTER_IN_RLY", CH1_FILTER_IN_RLY, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("CH1_FILTER_RLY", CH1_FILTER_RLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_GAIN_IN_RLY", CH1_GAIN_IN_RLY, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH1_GAIN_OUT_RLY", CH1_GAIN_OUT_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_GATE_ENABLE", CH1_GATE_ENABLE, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH1_MEAS_OFFSET_RLY", CH1_MEAS_OFFSET_RLY, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_ADDR_H", CH1_MEMDMA_ADDR_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_ADDR_L", CH1_MEMDMA_ADDR_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_DELAY", CH1_MEMDMA_DELAY, 0, 0x3f3f));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_LEN_H", CH1_MEMDMA_LEN_H, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_LEN_L", CH1_MEMDMA_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_RD", CH1_MEMDMA_RD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_MEMDMA_RD_RD), static_cast<unsigned int>(CH1_MEMDMA_RD_RD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_RST", CH1_MEMDMA_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_MEMDMA_RST_RST), static_cast<unsigned int>(CH1_MEMDMA_RST_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_SRC", CH1_MEMDMA_SRC, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_STAT", CH1_MEMDMA_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_TST", CH1_MEMDMA_TST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_MEMDMA_TST_TST), static_cast<unsigned int>(CH1_MEMDMA_TST_TST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_WR", CH1_MEMDMA_WR, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_MEMDMA_WR_WR), static_cast<unsigned int>(CH1_MEMDMA_WR_WR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMPRT_DATA", CH1_MEMPRT_DATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMPRT_MKR", CH1_MEMPRT_MKR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMPRT_REGTST", CH1_MEMPRT_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_OFFSET_DAC_REG", CH1_OFFSET_DAC_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_QK_OVRRIDE", CH1_QK_OVRRIDE, 0, 0xff7f));
            myRegs.add(new XDB::RegisterInfo("CH1_SENSE_RLY", CH1_SENSE_RLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_ABUS_CAL_RLY", CH2_ABUS_CAL_RLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_AC_SENSE_RLY", CH2_AC_SENSE_RLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_ATTEN_3A_RLY", CH2_ATTEN_3A_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_ATTEN_3B_RLY", CH2_ATTEN_3B_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_ATTEN_6C_RLY", CH2_ATTEN_6C_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_BYPASS_RLY", CH2_BYPASS_RLY, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH2_COMP_NEG_DAC", CH2_COMP_NEG_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_COMP_POS_DAC", CH2_COMP_POS_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_ADC", CH2_DSPDAT_ADC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_DSPCNTA", CH2_DSPDAT_DSPCNTA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_DSPCNTB", CH2_DSPDAT_DSPCNTB, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH2_DSPDAT_DSPCNTB_MODE_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(CH2_DSPDAT_DSPCNTB_VAL_WE), static_cast<unsigned int>(CH2_DSPDAT_DSPCNTB_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_MODE", CH2_DSPDAT_MODE, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_NUM_AVG", CH2_DSPDAT_NUM_AVG, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_REGTST", CH2_DSPDAT_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_STAT", CH2_DSPDAT_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_TUNE_W0", CH2_DSPDAT_TUNE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_TUNE_W1", CH2_DSPDAT_TUNE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_TUNE_W2", CH2_DSPDAT_TUNE_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_UTP_LEN_H", CH2_DSPDAT_UTP_LEN_H, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_UTP_LEN_L", CH2_DSPDAT_UTP_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_UTP_PCD_VAL", CH2_DSPDAT_UTP_PCD_VAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_CPU_ARM", CH2_DSPDMA_CPU_ARM, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_DSPDMA_CPU_ARM_CPU_ARM), static_cast<unsigned int>(CH2_DSPDMA_CPU_ARM_CPU_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_CPU_STOP", CH2_DSPDMA_CPU_STOP, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_DSPDMA_CPU_STOP_CPU_STOP), static_cast<unsigned int>(CH2_DSPDMA_CPU_STOP_CPU_STOP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_CPU_TRIG", CH2_DSPDMA_CPU_TRIG, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_DSPDMA_CPU_TRIG_CPU_TRIG), static_cast<unsigned int>(CH2_DSPDMA_CPU_TRIG_CPU_TRIG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_LOOP_CNT", CH2_DSPDMA_LOOP_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_LOOP_LEN", CH2_DSPDMA_LOOP_LEN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_MODE", CH2_DSPDMA_MODE, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_PCD_VAL", CH2_DSPDMA_PCD_VAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_REGTST", CH2_DSPDMA_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_RST", CH2_DSPDMA_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_DSPDMA_RST_RST), static_cast<unsigned int>(CH2_DSPDMA_RST_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SMP_LEN_H", CH2_DSPDMA_SMP_LEN_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SMP_LEN_L", CH2_DSPDMA_SMP_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_STAT", CH2_DSPDMA_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SYN_ENA", CH2_DSPDMA_SYN_ENA, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SYN_SEL_ARM", CH2_DSPDMA_SYN_SEL_ARM, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SYN_SEL_STOP", CH2_DSPDMA_SYN_SEL_STOP, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SYN_SEL_TRIG", CH2_DSPDMA_SYN_SEL_TRIG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DUT_RLY", CH2_DUT_RLY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_FILTER_IN_RLY", CH2_FILTER_IN_RLY, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("CH2_FILTER_RLY", CH2_FILTER_RLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_GAIN_IN_RLY", CH2_GAIN_IN_RLY, 0, 0xffe));
            myRegs.add(new XDB::RegisterInfo("CH2_GAIN_OUT_RLY", CH2_GAIN_OUT_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_GATE_ENABLE", CH2_GATE_ENABLE, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH2_MEAS_OFFSET_RLY", CH2_MEAS_OFFSET_RLY, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_ADDR_H", CH2_MEMDMA_ADDR_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_ADDR_L", CH2_MEMDMA_ADDR_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_DELAY", CH2_MEMDMA_DELAY, 0, 0x3f3f));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_LEN_H", CH2_MEMDMA_LEN_H, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_LEN_L", CH2_MEMDMA_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_RD", CH2_MEMDMA_RD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_MEMDMA_RD_RD), static_cast<unsigned int>(CH2_MEMDMA_RD_RD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_RST", CH2_MEMDMA_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_MEMDMA_RST_RST), static_cast<unsigned int>(CH2_MEMDMA_RST_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_SRC", CH2_MEMDMA_SRC, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_STAT", CH2_MEMDMA_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_TST", CH2_MEMDMA_TST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_MEMDMA_TST_TST), static_cast<unsigned int>(CH2_MEMDMA_TST_TST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_WR", CH2_MEMDMA_WR, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_MEMDMA_WR_WR), static_cast<unsigned int>(CH2_MEMDMA_WR_WR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMPRT_DATA", CH2_MEMPRT_DATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMPRT_MKR", CH2_MEMPRT_MKR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMPRT_REGTST", CH2_MEMPRT_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_OFFSET_DAC_REG", CH2_OFFSET_DAC_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_QK_OVRRIDE", CH2_QK_OVRRIDE, 0, 0xff7f));
            myRegs.add(new XDB::RegisterInfo("CLK_DIV", CLK_DIV, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CLK_SELECT", CLK_SELECT, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CPLD1_FW_VER", CPLD1_FW_VER, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CPLD1_STAT", CPLD1_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CPLD2_FW_VER", CPLD2_FW_VER, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CPLD2_STAT", CPLD2_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCM_CLKENA", DCM_CLKENA, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DCM_REGTST", DCM_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCM_STAT", DCM_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_CTRL", DIV_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_DAT1", DIV_DDS_DAT1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_DAT2", DIV_DDS_DAT2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_DAT3", DIV_DDS_DAT3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_DAT4", DIV_DDS_DAT4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_INST", DIV_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_IORST", DIV_DDS_IORST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIV_DDS_IORST_IORST), static_cast<unsigned int>(DIV_DDS_IORST_IORST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_IOUPD", DIV_DDS_IOUPD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIV_DDS_IOUPD_IOUPD), static_cast<unsigned int>(DIV_DDS_IOUPD_IOUPD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_STAT", DIV_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_CTRL", FR_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_DAT1", FR_DDS_DAT1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_DAT2", FR_DDS_DAT2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_DAT3", FR_DDS_DAT3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_DAT4", FR_DDS_DAT4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_INST", FR_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_IORST", FR_DDS_IORST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(FR_DDS_IORST_IORST), static_cast<unsigned int>(FR_DDS_IORST_IORST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_IOUPD", FR_DDS_IOUPD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(FR_DDS_IOUPD_IOUPD), static_cast<unsigned int>(FR_DDS_IOUPD_IOUPD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_STAT", FR_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QK_RDBCK", QK_RDBCK, 0, 0x7777),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QK_RDBCK_CH1_QK1_EN_TRG), static_cast<unsigned int>(QK_RDBCK_CH1_QK1_EN_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH1_QK1_RST_TRG), static_cast<unsigned int>(QK_RDBCK_CH1_QK1_RST_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH1_QK0_EN_TRG), static_cast<unsigned int>(QK_RDBCK_CH1_QK0_EN_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH1_QK0_RST_TRG), static_cast<unsigned int>(QK_RDBCK_CH1_QK0_RST_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH2_QK1_EN_TRG), static_cast<unsigned int>(QK_RDBCK_CH2_QK1_EN_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH2_QK1_RST_TRG), static_cast<unsigned int>(QK_RDBCK_CH2_QK1_RST_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH2_QK0_EN_TRG), static_cast<unsigned int>(QK_RDBCK_CH2_QK0_EN_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH2_QK0_RST_TRG), static_cast<unsigned int>(QK_RDBCK_CH2_QK0_RST_TRG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SCB_BCNT_H", SCB_BCNT_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SCB_BCNT_L", SCB_BCNT_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SCB_BD_ID", SCB_BD_ID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SCB_PROM", SCB_PROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("SYN_EXT_RCV", SYN_EXT_RCV, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SYN_INT_RCV", SYN_INT_RCV, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TEN_MHZ_SEL", TEN_MHZ_SEL, 0, 0x1));
        }
#endif // INSTALL_REGTABLE
      } // End DIGHSB

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        DIGHSB::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace PHX_DIGHSB
} // namespace LTXC

#endif   // end of file
